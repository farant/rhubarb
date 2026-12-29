/* mathematica.c - vide mathematica.h
 *
 * PAR (Par): numerus ut summa duorum f64, summum et imum, circiter
 * CVI bita. Reductiones et summae ultimae in paribus fiunt, ergo
 * rotundatio una fere manet. Omnia ex + - * / sola: additio et
 * multiplicatio f64 in norma exacte definitae sunt.
 *
 * NIHIL hic mutetur nisi porta 'bita' (probatio_mathematica.c) simul
 * mutatur: mundi conditi ab his bitis pendent. */

#include "mathematica.h"
#include <string.h>

nomen structura {
    f64 summum;
    f64 imum;
} Par;

#define QUADRANS_SUMMUM  1.5707963267948966
#define QUADRANS_IMUM    6.123233995736766e-17
#define PI_SUMMUM      3.141592653589793
#define PI_IMUM        1.2246467991473532e-16

/* pi / 2 in quattuor partes; tres primae XXXIII bitorum, ut k * pars
 * exacta sit dum k infra 2^20 */
#define QUADRANS_A       1.5707963267341256
#define QUADRANS_B       6.077100506303966e-11
#define QUADRANS_C       2.0222662487111665e-21
#define QUADRANS_D       8.4784276603689e-32
#define PER_QUADRANTEM     0.6366197723675814

/* log 2 in tres partes, duae primae XL bitorum */
#define LOG_DUO_A      0.6931471805592082
#define LOG_DUO_B      7.371002565161996e-13
#define LOG_DUO_C      5.8029889835956905e-25
#define PER_LOG_DUO    1.4426950408889634


/* ==================================================
 * Bita
 * ================================================== */

interior i64
_bita (
    f64 x)
{
    i64 b;

    memcpy(&b, &x, magnitudo(b));
    redde b;
}

interior f64
_ex_bitis (
    i64 b)
{
    f64 x;

    memcpy(&x, &b, magnitudo(x));
    redde x;
}

interior i64
_verba (
    i32 altum,
    i32 imum)
{
    redde ((i64)altum << XXXII) | (i64)imum;
}

/* 2 elevatum ad e, -1022 .. 1023 */
interior f64
_binarius (
    s32 e)
{
    redde _ex_bitis((i64)(i32)(e + 1023) << 52);
}

/* exponens binarius numeri normalis; 0 et subnormales -1023, infinita
 * et non numeri 1024 */
interior s32
_exponens (
    f64 x)
{
    redde (s32)((_bita(x) >> 52) & (i64)0x7FFUL) - 1023;
}

interior b32
_negativus (
    f64 x)
{
    redde (_bita(x) >> 63) != ZEPHYRUM;
}

interior f64
_absolutus (
    f64 x)
{
    redde _ex_bitis(_bita(x) & _verba(0x7FFFFFFFUL, 0xFFFFFFFFUL));
}

interior f64
_infinitum (
    vacuum)
{
    redde _ex_bitis(_verba(0x7FF00000UL, ZEPHYRUM));
}

interior f64
_non_numerus (
    vacuum)
{
    redde _ex_bitis(_verba(0x7FF80000UL, ZEPHYRUM));
}


/* ==================================================
 * Paria
 * ================================================== */

/* a + b exacte */
interior Par
_summa (
    f64 a,
    f64 b)
{
    Par r;
    f64 v;

    r.summum  = a + b;
    v         = r.summum - a;
    r.imum    = (a - (r.summum - v)) + (b - v);
    redde r;
}

/* a * b exacte (Dekker); |a| et |b| infra 2^990, productum supra
 * 2^-960 */
interior Par
_productum (
    f64 a,
    f64 b)
{
    constans f64 SECANS = 134217729.0;    /* 2^27 + 1 */
             Par r;
             f64 t;
             f64 a_s;
             f64 a_i;
             f64 b_s;
             f64 b_i;

    t         = SECANS * a;
    a_s       = t - (t - a);
    a_i       = a - a_s;
    t         = SECANS * b;
    b_s       = t - (t - b);
    b_i       = b - b_s;
    r.summum  = a * b;
    r.imum    = ((a_s * b_s - r.summum) + a_s * b_i + a_i * b_s)
        + a_i * b_i;
    redde r;
}

interior Par
_par (
    f64 summum,
    f64 imum)
{
    redde _summa(summum, imum);
}

interior Par
_addere (
    Par a,
    Par b)
{
    Par s = _summa(a.summum, b.summum);
    Par t = _summa(a.imum, b.imum);

    s = _summa(s.summum, s.imum + t.summum);
    redde _summa(s.summum, s.imum + t.imum);
}

interior Par
_ducere (
    Par a,
    Par b)
{
    Par p = _productum(a.summum, b.summum);

    redde _summa(p.summum, p.imum + (a.summum * b.imum
        + a.imum * b.summum));
}

interior Par
_dividere (
    Par a,
    Par b)
{
    f64 q = a.summum / b.summum;
    Par p = _productum(q, b.summum);
    f64 r = ((a.summum - p.summum) - p.imum) + a.imum - q * b.imum;

    redde _summa(q, r / b.summum);
}


/* ==================================================
 * Sinus et cosinus
 * ================================================== */

/* 2 / pi in binario: verbum k + 2 bita 32k + 1 .. 32k + 32 post
 * punctum tenet; duo verba prima nulla sunt */
hic_manens constans i32 PER_QUADRANTEM_VERBA[] = {
    0x00000000UL, 0x00000000UL, 0xA2F9836EUL, 0x4E441529UL,
    0xFC2757D1UL, 0xF534DDC0UL, 0xDB629599UL, 0x3C439041UL,
    0xFE5163ABUL, 0xDEBBC561UL, 0xB7246E3AUL, 0x424DD2E0UL,
    0x06492EEAUL, 0x09D1921CUL, 0xFE1DEB1CUL, 0xB129A73EUL,
    0xE88235F5UL, 0x2EBB4484UL, 0xE99C7026UL, 0xB45F7E41UL,
    0x3991D639UL, 0x835339F4UL, 0x9C845F8BUL, 0xBDF9283BUL,
    0x1FF897FFUL, 0xDE05980FUL, 0xEF2F118BUL, 0x5A0A6D1FUL,
    0x6D367ECFUL, 0x27CB09B7UL, 0x4F463F66UL, 0x9E5FEA2DUL,
    0x7527BAC7UL, 0xEBE5F17BUL, 0x3D0739F7UL, 0x8A5292EAUL,
    0x6BFB5FB1UL, 0x1F8D5D08UL, 0x56033046UL, 0xFC7B6BABUL
};

/* angulus INGENS (x >= 2^20) minus quadrantes integri, in numeris
 * integris (Payne et Hanek): x = m * 2^e; ex 2 / pi CXCII bita sola
 * sumuntur quae productum modulo 4 tangunt. Redde: quadrans 0 .. 3 */
interior s32
_reducere_ingentem (
    f64  x,
    Par* residuum)
{
    i64 fractio  = (_bita(x) & _verba(0x000FFFFFUL, 0xFFFFFFFFUL))
        | _verba(0x00100000UL, ZEPHYRUM);
    s32 locus     = _exponens(x) - 52 + 62;  /* bitum primum in serie:
                                              * e - 2 + LXIV */
    i32 verbum  = (i32)locus / XXXII;
    i32 motus   = (i32)locus % XXXII;
    i32 fenestra[VI];     /* [0] imum */
    i32 productum[VI];
    i64 m_imum   = fractio & (i64)0xFFFFFFFFUL;
    i64 m_altum  = fractio >> XXXII;
    i64 vectura  = ZEPHYRUM;
    Par f;
    f64 pondus;
    s32 quadrans;
    b32 inversus;
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        i64 duo = _verba(PER_QUADRANTEM_VERBA[verbum + k],
            PER_QUADRANTEM_VERBA[verbum + k + I]);

        fenestra[V - k] = (i32)((duo >> (XXXII - motus))
            & (i64)0xFFFFFFFFUL);
    }
    /* productum modulo 2^192 */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        i64 t = m_imum * (i64)fenestra[k] + vectura;

        productum[k]  = (i32)(t & (i64)0xFFFFFFFFUL);
        vectura       = t >> XXXII;
    }
    vectura = ZEPHYRUM;
    per (k = I; k < VI; k++)
    {
        i64 t = m_altum * (i64)fenestra[k - I] + (i64)productum[k]
            + vectura;

        productum[k]  = (i32)(t & (i64)0xFFFFFFFFUL);
        vectura       = t >> XXXII;
    }
    /* bita duo summa quadrans, cetera pars fracta */
    quadrans      = (s32)(productum[V] >> XXX);
    productum[V]  &= 0x3FFFFFFFUL;
    inversus      = (productum[V] & 0x20000000UL) != ZEPHYRUM;
    si (inversus)
    {
        /* 1 - pars: residuum negativum, quadrans proximus */
        vectura = I;
        per (k = ZEPHYRUM; k < VI; k++)
        {
            i64 t = (i64)(i32)(~productum[k] & 0xFFFFFFFFUL) + vectura;

            productum[k]  = (i32)(t & (i64)0xFFFFFFFFUL);
            vectura       = t >> XXXII;
        }
        productum[V]  &= 0x3FFFFFFFUL;
        quadrans      = (quadrans + I) & III;
    }
    f.summum  = 0.0;
    f.imum    = 0.0;
    pondus    = _binarius(-30);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        Par s = _summa(f.summum, (f64)productum[V - k] * pondus);

        f.summum  = s.summum;
        f.imum    += s.imum;
        pondus    *= _binarius(-32);
    }
    f          = _summa(f.summum, f.imum);
    *residuum  = _ducere(f, _par(QUADRANS_SUMMUM, QUADRANS_IMUM));
    si (inversus)
    {
        residuum->summum  = -residuum->summum;
        residuum->imum    = -residuum->imum;
    }
    redde quadrans;
}

/* x >= 0 finitus: residuum in [-pi/4, pi/4], redde quadrans 0 .. 3 */
interior s32
_reducere (
    f64  x,
    Par* residuum)
{
    Par t;
    Par u;
    f64 k;
    s32 quadrantes;

    si (x < 0.7853981633974483)
    {
        residuum->summum  = x;
        residuum->imum    = 0.0;
        redde ZEPHYRUM;
    }
    si (x >= 1048576.0)
    {
        redde _reducere_ingentem(x, residuum);
    }
    quadrantes  = (s32)(x * PER_QUADRANTEM + 0.5);
    k           = (f64)quadrantes;
    t           = _summa(x - k * QUADRANS_A, -(k * QUADRANS_B));
    u           = _summa(t.summum, -(k * QUADRANS_C));
    *residuum   = _summa(u.summum, (t.imum + u.imum) - k * QUADRANS_D);
    redde quadrantes & III;
}

/* series Tayloris: r - r^3/3! + ...; |r| <= pi/4 */
interior f64
_sinus_nucleus (
    Par r)
{
    f64 x = r.summum;
    f64 z = x * x;
    f64 p;

    p = -1.0 / 6.0 + z * (8.333333333333333e-03
        + z * (-1.984126984126984e-04
        + z * (2.7557319223985893e-06
        + z * (-2.505210838544172e-08
        + z * (1.6059043836821613e-10
        + z * (-7.647163731819816e-13
        + z * 2.8114572543455206e-15))))));
    redde x + (x * z * p + r.imum * (1.0 - 0.5 * z));
}

interior f64
_cosinus_nucleus (
    Par r)
{
    f64 x      = r.summum;
    f64 z      = x * x;
    f64 semis  = 0.5 * z;
    f64 fere   = 1.0 - semis;
    f64 p;

    p = 0.041666666666666664 + z * (-1.388888888888889e-03
        + z * (2.48015873015873e-05
        + z * (-2.755731922398589e-07
        + z * (2.08767569878681e-09
        + z * (-1.1470745597729725e-11
        + z * (4.779477332387385e-14
        + z * -1.5619206968586225e-16))))));
    redde fere + (((1.0 - fere) - semis) + (z * z * p - x * r.imum));
}

vacuum
mathematica_sinus_cosinus (
    f64  angulus,
    f64* sinus,
    f64* cosinus)
{
    Par r;
    s32 quadrans;

    si (_exponens(angulus) == 1024)
    {
        si (sinus)
        {
            *sinus = _non_numerus();
        }
        si (cosinus)
        {
            *cosinus = _non_numerus();
        }
        redde;
    }
    quadrans = _reducere(_absolutus(angulus), &r);
    si (sinus)
    {
        f64 s = (quadrans & I) ? _cosinus_nucleus(r)
            : _sinus_nucleus(r);

        si (((quadrans & II) != ZEPHYRUM) != _negativus(angulus))
        {
            s = -s;
        }
        /* infra 2^-27 series angulum ipsum dat, sed cubus eius in
         * subnormales cadere potest: angulus recta redditur */
        *sinus = _exponens(angulus) < -27 ? angulus : s;
    }
    si (cosinus)
    {
        f64 c = (quadrans & I) ? _sinus_nucleus(r)
            : _cosinus_nucleus(r);

        *cosinus = (quadrans == I || quadrans == II) ? -c : c;
    }
}

f64
mathematica_sinus (
    f64 angulus)
{
    f64 s;

    mathematica_sinus_cosinus(angulus, &s, NIHIL);
    redde s;
}

f64
mathematica_cosinus (
    f64 angulus)
{
    f64 c;

    mathematica_sinus_cosinus(angulus, NIHIL, &c);
    redde c;
}


/* ==================================================
 * Arcus tangens
 * ================================================== */

/* arcus tangens k / XVI */
hic_manens constans Par ARCUS[] = {
    { 0.0, 0.0 },
    { 0.06241880999595735, -1.5490756308295046e-18 },
    { 0.12435499454676144, -3.1253241424539383e-18 },
    { 0.18534794999569476, 4.180692268843079e-18 },
    { 0.24497866312686414, 1.0698755618734451e-17 },
    { 0.3028848683749714, -1.1010827903001369e-17 },
    { 0.35877067027057225, -2.4623815582638635e-17 },
    { 0.4124104415973873, -1.587652227770689e-17 },
    { 0.4636476090008061, 2.2698777452961687e-17 },
    { 0.5123894603107377, -2.5462781472855804e-17 },
    { 0.5585993153435624, -5.4556305485916264e-18 },
    { 0.6022873461349642, 2.950430737228402e-17 },
    { 0.6435011087932844, 1.5834785051444286e-17 },
    { 0.6823165548747481, 6.943223671560008e-18 },
    { 0.7188299996216245, -2.1478388444456983e-17 },
    { 0.7531512809621944, -2.4256934659182068e-17 },
    { 0.7853981633974483, 3.061616997868383e-17 }
};

/* arcus tangens numerator / denominator, 0 <= numerator <=
 * denominator, ambo longe a finibus f64: proximum k / XVI tollitur,
 * reliquum infra 1/31 per seriem */
interior Par
_arcus (
    f64 numerator,
    f64 denominator)
{
    s32 k      = (s32)(numerator / denominator * 16.0 + 0.5);
    f64 basis  = (f64)k / 16.0;
    Par p      = _productum(basis, denominator);
    Par q      = _productum(basis, numerator);
    Par t;
    Par r;
    f64 z;
    f64 cauda;

    p.summum  = -p.summum;
    p.imum    = -p.imum;
    t         = _dividere(_addere(_par(numerator, 0.0), p),
        _addere(_par(denominator, 0.0), q));
    z         = t.summum * t.summum;
    cauda     = t.summum * z * (-1.0 / 3.0 + z * (0.2
        + z * (-1.0 / 7.0 + z * (1.0 / 9.0 + z * (-1.0 / 11.0
        + z * (1.0 / 13.0 - z * (1.0 / 15.0)))))));
    r         = _summa(ARCUS[k].summum, t.summum);
    redde _summa(r.summum, r.imum + (ARCUS[k].imum + (t.imum + cauda)));
}

f64
mathematica_arcus_tangens (
    f64 y,
    f64 x)
{
    b32 infra     = _negativus(y);
    b32 sinister  = _negativus(x);
    f64 altitudo  = _absolutus(y);
    f64 latitudo  = _absolutus(x);
    b32 permutatum;
    f64 maior;
    f64 minor;
    Par r;
    f64 fructus;

    si (x != x || y != y)
    {
        redde _non_numerus();
    }
    /* duo infinita: diagonalis */
    si (   altitudo > 1.7976931348623157e+308
        && latitudo > 1.7976931348623157e+308)
    {
        altitudo = 1.0;
        latitudo = 1.0;
    }
    permutatum  = altitudo > latitudo;
    maior       = permutatum ? altitudo : latitudo;
    minor       = permutatum ? latitudo : altitudo;
    si (   minor            == 0.0
        || _exponens(maior) == 1024
        || _exponens(maior) - _exponens(minor) > 60)
    {
        /* angulus tam parvus ut quotus ipse sit */
        r.summum  = maior == 0.0 ? 0.0 : minor / maior;
        r.imum    = 0.0;
    }
    alioquin
    {
        si (_exponens(maior) > 500)
        {
            maior *= _binarius(-600);
            minor *= _binarius(-600);
        }
        alioquin si (_exponens(maior) < -400)
        {
            maior *= _binarius(600);
            minor *= _binarius(600);
        }
        r = _arcus(minor, maior);
    }
    si (permutatum)
    {
        r.summum  = -r.summum;
        r.imum    = -r.imum;
        r         = _addere(_par(QUADRANS_SUMMUM, QUADRANS_IMUM), r);
    }
    si (sinister)
    {
        r.summum  = -r.summum;
        r.imum    = -r.imum;
        r         = _addere(_par(PI_SUMMUM, PI_IMUM), r);
    }
    fructus = r.summum + r.imum;
    redde infra ? -fructus : fructus;
}


/* ==================================================
 * Exponentialis
 * ================================================== */

/* e elevatum ad x.summum + x.imum */
interior f64
_elevare (
    Par x)
{
    f64 k;
    s32 gradus;
    Par t;
    Par r;
    Par s;
    f64 z;
    f64 p;
    f64 fructus;

    si (x.summum > 710.0)
    {
        redde _infinitum();
    }
    si (x.summum < -746.0)
    {
        redde 0.0;
    }
    gradus  = (s32)(x.summum * PER_LOG_DUO
        + (x.summum < 0.0 ? -0.5 : 0.5));
    k = (f64)gradus;
    t = _summa(x.summum - k * LOG_DUO_A, -(k * LOG_DUO_B));
    r = _summa(t.summum, t.imum + (x.imum - k * LOG_DUO_C));
    z = r.summum;
    p       = 0.5 + z * (0.16666666666666666
        + z * (0.041666666666666664
        + z * (8.333333333333333e-03
        + z * (1.388888888888889e-03
        + z * (1.984126984126984e-04
        + z * (2.48015873015873e-05
        + z * (2.7557319223985893e-06
        + z * (2.755731922398589e-07
        + z * (2.505210838544172e-08
        + z * (2.08767569878681e-09
        + z * 1.6059043836821613e-10))))))))));
    s        = _summa(1.0, z);
    fructus  = s.summum + (s.imum + (r.imum * (1.0 + z) + z * z * p));
    /* bis multiplicatur: 2^gradus ipsum extra fines esse potest */
    si (gradus > 1000)
    {
        redde fructus * _binarius(1000) * _binarius(gradus - 1000);
    }
    si (gradus < -1000)
    {
        redde fructus * _binarius(-1000) * _binarius(gradus + 1000);
    }
    redde fructus * _binarius(gradus);
}

f64
mathematica_exponentialis (
    f64 x)
{
    Par p;

    si (x != x)
    {
        redde _non_numerus();
    }
    p.summum  = x;
    p.imum    = 0.0;
    redde _elevare(p);
}


/* ==================================================
 * Logarithmus et potentia
 * ================================================== */

/* x > 0 finitus. x = 2^k * m, m in [0.7, 1.42); s = (m - 1) / (m + 1);
 * log m = 2 (s + s^3/3 + s^5/5 + ...), termini primi in paribus:
 * error relativus circiter 2^-70 (potentia exponente usque ad 745
 * multiplicat) */
interior Par
_logarithmus (
    f64 x)
{
    hic_manens constans Par TERTIA
        = { 0.3333333333333333, 1.850371707708594e-17 };
    hic_manens constans Par QUINTA
        = { 0.2, -1.1102230246251566e-17 };
    hic_manens constans Par SEPTIMA
        = { 0.14285714285714285, 7.93016446160826e-18 };
    s32 k = ZEPHYRUM;
    f64 m;
    f64 g;
    f64 z;
    Par s;
    Par q;
    Par p;
    Par r;

    si (_exponens(x) == -1023)
    {
        x *= _binarius(54);
        k = -54;
    }
    k  += _exponens(x);
    m   = _ex_bitis((_bita(x) & _verba(0x000FFFFFUL, 0xFFFFFFFFUL))
        | _verba(0x3FF00000UL, ZEPHYRUM));
    si (m > 1.4142135623730951)
    {
        m *= 0.5;
        k++;
    }
    s = _dividere(_summa(m, -1.0), _summa(m, 1.0));
    q = _ducere(s, s);
    z = q.summum;
    /* s^9/9 et ultra: f64 satis est */
    p  = _par(z * (1.0 / 9.0 + z * (1.0 / 11.0 + z * (1.0 / 13.0
        + z * (1.0 / 15.0 + z * (1.0 / 17.0 + z * (1.0 / 19.0
        + z * (1.0 / 21.0 + z * (1.0 / 23.0 + z * (1.0 / 25.0
        + z * (1.0 / 27.0)))))))))), 0.0);
    p         = _addere(SEPTIMA, p);
    p         = _addere(QUINTA, _ducere(q, p));
    p         = _addere(TERTIA, _ducere(q, p));
    p         = _ducere(_ducere(q, s), p);
    r         = _addere(s, p);
    r.summum  *= 2.0;
    r.imum    *= 2.0;
    g         = (f64)k;
    redde _addere(_summa(g * LOG_DUO_A, g * LOG_DUO_B),
        _summa(r.summum, r.imum + g * LOG_DUO_C));
}

f64
mathematica_logarithmus (
    f64 x)
{
    Par r;

    si (x != x || x < 0.0)
    {
        redde _non_numerus();
    }
    si (x == 0.0)
    {
        redde -_infinitum();
    }
    si (_exponens(x) == 1024)
    {
        redde x;
    }
    r = _logarithmus(x);
    redde r.summum + r.imum;
}

/* 0 non integer, I impar, II par */
interior s32
_integritas (
    f64 y)
{
    f64 a = _absolutus(y);
    i64 n;

    si (a >= 9007199254740992.0)
    {
        redde II;
    }
    n = (i64)a;
    si ((f64)n != a)
    {
        redde ZEPHYRUM;
    }
    redde (n & (i64)I) ? I : II;
}

f64
mathematica_potentia (
    f64 basis,
    f64 exponens)
{
    f64 b = _absolutus(basis);
    b32 inversum;
    f64 fructus;
    Par l;
    Par p;

    si (exponens == 0.0 || basis == 1.0)
    {
        redde 1.0;
    }
    si (basis != basis || exponens != exponens)
    {
        redde _non_numerus();
    }
    inversum = _negativus(basis) && _integritas(exponens) == I;
    si (_exponens(exponens) == 1024)
    {
        si (b == 1.0)
        {
            redde 1.0;
        }
        redde (b > 1.0) == (exponens > 0.0) ? _infinitum() : 0.0;
    }
    si (b == 0.0 || _exponens(b) == 1024)
    {
        fructus = (b == 0.0) == (exponens > 0.0) ? 0.0
            : _infinitum();
        redde inversum ? -fructus : fructus;
    }
    si (basis < 0.0 && _integritas(exponens) == ZEPHYRUM)
    {
        redde _non_numerus();
    }
    si (b == 1.0 || _exponens(exponens) < -70)
    {
        fructus = 1.0;
    }
    alioquin si (_exponens(exponens) > 64)
    {
        /* |log b| >= 2^-53: extra fines certe */
        fructus = (b > 1.0) == (exponens > 0.0) ? _infinitum() : 0.0;
    }
    alioquin
    {
        l        = _logarithmus(b);
        p        = _productum(l.summum, exponens);
        p        = _summa(p.summum, p.imum + l.imum * exponens);
        fructus  = _elevare(p);
    }
    redde inversum ? -fructus : fructus;
}
