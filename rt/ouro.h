/* ouro.h - the ourobol runtime.
 *
 * Every program that ourobol compiles includes this header and nothing else.
 * Working storage is one byte array, `ws`, laid out exactly as the COBOL
 * DATA DIVISION says. Numeric DISPLAY items are ASCII digits with the sign
 * overpunched on the last byte the GnuCOBOL way: 0x70 + digit when negative
 * ('p'..'y').
 *
 * Integer arithmetic is in 64-bit integers and checks every step for
 * overflow, so an intermediate result past 18 digits stops the run instead of
 * wrapping. Arithmetic with decimal places runs on 38-digit scaled integers
 * (see "decimal arithmetic" below).
 */
#ifndef OURO_H
#define OURO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long rtn;

#define RT_MAXSTK 4096
struct rt_frame { void *ret; int end; };
static struct rt_frame rt_stk[RT_MAXSTK];
static int rt_sp;
static rtn rt_rc;           /* RETURN-CODE */
static rtn rt_tm[16384];    /* PERFORM n TIMES counters, one per site */
static int rt_st;           /* status of the last file operation */
static const char *rt_where = "";

static void rt_fatal(const char *msg)
{
    fflush(stdout);
    fprintf(stderr, "ourobol runtime: %s%s%s\n", msg,
            *rt_where ? " in " : "", rt_where);
    exit(70);
}

static void rt_push(void *ret, int end)
{
    if (rt_sp >= RT_MAXSTK)
        rt_fatal("PERFORM nested too deeply (a paragraph PERFORMs itself?)");
    rt_stk[rt_sp].ret = ret;
    rt_stk[rt_sp].end = end;
    rt_sp++;
}

/* ---- numeric DISPLAY items ---- */

static rtn rt_gz(const unsigned char *p, int n, int sgn)
{
    rtn v = 0;
    int i, neg = 0;
    for (i = 0; i < n - 1; i++)
        v = v * 10 + (p[i] & 15);
    if (n > 0) {
        unsigned char c = p[n - 1];
        if (sgn && (c & 0xF0) == 0x70)
            neg = 1;
        v = v * 10 + (c & 15);
    }
    return neg ? -v : v;
}

static void rt_sz(unsigned char *p, int n, int sgn, rtn v)
{
    unsigned long long u;
    int i, neg = v < 0;
    u = neg ? 0ULL - (unsigned long long)v : (unsigned long long)v;
    for (i = n - 1; i >= 0; i--) {
        p[i] = (unsigned char)('0' + u % 10);
        u /= 10;
    }
    if (sgn && neg && n > 0)
        p[n - 1] = (unsigned char)(0x70 | (p[n - 1] & 15));
}

static rtn rt_add(rtn a, rtn b)
{
    rtn r;
    if (__builtin_add_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 64 bits");
    return r;
}

static rtn rt_sub(rtn a, rtn b)
{
    rtn r;
    if (__builtin_sub_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 64 bits");
    return r;
}

static rtn rt_mul(rtn a, rtn b)
{
    rtn r;
    if (__builtin_mul_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 64 bits");
    return r;
}

static rtn rt_div(rtn a, rtn b)
{
    if (b == 0)
        rt_fatal("division by zero");
    if (a == -0x7fffffffffffffffLL - 1 && b == -1)
        rt_fatal("intermediate result exceeds 64 bits");
    return a / b;               /* truncates toward zero, as COBOL stores */
}

static rtn rt_pow(rtn a, rtn b)
{
    rtn r = 1;
    if (b < 0)
        rt_fatal("negative exponent (ROADMAP: decimal arithmetic)");
    while (b-- > 0)
        r = rt_mul(r, a);
    return r;
}

static rtn rt_neg(rtn a)
{
    return rt_sub(0, a);
}

/* ---- decimal arithmetic ----
 *
 * A decimal value is an integer v and a scale s >= 0, worth v / 10^s, with
 * |v| < 10^38. Arithmetic that touches an item or literal with decimal
 * places, a quotient that feeds more arithmetic, or an exponent runs on
 * these. When a result needs more than 38 digits, fractional digits are cut
 * (toward zero) to make room; an integer part past 38 digits stops the run.
 * A quotient keeps about 20 significant digits. GnuCOBOL keeps more, so the
 * two can differ in the last places of a long chain of divisions.
 */

typedef __int128 rtw;
typedef struct { rtw v; int s; } rtd;
#define RT_DMAX 38

static rtw rt_p10t[RT_DMAX + 1];

static rtw rt_p10(int k)
{
    if (!rt_p10t[0]) {
        int i;
        rt_p10t[0] = 1;
        for (i = 1; i <= RT_DMAX; i++)
            rt_p10t[i] = rt_p10t[i - 1] * 10;
    }
    return rt_p10t[k];
}

/* how many digits |v| has; 0 has none */
static int rt_ddigs(rtw v)
{
    int n = 0;
    if (v < 0)
        v = -v;
    while (n <= RT_DMAX && v >= rt_p10(n))
        n++;
    return n;
}

static rtd rt_dk(rtn v, int s)
{
    rtd r;
    r.v = v;
    r.s = s;
    return r;
}

/* drop k fractional digits, toward zero */
static void rt_dcut(rtd *a, int k)
{
    a->v = k > RT_DMAX ? 0 : a->v / rt_p10(k);
    a->s -= k;
}

/* bring a back under 38 digits and 38 decimal places, and s up to 0 */
static rtd rt_dfit(rtd a)
{
    while (a.s < 0) {
        if (rt_ddigs(a.v) >= RT_DMAX)
            rt_fatal("intermediate result exceeds 38 digits");
        a.v *= 10;
        a.s++;
    }
    if (a.s > RT_DMAX)
        rt_dcut(&a, a.s - RT_DMAX);
    while (rt_ddigs(a.v) > RT_DMAX) {
        if (a.s <= 0)
            rt_fatal("intermediate result exceeds 38 digits");
        rt_dcut(&a, 1);
    }
    return a;
}

/* give a and b the same scale: raise the smaller one as far as it goes,
   then cut the other down to it */
static void rt_dalign(rtd *a, rtd *b)
{
    rtd *lo, *hi;
    int k, room;
    if (a->s == b->s)
        return;
    lo = a->s < b->s ? a : b;
    hi = lo == a ? b : a;
    k = hi->s - lo->s;
    room = lo->v ? RT_DMAX - rt_ddigs(lo->v) : k;
    if (room > k)
        room = k;
    if (room < 0)
        room = 0;
    lo->v *= rt_p10(room);
    lo->s += room;
    if (hi->s > lo->s)
        rt_dcut(hi, hi->s - lo->s);
}

static rtd rt_dadd(rtd a, rtd b)
{
    rtd r;
    rt_dalign(&a, &b);
    while (__builtin_add_overflow(a.v, b.v, &r.v)) {
        if (a.s <= 0)
            rt_fatal("intermediate result exceeds 38 digits");
        rt_dcut(&a, 1);
        rt_dcut(&b, 1);
    }
    r.s = a.s;
    return rt_dfit(r);
}

static rtd rt_dneg(rtd a)
{
    a.v = -a.v;
    return a;
}

static rtd rt_dsub(rtd a, rtd b)
{
    return rt_dadd(a, rt_dneg(b));
}

static rtd rt_dmul(rtd a, rtd b)
{
    rtd r;
    while (rt_ddigs(a.v) + rt_ddigs(b.v) > RT_DMAX) {
        rtd *c = a.s > b.s || (a.s == b.s && rt_ddigs(a.v) >= rt_ddigs(b.v))
                 ? &a : &b;
        if (c->s <= 0)
            rt_fatal("intermediate result exceeds 38 digits");
        rt_dcut(c, 1);
    }
    r.v = a.v * b.v;
    r.s = a.s + b.s;
    return rt_dfit(r);
}

static rtd rt_ddiv(rtd a, rtd b)
{
    rtd r;
    int k;
    if (b.v == 0)
        rt_fatal("division by zero");
    if (a.v == 0)
        return rt_dk(0, 0);
    k = rt_ddigs(b.v) - 19;     /* a long divisor leaves the quotient few */
    if (k > b.s)                /* digits: shorten it to 19 */
        k = b.s;
    if (k > 0)
        rt_dcut(&b, k);
    if (b.v == 0)
        rt_fatal("division by zero");
    k = RT_DMAX - rt_ddigs(a.v);
    r.v = a.v * rt_p10(k) / b.v;
    r.s = a.s + k - b.s;
    return rt_dfit(r);
}

/* a quotient of two integers, kept as a decimal */
static rtd rt_dq(rtn a, rtn b)
{
    return rt_ddiv(rt_dk(a, 0), rt_dk(b, 0));
}

static rtd rt_dpow(rtd a, rtd b)
{
    rtd r = rt_dk(1, 0);
    rtw e = b.v;
    int neg;
    if (b.s > 0) {
        if (e % rt_p10(b.s) != 0)
            rt_fatal("exponent with decimal places (ROADMAP)");
        e /= rt_p10(b.s);
    }
    neg = e < 0;
    if (neg)
        e = -e;
    if (e > 9999)
        rt_fatal("exponent too large");
    while (e-- > 0)
        r = rt_dmul(r, a);
    return neg ? rt_ddiv(rt_dk(1, 0), r) : r;
}

static int rt_dcmp(rtd a, rtd b)
{
    rt_dalign(&a, &b);
    return a.v < b.v ? -1 : a.v > b.v ? 1 : 0;
}

/* the integer part, for RETURN-CODE and the like */
static rtn rt_dint(rtd a)
{
    rtw v = a.s > RT_DMAX ? 0 : a.v / rt_p10(a.s);
    if (v > 0x7fffffffffffffffLL || v < -0x7fffffffffffffffLL)
        rt_fatal("intermediate result exceeds 64 bits");
    return (rtn)v;
}

/* store x into a numeric DISPLAY item of n digits, s of them decimal
   places: cut (or ROUNDED, round half away from zero) to s places, then
   keep the low n digits, as COBOL does without ON SIZE ERROR */
static void rt_dsz(unsigned char *p, int n, int sgn, int s, int rnd, rtd x)
{
    const rtw m = (rtw)1000000000000000000LL;
    rtw v = x.v;
    int d = s - x.s;
    if (d < 0) {
        int k = -d;
        if (rnd) {
            rtw q = k - 1 > RT_DMAX ? 0 : v / rt_p10(k - 1);
            int last = (int)(q % 10);
            q /= 10;
            if (last >= 5 || last <= -5)
                q += v < 0 ? -1 : 1;
            v = q;
        } else
            v = k > RT_DMAX ? 0 : v / rt_p10(k);
        d = 0;
    }
    v %= m;
    while (d-- > 0)
        v = v * 10 % m;
    rt_sz(p, n, sgn, (rtn)v);
}

/* DIVIDE ... REMAINDER: dividend - (quotient cut to qs places) * divisor */
static rtd rt_drem(rtd a, rtd b, int qs)
{
    rtd q = rt_ddiv(a, b);
    if (q.s > qs)
        rt_dcut(&q, q.s - qs);
    return rt_dsub(a, rt_dmul(q, b));
}

/* ---- subscripts and reference modification ---- */

static rtn rt_ix(rtn v, rtn max)
{
    if (v < 1 || v > max)
        rt_fatal("subscript out of range");
    return v - 1;
}

static rtn rt_rs(rtn start, rtn len)
{
    if (start < 1 || start > len)
        rt_fatal("reference modification start out of range");
    return start - 1;
}

static int rt_rl(rtn start, rtn n, rtn len)
{
    if (n < 1 || start + n - 1 > len)
        rt_fatal("reference modification length out of range");
    return (int)n;
}

/* ---- MOVE ---- */

static void rt_mva(unsigned char *d, int dl, const unsigned char *s, int sl)
{
    if (sl >= dl)
        memmove(d, s, (size_t)dl);
    else {
        memmove(d, s, (size_t)sl);
        memset(d + sl, ' ', (size_t)(dl - sl));
    }
}

/* numeric DISPLAY -> alphanumeric: the digits, without the sign */
static void rt_mvna(unsigned char *d, int dl, const unsigned char *s, int sl)
{
    unsigned char t[64];
    int i;
    if (sl > 64)
        sl = 64;
    for (i = 0; i < sl; i++)
        t[i] = (unsigned char)('0' + (s[i] & 15));
    rt_mva(d, dl, t, sl);
}

/* alphanumeric -> numeric DISPLAY: an unsigned integer, right aligned */
static void rt_mvan(unsigned char *d, int dl, int sgn, const unsigned char *s,
                    int sl)
{
    int i;
    (void)sgn;
    for (i = 0; i < dl; i++) {
        int k = sl - dl + i;
        d[i] = k >= 0 ? s[k] : '0';
    }
}

/* alphanumeric -> numeric DISPLAY with s decimal places, as GnuCOBOL
   reads it: skip leading spaces, take a sign, line the digits up on the
   decimal point, and stop at the first character that is not a digit,
   space or comma */
static void rt_mvanv(unsigned char *d, int dl, int sgn, int s,
                     const unsigned char *src, int sl)
{
    const unsigned char *p = src, *e = src + sl;
    unsigned char *q = d, *qe = d + dl;
    int neg = 0, count = 0, size = dl - s, dots = 0;
    memset(d, '0', (size_t)dl);
    while (p < e && *p == ' ')
        p++;
    if (p < e && (*p == '+' || *p == '-'))
        neg = *p++ == '-';
    for (src = p; src < e && *src != '.'; src++)
        if (*src >= '0' && *src <= '9')
            count++;
    if (count < size)
        q += size - count;
    else
        while (count-- > size) {
            while (p < e && !(*p >= '0' && *p <= '9'))
                p++;
            if (p < e)
                p++;
        }
    for (; p < e && q < qe; p++) {
        if (*p >= '0' && *p <= '9')
            *q++ = *p;
        else if (*p == '.') {
            if (dots++ > 0)
                break;
        } else if (*p != ' ' && *p != ',')
            break;
    }
    if (sgn && neg && dl > 0)
        d[dl - 1] = (unsigned char)(0x70 | (d[dl - 1] & 15));
}

static void rt_fill(unsigned char *d, int dl, int c)
{
    memset(d, c, (size_t)dl);
}

static void rt_fillall(unsigned char *d, int dl, const unsigned char *s,
                       int sl)
{
    int i;
    for (i = 0; i < dl; i++)
        d[i] = s[i % sl];
}

/* ---- comparisons ---- */

static int rt_cmpa(const unsigned char *a, int al, const unsigned char *b,
                   int bl)
{
    int i, n = al > bl ? al : bl;
    for (i = 0; i < n; i++) {
        int x = i < al ? a[i] : ' ';
        int y = i < bl ? b[i] : ' ';
        if (x != y)
            return x < y ? -1 : 1;
    }
    return 0;
}

static int rt_cmpf(const unsigned char *a, int al, int c)
{
    int i;
    for (i = 0; i < al; i++)
        if (a[i] != c)
            return a[i] < c ? -1 : 1;
    return 0;
}

static int rt_cmpall(const unsigned char *a, int al, const unsigned char *s,
                     int sl)
{
    int i;
    for (i = 0; i < al; i++) {
        int y = s[i % sl];
        if (a[i] != y)
            return a[i] < y ? -1 : 1;
    }
    return 0;
}

static int rt_cmpn(rtn a, rtn b)
{
    return a < b ? -1 : a > b ? 1 : 0;
}

static int rt_isnum(const unsigned char *p, int n, int sgn)
{
    int i;
    for (i = 0; i < n; i++) {
        unsigned char c = p[i];
        if (c >= '0' && c <= '9')
            continue;
        if (sgn && i == n - 1 && c >= 'p' && c <= 'y')
            continue;
        return 0;
    }
    return 1;
}

static int rt_isalpha(const unsigned char *p, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        unsigned char c = p[i];
        if (!(c == ' ' || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            return 0;
    }
    return 1;
}

/* ---- DISPLAY ---- */

static void rt_disp(const unsigned char *p, int n)
{
    fwrite(p, 1, (size_t)n, stdout);
}

static void rt_dispsn(const unsigned char *p, int n)
{
    int i;
    putchar(n > 0 && (p[n - 1] & 0xF0) == 0x70 ? '-' : '+');
    for (i = 0; i < n; i++)
        putchar('0' + (p[i] & 15));
}

/* a numeric DISPLAY item with s decimal places: [sign] digits, with the
   decimal point in its place */
static void rt_dispd(const unsigned char *p, int n, int sgn, int s)
{
    int i;
    if (sgn)
        putchar(n > 0 && (p[n - 1] & 0xF0) == 0x70 ? '-' : '+');
    for (i = 0; i < n; i++) {
        if (i == n - s)
            putchar('.');
        putchar('0' + (p[i] & 15));
    }
}

static void rt_disps(const char *s)
{
    fputs(s, stdout);
}

static void rt_nl(void)
{
    putchar('\n');
}

/* ---- LINE SEQUENTIAL files ---- */

struct rt_file {
    const char *name;
    FILE *f;
};

static void rt_open(struct rt_file *f, const char *mode)
{
    if (f->f)
        rt_fatal("OPEN of a file that is already open");
    f->f = fopen(f->name, mode);
    if (!f->f) {
        fflush(stdout);
        fprintf(stderr, "ourobol runtime: cannot open %s\n", f->name);
        exit(70);
    }
    rt_st = 0;
}

static void rt_close(struct rt_file *f)
{
    if (f->f)
        fclose(f->f);
    f->f = 0;
    rt_st = 0;
}

/* Reads one line into the record, space-padded. A line longer than the
   record is cut, and the rest of it skipped, as GnuCOBOL does. */
static void rt_read(struct rt_file *f, unsigned char *rec, int n)
{
    int c, i = 0;
    if (!f->f)
        rt_fatal("READ of a file that is not open");
    c = getc(f->f);
    if (c == EOF) {
        rt_st = 10;
        return;
    }
    while (c != EOF && c != '\n') {
        if (i < n)
            rec[i++] = (unsigned char)c;
        c = getc(f->f);
    }
    if (i > 0 && rec[i - 1] == '\r')
        i--;
    memset(rec + i, ' ', (size_t)(n - i));
    rt_st = 0;
}

/* Writes the record without its trailing spaces, then a newline. */
static void rt_write(struct rt_file *f, const unsigned char *rec, int n)
{
    if (!f->f)
        rt_fatal("WRITE to a file that is not open");
    while (n > 0 && rec[n - 1] == ' ')
        n--;
    fwrite(rec, 1, (size_t)n, f->f);
    putc('\n', f->f);
    rt_st = 0;
}

static void rt_setst(unsigned char *p)
{
    p[0] = (unsigned char)('0' + rt_st / 10);
    p[1] = (unsigned char)('0' + rt_st % 10);
}

static void rt_stop(void)
{
    fflush(stdout);
    exit((int)rt_rc);
}

#endif
