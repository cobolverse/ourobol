/* ouro.h - the ourobol runtime.
 *
 * Every program that ourobol compiles includes this header and nothing else.
 * Working storage is one byte array, `ws`, laid out exactly as the COBOL
 * DATA DIVISION says. Numeric DISPLAY items are ASCII digits with the sign
 * overpunched on the last byte the GnuCOBOL way: 0x70 + digit when negative
 * ('p'..'y').
 *
 * Integer arithmetic is in 128-bit integers and checks every step for
 * overflow, so an intermediate result past 38 digits stops the run instead of
 * wrapping. Arithmetic with decimal places runs on 38-digit scaled integers
 * (see "decimal arithmetic" below).
 */
#ifndef OURO_H
#define OURO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* integers, and the intermediate results of integer arithmetic: 128 bits,
   so that BINARY-DOUBLE and 18-digit items can be multiplied */
typedef __int128 rtn;
typedef unsigned __int128 rtu;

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

/* ---- numeric items ----
   The third argument of rt_gz, rt_sz and the functions like them is the
   item's format. A DISPLAY item's is its sign flag, 0 or 1. Any other
   item's is RT_P (PACKED-DECIMAL), RT_B (BINARY, COMP, COMP-4: big-endian
   and cut to its digits) or RT_N (COMP-5, BINARY-CHAR and the like:
   native byte order, cut only by its size) of its digits and sign flag.
   RT_MV marks a MOVE, which stores the absolute value in an unsigned
   RT_N item where arithmetic wraps around.

   RT_I and RT_J are items whose bytes the program never looks at (the
   compiler checks: NAT-ITEMS in ourobol.cob). They live outside ws as
   integers of 1, 2, 4 or 8 bytes, declared by RT_ITEM. RT_I stands in for
   a DISPLAY item, which can hold a minus zero (-100 cut to S99); that is
   the lowest integer, RT_MZ, here. RT_J stands in for a PACKED-DECIMAL or
   BINARY one. */
#define RT_P(d, s) (2 | (s) | ((d) << 4))
#define RT_B(d, s) (4 | (s) | ((d) << 4))
#define RT_N(d, s) (6 | (s) | ((d) << 4))
#define RT_I(d, s) (0x3000 | (s) | ((d) << 4))
#define RT_J(d, s) (0x1000 | (s) | ((d) << 4))
#define RT_MV 8
#define RT_NAT(f) ((f) & 0x1000)
#define RT_USE(f) (((f) >> 1) & 3)
#define RT_DIG(f) (((f) >> 4) & 0xFF)
#define RT_MZ(n) (-(1LL << (8 * (n) - 2)) * 2)
#define RT_ITEM(name, size) \
    static unsigned char name[size] __attribute__((aligned(8)))
#define RT_LIKELY(x) __builtin_expect(!!(x), 1)
#if defined __BYTE_ORDER__ && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define RT_LE 1
#else
#define RT_LE 0
#endif

typedef unsigned long long rt64;

/* 10 ** d, d from 0 to 19 */
static const rt64 rt_p10ut[20] = {
    1ULL, 10ULL, 100ULL, 1000ULL, 10000ULL, 100000ULL, 1000000ULL,
    10000000ULL, 100000000ULL, 1000000000ULL, 10000000000ULL,
    100000000000ULL, 1000000000000ULL, 10000000000000ULL,
    100000000000000ULL, 1000000000000000ULL, 10000000000000000ULL,
    100000000000000000ULL, 1000000000000000000ULL,
    10000000000000000000ULL
};

static inline rt64 rt_p10u(int d)
{
    return rt_p10ut[d];
}

/* v mod 10 ** d. Most values fit already, and a comparison is cheaper
   than a division; so is a 64-bit division than a 128-bit one. */
static inline rt64 rt_cut(rtu v, int d)
{
    const rt64 m = rt_p10u(d);
    if (RT_LIKELY(v < m))
        return (rt64)v;
    return v >> 64 ? (rt64)(v % m) : (rt64)v % m;
}

/* n bytes (0 to 8) as a little-endian number, and back. A read takes the
   same pieces as the write before it, so the processor can hand the
   bytes over without waiting for them to reach memory. */
static inline rt64 rt_ld(const unsigned char *p, int n)
{
#if RT_LE
    rt64 x = 0;
    unsigned a;
    unsigned short b;
    int k = 0;
    if (n == 8) {
        memcpy(&x, p, 8);
        return x;
    }
    if (n & 4) {
        memcpy(&a, p, 4);
        x = a;
        k = 4;
    }
    if (n & 2) {
        memcpy(&b, p + k, 2);
        x |= (rt64)b << (8 * k);
        k += 2;
    }
    if (n & 1)
        x |= (rt64)p[k] << (8 * k);
    return x;
#else
    rt64 x = 0;
    while (n-- > 0)
        x = x << 8 | p[n];
    return x;
#endif
}

static inline void rt_st8(unsigned char *p, int n, rt64 x)
{
#if RT_LE
    unsigned a;
    unsigned short b;
    if (n == 8) {
        memcpy(p, &x, 8);
        return;
    }
    if (n & 4) {
        a = (unsigned)x;
        memcpy(p, &a, 4);
        p += 4;
        x >>= 32;
    }
    if (n & 2) {
        b = (unsigned short)x;
        memcpy(p, &b, 2);
        p += 2;
        x >>= 16;
    }
    if (n & 1)
        *p = (unsigned char)x;
#else
    while (n-- > 0) {
        *p++ = (unsigned char)x;
        x >>= 8;
    }
#endif
}

/* The number in 8 digits, first digit in the low byte, all at once: join
   neighbours into 4 pairs, 2 fours, then the whole. A half byte that is
   not a digit (10 to 15) counts as its value, as digit by digit. */
static inline rt64 rt_undig8(rt64 x)
{
    x &= 0x0F0F0F0F0F0F0F0FULL;
    x = (x * 10 + (x >> 8)) & 0x00FF00FF00FF00FFULL;
    x = (x * 100 + (x >> 16)) & 0x0000FFFF0000FFFFULL;
    return (x * 10000 + (x >> 32)) & 0xFFFFFFFFULL;
}

/* the 8 digits of v < 10 ** 8, first digit in the low byte */
static inline rt64 rt_dig8(rt64 v)
{
    rt64 q;
    v = v / 10000 | (v % 10000) << 32;
    q = (v * 10486 >> 20) & 0x0000007F0000007FULL;
    v = q | (v - q * 100) << 16;
    q = (v * 103 >> 10) & 0x000F000F000F000FULL;
    return q | (v - q * 10) << 8;
}

/* the raw bits of an n-byte binary item, big-endian or native */
static inline rt64 rt_gbits(const unsigned char *p, int n, int big)
{
    rt64 u = rt_ld(p, n);
    return big && n > 0 ? __builtin_bswap64(u) >> (8 * (8 - n)) : u;
}

/* the value of a PACKED-DECIMAL item's first 1 to 8 bytes, big-endian in
   the high end of x: two digits a byte */
static inline rt64 rt_unpack(rt64 x)
{
    x -= 6 * (x >> 4 & 0x0F0F0F0F0F0F0F0FULL);
    x = (x >> 8 & 0x00FF00FF00FF00FFULL) * 100 + (x & 0x00FF00FF00FF00FFULL);
    x = (x >> 16 & 0x0000FFFF0000FFFFULL) * 10000
        + (x & 0x0000FFFF0000FFFFULL);
    return (x >> 32) * 100000000 + (x & 0xFFFFFFFFULL);
}

/* v < 10 ** 16 as 16 packed digits */
static inline rt64 rt_pack16(rt64 v)
{
    rt64 x[2];
    int i;
    x[0] = rt_dig8(v / 100000000);
    x[1] = rt_dig8(v % 100000000);
    for (i = 0; i < 2; i++) {
        x[i] = __builtin_bswap64(x[i]);
        x[i] = (x[i] | x[i] >> 4) & 0x00FF00FF00FF00FFULL;
        x[i] = (x[i] | x[i] >> 8) & 0x0000FFFF0000FFFFULL;
        x[i] = (x[i] | x[i] >> 16) & 0xFFFFFFFFULL;
    }
    return x[0] << 32 | x[1];
}

/* an integer outside ws, n bytes long */
static inline long long rt_geti(const unsigned char *p, int n)
{
    int i;
    short h;
    long long l;
    switch (n) {
    case 1:
        return (signed char)*p;
    case 2:
        memcpy(&h, p, 2);
        return h;
    case 4:
        memcpy(&i, p, 4);
        return i;
    default:
        memcpy(&l, p, 8);
        return l;
    }
}

static inline void rt_puti(unsigned char *p, int n, long long l)
{
    int i = (int)l;
    short h = (short)l;
    switch (n) {
    case 1:
        *p = (unsigned char)l;
        break;
    case 2:
        memcpy(p, &h, 2);
        break;
    case 4:
        memcpy(p, &i, 4);
        break;
    default:
        memcpy(p, &l, 8);
    }
}

static inline rtn rt_gzx(const unsigned char *p, int n, int f)
{
    if (RT_USE(f) == 1) {
        rt64 x, v = 0;
        int sign;
        if (n > 8) {            /* 9 or 10 bytes: 17 to 19 digits */
            v = rt_unpack(rt_gbits(p, n - 8, 1)) * 1000000000000000ULL;
            p += n - 8;
            n = 8;
        }
        x = rt_gbits(p, n, 1);
        sign = (int)(x & 15);
        v += rt_unpack(x >> 4);
        return sign == 0xD || sign == 0xB ? -(rtn)v : (rtn)v;
    } else {
        rt64 u = rt_gbits(p, n, RT_USE(f) == 2);
        if (!(f & 1))
            return (rtn)u;
        if (n < 8 && (u >> (8 * n - 1)) & 1)
            u |= ~0ULL << (8 * n);
        return (rtn)(long long)u;
    }
}

static inline void rt_szx(unsigned char *p, int n, int f, rtn v)
{
    int neg = v < 0;
    rtu w = neg ? (rtu)0 - (rtu)v : (rtu)v;
    rt64 u;
    switch (RT_USE(f)) {
    case 1:
        u = rt_cut(w, RT_DIG(f));
        neg = !(f & 1) ? 0xF : neg && u ? 0xD : 0xC;
        if (n > 8) {
            rt64 h = rt_pack16(u / 1000000000000000ULL);
            rt_st8(p, n - 8, __builtin_bswap64(h) >> (8 * (16 - n)));
            u %= 1000000000000000ULL;
            p += n - 8;
            n = 8;
        }
        u = rt_pack16(u) << 4 | (rt64)neg;
        rt_st8(p, n, __builtin_bswap64(u) >> (8 * (8 - n)));
        return;
    case 2:
        u = rt_cut(w, RT_DIG(f));
        if (neg && (f & 1))
            u = 0ULL - u;
        rt_st8(p, n, __builtin_bswap64(u) >> (8 * (8 - n)));
        return;
    default:
        if (!neg || ((f & RT_MV) && !(f & 1)))
            u = (rt64)w;
        else
            u = (rt64)v;
        rt_st8(p, n, u);
    }
}

/* an item of more than 18 digits' worth of bytes: digit by digit */
static rtn rt_gzlong(const unsigned char *p, int n, int sgn)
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

static void rt_szlong(unsigned char *p, int n, int sgn, rtn v)
{
    int i, neg = v < 0;
    rtu u = neg ? (rtu)0 - (rtu)v : (rtu)v;
    for (i = n - 1; i >= 0; i--) {
        p[i] = (unsigned char)('0' + (int)(u % 10));
        u /= 10;
    }
    if (sgn && neg && n > 0)
        p[n - 1] = (unsigned char)(0x70 | (p[n - 1] & 15));
}

static inline rtn rt_gz(const unsigned char *p, int n, int sgn)
{
    rt64 v, x;
    if (RT_NAT(sgn)) {
        long long i = rt_geti(p, n);
        if ((sgn & 0x2001) == 0x2001 && i == RT_MZ(n))
            i = 0;
        return i;
    }
    if (sgn > 1)
        return rt_gzx(p, n, sgn);
    if (n < 1 || n > 18)
        return rt_gzlong(p, n, sgn);
    if (n <= 8) {
        x = rt_ld(p, n) << (8 * (8 - n));
        v = rt_undig8(x);
    } else {
        /* the last 8 digits, the 8 before them, and the first 2 */
        x = rt_ld(p + n - 8, 8);
        v = rt_undig8(x);
        if (n <= 16)
            v += rt_undig8(rt_ld(p, n - 8) << (8 * (16 - n))) * 100000000;
        else {
            v += rt_undig8(rt_ld(p + n - 16, 8)) * 100000000;
            v += rt_undig8(rt_ld(p, n - 16) << (8 * (24 - n)))
                 * 10000000000000000ULL;
        }
    }
    return sgn && x >> 60 == 7 ? -(rtn)v : (rtn)v;
}

static inline void rt_sz(unsigned char *p, int n, int sgn, rtn v)
{
    const rt64 zeros = 0x3030303030303030ULL;
    int neg = v < 0;
    rt64 u, x;
    if (RT_NAT(sgn)) {
        long long i;
        u = rt_cut(neg ? (rtu)0 - (rtu)v : (rtu)v, RT_DIG(sgn));
        i = (long long)u;
        if ((sgn & 1) && neg)
            i = i == 0 && (sgn & 0x2000) ? RT_MZ(n) : -i;
        rt_puti(p, n, i);
        return;
    }
    if (sgn > 1) {
        rt_szx(p, n, sgn, v);
        return;
    }
    if (n < 1 || n > 18) {
        rt_szlong(p, n, sgn, v);
        return;
    }
    u = rt_cut(neg ? (rtu)0 - (rtu)v : (rtu)v, n);
    neg = sgn && neg ? 0x40 : 0;        /* '0' + 0x40 is 'p' */
    if (n <= 8) {
        x = rt_dig8(u) | zeros | (rt64)neg << 56;
        rt_st8(p, n, x >> (8 * (8 - n)));
        return;
    }
    x = rt_dig8(u % 100000000) | zeros | (rt64)neg << 56;
    u /= 100000000;
    rt_st8(p + n - 8, 8, x);
    if (n > 16) {
        x = rt_dig8(u % 100000000) | zeros;
        rt_st8(p + n - 16, 8, x);
        x = rt_dig8(u / 100000000) | zeros;
        rt_st8(p, n - 16, x >> (8 * (24 - n)));
    } else {
        x = rt_dig8(u) | zeros;
        rt_st8(p, n - 8, x >> (8 * (16 - n)));
    }
}

/* both halves of a pair fit in 64 bits, as nearly all do */
#define RT_FIT(a, b) ((a) == (long long)(a) && (b) == (long long)(b))

static inline rtn rt_add(rtn a, rtn b)
{
    rtn r;
    if (__builtin_add_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 128 bits");
    return r;
}

static inline rtn rt_sub(rtn a, rtn b)
{
    rtn r;
    if (__builtin_sub_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 128 bits");
    return r;
}

static inline rtn rt_mul(rtn a, rtn b)
{
    rtn r;
    if (RT_LIKELY(RT_FIT(a, b)))
        return (rtn)(long long)a * (long long)b;
    if (__builtin_mul_overflow(a, b, &r))
        rt_fatal("intermediate result exceeds 128 bits");
    return r;
}

static inline rtn rt_div(rtn a, rtn b)
{
    if (b == 0)
        rt_fatal("division by zero");
    if (b == -1)
        return rt_sub(0, a);
    if (RT_LIKELY(RT_FIT(a, b)))
        return (long long)a / (long long)b;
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

#define RT_E19 ((rtw)10000000000000000000ULL)

/* 10 ** k, k from 0 to 38 */
static inline rtw rt_p10(int k)
{
    return k < 20 ? (rtw)rt_p10ut[k] : RT_E19 * rt_p10ut[k - 19];
}

/* how many digits |v| has; 0 has none. The number of bits gives it to
   within one: 1233 / 4096 is just over log10(2). */
static inline int rt_ddigs(rtw v)
{
    rtu u = v < 0 ? (rtu)0 - (rtu)v : (rtu)v;
    int n;
    if (u == 0)
        return 0;
    n = u >> 64 ? 128 - __builtin_clzll((rt64)(u >> 64))
                : 64 - __builtin_clzll((rt64)u);
    n = n * 1233 >> 12;
    return n > RT_DMAX || u >= (rtu)rt_p10(n) ? n + 1 : n;
}

static inline rtd rt_dk(rtn v, int s)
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
static rtd rt_dfitslow(rtd a)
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

static inline rtd rt_dfit(rtd a)
{
    const rtw m = RT_E19 * RT_E19;
    if (RT_LIKELY(a.s >= 0 && a.s <= RT_DMAX && a.v < m && a.v > -m))
        return a;
    return rt_dfitslow(a);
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
    if (RT_LIKELY(k <= 18 && lo->v == (long long)lo->v)) {
        lo->v *= (long long)rt_p10u(k);         /* at most 37 digits */
        lo->s = hi->s;
        return;
    }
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
    if (RT_LIKELY(RT_FIT(a.v, b.v))) {          /* at most 38 digits */
        r.v = (rtw)(long long)a.v * (long long)b.v;
        r.s = a.s + b.s;
        return rt_dfit(r);
    }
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
    rtw m, d;
    int k, neg, most;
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
    /* long division until it comes out even or the quotient has 38
       digits or 38 decimal places: every quotient keeps all the digits
       that fit, so two of them line up the way GnuCOBOL's do. A step
       takes as many digits as leave the remainder within 38. */
    neg = (a.v < 0) != (b.v < 0);
    m = a.v < 0 ? -a.v : a.v;
    d = b.v < 0 ? -b.v : b.v;
    r.v = m / d;
    m -= r.v * d;
    r.s = a.s - b.s;
    most = RT_DMAX - rt_ddigs(d);
    most = most > 19 ? 19 : most < 1 ? 1 : most;
    while (m != 0 && r.s < RT_DMAX && rt_ddigs(r.v) < RT_DMAX) {
        rt64 q;
        int j = RT_DMAX - rt_ddigs(r.v);
        if (j > RT_DMAX - r.s)
            j = RT_DMAX - r.s;
        if (j > most)
            j = most;
        m *= rt_p10(j);
        q = (rt64)((rtu)m / (rtu)d);
        m -= d * q;
        if (m == 0)             /* it came out even some digits ago */
            while (q % 10 == 0 && j > 1) {
                q /= 10;
                j--;
            }
        r.v = r.v * rt_p10(j) + q;
        r.s += j;
    }
    if (neg)
        r.v = -r.v;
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
    return a.s > RT_DMAX ? 0 : a.v / rt_p10(a.s);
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
    if (sgn > 1 && RT_USE(sgn) == 3) {
        while (d-- > 0)
            v *= 10;
        rt_sz(p, n, sgn, (rtn)(long long)(unsigned long long)v);
        return;
    }
    if (d > 0 || v >= m || v <= -m)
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

/* packed or binary -> alphanumeric: its digits, without a sign */
static void rt_mvnx(unsigned char *d, int dl, const unsigned char *s, int sl,
                    int f)
{
    unsigned char t[20];
    rtn v = rt_gz(s, sl, f);
    unsigned long long u = (unsigned long long)(v < 0 ? -v : v);
    int i, k = RT_DIG(f);
    for (i = k - 1; i >= 0; i--) {
        t[i] = (unsigned char)('0' + u % 10);
        u /= 10;
    }
    rt_mva(d, dl, t, k);
}

static void rt_mvanv(unsigned char *d, int dl, int sgn, int s,
                     const unsigned char *src, int sl);

/* alphanumeric -> numeric DISPLAY: an unsigned integer, right aligned */
static void rt_mvan(unsigned char *d, int dl, int sgn, const unsigned char *s,
                    int sl)
{
    int i;
    if (sgn > 1) {
        rt_mvanv(d, dl, sgn, 0, s, sl);
        return;
    }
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
    if (sgn > 1) {
        /* packed or binary: read it as a signed DISPLAY item first */
        unsigned char t[20];
        int k = RT_DIG(sgn);
        rt_mvanv(t, k, 1, s, src, sl);
        rt_sz(d, dl, sgn | RT_MV, rt_gz(t, k, 1));
        return;
    }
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
    int n = al < bl ? al : bl;
    int c = memcmp(a, b, (size_t)n);
    if (c)
        return c < 0 ? -1 : 1;
    for (; n < al; n++)         /* the longer one against spaces */
        if (a[n] != ' ')
            return a[n] < ' ' ? -1 : 1;
    for (; n < bl; n++)
        if (b[n] != ' ')
            return b[n] > ' ' ? -1 : 1;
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
    if (sgn > 1) {
        if (RT_USE(sgn) != 1)   /* RT_I too: it only ever held numbers */
            return 1;
        for (i = 0; i < n; i++) {
            int hi = p[i] >> 4, lo = p[i] & 15;
            if (hi > 9)
                return 0;
            if (i < n - 1 ? lo > 9
                          : (sgn & 1) ? lo < 0xC || lo == 0xE : lo != 0xF)
                return 0;
        }
        return 1;
    }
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

/* ---- STRING, UNSTRING, INSPECT ---- */

static int rt_ovf;          /* the last STRING or UNSTRING overflowed */

/* a figurative constant as one byte: SPACE is rt_fb(32) */
static const unsigned char *rt_fb(int c)
{
    static unsigned char b[256];
    b[c] = (unsigned char)c;
    return &b[c];
}

/* is the pattern d here? Its first byte rarely matches, so look at that
   before calling memcmp */
static inline int rt_at(const unsigned char *s, const unsigned char *d,
                        int dl)
{
    return *s == *d && (dl == 1 || memcmp(s, d, (size_t)dl) == 0);
}

static int rt_find(const unsigned char *s, int sl, const unsigned char *d,
                   int dl)
{
    int i;
    if (dl <= 0)
        return -1;
    for (i = 0; i + dl <= sl; i++)
        if (rt_at(s + i, d, dl))
            return i;
    return -1;
}

/* STRING: rt_ssb sets up the receiving item and pointer, rt_ssq queues
   a sending item, rt_ssd sends the queued items, each up to its first
   delimiter (or whole, DELIMITED BY SIZE, when dl < 0) */
static unsigned char *rt_sdst;
static int rt_sdl, rt_sqn;
static rtn rt_ssp;
static const unsigned char *rt_sq[64];
static int rt_sql[64];

static void rt_ssb(unsigned char *d, int dl, rtn p)
{
    rt_sdst = d;
    rt_sdl = dl;
    rt_ssp = p;
    rt_sqn = 0;
    rt_ovf = p < 1 || p > dl;
}

static void rt_ssq(const unsigned char *s, int sl)
{
    if (rt_sqn == 64)
        rt_fatal("STRING with more than 64 sending items");
    rt_sq[rt_sqn] = s;
    rt_sql[rt_sqn++] = sl;
}

static void rt_ssd(const unsigned char *d, int dl)
{
    int i, k;
    for (i = 0; i < rt_sqn; i++) {
        int n = rt_sql[i];
        if (dl >= 0) {
            int at = rt_find(rt_sq[i], n, d, dl);
            if (at >= 0)
                n = at;
        }
        for (k = 0; k < n && !rt_ovf; k++) {
            if (rt_ssp > rt_sdl) {
                rt_ovf = 1;
                break;
            }
            rt_sdst[rt_ssp - 1] = rt_sq[i][k];
            rt_ssp++;
        }
    }
    rt_sqn = 0;
}

/* UNSTRING: rt_usclr and rt_usd set up the delimiters, rt_usb the
   sending item and pointer; each rt_usn finds the next field (rt_usf,
   rt_usfl) and the delimiter that ended it (rt_usdp, rt_usdl) for one
   receiving item, and rt_use sets rt_ovf when characters are left */
static const unsigned char *rt_us, *rt_usf, *rt_usdp;
static int rt_usl, rt_usfl, rt_usdl, rt_udn;
static rtn rt_usp, rt_ust;
static const unsigned char *rt_ud[32];
static int rt_udl[32], rt_uda[32];

static void rt_usclr(void)
{
    rt_udn = 0;
}

static void rt_usd(const unsigned char *d, int dl, int all)
{
    if (rt_udn == 32)
        rt_fatal("UNSTRING with more than 32 delimiters");
    rt_ud[rt_udn] = d;
    rt_udl[rt_udn] = dl;
    rt_uda[rt_udn++] = all;
}

static void rt_usb(const unsigned char *s, int sl, rtn p)
{
    rt_us = s;
    rt_usl = sl;
    rt_usp = p;
    rt_ust = 0;
    rt_ovf = p < 1 || p > sl;
}

static int rt_usn(void)
{
    int start, i, j;
    if (rt_ovf || rt_usp > rt_usl)
        return 0;
    start = (int)rt_usp - 1;
    for (i = start; i < rt_usl; i++)
        for (j = 0; j < rt_udn; j++) {
            int dl = rt_udl[j], next;
            if (dl <= 0 || i + dl > rt_usl
                || !rt_at(rt_us + i, rt_ud[j], dl))
                continue;
            rt_usf = rt_us + start;
            rt_usfl = i - start;
            rt_usdp = rt_ud[j];
            rt_usdl = dl;
            next = i + dl;
            if (rt_uda[j])
                while (next + dl <= rt_usl
                       && memcmp(rt_us + next, rt_ud[j], (size_t)dl) == 0)
                    next += dl;
            rt_usp = next + 1;
            rt_ust++;
            return 1;
        }
    rt_usf = rt_us + start;
    rt_usfl = rt_usl - start;
    rt_usdp = rt_us;
    rt_usdl = 0;
    rt_usp = rt_usl + 1;
    rt_ust++;
    return 1;
}

static void rt_use(void)
{
    if (!rt_ovf && rt_usp <= rt_usl)
        rt_ovf = 1;
}

/* INSPECT: rt_ib names the item, rt_it adds a TALLYING phrase and rt_ir
   a REPLACING phrase (kind 0 CHARACTERS, 1 ALL, 2 LEADING, 3 FIRST, each
   with its BEFORE and AFTER INITIAL operands, 0 when absent), and
   rt_irun runs the tallying, then the replacing, left to right */
struct rt_iop {
    int kind, rep, pl, rl, lo, hi, live;
    const unsigned char *p, *r;
    unsigned char *c;
    int cl, cf, cs;
    rtn n;
};
static struct rt_iop rt_io[32];
static int rt_ion;
static unsigned char *rt_ip;
static int rt_ipl;

static void rt_ib(unsigned char *p, int pl)
{
    rt_ip = p;
    rt_ipl = pl;
    rt_ion = 0;
}

/* the part of the item between AFTER INITIAL a and BEFORE INITIAL b */
static void rt_irange(int *lo, int *hi, const unsigned char *b, int bl,
                      const unsigned char *a, int al)
{
    *lo = 0;
    *hi = rt_ipl;
    if (a) {
        int at = rt_find(rt_ip, rt_ipl, a, al);
        *lo = at < 0 ? rt_ipl : at + al;
    }
    if (b) {
        int at = rt_find(rt_ip + *lo, rt_ipl - *lo, b, bl);
        if (at >= 0)
            *hi = *lo + at;
    }
}

static struct rt_iop *rt_iadd(int kind, const unsigned char *p, int pl,
                              const unsigned char *b, int bl,
                              const unsigned char *a, int al)
{
    struct rt_iop *o;
    if (rt_ion == 32)
        rt_fatal("INSPECT with more than 32 phrases");
    o = &rt_io[rt_ion++];
    memset(o, 0, sizeof *o);
    o->kind = kind;
    o->p = p;
    o->pl = kind == 0 ? 1 : pl;
    rt_irange(&o->lo, &o->hi, b, bl, a, al);
    return o;
}

static void rt_it(unsigned char *c, int cl, int cf, int cs, int kind,
                  const unsigned char *p, int pl, const unsigned char *b,
                  int bl, const unsigned char *a, int al)
{
    struct rt_iop *o = rt_iadd(kind, p, pl, b, bl, a, al);
    o->c = c;
    o->cl = cl;
    o->cf = cf;
    o->cs = cs;
}

static void rt_ir(int kind, const unsigned char *p, int pl,
                  const unsigned char *r, int rl, const unsigned char *b,
                  int bl, const unsigned char *a, int al)
{
    struct rt_iop *o = rt_iadd(kind, p, pl, b, bl, a, al);
    o->rep = 1;
    o->r = r;
    o->rl = rl;
}

static void rt_ipass(int rep)
{
    int i = 0, k, j, ops = 0, one = 0;
    for (k = 0; k < rt_ion; k++) {
        rt_io[k].live = 1;
        if (rt_io[k].rep == rep) {
            ops++;
            one = k;
        }
    }
    if (ops == 0)
        return;
    if (ops == 1 && rt_io[one].kind == 1) {     /* one ALL: no rivals */
        struct rt_iop *o = &rt_io[one];
        for (i = o->lo; i + o->pl <= o->hi; i += o->pl) {
            const unsigned char *at = memchr(rt_ip + i, o->p[0],
                                    (size_t)(o->hi - o->pl + 1 - i));
            if (!at)
                return;
            i = (int)(at - rt_ip);
            if (!rt_at(at, o->p, o->pl)) {
                i -= o->pl - 1;         /* on to the next byte */
                continue;
            }
            o->n++;
            for (j = 0; rep && j < o->pl; j++)
                rt_ip[i + j] = o->r[o->rl == o->pl ? j : 0];
        }
        return;
    }
    while (i < rt_ipl) {
        int hit = -1;
        for (k = 0; k < rt_ion && hit < 0; k++) {
            struct rt_iop *o = &rt_io[k];
            if (o->rep != rep || !o->live || i < o->lo || i >= o->hi)
                continue;
            if (o->kind == 0 || (i + o->pl <= o->hi
                                 && rt_at(rt_ip + i, o->p, o->pl)))
                hit = k;
            else if (o->kind == 2)
                o->live = 0;
        }
        if (hit < 0) {
            i++;
            continue;
        }
        for (j = 0; j < rt_ion; j++)
            if (j != hit && rt_io[j].kind == 2 && i >= rt_io[j].lo
                && i < rt_io[j].hi)
                rt_io[j].live = 0;
        {
            struct rt_iop *o = &rt_io[hit];
            if (rep) {
                for (j = 0; j < o->pl; j++)
                    rt_ip[i + j] = o->r[o->rl == o->pl ? j : 0];
            } else
                o->n++;
            if (o->kind == 3)
                o->live = 0;
            i += o->pl;
        }
    }
}

static void rt_irun(void)
{
    int k, s;
    rt_ipass(0);
    for (k = 0; k < rt_ion; k++)
        if (!rt_io[k].rep) {
            rtn n = rt_io[k].n;
            for (s = 0; s < rt_io[k].cs; s++)
                n = rt_mul(n, 10);
            rt_sz(rt_io[k].c, rt_io[k].cl, rt_io[k].cf,
                  rt_add(rt_gz(rt_io[k].c, rt_io[k].cl, rt_io[k].cf), n));
        }
    rt_ipass(1);
}

/* INSPECT ... CONVERTING f TO t (kind is unused) */
static void rt_icv(int kind, const unsigned char *f, int fl,
                   const unsigned char *t, int tl, const unsigned char *b,
                   int bl, const unsigned char *a, int al)
{
    int lo, hi, i, k;
    (void)kind;
    rt_irange(&lo, &hi, b, bl, a, al);
    for (i = lo; i < hi; i++)
        for (k = 0; k < fl; k++)
            if (rt_ip[i] == f[k]) {
                rt_ip[i] = t[tl == fl ? k : 0];
                break;
            }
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
    if (sgn > 1) {
        /* packed or binary: as many digits as its PICTURE, or for COMP-5
           and the like as many as its size can hold */
        char t[24];
        rtn v = rt_gz(p, n, sgn);
        int neg = (sgn & 1) && v < 0;
        unsigned long long u = !(sgn & 1) && RT_USE(sgn) == 3
            ? rt_gbits(p, n, 0)
            : (unsigned long long)(neg ? -v : v);
        int k = RT_USE(sgn) != 3 ? RT_DIG(sgn)
                : n == 1 ? 3 : n == 2 ? 5 : n == 4 ? 10 : 20;
        if (RT_NAT(sgn)) {      /* a minus zero shows its sign */
            neg = rt_geti(p, n) < 0;
        }
        if (sgn & 1)
            putchar(neg ? '-' : '+');
        for (i = k - 1; i >= 0; i--) {
            t[i] = (char)('0' + u % 10);
            u /= 10;
        }
        for (i = 0; i < k; i++) {
            if (i == k - s)
                putchar('.');
            putchar(t[i]);
        }
        return;
    }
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
    char dyn[256];   /* ASSIGN TO a data item: its text at OPEN */
};

/* ASSIGN TO data-item: the file name is the item's text, without its
   trailing spaces, when the file is opened. */
static void rt_fname(struct rt_file *f, const unsigned char *p, int n)
{
    while (n > 0 && (p[n - 1] == ' ' || p[n - 1] == 0))
        n--;
    if (n > (int)sizeof f->dyn - 1)
        n = (int)sizeof f->dyn - 1;
    memcpy(f->dyn, p, (size_t)n);
    f->dyn[n] = 0;
    f->name = f->dyn;
}

/* GnuCOBOL's file name mapping. A name without a slash or a period
   (ASSIGN TO PRTLINE, the usual DD name) is looked up in the
   environment as DD_name, dd_name and name; then a name still without
   a slash goes in the directory COB_FILE_PATH, when that is set. */
static const char *rt_mapname(const char *src, char *buf, size_t n)
{
    const char *p, *path;
    if (strchr(src, '/'))
        return src;
    if (!strchr(src, '.')) {
        snprintf(buf, n, "DD_%s", src);
        if ((p = getenv(buf)) && *p)
            src = p;
        else {
            snprintf(buf, n, "dd_%s", src);
            if ((p = getenv(buf)) && *p)
                src = p;
            else if ((p = getenv(src)) && *p)
                src = p;
        }
    }
    path = getenv("COB_FILE_PATH");
    if (path && *path && !strchr(src, '/')) {
        snprintf(buf, n, "%s/%s", path, src);
        return buf;
    }
    return src;
}

static void rt_open(struct rt_file *f, const char *mode)
{
    char buf[1024];
    const char *name;
    if (f->f)
        rt_fatal("OPEN of a file that is already open");
    name = rt_mapname(f->name, buf, sizeof buf);
    f->f = fopen(name, mode);
    if (!f->f) {
        fflush(stdout);
        fprintf(stderr, "ourobol runtime: cannot open %s\n", name);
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
