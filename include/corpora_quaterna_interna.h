/*
 * corpora_quaterna_interna.h - PRIVATUM corporum rigidorum: quattuor
 * f32 simul
 *
 * In x86-64 instructiones SSE2 (semper adsunt), aliter structura
 * quattuor numerorum ex C puro. Utraque via eadem bita dat: singulae
 * operationes IEEE sunt, nullae in unam funduntur (issues/00650), et
 * minimum in utraque 'a < b ? a : b' est, etiam inter +0 et -0.
 *
 * Tabulae ordinatae esse non debent. Signa conferendi: bitum k pro
 * numero k.
 */

#ifndef CORPORA_QUATERNA_INTERNA_H
#define CORPORA_QUATERNA_INTERNA_H

#include "latina.h"

#if defined(_M_X64) || defined(__SSE2__)

#include <emmintrin.h>

nomen __m128 Quaterna;

interior Quaterna
_quaterna_summae (
    Quaterna p,
    Quaterna q,
    Quaterna r,
    Quaterna s)
{
    __m128 a = _mm_unpacklo_ps(p, q);    /* px qx py qy */
    __m128 b = _mm_unpacklo_ps(r, s);
    __m128 c = _mm_unpackhi_ps(p, q);    /* pz qz .. .. */
    __m128 d = _mm_unpackhi_ps(r, s);

    redde _mm_add_ps(_mm_add_ps(_mm_movelh_ps(a, b),
        _mm_movehl_ps(b, a)), _mm_movelh_ps(c, d));
}

#define QUATERNA_LEGERE(p)          _mm_loadu_ps(p)
#define QUATERNA_SCRIBERE(p, q)     _mm_storeu_ps(p, q)
#define QUATERNA_OMNIA(x)           _mm_set1_ps(x)
#define QUATERNA_ADDERE(a, b)       _mm_add_ps(a, b)
#define QUATERNA_SUBTRAHERE(a, b)   _mm_sub_ps(a, b)
#define QUATERNA_MULTIPLICARE(a, b) _mm_mul_ps(a, b)
#define QUATERNA_MINIMA(a, b)       _mm_min_ps(a, b)
#define QUATERNA_MAXIMA(a, b)       _mm_max_ps(a, b)
#define QUATERNA_MINORA(a, b) \
    ((i32)_mm_movemask_ps(_mm_cmplt_ps(a, b)))
#define QUATERNA_PARIA(a, b) \
    ((i32)_mm_movemask_ps(_mm_cmpeq_ps(a, b)))

#else

nomen structura {
    f32 e[IV];
} Quaterna;

interior Quaterna
_quaterna_legere (
    constans f32* p)
{
    Quaterna q;

    q.e[ZEPHYRUM]  = p[ZEPHYRUM];
    q.e[I]         = p[I];
    q.e[II]        = p[II];
    q.e[III]       = p[III];
    redde q;
}

interior vacuum
_quaterna_scribere (
         f32* p,
    Quaterna  q)
{
    p[ZEPHYRUM]  = q.e[ZEPHYRUM];
    p[I]         = q.e[I];
    p[II]        = q.e[II];
    p[III]       = q.e[III];
}

interior Quaterna
_quaterna_omnia (
    f32 x)
{
    Quaterna q;

    q.e[ZEPHYRUM]  = x;
    q.e[I]         = x;
    q.e[II]        = x;
    q.e[III]       = x;
    redde q;
}

interior Quaterna
_quaterna_addere (
    Quaterna a,
    Quaterna b)
{
    a.e[ZEPHYRUM]  = a.e[ZEPHYRUM] + b.e[ZEPHYRUM];
    a.e[I]         = a.e[I] + b.e[I];
    a.e[II]        = a.e[II] + b.e[II];
    a.e[III]       = a.e[III] + b.e[III];
    redde a;
}

interior Quaterna
_quaterna_subtrahere (
    Quaterna a,
    Quaterna b)
{
    a.e[ZEPHYRUM]  = a.e[ZEPHYRUM] - b.e[ZEPHYRUM];
    a.e[I]         = a.e[I] - b.e[I];
    a.e[II]        = a.e[II] - b.e[II];
    a.e[III]       = a.e[III] - b.e[III];
    redde a;
}

interior Quaterna
_quaterna_multiplicare (
    Quaterna a,
    Quaterna b)
{
    a.e[ZEPHYRUM]  = a.e[ZEPHYRUM] * b.e[ZEPHYRUM];
    a.e[I]         = a.e[I] * b.e[I];
    a.e[II]        = a.e[II] * b.e[II];
    a.e[III]       = a.e[III] * b.e[III];
    redde a;
}

interior Quaterna
_quaterna_minima (
    Quaterna a,
    Quaterna b)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        a.e[k] = a.e[k] < b.e[k] ? a.e[k] : b.e[k];
    }
    redde a;
}

interior Quaterna
_quaterna_maxima (
    Quaterna a,
    Quaterna b)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        a.e[k] = a.e[k] > b.e[k] ? a.e[k] : b.e[k];
    }
    redde a;
}

interior i32
_quaterna_minora (
    Quaterna a,
    Quaterna b)
{
    redde (i32)(a.e[ZEPHYRUM] < b.e[ZEPHYRUM])
        | ((i32)(a.e[I] < b.e[I]) << I)
        | ((i32)(a.e[II] < b.e[II]) << II)
        | ((i32)(a.e[III] < b.e[III]) << III);
}

interior i32
_quaterna_paria (
    Quaterna a,
    Quaterna b)
{
    redde (i32)(a.e[ZEPHYRUM] == b.e[ZEPHYRUM])
        | ((i32)(a.e[I] == b.e[I]) << I)
        | ((i32)(a.e[II] == b.e[II]) << II)
        | ((i32)(a.e[III] == b.e[III]) << III);
}

interior Quaterna
_quaterna_summae (
    Quaterna p,
    Quaterna q,
    Quaterna r,
    Quaterna s)
{
    Quaterna x;

    x.e[ZEPHYRUM]  = p.e[ZEPHYRUM] + p.e[I] + p.e[II];
    x.e[I]         = q.e[ZEPHYRUM] + q.e[I] + q.e[II];
    x.e[II]        = r.e[ZEPHYRUM] + r.e[I] + r.e[II];
    x.e[III]       = s.e[ZEPHYRUM] + s.e[I] + s.e[II];
    redde x;
}

#define QUATERNA_LEGERE(p)          _quaterna_legere(p)
#define QUATERNA_SCRIBERE(p, q)     _quaterna_scribere(p, q)
#define QUATERNA_OMNIA(x)           _quaterna_omnia(x)
#define QUATERNA_ADDERE(a, b)       _quaterna_addere(a, b)
#define QUATERNA_SUBTRAHERE(a, b)   _quaterna_subtrahere(a, b)
#define QUATERNA_MULTIPLICARE(a, b) _quaterna_multiplicare(a, b)
#define QUATERNA_MINIMA(a, b)       _quaterna_minima(a, b)
#define QUATERNA_MAXIMA(a, b)       _quaterna_maxima(a, b)
#define QUATERNA_MINORA(a, b)       _quaterna_minora(a, b)
#define QUATERNA_PARIA(a, b)        _quaterna_paria(a, b)

#endif

/* summae ternorum: (p.x + p.y) + p.z, et sic q, r, s; quartus numerus
 * neglegitur */
#define QUATERNA_SUMMAE(p, q, r, s) _quaterna_summae(p, q, r, s)

/* a . b, tres coordinatae quaternae: (a.x b.x + a.y b.y) + a.z b.z */
#define QUATERNA_PRODUCTUM(a_x, a_y, a_z, b_x, b_y, b_z) \
    QUATERNA_ADDERE(QUATERNA_ADDERE(QUATERNA_MULTIPLICARE(a_x, b_x), \
        QUATERNA_MULTIPLICARE(a_y, b_y)), \
        QUATERNA_MULTIPLICARE(a_z, b_z))

#endif /* CORPORA_QUATERNA_INTERNA_H */
