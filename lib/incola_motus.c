/* incola_motus.c - motus communes incolarum; vide incola_motus.h
 *
 * Quisque cyclus functio temporis est quae HABITUM scribit: gyros et
 * motus articulorum a quiete. Functio ad tempora aequa legitur et in
 * claves vertitur; articuli immoti canalem non accipiunt.
 *
 * Gyri in gradibus: x+ caput inclinat, membrum pendens retro fert;
 * y+ ad laevam figurae; z+ latus dextrum deprimit. */

#include "incola_motus.h"
#include "chorda.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define GRADUS           (STEREOMETRIA_PI / 180.0f)
#define ORBIS            (2.0f * STEREOMETRIA_PI)
#define CLAVES_MAXIMAE   CCLVI
#define PROPRIETATES     III
#define MINIMUM          0.0001f

nomen structura {
    f32 gyrus[INCOLAE_ARTICULI][III];
    f32 motus[INCOLAE_ARTICULI][III];
    f32 oculus;        /* I apertus, 0 clausus */
} Habitus;

nomen structura {
    f32 tempus;
    f32 valor;
} Clavis;

/* quid motum huius incolae mutet */
nomen structura {
    f32 duratio;
    f32 crus;          /* longitudo in unitatibus corporis */
    f32 passus;        /* dimidium gradus, in eisdem */
    f32 speculum;      /* I aut -I: latus quo primum spectat */
    f32 laeva;         /* quantum manus gestu utatur */
    f32 dextra;
} Natura;

nomen vacuum (*Lex) (constans Natura* n, f32 tempus, Habitus* h);


/* ==================================================
 * Curvae
 * ================================================== */

interior f32
_lenire (
    f32 u)
{
    redde u * u * (3.0f - 2.0f * u);
}

interior f32
_sin (
    f32 u)
{
    redde (f32)sin((f64)(u * ORBIS));
}

interior f32
_cos (
    f32 u)
{
    redde (f32)cos((f64)(u * ORBIS));
}

/* tumulus brevis circa @locum */
interior f32
_ictus (
    f32 t,
    f32 locus,
    f32 latitudo)
{
    f32 d = (f32)fabs((f64)(t - locus)) / latitudo;

    redde d < 1.0f ? (f32)pow((f64)(1.0f - d), 0.8) : 0.0f;
}

/* claves crescentes in circulo durationis; @celeritas > 0: valor
 * tenetur et solum ultimis tot secundis ante clavem movetur */
interior f32
_per_claves (
                f32  t,
                f32  duratio,
    constans Clavis* claves,
                i32  numerus,
                f32  celeritas)
{
    f32 a  = claves[numerus - I].tempus - duratio;
    f32 va = claves[numerus - I].valor;
    i32 k;

    per (k = ZEPHYRUM; k <= numerus; k++)
    {
        f32 b  = claves[k % numerus].tempus + (k == numerus ? duratio
            : 0.0f);
        f32 vb = claves[k % numerus].valor;

        si (t <= b)
        {
            f32 s = celeritas > 0.0f && b - celeritas > a ? b
                - celeritas : a;

            redde t <= s || b <= s ? va : va + (vb - va) * _lenire((t
                - s) / (b - s));
        }
        a   = b;
        va  = vb;
    }
    redde va;
}

#define PER_CLAVES(t, n, claves, celeritas) \
    _per_claves((t), (n)->duratio, (claves), \
        (i32)(magnitudo(claves) / magnitudo((claves)[0])), (celeritas))

interior vacuum
_gyrare (
    Habitus* h,
        i32  articulus,
        f32  x,
        f32  y,
        f32  z)
{
    h->gyrus[articulus][ZEPHYRUM]  = x;
    h->gyrus[articulus][I]         = y;
    h->gyrus[articulus][II]        = z;
}

interior vacuum
_movere (
    Habitus* h,
        i32  articulus,
        f32  x,
        f32  y,
        f32  z)
{
    h->motus[articulus][ZEPHYRUM]  = x;
    h->motus[articulus][I]         = y;
    h->motus[articulus][II]        = z;
}

interior f32
_nictare (
             f32  t,
    constans f32* tempora,
             i32  numerus,
             f32  latitudo)
{
    f32 clausus = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 v = _ictus(t, tempora[k], latitudo) * 1.4f;

        clausus = v > clausus ? v : clausus;
    }
    redde 1.0f - 0.92f * (clausus > 1.0f ? 1.0f : clausus);
}


/* ==================================================
 * Gressus
 * ================================================== */

/* crus in phase @p: pars prior in terra retro it, altera per aerem
 * redit. Redde angulum cruris. Dum stat pes terram exacte tenet */
interior f32
_crus_ponere (
             Habitus* h,
    constans Natura* n,
                 i32  latus,
                 f32  p,
                 f32  altitudo,
                 f32  digiti)
{
    f32 z;
    f32 a;
    f32 sursum = 0.0f;
    f32 planta = 0.0f;

    p -= (f32)floor((f64)p);
    si (p < 0.5f)
    {
        z = n->passus * (1.0f - 4.0f * p);
    }
    alioquin
    {
        f32 u = (p - 0.5f) * 2.0f;
        f32 w = u * 1.25f > 1.0f ? 1.0f : u * 1.25f;

        z       = n->passus * (2.0f * _lenire(u) - 1.0f);
        sursum  = altitudo * _sin(u * 0.5f);
        planta  = digiti * _sin(w * 0.5f) * (1.0f - u);
    }
    a = -(f32)asin((f64)(z / n->crus));
    _movere(h, INCOLAE_CRUS_SINISTRUM + latus, 0.0f, sursum - n->crus
        * (1.0f - (f32)cos((f64)a)), 0.0f);
    a /= GRADUS;
    _gyrare(h, INCOLAE_CRUS_SINISTRUM + latus, a, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_PES_SINISTER + latus, planta - a, 0.0f, 0.0f);
    redde a;
}

/* pannus longus: dimidia anterior a crure priore, posterior ab altero
 * impellitur */
interior vacuum
_pannum_sequi (
    Habitus* h,
        f32  sinistrum,
        f32  dextrum,
        f32  vis)
{
    f32 prius      = sinistrum < dextrum ? sinistrum : dextrum;
    f32 posterius  = sinistrum < dextrum ? dextrum : sinistrum;
    f32 obliquum   = (dextrum - sinistrum) * 0.06f;

    _gyrare(h, INCOLAE_STOLA_ANTERIOR, vis * (prius < 0.0f ? prius
        : 0.0f), obliquum, 0.0f);
    _gyrare(h, INCOLAE_STOLA_POSTERIOR, vis * (posterius > 0.0f
        ? posterius : 0.0f), obliquum, 0.0f);
}


/* ==================================================
 * Meles: gravis, lentus
 * ================================================== */

interior vacuum
_meles_stans (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    hic_manens constans Clavis GYRUS[]  = {
        { 0.6f, 0.0f }, { 1.6f, 24.0f }, { 3.0f, 21.0f },
        { 4.0f, -17.0f }, { 5.6f, -20.0f }, { 6.8f, 0.0f }
    };
    hic_manens constans Clavis NUTUS[]  = {
        { 0.6f, 0.0f }, { 1.6f, -3.0f }, { 3.0f, 2.0f }, { 4.0f, 5.0f },
        { 5.6f, 3.0f }, { 6.8f, 0.0f }
    };
    hic_manens constans Clavis LATUS[]  = {
        { 0.3f, 1.3f }, { 3.2f, 1.3f }, { 4.4f, -1.3f }, { 7.0f, -1.3f }
    };
    hic_manens constans f32 NICTUS[] = { 0.9f, 3.4f, 3.75f, 6.2f };
    f32 s        = n->speculum;
    f32 spiritus = _sin(2.0f * t / n->duratio);
    f32 inclinatio = PER_CLAVES(t, n, LATUS, 0.0f) * s;
    f32 gyrus    = PER_CLAVES(t, n, GYRUS, 0.0f) * s;
    f32 auris    = _ictus(t, 2.3f, 0.14f) + _ictus(t, 2.6f, 0.14f);

    _gyrare(h, INCOLAE_CORPUS, spiritus * 0.7f, gyrus * 0.10f,
        inclinatio);
    _movere(h, INCOLAE_CORPUS, -inclinatio * 0.012f, 0.008f * spiritus,
        0.0f);
    _gyrare(h, INCOLAE_CAPUT, PER_CLAVES(t, n, NUTUS, 0.0f) - spiritus
        * 0.6f, gyrus, -inclinatio * 0.8f);
    _movere(h, INCOLAE_CAPUT, 0.0f, 0.010f * spiritus, 0.0f);
    _gyrare(h, INCOLAE_AURIS_SINISTRA, 0.0f, 0.0f, -18.0f * auris);
    _gyrare(h, INCOLAE_AURIS_DEXTRA, 0.0f, 0.0f, 18.0f * _ictus(t, 5.1f,
        0.15f));
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, -2.0f + spiritus, 0.0f, 1.4f
        * spiritus - inclinatio * 0.5f);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -2.0f - spiritus, 0.0f, -1.4f
        * spiritus - inclinatio * 0.5f);
    _gyrare(h, INCOLAE_CAUDA, 0.0f, 9.0f * (_ictus(t, 4.7f, 0.2f)
        - _ictus(t, 5.0f, 0.2f)), 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -0.6f * spiritus, 0.0f,
        -inclinatio * 0.7f);
    _gyrare(h, INCOLAE_STOLA_POSTERIOR, 0.6f * spiritus, 0.0f,
        -inclinatio * 0.7f);
    _gyrare(h, INCOLAE_SACCUS, spiritus, 0.0f, -inclinatio);
    h->oculus = _nictare(t, NICTUS, IV, 0.11f);
}

interior vacuum
_meles_loquens (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    hic_manens constans Clavis NUTUS[]   = {
        { 0.1f, 0.0f }, { 0.4f, 8.0f }, { 0.7f, -1.0f }, { 1.0f, 6.0f },
        { 1.3f, 0.0f }, { 1.9f, -5.0f }, { 2.3f, 7.0f }, { 2.6f, 1.0f },
        { 2.9f, 8.0f }, { 3.3f, 0.0f }
    };
    hic_manens constans Clavis GYRUS[]   = {
        { 0.2f, 0.0f }, { 1.1f, 11.0f }, { 1.9f, -9.0f },
        { 2.7f, -6.0f }, { 3.5f, 0.0f }
    };
    hic_manens constans Clavis LATUS[]   = {
        { 0.2f, 0.0f }, { 1.1f, 6.0f }, { 1.9f, -8.0f },
        { 2.7f, -4.0f }, { 3.5f, 0.0f }
    };
    hic_manens constans Clavis DEXTRA[]  = {
        { 0.1f, 4.0f }, { 0.45f, 38.0f }, { 0.7f, 28.0f },
        { 1.0f, 40.0f }, { 1.5f, 10.0f }, { 2.3f, 30.0f },
        { 2.9f, 34.0f }, { 3.5f, 4.0f }
    };
    hic_manens constans Clavis LAEVA[]   = {
        { 0.3f, 3.0f }, { 1.5f, 8.0f }, { 1.95f, 36.0f },
        { 2.35f, 28.0f }, { 2.9f, 34.0f }, { 3.5f, 3.0f }
    };
    hic_manens constans f32 NICTUS[] = { 1.2f, 2.45f };
    f32 nutus   = PER_CLAVES(t, n, NUTUS, 0.0f);
    f32 gyrus   = PER_CLAVES(t, n, GYRUS, 0.0f);
    f32 latus   = PER_CLAVES(t, n, LATUS, 0.0f);
    f32 dextra  = PER_CLAVES(t, n, DEXTRA, 0.0f) * n->dextra;
    f32 laeva   = PER_CLAVES(t, n, LAEVA, 0.0f) * n->laeva;

    _gyrare(h, INCOLAE_CORPUS, 1.0f + nutus * 0.22f, gyrus * 0.3f, latus
        * 0.15f);
    _gyrare(h, INCOLAE_CAPUT, nutus, gyrus, latus);
    _movere(h, INCOLAE_CAPUT, 0.0f, -0.002f * nutus, 0.0f);
    _gyrare(h, INCOLAE_MANDIBULA, 0.0f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -dextra, 0.0f, -dextra
        * 0.12f);
    _gyrare(h, INCOLAE_ANTEBRACCHIUM_DEXTRUM, -dextra * 0.9f, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, -laeva, 0.0f, laeva
        * 0.12f);
    _gyrare(h, INCOLAE_ANTEBRACCHIUM_SINISTRUM, -laeva * 0.9f, 0.0f,
        0.0f);
    /* res gesta recta pendet */
    _gyrare(h, INCOLAE_MANUS_DEXTRA, dextra * 1.9f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_MANUS_SINISTRA, laeva * 1.9f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_AURIS_SINISTRA, 0.0f, 0.0f, -nutus * 0.8f);
    _gyrare(h, INCOLAE_AURIS_DEXTRA, 0.0f, 0.0f, nutus * 0.8f);
    _gyrare(h, INCOLAE_CAUDA, 0.0f, 6.0f * _sin(2.0f * t / n->duratio),
        0.0f);
    h->oculus = _nictare(t, NICTUS, II, 0.11f);
}

interior vacuum
_meles_ambulans (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;
    f32 s = _sin(p);
    f32 c = _cos(p);
    f32 d = _cos(2.0f * p);
    f32 a = _crus_ponere(h, n, ZEPHYRUM, p, 0.10f, 26.0f);
    f32 b = _crus_ponere(h, n, I, p + 0.5f, 0.10f, 26.0f);

    /* crus stans medio gradu: p 1/4 sinistrum, supra quod corpus it */
    _movere(h, INCOLAE_CORPUS, 0.035f * s, -0.022f * d, 0.0f);
    _gyrare(h, INCOLAE_CORPUS, 2.5f, 5.0f * c, -4.5f * s);
    _gyrare(h, INCOLAE_CAPUT, -2.0f + 1.5f * d, -5.0f * c, 3.6f * s);
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, 20.0f * c * n->laeva - 3.0f,
        0.0f, 1.5f);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -20.0f * c * n->dextra - 3.0f,
        0.0f, -1.5f);
    _gyrare(h, INCOLAE_ANTEBRACCHIUM_SINISTRUM, -8.0f + 6.0f * c, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_ANTEBRACCHIUM_DEXTRUM, -8.0f - 6.0f * c, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_MANUS_SINISTRA, 8.0f + 9.0f * _cos(p - 0.15f),
        0.0f, 3.0f * s);
    _gyrare(h, INCOLAE_MANUS_DEXTRA, 8.0f - 9.0f * _cos(p - 0.15f),
        0.0f, 3.0f * s);
    _gyrare(h, INCOLAE_AURIS_SINISTRA, 0.0f, 0.0f, 2.5f * d);
    _gyrare(h, INCOLAE_AURIS_DEXTRA, 0.0f, 0.0f, -2.5f * d);
    _gyrare(h, INCOLAE_CAUDA, 3.0f * d, 10.0f * s, 0.0f);
    _gyrare(h, INCOLAE_SACCUS, 7.0f * _cos(p - 0.12f), 0.0f, 3.0f);
    _pannum_sequi(h, a, b, 0.42f);
}


/* ==================================================
 * Corvus: motus subiti, inter quos quiescit
 * ================================================== */

interior vacuum
_corvus_stans (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    hic_manens constans Clavis GYRUS[]  = {
        { 0.7f, 38.0f }, { 1.7f, 30.0f }, { 2.0f, -34.0f },
        { 3.1f, -6.0f }, { 4.4f, 14.0f }, { 5.4f, 0.0f }
    };
    hic_manens constans Clavis LATUS[]  = {
        { 0.7f, 6.0f }, { 1.2f, 22.0f }, { 2.0f, -10.0f },
        { 2.5f, -24.0f }, { 3.1f, 19.0f }, { 4.4f, -8.0f },
        { 5.4f, 0.0f }
    };
    hic_manens constans Clavis NUTUS[]  = {
        { 0.7f, -4.0f }, { 2.0f, 5.0f }, { 3.1f, -11.0f },
        { 4.4f, 6.0f }, { 4.7f, -6.0f }, { 5.4f, 0.0f }
    };
    hic_manens constans f32 NICTUS[] = { 0.62f, 1.95f, 3.02f, 5.0f };
    f32 s        = n->speculum;
    f32 spiritus = _sin(3.0f * t / n->duratio);
    f32 gyrus    = PER_CLAVES(t, n, GYRUS, 0.13f) * s;

    _gyrare(h, INCOLAE_CORPUS, -2.0f + spiritus * 0.8f, gyrus * 0.10f,
        0.0f);
    _gyrare(h, INCOLAE_CAPUT, PER_CLAVES(t, n, NUTUS, 0.13f), gyrus,
        PER_CLAVES(t, n, LATUS, 0.13f) * s);
    _movere(h, INCOLAE_CAPUT, 0.0f, 0.010f * spiritus, 0.0f);
    _gyrare(h, INCOLAE_MANDIBULA, 8.0f * _ictus(t, 3.2f, 0.16f), 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, -2.0f + spiritus, 0.0f, 0.8f
        * spiritus);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -3.0f - spiritus, 0.0f, -0.8f
        * spiritus);
    _gyrare(h, INCOLAE_CAUDA, 5.0f * _ictus(t, 2.15f, 0.16f) + 9.0f
        * _ictus(t, 4.5f, 0.15f) + spiritus, 3.0f * _sin(2.0f * t
            / n->duratio), 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, 1.6f - 0.5f * spiritus, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_STOLA_POSTERIOR, 1.6f + 0.5f * spiritus, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_SACCUS, 2.0f + 0.8f * spiritus, 0.0f, 0.0f);
    h->oculus = _nictare(t, NICTUS, IV, 0.08f);
}

interior vacuum
_corvus_loquens (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    /* syllabae: tempus, apertura rostri */
    hic_manens constans Clavis SYLLABAE[]  = {
        { 0.10f, 15.0f }, { 0.30f, 9.0f }, { 0.48f, 17.0f },
        { 0.74f, 11.0f }, { 0.92f, 16.0f }, { 1.25f, 19.0f },
        { 1.42f, 10.0f }, { 1.60f, 14.0f }, { 1.95f, 18.0f },
        { 2.12f, 9.0f }, { 2.30f, 15.0f }, { 2.48f, 12.0f },
        { 2.80f, 20.0f }, { 2.97f, 11.0f }
    };
    hic_manens constans Clavis GYRUS[]     = {
        { 0.1f, 0.0f }, { 0.75f, 20.0f }, { 1.25f, -4.0f },
        { 1.95f, -20.0f }, { 2.8f, 6.0f }
    };
    hic_manens constans Clavis LATUS[]     = {
        { 0.1f, 4.0f }, { 0.75f, 17.0f }, { 1.25f, -4.0f },
        { 1.95f, -18.0f }, { 2.8f, 13.0f }, { 3.15f, 4.0f }
    };
    hic_manens constans Clavis PRONUS[]    = {
        { 0.1f, 5.0f }, { 1.25f, 9.0f }, { 1.95f, 2.0f }, { 2.8f, 8.0f }
    };
    hic_manens constans Clavis DEXTRA[]    = {
        { 0.1f, 20.0f }, { 0.45f, 50.0f }, { 0.75f, 40.0f },
        { 1.05f, 52.0f }, { 1.25f, 60.0f }, { 1.6f, 46.0f },
        { 1.95f, 26.0f }, { 2.45f, 32.0f }, { 2.8f, 62.0f },
        { 3.1f, 42.0f }
    };
    hic_manens constans f32 NICTUS[] = { 0.70f, 1.88f, 2.72f };
    f32 apertura = 0.0f;
    f32 pronus   = PER_CLAVES(t, n, PRONUS, 0.22f);
    f32 gyrus    = PER_CLAVES(t, n, GYRUS, 0.14f);
    f32 latus    = PER_CLAVES(t, n, LATUS, 0.14f);
    f32 dextra   = PER_CLAVES(t, n, DEXTRA, 0.16f) * n->dextra;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(SYLLABAE)
        / magnitudo(SYLLABAE[ZEPHYRUM])); k++)
    {
        f32 v = SYLLABAE[k].valor * _ictus(t, SYLLABAE[k].tempus,
            0.10f);

        apertura = v > apertura ? v : apertura;
    }
    _gyrare(h, INCOLAE_CORPUS, pronus, gyrus * 0.22f, latus * 0.10f);
    _gyrare(h, INCOLAE_CAPUT, -pronus * 0.6f - apertura * 0.45f, gyrus,
        latus);
    _movere(h, INCOLAE_CAPUT, 0.0f, 0.0f, 0.001f * apertura);
    _gyrare(h, INCOLAE_MANDIBULA, apertura * 1.15f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -dextra, 0.0f, -8.0f);
    _gyrare(h, INCOLAE_ANTEBRACCHIUM_DEXTRUM, -dextra * 0.5f, 0.0f,
        0.0f);
    _gyrare(h, INCOLAE_MANUS_DEXTRA, dextra * 1.5f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, -6.0f - pronus, 0.0f, 2.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -pronus * 0.9f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_STOLA_POSTERIOR, -pronus * 0.5f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_SACCUS, -pronus, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_CAUDA, -pronus + 4.0f * _ictus(t, 1.25f, 0.15f)
        + 6.0f * _ictus(t, 2.8f, 0.15f), 0.0f, 0.0f);
    h->oculus = _nictare(t, NICTUS, III, 0.08f);
}

interior vacuum
_corvus_ambulans (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;
    f32 s = _sin(p);
    f32 c = _cos(p);
    f32 d = _cos(2.0f * p);
    f32 a = _crus_ponere(h, n, ZEPHYRUM, p, 0.13f, 34.0f);
    f32 b = _crus_ponere(h, n, I, p + 0.5f, 0.13f, 34.0f);
    f32 u = 2.0f * p + 0.10f;
    f32 collum;

    /* caput in mundo stat dum corpus transit, deinde prosilit: semel
     * per gradum */
    u      -= (f32)floor((f64)u);
    collum  = u < 0.72f ? 0.08f - 0.16f * u / 0.72f : -0.08f + 0.16f
        * _lenire((u - 0.72f) / 0.28f);
    _movere(h, INCOLAE_CORPUS, 0.03f * s, -0.025f * d, 0.0f);
    _gyrare(h, INCOLAE_CORPUS, -3.0f, 6.0f * c, -4.5f * s);
    _gyrare(h, INCOLAE_CAPUT, 3.0f, -5.0f * c, 2.7f * s + 5.0f * _sin(p
        + 0.1f));
    _movere(h, INCOLAE_CAPUT, 0.0f, 0.0f, collum);
    _gyrare(h, INCOLAE_BRACCHIUM_SINISTRUM, 15.0f * c * n->laeva, 0.0f,
        2.0f);
    _gyrare(h, INCOLAE_BRACCHIUM_DEXTRUM, -22.0f * c * n->dextra, 0.0f,
        -2.0f);
    _gyrare(h, INCOLAE_CAUDA, 5.0f * d, 11.0f * s, 0.0f);
    _gyrare(h, INCOLAE_SACCUS, 9.0f * _cos(p - 0.11f), 0.0f, 3.0f + 2.0f
        * d);
    _pannum_sequi(h, a, b, 0.40f);
}


/* ==================================================
 * Coctio
 * ================================================== */

interior StereometriaQuaternio
_quaternio (
    constans f32* gyrus)
{
    StereometriaQuaternio x = stereometria_quaternio_ex_axe(
        stereometria_vector(1.0f, 0.0f, 0.0f), gyrus[ZEPHYRUM]
            * GRADUS);
    StereometriaQuaternio y = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), gyrus[I] * GRADUS);
    StereometriaQuaternio z = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 0.0f, 1.0f), gyrus[II] * GRADUS);

    redde stereometria_quaternio_multiplicare(y,
        stereometria_quaternio_multiplicare(x, z));
}

interior b32
_oculus (
    i32 articulus)
{
    redde articulus == INCOLAE_OCULUS_SINISTER || articulus
        == INCOLAE_OCULUS_DEXTER;
}

/* valores proprietatis unius ad clavem unam; redde numerum */
interior i32
_valores (
    constans StatuaNodus* nodus,
        constans Habitus* h,
                     i32  articulus,
        StatuaProprietas  proprietas,
                     f32  scala,
                     f32* v)
{
    StereometriaQuaternio q;

    si (proprietas == STATUA_ROTATIO)
    {
        q = stereometria_quaternio_multiplicare(_quaternio(
            h->gyrus[articulus]), nodus->rotatio);
        v[ZEPHYRUM]  = q.x;
        v[I]         = q.y;
        v[II]        = q.z;
        v[III]       = q.w;
        redde IV;
    }
    si (proprietas == STATUA_TRANSLATIO)
    {
        v[ZEPHYRUM]  = nodus->translatio.x + scala
            * h->motus[articulus][ZEPHYRUM];
        v[I]         = nodus->translatio.y + scala
            * h->motus[articulus][I];
        v[II]        = nodus->translatio.z + scala
            * h->motus[articulus][II];
        redde III;
    }
    v[ZEPHYRUM]  = nodus->scala.x;
    v[I]         = nodus->scala.y * (_oculus(articulus) ? h->oculus
        : 1.0f);
    v[II]        = nodus->scala.z;
    redde III;
}

/* canalis unius articuli et proprietatis, si quid movetur */
interior b32
_canalem_coquere (
                Statua* statua,
          StatuaCyclus* cyclus,
    constans Habitus* habitus,
                 f32* tempora,
                 i32  clavium,
                 i32  articulus,
    StatuaProprietas  proprietas,
                 f32  scala,
             Piscina* piscina)
{
     Habitus  quies;
         f32  v[IV];
         f32  w[IV];
         f32* valores;
         i32  n;
         i32  k;
         i32  j;
         b32  movetur = FALSUM;

    memset(&quies, ZEPHYRUM, magnitudo(quies));
    quies.oculus = 1.0f;
    n = _valores(&statua->nodi[articulus], &quies, articulus, proprietas,
        scala, v);
    per (k = ZEPHYRUM; k < clavium && !movetur; k++)
    {
        (vacuum)_valores(&statua->nodi[articulus], &habitus[k],
            articulus, proprietas, scala, w);
        per (j = ZEPHYRUM; j < n; j++)
        {
            movetur = movetur || fabs((f64)(w[j] - v[j])) > (f64)MINIMUM;
        }
    }
    si (!movetur)
    {
        redde VERUM;
    }
    valores = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(clavium * n) * magnitudo(f32), IV);
    si (!valores)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < clavium; k++)
    {
        (vacuum)_valores(&statua->nodi[articulus], &habitus[k],
            articulus, proprietas, scala, valores + k * n);
    }
    cyclus->canales[cyclus->canalium].nodus       = (s32)articulus;
    cyclus->canales[cyclus->canalium].proprietas  = proprietas;
    cyclus->canales[cyclus->canalium].gradatim    = FALSUM;
    cyclus->canales[cyclus->canalium].clavium     = clavium;
    cyclus->canales[cyclus->canalium].tempora     = tempora;
    cyclus->canales[cyclus->canalium].valores     = valores;
    cyclus->canalium++;
    redde VERUM;
}

interior b32
_cyclum_coquere (
                Statua* statua,
          StatuaCyclus* cyclus,
    constans character* titulus,
       constans Natura* natura,
                   Lex  lex,
                   f32  frequentia,
                   f32  scala,
               Piscina* piscina)
{
    Habitus* habitus;
        f32* tempora;
        i32  clavium = (i32)(natura->duratio * frequentia + 0.5f) + I;
        i32  k;
        i32  j;

    clavium = clavium > CLAVES_MAXIMAE ? CLAVES_MAXIMAE : clavium;
    habitus = (Habitus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)clavium * magnitudo(Habitus), VIII);
    tempora = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)clavium * magnitudo(f32), IV);
    cyclus->canales = (StatuaCanalis*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)INCOLAE_ARTICULI * PROPRIETATES
            * magnitudo(StatuaCanalis), VIII);
    si (!habitus || !tempora || !cyclus->canales)
    {
        redde FALSUM;
    }
    cyclus->titulus   = chorda_ex_literis(titulus, piscina);
    cyclus->duratio   = natura->duratio;
    cyclus->canalium  = ZEPHYRUM;
    memset(habitus, ZEPHYRUM, (memoriae_index)clavium
        * magnitudo(Habitus));
    per (k = ZEPHYRUM; k < clavium; k++)
    {
        tempora[k]         = natura->duratio * (f32)k / (f32)(clavium
            - I);
        habitus[k].oculus  = 1.0f;
        /* clavis ultima prima est: sutura clausa */
        lex(natura, k + I < clavium ? tempora[k] : 0.0f, &habitus[k]);
    }
    per (k = ZEPHYRUM; k < (i32)INCOLAE_ARTICULI; k++)
    {
        per (j = ZEPHYRUM; j < PROPRIETATES; j++)
        {
            si (!_canalem_coquere(statua, cyclus, habitus, tempora,
                clavium, k, (StatuaProprietas)j, scala, piscina))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Exposita
 * ================================================== */

interior b32
_corvus (
    constans IncolaePraescriptum* p)
{
    redde p->genus == INCOLAE_GENUS_CORVUS;
}

/* parvi citius gradiuntur */
interior f32
_duratio_gressus (
    constans IncolaePraescriptum* p)
{
    redde (_corvus(p) ? 0.72f : 0.86f) * (f32)sqrt((f64)p->statura);
}

interior f32
_passus (
    constans IncolaePraescriptum* p)
{
    redde _corvus(p) ? 0.27f : 0.22f;
}

f32
incola_motus_celeritas (
    constans IncolaePraescriptum* p)
{
    IncolaeMensurae m;

    incola_mensurae(p, &m);
    /* dimidio cycli pes stans duos passus retro it */
    redde 4.0f * _passus(p) * m.scala / _duratio_gressus(p);
}

b32
incola_motus_addere (
                       Statua* statua,
    constans IncolaePraescriptum* p,
                      Piscina* piscina)
{
    hic_manens constans Lex LEGES[II][INCOLAE_CYCLI] = {
        { _meles_stans, _meles_loquens, _meles_ambulans },
        { _corvus_stans, _corvus_loquens, _corvus_ambulans }
    };
    hic_manens constans character* constans TITULI[INCOLAE_CYCLI] = {
        "idle", "talk", "walk"
    };
    hic_manens constans f32 DURATIONES[II][INCOLAE_CYCLI] = {
        { 7.2f, 3.6f, 0.0f }, { 5.6f, 3.2f, 0.0f }
    };
    hic_manens constans f32 FREQUENTIAE[INCOLAE_CYCLI] = {
        20.0f, 24.0f, 30.0f
    };
    IncolaeMensurae  m;
             Natura  n;
       StatuaCyclus* cycli;
                i32  genus = _corvus(p) ? (i32)I : (i32)ZEPHYRUM;
                i32  k;

    si (!statua || statua->nodorum != (i32)INCOLAE_ARTICULI
        || statua->cyclorum)
    {
        redde FALSUM;
    }
    cycli = (StatuaCyclus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)INCOLAE_CYCLI * magnitudo(StatuaCyclus), VIII);
    si (!cycli)
    {
        redde FALSUM;
    }
    incola_mensurae(p, &m);
    n.crus      = m.crus / m.scala;
    n.passus    = _passus(p);
    n.speculum  = p->semen % II ? 1.0f : -1.0f;
    n.laeva     = p->laeva ? 0.3f : 1.0f;
    /* diarium ostentatur */
    n.dextra    = p->dextra && p->dextra != INCOLAE_RES_DIARIUM ? 0.3f
        : 1.0f;
    si (p->ornatus & INCOLAE_ORNATUS_SINUS)
    {
        /* manus e sinibus non exeunt */
        n.laeva   = 0.10f;
        n.dextra  = 0.10f;
    }
    per (k = ZEPHYRUM; k < (i32)INCOLAE_CYCLI; k++)
    {
        n.duratio = k == (i32)INCOLAE_CYCLUS_GRESSUS
            ? _duratio_gressus(p) : DURATIONES[genus][k];
        si (!_cyclum_coquere(statua, &cycli[k], TITULI[k], &n,
            LEGES[genus][k], FREQUENTIAE[k], m.scala, piscina))
        {
            redde FALSUM;
        }
    }
    statua->cycli     = cycli;
    statua->cyclorum  = (i32)INCOLAE_CYCLI;
    redde statua_finire(statua, piscina);
}
