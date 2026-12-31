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
#define UMBELLAE_LONGITUDO  0.95f   /* a manu ad cuspidem */
#define PREHENSIO_TEMPUS    0.50f   /* bucina a tergo in manum */

nomen structura {
    f32 gyrus[INCOLAE_ARTICULI][III];
    f32 motus[INCOLAE_ARTICULI][III];
    f32 oculus;        /* I apertus, 0 clausus */
    f32 bucina;        /* I in manu dextra, 0 a tergo */
    /* bracchia ad locum datum ducta: rotationes contra parentem */
                      f32 ductum[II];
    StereometriaQuaternio membra[II][III];
} Habitus;

nomen structura {
    f32 tempus;
    f32 valor;
} Clavis;

nomen structura Natura Natura;
nomen vacuum (*Lex) (constans Natura* n, f32 tempus, Habitus* h);

/* quid motum huius incolae mutet */
structura Natura {
    f32 duratio;
    f32 scala;         /* unitas corporis in mundo */
    Lex stans;         /* leges generis, a quibus opera oriuntur */
    Lex loquens;
    Lex ambulans;
    f32 crus;          /* longitudo in unitatibus corporis */
    f32 passus;        /* dimidium gradus, in eisdem */
    f32 speculum;      /* I aut -I: latus quo primum spectat */
    f32 laeva;         /* quantum manus gestu utatur */
    f32 dextra;
    /* puncta quietis in unitatibus corporis, a pedibus */
    StereometriaVector coxa;
    StereometriaVector umeri[II];
    StereometriaVector cubitus;    /* ab umero */
    StereometriaVector manus;      /* a cubito */
    StereometriaVector collum;
    StereometriaVector os;
    StereometriaVector bucinae_origo;
    StereometriaVector bucinae_axis;
                   f32 inclinatio;    /* bracchii quieti, radiani */
                   b32 umbella;       /* in laeva: terram pulsat */
                   b32 mensoria;      /* taenia a collo pendens */
                   b32 bucinator;
};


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
    f32 a   = claves[numerus - I].tempus - duratio;
    f32 va  = claves[numerus - I].valor;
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


/* ==================================================
 * Bracchium ad locum ductum
 * ================================================== */

/* rotatio brevissima quae @a in @b fert (ambo longitudinis I) */
interior StereometriaQuaternio
_ab_ad (
    StereometriaVector a,
    StereometriaVector b)
{
    StereometriaVector c = stereometria_crux(a, b);
                   f32 d = stereometria_productum(a, b);

    d = d > 1.0f ? 1.0f : d < -1.0f ? -1.0f : d;
    redde stereometria_quaternio_ex_axe(c, (f32)acos((f64)d));
}

/* manus @latus in @locum corporis (a coxa) venit, @directio rei
 * gestae rotatio in corpore. Si locus longius abest quam bracchium,
 * res ipsa residuum it. @vis: 0 motus ceteri, I hic solus */
interior vacuum
_manum_ducere (
                  Habitus* h,
          constans Natura* n,
                      i32  latus,
       StereometriaVector  locus,
    StereometriaQuaternio  directio,
                      f32  vis)
{
       StereometriaVector umerus = stereometria_subtrahere(
           n->umeri[latus], n->coxa);
       StereometriaVector via = stereometria_subtrahere(locus, umerus);
       StereometriaVector axis;
       StereometriaVector latera;
       StereometriaVector cubitus;
       StereometriaVector residuum;
    StereometriaQuaternio superius;
    StereometriaQuaternio inferius;
                      f32 a = stereometria_longitudo(n->cubitus);
                      f32 b = stereometria_longitudo(n->manus);
                      f32 d = stereometria_longitudo(via);
                      f32 l;
                      f32 c;

    axis  = stereometria_normalizare(via);
    l     = d > (a + b) * 0.998f ? (a + b) * 0.998f : d;
    /* cubitus deorsum et extra flectitur */
    latera  = stereometria_vector(latus ? -0.7f : 0.7f, -0.7f, -0.25f);
    latera  = stereometria_normalizare(stereometria_subtrahere(latera,
        stereometria_scalare(axis, stereometria_productum(latera,
            axis))));
    c = (a * a + l * l - b * b) / (2.0f * a * l);
    c = c > 1.0f ? 1.0f : c < -1.0f ? -1.0f : c;
    cubitus  = stereometria_addere(stereometria_scalare(axis, a * c),
        stereometria_scalare(latera, a * (f32)sqrt((f64)(1.0f - c
            * c))));
    superius = _ab_ad(stereometria_normalizare(n->cubitus),
        stereometria_normalizare(cubitus));
    inferius = _ab_ad(stereometria_normalizare(n->manus),
        stereometria_normalizare(stereometria_subtrahere(
            stereometria_scalare(axis, l), cubitus)));
    residuum = stereometria_quaternio_revertere(inferius,
        stereometria_scalare(axis, (d - l) * vis));
    h->ductum[latus]            = vis;
    h->membra[latus][ZEPHYRUM]  = superius;
    h->membra[latus][I]          = stereometria_quaternio_multiplicare(
        stereometria_quaternio_coniugare(superius), inferius);
    h->membra[latus][II]         = stereometria_quaternio_multiplicare(
        stereometria_quaternio_coniugare(inferius), directio);
    _movere(h, INCOLAE_MANUS_SINISTRA + latus, residuum.x, residuum.y,
        residuum.z);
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

/* umbella ut baculum: semel per cyclum, cum pede dextro, cuspis terram
 * tangit et ibi manet dum corpus praeterit. @p: phasis gressus */
interior vacuum
_umbellam_pulsare (
             Habitus* h,
     constans Natura* n,
                 f32  p)
{
    StereometriaQuaternio corpus = _quaternio(h->gyrus[INCOLAE_CORPUS]);
    StereometriaQuaternio declinatio;
       StereometriaVector manus;
                      f32 sursum = 0.0f;
                      f32 z;
                      f32 a;

    p = p + 0.5f;
    p -= (f32)floor((f64)p);
    si (p < 0.5f)
    {
        z = n->passus * (1.0f - 4.0f * p);
    }
    alioquin
    {
        f32 u = (p - 0.5f) * 2.0f;

        z       = n->passus * (2.0f * _lenire(u) - 1.0f);
        sursum  = 0.16f * _sin(u * 0.5f);
    }
    /* cuspis in @z + X partes, manus tardius it: umbella inclinatur */
    a      = (f32)asin((f64)(z * 0.55f / UMBELLAE_LONGITUDO));
    manus  = stereometria_vector(n->umeri[ZEPHYRUM].x
        + (f32)sin((f64)n->inclinatio) * (stereometria_longitudo(
            n->cubitus) + stereometria_longitudo(n->manus)) * 0.97f,
        UMBELLAE_LONGITUDO * (f32)cos((f64)a) + sursum, 0.12f + z
            * 0.45f);
    declinatio   =
        stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
        0.0f, 0.0f), -a);
    /* ex mundo in corpus motum */
    manus    = stereometria_subtrahere(manus, n->coxa);
    manus.x  -= h->motus[INCOLAE_CORPUS][ZEPHYRUM];
    manus.y  -= h->motus[INCOLAE_CORPUS][I];
    manus.z  -= h->motus[INCOLAE_CORPUS][II];
    manus    = stereometria_quaternio_revertere(corpus, manus);
    _manum_ducere(h, n, ZEPHYRUM, manus,
        stereometria_quaternio_multiplicare(
            stereometria_quaternio_coniugare(corpus), declinatio),
            1.0f);
}


/* ==================================================
 * Bucina
 * ================================================== */

/* a tergo prehenditur, circa latus ad os venit, cantus brevis et
 * longus, eadem via redit */
interior vacuum
_bucinam_canere (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    StereometriaVector locus;
    StereometriaVector axis;
    StereometriaVector os;
    StereometriaVector latus   = stereometria_vector(-1.02f, 1.85f,
        0.35f);
    StereometriaVector obliquus = stereometria_vector(-0.55f, 0.05f,
        0.83f);
    f32 r = t < n->duratio - t ? t : n->duratio - t;
    f32 cantus = _ictus(t, 1.95f, 0.22f) + (t > 2.35f && t < 3.55f
        ? _lenire(t < 2.50f ? (t - 2.35f) / 0.15f : t > 3.35f ? (3.55f
            - t) / 0.20f : 1.0f) : 0.0f);
    f32 u;

    u = r < 0.75f ? 0.0f : r > 1.55f ? 1.0f : _lenire((r - 0.75f)
        / 0.80f);
    _gyrare(h, INCOLAE_CORPUS, -3.0f * u - 2.0f * cantus, -9.0f * u,
        0.0f);
    _gyrare(h, INCOLAE_CAPUT, -9.0f * u - 3.0f * cantus, -36.0f * u,
        0.0f);
    _gyrare(h, INCOLAE_MANDIBULA, 5.0f * u + 4.0f * cantus, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -2.0f * cantus, 0.0f, 0.0f);
    h->bucina = r > PREHENSIO_TEMPUS ? 1.0f : 0.0f;
    /* locus oris: cum capite vertitur */
    os = stereometria_addere(stereometria_subtrahere(n->collum,
        n->coxa), stereometria_quaternio_vertere(_quaternio(
            h->gyrus[INCOLAE_CAPUT]), stereometria_subtrahere(n->os,
                n->collum)));
    axis = stereometria_quaternio_vertere(_quaternio(
        h->gyrus[INCOLAE_CAPUT]), stereometria_vector(0.0f, 0.06f,
            1.0f));
    axis   = stereometria_normalizare(axis);
    latus  = stereometria_subtrahere(latus, n->coxa);
    si (r < 1.05f)
    {
        u = r < PREHENSIO_TEMPUS ? 0.0f : _lenire((r - PREHENSIO_TEMPUS)
            / (1.05f - PREHENSIO_TEMPUS));
        locus = stereometria_miscere(stereometria_subtrahere(
            stereometria_addere(n->bucinae_origo,
                stereometria_scalare(n->bucinae_axis,
                    INCOLAE_BUCINAE_PREHENSIO)), n->coxa), latus, u);
        axis = stereometria_miscere(n->bucinae_axis, obliquus, u);
    }
    alioquin
    {
        u = r > 1.55f ? 1.0f : _lenire((r - 1.05f) / 0.50f);
        locus = stereometria_miscere(latus, stereometria_addere(os,
            stereometria_scalare(axis, INCOLAE_BUCINAE_PREHENSIO)), u);
        axis = stereometria_miscere(obliquus, axis, u);
    }
    _manum_ducere(h, n, I, locus, _ab_ad(stereometria_vector(0.0f, 0.0f,
        1.0f), stereometria_normalizare(axis)), r < 0.45f ? _lenire(r
            / 0.45f) : 1.0f);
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
    f32 s = n->speculum;
    f32 spiritus = _sin(2.0f * t / n->duratio);
    f32 inclinatio = PER_CLAVES(t, n, LATUS, 0.0f) * s;
    f32 gyrus = PER_CLAVES(t, n, GYRUS, 0.0f) * s;
    f32 auris = _ictus(t, 2.3f, 0.14f) + _ictus(t, 2.6f, 0.14f);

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
    f32 nutus = PER_CLAVES(t, n, NUTUS, 0.0f);
    f32 gyrus = PER_CLAVES(t, n, GYRUS, 0.0f);
    f32 latus = PER_CLAVES(t, n, LATUS, 0.0f);
    f32 dextra = PER_CLAVES(t, n, DEXTRA, 0.0f) * n->dextra;
    f32 laeva = PER_CLAVES(t, n, LAEVA, 0.0f) * n->laeva;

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
    si (n->umbella)
    {
        _umbellam_pulsare(h, n, p);
    }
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
                        f32 s = n->speculum;
                        f32 spiritus = _sin(3.0f * t / n->duratio);
                        f32 gyrus = PER_CLAVES(t, n, GYRUS, 0.13f) * s;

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
    f32 pronus = PER_CLAVES(t, n, PRONUS, 0.22f);
    f32 gyrus = PER_CLAVES(t, n, GYRUS, 0.14f);
    f32 latus = PER_CLAVES(t, n, LATUS, 0.14f);
    f32 dextra = PER_CLAVES(t, n, DEXTRA, 0.16f) * n->dextra;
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
    si (n->umbella)
    {
        _umbellam_pulsare(h, n, p);
    }
}


/* ==================================================
 * Opera: puteus, furnus, mensa, onera
 *
 * Altitudines rerum (putei, mensae, furni) mundi sunt, non corporis:
 * per scalam in unitates corporis vertuntur. +x laeva figurae est.
 * ================================================== */

/* locus mundi (pedes figurae in origine) a coxa corporis moti */
interior StereometriaVector
_in_corpus (
     constans Habitus* h,
      constans Natura* n,
                  f32  x,
                  f32  y,
                  f32  z)
{
    StereometriaVector q = stereometria_scalare(stereometria_vector(x,
        y, z), 1.0f / n->scala);

    q    = stereometria_subtrahere(q, n->coxa);
    q.x  -= h->motus[INCOLAE_CORPUS][ZEPHYRUM];
    q.y  -= h->motus[INCOLAE_CORPUS][I];
    q.z  -= h->motus[INCOLAE_CORPUS][II];
    redde stereometria_quaternio_revertere(_quaternio(
        h->gyrus[INCOLAE_CORPUS]), q);
}

/* manus ad locum mundi; res gesta @inclinatio (radiani, x+ frons
 * deorsum) a recta */
interior vacuum
_manum_mundo_ducere (
                Habitus* h,
        constans Natura* n,
                    i32  latus,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  inclinatio)
{
    _manum_ducere(h, n, latus, _in_corpus(h, n, x, y, z),
        stereometria_quaternio_multiplicare(
            stereometria_quaternio_coniugare(_quaternio(
                h->gyrus[INCOLAE_CORPUS])),
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), inclinatio)), 1.0f);
}

/* onus recte pendet ad latus, paulum elevatum ne terram tangat */
interior vacuum
_onus_pendere (
             Habitus* h,
     constans Natura* n,
                 i32  latus,
                 f32  oscillatio)
{
    f32 s = latus ? -1.0f : 1.0f;
    f32 x = s * (stereometria_longitudo(stereometria_vector(
        n->umeri[latus].x, 0.0f, 0.0f)) + 0.34f) * n->scala;

    _manum_mundo_ducere(h, n, latus, x, INCOLAE_ONERIS_ALTITUDO, 0.03f
        + oscillatio, -0.8f * oscillatio);
}

/* funis manu super manum trahitur; @u: 0 imum .. I summum */
interior vacuum
_haurit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;
    f32 s = _sin(p);
    i32 k;

    _movere(h, INCOLAE_CORPUS, 0.0f, -0.05f - 0.03f * _cos(2.0f * p),
        -0.03f);
    _gyrare(h, INCOLAE_CORPUS, 7.0f - 3.0f * _cos(2.0f * p), 5.0f * s,
        0.0f);
    _gyrare(h, INCOLAE_CAPUT, -10.0f + 2.0f * _cos(2.0f * p), -5.0f * s,
        2.0f * s);
    _gyrare(h, INCOLAE_CAUDA, 4.0f * _cos(2.0f * p), 5.0f * s, 0.0f);
    _gyrare(h, INCOLAE_SACCUS, -5.0f, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -5.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 q = p + 0.5f * (f32)k;
        f32 u;
        f32 extra = 0.0f;
        f32 y;

        q -= (f32)floor((f64)q);
        si (q < 0.56f)
        {
            u = 1.0f - _lenire(q / 0.56f);
        }
        alioquin
        {
            /* soluta redit, a fune paulum recedit */
            u      = _lenire((q - 0.56f) / 0.44f);
            extra  = 0.07f * _sin((q - 0.56f) / 0.88f);
        }
        y = INCOLAE_FUNIS_IMUM + (INCOLAE_FUNIS_SUMMUM
            - INCOLAE_FUNIS_IMUM) * u;
        _manum_mundo_ducere(h, n, k, (k ? -1.0f : 1.0f) * (0.02f
            + extra), y, INCOLAE_FUNIS_Z(y), -0.4f);
    }
    h->oculus = 1.0f - 0.92f * _ictus(p, 0.3f, 0.06f);
}

f32
incola_funis_tractus (
    f32 tempus)
{
    /* manus altera alteram dimidio cyclo sequitur; quaeque obliqua it */
    f32 tractus  = (INCOLAE_FUNIS_SUMMUM - INCOLAE_FUNIS_IMUM) * 1.186f;
    f32 p        = 2.0f * tempus / INCOLAE_FUNIS_DURATIO;
    f32 plenae   = (f32)floor((f64)p);

    redde tractus * (plenae + _lenire((p - plenae) * 0.5f / 0.56f)
        / _lenire(0.5f / 0.56f));
}

/* pondus corporis in massam, deinde massa volvitur */
interior vacuum
_subigit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;
    f32 s = _sin(p);
    f32 u = p < 0.45f ? _lenire(p / 0.45f) : 1.0f - _lenire((p - 0.45f)
        / 0.55f);
    i32 k;

    _movere(h, INCOLAE_CORPUS, 0.0f, 0.03f * (1.0f - u), 0.05f * u);
    _gyrare(h, INCOLAE_CORPUS, 3.0f + 10.0f * u, 2.0f * s, 0.0f);
    _gyrare(h, INCOLAE_CAPUT, 9.0f - 4.0f * u, 0.0f, 3.0f * s);
    _gyrare(h, INCOLAE_CAUDA, 6.0f * u, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -3.0f - 9.0f * u, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* altera manus paulo ante alteram */
        f32 v = u + (k ? -0.12f : 0.12f) * _sin(p + 0.25f);

        _manum_mundo_ducere(h, n, k, k ? -0.09f : 0.09f,
            INCOLAE_MENSAE_ALTITUDO + 0.16f - 0.08f * u, 0.36f + 0.16f
                * v, 0.7f * u);
    }
    h->oculus = 1.0f - 0.92f * _ictus(p, 0.8f, 0.05f);
}

/* pala in os furni it, quatitur, redit; interea in ignem spectat */
interior vacuum
_coquit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    hic_manens constans Clavis PALA[]   = {
        { 0.9f, 0.0f }, { 1.9f, 1.0f }, { 2.1f, 0.86f },
        { 2.3f, 1.0f }, { 2.5f, 0.88f }, { 2.7f, 1.0f },
        { 3.7f, 0.0f }
    };
    hic_manens constans Clavis GYRUS[]  = {
        { 0.8f, 0.0f }, { 2.6f, 0.0f }, { 4.1f, 20.0f },
        { 5.0f, 14.0f }, { 5.6f, 0.0f }
    };
    f32 u = PER_CLAVES(t, n, PALA, 0.0f);
    f32 g = PER_CLAVES(t, n, GYRUS, 0.4f) * n->speculum;
    f32 v = _sin(2.0f * t / n->duratio);
    f32 y;
    f32 z;

    _movere(h, INCOLAE_CORPUS, 0.0f, -0.05f * u, 0.10f * u - 0.02f);
    _gyrare(h, INCOLAE_CORPUS, 1.0f + 10.0f * u, -16.0f + 12.0f * u,
        0.0f);
    _gyrare(h, INCOLAE_CAPUT, 3.0f + 0.6f * v, 14.0f - 10.0f * u + g,
        0.05f * g);
    _gyrare(h, INCOLAE_CAUDA, 5.0f * u, 2.0f * v, 0.0f);
    _gyrare(h, INCOLAE_SACCUS, -6.0f * u, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -8.0f * u, 0.0f, 0.0f);
    y = 0.90f + 0.12f * u + 0.006f * v;
    z = 0.04f + 0.32f * u;
    _manum_mundo_ducere(h, n, I, -0.20f, y, z, 0.0f);
    /* laeva per hastile labitur */
    _manum_mundo_ducere(h, n, ZEPHYRUM, -0.17f, y + 0.02f, z + 0.36f
        - 0.10f * u, 0.0f);
    h->oculus = _ictus(t, 4.0f, 0.1f) > 0.0f || _ictus(t, 5.4f, 0.1f)
        > 0.0f ? 0.1f : 1.0f;
}

/* venditor panem ostentat et clamat */
interior vacuum
_vendit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;
    f32 v = _sin(II * p);

    n->loquens(n, t, h);
    _manum_mundo_ducere(h, n, I, -0.27f + 0.05f * _sin(p), 0.98f
        + 0.05f * v, 0.36f + 0.03f * _cos(p), 0.0f);
}

/* corbis in laeva; dextra ad mensam it, panem capit, in corbem ponit */
interior vacuum
_emit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    hic_manens constans Clavis X_MANUS[]  = {
        { 1.2f, -0.24f }, { 2.0f, -0.12f }, { 2.5f, -0.12f },
        { 3.4f, 0.16f }, { 3.8f, 0.16f }, { 4.8f, -0.24f }
    };
    hic_manens constans Clavis Y_MANUS[]  = {
        { 1.2f, 0.62f }, { 2.0f, 1.10f }, { 2.5f, 1.12f },
        { 3.4f, 0.80f }, { 3.8f, 0.76f }, { 4.8f, 0.62f }
    };
    hic_manens constans Clavis Z_MANUS[]  = {
        { 1.2f, 0.12f }, { 2.0f, 0.50f }, { 2.5f, 0.50f },
        { 3.4f, 0.32f }, { 3.8f, 0.32f }, { 4.8f, 0.12f }
    };
    hic_manens constans Clavis NUTUS[]    = {
        { 0.4f, 0.0f }, { 1.0f, 2.0f }, { 2.2f, 6.0f }, { 3.5f, 15.0f },
        { 4.3f, 0.0f }, { 4.6f, 9.0f }, { 4.9f, 0.0f }
    };
    hic_manens constans Clavis GYRUS[]    = {
        { 0.4f, 0.0f }, { 2.4f, -4.0f }, { 3.5f, 16.0f },
        { 4.4f, 0.0f }
    };
    f32 pronus    = 9.0f * _ictus(t, 2.25f, 1.1f);
    f32 spiritus  = _sin(2.0f * t / n->duratio);

    _gyrare(h, INCOLAE_CORPUS, pronus + 0.8f * spiritus, 0.0f, 0.0f);
    _gyrare(h, INCOLAE_CAPUT, PER_CLAVES(t, n, NUTUS, 0.0f) - 0.6f
        * pronus, PER_CLAVES(t, n, GYRUS, 0.4f), 0.0f);
    _gyrare(h, INCOLAE_CAUDA, 2.0f * spiritus, 4.0f * spiritus, 0.0f);
    _gyrare(h, INCOLAE_STOLA_ANTERIOR, -pronus, 0.0f, 0.0f);
    _manum_mundo_ducere(h, n, ZEPHYRUM, 0.26f, 0.72f, 0.26f, 0.0f);
    _manum_mundo_ducere(h, n, I, PER_CLAVES(t, n, X_MANUS, 0.0f),
        PER_CLAVES(t, n, Y_MANUS, 0.0f), PER_CLAVES(t, n, Z_MANUS,
            0.0f), 0.0f);
    h->oculus = _ictus(t, 0.7f, 0.1f) > 0.0f || _ictus(t, 4.4f, 0.1f)
        > 0.0f ? 0.1f : 1.0f;
}

/* gressus ordinarius, onere in dextra: corpus ad laevam inclinatur */
interior vacuum
_portat (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    f32 p = t / n->duratio;

    n->ambulans(n, t, h);
    h->gyrus[INCOLAE_CORPUS][II]               += 5.0f;
    h->gyrus[INCOLAE_CAPUT][II]                -= 4.0f;
    h->gyrus[INCOLAE_BRACCHIUM_SINISTRUM][II]  += 13.0f;
    _onus_pendere(h, n, I, 0.030f * _cos(p - 0.1f));
}

interior vacuum
_tenet (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    n->stans(n, t, h);
    h->gyrus[INCOLAE_CORPUS][II]  += 3.0f;
    h->gyrus[INCOLAE_CAPUT][II]   -= 3.0f;
    _onus_pendere(h, n, I, 0.004f * _sin(t / n->duratio));
}

/* saccus aut fascis ante pectus, bracchiis ambobus */
interior vacuum
_onus_amplecti (
             Habitus* h,
     constans Natura* n)
{
    h->gyrus[INCOLAE_CORPUS][ZEPHYRUM]  -= 6.0f;
    h->gyrus[INCOLAE_CAPUT][ZEPHYRUM]   += 3.0f;
    _manum_mundo_ducere(h, n, ZEPHYRUM, 0.17f, 0.62f, 0.44f, 0.0f);
    _manum_mundo_ducere(h, n, I, -0.17f, 0.62f, 0.44f, 0.0f);
}

interior vacuum
_gerit (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    n->ambulans(n, t, h);
    h->gyrus[INCOLAE_CORPUS][I] *= 0.4f;
    _onus_amplecti(h, n);
}

interior vacuum
_sustinet (
    constans Natura* n,
                f32  t,
            Habitus* h)
{
    n->stans(n, t, h);
    _onus_amplecti(h, n);
}


/* ==================================================
 * Coctio
 * ================================================== */

interior b32
_oculus (
    i32 articulus)
{
    redde articulus == INCOLAE_OCULUS_SINISTER || articulus
        == INCOLAE_OCULUS_DEXTER;
}

/* cuius bracchii sit articulus: 0 laevi, I dextri, II neutrius */
interior i32
_latus (
    i32 articulus)
{
    commutatio (articulus)
    {
        casus INCOLAE_BRACCHIUM_SINISTRUM:
        casus INCOLAE_ANTEBRACCHIUM_SINISTRUM:
        casus INCOLAE_MANUS_SINISTRA:
            redde ZEPHYRUM;
        casus INCOLAE_BRACCHIUM_DEXTRUM:
        casus INCOLAE_ANTEBRACCHIUM_DEXTRUM:
        casus INCOLAE_MANUS_DEXTRA:
            redde I;
        ordinarius:
            redde II;
    }
}

/* 0 bracchium, I antebracchium, II manus */
interior i32
_membrum (
    i32 articulus)
{
    si (   articulus == INCOLAE_BRACCHIUM_SINISTRUM
        || articulus == INCOLAE_BRACCHIUM_DEXTRUM)
    {
        redde ZEPHYRUM;
    }
    redde articulus == INCOLAE_ANTEBRACCHIUM_SINISTRUM || articulus
        == INCOLAE_ANTEBRACCHIUM_DEXTRUM ? I : II;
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
        i32 latus = _latus(articulus);

        q = stereometria_quaternio_multiplicare(_quaternio(
            h->gyrus[articulus]), nodus->rotatio);
        si (latus < II && h->ductum[latus] > 0.0f)
        {
            q = stereometria_quaternio_slerp(q,
                h->membra[latus][_membrum(articulus)],
                    h->ductum[latus]);
        }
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
    si (h->bucina > 0.0f && articulus == INCOLAE_MANUS_DEXTRA)
    {
        v[ZEPHYRUM]  = h->bucina;
        v[I]         = h->bucina;
        v[II]        = h->bucina;
    }
    si (h->bucina > 0.0f && articulus == INCOLAE_SACCUS)
    {
        v[ZEPHYRUM]  = 1.0f - h->bucina;
        v[I]         = 1.0f - h->bucina;
        v[II]        = 1.0f - h->bucina;
    }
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
    n = _valores(&statua->nodi[articulus], &quies, articulus,
        proprietas,
        scala, v);
    per (k = ZEPHYRUM; k < clavium && !movetur; k++)
    {
        (vacuum)_valores(&statua->nodi[articulus], &habitus[k],
            articulus, proprietas, scala, w);
        per (j = ZEPHYRUM; j < n; j++)
        {
            movetur = movetur
                || fabs((f64)(w[j] - v[j])) > (f64)MINIMUM;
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
        si (natura->bucinator)
        {
            /* bucina sub cingulo fixa est, non ut pera pendet */
            _gyrare(&habitus[k], INCOLAE_SACCUS, 0.0f, 0.0f, 0.0f);
        }
        si (natura->mensoria)
        {
            /* in veste iacet: prorsum sola movetur, latius in latera */
            f32* g = habitus[k].gyrus[INCOLAE_SACCUS];

            _gyrare(&habitus[k], INCOLAE_SACCUS, -4.0f - 0.45f
                * g[ZEPHYRUM], 0.0f, 0.6f * g[ZEPHYRUM]);
        }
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

/* puncta quietis ex nodis statuae: mensurae semel scribuntur, in
 * incola.c */
interior vacuum
_puncta_legere (
                      Natura* n,
             constans Statua* statua,
    constans IncolaeMensurae* m)
{
    constans StatuaNodus* nodi  = statua->nodi;
                     f32  s     = 1.0f / m->scala;
                     i32  k;

    n->coxa = stereometria_scalare(nodi[INCOLAE_CORPUS].translatio, s);
    per (k = ZEPHYRUM; k < II; k++)
    {
        n->umeri[k] = stereometria_addere(n->coxa, stereometria_scalare(
            nodi[INCOLAE_BRACCHIUM_SINISTRUM + II * k].translatio, s));
    }
    n->cubitus = stereometria_scalare(
        nodi[INCOLAE_ANTEBRACCHIUM_SINISTRUM].translatio, s);
    n->manus   = stereometria_scalare(
        nodi[INCOLAE_MANUS_SINISTRA].translatio, s);
    n->collum  = stereometria_addere(n->coxa, stereometria_scalare(
        nodi[INCOLAE_CAPUT].translatio, s));
    n->inclinatio = 2.0f * (f32)asin((f64)nodi[
        INCOLAE_BRACCHIUM_SINISTRUM].rotatio.z);
    n->os             = m->os;
    n->bucinae_origo  = m->bucinae_origo;
    n->bucinae_axis   = m->bucinae_axis;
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

interior vacuum
_naturam_legere (
                          Natura* n,
                 constans Statua* statua,
    constans IncolaePraescriptum* p)
{
    IncolaeMensurae m;

    incola_mensurae(p, &m);
    memset(n, ZEPHYRUM, magnitudo(*n));
    _puncta_legere(n, statua, &m);
    n->scala      = m.scala;
    n->stans      = _corvus(p) ? _corvus_stans : _meles_stans;
    n->loquens    = _corvus(p) ? _corvus_loquens : _meles_loquens;
    n->ambulans   = _corvus(p) ? _corvus_ambulans : _meles_ambulans;
    n->umbella    = p->laeva == INCOLAE_RES_UMBELLA;
    n->mensoria   = (p->ornatus & INCOLAE_ORNATUS_MENSORIA) != ZEPHYRUM;
    n->bucinator  = (p->ornatus & INCOLAE_ORNATUS_BUCINA) != ZEPHYRUM;
    n->crus       = m.crus / m.scala;
    n->passus     = _passus(p);
    n->speculum   = p->semen % II ? 1.0f : -1.0f;
    n->laeva      = p->laeva ? 0.3f : 1.0f;
    /* diarium ostentatur */
    n->dextra    = p->dextra && p->dextra != INCOLAE_RES_DIARIUM ? 0.3f
        : 1.0f;
    si (p->ornatus & INCOLAE_ORNATUS_SINUS)
    {
        /* manus e sinibus non exeunt */
        n->laeva   = 0.10f;
        n->dextra  = 0.10f;
    }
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
             Natura  n;
       StatuaCyclus* cycli;
                i32  genus = _corvus(p) ? (i32)I : (i32)ZEPHYRUM;
                i32  k;

    si (   !statua || statua->nodorum != (i32)INCOLAE_ARTICULI
        || statua->cyclorum)
    {
        redde FALSUM;
    }
    cycli = (StatuaCyclus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(INCOLAE_CYCLI + I) * magnitudo(StatuaCyclus),
        VIII);
    si (!cycli)
    {
        redde FALSUM;
    }
    _naturam_legere(&n, statua, p);
    per (k = ZEPHYRUM; k < (i32)INCOLAE_CYCLI; k++)
    {
        n.duratio = k == (i32)INCOLAE_CYCLUS_GRESSUS
            ? _duratio_gressus(p) : DURATIONES[genus][k];
        si (!_cyclum_coquere(statua, &cycli[k], TITULI[k], &n,
            LEGES[genus][k], FREQUENTIAE[k], n.scala, piscina))
        {
            redde FALSUM;
        }
    }
    statua->cycli     = cycli;
    statua->cyclorum  = (i32)INCOLAE_CYCLI;
    si (n.bucinator)
    {
        n.duratio = 5.2f;
        si (!_cyclum_coquere(statua, &cycli[INCOLAE_CYCLUS_BUCINA],
            "horn", &n, _bucinam_canere, 24.0f, n.scala, piscina))
        {
            redde FALSUM;
        }
        statua->cyclorum++;
    }
    redde statua_finire(statua, piscina);
}

s32
incola_opus_cyclus (
    s32 opus)
{
    redde opus < ZEPHYRUM || opus >= (s32)INCOLAE_OPERUM
        ? (s32)INCOLAE_CYCLUS_QUIES : (s32)INCOLAE_CYCLUS_OPUS_PRIMUM
            + opus;
}

b32
incola_opera_addere (
                          Statua* statua,
    constans IncolaePraescriptum* p,
                         Piscina* piscina)
{
    hic_manens constans Lex LEGES[INCOLAE_OPERUM] = {
        _haurit, _subigit, _coquit, _vendit, _emit, _portat, _tenet,
        _gerit, _sustinet
    };
    hic_manens constans character* constans TITULI[INCOLAE_OPERUM] = {
        "draw", "knead", "bake", "sell", "buy", "carry", "hold",
        "hug_walk", "hug"
    };
    /* 0: quanta gressus aut quies generis */
    hic_manens constans f32 DURATIONES[INCOLAE_OPERUM] = {
        INCOLAE_FUNIS_DURATIO, 1.5f, 6.0f, -1.0f,
            INCOLAE_EMPTIO_DURATIO, 0.0f, -2.0f,
            0.0f, -2.0f
    };
             Natura  n;
       StatuaCyclus* cycli;
                i32  k;

    si (   !statua || !p || statua->nodorum != (i32)INCOLAE_ARTICULI
        || statua->cyclorum < (i32)INCOLAE_CYCLI
        || statua->cyclorum > (i32)INCOLAE_CYCLUS_OPUS_PRIMUM)
    {
        redde FALSUM;
    }
    cycli = (StatuaCyclus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)((i32)INCOLAE_CYCLUS_OPUS_PRIMUM
            + (i32)INCOLAE_OPERUM) * magnitudo(StatuaCyclus), VIII);
    si (!cycli)
    {
        redde FALSUM;
    }
    memcpy(cycli, statua->cycli, statua->cyclorum
        * magnitudo(StatuaCyclus));
    per (k = statua->cyclorum; k < (i32)INCOLAE_CYCLUS_OPUS_PRIMUM; k++)
    {
        cycli[k] = statua->cycli[INCOLAE_CYCLUS_QUIES];
    }
    _naturam_legere(&n, statua, p);
    per (k = ZEPHYRUM; k < (i32)INCOLAE_OPERUM; k++)
    {
        f32 d = DURATIONES[k];

        n.duratio = d > 0.0f ? d : d == 0.0f ? _duratio_gressus(p)
            : statua->cycli[d < -1.5f ? INCOLAE_CYCLUS_QUIES
                : INCOLAE_CYCLUS_SERMO].duratio;
        si (!_cyclum_coquere(statua,
            &cycli[(i32)INCOLAE_CYCLUS_OPUS_PRIMUM + k], TITULI[k], &n,
            LEGES[k], d == 0.0f ? 30.0f : 24.0f, n.scala, piscina))
        {
            redde FALSUM;
        }
    }
    statua->cycli     = cycli;
    statua->cyclorum  = (i32)INCOLAE_CYCLUS_OPUS_PRIMUM
        + (i32)INCOLAE_OPERUM;
    redde statua_finire(statua, piscina);
}

vacuum
incola_caput_vertere (
    StereometriaMatrix* matrices,
                   f32  angulus)
{
    hic_manens constans i32 PARTES[VII] = {
        INCOLAE_CAPUT, INCOLAE_PILLEUS, INCOLAE_OCULUS_SINISTER,
        INCOLAE_OCULUS_DEXTER, INCOLAE_AURIS_SINISTRA,
        INCOLAE_AURIS_DEXTRA, INCOLAE_MANDIBULA
    };
          constans f32* e = matrices[INCOLAE_CAPUT].e;
    StereometriaMatrix  gyrus;
                   i32  k;

    si (angulus < 0.001f && angulus > -0.001f)
    {
        redde;
    }
    gyrus = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(e[XII], e[XIII], e[XIV])),
        stereometria_multiplicare(stereometria_rotatio_y(angulus),
            stereometria_translatio(stereometria_vector(-e[XII],
                -e[XIII], -e[XIV]))));
    per (k = ZEPHYRUM; k < VII; k++)
    {
        matrices[PARTES[k]] = stereometria_multiplicare(gyrus,
            matrices[PARTES[k]]);
    }
}
