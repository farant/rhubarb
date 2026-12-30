/* terrenum_tofi_loca.c - vide terrenum_tofi_loca.h */
#include "terrenum_tofi_loca.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define RIVUS_CURSUS    811u
#define RIVUS_LATI      821u
#define RIVUS_PLANITIEI 823u
#define RIVUS_GRADUS    827u
#define RIVUS_FUNDI       829u

#define PLANITIES       31.0f    /* supra aquam */
#define IMUM            1.3f
#define LATA_DIMIDIA        11.0f    /* vallis dimidia in imo */
#define PARIES          1.4f     /* latitudo parietis in solo */
/* lingua: cacumen ad z = 0, ad septentrionem -z */
#define LINGUA_VENTER   46.0f    /* semidistantia vallium ad ventrem */
#define LINGUA_CERVIX   19.0f

/* mons: altitudines supra aquam, mensurae in solo */
#define MONS_SUMMUS     47.0f
#define MONS_PES        21.0f    /* linea fontium */
#define MONS_CAMPUS     2.6f     /* planities infra clivos */
#define MONS_RADIUS     66.0f
#define MONS_LONGIOR    1.3f     /* ad orientem et occidentem */
#define MONS_CLIVI      120.0f
#define ASCENSUS        58.0f
#define ASCENSUS_SEMI   4.5f
#define RIVI_FINIS      128.0f
#define STAGNI_RADIUS   9.0f
#define CIRCULUS        6.2831853f

/* cava: ostium ad meridiem (z = CAVAE_OSTIUM), iter ad -z ascendit */
#define CAVAE_OSTIUM    30.0f
#define CAVAE_SUMMUM    37.0f
#define CAVAE_CAMPUS    3.0f
#define CAVAE_SEMI      3.5f
#define CAVAE_PLANA     120.0f   /* iter fere planum, altissimum */
#define CAVAE_LONGA     250.0f   /* hic planitiem attingit */

/* coni: vallis lata circa z = 0, utrimque in vallem coit */
#define CONORUM_STRATUM 29.0f    /* pilei, supra aquam */
#define CONORUM_SUMMUM  30.5f
#define CONORUM_CAMPUS  3.4f
#define CONORUM_VALLIS   12.0f
#define CONORUM_LATA    66.0f
#define CONORUM_CELLA   21.0f
#define RIVUS_CONORUM   839u

/* loca (indices ponderum) */
#define LOCUS_AGRI      ZEPHYRUM
#define LOCUS_UDUS      I
#define LOCUS_VIAE      II

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus valoris lenis, -1 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 i = (s32)floor((f64)x);
    s32 k = (s32)floor((f64)z);
    f32 u = x - (f32)i;
    f32 v = z - (f32)k;
    f32 a = _fortuna(i, k, rivus, semen);
    f32 b = _fortuna(i + I, k, rivus, semen);
    f32 d = _fortuna(i, k + I, rivus, semen);
    f32 e = _fortuna(i + I, k + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde 2.0f * (a + (d - a) * v) - 1.0f;
}

/* linea media vallis: x ad z datum. @latus: -1 occidens, 1 oriens */
interior f32
_cursus (
    constans TerrenumTofiLocus* l,
                           f32  z,
                           f32  latus)
{
    f32 x = 24.0f * _strepitus(z / 95.0f, 0.5f, RIVUS_CURSUS, l->semen)
        + 7.0f * _strepitus(z / 33.0f, 7.5f, RIVUS_CURSUS, l->semen);
    f32 t = -z;

    si (l->genus == TERRENUM_TOFI_LINGUA && t > 0.0f)
    {
        /* divergunt, ad cervicem redeunt, iterum recedunt */
        f32 semi = LINGUA_VENTER * _gradatio(0.0f, 90.0f, t)
            - (LINGUA_VENTER - LINGUA_CERVIX)
                * _gradatio(110.0f, 185.0f, t)
            + 50.0f * _gradatio(200.0f, 300.0f, t);

        /* vallis utraque suum flexum habet, extra cervicem */
        x  = x * (1.0f - _gradatio(0.0f, 90.0f, t)) + latus * (semi
            + 5.0f * _gradatio(20.0f, 60.0f, t)
                * (1.0f - _gradatio(120.0f, 170.0f, t)
                    + _gradatio(210.0f, 250.0f, t))
                * _strepitus(z / 30.0f, latus * 3.0f + 20.5f,
                    RIVUS_CURSUS, l->semen));
    }
    redde x;
}

/* distantia fere a linea media vallis; signum: ad orientem supra 0 */
interior f32
_a_cursu (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32  latus)
{
    f32 medium  = _cursus(l, z, latus);
    f32 clivus  = 0.5f * (_cursus(l, z + 1.0f, latus)
        - _cursus(l, z - 1.0f, latus));

    redde (x - medium) / (f32)sqrt((f64)(1.0f + clivus * clivus));
}

/* vallis proxima: distantia signata */
interior f32
_proxima (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 a = _a_cursu(l, x, z, -1.0f);
    f32 b;

    si (l->genus != TERRENUM_TOFI_LINGUA || z >= 0.0f)
    {
        redde a;
    }
    b = _a_cursu(l, x, z, 1.0f);
    redde (a < 0.0f ? -a : a) < (b < 0.0f ? -b : b) ? a : b;
}


/* ==================================================
 * Mons
 * ================================================== */

/* radius tabulae ad angulum, mensura x contracta */
interior f32
_montis_radius (
    constans TerrenumTofiLocus* l,
                           f32  angulus)
{
    f32 a = (f32)cos((f64)angulus);
    f32 b = (f32)sin((f64)angulus);

    redde MONS_RADIUS * (1.0f + 0.13f * _strepitus(1.6f * a + 40.5f,
        1.6f * b + 9.5f, RIVUS_LATI, l->semen)
        + 0.05f * _strepitus(5.0f * a + 60.5f, 5.0f * b + 9.5f,
            RIVUS_LATI, l->semen));
}

/* distantia ab ora tabulae: intus supra 0 */
interior f32
_montis_ora (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 u = x / MONS_LONGIOR;
    f32 r = (f32)sqrt((f64)(u * u + z * z));

    redde _montis_radius(l, r > 0.01f ? (f32)atan2((f64)z, (f64)u)
        : 0.0f) - r;
}

/* clivi et campus, sine rivis */
interior f32
_montis_clivus (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32  ora)
{
    f32 t = _maior(0.0f, _minor(1.0f, -ora / MONS_CLIVI));
    f32 s = 1.0f - t;

    /* concavus: summus clivus circa 0.27 */
    redde MONS_CAMPUS + (MONS_PES - MONS_CAMPUS) * s * (0.45f + 0.55f
        * s) + 1.1f * _strepitus(x / 41.0f, z / 41.0f, RIVUS_FUNDI,
            l->semen) * _gradatio(0.0f, 0.2f, t);
}

interior f32
_rivi_angulus (
    constans TerrenumTofiLocus* l,
                           i32  k)
{
    /* rivi circum montem; ad meridiem (+z) ascensus vacuus manet */
    redde CIRCULUS * (0.25f + ((f32)k + 0.8f + 0.4f * _fortuna((s32)k,
        ZEPHYRUM, RIVUS_GRADUS, l->semen))
            / (f32)(TERRENUM_TOFI_RIVI + I));
}

/* punctum rivi tam longe ab ora tabulae */
interior vacuum
_rivi_punctum (
    constans TerrenumTofiLocus* l,
                           i32  k,
                           f32  via,
                           f32* x,
                           f32* z)
{
    f32 a = _rivi_angulus(l, k);
    f32 r;

    r   = _montis_radius(l, a) + via;
    a   += 7.0f * _gradatio(4.0f, 40.0f, via) * _strepitus(via / 26.0f,
        (f32)k * 3.0f + 0.5f, RIVUS_CURSUS, l->semen) / r;
    /* flexus breves: ripae rectae fossam manu factam monstrarent */
    a   += 1.5f * _gradatio(8.0f, 16.0f, via) * _strepitus(via / 7.5f,
        (f32)k * 3.0f + 90.5f, RIVUS_CURSUS, l->semen) / r;
    *x = r * (f32)cos((f64)a) * MONS_LONGIOR;
    *z = r * (f32)sin((f64)a);
}

/* quam longe a rivo proximo et stagno eius. via: ab ora deorsum */
interior f32
_a_rivo (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32  via,
                           f32* stagnum)
{
    f32 proxima = 1000.0f;
    i32 k;

    *stagnum = 1000.0f;
    per (k = ZEPHYRUM; k < TERRENUM_TOFI_RIVI; k++)
    {
        f32 a_x;
        f32 a_z;
        f32 b_x;
        f32 b_z;
        f32 d;
        f32 q;

        _rivi_punctum(l, k, RIVI_FINIS, &a_x, &a_z);
        d = (f32)sqrt((f64)((x - a_x) * (x - a_x) + (z - a_z)
            * (z - a_z)));
        *stagnum = _minor(*stagnum, d);
        si (via < 0.0f || via > RIVI_FINIS)
        {
            perge;
        }
        /* distantia a recta tangente ad eandem viam */
        _rivi_punctum(l, k, via, &a_x, &a_z);
        _rivi_punctum(l, k, via + 1.0f, &b_x, &b_z);
        b_x  -= a_x;
        b_z  -= a_z;
        q    = (f32)sqrt((f64)(b_x * b_x + b_z * b_z));
        si ((x - a_x) * a_x + (z - a_z) * a_z < -0.5f * (a_x * a_x
            + a_z * a_z))
        {
            perge;    /* ex altera parte montis */
        }
        d        = ((x - a_x) * b_z - (z - a_z) * b_x) / q;
        proxima  = _minor(proxima, d < 0.0f ? -d : d);
    }
    redde proxima;
}

#define RIVI_ALTUM   0.95f    /* alveus sub clivo */
#define RIVI_LIBRA   0.60f    /* aqua sub clivo */

#define FONTIS_VIA   7.0f     /* medium stagnelli unde aqua oritur */
#define FONTIS_RADIUS 2.4f
#define FONTIS_PUNCTA VIII

/* rivi dimidium in loco: alibi angustius, alibi latius */
interior f32
_rivi_latum (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    redde 1.15f * (1.0f + 0.4f * _strepitus(x / 4.5f, z / 4.5f,
        RIVUS_LATI + II, l->semen));
}

/* quam longe a medio fontis proximi, et medium eius */
interior f32
_a_fonte (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32* medium_x,
                           f32* medium_z)
{
    f32 optima = 1.0e6f;
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_TOFI_RIVI; k++)
    {
        f32 a;
        f32 b;
        f32 d;

        _rivi_punctum(l, k, FONTIS_VIA, &a, &b);
        d = (x - a) * (x - a) + (z - b) * (z - b);
        si (d < optima)
        {
            optima     = d;
            *medium_x  = a;
            *medium_z  = b;
        }
    }
    redde (f32)sqrt((f64)optima);
}

/*
 * clivi cum stagnis et planitie fontis, SINE alveo: libra aquae
 * ubique RIVI_LIBRA infra hanc est. ora infra 0 (extra tabulam).
 * *aqua: ab ora aquae, infra 0 in aqua (rivo aut fonte)
 */
interior f32
_montis_solum (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32  ora,
                           f32* aqua)
{
    f32 via  = -ora;
    f32 h    = _montis_clivus(l, x, z, ora);
    f32 a    = 0.0f;
    f32 b    = 0.0f;
    f32 stagnum;
    f32 rivus;
    f32 fons;

    *aqua = 1000.0f;
    si (via > RIVI_FINIS + 3.0f * STAGNI_RADIUS)
    {
        redde h;
    }
    rivus  = _a_rivo(l, x, z, via, &stagnum);
    fons   = _a_fonte(l, x, z, &a, &b);
    si (fons < 6.0f)
    {
        /* aqua fontis plana est: solum quoque circa eum */
        f32 planum = _montis_clivus(l, a, b, _montis_ora(l, a, b));

        h += (planum - h) * (1.0f - _gradatio(FONTIS_RADIUS + 0.4f,
            5.0f, fons));
    }
    h     = -1.3f + (h + 1.3f) * _gradatio(STAGNI_RADIUS - 6.0f,
        STAGNI_RADIUS + 9.0f, stagnum);
    fons  -= FONTIS_RADIUS * (1.0f + 0.18f * _strepitus(x / 2.6f,
        z / 2.6f, RIVUS_LATI + II, l->semen));
    *aqua = via < FONTIS_VIA ? fons
        : _minor(fons, rivus - _rivi_latum(l, x, z));
    redde h;
}

interior f32
_montis_altitudo (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 ora = _montis_ora(l, x, z);
    f32 summa;
    f32 h;
    f32 aqua;

    si (ora > 0.0f)
    {
        f32 latus = x - 5.0f * _strepitus(z / 27.0f, 5.5f,
            RIVUS_CURSUS, l->semen);

        summa  = MONS_SUMMUS + 1.8f * _strepitus(x / 45.0f, z / 45.0f,
            RIVUS_PLANITIEI, l->semen);
        h      = MONS_PES + (summa - MONS_PES) * _gradatio(0.0f,
            PARIES, ora);
        latus  = latus < 0.0f ? -latus : latus;
        si (z > 0.0f && ora < ASCENSUS && latus < ASCENSUS_SEMI + 2.0f)
        {
            f32 via = MONS_PES + (summa - MONS_PES) * ora / ASCENSUS;

            h = _minor(h, via + (h - via) * _gradatio(ASCENSUS_SEMI,
                ASCENSUS_SEMI + PARIES, latus));
        }
        redde h;
    }
    h = _montis_solum(l, x, z, ora, &aqua);
    /* ad oram aquae solum in libra eius est (RIVI_LIBRA infra clivum),
     * ripa lenis foras ascendit */
    redde h - RIVI_ALTUM * (1.0f - _gradatio(-1.0f, 1.6f, aqua))
        * _gradatio(2.0f, 4.0f, -ora) * _gradatio(-0.4f, 0.8f, h);
}

/* aqua quae in puncto stat (TerrenumFundamentum.aqua): iuxta rivum
 * libra eius, ne herbae in aqua crescant; aliter aqua regionis */
interior f32
_aqua_loci (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumTofiLocus* l   = (constans TerrenumTofiLocus*)
        datum;
                           f32 ora = _montis_ora(l, x, z);
                           f32 rivus;
                           f32 h;

    si (ora > -2.0f || ora < -RIVI_FINIS)
    {
        redde l->aqua;
    }
    h = _montis_solum(l, x, z, ora, &rivus);
    si (rivus > 1.0f)
    {
        redde l->aqua;
    }
    redde l->aqua + _maior(0.0f, h - RIVI_LIBRA);
}

i32
terrenum_tofi_loci_rivus (
    constans TerrenumTofiLocus* locus,
                           i32  rivus,
              TerrenumTofiFons* exitus)
{
    f32 prior = 1.0e6f;
    f32 aqua;
    i32 k;

    si (   !locus || !exitus || locus->genus != TERRENUM_TOFI_MONS
        || rivus >= TERRENUM_TOFI_RIVI)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TOFI_RIVI_PUNCTA; k++)
    {
        TerrenumTofiFons* p    = &exitus[k];
                     f32  via;
                     f32  semi;

        si (k < FONTIS_PUNCTA)
        {
            /* fons rotundus: puncta in circulo, latitudo chorda */
            f64 a = (f64)k / (f64)(FONTIS_PUNCTA - I) * 1.9;

            via   = FONTIS_VIA - 1.25f * FONTIS_RADIUS * (f32)cos(a);
            semi  = 1.25f * FONTIS_RADIUS * (f32)sin(a);
        }
        alioquin
        {
            /* iuxta fontem puncta densa: ibi solum curvum est */
            via   = (f32)(k - FONTIS_PUNCTA + I)
                / (f32)(TERRENUM_TOFI_RIVI_PUNCTA - FONTIS_PUNCTA);
            via   = FONTIS_VIA + 1.2f + (RIVI_FINIS - FONTIS_VIA - 5.2f)
                * via * (0.3f + 0.7f * via);
            semi  = 0.0f;
        }

        _rivi_punctum(locus, rivus, via, &p->x, &p->z);
        p->libra     = _maior(0.0f, _montis_solum(locus, p->x, p->z,
            _montis_ora(locus, p->x, p->z), &aqua) - RIVI_LIBRA);
        /* aqua numquam ascendit */
        p->libra  = _minor(p->libra, prior);
        prior     = p->libra;
        p->libra  += locus->aqua;
        /* paulo latior alveo: margo sub ripam exit */
        p->latitudo  = 2.0f * _maior(k == ZEPHYRUM ? 0.1f : semi,
            k < FONTIS_PUNCTA / II ? 0.1f
                : 1.35f * _rivi_latum(locus, p->x, p->z));
    }
    redde TERRENUM_TOFI_RIVI_PUNCTA;
}


/* ==================================================
 * Cava
 * ================================================== */

interior f32
_cavae_medium (
    constans TerrenumTofiLocus* l,
                           f32  z)
{
    redde 13.0f * _strepitus(z / 52.0f, 70.5f, RIVUS_CURSUS, l->semen)
        + 3.5f * _strepitus(z / 19.0f, 80.5f, RIVUS_CURSUS, l->semen);
}

/* distantia a media via */
interior f32
_a_cava (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 clivus  = 0.5f * (_cavae_medium(l, z + 1.0f)
        - _cavae_medium(l, z - 1.0f));
    f32 d       = (x - _cavae_medium(l, z))
        / (f32)sqrt((f64)(1.0f + clivus * clivus));

    redde d < 0.0f ? -d : d;
}

/* ab ora planitiei: supra 0 in planitie */
interior f32
_cavae_ora (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    redde CAVAE_OSTIUM - z + 9.0f * _strepitus(x / 40.0f, 12.5f,
        RIVUS_LATI, l->semen) + 2.0f * _strepitus(x / 13.0f, 15.5f,
            RIVUS_LATI, l->semen);
}

interior f32
_cavae_altitudo (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 ora  = _cavae_ora(l, x, z);
    f32 d    = _a_cava(l, x, z);
    f32 t    = CAVAE_OSTIUM - z;
    f32 campus  = CAVAE_CAMPUS + _gradatio(0.0f, 20.0f, -ora)
        * _strepitus(x / 33.0f, z / 33.0f, RIVUS_FUNDI, l->semen);
    f32 summum  = CAVAE_SUMMUM + 1.5f * _strepitus(x / 60.0f,
        z / 60.0f, RIVUS_PLANITIEI, l->semen);
    f32 semi    = CAVAE_SEMI + 0.7f * _strepitus(x / 9.0f, z / 9.0f,
        RIVUS_LATI + I, l->semen);
    f32 h       = campus + (summum - campus) * _gradatio(0.0f, PARIES,
        ora);
    f32 via;
    f32 scamnum;

    si (t <= 0.0f || t >= CAVAE_LONGA || d > 12.0f)
    {
        redde h;
    }
    via = CAVAE_CAMPUS + 0.02f * t;
    si (t > CAVAE_PLANA)
    {
        via += (summum - via) * (t - CAVAE_PLANA)
            / (CAVAE_LONGA - CAVAE_PLANA);
    }
    /* via vetus in latiore: scamnum alicubi supra medium parietem */
    scamnum = 3.2f * _maior(0.0f, _strepitus(z / 24.0f, x < 0.0f ? 2.5f
        : 6.5f, RIVUS_GRADUS, l->semen) - 0.1f);
    redde _minor(h, via + (h - via) * (0.6f * _gradatio(semi,
        semi + PARIES * 0.8f, d) + 0.4f * _gradatio(semi + scamnum,
            semi + scamnum + PARIES * 0.8f, d)));
}


/* ==================================================
 * Coni
 * ================================================== */

TerrenumTofiConiForma
terrenum_tofi_coni_forma (
    i32 index)
{
    /* altitudo LX: pes II aut III unitates sub humo */
    hic_manens constans TerrenumTofiConiForma
        FORMAE[TERRENUM_TOFI_CONI_FORMAE] = {
        { 60.0f, 38.0f, 14.0f, 0.62f, 2.4f, 1.0f },
        { 60.0f, 33.0f, 11.0f, 0.70f, 1.8f, 1.0f },
        { 60.0f, 20.0f, 13.0f, 0.52f, 0.9f, 1.0f },
        { 60.0f, 46.0f, 12.0f, 0.60f, 2.2f, 3.0f },
        { 60.0f, 40.0f, 10.0f, 0.62f, 1.6f, 2.0f },
        { 60.0f, 36.0f,  0.0f, 0.60f, 2.4f, 1.0f },
        { 60.0f, 30.0f,  0.0f, 0.60f, 1.6f, 1.0f },
        { 60.0f, 44.0f,  0.0f, 0.60f, 2.6f, 2.0f }
    };

    redde FORMAE[index < TERRENUM_TOFI_CONI_FORMAE ? index
        : TERRENUM_TOFI_CONI_FORMAE - I];
}

interior f32
_conorum_medium (
    constans TerrenumTofiLocus* l,
                           f32  z)
{
    redde 16.0f * _strepitus(z / 90.0f, 30.5f, RIVUS_CURSUS, l->semen);
}

/* supra 0 in planitie, infra 0 in valle */
interior f32
_conorum_ripa (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 d = x - _conorum_medium(l, z);
    f32 t = z < 0.0f ? -z : z;

    d = d < 0.0f ? -d : d;
    redde d - CONORUM_VALLIS - (CONORUM_LATA - CONORUM_VALLIS) * (1.0f
        - _gradatio(65.0f, 150.0f, t))
        - 9.0f * _strepitus(x / 31.0f, z / 31.0f, RIVUS_LATI, l->semen)
        - 2.5f * _strepitus(x / 9.0f, z / 9.0f, RIVUS_LATI + I,
            l->semen);
}

interior f32
_conorum_altitudo (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 ripa    = _conorum_ripa(l, x, z);
    f32 summum  = CONORUM_SUMMUM + 1.2f * _strepitus(x / 60.0f,
        z / 60.0f, RIVUS_PLANITIEI, l->semen);
    f32 campus  = CONORUM_CAMPUS + 1.5f * _strepitus(x / 27.0f,
        z / 27.0f, RIVUS_FUNDI, l->semen) + 0.35f * _strepitus(
            x / 8.0f, z / 8.0f, RIVUS_FUNDI + I, l->semen)
        + 3.0f * _gradatio(-22.0f, 0.0f, ripa);

    redde campus + (summum - campus) * _gradatio(0.0f, PARIES, ripa);
}

/* conus cellae unius; FALSUM si vacua */
interior b32
_conum_cellae (
    constans TerrenumTofiLocus* l,
                           s32  i,
                           s32  k,
             TerrenumTofiConus* c)
{
    f32 genus = _fortuna(i, k, RIVUS_CONORUM + I, l->semen);

    si (_fortuna(i, k, RIVUS_CONORUM, l->semen) > 0.82f)
    {
        redde FALSUM;
    }
    /* series alternae: ne ordines recti sint */
    c->x      = ((f32)i + (k & I ? 0.5f : 0.0f) + 0.5f
        * (_fortuna(i, k, RIVUS_CONORUM + II, l->semen) - 0.5f))
        * CONORUM_CELLA;
    c->z      = ((f32)k + 0.5f * (_fortuna(i, k, RIVUS_CONORUM + III,
        l->semen) - 0.5f)) * CONORUM_CELLA;
    c->libra = l->aqua + CONORUM_STRATUM;
    c->gyrus = CIRCULUS * _fortuna(i, k, RIVUS_CONORUM + IV, l->semen);
    c->forma  = (i32)(genus * 0.999f
        * (f32)TERRENUM_TOFI_CONI_FORMAE);
    redde _conorum_ripa(l, c->x, c->z) < -10.0f;
}

i32
terrenum_tofi_loci_coni (
    constans TerrenumTofiLocus* locus,
             TerrenumTofiConus* exitus,
                           i32  capacitas)
{
    i32 numerus = ZEPHYRUM;
    s32 ordo;
    s32 k;
    s32 i;

    si (!locus || !exitus || locus->genus != TERRENUM_TOFI_CONI)
    {
        redde ZEPHYRUM;
    }
    /* a medio extra: si capacitas deficit, extremi desunt */
    per (ordo = ZEPHYRUM; ordo < XII; ordo++)
    {
        k = ordo & I ? -(ordo + I) / II : ordo / II;
        per (i = -VI; i <= VI && numerus < capacitas; i++)
        {
            si (_conum_cellae(locus, i, k, &exitus[numerus]))
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

/* quam prope conos: I iuxta, 0 longe */
interior f32
_iuxta_conos (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    s32 k0       = (s32)floor((f64)(z / CONORUM_CELLA));
    s32 i0       = (s32)floor((f64)(x / CONORUM_CELLA));
    f32 proxima  = 1000.0f;
    s32 i;
    s32 k;

    per (k = k0 - I; k <= k0 + II; k++)
    {
        per (i = i0 - II; i <= i0 + II; i++)
        {
            TerrenumTofiConus c;

            si (_conum_cellae(l, i, k, &c))
            {
                proxima = _minor(proxima, (x - c.x) * (x - c.x)
                    + (z - c.z) * (z - c.z));
            }
        }
    }
    redde 1.0f - _gradatio(10.5f, 14.5f, (f32)sqrt((f64)proxima)
        + 1.8f * _strepitus(x / 6.0f, z / 6.0f, RIVUS_GRADUS,
            l->semen));
}

f32
terrenum_tofi_loci_ripa (
    constans TerrenumTofiLocus* locus,
                           f32  x,
                           f32  z)
{
    f32 d;

    si (locus->genus == TERRENUM_TOFI_CONI)
    {
        redde _conorum_ripa(locus, x, z);
    }
    si (locus->genus == TERRENUM_TOFI_MONS)
    {
        redde _montis_ora(locus, x, z);
    }
    si (locus->genus == TERRENUM_TOFI_CAVA)
    {
        f32 ora = _cavae_ora(locus, x, z);

        d = _a_cava(locus, x, z) - CAVAE_SEMI;
        redde z < CAVAE_OSTIUM && z > CAVAE_OSTIUM - CAVAE_LONGA
            ? _minor(ora, d) : ora;
    }
    d = _proxima(locus, x, z);

    redde (d < 0.0f ? -d : d) - LATA_DIMIDIA - 2.5f * _strepitus(x
        / 23.0f,
        z / 23.0f, RIVUS_LATI, locus->semen);
}

f32
terrenum_tofi_loci_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumTofiLocus* l = (constans TerrenumTofiLocus*)datum;
                           f32  ripa;
                           f32  d;
                           f32  planities;
                           f32  imum;
                           f32  rivus;
                           f32  scamnum;
                           f32  pars;

    si (l->genus == TERRENUM_TOFI_MONS)
    {
        redde l->aqua + _montis_altitudo(l, x, z);
    }
    si (l->genus == TERRENUM_TOFI_CAVA)
    {
        redde l->aqua + _cavae_altitudo(l, x, z);
    }
    si (l->genus == TERRENUM_TOFI_CONI)
    {
        redde l->aqua + _conorum_altitudo(l, x, z);
    }
    ripa  = terrenum_tofi_loci_ripa(l, x, z);
    d     = _proxima(l, x, z);
    planities  = PLANITIES + 2.5f * _strepitus(x / 80.0f, z / 80.0f,
        RIVUS_PLANITIEI, l->semen) + 0.5f * _strepitus(x / 19.0f,
            z / 19.0f, RIVUS_PLANITIEI + I, l->semen);
    si (ripa > 12.0f)
    {
        redde l->aqua + planities;
    }
    /* imum: ad parietes ascendit; rivus in eo errat */
    pars   = _gradatio(-6.0f, 0.0f, ripa);
    rivus  = d - 3.0f * _strepitus(z / 14.0f, 3.5f, RIVUS_FUNDI,
        l->semen);
    rivus  = rivus < 0.0f ? -rivus : rivus;
    imum   = IMUM + 2.4f * pars + 0.5f * _strepitus(x / 7.0f, z / 7.0f,
        RIVUS_FUNDI + I, l->semen);
    imum   = imum * _gradatio(1.0f, 6.8f, rivus) - 0.8f * (1.0f
        - _gradatio(0.6f, 5.2f, rivus));
    /* scamnum medio pariete, alibi latum, alibi nullum */
    scamnum = 9.0f * _maior(0.0f, _strepitus(x / 37.0f, z / 37.0f,
        RIVUS_GRADUS, l->semen) - 0.15f);
    pars = 0.52f * _gradatio(0.0f, PARIES, ripa)
        + 0.48f * _gradatio(scamnum, scamnum + PARIES, ripa);
    redde l->aqua + imum + (planities - imum) * pars;
}

/* libra lenis altissima: formulae altitudinem fundamenti non mutant
 * (terrenum_altitudo_nuda), ergo terra propinqua et longinqua eadem
 * est et locus sine fine patet */
interior f32
_libra_altissima (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 1.0e6f;
}

/* pratum in planitie; silva (formula principalis) in imo et ad oram.
 * Mons: silva ad pedem et sparsim, palus iuxta rivos et stagna */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans TerrenumTofiLocus* l    = (constans TerrenumTofiLocus*)
        datum;
                           f32 ripa = terrenum_tofi_loci_ripa(l, x, z);

    pondera[LOCUS_AGRI] = _gradatio(3.0f, 8.0f, ripa);
    si (l->genus == TERRENUM_TOFI_CAVA)
    {
        f32 d = _a_cava(l, x, z);

        /* silva utrimque iuxta viam; extra, agri. In via nihil crescit:
         * tofus tritus */
        pondera[LOCUS_AGRI]  = _maior(_gradatio(13.0f, 20.0f, d),
            _gradatio(6.0f, 14.0f, -_cavae_ora(l, x, z)));
        pondera[LOCUS_UDUS]  = 0.0f;
        pondera[LOCUS_VIAE]  = z > CAVAE_OSTIUM + 40.0f
                || z < CAVAE_OSTIUM - CAVAE_LONGA - 20.0f ? 0.0f
            : 1.0f - _gradatio(CAVAE_SEMI - 0.6f, CAVAE_SEMI + 0.9f, d);
        redde;
    }
    pondera[LOCUS_UDUS] = 0.0f;
    pondera[LOCUS_VIAE] = 0.0f;
    si (l->genus == TERRENUM_TOFI_CONI)
    {
        /* circum conos pulvis nudus; inter eos gramen; silva in forris
         * et in maculis paucis planitiei */
        f32 silva = _gradatio(0.35f, 0.6f, _strepitus(x / 47.0f,
            z / 47.0f, RIVUS_GRADUS, l->semen));

        pondera[LOCUS_VIAE] = ripa > 0.0f ? 0.0f
            : _maior(_iuxta_conos(l, x, z), _gradatio(-5.0f, -2.0f,
                ripa));
        pondera[LOCUS_AGRI] = 1.0f - (ripa > 4.0f ? silva : 0.0f);
        redde;
    }
    si (l->genus == TERRENUM_TOFI_MONS)
    {
        f32 stagnum;
        f32 rivus = _a_rivo(l, x, z, -ripa, &stagnum);

        pondera[LOCUS_AGRI] = _maior(pondera[LOCUS_AGRI],
            _gradatio(4.0f, 9.0f, -ripa) * _gradatio(-0.7f, -0.45f,
                _strepitus(x / 52.0f, z / 52.0f, RIVUS_GRADUS,
                    l->semen)));
        pondera[LOCUS_UDUS] = ripa > 0.0f ? 0.0f
            : _maior(1.0f - _gradatio(2.5f, 6.0f, rivus),
                1.0f - _gradatio(STAGNI_RADIUS + 3.0f,
                    STAGNI_RADIUS + 9.0f, stagnum));
    }
}

i32
terrenum_tofi_locus_ex_titulo (
    constans character* titulus)
{
    hic_manens constans character* constans
        TITULI[TERRENUM_TOFI_LOCORUM] = {
        "vallis", "lingua", "mons", "cava", "coni"
    };
    i32 k;

    per (k = ZEPHYRUM; titulus && k < TERRENUM_TOFI_LOCORUM; k++)
    {
        si (strcmp(titulus, TITULI[k]) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde TERRENUM_TOFI_LOCORUM;
}

b32
terrenum_tofi_locum_ponere (
                      i32  genus,
            TerrenumRegio* regio,
        TerrenumTofiLocus* exitus)
{
    hic_manens constans f32 SAXUM[III]  = { 184.0f, 140.0f, 92.0f };
    hic_manens constans f32 VIA[III]    = { 206.0f, 176.0f, 134.0f };
    /* Cappadocia: lacteus et roseus */
    hic_manens constans f32 PALLIDUM[III] = { 224.0f, 196.0f,
        164.0f };
    hic_manens constans f32 PULVIS[III] = { 220.0f, 200.0f,
        168.0f };
               constans f32* saxum = genus == TERRENUM_TOFI_CONI
                   ? PALLIDUM : SAXUM;
           constans f32* via   = genus == TERRENUM_TOFI_CONI ? PULVIS
               : VIA;
                    i32 k;

    si (!regio || !exitus || genus >= TERRENUM_TOFI_LOCORUM)
    {
        redde FALSUM;
    }
    exitus->genus           = genus;
    exitus->semen           = regio->semen;
    exitus->aqua            = regio->aqua;
    regio->minorum_numerus  = ZEPHYRUM;
    /* leges formularum (color, arbores) terram ad libram humilem
     * legunt: aliter planities ut iugum nudum pingitur */
    regio->fundamentum.altitudo     = terrenum_tofi_loci_altitudo;
    regio->fundamentum.datum        = exitus;
    regio->fundamentum.libra        = regio->aqua;
    regio->fundamentum.libra_lenis  = _libra_altissima;
    regio->fundamentum.aqua = genus == TERRENUM_TOFI_MONS ? _aqua_loci
        : NIHIL;
    regio->loca.pondera  = _loca;
    regio->loca.datum    = exitus;
    regio->loca.flexus   = 1.5f;
    si (   !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
               LOCUS_AGRI)
        || (   genus == TERRENUM_TOFI_MONS
            && !terrenum_minorem_loci_addere(regio,
                TERRENUM_LOCUS_PALUS, LOCUS_UDUS))
        || (   (   genus == TERRENUM_TOFI_CAVA
                || genus == TERRENUM_TOFI_CONI)
            && !terrenum_minorem_loci_addere(regio,
                TERRENUM_LOCUS_RUPES, LOCUS_VIAE)))
    {
        redde FALSUM;
    }
    /* petra tota tofus est: etiam procul, ubi non vestitur */
    regio->rupes_procul = VERUM;
    memcpy(regio->formula.colores.saxum, saxum,
        magnitudo(SAXUM));
    per (k = ZEPHYRUM; k < regio->minorum_numerus; k++)
    {
        memcpy(regio->minores[k].formula.colores.saxum, saxum,
            magnitudo(SAXUM));
    }
    si (genus == TERRENUM_TOFI_CAVA || genus == TERRENUM_TOFI_CONI)
    {
        TerrenumColores* c = &regio->minores[regio->minorum_numerus
            - I].formula.colores;

        memcpy(c->harena, via, magnitudo(VIA));
        memcpy(c->gramen, via, magnitudo(VIA));
        memcpy(c->pratum, via, magnitudo(VIA));
        memcpy(c->siccum, via, magnitudo(VIA));
        regio->locus_nudus  = LOCUS_VIAE + I;
        si (genus == TERRENUM_TOFI_CAVA)
        {
            /* silva ad oras densa et continua: comae supra viam
             * coeunt */
            regio->formula.limen_silvae = -1.0f;
            regio->formula.copia_silvae = 0.9f;
        }
    }
    redde VERUM;
}
