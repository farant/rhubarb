/* heros_fungus.c - fungus viator (heros.h)
 *
 * Mensurae ex tabula Franisci (frons, obliquus, latus, tergum): unitas
 * una = CLXV pixela tabulae, pedes in y 0, cacumen pilei ad 3.84.
 * Exemplar emptum non adhibetur. */

#include "heros_fungus.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define PILEI_LATUS  1.17f
#define PILEI_IMUM   0.90f
#define VERRUCAE     LXXXIV
#define LORI_PUNCTA  XII

nomen enumeratio {
    P_STIRPS = ZEPHYRUM, P_OCULUS, P_IRIS, P_PILEUS, P_ORA, P_LAMELLAE,
    P_VERRUCA, P_LANA, P_LANA_TORTA, P_COSTAE, P_TUNICA, P_TUNICA_INTUS,
        P_COLLARE,
    P_FILUM, P_BRACAE, P_LIMBUS, P_CINGULUM, P_METALLUM, P_LORUM,
    P_PERA, P_CUTIS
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


/* ==================================================
 * Pictores
 * ================================================== */

/* stirps fibrosa; genae roseae et os rectum in ea pinguntur */
interior vacuum
_stirpem_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    StereometriaVector q    = t->locus;
                   f32 lux  = 1.0f + (heros_pili(t->x, t->y, V) - 1.0f)
                       * 0.55f;
                   f32 dx  = (_modulus(q.x) - 0.325f) / 0.095f;
                   f32 dy  = (q.y - 2.725f) / 0.080f;
                   f32 m   = 1.25f - (dx * dx + dy * dy);

    si (q.z > 0.0f && _modulus(q.x) < 0.085f && _modulus(q.y - 2.705f)
        < 0.0125f)
    {
        heros_tingere(rgb, 128.0f, 62.0f, 34.0f, 1.0f);
        redde;
    }
    si (q.z <= 0.0f || m <= 0.0f)
    {
        heros_tingere(rgb, 255.0f, 226.0f, 178.0f, q.y > 3.08f ? lux
            * 0.86f : lux);
        redde;
    }
    m = m > 0.75f ? 0.75f : m;
    heros_tingere(rgb, 255.0f, 224.0f - 104.0f * m, 178.0f - 64.0f
        * m, lux);
}

/* cutis pilei: fila radiantia, ad oram rubriora, ad cacumen clariora */
interior vacuum
_pileum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 x = t->locus.x / PILEI_LATUS;
    f32 z = t->locus.z / PILEI_IMUM;
    f32 r = (f32)sqrt((f64)(x * x + z * z));
    s32 a = (s32)(atan2((f64)x, (f64)z) * 46.0);
    f32 lux  = 0.93f + 0.14f * (f32)heros_sors(a, (s32)(r * 7.0f),
        XVII) / 255.0f;

    lux  *= heros_granum(t->x, t->y, XI);
    r    = r > 1.0f ? 1.0f : r;
    heros_tingere(rgb, 236.0f - 18.0f * r, 122.0f - 44.0f * r, 56.0f
        - 22.0f * r, lux);
}

/* lamellae: radii alterni lucidi et umbrosi a stirpe ad oram */
interior vacuum
_lamellas_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 x    = t->locus.x / PILEI_LATUS;
    f32 z    = t->locus.z / PILEI_IMUM;
    f32 r    = (f32)sqrt((f64)(x * x + z * z));
    i32 a    = (i32)((atan2((f64)x, (f64)z) / 6.2831853 + 1.0) * 108.0);
    f32 lux  = a % II ? 1.06f : r < 0.62f ? 0.74f : 0.82f;

    lux *= 0.80f + 0.24f * (r > 1.0f ? 1.0f : r);
    heros_tingere(rgb, 238.0f, 216.0f, 168.0f, lux);
}

/* lana: funes torti inter striis purpuratis umbrae */
interior vacuum
_lanam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    i32 c    = (i32)(t->x + 4096) % XII;
    s32 d    = c < VI ? (s32)c - III : (s32)c - IX;
    f32 lux  = heros_granum(t->x, t->y, VII);

    si (c == VI || c == ZEPHYRUM)
    {
        heros_tingere(rgb, 214.0f, 178.0f, 134.0f, lux * 0.74f);
        redde;
    }
    d = d < ZEPHYRUM ? -d : d;
    si ((i32)(t->y + (c < VI ? d : -d) * II + 4096) % VI < II)
    {
        lux *= 0.80f;
    }
    alioquin si (d == ZEPHYRUM)
    {
        lux *= 1.08f;
    }
    heros_tingere(rgb, 214.0f, 178.0f, 134.0f, lux);
}

/* textum viride: stamina et subtemina pallida, inaequalia */
interior vacuum
_tunicam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 lux  = heros_granum(t->x, t->y, III);
    i32 sx   = heros_sors(t->x, V, XLI);
    i32 sy   = heros_sors(IX, t->y, XLIII);

    si (   (sx < XLVI && heros_sors(t->x, t->y / V, XLVII) > LXX)
        || (sy < XLVI && heros_sors(t->x / V, t->y, LIII) > LXX))
    {
        heros_tingere(rgb, 136.0f, 140.0f, 64.0f, lux);
        redde;
    }
    si (sx > CCX || sy > CCX)
    {
        lux *= 0.88f;
    }
    heros_tingere(rgb, 104.0f, 118.0f, 46.0f, lux);
}

interior vacuum
_peram_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 lux  = heros_granum(t->x, t->y, XIII);
    s32 x    = t->x < ZEPHYRUM ? -t->x - I : t->x;
    s32 ora  = t->latitudo / II - x;
    s32 sum = t->y < t->altitudo - t->y - I ? t->y : t->altitudo - t->y
        - I;

    si (   t->latitudo > VIII && t->altitudo > VIII
        && ((ora == II && t->y % III) || (sum == I && x % III)))
    {
        heros_tingere(rgb, 178.0f, 112.0f, 62.0f, 1.0f);
        redde;
    }
    lux *= heros_sors(t->x / III, t->y / II, LIX) < LX ? 0.88f : 1.02f;
    heros_tingere(rgb, 122.0f, 62.0f, 34.0f, lux);
}

interior vacuum
_pingere (
             constans vacuum* ctx,
                         i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    s32 x     = t->x;
    s32 y     = t->y;
    f32 lux   = heros_granum(x, y, genus);
    f32 pili  = heros_pili(x, y, genus);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_STIRPS:
            _stirpem_pingere(t, rgb);
            redde;
        casus P_OCULUS:
            si (   (x == -I || x == -II) && (y == t->altitudo / II - II
                || y == t->altitudo / II - III))
            {
                heros_tingere(rgb, 250.0f, 246.0f, 238.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 24.0f, 18.0f, 16.0f, 1.0f);
            redde;
        casus P_IRIS:
            heros_tingere(rgb, 226.0f, 140.0f, 56.0f, lux);
            redde;
        casus P_PILEUS:
            _pileum_pingere(t, rgb);
            redde;
        casus P_ORA:
            heros_tingere(rgb, 240.0f, 154.0f, 48.0f, lux);
            redde;
        casus P_LAMELLAE:
            _lamellas_pingere(t, rgb);
            redde;
        casus P_VERRUCA:
            heros_tingere(rgb, 240.0f, 214.0f, 176.0f, lux);
            redde;
        casus P_LANA:
            _lanam_pingere(t, rgb);
            redde;
        casus P_LANA_TORTA:
            heros_tingere(rgb, 226.0f, 192.0f, 148.0f, lux * ((i32)(x
                + y
                + 4096) % III == ZEPHYRUM ? 0.84f : 1.02f));
            redde;
        casus P_COSTAE:
            heros_tingere(rgb, 212.0f, 176.0f, 132.0f, (i32)(x + 4096)
                % III == ZEPHYRUM ? 0.72f : 1.04f);
            redde;
        casus P_TUNICA:
            _tunicam_pingere(t, rgb);
            redde;
        casus P_TUNICA_INTUS:
            heros_tingere(rgb, 74.0f, 88.0f, 36.0f, lux);
            redde;
        casus P_COLLARE:
            heros_tingere(rgb, 106.0f, 124.0f, 44.0f, lux
                * ((i32)(x + 4096) % IV == ZEPHYRUM ? 0.66f : 1.06f));
            redde;
        casus P_FILUM:
            heros_tingere(rgb, 150.0f, 156.0f, 66.0f, (i32)(y + 4096)
                % IV < II ? 0.78f : 1.10f);
            redde;
        casus P_BRACAE:
            heros_tingere(rgb, 226.0f, 104.0f, 40.0f, lux * (0.94f
                + 0.12f * (f32)heros_sors((x + y) / III, (y - x) / V,
                    XXXVII) / 255.0f));
            redde;
        casus P_LIMBUS:
            heros_tingere(rgb, 214.0f, 92.0f, 34.0f, y == I ? 0.74f
                : lux);
            redde;
        casus P_CINGULUM:
            heros_tingere(rgb, 58.0f, 44.0f, 36.0f, lux);
            redde;
        casus P_METALLUM:
            heros_tingere(rgb, 156.0f, 152.0f, 144.0f, y < t->altitudo
                / III ? 1.22f : 0.90f);
            redde;
        casus P_LORUM:
            heros_tingere(rgb, 116.0f, 56.0f, 32.0f, lux);
            redde;
        casus P_PERA:
            _peram_pingere(t, rgb);
            redde;
        ordinarius:   /* P_CUTIS */
            heros_tingere(rgb, 232.0f, 214.0f, 176.0f, 1.0f + (pili
                - 1.0f) * 0.55f);
            redde;
    }
}


/* ==================================================
 * Pileus
 * ================================================== */

#define LINEAE_PILEI  X

/* pars radii, pars altitudinis supra oram: in cacumine leniter cava, ad
 * oram tumida */
hic_manens constans f32 PILEUS[LINEAE_PILEI][II] = {
    { 0.0f, 1.0f }, { 0.13f, 0.965f }, { 0.28f, 0.87f },
    { 0.45f, 0.735f }, { 0.62f, 0.60f }, { 0.77f, 0.465f },
    { 0.89f, 0.31f }, { 0.965f, 0.155f }, { 1.0f, 0.03f },
    { 0.99f, 0.0f }
};

/* ora obliqua: sinistrorsum et antrorsum elata, dextrorsum et retro
 * demissa, leniter undans */
interior f32
_ora_pilei (
    f32 a)
{
    redde 2.985f + 0.185f * (f32)sin((f64)a) + 0.145f
        * (f32)cos((f64)a) + 0.020f * (f32)sin((f64)(a * 3.0f + 0.7f));
}

interior StereometriaVector
_pilei_punctum (
    f32 radius,
    f32 altitudo,
    f32 a)
{
    f32 ora   = _ora_pilei(a);
    f32 m     = 1.0f - radius;
    f32 unda  = 1.0f + 0.022f * (f32)sin((f64)(a * 5.0f)) * radius;

    /* cacumen (-0.07, 3.84, -0.06) */
    redde _v(PILEI_LATUS * radius * unda * (f32)sin((f64)a) - 0.07f
        * m, ora + (3.84f - ora) * altitudo, PILEI_IMUM * radius * unda
        * (f32)cos((f64)a) - 0.06f * m + 0.02f);
}

/* altitudo profili inter lineas */
interior f32
_pilei_altitudo (
    f32 radius)
{
    i32 k = I;

    dum (k + II < LINEAE_PILEI && PILEUS[k][ZEPHYRUM] < radius)
    {
        k++;
    }
    redde PILEUS[k - I][I] + (PILEUS[k][I] - PILEUS[k - I][I])
        * (radius - PILEUS[k - I][ZEPHYRUM]) / (PILEUS[k][ZEPHYRUM]
            - PILEUS[k - I][ZEPHYRUM]);
}

/* verruca: tumulus humilis inaequalis in cute pilei */
interior vacuum
_verrucam (
    IncolaFabrica* f,
              i32  index,
      IncolaRegio* regio)
{
    f32 radius = (f32)sqrt((f64)(((f32)index + 0.7f) / ((f32)VERRUCAE
        + 1.5f))) * 0.96f;
    f32 a      = (f32)index * 137.508f * GRADUS + ((f32)heros_sors(
        (s32)index, III, LXI) / 255.0f - 0.5f) * 0.20f;
    f32 q      = radius > 0.94f ? 0.90f : radius + 0.04f;
    f32 l      = 0.030f + 0.020f * (f32)heros_sors((s32)index, VII,
        LXVII) / 255.0f;
    StereometriaVector o  = _pilei_punctum(radius,
        _pilei_altitudo(radius), a);
    StereometriaVector ex = stereometria_subtrahere(_pilei_punctum(q,
        _pilei_altitudo(q), a), o);
    StereometriaVector tr = stereometria_subtrahere(_pilei_punctum(
        radius, _pilei_altitudo(radius), a + 0.05f), o);
    StereometriaVector n;
          IncolaAnulus v[IV];
                   i32 k;

    si (q < radius)
    {
        ex = stereometria_scalare(ex, -1.0f);
    }
    ex  = stereometria_normalizare(ex);
    n   = stereometria_normalizare(stereometria_crux(ex, tr));
    si (n.y < 0.0f)
    {
        n = stereometria_scalare(n, -1.0f);
    }
    tr = stereometria_crux(n, ex);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = k == ZEPHYRUM ? 0.0f : k == I ? 0.70f : k == II ? 1.0f
            : 1.05f;
        f32 h = k == ZEPHYRUM ? 0.030f : k == I ? 0.026f : k == II
            ? 0.010f : -0.020f;

        v[k].centrum  = stereometria_addere(o, stereometria_scalare(n,
            h));
        v[k].u       = stereometria_scalare(tr, r * l);
        v[k].v       = stereometria_scalare(ex, r * l * 0.80f);
        v[k].dentes  = k == II ? 0.14f : 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_VERRUCA, v, IV, VI,
        -180.0f, 180.0f, regio);
}

interior vacuum
_pileum (
    IncolaFabrica* f)
{
    /* sub ora: pars radii, altitudo supra oram, pars ad medium 3.14 */
    hic_manens constans f32 LAMELLAE[V][III] = {
        { 0.965f, 0.010f, 0.0f }, { 0.82f, 0.055f, 0.10f },
        { 0.62f, 0.080f, 0.40f }, { 0.44f, 0.050f, 0.80f },
        { 0.30f, 0.0f, 1.0f }
    };
    IncolaCancellus c;
        IncolaRegio regio[IV];
                i32 o;
                i32 k;

    memset(regio, ZEPHYRUM, magnitudo(regio));
    c.columnae  = XXXVII;
    c.ordines   = LINEAE_PILEI - I;
    per (o = ZEPHYRUM; o < c.ordines; o++)
    {
        c.centra[o] = _v(0.0f, 2.90f, 0.0f);
        per (k = ZEPHYRUM; k < c.columnae; k++)
        {
            c.puncta[o][k] = _pilei_punctum(PILEUS[o][ZEPHYRUM],
                PILEUS[o][I], ((f32)k * 10.0f - 180.0f) * GRADUS);
        }
    }
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_PILEUS, &c, NIHIL);
    /* ora flava */
    c.ordines = IV;
    per (o = ZEPHYRUM; o < IV; o++)
    {
        f32 r = o == ZEPHYRUM ? 1.0f : o == I ? 1.014f : o == II
            ? 1.004f : 0.965f;
        f32 h = o == ZEPHYRUM ? 0.045f : o == I ? 0.018f : o == II
            ? -0.012f : 0.010f;

        c.centra[o] = _v(0.0f, 3.02f, 0.0f);
        per (k = ZEPHYRUM; k < c.columnae; k++)
        {
            c.puncta[o][k] = _pilei_punctum(r, h, ((f32)k * 10.0f
                - 180.0f) * GRADUS);
        }
    }
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_ORA, &c, NIHIL);
    c.ordines = V;
    per (o = ZEPHYRUM; o < V; o++)
    {
        c.centra[o] = _v(0.0f, 3.60f, 0.0f);
        per (k = ZEPHYRUM; k < c.columnae; k++)
        {
            f32 a = ((f32)k * 10.0f - 180.0f) * GRADUS;
            f32 m = LAMELLAE[o][II];

            c.puncta[o][k] = _pilei_punctum(LAMELLAE[o][ZEPHYRUM],
                LAMELLAE[o][I], a);
            c.puncta[o][k].y = c.puncta[o][k].y * (1.0f - m) + 3.14f
                * m;
        }
    }
    incola_fabrica_cancellum(f, HEROIS_PILLEUS, P_LAMELLAE, &c, NIHIL);
    per (k = ZEPHYRUM; k < VERRUCAE; k++)
    {
        _verrucam(f, k, &regio[k % IV]);
    }
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea STIRPS[IX] = {
        { 3.30f, 0.0f, 0.0f, 0.0f }, { 3.28f, 0.335f, 0.315f, 0.0f },
        { 3.10f, 0.375f, 0.350f, 0.01f }, { 2.92f, 0.420f, 0.390f,
            0.02f },
        { 2.76f, 0.465f, 0.425f, 0.02f }, { 2.63f, 0.490f, 0.440f,
            0.02f },
        { 2.53f, 0.455f, 0.405f, 0.01f }, { 2.43f, 0.370f, 0.330f,
            0.0f },
        { 2.30f, 0.30f, 0.28f, 0.0f }
    };
    IncolaRegio oculus[II];
            i32 k;

    memset(oculus, ZEPHYRUM, magnitudo(oculus));
    heros_lineas(f, HEROIS_CAPUT, P_STIRPS, 0.0f, STIRPS, IX, XX, 0.0f,
        NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s      = k ? -1.0f : 1.0f;
        s32 nodus  = (s32)(HEROIS_OCULUS_SINISTER + k);

        incola_fabrica_globum(f, nodus, P_IRIS, _v(s * 0.195f, 2.895f,
            0.368f), _v(0.104f, 0.0f, -s * 0.042f), _v(0.0f, 0.107f,
                -0.020f), _v(s * 0.012f, 0.004f, 0.030f), XII,
            &oculus[ZEPHYRUM]);
        incola_fabrica_globum(f, nodus, P_OCULUS, _v(s * 0.200f, 2.897f,
            0.386f), _v(0.070f, 0.0f, -s * 0.028f), _v(0.0f, 0.073f,
                -0.013f), _v(s * 0.014f, 0.004f, 0.034f), X,
            &oculus[I]);
    }
}


/* ==================================================
 * Corpus et vestes
 * ================================================== */

#define TORSI_LINEAE     V
#define LACINIAE_LINEAE  V
#define LORI_FLEXUS      VIII   /* punctum ubi lorum a corpore in
                                 * laciniam transit */

hic_manens constans HerosPlaga TORSUS[TORSI_LINEAE] = {
    { 2.52f, 0.330f, 0.300f, -0.01f, 42.0f, 318.0f },
    { 2.42f, 0.475f, 0.400f, -0.02f, 36.0f, 324.0f },
    { 2.22f, 0.575f, 0.480f, -0.02f, 33.0f, 327.0f },
    { 1.98f, 0.630f, 0.525f, -0.02f, 32.0f, 328.0f },
    { 1.74f, 0.680f, 0.560f, -0.02f, 33.0f, 327.0f }
};

/* infra lumbos: latus sinistrum; dextrum speculum eius. A tergo se
 * tangunt, ut pannus (heros_pannus.h) eas consuat */
hic_manens constans HerosPlaga LACINIA[LACINIAE_LINEAE] = {
    { 1.77f, 0.673f, 0.555f, -0.02f, 33.0f, 180.0f },
    { 1.60f, 0.712f, 0.580f, -0.03f, 33.5f, 180.0f },
    { 1.46f, 0.742f, 0.600f, -0.03f, 34.0f, 180.0f },
    { 1.33f, 0.767f, 0.618f, -0.03f, 35.0f, 180.0f },
    { 1.29f, 0.760f, 0.612f, -0.03f, 36.0f, 180.0f }
};

/* filum orae intra laciniam desinit: pannus_statua.h sectiones summam
 * et imam ex tota superficie sumit */
hic_manens constans HerosPlaga FILUM_LACINIAE[LACINIAE_LINEAE] = {
    { 1.74f, 0.680f, 0.560f, -0.02f, 33.0f, 180.0f },
    { 1.60f, 0.712f, 0.580f, -0.03f, 33.5f, 180.0f },
    { 1.46f, 0.742f, 0.600f, -0.03f, 34.0f, 180.0f },
    { 1.36f, 0.761f, 0.614f, -0.03f, 34.7f, 180.0f },
    { 1.31f, 0.763f, 0.615f, -0.03f, 35.5f, 180.0f }
};

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea LANA[VI] = {
        { 2.44f, 0.330f, 0.295f, 0.0f }, { 2.34f, 0.420f, 0.365f,
            0.01f },
        { 2.12f, 0.500f, 0.435f, 0.02f }, { 1.80f, 0.560f, 0.490f,
            0.03f },
        { 1.50f, 0.590f, 0.515f, 0.03f }, { 1.31f, 0.590f, 0.510f,
            0.02f }
    };
    hic_manens constans HerosLinea COLLUM[V] = {
        { 2.46f, 0.340f, 0.300f, 0.01f }, { 2.545f, 0.405f, 0.360f,
            0.01f },
        { 2.525f, 0.440f, 0.392f, 0.01f }, { 2.42f, 0.435f, 0.385f,
            0.01f },
        { 2.36f, 0.395f, 0.350f, 0.01f }
    };
    hic_manens constans HerosLinea ORA[IV] = {
        { 1.33f, 0.580f, 0.500f, 0.02f }, { 1.31f, 0.605f, 0.525f,
            0.02f },
        { 1.225f, 0.585f, 0.505f, 0.02f }, { 1.23f, 0.440f, 0.380f,
            0.01f }
    };
    hic_manens constans HerosLinea BRACAE[V] = {
        { 1.36f, 0.490f, 0.415f, 0.01f }, { 1.20f, 0.520f, 0.440f,
            0.01f },
        { 1.06f, 0.515f, 0.420f, 0.0f }, { 0.94f, 0.36f, 0.30f, 0.0f },
        { 0.91f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CINGULUM[IV] = {
        { 1.25f, 0.500f, 0.420f, 0.01f }, { 1.235f, 0.532f, 0.452f,
            0.01f },
        { 1.165f, 0.535f, 0.455f, 0.01f }, { 1.155f, 0.500f, 0.420f,
            0.01f }
    };
    i32 k;

    heros_lineas(f, HEROIS_CORPUS, P_LANA, 0.0f, LANA, VI, XX, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_COSTAE, 0.0f, COLLUM, V, XX, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_COSTAE, 0.0f, ORA, IV, XX, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_BRACAE, 0.0f, BRACAE, V, XVI, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_CINGULUM, 0.0f, CINGULUM, IV, XVI,
        0.0f, NIHIL);
    heros_capsam(f, HEROIS_CORPUS, P_METALLUM, 0.0f, 1.198f, 0.468f,
        0.075f, 0.036f, 0.014f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        heros_capsam(f, HEROIS_CORPUS, P_BRACAE, k ? -0.23f : 0.23f,
            1.198f, 0.422f, 0.020f, 0.048f, 0.022f);
    }
}

/* funes lanae: tori bini torti in fronte exstantes */
interior vacuum
_funes (
    IncolaFabrica* f)
{
    IncolaRegio regio;
            i32 c;
            i32 j;
            i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (c = ZEPHYRUM; c < V; c++)
    {
        f32 g = ((f32)c - 2.0f) * 15.0f * GRADUS;

        per (j = ZEPHYRUM; j < II; j++)
        {
            StereometriaVector via[XIII];
                           f32 radii[XIII];

            per (k = ZEPHYRUM; k < XIII; k++)
            {
                f32 u         = (f32)k / 12.0f;
                f32 y         = 2.32f - 0.99f * u;
                f32 radius_x  = 0.430f + 0.165f * (f32)sqrt((f64)u);
                f32 radius_z  = 0.375f + 0.145f * (f32)sqrt((f64)u);
                f32 s         = (k + j) % II ? 1.0f : -1.0f;
                f32 a         = g + s * 0.046f;

                via[k]    = _v(radius_x * (f32)sin((f64)a), y, 0.02f
                    + radius_z
                    * (f32)cos((f64)a) + 0.004f * s);
                radii[k]  = k == ZEPHYRUM || k == XII ? 0.0f : 0.026f;
            }
            heros_tubum(f, HEROIS_CORPUS, P_LANA_TORTA, via, radii,
                XIII, IV, &regio);
        }
    }
}

/* ora panni: filum consutum per angulos plagarum */
interior vacuum
_filum_orae (
                IncolaFabrica* f,
                          s32  articulus,
          constans HerosPlaga* p,
                          i32  numerus,
                          f32  s)
{
    StereometriaVector via[VIII];
                   f32 radii[VIII];
                   i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f64 a = (f64)(p[k].ab * GRADUS);

        radii[k]  = 0.020f;
        via[k]    = _v(s * (p[k].rx - 0.01f) * (f32)sin(a), p[k].y,
            p[k].z + (p[k].radius_z - 0.01f) * (f32)cos(a));
    }
    heros_tubum(f, articulus, P_FILUM, via, radii, numerus, V, NIHIL);
}

interior vacuum
_tunicam (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga COLLARE[IV] = {
        { 2.42f, 0.470f, 0.405f, -0.02f, 36.0f, 324.0f },
        { 2.50f, 0.500f, 0.440f, -0.02f, 38.0f, 322.0f },
        { 2.60f, 0.540f, 0.475f, -0.03f, 41.0f, 319.0f },
        { 2.66f, 0.545f, 0.480f, -0.03f, 43.0f, 317.0f }
    };
    i32 j;

    heros_pannum(f, HEROIS_CORPUS, P_TUNICA, P_TUNICA_INTUS, TORSUS,
        TORSI_LINEAE, XXIV, 0.035f, FALSUM);
    heros_pannum(f, HEROIS_CORPUS, P_COLLARE, P_COLLARE, COLLARE, IV,
        XVIII, 0.045f, FALSUM);
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 s          = j ? -1.0f : 1.0f;
        s32 articulus  = (s32)(j ? HEROIS_LACINIA_DEXTRA
            : HEROIS_LACINIA_SINISTRA);

        heros_pannum(f, articulus, P_TUNICA, P_TUNICA_INTUS, LACINIA,
            LACINIAE_LINEAE, XII, 0.035f, j != ZEPHYRUM);
        _filum_orae(f, HEROIS_CORPUS, TORSUS + I, TORSI_LINEAE - I, s);
        _filum_orae(f, articulus, FILUM_LACINIAE, LACINIAE_LINEAE, s);
        _filum_orae(f, HEROIS_CORPUS, COLLARE, IV, s);
    }
}

/* superficies vestium ad altitudinem @y: radii tunicae supra, laciniae
 * infra */
interior StereometriaVector
_in_veste (
    f32 x,
    f32 y,
    f32 s)
{
    f32 u  = (2.45f - y) / 1.16f;
    f32 radius_x = 0.480f + 0.285f * (f32)sqrt((f64)(u
        < 0.0f ? 0.0f : u))
        + 0.020f;
    f32 radius_z = 0.405f + 0.215f * (f32)sqrt((f64)(u
        < 0.0f ? 0.0f : u))
        + 0.020f;
    f32 m  = 1.0f - (x / radius_x) * (x / radius_x);

    redde _v(x, y, s * radius_z * (f32)sqrt((f64)(m < 0.0f ? 0.0f : m))
        - 0.02f);
}

/* lorum: taenia plana ab umero dextro per pectus et per tergum ad peram
 * sinistram; pars ima in lacinia iacet et cum ea movetur */
interior vacuum
_lorum (
    IncolaFabrica* f)
{
    IncolaAnulus a[LORI_PUNCTA];
             i32 j;
             i32 k;

    per (j = ZEPHYRUM; j < II; j++)
    {
        StereometriaVector via[LORI_PUNCTA];
                       f32 s = j ? -1.0f : 1.0f;

        per (k = ZEPHYRUM; k < LORI_PUNCTA; k++)
        {
            f32 u = (f32)k / (f32)(LORI_PUNCTA - I);

            via[k] = _in_veste(-0.395f + 1.125f * u, 2.475f - 1.10f * u,
                s);
            si (k == ZEPHYRUM)
            {
                via[k] = _v(-0.385f, 2.525f, 0.0f);
            }
            alioquin si (k + I == LORI_PUNCTA)
            {
                via[k] = _v(0.775f, 1.345f, s * 0.20f);
            }
        }
        per (k = ZEPHYRUM; k < LORI_PUNCTA; k++)
        {
            StereometriaVector t = stereometria_normalizare(
                stereometria_subtrahere(via[k + I < LORI_PUNCTA ? k + I
                    : k], via[k ? k - I : k]));
            StereometriaVector n = stereometria_normalizare(
                k == ZEPHYRUM ? _v(-0.4f, 1.0f, 0.0f) : _v(
                    via[k].x * 0.62f, 0.12f, via[k].z));
            StereometriaVector w = stereometria_normalizare(
                stereometria_crux(t, n));

            n             = stereometria_crux(w, t);
            a[k].centrum  = via[k];
            a[k].u        = stereometria_scalare(w, 0.050f);
            a[k].v        = stereometria_scalare(n, 0.018f);
            a[k].dentes   = 0.0f;
            si (j == ZEPHYRUM && k == II)
            {
                /* fibula prope umerum */
                incola_fabrica_capsam(f, HEROIS_CORPUS, P_METALLUM,
                    P_METALLUM, via[k], stereometria_scalare(w, 0.068f),
                    stereometria_scalare(t, 0.052f),
                    stereometria_scalare(n, 0.022f));
                incola_fabrica_capsam(f, HEROIS_CORPUS, P_LORUM,
                    P_LORUM, via[k], stereometria_scalare(w, 0.042f),
                    stereometria_scalare(t, 0.028f),
                    stereometria_scalare(n, 0.028f));
            }
        }
        incola_fabrica_anulos(f, HEROIS_CORPUS, P_LORUM, a, LORI_FLEXUS
            + I, VI, -180.0f, 180.0f, NIHIL);
        incola_fabrica_anulos(f, HEROIS_LACINIA_SINISTRA, P_LORUM, a
            + LORI_FLEXUS, LORI_PUNCTA - LORI_FLEXUS, VI, -180.0f,
            180.0f, NIHIL);
    }
}

/* pera ad coxam sinistram: arca, operculum, fibula */
interior vacuum
_peram (
    IncolaFabrica* f)
{
    StereometriaVector o = _v(0.885f, 1.115f, 0.02f);
    StereometriaVector u = _v(0.0f, 0.0f, -1.0f);
    StereometriaVector v = stereometria_normalizare(_v(-0.13f, 1.0f,
        0.0f));
    StereometriaVector w = stereometria_crux(u, v);
                   i32 k;

    incola_fabrica_capsam(f, HEROIS_PERA, P_PERA, P_PERA, o,
        stereometria_scalare(u, 0.300f), stereometria_scalare(v,
            0.205f), stereometria_scalare(w, 0.105f));
    /* operculum: tectum et frons superior */
    incola_fabrica_capsam(f, HEROIS_PERA, P_PERA, P_PERA,
        stereometria_addere(o, stereometria_addere(stereometria_scalare(
            v, 0.105f), stereometria_scalare(w, 0.014f))),
        stereometria_scalare(u, 0.318f), stereometria_scalare(v,
            0.120f), stereometria_scalare(w, 0.116f));
    incola_fabrica_capsam(f, HEROIS_PERA, P_METALLUM, P_METALLUM,
        stereometria_addere(o, stereometria_addere(stereometria_scalare(
            v, 0.0f), stereometria_scalare(w, 0.134f))),
        stereometria_scalare(u, 0.036f), stereometria_scalare(v,
            0.062f), stereometria_scalare(w, 0.012f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        heros_capsam(f, HEROIS_PERA, P_LORUM, 0.825f, 1.31f, 0.02f + s
            * 0.24f, 0.022f, 0.075f, 0.046f);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
              i32  quid,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea MANICA[VI] = {
        { 2.49f, 0.0f, 0.0f, 0.0f }, { 2.46f, 0.110f, 0.130f, 0.0f },
        { 2.34f, 0.190f, 0.205f, 0.0f }, { 2.12f, 0.205f, 0.215f,
            0.0f },
        { 1.88f, 0.210f, 0.215f, 0.0f }, { 1.74f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea INFERIOR[VII] = {
        { 2.06f, 0.0f, 0.0f, 0.0f }, { 2.01f, 0.150f, 0.155f, 0.0f },
        { 1.88f, 0.214f, 0.220f, 0.0f }, { 1.75f, 0.232f, 0.238f,
            0.0f },
        { 1.65f, 0.212f, 0.218f, 0.0f }, { 1.585f, 0.140f, 0.146f,
            0.0f },
        { 1.60f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea ORA[III] = {
        { 1.60f, 0.110f, 0.116f, 0.0f }, { 1.565f, 0.128f, 0.134f,
            0.0f },
        { 1.535f, 0.090f, 0.096f, 0.0f }
    };
    /* manus digitis coniunctis */
    hic_manens constans HerosLinea PALMA[VII] = {
        { 1.62f, 0.0f, 0.0f, 0.0f }, { 1.58f, 0.066f, 0.070f, 0.0f },
        { 1.52f, 0.072f, 0.082f, 0.0f }, { 1.45f, 0.090f, 0.112f,
            0.01f },
        { 1.37f, 0.090f, 0.112f, 0.015f }, { 1.31f, 0.066f, 0.082f,
            0.015f },
        { 1.285f, 0.0f, 0.0f, 0.015f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 x         = s * 0.455f;
    f32 h         = s * 0.43f;
    StereometriaVector via[IV];
                   f32 radii[IV];

    si (quid & HEROS_MANICAE)
    {
        heros_lineas(f, superior, P_TUNICA, x, MANICA, VI, XIV, 0.0f,
            &regiones[ZEPHYRUM]);
        heros_lineas(f, superior + I, P_TUNICA, x, INFERIOR, VII, XVI,
            0.035f, &regiones[I]);
        heros_lineas(f, superior + I, P_COLLARE, h, ORA, III, XIV, 0.0f,
            &regiones[II]);
    }
    si (quid & HEROS_MANUS)
    {
        si (quid == HEROS_MANUS)
        {
            heros_cubitum(f, superior + I, P_CUTIS, latus);
        }
        heros_lineas(f, manus, P_CUTIS, h, PALMA, VII, X, 0.0f,
            &regiones[III]);
        via[ZEPHYRUM]    = _v(h - s * 0.030f, 1.50f, 0.060f);
        via[I]           = _v(h - s * 0.045f, 1.44f, 0.130f);
        via[II]          = _v(h - s * 0.045f, 1.385f, 0.150f);
        via[III]         = _v(h - s * 0.040f, 1.350f, 0.145f);
        radii[ZEPHYRUM]  = 0.036f;
        radii[I]         = 0.036f;
        radii[II]        = 0.030f;
        radii[III]       = 0.0f;
        heros_tubum(f, manus, P_CUTIS, via, radii, IV, VI,
            &regiones[IV]);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea BRACA[VI] = {
        { 1.34f, 0.0f, 0.0f, 0.0f }, { 1.27f, 0.170f, 0.30f, 0.0f },
        { 1.10f, 0.235f, 0.385f, 0.0f }, { 0.93f, 0.262f, 0.372f,
            0.0f },
        { 0.86f, 0.262f, 0.360f, 0.0f }, { 0.84f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea LIMBUS[V] = {
        { 0.895f, 0.255f, 0.350f, 0.0f }, { 0.888f, 0.284f, 0.386f,
            0.0f },
        { 0.782f, 0.282f, 0.382f, 0.0f }, { 0.772f, 0.245f, 0.340f,
            0.0f },
        { 0.84f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea FEMUR[V] = {
        { 1.00f, 0.0f, 0.0f, 0.0f }, { 0.96f, 0.115f, 0.120f, 0.0f },
        { 0.80f, 0.108f, 0.112f, 0.0f }, { 0.68f, 0.100f, 0.104f,
            0.0f },
        { 0.62f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VII] = {
        { 0.79f, 0.0f, 0.0f, 0.0f }, { 0.76f, 0.082f, 0.086f, 0.0f },
        { 0.70f, 0.104f, 0.110f, 0.004f }, { 0.60f, 0.096f, 0.102f,
            0.002f },
        { 0.36f, 0.086f, 0.090f, 0.0f }, { 0.18f, 0.080f, 0.086f,
            0.0f },
        { 0.11f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PES[VI] = {
        { 0.24f, 0.0f, 0.0f, 0.0f }, { 0.21f, 0.078f, 0.086f, 0.0f },
        { 0.13f, 0.088f, 0.125f, 0.03f }, { 0.07f, 0.108f, 0.205f,
            0.09f },
        { 0.0f, 0.106f, 0.205f, 0.095f }, { 0.0f, 0.0f, 0.0f, 0.095f }
    };
    s32 femur  = (s32)(HEROIS_CRUS_SINISTRUM + latus);
    s32 pes    = (s32)(HEROIS_PES_SINISTER + latus);
    f32 s      = latus ? -1.0f : 1.0f;

    heros_lineas(f, femur, P_BRACAE, s * 0.262f, BRACA, VI, XIV, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, femur, P_LIMBUS, s * 0.262f, LIMBUS, V, XIV, 0.0f,
        &regiones[I]);
    heros_lineas(f, femur, P_CUTIS, s * 0.235f, FEMUR, V, X, 0.0f,
        &regiones[II]);
    heros_lineas(f, (s32)(HEROIS_TIBIA_SINISTRA + latus), P_CUTIS, s
        * 0.235f, TIBIA, VII, X, 0.0f, &regiones[III]);
    heros_lineas(f, pes, P_CUTIS, s * 0.238f, PES, VI, XII, 0.0f,
        &regiones[IV]);
}


/* ==================================================
 * Exposita
 * ================================================== */

Statua*
heros_fungus (
    Piscina* piscina)
{
    IncolaFabrica* f = incola_fabrica_creare(piscina, _pingere, NIHIL);
      IncolaRegio  regiones[X];
           Statua* statua;
    HerosMensurae  m;
              i32  k;

    si (!f)
    {
        redde NIHIL;
    }
    heros_mensurae(&m);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        (vacuum)incola_fabrica_articulus(f, heros_articuli_titulus(k),
            heros_articuli_parens(k), heros_articuli_locus(k),
            stereometria_quaternio_identitas());
    }
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _caput(f);
    _pileum(f);
    _truncum(f);
    _funes(f);
    _tunicam(f);
    _lorum(f);
    _peram(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(f, k, HEROS_MANICAE | HEROS_MANUS,
            regiones);
        _crus(f, k, regiones + V);
    }
    statua = incola_fabrica_finire(f, m.scala);
    si (statua)
    {
        /* baculum et scintilla formam non habent, sed ut ceteris latent */
        statua->nodi[HEROIS_BACULUM].scala    = _v(0.0f, 0.0f, 0.0f);
        statua->nodi[HEROIS_SCINTILLA].scala  = _v(0.0f, 0.0f, 0.0f);
    }
    redde statua;
}


/* ==================================================
 * Partes
 * ================================================== */

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VIII];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, HEROS_MANICAE | HEROS_MANUS,
        regiones);
    _bracchium(f, I, HEROS_MANICAE | HEROS_MANUS,
        regiones);
}

interior vacuum
_pars_manicarum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VIII];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, HEROS_MANICAE, regiones);
    _bracchium(f, I, HEROS_MANICAE, regiones);
}

interior vacuum
_pars_manuum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VIII];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, HEROS_MANUS, regiones);
    _bracchium(f, I, HEROS_MANUS, regiones);
}

interior vacuum
_pars_crurum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VIII];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _crus(f, ZEPHYRUM, regiones);
    _crus(f, I, regiones);
}

interior vacuum
_pars_perae (
    IncolaFabrica* f)
{
    _lorum(f);
    _peram(f);
}

interior vacuum
_pars_vestis (
    IncolaFabrica* f)
{
    _funes(f);
    _tunicam(f);
}

hic_manens constans HerosPars PARTES[] = {
    { "caput", _caput, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pilleus", _pileum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "tunica", _tunicam, HEROIS_FUNGI_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "vestis", _pars_vestis, HEROIS_FUNGI_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "pera", _pars_perae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "fungus", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_fungi_genus (vacuum)
{
    redde &GENUS;
}
