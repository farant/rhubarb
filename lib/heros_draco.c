/* heros_draco.c - draco magus (heros_draco.h)
 *
 * Mensurae ex tabulis Francisci: prima cum iacco, altera sine eo. Omnes
 * partes in corpore COMMUNI scribuntur (heros_articuli_locus).
 *
 * Toga plagis IV fit ut stola cuniculae: eisdem nodis, ordinibus
 * columnisque, ergo heros_pannus.c eam sine mutatione movet. */

#include "heros_draco.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS           (STEREOMETRIA_PI / 180.0f)
#define ULTRA            20.0f
#define TOGAE_SUMMUM     1.80f
#define TOGAE_IMUM       0.10f
#define TOGAE_ORDINES    IX
#define TOGAE_LATERA     VIII     /* cuiusque plagae */
#define TOGAE_RATIO      0.80f    /* radius_z / radius_x */
#define CAUDAE_NODI      XI
#define CAUDAE_ANULI     XI
#define FASCIA_CAUDAE    V        /* texella */
#define VITRI_Y          3.055f
#define OS_ALTITUDO      2.915f

/* a P_LUMEN omnia lucent */
nomen enumeratio {
    P_CUTIS = ZEPHYRUM, P_COLLUM, P_BRACCHIUM, P_OCULUS, P_UNGUIS,
    P_CAPILLUS, P_AURUM, P_VITRUM, P_PETASUS, P_TOGA, P_TOGA_INTUS,
    P_STELLA, P_FUNIS, P_AES, P_CORIUM, P_IACCUS, P_IACCUS_INTUS,
    P_LIMBUS, P_BULLA, P_CUSPIS, P_CAUDA, P_LIGNUM, P_FERRUM,
    P_LUMEN, P_FLAMMA
} Pictura;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_modulus (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 u)
{
    redde a + (b - a) * u;
}


/* ==================================================
 * Mensurae togae
 * ================================================== */

interior f32
_togae_pars (
    f32 y)
{
    f32 u = (TOGAE_SUMMUM - y) / (TOGAE_SUMMUM - TOGAE_IMUM);

    redde u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
}

interior f32
_togae_radius (
    f32 y)
{
    redde 0.325f + 0.235f * (f32)pow((f64)_togae_pars(y), 0.75);
}

/* a tergo trahitur, pedes a fronte exstant */
interior f32
_togae_medium (
    f32 y)
{
    redde -0.110f * _togae_pars(y);
}


/* ==================================================
 * Pictores
 * ================================================== */

/* strepitus lenis, 0..1 */
interior f32
_nubes (
    f32 x,
    f32 y,
    i32 semen)
{
    s32 a = (s32)floor((f64)x);
    s32 b = (s32)floor((f64)y);
    f32 u = x - (f32)a;
    f32 v = y - (f32)b;

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    redde _miscere(_miscere((f32)heros_sors(a, b, semen),
        (f32)heros_sors(a + I, b, semen), u), _miscere(
            (f32)heros_sors(a, b + I, semen), (f32)heros_sors(a + I, b
                + I, semen), u), v) / 255.0f;
}

/* squamae alternae: 0 in sulco, 1 in medio */
interior f32
_squamae (
    s32 x,
    s32 y)
{
    i32 b = (i32)(y + 4096) / III;
    i32 a = (i32)(x + 4096 + (s32)(b % II) * II) % IV;
    i32 c = (i32)(y + 4096) % III;

    redde a == ZEPHYRUM || c == ZEPHYRUM ? 0.0f
        : a == II && c == I ? 1.0f : 0.7f;
}

interior vacuum
_cutem_pingere (
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    f32 s = _squamae(t->x, t->y);
    f32 x = _modulus(t->locus.x);
    f32 y = t->locus.y;
    f32 z = t->locus.z;
    f32 lux  = (0.86f + 0.17f * s) * (0.88f + 0.24f * _nubes((f32)t->x
        * 0.22f + 40.0f, (f32)t->y * 0.22f + 40.0f, XI));

    si (genus == (i32)P_COLLUM && z > 0.045f && x < 0.085f)
    {
        /* gula et pectus: laminae transversae pallidae */
        lux = (i32)(t->y + 4096) % III == ZEPHYRUM ? 0.86f
            : heros_granum(t->x, t->y, V);
        heros_tingere(rgb, 180.0f, 174.0f, 168.0f, lux);
        redde;
    }
    si (genus == (i32)P_CUTIS && z > 0.02f)
    {
        /* risus: a naso recta, ad genas sursum */
        f32 o   = z < 0.24f ? OS_ALTITUDO + (0.24f - z) * 0.30f
            : OS_ALTITUDO + 0.010f * (f32)cos((f64)(z * 30.0f));
        f32 dx = x - 0.050f;
        f32 dy = y - 2.985f;

        si (dx * dx + dy * dy < 0.00042f && z > 0.53f)
        {
            heros_tingere(rgb, 18.0f, 16.0f, 18.0f, 1.0f);
            redde;
        }
        si (y < o)
        {
            heros_tingere(rgb, 184.0f, 178.0f, 172.0f, lux * 1.05f);
            redde;
        }
    }
    si (genus == (i32)P_COLLUM && z < -0.03f)
    {
        lux *= 0.66f;
    }
    /* manus ad digitos obscuratur */
    si (genus == (i32)P_BRACCHIUM && y < 1.60f)
    {
        lux *= y < 1.48f ? 0.58f : 0.76f;
    }
    heros_tingere(rgb, 148.0f, 144.0f, 142.0f, lux);
}

/* viride ardens superne ad aurantium inferne; rima pupillae */
interior vacuum
_vitrum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 u  = (f32)t->y / (f32)(t->altitudo > I ? t->altitudo - I : I);
    f32 x  = (f32)t->x * 2.0f / (f32)(t->latitudo > ZEPHYRUM
        ? t->latitudo : I);
    f32 n;

    n = u + 0.16f * x;
    n = (n - 0.30f) * 2.2f;
    n = n < 0.0f ? 0.0f : n > 1.0f ? 1.0f : n;
    si (u > 0.14f && u < 0.34f && x > -0.62f && x < -0.18f)
    {
        heros_tingere(rgb, 226.0f, 255.0f, 220.0f, 1.0f);
        redde;
    }
    heros_tingere(rgb, _miscere(24.0f, 255.0f, n), _miscere(222.0f,
        122.0f, n), _miscere(122.0f, 16.0f, n), 1.0f);
}

interior b32
_suturam (
    s32 a)
{
    redde (i32)(a + 4096) % III < II;
}

interior vacuum
_iaccum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 y = t->locus.y;
    f32 a = (f32)atan2((f64)t->locus.x, (f64)t->locus.z) / GRADUS;
    f32 n    = _nubes(a * 0.09f + 30.0f, y * 5.0f, XLI) * 0.6f + _nubes(
        a * 0.30f + 90.0f, y * 16.0f, XLIII) * 0.4f;
    f32 lux  = ((t->x + t->y + 8192) % II ? 1.04f : 0.96f) * (0.78f
        + 0.44f * n);
    b32 filum = FALSUM;

    /* sutura umerorum, ora ima, suturae longae a tergo et a fronte */
    si (_modulus(y - 2.150f) < 0.012f || _modulus(y - 1.175f) < 0.012f)
    {
        filum  = _suturam(t->x);
        lux    *= 0.72f;
    }
    alioquin si (   y < 2.15f && y > 1.175f && (_modulus(_modulus(a)
                 - 148.0f) < 1.6f
                 || _modulus(_modulus(a) - 62.0f) < 1.6f))
    {
        filum  = _suturam(t->y);
        lux    *= 0.72f;
    }
    si (filum)
    {
        heros_tingere(rgb, 92.0f, 90.0f, 92.0f, 1.0f);
        redde;
    }
    heros_tingere(rgb, 60.0f, 74.0f, 100.0f, lux);
}

interior vacuum
_pingere (
             constans vacuum* ctx,
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = heros_granum(x, y, genus);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_CUTIS:
        casus P_COLLUM:
        casus P_BRACCHIUM:
            _cutem_pingere(genus, t, rgb);
            redde;
        casus P_OCULUS:
            si (x >= -I && x <= ZEPHYRUM)
            {
                heros_tingere(rgb, 12.0f, 10.0f, 10.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 236.0f, 150.0f, 40.0f, lux);
            redde;
        casus P_UNGUIS:
            heros_tingere(rgb, 34.0f, 31.0f, 33.0f, lux);
            redde;
        casus P_CAPILLUS:
            heros_tingere(rgb, 196.0f, 176.0f, 148.0f, lux * (x % II
                ? 0.90f : 1.06f));
            redde;
        casus P_AURUM:
            heros_tingere(rgb, 214.0f, 158.0f, 58.0f, lux);
            redde;
        casus P_VITRUM:
            _vitrum_pingere(t, rgb);
            redde;
        casus P_PETASUS:
            /* in spatio pingitur, ne sutura a tergo appareat */
            heros_tingere(rgb, 38.0f, 37.0f, 42.0f, lux * (0.70f
                + 0.60f * _nubes(t->locus.x * 4.0f + t->locus.z * 3.0f
                    + 50.0f, t->locus.y * 11.0f - t->locus.z * 5.0f
                    + 50.0f, LIX)));
            redde;
        casus P_TOGA:
            heros_tingere(rgb, 30.0f, 27.0f, 30.0f, lux * (0.84f + 0.34f
                * _nubes((f32)x * 0.30f + 50.0f, (f32)y * 0.06f + 50.0f,
                    LXI)));
            redde;
        casus P_TOGA_INTUS:
            heros_tingere(rgb, 17.0f, 15.0f, 17.0f, lux);
            redde;
        casus P_STELLA:
            heros_tingere(rgb, 255.0f, 112.0f, 34.0f, lux);
            redde;
        casus P_FUNIS:
            heros_tingere(rgb, 146.0f, 148.0f, 154.0f, (i32)(x + y
                + 8192) % III == ZEPHYRUM ? 0.60f : lux);
            redde;
        casus P_AES:
            heros_tingere(rgb, 158.0f, 126.0f, 76.0f, lux * (0.76f
                + 0.48f * _nubes((f32)x * 0.5f + 20.0f, (f32)y * 0.5f
                    + 20.0f, VII)));
            redde;
        casus P_CORIUM:
            heros_tingere(rgb, 72.0f, 54.0f, 42.0f, lux * (y == I
                ? 1.4f : 1.0f));
            redde;
        casus P_IACCUS:
            _iaccum_pingere(t, rgb);
            redde;
        casus P_IACCUS_INTUS:
            heros_tingere(rgb, 36.0f, 44.0f, 62.0f, lux);
            redde;
        casus P_LIMBUS:
            heros_tingere(rgb, 50.0f, 63.0f, 88.0f, lux * (_suturam(x)
                && y == II ? 1.35f : 1.0f));
            redde;
        casus P_BULLA:
        {
            /* notae: quota bulla sit; signum crux, linea aut punctum */
            hic_manens constans f32 COLORES[IV][III] = {
                { 152.0f, 116.0f, 66.0f }, { 120.0f, 98.0f, 74.0f },
                { 196.0f, 178.0f, 146.0f }, { 172.0f, 138.0f, 84.0f }
            };
            i32 q = t->notae ? *(constans i32*)t->notae : ZEPHYRUM;
            s32 h = y - (s32)(t->altitudo / II);
            b32 a = h == ZEPHYRUM && x > -II && x < II;
            b32 c = x == ZEPHYRUM && h > -II && h < II;

            si (q % III == ZEPHYRUM ? (a || c) : q % III == I ? a
                : (a && c))
            {
                heros_tingere(rgb, 44.0f, 36.0f, 30.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, COLORES[q % IV][ZEPHYRUM],
                COLORES[q % IV][I], COLORES[q % IV][II], lux);
            redde;
        }
        casus P_CUSPIS:
            heros_tingere(rgb, 176.0f, 174.0f, 172.0f, lux);
            redde;
        casus P_CAUDA:
        {
            /* notae: quot texella a radice caudae ad partem hanc */
            s32 a      = t->notae ? *(constans s32*)t->notae : ZEPHYRUM;
            b32 niger  = (i32)(y + a + 4096) / FASCIA_CAUDAE % II;

            lux = 0.84f + 0.20f * _squamae(x, y);
            si (niger)
            {
                heros_tingere(rgb, 36.0f, 33.0f, 33.0f, lux);
                redde;
            }
            heros_tingere(rgb, 180.0f, 156.0f, 124.0f, lux);
            redde;
        }
        casus P_LIGNUM:
            heros_tingere(rgb, 92.0f, 70.0f, 52.0f, lux * (0.62f
                + 0.70f * _nubes((f32)x * 0.55f + 20.0f, (f32)y * 0.12f
                    + 20.0f, XVII)));
            redde;
        casus P_FERRUM:
            heros_tingere(rgb, 66.0f, 52.0f, 42.0f, lux);
            redde;
        casus P_LUMEN:
        {
            f32 u = (f32)y / (f32)(t->altitudo > I ? t->altitudo - I
                : I);

            /* supra rubrius, circa flammam flavum */
            u = _modulus(u - 0.58f) * 2.0f;
            heros_tingere(rgb, 255.0f, _miscere(206.0f, 118.0f, u),
                _miscere(104.0f, 26.0f, u), 1.0f);
            redde;
        }
        ordinarius:   /* P_FLAMMA */
            heros_tingere(rgb, 255.0f, 240.0f, 190.0f, 1.0f);
            redde;
    }
}


/* ==================================================
 * Formae
 * ================================================== */

/* tubus per puncta (x y z radius) a @o motus; axis transversus sine
 * torsione sequitur, etiam ubi via retro flectitur */
interior vacuum
_fistulam_struere (
         IncolaAnulus* a,
         constans f32  (*p)[IV],
                  i32  numerus,
   StereometriaVector  o)
{
    StereometriaVector u = _v(1.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
              constans f32* q = p[k ? k - I : k];
              constans f32* r = p[k + I < numerus ? k + I : k];
        StereometriaVector  n = stereometria_normalizare(_v(r[ZEPHYRUM]
            - q[ZEPHYRUM], r[I] - q[I], r[II] - q[II]));

        u = stereometria_normalizare(stereometria_subtrahere(u,
            stereometria_scalare(n, stereometria_productum(u, n))));
        a[k].centrum  = stereometria_addere(o, _v(p[k][ZEPHYRUM],
            p[k][I], p[k][II]));
        a[k].u        = stereometria_scalare(u, p[k][III]);
        a[k].v        = stereometria_scalare(stereometria_crux(u, n),
            p[k][III]);
        a[k].dentes   = 0.0f;
    }
}

interior vacuum
_fistulam (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
          constans f32  (*p)[IV],
                   i32  numerus,
                   i32  latera,
    StereometriaVector  o,
           IncolaRegio* regio)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];

    _fistulam_struere(a, p, numerus, o);
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, regio);
}

/* locus in plagis ad altitudinem et gradum, @foras ultra superficiem */
interior StereometriaVector
_in_plagis (
    constans HerosPlaga* p,
                    i32  numerus,
                    f32  y,
                    f32  gradus,
                    f32  foras,
     StereometriaVector* normalis)
{
    i32 k = ZEPHYRUM;
    f32 u;
    f32 rx;
    f32 radius_z;
    f32 s = (f32)sin((f64)(gradus * GRADUS));
    f32 c = (f32)cos((f64)(gradus * GRADUS));

    dum (k + II < numerus && p[k + I].y > y)
    {
        k++;
    }
    u         = (p[k].y - y) / (p[k].y - p[k + I].y);
    rx        = _miscere(p[k].rx, p[k + I].rx, u);
    radius_z  = _miscere(p[k].radius_z, p[k + I].radius_z, u);
    *normalis = stereometria_normalizare(_v(s / rx, (p[k + I].rx
        - p[k].rx) / (p[k].y - p[k + I].y) / rx, c / radius_z));
    redde stereometria_addere(_v(rx * s, y, _miscere(p[k].z,
        p[k + I].z, u) + radius_z * c), stereometria_scalare(*normalis,
            foras));
}


/* ==================================================
 * Caput
 * ================================================== */

interior vacuum
_capillos (
    IncolaFabrica* f)
{
    /* latus sinistrum: a tempore sub petaso foras et deorsum */
    hic_manens constans f32 CRINES[IX][IV][IV] = {
        { { 0.150f, 3.060f, 0.100f, 0.012f }, { 0.290f, 2.980f, 0.120f,
            0.010f }, { 0.370f, 2.830f, 0.150f, 0.008f },
            { 0.480f, 2.740f, 0.140f, 0.0f } },
        { { 0.160f, 3.040f, 0.040f, 0.014f }, { 0.300f, 2.930f, 0.030f,
            0.012f }, { 0.350f, 2.760f, 0.050f, 0.009f },
            { 0.430f, 2.620f, 0.020f, 0.0f } },
        { { 0.155f, 3.020f, -0.020f, 0.014f }, { 0.260f, 2.880f,
            -0.040f, 0.012f }, { 0.340f, 2.740f, -0.020f, 0.009f },
            { 0.520f, 2.690f, -0.060f, 0.0f } },
        { { 0.140f, 3.020f, -0.080f, 0.016f }, { 0.215f, 2.860f,
            -0.140f, 0.013f }, { 0.250f, 2.700f, -0.170f, 0.010f },
            { 0.330f, 2.560f, -0.210f, 0.0f } },
        { { 0.110f, 3.020f, -0.130f, 0.016f }, { 0.160f, 2.860f,
            -0.210f, 0.013f }, { 0.230f, 2.720f, -0.270f, 0.010f },
            { 0.270f, 2.590f, -0.350f, 0.0f } },
        { { 0.070f, 3.020f, -0.160f, 0.018f }, { 0.100f, 2.840f,
            -0.230f, 0.014f }, { 0.110f, 2.680f, -0.260f, 0.010f },
            { 0.170f, 2.540f, -0.310f, 0.0f } },
        { { 0.020f, 3.020f, -0.170f, 0.018f }, { 0.040f, 2.860f,
            -0.250f, 0.014f }, { 0.020f, 2.720f, -0.310f, 0.010f },
            { 0.060f, 2.600f, -0.400f, 0.0f } },
        { { 0.165f, 3.070f, 0.070f, 0.011f }, { 0.340f, 3.040f, 0.060f,
            0.009f }, { 0.480f, 2.930f, 0.080f, 0.007f },
            { 0.600f, 2.910f, 0.050f, 0.0f } },
        { { 0.100f, 2.930f, 0.300f, 0.009f }, { 0.220f, 2.870f, 0.290f,
            0.008f }, { 0.300f, 2.760f, 0.260f, 0.006f },
            { 0.390f, 2.720f, 0.220f, 0.0f } }
    };
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < XVIII; k++)
    {
        f32 p[IV][IV];
        f32 s = k % II ? -1.0f : 1.0f;

        /* latus dextrum paulo aliter cadit */
        per (j = ZEPHYRUM; j < IV; j++)
        {
            constans f32* q = CRINES[k / II][j];
            f32 m = k % II ? (f32)j * 0.018f * ((k / II) % II ? 1.0f
                : -1.0f) : 0.0f;

            p[j][ZEPHYRUM]  = s * (q[ZEPHYRUM] - m);
            p[j][I]         = q[I] + m;
            p[j][II]        = q[II];
            p[j][III]       = q[III];
        }
        _fistulam(f, HEROIS_CAPUT, P_CAPILLUS, p, IV, III, _v(0.0f,
            0.0f, 0.0f), NIHIL);
    }
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea COLLUM[IX] = {
        { 2.980f, 0.0f, 0.0f, 0.020f }, { 2.960f, 0.094f, 0.092f,
            0.020f },
        { 2.880f, 0.108f, 0.112f, 0.024f }, { 2.780f, 0.100f, 0.108f,
            0.034f },
        { 2.680f, 0.102f, 0.110f, 0.030f }, { 2.580f, 0.118f, 0.126f,
            0.018f },
        { 2.480f, 0.155f, 0.158f, 0.004f }, { 2.400f, 0.190f, 0.185f,
            0.0f },
        { 2.380f, 0.0f, 0.0f, 0.0f }
    };
    /* ab occipite ad nasum: z, y, rx, ry */
    hic_manens constans f32 CRANIUM[XI][IV] = {
        { -0.190f, 3.010f, 0.0f, 0.0f }, { -0.170f, 3.010f, 0.085f,
            0.080f },
        { -0.080f, 3.008f, 0.155f, 0.134f }, { 0.040f, 2.998f, 0.190f,
            0.160f },
        { 0.160f, 2.985f, 0.188f, 0.158f }, { 0.260f, 2.968f, 0.160f,
            0.136f },
        { 0.370f, 2.950f, 0.132f, 0.112f }, { 0.490f, 2.940f, 0.116f,
            0.096f },
        { 0.580f, 2.938f, 0.098f, 0.082f }, { 0.625f, 2.938f, 0.060f,
            0.050f },
        { 0.637f, 2.938f, 0.0f, 0.0f }
    };
    IncolaAnulus a[XI];
     IncolaRegio regiones[II];
             i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    heros_lineas(f, HEROIS_CAPUT, P_COLLUM, 0.0f, COLLUM, IX, XVI, 0.0f,
        NIHIL);
    per (k = ZEPHYRUM; k < XI; k++)
    {
        a[k].centrum  = _v(0.0f, CRANIUM[k][I], CRANIUM[k][ZEPHYRUM]);
        a[k].u        = _v(CRANIUM[k][II], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, CRANIUM[k][III], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_CUTIS, a, XI, XVIII,
        -180.0f, 180.0f, NIHIL);
    /* risus: linea tenuis in cute a naso ad genas */
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* ordo cranii, altitudo in radiis */
        hic_manens constans f32 RISUS[VII] = {
            -0.16f, -0.38f, -0.44f, -0.42f, -0.36f, -0.24f, 0.02f
        };
        StereometriaVector via[VII];
                       f32 radii[VII];
                       i32 j;

        per (j = ZEPHYRUM; j < VII; j++)
        {
            constans f32* c = CRANIUM[X - j];
                     f32  x = c[II] * (f32)sqrt((f64)(1.0f - RISUS[j]
                         * RISUS[j]));

            via[j]    = _v(k ? -x : x, c[I] + RISUS[j] * c[III],
                c[ZEPHYRUM]);
            radii[j]  = j == VI ? 0.004f : 0.011f;
        }
        heros_tubum(f, HEROIS_CAPUT, P_UNGUIS, via, radii, VII, V,
            NIHIL);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s      = k ? -1.0f : 1.0f;
                       s32 nodus  = (s32)(HEROIS_OCULUS_SINISTER + k);
        StereometriaVector o      = _v(s * 0.138f, VITRI_Y, 0.200f);

        /* supercilium osseum */
        incola_fabrica_globum(f, HEROIS_CAPUT, P_BRACCHIUM, _v(s
            * 0.118f, 3.095f, 0.165f), _v(0.062f, -s * 0.014f, 0.0f),
            _v(0.0f, 0.044f, 0.0f), _v(0.0f, 0.0f, 0.110f), X,
            &regiones[ZEPHYRUM]);
        incola_fabrica_cardinem_ponere(f, nodus, o);
        incola_fabrica_globum(f, nodus, P_OCULUS, o, _v(0.040f, 0.0f, -s
            * 0.040f), _v(0.0f, 0.058f, 0.0f), _v(s * 0.034f, 0.0f,
                0.034f), X, &regiones[I]);
    }
    _capillos(f);
}

/* circuli aurei magni ante oculos, pons super nasum, hastae retro */
interior vacuum
_perspicilla (
    IncolaFabrica* f)
{
    IncolaRegio regiones[II];
            s32 nodus = (s32)HEROIS_PERSPICILLA;
            i32 k;
            i32 j;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector n = stereometria_normalizare(_v(s * 0.34f,
            -0.04f, 1.0f));
        StereometriaVector u = stereometria_normalizare(
            stereometria_crux(_v(0.0f, 1.0f, 0.0f), n));
        StereometriaVector v = stereometria_crux(n, u);
        StereometriaVector o = _v(s * 0.152f, VITRI_Y + 0.006f, 0.335f);
              IncolaAnulus a[V];
                       f32 hasta[IV][IV];

        /* margo: anulus quadratus */
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 r = j == I || j == II ? 0.122f : 0.096f;
            f32 h = j == ZEPHYRUM || j == I || j == IV ? -0.016f
                : 0.016f;

            a[j].centrum  = stereometria_addere(o,
                stereometria_scalare(n, h));
            a[j].u       = stereometria_scalare(u, r);
            a[j].v       = stereometria_scalare(v, r);
            a[j].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, nodus, P_AURUM, a, V, XVIII, -180.0f,
            180.0f, &regiones[ZEPHYRUM]);
        incola_fabrica_globum(f, nodus, P_VITRUM, o,
            stereometria_scalare(u, 0.106f), stereometria_scalare(v,
                0.106f), stereometria_scalare(n, 0.026f), XIV, NIHIL);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            hic_manens constans f32 HASTA[IV][III] = {
                { 0.272f, VITRI_Y, 0.300f }, { 0.262f, VITRI_Y + 0.004f,
                    0.220f },
                { 0.212f, VITRI_Y - 0.004f, 0.040f },
                { 0.168f, VITRI_Y - 0.050f, -0.080f }
            };

            hasta[j][ZEPHYRUM]  = s * HASTA[j][ZEPHYRUM];
            hasta[j][I]         = HASTA[j][I];
            hasta[j][II]        = HASTA[j][II];
            hasta[j][III]       = 0.012f;
        }
        _fistulam(f, nodus, P_AURUM, hasta, IV, V, _v(0.0f, 0.0f, 0.0f),
            NIHIL);
    }
    {
        hic_manens constans f32 PONS[V][IV] = {
            { -0.050f, VITRI_Y + 0.010f, 0.376f, 0.013f },
            { -0.028f, VITRI_Y + 0.034f, 0.392f, 0.013f },
            { 0.0f, VITRI_Y + 0.042f, 0.396f, 0.013f },
            { 0.028f, VITRI_Y + 0.034f, 0.392f, 0.013f },
            { 0.050f, VITRI_Y + 0.010f, 0.376f, 0.013f }
        };
        StereometriaVector via[V];
                       f32 radii[V];

        per (j = ZEPHYRUM; j < V; j++)
        {
            via[j]    = _v(PONS[j][ZEPHYRUM], PONS[j][I], PONS[j][II]);
            radii[j]  = PONS[j][III];
        }
        heros_tubum(f, nodus, P_AURUM, via, radii, V, V, NIHIL);
    }
}

/* ala lata, a fronte alta, ad dextram et retro declivis; conus rugosus
 * retro cadens, cuspis recurva */
interior vacuum
_petasum (
    IncolaFabrica* f)
{
    /* a medio alae: x, y, z, radius */
    hic_manens constans f32 CONUS[XIII][IV] = {
        { 0.000f, -0.030f, -0.010f, 0.265f },
        { 0.000f, 0.040f, -0.025f, 0.235f },
        { -0.004f, 0.095f, -0.040f, 0.222f },
        { -0.010f, 0.150f, -0.060f, 0.182f },
        { -0.018f, 0.210f, -0.085f, 0.172f },
        { -0.032f, 0.280f, -0.120f, 0.134f },
        { -0.052f, 0.345f, -0.165f, 0.118f },
        { -0.090f, 0.400f, -0.235f, 0.084f },
        { -0.145f, 0.405f, -0.320f, 0.066f },
        { -0.190f, 0.340f, -0.385f, 0.044f },
        { -0.215f, 0.255f, -0.425f, 0.032f },
        { -0.245f, 0.215f, -0.470f, 0.020f },
        { -0.270f, 0.245f, -0.505f, 0.0f }
    };
    /* pars radii, altitudo */
    hic_manens constans f32 ALA[VI][II] = {
        { 0.36f, 0.022f }, { 0.70f, 0.004f }, { 0.97f, 0.010f },
        { 1.00f, -0.006f }, { 0.96f, -0.018f }, { 0.34f, -0.014f }
    };
    StereometriaVector o = _v(0.0f, 3.115f, -0.030f);
          IncolaAnulus conus[XIII];
          IncolaAnulus cuspis[VIII];
          IncolaAnulus ala[VI];
                   i32 k;

    incola_fabrica_cardinem_ponere(f, HEROIS_PILLEUS, _v(0.0f, 3.080f,
        0.0f));
    incola_fabrica_cardinem_ponere(f, HEROIS_PETASI_APEX,
        stereometria_addere(o, _v(-0.052f, 0.345f, -0.165f)));
    _fistulam_struere(conus, CONUS, XIII, o);
    /* cuspis in conum intrat, ne nutans hiet */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        cuspis[k] = conus[V + k];
    }
    cuspis[ZEPHYRUM].u = stereometria_scalare(conus[V].u, 0.86f);
    cuspis[ZEPHYRUM].v = stereometria_scalare(conus[V].v, 0.86f);
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_PETASUS, conus, VII,
        XVIII, -180.0f, 180.0f, NIHIL);
    incola_fabrica_anulos(f, HEROIS_PETASI_APEX, P_PETASUS, cuspis,
        VIII, XIV, -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 r = ALA[k][ZEPHYRUM];

        ala[k].centrum  = stereometria_addere(o, _v(0.0f, ALA[k][I],
            0.0f));
        ala[k].u       = _v(0.630f * r, 0.095f * r, 0.0f);
        ala[k].v       = _v(0.0f, 0.205f * r, 0.590f * r);
        ala[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_PETASUS, ala, VI, XXIV,
        -180.0f, 180.0f, NIHIL);
}


/* ==================================================
 * Toga
 * ================================================== */

/* toga sine manicis, collo acuto, supra cingulum */
interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea TORSUS[IX] = {
        { 2.520f, 0.190f, 0.180f, 0.0f }, { 2.500f, 0.265f, 0.220f,
            0.0f },
        { 2.430f, 0.325f, 0.245f, 0.0f }, { 2.300f, 0.345f, 0.268f,
            0.0f },
        { 2.120f, 0.345f, 0.276f, 0.0f }, { 1.960f, 0.332f, 0.268f,
            0.0f },
        { 1.800f, 0.318f, 0.256f, 0.0f }, { 1.690f, 0.315f, 0.252f,
            0.0f },
        { 1.680f, 0.0f, 0.0f, 0.0f }
    };
    /* t, gradus, radius */
    hic_manens constans f32 STELLAE[XXIV][III] = {
        { 2.55f, 48.0f, 0.071f }, { 2.50f, -52.0f, 0.068f },
        { 3.45f, 34.0f, 0.076f }, { 3.55f, -30.0f, 0.076f },
        { 3.35f, 72.0f, 0.068f }, { 3.45f, -74.0f, 0.068f },
        { 4.30f, 4.0f, 0.071f }, { 4.55f, 54.0f, 0.073f },
        { 4.45f, -54.0f, 0.073f }, { 5.35f, 26.0f, 0.073f },
        { 5.30f, -24.0f, 0.071f }, { 5.30f, 84.0f, 0.068f },
        { 5.45f, -86.0f, 0.068f }, { 2.40f, 180.0f, 0.076f },
        { 2.60f, 138.0f, 0.071f }, { 2.55f, -140.0f, 0.071f },
        { 3.40f, 160.0f, 0.076f }, { 3.45f, -158.0f, 0.076f },
        { 3.60f, 116.0f, 0.068f }, { 3.60f, -116.0f, 0.068f },
        { 4.55f, 182.0f, 0.076f }, { 4.60f, 138.0f, 0.071f },
        { 4.60f, -136.0f, 0.071f }, { 5.50f, 160.0f, 0.071f }
    };
    /* pectus nudum inter oras */
    hic_manens constans HerosPlaga PECTUS[IV] = {
        { 2.570f, 0.165f, 0.160f, 0.0f, -60.0f, 60.0f },
        { 2.430f, 0.327f, 0.251f, 0.0f, -23.0f, 23.0f },
        { 2.320f, 0.347f, 0.273f, 0.0f, -12.0f, 12.0f },
        { 2.190f, 0.349f, 0.281f, 0.0f, -1.5f, 1.5f }
    };
    IncolaAnulus a[IX];
     IncolaRegio regio;
             i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < IX; k++)
    {
        a[k] = heros_anulus(0.0f, TORSUS[k].y, TORSUS[k].z,
            TORSUS[k].rx, TORSUS[k].radius_z);
    }
    incola_fabrica_anulos(f, HEROIS_CORPUS, P_TOGA, a, IX, XX, -180.0f,
        180.0f, NIHIL);
    heros_pannum(f, HEROIS_CORPUS, P_COLLUM, HEROS_SINE_INTUS, PECTUS,
        IV, VIII, 0.020f, FALSUM);
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        heros_stellam(f, HEROIS_CORPUS, P_STELLA, a, IX,
            STELLAE[k][ZEPHYRUM], STELLAE[k][I], STELLAE[k][II],
            (f32)(k * XXIX), &regio);
    }
    /* crux parva, deinde lamina cum signo et pendulum */
    heros_capsam(f, HEROIS_CORPUS, P_AES, 0.0f, 2.300f, 0.286f, 0.011f,
        0.040f, 0.008f);
    heros_capsam(f, HEROIS_CORPUS, P_AES, 0.0f, 2.310f, 0.286f, 0.030f,
        0.011f, 0.008f);
    heros_capsam(f, HEROIS_CORPUS, P_AES, 0.0f, 2.090f, 0.290f, 0.044f,
        0.078f, 0.014f);
    heros_globum(f, HEROIS_CORPUS, P_AES, 0.0f, 1.975f, 0.288f, 0.026f,
        0.026f, 0.020f, VIII, NIHIL);
    heros_capsam(f, HEROIS_CORPUS, P_AES, 0.0f, 1.920f, 0.284f, 0.011f,
        0.032f, 0.009f);
}

interior vacuum
_togam (
    IncolaFabrica* f)
{
    hic_manens constans s32 NODI[IV] = {
        (s32)HEROIS_STOLA_ANTERIOR, (s32)HEROIS_LACINIA_SINISTRA,
        (s32)HEROIS_STOLA_POSTERIOR, (s32)HEROIS_LACINIA_DEXTRA
    };
    /* t, gradus a medio plagae, radius; plaga quaeque paulo aliter */
    hic_manens constans f32 STELLAE[XIV][III] = {
        { 0.95f, -22.0f, 0.071f }, { 1.15f, 20.0f, 0.076f },
        { 2.00f, 0.0f, 0.078f }, { 2.60f, -30.0f, 0.076f },
        { 2.75f, 27.0f, 0.078f }, { 3.50f, -9.0f, 0.081f },
        { 4.10f, 31.0f, 0.078f }, { 4.45f, -30.0f, 0.081f },
        { 4.85f, 7.0f, 0.083f }, { 5.75f, 29.0f, 0.081f },
        { 5.80f, -17.0f, 0.083f }, { 6.55f, 8.0f, 0.081f },
        { 7.20f, -30.0f, 0.078f }, { 7.35f, 30.0f, 0.078f }
    };
    IncolaCancellus extra;
    IncolaCancellus intus;
    IncolaCancellus ora;
       IncolaAnulus anuli[TOGAE_ORDINES];
        IncolaRegio regiones[III];
                i32 p;
                i32 o;
                i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    extra.ordines   = TOGAE_ORDINES;
    extra.columnae  = TOGAE_LATERA + I;
    intus.ordines   = TOGAE_ORDINES;
    intus.columnae  = TOGAE_LATERA + I;
    ora.ordines     = II;
    ora.columnae    = TOGAE_LATERA + I;
    per (p = ZEPHYRUM; p < IV; p++)
    {
        f64 g = (f64)((f32)p * 90.0f * GRADUS);

        per (o = ZEPHYRUM; o < TOGAE_ORDINES; o++)
        {
            f32 u     = (f32)o / (f32)(TOGAE_ORDINES - I);
            f32 y     = TOGAE_SUMMUM - (TOGAE_SUMMUM - TOGAE_IMUM) * u;
            f32 z     = _togae_medium(y);
            f32 r     = _togae_radius(y);
            f32 ruga  = 0.022f + 0.016f * u;

            anuli[o]         = heros_anulus(0.0f, y, z, r, r
                * TOGAE_RATIO);
            extra.centra[o]  = _v(0.0f, y, z);
            intus.centra[o]  = _v(ULTRA * (f32)sin(g), y, ULTRA
                * (f32)cos(g));
            per (k = ZEPHYRUM; k <= TOGAE_LATERA; k++)
            {
                f64 a = (f64)(((f32)p * 90.0f - 45.0f + (f32)k
                    * 11.25f) * GRADUS);
                f32 q = r * (k % II ? 1.0f - ruga : 1.0f + ruga);
                f32 s = (f32)sin(a);
                f32 c = (f32)cos(a);

                extra.puncta[o][k] = _v(q * s, y, z + q * TOGAE_RATIO
                    * c);
                intus.puncta[o][k] = _v((q - 0.022f) * s, y, z + (q
                    * TOGAE_RATIO - 0.022f) * c);
            }
        }
        ora.centra[ZEPHYRUM]  = _v(0.0f, ULTRA, 0.0f);
        ora.centra[I]         = ora.centra[ZEPHYRUM];
        per (k = ZEPHYRUM; k <= TOGAE_LATERA; k++)
        {
            ora.puncta[ZEPHYRUM][k]  = extra.puncta[TOGAE_ORDINES
                - I][k];
            ora.puncta[I][k]         = intus.puncta[TOGAE_ORDINES
                - I][k];
        }
        incola_fabrica_cancellum(f, NODI[p], P_TOGA, &extra, NIHIL);
        incola_fabrica_cancellum(f, NODI[p], P_TOGA_INTUS, &intus,
            &regiones[ZEPHYRUM]);
        incola_fabrica_cancellum(f, NODI[p], P_TOGA_INTUS, &ora,
            &regiones[I]);
        per (k = ZEPHYRUM; k < XIV; k++)
        {
            f32 m = ((f32)heros_sors((s32)k, (s32)p, LXXXIX) / 255.0f
                - 0.5f);

            heros_stellam(f, NODI[p], P_STELLA, anuli, TOGAE_ORDINES,
                STELLAE[k][ZEPHYRUM] + m * 0.25f, (f32)p * 90.0f
                    + (p % II ? -1.0f : 1.0f) * STELLAE[k][I]
                    + m * 6.0f,
                    STELLAE[k][II], m * 72.0f, &regiones[II]);
        }
    }
}


/* ==================================================
 * Cingulum et quae inde pendent
 * ================================================== */

/* clavis: anulus, hasta, dentes */
interior vacuum
_clavem (
    IncolaFabrica* f,
              f32  x,
              f32  y,
              f32  z,
              f32  longa)
{
    s32 nodus = (s32)HEROIS_FOCALE;

    heros_circulum(f, nodus, P_AES, _v(x, y, z), _v(0.030f, 0.0f, 0.0f),
        _v(0.0f, 0.030f, 0.0f), 0.010f);
    heros_capsam(f, nodus, P_AES, x, y - 0.030f - longa * 0.5f, z,
        0.010f, longa * 0.5f, 0.010f);
    heros_capsam(f, nodus, P_AES, x + 0.022f, y - 0.018f - longa, z,
        0.018f, 0.018f, 0.008f);
}

interior vacuum
_cingulum (
    IncolaFabrica* f)
{
    /* funes duo a nodo cum cirris */
    hic_manens constans f32 FUNES[II][V][IV] = {
        { { -0.115f, 1.745f, 0.285f, 0.021f }, { -0.095f, 1.600f,
            0.315f, 0.021f }, { -0.085f, 1.400f, 0.335f, 0.021f },
            { -0.080f, 1.240f, 0.350f, 0.021f },
            { -0.080f, 1.200f, 0.352f, 0.021f } },
        { { -0.135f, 1.745f, 0.280f, 0.021f }, { -0.150f, 1.560f,
            0.305f, 0.021f }, { -0.150f, 1.300f, 0.335f, 0.021f },
            { -0.155f, 1.060f, 0.350f, 0.021f },
            { -0.155f, 1.020f, 0.352f, 0.021f } }
    };
    hic_manens constans HerosLinea PERA[VI] = {
        { 1.620f, 0.0f, 0.0f, 0.190f }, { 1.610f, 0.066f, 0.036f,
            0.190f },
        { 1.540f, 0.078f, 0.050f, 0.195f }, { 1.380f, 0.088f, 0.058f,
            0.200f },
        { 1.290f, 0.066f, 0.046f, 0.200f }, { 1.270f, 0.0f, 0.0f,
            0.200f }
    };
          IncolaAnulus a[V];
           IncolaRegio regio;
                   s32 nodus = (s32)HEROIS_FOCALE;
                   i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    /* funis crassus circa medium */
    per (k = ZEPHYRUM; k < V; k++)
    {
        f64 g = (f64)((f32)k * 90.0f * GRADUS);
        f32 r = -0.026f * (f32)cos(g);

        a[k] = heros_anulus(0.0f, 1.752f + 0.030f * (f32)sin(g), 0.0f,
            0.340f + r, 0.276f + r);
    }
    incola_fabrica_anulos(f, HEROIS_CORPUS, P_FUNIS, a, V, XX, -180.0f,
        180.0f, NIHIL);
    heros_globum(f, HEROIS_CORPUS, P_FUNIS, -0.125f, 1.750f, 0.275f,
        0.050f, 0.044f, 0.040f, X, NIHIL);

    incola_fabrica_cardinem_ponere(f, nodus, _v(0.0f, 1.752f, 0.280f));
    per (k = ZEPHYRUM; k < II; k++)
    {
         constans f32* p = FUNES[k][IV];
           HerosLinea  cirrus[V];

        _fistulam(f, nodus, P_FUNIS, FUNES[k], V, VI, _v(0.0f, 0.0f,
            0.0f), NIHIL);
        memset(cirrus, ZEPHYRUM, magnitudo(cirrus));
        cirrus[ZEPHYRUM].y  = p[I] + 0.030f;
        cirrus[I].y         = p[I] + 0.020f;
        cirrus[I].rx        = 0.032f;
        cirrus[II].y        = p[I] - 0.030f;
        cirrus[II].rx       = 0.028f;
        cirrus[III].y       = p[I] - 0.135f;
        cirrus[III].rx      = 0.046f;
        cirrus[IV].y        = p[I] - 0.130f;
        {
            i32 j;

            per (j = ZEPHYRUM; j < V; j++)
            {
                cirrus[j].radius_z  = cirrus[j].rx;
                cirrus[j].z         = p[II];
            }
        }
        heros_lineas(f, nodus, P_FUNIS, p[ZEPHYRUM], cirrus, V, VIII,
            0.10f, &regio);
    }
    /* cylindrus, claves, laminae */
    heros_capsam(f, nodus, P_FUNIS, 0.000f, 1.650f, 0.300f, 0.006f,
        0.090f, 0.006f);
    heros_capsam(f, nodus, P_AES, 0.000f, 1.515f, 0.315f, 0.026f,
        0.055f, 0.022f);
    heros_circulum(f, nodus, P_AES, _v(0.120f, 1.640f, 0.290f), _v(
        0.055f, 0.0f, 0.0f), _v(0.0f, 0.055f, 0.0f), 0.011f);
    _clavem(f, 0.100f, 1.545f, 0.310f, 0.160f);
    _clavem(f, 0.165f, 1.500f, 0.302f, 0.130f);
    heros_capsam(f, nodus, P_AES, 0.215f, 1.610f, 0.262f, 0.040f,
        0.062f, 0.012f);
    heros_capsam(f, nodus, P_AES, 0.225f, 1.300f, 0.305f, 0.032f,
        0.055f, 0.012f);
    heros_capsam(f, nodus, P_FERRUM, 0.222f, 1.450f, 0.290f, 0.006f,
        0.110f, 0.006f);

    nodus = (s32)HEROIS_PERA;
    incola_fabrica_cardinem_ponere(f, nodus, _v(-0.270f, 1.730f,
        0.180f));
    heros_lineas(f, nodus, P_CORIUM, -0.285f, PERA, VI, X, 0.0f, NIHIL);
    heros_capsam(f, nodus, P_CORIUM, -0.275f, 1.660f, 0.185f, 0.028f,
        0.085f, 0.014f);
    heros_globum(f, nodus, P_AES, -0.300f, 1.500f, 0.252f, 0.016f,
        0.016f, 0.010f, VI, NIHIL);
}


/* ==================================================
 * Iaccus
 * ================================================== */

/* ora dextra infra cubitum retro cedit: inde bracchium exit */
#define IACCI_ORDINES  IX
hic_manens constans HerosPlaga IACCUS[IACCI_ORDINES] = {
    { 2.560f, 0.260f, 0.235f, -0.010f, 34.0f, 326.0f },
    { 2.520f, 0.430f, 0.300f, -0.010f, 30.0f, 330.0f },
    { 2.440f, 0.560f, 0.330f, -0.010f, 28.0f, 331.0f },
    { 2.260f, 0.585f, 0.355f, -0.010f, 27.0f, 328.0f },
    { 2.050f, 0.580f, 0.375f, -0.015f, 27.0f, 318.0f },
    { 1.800f, 0.575f, 0.392f, -0.020f, 28.0f, 296.0f },
    { 1.550f, 0.570f, 0.410f, -0.030f, 30.0f, 272.0f },
    { 1.300f, 0.572f, 0.430f, -0.040f, 33.0f, 262.0f },
    { 1.060f, 0.576f, 0.450f, -0.050f, 36.0f, 258.0f }
};

interior vacuum
_iaccum (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga COLLARE[IV] = {
        { 2.520f, 0.235f, 0.215f, -0.010f, 36.0f, 324.0f },
        { 2.625f, 0.262f, 0.242f, -0.015f, 33.0f, 327.0f },
        { 2.630f, 0.300f, 0.275f, -0.020f, 30.0f, 330.0f },
        { 2.500f, 0.440f, 0.350f, -0.030f, 22.0f, 338.0f }
    };
    /* y, gradus, radius */
    hic_manens constans f32 BULLAE[XIX][III] = {
        { 2.300f, 52.0f, 0.046f }, { 2.290f, 36.0f, 0.040f },
        { 2.210f, 44.0f, 0.042f }, { 2.200f, 60.0f, 0.050f },
        { 2.120f, 36.0f, 0.040f }, { 2.110f, 52.0f, 0.052f },
        { 2.030f, 42.0f, 0.036f }, { 2.010f, 58.0f, 0.038f },
        { 1.920f, 48.0f, 0.048f }, { 2.380f, 40.0f, 0.032f },
        { 2.300f, -44.0f, 0.042f }, { 2.290f, -60.0f, 0.046f },
        { 2.200f, -50.0f, 0.044f }, { 2.190f, -66.0f, 0.042f },
        { 2.110f, -54.0f, 0.050f }, { 2.090f, -70.0f, 0.044f },
        { 2.010f, -62.0f, 0.040f }, { 1.960f, -74.0f, 0.040f },
        { 2.380f, -40.0f, 0.032f }
    };
    /* manica vacua ab umero sinistro: pressa, foras */
    hic_manens constans f32 MANICA[VII][V] = {
        /* x, y, z, rx, rz */
        { 0.520f, 2.450f, -0.030f, 0.000f, 0.000f },
        { 0.530f, 2.420f, -0.030f, 0.070f, 0.110f },
        { 0.570f, 2.240f, -0.030f, 0.070f, 0.155f },
        { 0.595f, 1.900f, -0.040f, 0.066f, 0.155f },
        { 0.605f, 1.500f, -0.050f, 0.064f, 0.148f },
        { 0.612f, 1.120f, -0.060f, 0.066f, 0.138f },
        { 0.612f, 1.130f, -0.060f, 0.000f, 0.000f }
    };
    StereometriaVector n;
    StereometriaVector p;
           IncolaRegio regiones[IV];
                   i32 k;
                   i32 j;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    heros_pannum(f, HEROIS_CORPUS, P_IACCUS, P_IACCUS_INTUS, IACCUS,
        IACCI_ORDINES, XXVI, 0.026f, FALSUM);
    heros_pannum(f, HEROIS_CORPUS, P_LIMBUS, P_LIMBUS, COLLARE, IV,
        XXII,
        0.020f, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* dextra post bracchium quod baculum tenet */
                 f32 s = k ? -1.0f : 1.0f;
                 f32 z = k ? -0.110f : 0.0f;
        IncolaAnulus a[VII];
        IncolaAnulus ora[IV];

        per (j = ZEPHYRUM; j < VII; j++)
        {
            a[j] = heros_anulus(s * MANICA[j][ZEPHYRUM], MANICA[j][I],
                MANICA[j][II] + z * (f32)(j > III ? III : j) / 3.0f,
                MANICA[j][III], MANICA[j][IV]);
        }
        incola_fabrica_anulos(f, HEROIS_CORPUS, P_IACCUS, a, VII, XII,
            -180.0f, 180.0f, NIHIL);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            ora[j]            = a[V];
            ora[j].centrum.y  += j < II ? 0.110f : -0.004f;
            ora[j].u.x        += j == I || j == II ? 0.014f : -0.010f;
            ora[j].v.z        += j == I || j == II ? 0.014f : -0.010f;
        }
        incola_fabrica_anulos(f, HEROIS_CORPUS, P_LIMBUS, ora, IV, XII,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        /* cuspides in umero, tres ordines */
        per (j = ZEPHYRUM; j < XV; j++)
        {
            StereometriaVector via[II];
                           f32 radii[II];

            p = _in_plagis(IACCUS, IACCI_ORDINES, 2.500f - 0.040f
                * (f32)(j / V), s * (62.0f + 13.0f * (f32)(j % V)),
                -0.004f, &n);
            via[ZEPHYRUM]    = p;
            via[I]           = stereometria_addere(p,
                stereometria_scalare(n, 0.060f));
            radii[ZEPHYRUM]  = 0.021f;
            radii[I]         = 0.0f;
            heros_tubum(f, HEROIS_CORPUS, P_CUSPIS, via, radii, II, V,
                &regiones[I]);
        }
    }
    per (k = ZEPHYRUM; k < XIX; k++)
    {
        p = _in_plagis(IACCUS, IACCI_ORDINES, BULLAE[k][ZEPHYRUM],
            BULLAE[k][I], 0.010f, &n);
        incola_fabrica_notare(f, &k);
        heros_bullam(f, HEROIS_CORPUS, P_BULLA, p, n, BULLAE[k][II],
            NIHIL);
        incola_fabrica_notare(f, NIHIL);
    }
    /* globuli orae sinistrae; sinus cum operculo */
    per (k = ZEPHYRUM; k < V; k++)
    {
        p = _in_plagis(IACCUS, IACCI_ORDINES, 2.05f - 0.225f * (f32)k,
            32.0f + 1.2f * (f32)k, 0.006f, &n);
        heros_bullam(f, HEROIS_CORPUS, P_AES, p, n, 0.024f,
            &regiones[II]);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

/* nudum, gracile, squamosum; pugnus circa baculum, ungues */
interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea LACERTUS[VII] = {
        { 2.480f, 0.0f, 0.0f, 0.0f }, { 2.450f, 0.070f, 0.075f, 0.0f },
        { 2.370f, 0.108f, 0.112f, 0.0f }, { 2.240f, 0.098f, 0.102f,
            0.0f },
        { 2.050f, 0.078f, 0.084f, 0.0f }, { 1.900f, 0.072f, 0.076f,
            0.0f },
        { 1.840f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CUBITUS[VI] = {
        { 1.960f, 0.0f, 0.0f, 0.0f }, { 1.920f, 0.070f, 0.074f, 0.0f },
        { 1.800f, 0.084f, 0.088f, 0.0f }, { 1.640f, 0.066f, 0.070f,
            0.0f },
        { 1.520f, 0.054f, 0.060f, 0.0f }, { 1.470f, 0.0f, 0.0f, 0.0f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 h         = s * 0.42f;
    i32 k;
    i32 j;

    heros_lineas(f, superior, P_BRACCHIUM, h, LACERTUS, VII, XII, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, superior + I, P_BRACCHIUM, h, CUBITUS, VI, XII,
        0.0f,
        &regiones[I]);
    heros_globum(f, manus, P_BRACCHIUM, h, 1.440f, -0.020f, 0.072f,
        0.110f, 0.084f, XII, &regiones[II]);
    per (k = ZEPHYRUM; k < V; k++)
    {
        StereometriaVector via[VI];
                       f32 radii[VI];
                       f32 y = 1.500f - 0.052f * (f32)k;

        via[ZEPHYRUM]  = _v(h + s * 0.050f, y, -0.010f);
        via[I]         = _v(h + s * 0.066f, y - 0.004f, 0.062f);
        via[II]        = _v(h + s * 0.010f, y - 0.008f, 0.090f);
        via[III]       = _v(h - s * 0.056f, y - 0.008f, 0.064f);
        si (k == IV)
        {
            /* pollex */
            via[ZEPHYRUM]  = _v(h - s * 0.040f, 1.490f, -0.040f);
            via[I]         = _v(h - s * 0.078f, 1.480f, 0.030f);
            via[II]        = _v(h - s * 0.050f, 1.482f, 0.096f);
            via[III]       = _v(h - s * 0.004f, 1.486f, 0.114f);
        }
        via[IV]  = via[III];
        via[V]   = stereometria_addere(via[III], k == IV ? _v(s
            * 0.046f, 0.010f, 0.006f) : _v(-s * 0.008f, -0.018f,
                -0.052f));
        per (j = ZEPHYRUM; j < VI; j++)
        {
            radii[j] = j == V ? 0.0f : j == IV ? 0.020f : 0.028f;
        }
        heros_tubum(f, manus, P_BRACCHIUM, via, radii, IV, VI,
            &regiones[III]);
        heros_tubum(f, manus, P_UNGUIS, via + IV, radii + IV, II, V,
            &regiones[IV]);
    }
}

/* manica togae lata: ab antebracchio deorsum (-z ossis) cadit cum
 * cubitus flexus est. Sola dextra: sinistrum bracchium sub iacco
 * nudum est */
interior vacuum
_manicam (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea SUPERIOR[VI] = {
        { 2.455f, 0.0f, 0.0f, 0.0f }, { 2.430f, 0.075f, 0.080f, 0.0f },
        { 2.350f, 0.112f, 0.118f, 0.0f }, { 2.150f, 0.116f, 0.124f,
            0.0f },
        { 1.900f, 0.120f, 0.132f, 0.0f }, { 1.820f, 0.0f, 0.0f, 0.0f }
    };
    /* y, rx, rz, z */
    hic_manens constans f32 SINUS[VII][IV] = {
        { 1.990f, 0.0f, 0.0f, 0.0f }, { 1.960f, 0.118f, 0.122f,
            0.000f },
        { 1.860f, 0.140f, 0.190f, -0.065f },
        { 1.740f, 0.166f, 0.300f, -0.180f },
        { 1.620f, 0.184f, 0.400f, -0.285f },
        { 1.545f, 0.184f, 0.430f, -0.320f },
        { 1.530f, 0.170f, 0.410f, -0.315f }
    };
    hic_manens constans f32 STELLAE[VIII][III] = {
        { 1.90f, 90.0f, 0.056f }, { 2.95f, 118.0f, 0.066f },
        { 3.05f, 66.0f, 0.062f }, { 3.95f, 96.0f, 0.070f },
        { 1.90f, -90.0f, 0.056f }, { 2.95f, -118.0f, 0.066f },
        { 3.05f, -66.0f, 0.062f }, { 3.95f, -96.0f, 0.070f }
    };
    IncolaAnulus a[VII];
 IncolaCancellus os;
     IncolaRegio regio;
             s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II);
             f32 h         = -0.42f;
             i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    heros_lineas(f, superior, P_TOGA, h, SUPERIOR, VI, XII, 0.0f,
        NIHIL);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k] = heros_anulus(h, SINUS[k][ZEPHYRUM], SINUS[k][III],
            SINUS[k][I], SINUS[k][II]);
    }
    incola_fabrica_anulos(f, superior + I, P_TOGA, a, VII, XVI, -180.0f,
        180.0f, NIHIL);
    /* os manicae nigrum, paulo intra oram; centra longe supra sunt ut
     * facies deorsum spectet */
    os.ordines   = III;
    os.columnae  = XVII;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 d = k == ZEPHYRUM ? 1.0f : k == I ? 0.72f : 0.0f;
        i32 j;

        os.centra[k] = stereometria_addere(a[VI].centrum, _v(0.0f, 4.0f,
            0.0f));
        per (j = ZEPHYRUM; j < XVII; j++)
        {
            f64 g = (f64)((-180.0f + 22.5f * (f32)j) * GRADUS);

            os.puncta[k][j] = stereometria_addere(a[VI].centrum, _v(
                a[VI].u.x * d * (f32)sin(g), 0.030f * (f32)k, a[VI].v.z
                * d * (f32)cos(g)));
        }
    }
    incola_fabrica_cancellum(f, superior + I, P_TOGA_INTUS, &os, NIHIL);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        heros_stellam(f, superior + I, P_STELLA, a, VII,
            STELLAE[k][ZEPHYRUM], STELLAE[k][I], STELLAE[k][II],
            (f32)(k * XXXI), &regio);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.320f, 0.0f, 0.0f, 0.0f }, { 1.260f, 0.120f, 0.130f, 0.0f },
        { 1.080f, 0.135f, 0.148f, 0.0f }, { 0.860f, 0.112f, 0.122f,
            0.0f },
        { 0.680f, 0.092f, 0.098f, 0.0f }, { 0.610f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VI] = {
        { 0.790f, 0.0f, 0.0f, 0.0f }, { 0.750f, 0.082f, 0.088f, 0.0f },
        { 0.580f, 0.090f, 0.098f, 0.0f }, { 0.340f, 0.072f, 0.078f,
            0.0f },
        { 0.160f, 0.068f, 0.074f, 0.0f }, { 0.100f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PES[VI] = {
        { 0.240f, 0.0f, 0.0f, 0.0f }, { 0.200f, 0.074f, 0.082f, 0.0f },
        { 0.130f, 0.088f, 0.130f, 0.040f }, { 0.060f, 0.104f, 0.165f,
            0.075f },
        { 0.004f, 0.100f, 0.165f, 0.080f }, { 0.004f, 0.0f, 0.0f,
            0.080f }
    };
    hic_manens constans f32 DIGITI[III] = { -24.0f, 4.0f, 32.0f };
                        f32 signum = latus ? -1.0f : 1.0f;
                        f32 x = signum * 0.225f;
                        s32 pes = (s32)(HEROIS_PES_SINISTER + latus);
                        i32 k;

    heros_lineas(f, (s32)(HEROIS_CRUS_SINISTRUM + latus), P_BRACCHIUM,
        x,
        FEMUR, VI, XII, 0.0f, &regiones[ZEPHYRUM]);
    heros_lineas(f, (s32)(HEROIS_TIBIA_SINISTRA + latus), P_BRACCHIUM,
        x,
        TIBIA, VI, XII, 0.0f, &regiones[I]);
    heros_lineas(f, pes, P_BRACCHIUM, x, PES, VI, XII, 0.0f,
        &regiones[II]);
    per (k = ZEPHYRUM; k < III; k++)
    {
        StereometriaVector via[VI];
                       f32 radii[VI];
                       f64 g = (f64)(DIGITI[k] * GRADUS);
                       f32 a = signum * (f32)sin(g);
                       f32 c = (f32)cos(g);

        via[ZEPHYRUM]    = _v(x + a * 0.100f, 0.080f, 0.08f + c
            * 0.060f);
        via[I]           = _v(x + a * 0.200f, 0.072f, 0.08f + c
            * 0.170f);
        via[II]          = _v(x + a * 0.245f, 0.048f, 0.08f + c
            * 0.240f);
        via[III]         = _v(x + a * 0.235f, 0.052f, 0.08f + c
            * 0.225f);
        via[IV]          = _v(x + a * 0.285f, 0.056f, 0.08f + c
            * 0.285f);
        via[V]           = _v(x + a * 0.325f, 0.008f, 0.08f + c
            * 0.330f);
        radii[ZEPHYRUM]  = 0.046f;
        radii[I]         = 0.044f;
        radii[II]        = 0.034f;
        radii[III]       = 0.028f;
        radii[IV]        = 0.024f;
        radii[V]         = 0.0f;
        heros_tubum(f, pes, P_BRACCHIUM, via, radii, III, VI,
            &regiones[III]);
        heros_tubum(f, pes, P_UNGUIS, via + III, radii + III, III, VI,
            &regiones[IV]);
    }
}


/* ==================================================
 * Cauda
 * ================================================== */

/* x, y, z, radius: intra togam descendit, sub ora sinistra exit, a
 * tergo ad dextram circumit, cuspis sursum */
hic_manens constans f32 CAUDA[CAUDAE_NODI][IV] = {
    { 0.000f, 1.620f, -0.080f, 0.090f },
    { 0.010f, 1.050f, -0.120f, 0.115f },
    { 0.040f, 0.430f, -0.190f, 0.130f },
    { 0.330f, 0.145f, -0.280f, 0.138f },
    { 0.740f, 0.140f, -0.440f, 0.138f },
    { 0.840f, 0.135f, -0.780f, 0.130f },
    { 0.400f, 0.125f, -1.010f, 0.120f },
    { -0.280f, 0.112f, -1.000f, 0.106f },
    { -0.860f, 0.100f, -0.780f, 0.086f },
    { -1.160f, 0.280f, -0.420f, 0.056f },
    { -1.000f, 0.680f, -0.160f, 0.000f }
};

#define NODUS_APICIS     III
#define NODUS_CUSPIDIS   VII

/* curva per nodos lenis (Catmull-Rom) */
interior vacuum
_in_cauda (
    f32  t,
    f32* r)
{
    i32 k = (i32)t;
    f32 u;
    i32 j;

    k = k > CAUDAE_NODI - II ? CAUDAE_NODI - II : k;
    u = t - (f32)k;
    per (j = ZEPHYRUM; j < IV; j++)
    {
        f32 a = CAUDA[k ? k - I : ZEPHYRUM][j];
        f32 b = CAUDA[k][j];
        f32 c = CAUDA[k + I][j];
        f32 d = CAUDA[k + II < CAUDAE_NODI ? k + II : k + I][j];

        r[j] = b + 0.5f * u * (c - a + u * (2.0f * a - 5.0f * b + 4.0f
            * c - d + u * (3.0f * (b - c) + d - a)));
    }
    r[III] = r[III] < 0.0f ? 0.0f : r[III];
}

/* pars inter nodos; capita in partes vicinas intrant, ut flexa non
 * hiet */
interior vacuum
_partem_caudae (
    IncolaFabrica* f,
              s32  articulus,
              f32  ab,
              f32  ad,
              s32* initium)
{
    f32 p[XVI][IV];
    b32 cuspis = ad > (f32)CAUDAE_NODI - 1.5f;
    i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 t = _miscere(ab - 0.12f, cuspis ? ad : ad + 0.12f, (f32)(k
            ? k - I : ZEPHYRUM) / (cuspis ? 14.0f : 13.0f));

        si (!cuspis && k == XV)
        {
            t = ad + 0.16f;
        }
        _in_cauda(t < 0.0f ? 0.0f : t, p[k]);
        si (!k)
        {
            p[k][I] += 0.01f;
        }
        si (k == ZEPHYRUM || (!cuspis && k == XV))
        {
            p[k][III] = 0.0f;
        }
    }
    incola_fabrica_notare(f, initium);
    _fistulam(f, articulus, P_CAUDA, p, XVI, XII, _v(0.0f, 0.0f, 0.0f),
        NIHIL);
    incola_fabrica_notare(f, NIHIL);
    per (k = I; k < XVI; k++)
    {
        f32 d = 0.0f;
        i32 j;

        per (j = ZEPHYRUM; j < III; j++)
        {
            d += (p[k][j] - p[k - I][j]) * (p[k][j] - p[k - I][j]);
        }
        *initium += (s32)((f32)sqrt((f64)d) * INCOLA_DENSITAS + 0.5f);
    }
}


/* ==================================================
 * Baculum cum lanterna
 * ================================================== */

interior StereometriaVector
_in_sede (
    StereometriaVector  o,
    StereometriaVector  x,
    StereometriaVector  y,
    StereometriaVector  z,
          constans f32* p)
{
    redde stereometria_addere(o, stereometria_addere(
        stereometria_scalare(x, p[ZEPHYRUM]), stereometria_addere(
            stereometria_scalare(y, p[I]), stereometria_scalare(z,
                p[II]))));
}

/* anuli circa axem y lanternae: altitudo, radius */
interior vacuum
_tornare (
         IncolaFabrica* f,
                   s32  nodus,
                   i32  genus,
    StereometriaVector  o,
          constans f32  (*l)[II],
                   i32  numerus,
                   i32  latera)
{
    HerosLinea q[XII];
           i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        q[k].y         = o.y + l[k][ZEPHYRUM];
        q[k].rx        = l[k][I];
        q[k].radius_z  = l[k][I];
        q[k].z         = o.z;
    }
    heros_lineas(f, nodus, genus, o.x, q, numerus, latera, 0.0f, NIHIL);
}

/* ab unco pendens; @o: ubi uncum tangit */
interior vacuum
_lanternam (
         IncolaFabrica* f,
                   s32  nodus,
    StereometriaVector  o)
{
    hic_manens constans f32 TECTUM[VIII][II] = {
        { -0.080f, 0.0f }, { -0.082f, 0.026f }, { -0.108f, 0.030f },
        { -0.130f, 0.058f }, { -0.150f, 0.064f }, { -0.175f, 0.098f },
        { -0.190f, 0.098f }, { -0.190f, 0.0f }
    };
    hic_manens constans f32 VITRUM[VII][II] = {
        { -0.186f, 0.0f }, { -0.188f, 0.058f }, { -0.230f, 0.082f },
        { -0.290f, 0.086f }, { -0.340f, 0.066f }, { -0.375f, 0.052f },
        { -0.378f, 0.0f }
    };
    hic_manens constans f32 BASIS[VIII][II] = {
        { -0.366f, 0.0f }, { -0.368f, 0.062f }, { -0.388f, 0.076f },
        { -0.400f, 0.058f }, { -0.424f, 0.066f }, { -0.436f, 0.092f },
        { -0.462f, 0.092f }, { -0.462f, 0.0f }
    };
    i32 k;

    heros_circulum(f, nodus, P_FERRUM, _v(o.x, o.y - 0.042f, o.z), _v(
        0.030f, 0.0f, 0.0f), _v(0.0f, 0.045f, 0.0f), 0.008f);
    _tornare(f, nodus, P_FERRUM, o, TECTUM, VIII, XII);
    _tornare(f, nodus, P_FERRUM, o, BASIS, VIII, XII);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* fila circa vitrum */
                       f64 g = (f64)((45.0f + 90.0f * (f32)k) * GRADUS);
                       f32 s = (f32)sin(g);
                       f32 c = (f32)cos(g);
        StereometriaVector via[IV];
                       f32 radii[IV];
                       i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 r = j == ZEPHYRUM ? 0.088f : j == III ? 0.070f : 0.102f;

            via[j]    = _v(o.x + r * s, o.y - 0.180f - 0.070f * (f32)j,
                o.z + r * c);
            radii[j]  = 0.008f;
        }
        heros_tubum(f, nodus, P_FERRUM, via, radii, IV, IV, NIHIL);
    }
    _tornare(f, nodus, P_LUMEN, o, VITRUM, VII, XII);
}

/* a pugno (0) deorsum ad solum, sursum ad uncum nodosum; x foras */
interior vacuum
_baculum (
         IncolaFabrica* f,
                   s32  nodus,
    StereometriaVector  o,
    StereometriaVector  y)
{
    hic_manens constans f32 HASTA[XVI][IV] = {
        { 0.000f, -1.630f, 0.000f, 0.000f },
        { 0.000f, -1.620f, 0.000f, 0.030f },
        { 0.018f, -1.280f, 0.006f, 0.034f },
        { -0.004f, -1.160f, 0.010f, 0.046f },
        { 0.014f, -0.800f, -0.008f, 0.036f },
        { -0.014f, -0.680f, 0.006f, 0.048f },
        { 0.004f, -0.280f, 0.000f, 0.038f },
        { 0.000f, 0.120f, 0.000f, 0.036f },
        { 0.016f, 0.420f, -0.010f, 0.050f },
        { -0.006f, 0.600f, 0.010f, 0.039f },
        { 0.008f, 0.860f, 0.000f, 0.050f },
        { -0.020f, 1.060f, 0.006f, 0.050f },
        { -0.075f, 1.170f, 0.000f, 0.064f },
        { -0.155f, 1.185f, 0.010f, 0.070f },
        { -0.215f, 1.120f, 0.000f, 0.050f },
        { -0.225f, 1.060f, 0.000f, 0.000f }
    };
    hic_manens constans f32 NODI[IV][IV] = {
        { -0.110f, 1.215f, 0.030f, 0.046f },
        { -0.180f, 1.175f, -0.040f, 0.042f },
        { -0.045f, 1.130f, 0.045f, 0.038f },
        { 0.018f, 0.700f, 0.030f, 0.032f }
    };
    hic_manens constans f32 UNCUS[III]  = { -0.212f, 1.085f, 0.0f };
         StereometriaVector n           =
             stereometria_normalizare(y);
         StereometriaVector x = stereometria_normalizare(
             stereometria_subtrahere(_v(1.0f, 0.0f, 0.0f),
             stereometria_scalare(n, n.x)));
    StereometriaVector z = stereometria_crux(x, n);
                   f32 p[XVI][IV];
                   i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        StereometriaVector q = _in_sede(o, x, n, z, HASTA[k]);

        p[k][ZEPHYRUM]  = q.x;
        p[k][I]         = q.y;
        p[k][II]        = q.z;
        p[k][III]       = HASTA[k][III];
    }
    _fistulam(f, nodus, P_LIGNUM, p, XVI, VIII, _v(0.0f, 0.0f, 0.0f),
        NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector q = _in_sede(o, x, n, z, NODI[k]);

        heros_globum(f, nodus, P_LIGNUM, q.x, q.y, q.z, NODI[k][III],
            NODI[k][III] * 0.8f, NODI[k][III], VIII, NIHIL);
    }
    _lanternam(f, nodus, _in_sede(o, x, n, z, UNCUS));
}


/* ==================================================
 * Partes
 * ================================================== */

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[V];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, regiones);
    _bracchium(f, I, regiones);
}

interior vacuum
_pars_manicarum (
    IncolaFabrica* f)
{
    _manicam(f);
}

interior vacuum
_pars_crurum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[V];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _crus(f, ZEPHYRUM, regiones);
    _crus(f, I, regiones);
}

interior vacuum
_pars_caudae (
    IncolaFabrica* f)
{
    constans f32* a        = CAUDA[NODUS_APICIS];
    constans f32* c        = CAUDA[NODUS_CUSPIDIS];
             s32  initium  = ZEPHYRUM;

    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_APEX, _v(a[ZEPHYRUM],
        a[I], a[II]));
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_CUSPIS, _v(
        c[ZEPHYRUM], c[I], c[II]));
    _partem_caudae(f, HEROIS_CAUDA, 0.0f, (f32)NODUS_APICIS, &initium);
    _partem_caudae(f, HEROIS_CAUDA_APEX, (f32)NODUS_APICIS,
        (f32)NODUS_CUSPIDIS, &initium);
    _partem_caudae(f, HEROIS_CAUDA_CUSPIS, (f32)NODUS_CUSPIDIS,
        (f32)(CAUDAE_NODI - I), &initium);
}

interior vacuum
_pars_baculi (
    IncolaFabrica* f)
{
    StereometriaVector tergum = _v(0.100f, 1.700f, -0.600f);

    incola_fabrica_lucere(f, P_LUMEN);
    _baculum(f, HEROIS_BACULUM, heros_articuli_locus(HEROIS_BACULUM),
        _v(0.0f, 1.0f, 0.0f));
    incola_fabrica_cardinem_ponere(f, HEROIS_BACULUM_SARCINAE, tergum);
    _baculum(f, HEROIS_BACULUM_SARCINAE, tergum, _v(-0.60f, 1.0f,
        0.0f));
}

hic_manens constans HerosPars PARTES[] = {
    { "caput", _caput, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "perspicilla", _perspicilla, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pilleus", _petasum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "toga", _togam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cingulum", _cingulum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestis", _iaccum, HEROIS_DRACONIS_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae_latae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f,
        0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _pars_caudae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "baculum", _pars_baculi, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "draco", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_draconis_genus (vacuum)
{
    redde &GENUS;
}
