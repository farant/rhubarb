/* genitor_tholus_graniti.c - vide genitor_tholus_graniti.h */
#include "genitor_tholus_graniti.h"
#include "granitum.h"
#include "granitum_moles.h"
#include "mathematica.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PAR_LATITUDO    (GRANITUM_PARAMETRA)
#define PAR_ALTITUDO    (GRANITUM_PARAMETRA + I)
#define PAR_ELONGATIO   (GRANITUM_PARAMETRA + II)
#define PAR_CONVEXITAS  (GRANITUM_PARAMETRA + III)
#define PAR_PLANITIES   (GRANITUM_PARAMETRA + IV)
#define PAR_CRUSTAE     (GRANITUM_PARAMETRA + V)
#define PAR_CRASSITUDO  (GRANITUM_PARAMETRA + VI)
#define PAR_CICATRICES  (GRANITUM_PARAMETRA + VII)
#define PAR_RIMAE       (GRANITUM_PARAMETRA + VIII)
#define PAR_ABSCISSA    (GRANITUM_PARAMETRA + IX)
#define PAR_GLACIES     (GRANITUM_PARAMETRA + X)
#define PAR_RUINA       (GRANITUM_PARAMETRA + XI)
#define PAR_VESTIS      (GRANITUM_PARAMETRA + XII)
#define PAR_CELLA       (GRANITUM_PARAMETRA + XIII)
#define PROPRIA         XIV

#define CRUSTAE_MAXIMAE     IV
#define CICATRICES_MAXIMAE  VII
#define GRADUS_GLACIEI      V
#define PI_VERUS            3.14159265f
#define LONGE               100000.0f
#define CRESCIT             1.45f    /* 3.2.3 */

#define RIVUS_CICATRICUM    1031u
#define RIVUS_VENTRIS       1033u
#define RIVUS_MARGINIS      1039u
#define RIVUS_RIMARUM       1049u
#define RIVUS_FRONTIS       1051u
#define RIVUS_SAXORUM       1061u

hic_manens constans GenitorParametrum PARAMETRA_THOLI[PROPRIA] = {
    { "latitudo", "7.1.1 width across the foot (ft)",
        80.0f, 600.0f, 240.0f, 10.0f },
    { "altitudo", "7.1.2 height (ft)",
        15.0f, 400.0f, 110.0f, 5.0f },
    { "elongatio", "7.1.3 length over width",
        1.0f, 3.0f, 1.35f, 0.05f },
    { "convexitas", "7.1.4 low arch to steep bell",
        0.0f, 1.0f, 0.45f, 0.05f },
    { "planities", "7.1.5 flat top", 0.0f, 1.0f, 0.15f, 0.05f },
    { "crustae", "3.2.4 shells that can fall away",
        0.0f, 4.0f, 3.0f, 1.0f },
    { "crassitudo", "3.2.2 outer shell thickness (ft)",
        1.0f, 16.0f, 6.0f, 0.5f },
    { "cicatrices", "6.6.1 how much of the shells has fallen",
        0.0f, 1.0f, 0.55f, 0.05f },
    { "rimae", "water runnels and cracks",
        0.0f, 1.0f, 0.3f, 0.05f },
    { "abscissa", "7.1.9 one side cut off, 0 = whole",
        0.0f, 1.0f, 0.0f, 0.05f },
    { "glacies", "7.1.8 ice: one side a ramp, one plucked",
        0.0f, 1.0f, 0.0f, 0.05f },
    { "ruina", "fallen slabs at the foot", 0.0f, 1.0f, 0.4f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 coarse .. 3 fine",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* arcus cicatricis: in angulo circum tholum et parte altitudinis */
nomen structura {
    f32 angulus;
    f32 latitudo;    /* dimidia, radiantes */
    f32 medium;      /* pars altitudinis */
    f32 altitudo;    /* dimidia, pars altitudinis */
} Cicatrix;

nomen structura {
         f32 a;           /* semiaxes pedis */
         f32 b;
         f32 alta;
         f32 potentia;    /* profilum: r^potentia + h^altera = I */
         f32 altera;
         f32 rimae;
         f32 abscissa;    /* locus plani secundum z; LONGE sine eo */
         f32 glacies;
         f32 crustae[CRUSTAE_MAXIMAE + I];   /* profunditas */
         i32 crustarum;
         i32 cicatricum;
    Cicatrix cicatrices[CICATRICES_MAXIMAE];
         f32 ruina;
         f32 directio_s;
         f32 directio_c;
         i32 semen;
} Tholus;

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
_strepitus (
    constans Tholus* q,
                f32  x,
                f32  y,
                f32  z,
                i32  rivus)
{
    redde granitum_moles_strepitus(stereometria_vector(x, y, z),
        rivus + q->semen * XXXI);
}

/* corpus integrum, sine crustis lapsis. *radius: distantia ab axe,
 * pars semiaxis */
interior f32
_integrum (
    constans Tholus* q,
                f32  x,
                f32  y,
                f32  z,
                f32* radius)
{
    f32 u = x / q->a;
    f32 w = z / q->b;
    f32 r = (f32)sqrt((f64)(u * u + w * w)) + 0.0001f;
    f32 h = _maior(0.0f, y) / q->alta;
    f32 m = 1.9f / q->b;
    f32 pr;
    f32 ph;
    f32 g_r;
    f32 g_h;

    *radius = r;
    /* venter inaequalis: non tornatus */
    r *= 1.0f + 0.07f * _strepitus(q, x * m, y * m * 0.6f, z * m,
        RIVUS_VENTRIS) + 0.03f * _strepitus(q, x * m * 2.7f, y * m
            * 1.4f, z * m * 2.7f, RIVUS_VENTRIS + I);
    pr   = (f32)mathematica_potentia((f64)r, (f64)(q->potentia - 1.0f));
    ph   = h > 0.0f ? (f32)mathematica_potentia((f64)h,
        (f64)(q->altera - 1.0f)) : 0.0f;
    /* declivitas: r crescit per I / semiaxis secundum radium suum */
    g_r  = q->potentia * pr * (f32)sqrt((f64)(u * u / (q->a * q->a)
        + w * w / (q->b * q->b))) / _maior(*radius, 0.0001f);
    g_h  = q->altera * ph / q->alta;
    redde (pr * r + ph * h - 1.0f) / _maior(0.35f / q->b,
        (f32)sqrt((f64)(g_r * g_r + g_h * g_h)));
}

/* quam longe punctum INTRA cicatricem ordinis 'crusta' sit, unitates
 * (negativum: extra omnes) */
interior f32
_in_cicatrice (
    constans Tholus* q,
                f32  angulus,
                f32  h,
                f32  ora,
                i32  crusta)
{
    f32 optimum = -LONGE;
    /* interior cicatrix intra exteriorem iacet */
    f32 pars = 1.0f - 0.24f * (f32)crusta;
    i32 k;

    per (k = ZEPHYRUM; k < q->cicatricum; k++)
    {
        constans Cicatrix* c     = &q->cicatrices[k];
                      f32  d     = angulus - c->angulus;
                      f32  lata  = c->latitudo * pars;
                      f32  alta  = c->altitudo * (pars * 0.5f + 0.5f);
                      f32  v;

        dum (d > PI_VERUS)
        {
            d -= 2.0f * PI_VERUS;
        }
        dum (d < -PI_VERUS)
        {
            d += 2.0f * PI_VERUS;
        }
        d /= lata;
        v = (h - c->medium) / alta;
        /* infra medium: usque ad pedem aperta, arcus non oculus */
        v = _maior(v, 0.0f);
        v = (1.0f - (f32)sqrt((f64)(d * d + v * v)) + ora)
            * _minor(lata * q->b, alta * q->alta);
        optimum = _maior(optimum, v);
    }
    redde optimum;
}

/* tabulae faciei fractae: fasciae erectae inter iuncturas, quaeque
 * obliquis in partes secta; pars quaeque gradum suum habet */
interior f32
_tabula (
    constans Tholus* q,
                f32  x,
                f32  y,
                f32  lata,
                f32  longa,
                i32  rivus)
{
    s32 i;
    s32 j;

    x += 0.09f * y;
    i = (s32)floor((f64)(x / lata + 0.35f * (granitum_moles_fortuna(
        q->semen, (s32)floor((f64)(x / lata)), ZEPHYRUM, rivus)
        - 0.5f)));
    j = (s32)floor((f64)((y + 0.45f * x) / longa
        + granitum_moles_fortuna(q->semen, i, I, rivus)));
    redde (f32)floor((f64)(3.0f * granitum_moles_fortuna(q->semen,
        i * XXXVII + j, II, rivus))) - 1.0f;
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p)
{
    constans Tholus* q = (constans Tholus*)contextus;
                f32  x = p.x * q->directio_c + p.z * q->directio_s;
                f32  z = p.z * q->directio_c - p.x * q->directio_s;
                f32  r;
                f32  d = _integrum(q, x, p.y, z, &r);
                f32  exitus;
                f32  h = _maior(0.0f, p.y) / q->alta;
                f32  angulus;
                i32  k;

    si (d > q->alta * 0.35f + 8.0f)
    {
        redde d;
    }
    angulus = r > 0.02f ? (f32)mathematica_arcus_tangens(
        (f64)(z / q->b), (f64)(x / q->a)) : 0.0f;
    /* rivuli: angusti, deorsum per latera ardua */
    si (q->rimae > 0.0f && r > 0.3f)
    {
        f32 u = x / (r * q->a);
        f32 w = z / (r * q->b);
        f32 s = _strepitus(q, u * 5.0f + 0.5f * h, h * 1.6f, w * 5.0f,
            RIVUS_RIMARUM);

        s = 1.0f - _maior(-1.0f, _minor(1.0f, (s < 0.0f ? -s : s)
            * 11.0f));
        si (s > 0.0f)
        {
            d += q->rimae * 1.5f * s * _gradatio(0.45f, 0.8f, r)
                * _gradatio(-0.1f, 0.6f, _strepitus(q, u * 2.0f,
                    3.5f, w * 2.0f, RIVUS_RIMARUM + I));
        }
    }
    exitus = d + q->crustae[q->crustarum];
    si (q->crustarum > ZEPHYRUM)
    {
        f32 m    = 1.0f / 13.0f;

        per (k = ZEPHYRUM; k < q->crustarum; k++)
        {
            /* margo cuiusque crustae suus: anuli paralleli non sunt */
            f32 ora = 0.17f * _strepitus(q, x * m, p.y * m
                + 9.5f * (f32)k, z * m, RIVUS_MARGINIS)
                + 0.02f * _strepitus(q, x * m * 2.3f, p.y * m * 2.3f,
                    z * m * 2.3f, RIVUS_MARGINIS + I);

            exitus = _minor(exitus, _maior(d + q->crustae[k],
                _in_cicatrice(q, angulus, h, ora, k)));
        }
    }
    si (q->abscissa < LONGE)
    {
        /* frons erecta: tabulae iuncturarum passim prominent */
        f32 tabula = 1.2f * _tabula(q, x, p.y, 7.5f, 24.0f,
            RIVUS_FRONTIS) + 0.4f * _tabula(q, x, p.y, 3.4f, 9.0f,
                RIVUS_FRONTIS + III);

        exitus = _maior(exitus, z - q->abscissa - tabula
            + 0.05f * p.y);
    }
    si (q->glacies > 0.0f)
    {
        f32 scala = LONGE;
        s32 n;

        /* gradus evulsi in latere +x: petra manet ubi infra gradum
         * suum aut intra eum iacet */
        per (n = ZEPHYRUM; n <= GRADUS_GLACIEI; n++)
        {
            f32 pars = (f32)n / (f32)GRADUS_GLACIEI;
            f32 acies = 1.5f * _tabula(q, z, (f32)n * 40.0f, 6.5f,
                40.0f, RIVUS_FRONTIS + I);
            f32 locus = q->a * (1.0f - q->glacies * (0.22f + 0.7f
                * pars)) + acies;
            f32 summum = n == GRADUS_GLACIEI ? LONGE
                : q->alta * (0.16f + 0.86f * pars)
                    + 2.6f * _strepitus(q, z / 14.0f, (f32)n * 5.3f,
                        x / 14.0f, RIVUS_FRONTIS + II);

            scala = _minor(scala, _maior(x - locus, p.y - summum));
        }
        exitus = _maior(exitus, scala);
    }
    redde exitus;
}

interior vacuum
_saxa (
    constans vacuum* contextus,
            Solidum* solidum)
{
    constans Tholus* q        = (constans Tholus*)contextus;
                f32  mensura  = 1.2f + q->crustae[I] * 0.9f;
                i32  k;

    si (!(q->ruina > 0.0f))
    {
        redde;
    }
    /* sub cicatricibus: crusta quae cecidit */
    per (k = ZEPHYRUM; k < q->cicatricum; k++)
    {
        f32 a = q->cicatrices[k].angulus;
        f32 x = q->a * (f32)mathematica_cosinus((f64)a);
        f32 z = q->b * (f32)mathematica_sinus((f64)a);

        granitum_moles_ruinam(solidum, (s32)(q->ruina * 15.0f),
            mensura, q->alta * 0.1f + 3.0f,
            (f32)mathematica_arcus_tangens(
                (f64)(z * q->directio_c + x * q->directio_s),
                (f64)(x * q->directio_c - z * q->directio_s)),
            q->cicatrices[k].latitudo * 1.7f,
            q->semen * XVII + RIVUS_SAXORUM + k);
    }
    si (q->abscissa < LONGE)
    {
        granitum_moles_ruinam(solidum, (s32)(q->ruina * 60.0f),
            mensura * 1.2f, q->alta * 0.14f + 3.0f,
            PI_VERUS * 0.5f + (f32)mathematica_arcus_tangens(
                (f64)q->directio_s, (f64)q->directio_c), 2.2f,
            q->semen * XIX + RIVUS_SAXORUM);
    }
}

interior vacuum
_tholum_parare (
                    Tholus* q,
    constans GenitorPetitio* petitio)
{
    constans f32* v          = petitio->valores;
             f32  profundum  = 0.0f;
             f32  crassa;
             f64  s;
             f64  c;
             i32  k;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->semen     = petitio->semen;
    q->b         = granitum_unitates(v[PAR_LATITUDO]) * 0.5f;
    q->a         = q->b * v[PAR_ELONGATIO];
    q->alta      = granitum_unitates(v[PAR_ALTITUDO]);
    q->potentia  = 1.8f + 2.2f * v[PAR_CONVEXITAS];
    q->altera    = 0.85f + 0.55f * v[PAR_CONVEXITAS] + 1.1f
        * v[PAR_PLANITIES];
    q->rimae     = v[PAR_RIMAE];
    q->abscissa  = v[PAR_ABSCISSA] > 0.01f
        ? q->b * (0.95f - 0.95f * v[PAR_ABSCISSA]) : LONGE;
    q->glacies    = v[PAR_GLACIES];
    q->ruina      = v[PAR_RUINA];
    q->crustarum  = (i32)(v[PAR_CRUSTAE] + 0.5f);
    crassa        = granitum_unitates(v[PAR_CRASSITUDO]);
    per (k = ZEPHYRUM; k <= CRUSTAE_MAXIMAE; k++)
    {
        q->crustae[k]  = profundum;
        profundum      += crassa;
        crassa         *= CRESCIT;
    }
    mathematica_sinus_cosinus((f64)v[GRANITUM_DIRECTIO] * (f64)PI_VERUS
        / 180.0, &s, &c);
    q->directio_s = (f32)s;
    q->directio_c = (f32)c;
    q->cicatricum = v[PAR_CICATRICES] > 0.0f && q->crustarum
        ? (i32)(1.5f + (f32)(CICATRICES_MAXIMAE - I)
            * v[PAR_CICATRICES]) : ZEPHYRUM;
    si (q->cicatricum == ZEPHYRUM)
    {
        q->crustarum = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < q->cicatricum; k++)
    {
        Cicatrix* t = &q->cicatrices[k];
             f32  f[IV];
             i32  n;

        per (n = ZEPHYRUM; n < IV; n++)
        {
            f[n] = granitum_moles_fortuna(petitio->semen, (s32)k,
                (s32)n, RIVUS_CICATRICUM);
        }
        t->angulus = 2.0f * PI_VERUS * ((f32)k + 0.7f * f[ZEPHYRUM])
            / (f32)q->cicatricum;
        t->latitudo = (0.3f + 0.5f * f[I]) * (0.6f + 0.8f
            * v[PAR_CICATRICES]);
        /* plerumque a pede sursum (arcus); quaedam in latere medio */
        t->medium   = f[II] < 0.7f ? 0.0f : 0.42f;
        t->altitudo = (f[II] < 0.7f ? 0.42f + 0.42f * f[III]
            : 0.2f + 0.16f * f[III]) * (0.7f + 0.5f
                * v[PAR_CICATRICES]);
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    hic_manens constans f32 CELLAE[IV] = {
        0.022f, 0.015f, 0.0105f, 0.0075f
    };
             StatuaStructor* structor = statua_structor_creare(piscina);
              GranitumMoles  m;
                     Tholus  q;
                        f32  ultra;

    si (!structor)
    {
        redde NIHIL;
    }
    _tholum_parare(&q, petitio);
    memset(&m, ZEPHYRUM, magnitudo(m));
    ultra        = q.a * 1.12f + 4.0f + (q.ruina > 0.0f
        ? q.alta * 0.12f + 8.0f : 0.0f);
    m.valores  = petitio->valores;
    m.semen    = petitio->semen;
    m.imum     = stereometria_vector(-ultra, 0.0f, -ultra);
    m.summum     = stereometria_vector(ultra, q.alta * 1.06f + 1.0f,
        ultra);
    /* capsa versa: latus angustum minus spatii poscit */
    {
        f32 s      = q.directio_s < 0.0f ? -q.directio_s : q.directio_s;
        f32 c      = q.directio_c < 0.0f ? -q.directio_c : q.directio_c;
        f32 margo  = ultra - q.a;

        m.summum.x = (f32)sqrt((f64)(q.a * q.a * c * c + q.b * q.b * s
            * s)) + margo;
        m.summum.z = (f32)sqrt((f64)(q.a * q.a * s * s + q.b * q.b * c
            * c)) + margo;
        m.imum.x = -m.summum.x;
        m.imum.z = -m.summum.z;
    }
    m.cella      = _maior(0.3f, 2.0f * q.b * CELLAE[(i32)(
        petitio->valores[PAR_CELLA] + 0.5f)] * 0.6f);
    m.vestis     = petitio->valores[PAR_VESTIS] >= 0.5f;
    m.expositio  = 5.0f;
    m.extra      = _extra;
    m.saxa       = _saxa;
    m.contextus  = &q;
    redde granitum_molem_struere(&m, structor)
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_tholus_graniti (vacuum)
{
    hic_manens constans Genitor THOLUS = {
        "tholus_graniti", "bare granite dome with fallen shells",
        PARAMETRA_THOLI, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "7.1 dome", VERUM
    };

    redde &THOLUS;
}
