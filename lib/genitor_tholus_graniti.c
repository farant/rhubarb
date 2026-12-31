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
#define PAR_VIA         (GRANITUM_PARAMETRA + XIV)
#define PAR_CLIVUS      (GRANITUM_PARAMETRA + XV)
#define PROPRIA         XVI

#define CRUSTAE_MAXIMAE     IV
#define CICATRICES_MAXIMAE  VII
#define GRADUS_GLACIEI      V
#define PI_VERUS            3.14159265f
#define LONGE               100000.0f
#define CRESCIT             1.45f    /* 3.2.3 */

#define VIAE_LATITUDO       8.0f     /* dimidia, unitates */
#define VIAE_CACUMEN        10.0f    /* radius integer in vertice */
#define DORSI_INITIUM       0.45f    /* pars radii ubi tholum linquit */
#define DORSI_FINIS         1.2f     /* clivus ultra oram tholi */
#define DORSI_CONVEXITAS    0.09f   /* trans dorsum: t * t * hoc */
#define DORSI_MIXTURA       4.0f     /* transitus in tholum */
#define CICATRICES_SOLI     III
#define VIAE_SEMOTA         0.38f    /* radiantes utrimque a via */
#define MARGO_ROTUNDUS      3.5f     /* crustae labrum detritum */

#define SOLI_MIXTURA        20.0f    /* transitus tholi in solum */
#define SOLI_ORA            24.0f    /* solum ultra tholum notum */
#define SOLI_FUNDUS         0.7f     /* infra solum verum: latet */
#define TABULAE_LAPSAE      150.0f

#define RIVUS_CICATRICUM    1031u
#define RIVUS_VENTRIS       1033u
#define RIVUS_MARGINIS      1039u
#define RIVUS_RIMARUM       1049u
#define RIVUS_FRONTIS       1051u
#define RIVUS_SAXORUM       1061u
#define RIVUS_LAMINARUM     1063u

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
    { "cella", "mesh cell: 0 coarse .. 3 fine, 4 for far away",
        0.0f, 4.0f, 2.0f, 1.0f },
    { "via", "way up without fallen shells: side in degrees, 0 = none",
        0.0f, 360.0f, 0.0f, 5.0f },
    { "clivus", "how steep the ridge of the way up falls",
        0.4f, 3.0f, 1.0f, 0.05f }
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
         b32 via;         /* dorsum integrum quo ascenditur */
         f32 viae_x;
         f32 viae_z;
         f32 clivus;
         f32 dorsi_radius;   /* tholi in latere viae */
         f32 dorsi_summum;   /* tholus ubi dorsum incipit */
         f32 directio_s;
         f32 directio_c;
         i32 semen;
    constans TholiSolum* solum;  /* aut NIHIL */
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

/* DORSUM viae: tholum linquit antequam ille praeceps cadit, inde recta
 * descendit, trans se rotundum */
interior f32
_dorsum (
    constans Tholus* q,
                f32  x,
                f32  y,
                f32  z)
{
    f32 secundum  = x * q->viae_x + z * q->viae_z;
    f32 trans     = z * q->viae_x - x * q->viae_z;
    f32 crista;
    f32 latus;

    trans += 2.5f * _strepitus(q, x * 0.05f, 7.7f, z * 0.05f,
        RIVUS_MARGINIS + III);
    crista = q->dorsi_summum - q->clivus * _maior(0.0f, secundum
        - q->dorsi_radius * DORSI_INITIUM) - DORSI_FINIS * _maior(0.0f,
            secundum - q->dorsi_radius) + 0.7f * _strepitus(q,
            x * 0.09f, 1.3f, z
            * 0.09f, RIVUS_MARGINIS + IV);
    /* retro ab axe dorsum statim perit */
    latus = trans * trans * DORSI_CONVEXITAS + (secundum < 0.0f
        ? secundum * secundum * DORSI_CONVEXITAS : 0.0f);
    redde (y - crista + latus) / (f32)sqrt((f64)(1.0f + q->clivus
        * q->clivus + 4.0f * DORSI_CONVEXITAS * latus));
}

/* unio lenis */
interior f32
_unio (
    f32 a,
    f32 b,
    f32 mixtura)
{
    f32 h = _maior(0.0f, 1.0f - (a > b ? a - b : b - a) / mixtura);

    redde _minor(a, b) - h * h * mixtura * 0.25f;
}

/* distantia a dorso integro, negativa in eo; LONGE sine via */
interior f32
_a_via (
    constans Tholus* q,
                f32  x,
                f32  z)
{
    f32 secundum;
    f32 trans;
    f32 d;

    si (!q->via)
    {
        redde LONGE;
    }
    secundum  = x * q->viae_x + z * q->viae_z;
    trans     = z * q->viae_x - x * q->viae_z;
    trans     = trans < 0.0f ? -trans : trans;
    d         = (f32)sqrt((f64)(x * x + z * z)) - VIAE_CACUMEN;
    si (secundum > 0.0f)
    {
        d = _minor(d, trans - VIAE_LATITUDO);
    }
    redde d + 2.0f * _strepitus(q, x * 0.07f, 3.1f, z * 0.07f,
        RIVUS_MARGINIS + II);
}

/* altitudo soli supra pedem, inter puncta lenis; in clivo praerupto
 * inferior, ne inter puncta solum verum superet */
interior f32
_solum (
    constans TholiSolum* s,
                    f32  x,
                    f32  z)
{
    f32 gradus  = 2.0f * s->dimidium / (f32)(s->latus - I);
    f32 u       = _maior(0.0f, _minor((f32)(s->latus - I) - 0.001f,
        (x + s->dimidium) / gradus));
    f32 w       = _maior(0.0f, _minor((f32)(s->latus - I) - 0.001f,
        (z + s->dimidium) / gradus));
    s32 i            = (s32)u;
    s32 j            = (s32)w;
    constans f32* p  = s->altitudines + j * s->latus + i;
    f32 imum    = _minor(_minor(p[ZEPHYRUM], p[I]), _minor(p[s->latus],
        p[s->latus + I]));
    f32 summum  = _maior(_maior(p[ZEPHYRUM], p[I]), _maior(p[s->latus],
        p[s->latus + I]));

    u -= (f32)i;
    w -= (f32)j;
    redde (p[ZEPHYRUM] * (1.0f - u) + p[I] * u) * (1.0f - w)
        + (p[s->latus] * (1.0f - u) + p[s->latus + I] * u) * w
        - 0.35f * (summum - imum);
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
                f32  via;
                f32  tenuitas = 1.0f;
                i32  k;

    si (d > q->alta * 0.35f + 8.0f && !q->via && !q->solum)
    {
        redde d;
    }
    angulus = r > 0.02f ? (f32)mathematica_arcus_tangens(
        (f64)(z / q->b), (f64)(x / q->a)) : 0.0f;
    via = _a_via(q, x, z);
    si (q->solum)
    {
        /* cicatrices supra solum verum metiuntur, non in sepulta */
        f32 s = _maior(0.0f, _solum(q->solum, x, z));

        h = _maior(0.0f, p.y - s) / _maior(q->alta * 0.25f, q->alta
            - s);
        /* iuncturae laminarum prope cacumen tenues, ad pedem crassae */
        tenuitas = 1.0f - 0.64f * _gradatio(0.15f, 0.7f, h);
    }
    /* rivuli: angusti, deorsum per latera ardua */
    si (q->rimae > 0.0f && r > 0.3f && via > 0.0f)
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
    exitus = d + q->crustae[q->crustarum] * tenuitas;
    si (q->crustarum > ZEPHYRUM)
    {
        f32 m    = 1.0f / 13.0f;

        per (k = ZEPHYRUM; k < q->crustarum; k++)
        {
            /* margo cuiusque crustae suus: anuli paralleli non sunt */
            f32 ora = (q->solum ? 0.08f : 0.17f) * _strepitus(q, x * m,
                p.y * m
                + 9.5f * (f32)k, z * m, RIVUS_MARGINIS)
                + 0.02f * _strepitus(q, x * m * 2.3f, p.y * m * 2.3f,
                    z * m * 2.3f, RIVUS_MARGINIS + I);

            f32 intra = _minor(via, _in_cicatrice(q, angulus, h, ora,
                k));

            /* in insula labra rotundantur: acies tenuis in reticulo
             * dentes facit */
            exitus = _minor(exitus, q->solum ? -_unio(-(d
                    + q->crustae[k] * tenuitas), -0.6f * intra,
                        MARGO_ROTUNDUS * tenuitas)
                : _maior(d + q->crustae[k], intra));
        }
    }
    si (q->via)
    {
        exitus = _unio(exitus, _dorsum(q, x, p.y, z), DORSI_MIXTURA);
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
    si (q->solum)
    {
        f32 alta = _solum(q->solum, x, z);
        /* prope pedem formae solum evanescit: ibi petra sola est */
        f32 g = (p.y - alta + SOLI_FUNDUS + 7.0f * (1.0f
            - _gradatio(1.0f, 8.0f, alta))) * 0.6f;
        /* ubi solum ad pedem descendit transitus perit: aliter ora
         * eius supra solum penderet */
        f32 mixtura = 0.01f + SOLI_MIXTURA * _gradatio(2.0f, 9.0f, alta)
            * (1.0f + 0.5f * _strepitus(q, x * 0.045f, 2.2f,
                z * 0.045f, RIVUS_LAMINARUM + I));

        exitus = _maior(_unio(exitus, g, mixtura), _minor(exitus,
            exitus - SOLI_ORA));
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
    /* in solo vero: tabulae planae in clivo, ad petram densae */
    per (k = ZEPHYRUM; q->solum && k < (i32)(q->ruina
        * TABULAE_LAPSAE); k++)
    {
        f32 f = granitum_moles_fortuna(q->semen, (s32)k, ZEPHYRUM,
            RIVUS_SAXORUM);
        f32 w = granitum_moles_fortuna(q->semen, (s32)k, I,
            RIVUS_SAXORUM);
        f32 m = mensura * (0.35f + 0.8f * w * w * w);
        f32 a = 2.0f * PI_VERUS * f;
        f32 c = (f32)mathematica_cosinus((f64)a);
        f32 s = (f32)mathematica_sinus((f64)a);
        f32 longe = granitum_moles_fortuna(q->semen, (s32)k, II,
            RIVUS_SAXORUM);
        f32 t;

        m = _maior(m, 1.3f * solidum->gradus);
        per (t = 1.2f; t > 0.3f; t -= 0.01f)
        {
            f32 x = q->a * c * t;
            f32 z = q->b * s * t;
            f32 r;

            si (_integrum(q, x, _solum(q->solum, x, z), z, &r) < m
                    * 0.8f)
            {
                frange;
            }
        }
        {
            f32 r = 1.0f / (f32)sqrt((f64)(c * c / (q->a * q->a)
                + s * s / (q->b * q->b)));
            f32 g_x  = q->a * c * t + c * 14.0f * longe * longe;
            f32 g_z  = q->b * s * t + s * 14.0f * longe * longe;
            f32 y    = _solum(q->solum, g_x, g_z);
            i32 n;

            /* in solo infimo sub se iacet: ora ad vallem non pendet */
            per (n = ZEPHYRUM; n < VIII; n++)
            {
                f64 e = (f64)n * 0.7853981633974483;

                y = _minor(y, _solum(q->solum, g_x + 1.25f * m
                    * (f32)mathematica_cosinus(e), g_z + 1.25f * m
                    * (f32)mathematica_sinus(e)));
            }

            /* via libera manet; quod craticulam excedit omittitur */
            si (   t < 0.31f || r <= 0.0f || y < m + 1.0f
                || _a_via(q, g_x, g_z) < m + 5.0f)
            {
                perge;
            }
            granitum_moles_lapidem(solidum, stereometria_vector(
                g_x * q->directio_c - g_z * q->directio_s, y
                    + m * 0.12f,
                g_z * q->directio_c + g_x * q->directio_s),
                stereometria_vector(m * 1.5f, m * 0.5f, m * 1.1f),
                q->semen * XXIX + k);
        }
    }
    si (q->solum)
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
    q->via     = v[PAR_VIA] > 0.01f;
    q->clivus  = v[PAR_CLIVUS];
    mathematica_sinus_cosinus((f64)v[PAR_VIA] * (f64)PI_VERUS / 180.0,
        &s, &c);
    q->viae_x = (f32)c;
    q->viae_z = (f32)s;
    q->dorsi_radius = 1.0f / (f32)sqrt(c * c / (f64)(q->a * q->a)
        + s * s / (f64)(q->b * q->b));
    q->dorsi_summum = q->alta * (f32)mathematica_potentia(1.0
        - mathematica_potentia((f64)DORSI_INITIUM, (f64)q->potentia),
        1.0 / (f64)q->altera) - 0.7f;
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

/* in insula: cicatrices circum tholum dispositae, omnes ad pedem
 * apertae. Vicinae numquam pariter altae; quae iuxta viam iacent
 * humiles sunt, ne via inter duas cavernas ut inter oculos eat */
interior vacuum
_cicatrices_disponere (
    Tholus* q)
{
    hic_manens constans f32 ALTAE[CICATRICES_SOLI] = {
        0.3f, 0.78f, 0.5f
    };
    f32 via = (f32)mathematica_arcus_tangens((f64)(q->viae_z / q->b),
        (f64)(q->viae_x / q->a));
    f32 latus  = (2.0f * PI_VERUS - 2.0f * VIAE_SEMOTA)
        / (f32)CICATRICES_SOLI;
    b32 versa = granitum_moles_fortuna(q->semen, XC, ZEPHYRUM,
        RIVUS_CICATRICUM) < 0.5f;
    i32 k;

    q->cicatricum = CICATRICES_SOLI;
    per (k = ZEPHYRUM; k < CICATRICES_SOLI; k++)
    {
        Cicatrix* t = &q->cicatrices[k];
             f32  f = granitum_moles_fortuna(q->semen, (s32)k, I,
                 RIVUS_CICATRICUM);
        f32 g = granitum_moles_fortuna(q->semen, (s32)k, II,
            RIVUS_CICATRICUM);
        i32 n     = versa ? CICATRICES_SOLI - I - k : k;
        f32 alta  = ALTAE[n] + 0.1f * (g - 0.5f);

        t->angulus = via + VIAE_SEMOTA + latus * ((f32)k + 0.42f + 0.16f
            * f);
        t->latitudo  = latus * (0.3f + 0.3f * alta);
        t->medium    = 0.0f;
        t->altitudo  = alta;
        /* a via abstinet */
        si (k == ZEPHYRUM || k == CICATRICES_SOLI - I)
        {
            t->latitudo = latus * 0.36f;
        }
    }
}

b32
genitor_tholi_fracturae_apertae (
    constans GenitorPetitio* petitio,
                       i32*  numerus)
{
    Tholus q;
       i32 k;
       i32 n;
       i32 crusta;

    _tholum_parare(&q, petitio);
    si (q.cicatricum)
    {
        _cicatrices_disponere(&q);
    }
    *numerus = q.cicatricum;
    per (k = ZEPHYRUM; k < q.cicatricum; k++)
    {
        per (crusta = ZEPHYRUM; crusta < q.crustarum; crusta++)
        {
            /* a pede ad medium arcum, in linea media */
            per (n = ZEPHYRUM; n <= XX; n++)
            {
                si (_in_cicatrice(&q, q.cicatrices[k].angulus,
                        (q.cicatrices[k].medium
                            + 0.4f * q.cicatrices[k].altitudo)
                                * (f32)n / 20.0f, 0.0f, crusta) <= 0.0f)
                {
                    redde FALSUM;
                }
            }
        }
    }
    redde VERUM;
}

Statua*
genitor_tholum_in_solo (
    constans GenitorPetitio* petitio,
        constans TholiSolum* solum,
                    Piscina* piscina)
{
    hic_manens constans f32 CELLAE[V] = {
        0.022f, 0.015f, 0.0105f, 0.0075f, 0.07f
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
    q.solum = solum;
    si (solum && q.cicatricum)
    {
        _cicatrices_disponere(&q);
    }
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.lenitas  = solum ? 1.0f : 0.0f;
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

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde genitor_tholum_in_solo(petitio, NIHIL, piscina);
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
