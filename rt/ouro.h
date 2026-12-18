/* ouro.h - the ourobol runtime.
 *
 * Every program that ourobol compiles includes this header and nothing else.
 * Working storage is one byte array, `ws`, laid out exactly as the COBOL
 * DATA DIVISION says. Numeric DISPLAY items are ASCII digits with the sign
 * overpunched on the last byte the GnuCOBOL way: 0x70 + digit when negative
 * ('p'..'y').
 *
 * Arithmetic is in 64-bit integers and checks every step for overflow, so an
 * intermediate result past 18 digits stops the run instead of wrapping.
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
