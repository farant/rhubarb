/* heros_suricata.c - vide heros_suricata.h
 *
 * Forma ex tabula Francisci (frons, obliquus, latus, tergum), colores
 * ex pictura eius: aurantius et niger. Omnes partes in corpore COMMUNI
 * scribuntur (heros_articuli_locus). */

#include "heros_suricata.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS           (STEREOMETRIA_PI / 180.0f)
#define ULTRA            20.0f
#define OCULUS_X         0.175f
#define OCULUS_Y         3.050f
#define VIRGA_INTERVALLUM  0.135f
#define CAUDAE_NODI      XV
#define COLLARIS_GRADUS  VII      /* a fronte ad tergum */

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_NASUS, P_OCULUS, P_AURIS,
    P_AURIS_INTUS, P_VIBRISSA, P_PILUS, P_UNGUIS, P_CAUDA,
    P_TUNICA, P_INTUS, P_COLLARE, P_CUCULLUS, P_LIMBUS,
    P_FUNICULUS, P_AES, P_FORAMEN, P_BRACAE, P_CINGULUM, P_ORA,
    P_TUBUS, P_LIGNUM, P_VITRUM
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

interior vacuum
_aurantium (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 238.0f, 112.0f, 26.0f, lux);
}

interior vacuum
_nigrum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 30.0f, 26.0f, 28.0f, lux);
}

interior vacuum
_fulvum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 206.0f, 152.0f, 84.0f, lux);
}

interior vacuum
_pallidum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 238.0f, 228.0f, 208.0f, 1.0f + (lux - 1.0f)
        * 0.6f);
}

/* orbes nigri circa oculos, facies pallida, vertex et occiput fulva */
interior vacuum
_faciem_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    StereometriaVector q       = t->locus;
                   f32 tremor  = ((f32)heros_sors(t->x, t->y / III,
                       XVII) / 255.0f - 0.5f) * 0.05f;
                   f32 lux = heros_pili(t->x, t->y, V);
                   f32 a   = _modulus(q.x);
                   /* orbis foras et deorsum inclinatus */
                   f32 dx  = a - OCULUS_X - 0.012f;
                   f32 dy  = q.y - OCULUS_Y + dx * 0.35f;
                   f32 os  = 2.852f + a * a * 1.7f;

    si (genus == P_ROSTRUM && q.z > 0.30f)
    {
        /* os subridens; stria a naso ad os */
        si (   _modulus(q.y - os) < 0.012f || (a < 0.012f && q.y > os
            && q.y < 2.93f && q.z > 0.50f))
        {
            heros_tingere(rgb, 62.0f, 42.0f, 36.0f, 1.0f);
            redde;
        }
    }
    si (   q.z > 0.05f && dx * dx / 0.0210f + dy * dy / 0.0180f < 1.0f
        + tremor * 3.0f)
    {
        _nigrum(rgb, lux);
        redde;
    }
    si (   q.y > 3.215f + tremor - (0.10f - a) * 0.30f || q.z < -0.04f
        + tremor)
    {
        _fulvum(rgb, q.y < 2.80f ? lux * 0.90f : lux);
        redde;
    }
    _pallidum(rgb, q.y < 2.80f ? lux * 0.92f : lux);
}

/* virgae nigrae circa corpus, ut penicillo ductae */
interior vacuum
_tunicam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 a = (f32)atan2((f64)t->locus.x, (f64)t->locus.z);
    f32 y = t->locus.y + 0.012f * (f32)sin((f64)(a * 4.0f
        + t->locus.y * 9.0f));
    f32 s    = y / VIRGA_INTERVALLUM;
    f32 lux  = heros_granum(t->x, t->y, XI)
        * (heros_sors(t->x / III, t->y, XIII) < LX ? 0.90f : 1.03f);

    s -= (f32)floor((f64)s);
    si (s < 0.40f)
    {
        _nigrum(rgb, lux);
        redde;
    }
    _aurantium(rgb, lux);
}

/* linteum nigrum caeruleo tractum; suturae aureae */
interior vacuum
_bracas_pingere (
                         b32  cum_suturis,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 x       = _modulus(t->locus.x);
    f32 y       = t->locus.y;
    i32 k       = heros_sors(t->x, t->y / VII, XXIII);
    b32 sutura  = FALSUM;

    si (cum_suturis && y > 1.18f && y < 1.72f)
    {
        si (t->locus.z > 0.0f)
        {
            /* os sinus obliquum; clausura */
            f32 o = 1.72f - (x - 0.17f) * 1.25f;

            sutura = (x > 0.17f && x < 0.40f && y > 1.43f && _modulus(y - o)
                < 0.022f) || (x > 0.040f && x < 0.064f && y > 1.27f);
        }
        alioquin si (t->locus.z < -0.15f && y > 1.26f && y < 1.60f && x > 0.115f && x < 0.325f)
        {
            /* sinus posteriores */
            sutura = x < 0.138f || x > 0.302f || y > 1.577f || y
                < 1.283f;
        }
    }
    si (sutura)
    {
        heros_tingere(rgb, 206.0f, 138.0f, 44.0f, 1.0f);
        redde;
    }
    si (k < XXVI)
    {
        heros_tingere(rgb, 50.0f, 53.0f, 68.0f, 1.0f);
        redde;
    }
    heros_tingere(rgb, 32.0f, 31.0f, 37.0f, heros_granum(t->x, t->y,
        XXIX) * (k < C ? 1.18f : 1.0f));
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
        casus P_CALVA:
        casus P_ROSTRUM:
            _faciem_pingere(genus, t, rgb);
            redde;
        casus P_NASUS:
            heros_tingere(rgb, 30.0f, 25.0f, 26.0f, y < t->altitudo
                / III && x < I && x > -III ? 2.6f : 1.0f);
            redde;
        casus P_OCULUS:
        {
            s32 h = y - t->altitudo / II;

            /* nitor, pupilla, iris succinea */
            si ((x == -I || x == ZEPHYRUM) && h == -II)
            {
                heros_tingere(rgb, 252.0f, 248.0f, 240.0f, 1.0f);
                redde;
            }
            si (x >= -II && x <= I && h >= -II && h <= I)
            {
                heros_tingere(rgb, 14.0f, 9.0f, 8.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 150.0f, 74.0f, 24.0f, 1.0f);
            redde;
        }
        casus P_AURIS:
            _nigrum(rgb, pili * 1.25f);
            redde;
        casus P_AURIS_INTUS:
            heros_tingere(rgb, 66.0f, 56.0f, 54.0f, pili);
            redde;
        casus P_VIBRISSA:
            heros_tingere(rgb, 24.0f, 20.0f, 20.0f, 1.0f);
            redde;
        casus P_PILUS:
            /* digiti obscuri */
            si (   t->locus.y > 0.5f && t->locus.y < 1.43f + 0.05f
                * (pili - 1.0f))
            {
                heros_tingere(rgb, 70.0f, 56.0f, 48.0f, pili);
                redde;
            }
            heros_tingere(rgb, 218.0f, 192.0f, 150.0f, pili);
            redde;
        casus P_UNGUIS:
            heros_tingere(rgb, 26.0f, 22.0f, 24.0f, lux);
            redde;
        casus P_CAUDA:
            si (   t->locus.y < 0.56f + 0.10f * (f32)heros_sors(x, V,
                LXI) / 255.0f)
            {
                _nigrum(rgb, pili);
                redde;
            }
            _fulvum(rgb, (0.55f + 0.45f * pili) * (heros_sors(x / II, y / V,
                LXVII) < XC ? 0.72f : 0.94f));
            redde;
        casus P_TUNICA:
            _tunicam_pingere(t, rgb);
            redde;
        casus P_INTUS:
            heros_tingere(rgb, 62.0f, 30.0f, 16.0f, lux);
            redde;
        casus P_COLLARE:
        {
            s32 o = t->altitudo - y;

            /* lineae tres iuxta oram */
            si (o == III || o == V || o == VII)
            {
                _nigrum(rgb, lux);
                redde;
            }
            _aurantium(rgb, lux * 1.04f);
            redde;
        }
        casus P_CUCULLUS:
        {
            f32 s = (t->locus.y - 1.1f * t->locus.x * t->locus.x
                - 2.385f) / 0.064f;

            si (   t->locus.z < -0.25f && s >= 0.0f && s < 3.0f && s
                - (f32)floor((f64)s) < 0.5f)
            {
                _nigrum(rgb, lux);
                redde;
            }
            /* sutura media */
            _aurantium(rgb, x == ZEPHYRUM && t->locus.z < -0.3f ? 0.80f
                : lux);
            redde;
        }
        casus P_LIMBUS:
            _aurantium(rgb, lux * 0.90f);
            redde;
        casus P_FUNICULUS:
            heros_tingere(rgb, 22.0f, 20.0f, 22.0f, lux);
            redde;
        casus P_AES:
            heros_tingere(rgb, 222.0f, 160.0f, 52.0f, y < t->altitudo
                / III ? 1.14f : 0.92f);
            redde;
        casus P_FORAMEN:
            heros_tingere(rgb, 58.0f, 36.0f, 14.0f, 1.0f);
            redde;
        casus P_BRACAE:
        casus P_TUBUS:
            _bracas_pingere(genus == P_BRACAE, t, rgb);
            redde;
        casus P_LIGNUM:
            heros_tingere(rgb, 204.0f, 128.0f, 48.0f, lux * (heros_sors(x,
                y / IX, LXXI) < LXX ? 0.80f : 1.0f));
            redde;
        casus P_VITRUM:
            heros_tingere(rgb, 120.0f, 176.0f, 196.0f, x > I ? 1.35f : 0.85f);
            redde;
        casus P_CINGULUM:
            heros_tingere(rgb, 40.0f, 40.0f, 48.0f, lux);
            redde;
        ordinarius:   /* P_ORA */
            si ((y == I || y == t->altitudo - II) && (i32)(x + 4096)
                % III != ZEPHYRUM)
            {
                heros_tingere(rgb, 206.0f, 138.0f, 44.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 46.0f, 45.0f, 53.0f, lux);
            redde;
    }
}


/* ==================================================
 * Caput
 * ================================================== */

interior vacuum
_rostrum (
    IncolaFabrica* f)
{
    hic_manens constans f32 ROSTRUM[VI][IV] = {
        /* z, rx, ry, y */
        { 0.20f, 0.300f, 0.210f, 2.890f }, { 0.37f, 0.190f, 0.145f,
            2.895f },
        { 0.46f, 0.130f, 0.108f, 2.905f }, { 0.53f, 0.090f, 0.078f,
            2.915f },
        { 0.575f, 0.055f, 0.048f, 2.920f }, { 0.59f, 0.0f, 0.0f,
            2.920f }
    };
    /* genarum ternae, supercilii una: a radice per medium ad cuspidem */
    hic_manens constans f32 VIBRISSAE[IV][III][III] = {
        { { 0.10f, 2.900f, 0.47f }, { 0.32f, 2.930f, 0.49f },
            { 0.53f, 2.910f, 0.42f } },
        { { 0.10f, 2.880f, 0.47f }, { 0.33f, 2.860f, 0.49f },
            { 0.55f, 2.800f, 0.42f } },
        { { 0.10f, 2.860f, 0.46f }, { 0.30f, 2.800f, 0.47f },
            { 0.48f, 2.700f, 0.41f } },
        { { 0.14f, 3.210f, 0.34f }, { 0.18f, 3.310f, 0.38f },
            { 0.24f, 3.420f, 0.40f } }
    };
    IncolaAnulus a[VI];
             i32 k;
             i32 j;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        a[k].centrum  = _v(0.0f, ROSTRUM[k][III], ROSTRUM[k][ZEPHYRUM]);
        a[k].u        = _v(ROSTRUM[k][I], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, ROSTRUM[k][II], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_ROSTRUM, a, VI, XIV,
        -180.0f, 180.0f, NIHIL);
    heros_globum(f, HEROIS_CAPUT, P_NASUS, 0.0f, 2.952f, 0.572f, 0.058f,
        0.044f, 0.042f, X, NIHIL);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector via[III];
                       f32 radii[III];
                       f32 s = k % II ? -1.0f : 1.0f;

        per (j = ZEPHYRUM; j < III; j++)
        {
            constans f32* p = VIBRISSAE[k / II][j];

            via[j]    = _v(s * p[ZEPHYRUM], p[I], p[II]);
            radii[j]  = j == II ? 0.0f : 0.006f;
        }
        heros_tubum(f, HEROIS_CAPUT, P_VIBRISSA, via, radii, III, III,
            NIHIL);
    }
}

/* auris rotunda, villosa, ad latus capitis adpressa */
interior vacuum
_aurem (
    IncolaFabrica* f,
              f32  s)
{
    /* altitudo a medio, pars latitudinis */
    hic_manens constans f32 AURIS[VII][II] = {
        { 0.175f, 0.0f }, { 0.150f, 0.52f }, { 0.080f, 0.90f },
        { 0.0f, 1.0f }, { -0.080f, 0.88f }, { -0.145f, 0.50f },
        { -0.175f, 0.0f }
    };
    s32 articulus = (s32)(s > 0.0f ? HEROIS_AURIS_SINISTRA
        : HEROIS_AURIS_DEXTRA);
    IncolaAnulus a[VII];
             i32 k;

    incola_fabrica_cardinem_ponere(f, articulus, _v(s * 0.370f, 3.040f,
        -0.05f));
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 r = AURIS[k][I];

        /* supra foras, infra ad genam */
        a[k].centrum = _v(s * (0.440f + AURIS[k][ZEPHYRUM] * 0.12f),
            3.030f + AURIS[k][ZEPHYRUM], -0.06f);
        a[k].u       = _v(0.110f * r, 0.0f, 0.0f);
        a[k].v       = _v(0.0f, 0.0f, 0.085f * r);
        a[k].dentes  = r > 0.0f ? 0.10f : 0.0f;
    }
    incola_fabrica_anulos(f, articulus, P_AURIS, a, VII, XII, -180.0f,
        180.0f, NIHIL);
    heros_globum(f, articulus, P_AURIS_INTUS, s * 0.452f, 3.020f, 0.005f,
        0.056f, 0.098f, 0.032f, VIII, NIHIL);
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea CALVA[XI] = {
        { 3.405f, 0.0f, 0.0f, -0.02f }, { 3.380f, 0.175f, 0.165f,
            -0.02f },
        { 3.300f, 0.310f, 0.300f, -0.01f }, { 3.190f, 0.390f, 0.375f,
            0.0f },
        { 3.060f, 0.420f, 0.405f, 0.0f }, { 2.940f, 0.405f, 0.395f,
            0.01f },
        { 2.830f, 0.350f, 0.350f, 0.02f }, { 2.740f, 0.275f, 0.285f,
            0.01f },
        { 2.650f, 0.215f, 0.220f, 0.0f }, { 2.450f, 0.200f, 0.200f,
            0.0f },
        { 2.400f, 0.0f, 0.0f, 0.0f }
    };
    IncolaRegio oculus;
            i32 k;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    heros_lineas(f, HEROIS_CAPUT, P_CALVA, 0.0f, CALVA, XI, XXII, 0.018f,
        NIHIL);
    _rostrum(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
                       s32 nodus = (s32)(HEROIS_OCULUS_SINISTER + k);
        StereometriaVector o = _v(s * OCULUS_X, OCULUS_Y, 0.366f);

        incola_fabrica_cardinem_ponere(f, nodus, o);
        incola_fabrica_globum(f, nodus, P_OCULUS, o, _v(0.060f, 0.0f, -s
            * 0.026f), _v(0.0f, 0.064f, 0.0f), _v(s * 0.018f, 0.0f,
                0.040f), XII, &oculus);
        _aurem(f, s);
    }
}


/* ==================================================
 * Tunica, collare, sibilus
 * ================================================== */

/* supra cingulum tumet */
interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea TORSUS[IX] = {
        { 2.560f, 0.215f, 0.210f, 0.0f }, { 2.490f, 0.300f, 0.255f,
            0.0f },
        { 2.380f, 0.365f, 0.290f, 0.0f }, { 2.180f, 0.375f, 0.310f,
            0.0f },
        { 1.980f, 0.380f, 0.322f, 0.0f }, { 1.850f, 0.390f, 0.335f,
            0.0f },
        { 1.775f, 0.375f, 0.325f, 0.0f }, { 1.735f, 0.320f, 0.280f,
            0.0f },
        { 1.735f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea COLLUM[IV] = {
        { 2.720f, 0.205f, 0.205f, 0.0f }, { 2.725f, 0.238f, 0.238f,
            0.0f },
        { 2.600f, 0.242f, 0.240f, 0.0f }, { 2.480f, 0.270f, 0.245f,
            0.0f }
    };

    heros_lineas(f, HEROIS_CORPUS, P_TUNICA, 0.0f, TORSUS, IX, XX, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_TUNICA, 0.0f, COLLUM, IV, XVI, 0.0f,
        NIHIL);
}

/* collare nauticum: a V frontis per umeros; cucullus a tergo pendet */
interior vacuum
_collare (
    IncolaFabrica* f)
{
    /* latus sinistrum, a fronte ad tergum: ora collo proxima, media,
     * extrema */
    hic_manens constans f32 ORAE[III][COLLARIS_GRADUS][III] = {
        { { 0.0f, 2.390f, 0.330f }, { 0.125f, 2.540f, 0.262f },
            { 0.215f, 2.620f, 0.150f }, { 0.255f, 2.650f, 0.0f },
            { 0.225f, 2.650f, -0.130f }, { 0.130f, 2.640f, -0.225f },
            { 0.0f, 2.640f, -0.255f } },
        { { 0.0f, 2.345f, 0.350f }, { 0.165f, 2.465f, 0.325f },
            { 0.320f, 2.550f, 0.200f }, { 0.385f, 2.575f, 0.0f },
            { 0.345f, 2.560f, -0.180f }, { 0.200f, 2.530f, -0.300f },
            { 0.0f, 2.520f, -0.335f } },
        { { 0.0f, 2.300f, 0.362f }, { 0.215f, 2.375f, 0.358f },
            { 0.435f, 2.450f, 0.225f }, { 0.520f, 2.470f, 0.0f },
            { 0.465f, 2.440f, -0.235f }, { 0.265f, 2.390f, -0.370f },
            { 0.0f, 2.380f, -0.400f } }
    };
    hic_manens constans HerosLinea CUCULLUS[VII] = {
        { 2.700f, 0.200f, 0.085f, -0.225f }, { 2.650f, 0.285f, 0.170f,
            -0.245f },
        { 2.540f, 0.345f, 0.225f, -0.265f }, { 2.410f, 0.350f, 0.240f,
            -0.275f },
        { 2.280f, 0.280f, 0.210f, -0.275f }, { 2.180f, 0.160f, 0.140f,
            -0.275f },
        { 2.140f, 0.0f, 0.0f, -0.275f }
    };
    /* ora cuculli tumida circa cervicem */
    hic_manens constans f32 TORUS[V][III] = {
        { 0.0f, 2.715f, -0.290f }, { 0.155f, 2.715f, -0.250f },
        { 0.262f, 2.690f, -0.130f }, { 0.292f, 2.640f, 0.010f },
        { 0.255f, 2.585f, 0.130f }
    };
       IncolaCancellus c;
    StereometriaVector via[IX];
                   f32 radii[IX];
                   i32 o;
                   i32 k;
                   i32 l;

    /* facies, deinde tergum eius */
    per (l = ZEPHYRUM; l < II; l++)
    {
        c.ordines   = III;
        c.columnae  = II * COLLARIS_GRADUS - I;
        per (o = ZEPHYRUM; o < III; o++)
        {
            c.centra[o] = _v(0.0f, l ? ULTRA : 2.10f, 0.0f);
            per (k = ZEPHYRUM; k < c.columnae; k++)
            {
                s32 g = (s32)k - ((s32)COLLARIS_GRADUS - I);
                f32 s = g < ZEPHYRUM ? -1.0f : 1.0f;
                constans f32* p = ORAE[o][COLLARIS_GRADUS - I
                    - (i32)(g < ZEPHYRUM ? -g : g)];

                /* columnae a fronte dextra per tergum ad frontem */
                c.puncta[o][k] = _v(s * p[ZEPHYRUM], p[I] - (l ? 0.022f
                    : 0.0f), p[II]);
            }
        }
        incola_fabrica_cancellum(f, HEROIS_CORPUS, l ? P_INTUS
            : P_COLLARE, &c, NIHIL);
    }
    heros_lineas(f, HEROIS_CORPUS, P_CUCULLUS, 0.0f, CUCULLUS, VII, XVIII,
        0.0f, NIHIL);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        s32 g = (s32)k - (s32)IV;
        constans f32* p = TORUS[g < ZEPHYRUM ? -g : g];

        via[k]    = _v((g < ZEPHYRUM ? -1.0f : 1.0f) * p[ZEPHYRUM], p[I],
            p[II]);
        radii[k]  = k == ZEPHYRUM || k == VIII ? 0.0f : 0.046f;
    }
    heros_tubum(f, HEROIS_CORPUS, P_LIMBUS, via, radii, IX, VIII, NIHIL);
}

/* funiculus circa collum, sibilus aeneus in pectore; totus a collo
 * pendet */
interior vacuum
_sibilum (
    IncolaFabrica* f)
{
    hic_manens constans f32 FUNICULUS[VI][III] = {
        { 0.225f, 2.690f, -0.090f }, { 0.262f, 2.670f, 0.060f },
        { 0.215f, 2.600f, 0.200f }, { 0.160f, 2.500f, 0.325f },
        { 0.090f, 2.370f, 0.385f }, { 0.010f, 2.235f, 0.392f }
    };
    StereometriaVector via[VI];
                   f32 radii[VI];
          IncolaAnulus a[IV];
                   s32 nodus = (s32)HEROIS_FOCALE;
                   i32 k;
                   i32 j;

    incola_fabrica_cardinem_ponere(f, nodus, _v(0.0f, 2.600f, 0.200f));
    per (j = ZEPHYRUM; j < II; j++)
    {
        per (k = ZEPHYRUM; k < VI; k++)
        {
            via[k] = _v((j ? -1.0f : 1.0f) * FUNICULUS[k][ZEPHYRUM],
                FUNICULUS[k][I], FUNICULUS[k][II]);
            radii[k] = 0.012f;
        }
        heros_tubum(f, nodus, P_FUNICULUS, via, radii, VI, V, NIHIL);
    }
    heros_circulum(f, nodus, P_AES, _v(0.0f, 2.215f, 0.395f), _v(0.028f,
        0.0f, 0.0f), _v(0.0f, 0.028f, 0.0f), 0.009f);
    /* camera rotunda, foramen, os deorsum */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = k == ZEPHYRUM || k == III ? 0.0f : 0.074f;

        a[k].centrum  = _v(0.0f, 2.120f, k < II ? 0.350f : 0.440f);
        a[k].u        = _v(r, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, r, 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, nodus, P_AES, a, IV, XII, -180.0f, 180.0f,
        NIHIL);
    heros_bullam(f, nodus, P_FORAMEN, _v(0.012f, 2.125f, 0.440f),
        _v(0.0f, 0.0f, 1.0f), 0.028f, NIHIL);
    heros_capsam(f, nodus, P_AES, -0.034f, 2.030f, 0.395f, 0.040f,
        0.072f, 0.036f);
}


/* ==================================================
 * Bracchia
 * ================================================== */

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
              i32  quid,
      IncolaRegio* regiones)
{
    /* manica ad cubitum, infra patens */
    hic_manens constans HerosLinea MANICA[VI] = {
        { 2.500f, 0.0f, 0.0f, 0.0f }, { 2.470f, 0.090f, 0.120f, 0.0f },
        { 2.370f, 0.150f, 0.175f, 0.0f }, { 2.180f, 0.175f, 0.200f,
            0.0f },
        { 1.960f, 0.205f, 0.225f, 0.0f }, { 1.935f, 0.195f, 0.215f,
            0.0f }
    };
    hic_manens constans HerosLinea INTUS[II] = {
        { 1.940f, 0.198f, 0.218f, 0.0f }, { 1.938f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CUBITUS[VII] = {
        { 2.020f, 0.0f, 0.0f, 0.0f }, { 1.990f, 0.082f, 0.088f, 0.0f },
        { 1.880f, 0.094f, 0.100f, 0.0f }, { 1.760f, 0.090f, 0.096f,
            0.0f },
        { 1.620f, 0.076f, 0.082f, 0.0f }, { 1.510f, 0.068f, 0.074f,
            0.0f },
        { 1.480f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PALMA[VI] = {
        { 1.570f, 0.0f, 0.0f, 0.0f }, { 1.540f, 0.066f, 0.074f, 0.0f },
        { 1.470f, 0.070f, 0.092f, 0.01f }, { 1.410f, 0.068f, 0.098f,
            0.02f },
        { 1.360f, 0.056f, 0.086f, 0.02f }, { 1.335f, 0.0f, 0.0f, 0.02f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 h         = s * 0.42f;
    i32 k;
    i32 j;

    si (quid & HEROS_MANICAE)
    {
        heros_lineas(f, superior, P_TUNICA, h, MANICA, VI, XIV, 0.0f,
            &regiones[ZEPHYRUM]);
        heros_lineas(f, superior, P_INTUS, h, INTUS, II, XIV, 0.0f,
            &regiones[I]);
    }
    si (!(quid & HEROS_MANUS))
    {
        redde;
    }
    heros_lineas(f, superior + I, P_PILUS, h, CUBITUS, VII, XII, 0.06f,
        &regiones[II]);
    heros_lineas(f, manus, P_PILUS, h, PALMA, VI, X, 0.0f,
        &regiones[III]);
    per (j = ZEPHYRUM; j < V; j++)
    {
        /* digiti IV et pollex, in manum clausam flexi, ungues longi */
        StereometriaVector via[IV];
                       f32 radii[IV];
                       f32 z = -0.050f + 0.048f * (f32)j;

        via[ZEPHYRUM]    = _v(h + s * 0.038f, 1.390f, z);
        via[I]           = _v(h + s * 0.050f, 1.325f, z + 0.005f);
        via[II]          = _v(h + s * 0.018f, 1.282f, z + 0.015f);
        via[III]         = _v(h - s * 0.050f, 1.292f, z + 0.018f);
        si (j == IV)
        {
            via[ZEPHYRUM]  = _v(h - s * 0.030f, 1.480f, 0.075f);
            via[I]         = _v(h - s * 0.050f, 1.430f, 0.120f);
            via[II]        = _v(h - s * 0.050f, 1.385f, 0.130f);
            via[III]       = _v(h - s * 0.038f, 1.325f, 0.120f);
        }
        radii[ZEPHYRUM]  = 0.027f;
        radii[I]         = 0.024f;
        radii[II]        = 0.020f;
        radii[III]       = 0.0f;
        heros_tubum(f, manus, P_PILUS, via, radii, III, V, &regiones[j
            == IV ? V : IV]);
        heros_tubum(f, manus, P_UNGUIS, via + II, radii + II, II, V,
            &regiones[VI]);
    }
    /* apex digiti sub ungue clauditur */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        heros_globum(f, manus, P_UNGUIS, h + s * 0.018f, 1.282f, -0.035f
            + 0.048f * (f32)k, 0.021f, 0.021f, 0.021f, VI,
            &regiones[VII]);
    }
}


/* ==================================================
 * Bracae et crura
 * ================================================== */

interior vacuum
_coxas (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea COXAE[VII] = {
        { 1.800f, 0.0f, 0.0f, 0.0f }, { 1.790f, 0.335f, 0.298f, 0.0f },
        { 1.660f, 0.360f, 0.312f, 0.0f }, { 1.480f, 0.440f, 0.335f,
            0.0f },
        { 1.280f, 0.465f, 0.325f, 0.0f }, { 1.120f, 0.420f, 0.260f,
            0.0f },
        { 1.040f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CINGULUM[IV] = {
        { 1.800f, 0.325f, 0.290f, 0.0f }, { 1.795f, 0.358f, 0.322f,
            0.0f },
        { 1.675f, 0.374f, 0.334f, 0.0f }, { 1.670f, 0.340f, 0.300f,
            0.0f }
    };
    hic_manens constans f32 ANSAE[VI] = { -38.0f, 38.0f, -95.0f, 95.0f,
        -150.0f, 150.0f };
    i32 k;

    heros_lineas(f, HEROIS_CORPUS, P_BRACAE, 0.0f, COXAE, VII, XX, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_CINGULUM, 0.0f, CINGULUM, IV, XX,
        0.0f, NIHIL);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a = ANSAE[k] * GRADUS;

        heros_capsam(f, HEROIS_CORPUS, P_BRACAE, 0.374f * (f32)sin(
            (f64)a), 1.730f, 0.336f * (f32)cos((f64)a), 0.024f, 0.078f,
            0.022f);
    }
    heros_bullam(f, HEROIS_CORPUS, P_AES, _v(0.0f, 1.732f, 0.338f),
        _v(0.0f, 0.0f, 1.0f), 0.030f, NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        heros_bullam(f, HEROIS_CORPUS, P_AES, _v(0.0f, 1.610f - 0.100f
            * (f32)k, 0.322f + 0.007f * (f32)k), _v(0.0f, 0.1f, 1.0f),
            0.020f, NIHIL);
    }
}

/* tubi ampli recti, ora versa; ad genu alter in alterum intrat */
interior vacuum
_bracam (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VII] = {
        { 1.600f, 0.0f, 0.0f, 0.0f }, { 1.540f, 0.140f, 0.240f, 0.0f },
        { 1.360f, 0.225f, 0.318f, 0.0f }, { 1.100f, 0.252f, 0.318f,
            0.0f },
        { 0.860f, 0.262f, 0.308f, 0.0f }, { 0.720f, 0.266f, 0.306f,
            0.0f },
        { 0.620f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VI] = {
        { 0.960f, 0.0f, 0.0f, 0.0f }, { 0.900f, 0.195f, 0.235f, 0.0f },
        { 0.760f, 0.246f, 0.288f, 0.0f }, { 0.640f, 0.271f, 0.307f,
            0.0f },
        { 0.320f, 0.284f, 0.318f, 0.0f }, { 0.300f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea ORA[V] = {
        { 0.345f, 0.276f, 0.310f, 0.0f }, { 0.340f, 0.304f, 0.338f,
            0.0f },
        { 0.240f, 0.308f, 0.342f, 0.0f }, { 0.150f, 0.308f, 0.342f,
            0.0f },
        { 0.140f, 0.280f, 0.314f, 0.0f }
    };
    hic_manens constans HerosLinea INTUS[II] = {
        { 0.142f, 0.284f, 0.318f, 0.0f }, { 0.144f, 0.0f, 0.0f, 0.0f }
    };
    s32 femur  = (s32)(HEROIS_CRUS_SINISTRUM + latus);
    s32 tibia  = (s32)(HEROIS_TIBIA_SINISTRA + latus);
    f32 x      = (latus ? -1.0f : 1.0f) * 0.272f;

    heros_lineas(f, femur, P_TUBUS, x, FEMUR, VII, XVI, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, tibia, P_TUBUS, x, TIBIA, VI, XVI, 0.0f,
        &regiones[I]);
    heros_lineas(f, tibia, P_ORA, x, ORA, V, XVI, 0.0f, &regiones[II]);
    heros_lineas(f, tibia, P_CINGULUM, x, INTUS, II, XVI, 0.0f,
        &regiones[III]);
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea TIBIA[V] = {
        { 0.760f, 0.0f, 0.0f, 0.0f }, { 0.700f, 0.100f, 0.105f, 0.0f },
        { 0.400f, 0.095f, 0.100f, 0.0f }, { 0.160f, 0.084f, 0.092f,
            0.0f },
        { 0.100f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PES[VI] = {
        { 0.260f, 0.0f, 0.0f, 0.0f }, { 0.215f, 0.086f, 0.096f, 0.0f },
        { 0.130f, 0.100f, 0.135f, 0.030f }, { 0.055f, 0.120f, 0.172f,
            0.060f },
        { 0.0f, 0.116f, 0.170f, 0.065f }, { 0.0f, 0.0f, 0.0f, 0.065f }
    };
    s32 pes  = (s32)(HEROIS_PES_SINISTER + latus);
    f32 s    = latus ? -1.0f : 1.0f;
    f32 x    = s * 0.225f;
    i32 k;

    heros_lineas(f, (s32)(HEROIS_TIBIA_SINISTRA + latus), P_PILUS, x,
        TIBIA, V, X, 0.05f, &regiones[ZEPHYRUM]);
    heros_lineas(f, pes, P_PILUS, x, PES, VI, XII, 0.0f, &regiones[I]);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* digiti breves, paulo foras; ungues nigri */
        StereometriaVector via[IV];
                       f32 radii[IV];
                       f32 o = ((f32)k - 1.5f) * 0.062f;
                       f32 z = k == ZEPHYRUM || k == III ? 0.215f
                           : 0.245f;

        via[ZEPHYRUM]    = _v(x + o * 0.90f, 0.052f, 0.120f);
        via[I]           = _v(x + o * 1.12f, 0.046f, z - 0.030f);
        via[II]          = _v(x + o * 1.20f, 0.034f, z + 0.012f);
        via[III]         = _v(x + o * 1.28f, 0.008f, z + 0.072f);
        radii[ZEPHYRUM]  = 0.042f;
        radii[I]         = 0.038f;
        radii[II]        = 0.024f;
        radii[III]       = 0.0f;
        heros_tubum(f, pes, P_PILUS, via, radii, III, VI, &regiones[II]);
        heros_tubum(f, pes, P_UNGUIS, via + II, radii + II, II, V,
            &regiones[III]);
    }
}


/* ==================================================
 * Cauda
 * ================================================== */

#define CAUDAE_APEX    V
#define CAUDAE_CUSPIS  X

/* y, z, radius: e bracis supra sedem exit, ad solum retro curvatur */
hic_manens constans f32 CAUDA[CAUDAE_NODI][III] = {
    { 1.600f, -0.270f, 0.0f },   { 1.590f, -0.320f, 0.060f },
    { 1.500f, -0.390f, 0.072f }, { 1.380f, -0.425f, 0.076f },
    { 1.240f, -0.440f, 0.078f }, { 1.080f, -0.450f, 0.078f },
    { 0.920f, -0.460f, 0.077f }, { 0.760f, -0.472f, 0.075f },
    { 0.600f, -0.492f, 0.073f }, { 0.460f, -0.525f, 0.071f },
    { 0.330f, -0.580f, 0.069f }, { 0.220f, -0.665f, 0.067f },
    { 0.140f, -0.785f, 0.062f }, { 0.090f, -0.920f, 0.045f },
    { 0.060f, -1.040f, 0.0f }
};

/* nodi @ab usque ad @ad; finis uterque in vicinum clausus intrat */
interior vacuum
_partem_caudae (
    IncolaFabrica* f,
              s32  articulus,
              i32  ab,
              i32  ad)
{
    IncolaAnulus a[CAUDAE_NODI];
             i32 n = ad - ab + I;
             i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
                        i32 j = ab + k;
              constans f32* p = CAUDA[j ? j - I : j];
              constans f32* q = CAUDA[j + I < CAUDAE_NODI ? j + I : j];
         StereometriaVector t = stereometria_normalizare(_v(0.0f,
             q[ZEPHYRUM] - p[ZEPHYRUM], q[I] - p[I]));
        f32 r = k == ZEPHYRUM || k + I == n ? 0.0f : CAUDA[j][II];

        a[k].centrum  = _v(0.0f, CAUDA[j][ZEPHYRUM], CAUDA[j][I]);
        si ((k == ZEPHYRUM && ab) || (k + I == n && ad + I
            < CAUDAE_NODI))
        {
            /* caput prope cardinem: flexa cauda cuspis non exstat */
            constans f32* o = CAUDA[k ? j - I : j + I];

            a[k].centrum = stereometria_miscere(_v(0.0f, o[ZEPHYRUM],
                o[I]), a[k].centrum, 0.45f);
        }
        a[k].u        = _v(r, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, -t.z * r, t.y * r);
        a[k].dentes   = r > 0.0f ? 0.12f : 0.0f;
    }
    incola_fabrica_anulos(f, articulus, P_CAUDA, a, n, X, -180.0f,
        180.0f, NIHIL);
}

interior vacuum
_caudam (
    IncolaFabrica* f)
{
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA, _v(0.0f, 1.600f,
        -0.290f));
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_APEX, _v(0.0f,
        CAUDA[CAUDAE_APEX][ZEPHYRUM], CAUDA[CAUDAE_APEX][I]));
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_CUSPIS, _v(0.0f,
        CAUDA[CAUDAE_CUSPIS][ZEPHYRUM], CAUDA[CAUDAE_CUSPIS][I]));
    _partem_caudae(f, HEROIS_CAUDA, ZEPHYRUM, CAUDAE_APEX + I);
    _partem_caudae(f, HEROIS_CAUDA_APEX, CAUDAE_APEX - I, CAUDAE_CUSPIS
        + I);
    _partem_caudae(f, HEROIS_CAUDA_CUSPIS, CAUDAE_CUSPIS - I, CAUDAE_NODI
        - I);
}


/* ==================================================
 * Telescopium
 * ================================================== */

nomen structura {
    f32 longitudo;     /* a manu secundum axem */
    f32 radius;
} Torus;

/* corpus rotundum circa axem @axis per @origo */
interior vacuum
_tornare (
         IncolaFabrica* f,
                   s32  nodus,
                   i32  genus,
    StereometriaVector  origo,
    StereometriaVector  axis,
        constans Torus* t,
                   i32  numerus)
{
          IncolaAnulus a[XII];
    StereometriaVector u = axis.y * axis.y > 0.5f ? _v(1.0f, 0.0f, 0.0f)
        : _v(0.0f, 1.0f, 0.0f);
    StereometriaVector v;
                   i32 k;

    v = stereometria_normalizare(stereometria_crux(u,
        axis));
    u = stereometria_crux(axis, v);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k].centrum  = stereometria_addere(origo, stereometria_scalare(
            axis, t[k].longitudo));
        a[k].u        = stereometria_scalare(u, t[k].radius);
        a[k].v        = stereometria_scalare(v, t[k].radius);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, nodus, genus, a, numerus, X, -180.0f,
        180.0f, NIHIL);
}

/* ab oculari (ad manum) ad vitrum latum: finis latus cuspis est qua feritur */
interior vacuum
_telescopium_longum (
         IncolaFabrica* f,
                   s32  nodus,
    StereometriaVector  origo,
    StereometriaVector  axis)
{
    /* lignum aureum, conus unus ut in pictura; anuli aerei quinque */
    hic_manens constans Torus OCULARE[VIII] = {
        { -0.225f, 0.0f }, { -0.226f, 0.036f }, { -0.240f, 0.040f },
        { -0.240f, 0.062f }, { -0.215f, 0.062f }, { -0.195f, 0.042f },
        { -0.050f, 0.040f }, { -0.049f, 0.0f }
    };
    hic_manens constans Torus LIGNUM[IV] = {
        { -0.080f, 0.0f }, { -0.079f, 0.038f }, { 1.560f, 0.142f },
        { 1.561f, 0.0f }
    };
    /* locus, radius ligni ibi */
    hic_manens constans Torus ANULI[IV] = {
        { 0.220f, 0.057f }, { 0.560f, 0.079f }, { 0.900f, 0.100f },
        { 1.240f, 0.122f }
    };
    hic_manens constans Torus ORIFICIUM[VI] = {
        { 1.500f, 0.0f }, { 1.500f, 0.158f }, { 1.550f, 0.160f },
        { 1.620f, 0.164f }, { 1.620f, 0.134f }, { 1.595f, 0.134f }
    };
    hic_manens constans Torus VITRUM[II] = {
        { 1.596f, 0.136f }, { 1.608f, 0.0f }
    };
    i32 k;

    _tornare(f, nodus, P_AES, origo, axis, OCULARE, VIII);
    _tornare(f, nodus, P_LIGNUM, origo, axis, LIGNUM, IV);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        Torus anulus[IV];
          f32 l = ANULI[k].longitudo;
          f32 r = ANULI[k].radius + 0.016f;

        anulus[ZEPHYRUM].longitudo  = l;
        anulus[ZEPHYRUM].radius     = 0.0f;
        anulus[I].longitudo         = l;
        anulus[I].radius            = r;
        anulus[II].longitudo        = l + 0.050f;
        anulus[II].radius           = r + 0.003f;
        anulus[III].longitudo       = l + 0.051f;
        anulus[III].radius          = 0.0f;
        _tornare(f, nodus, P_AES, origo, axis, anulus, IV);
    }
    _tornare(f, nodus, P_AES, origo, axis, ORIFICIUM, VI);
    _tornare(f, nodus, P_VITRUM, origo, axis, VITRUM, II);
}

/* tubi in se compressi; lora duo ad tergum tenent. Origo media */
interior vacuum
_telescopium_breve (
         IncolaFabrica* f,
                   s32  nodus,
    StereometriaVector  origo,
    StereometriaVector  axis)
{
    hic_manens constans Torus OCULARE[X] = {
        { -0.360f, 0.0f }, { -0.362f, 0.040f }, { -0.357f, 0.052f },
        { -0.315f, 0.046f }, { -0.300f, 0.056f }, { -0.265f, 0.056f },
        { -0.263f, 0.070f }, { -0.225f, 0.070f }, { -0.223f, 0.088f },
        { -0.160f, 0.090f }
    };
    hic_manens constans Torus LIGNUM[IV] = {
        { -0.170f, 0.0f }, { -0.169f, 0.080f }, { 0.240f, 0.094f },
        { 0.241f, 0.0f }
    };
    hic_manens constans Torus ORIFICIUM[VI] = {
        { 0.210f, 0.0f }, { 0.210f, 0.102f }, { 0.270f, 0.106f },
        { 0.340f, 0.112f }, { 0.340f, 0.090f }, { 0.315f, 0.090f }
    };
    hic_manens constans Torus VITRUM[II] = {
        { 0.316f, 0.092f }, { 0.326f, 0.0f }
    };
    hic_manens constans Torus LORUM[II][IV] = {
        { { -0.110f, 0.0f }, { -0.109f, 0.097f }, { -0.060f, 0.098f },
            { -0.059f, 0.0f } },
        { { 0.110f, 0.0f }, { 0.111f, 0.104f }, { 0.160f, 0.105f }, {
            0.161f, 0.0f } }
    };
    i32 k;

    _tornare(f, nodus, P_AES, origo, axis, OCULARE, X);
    _tornare(f, nodus, P_LIGNUM, origo, axis, LIGNUM, IV);
    _tornare(f, nodus, P_AES, origo, axis, ORIFICIUM, VI);
    _tornare(f, nodus, P_VITRUM, origo, axis, VITRUM, II);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _tornare(f, nodus, P_FUNICULUS, origo, axis, LORUM[k], IV);
    }
}

/* longum in manu, breve transverse inter cucullum et caudam */
interior vacuum
_telescopium (
    IncolaFabrica* f)
{
    StereometriaVector tergum = _v(0.0f, 1.900f, -0.410f);

    _telescopium_longum(f, HEROIS_BACULUM, heros_articuli_locus(
        HEROIS_BACULUM), _v(0.0f, -1.0f, 0.0f));
    incola_fabrica_cardinem_ponere(f, HEROIS_BACULUM_SARCINAE, tergum);
    _telescopium_breve(f, HEROIS_BACULUM_SARCINAE, tergum,
        stereometria_normalizare(_v(-1.0f, 0.22f, 0.0f)));
}


/* ==================================================
 * Partes
 * ================================================== */

interior vacuum
_bracchia (
    IncolaFabrica* f,
              i32  quid)
{
    IncolaRegio regiones[VIII];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, quid, regiones);
    _bracchium(f, I, quid, regiones);
}

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANICAE | HEROS_MANUS);
}

interior vacuum
_pars_manicarum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANICAE);
}

interior vacuum
_pars_manuum (
    IncolaFabrica* f)
{
    _bracchia(f, HEROS_MANUS);
}

interior vacuum
_pars_bracarum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[IV];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _coxas(f);
    _bracam(f, ZEPHYRUM, regiones);
    _bracam(f, I, regiones);
}

interior vacuum
_pars_crurum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[IV];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _crus(f, ZEPHYRUM, regiones);
    _crus(f, I, regiones);
}

hic_manens constans HerosPars PARTES[] = {
    { "caput", _caput, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "collare", _collare, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "sibilus", _sibilum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracae", _pars_bracarum, HEROIS_SURICATAE_VESTIS, -1, { 0.0f,
        0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _caudam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "telescopium", _telescopium, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "suricata", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_suricatae_genus (vacuum)
{
    redde &GENUS;
}
