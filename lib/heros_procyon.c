/* heros_procyon.c - procyon magus (heros.h)
 *
 * Mensurae ex tabula Franisci (frons, obliquus, latus, tergum): unitas
 * una = CXCIII pixela tabulae, pedes in y 0, cuspis petasi ad 3.82.
 * Exemplar emptum non adhibetur. */

#include "heros_procyon.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS  (STEREOMETRIA_PI / 180.0f)

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_IUBA, P_NASUS, P_OCULUS, P_AURIS,
    P_AURIS_INTUS, P_PECTUS, P_MANUS, P_CAUDA, P_VIBRISSA,
    P_LAENA, P_LAENA_INTUS, P_COSTAE, P_STELLA, P_BRACAE, P_LIMBUS,
    P_PETASUS, P_VITTA, P_FUNICULUS, P_METALLUM, P_VITRUM, P_LORUM,
    P_CALCEUS, P_SOLEA, P_VIRGA, P_CUSPIS, P_SCINTILLA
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
_canum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 138.0f, 130.0f, 124.0f, lux);
}

interior vacuum
_pallidum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 226.0f, 218.0f, 206.0f, 1.0f + (lux - 1.0f)
        * 0.6f);
}

interior vacuum
_nigrum (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 40.0f, 36.0f, 38.0f, lux);
}

/* larva nigra circa oculos et per genas; supercilia, rostrum, genae
 * imae pallida; stria nigra a fronte in dorsum rostri */
interior vacuum
_faciem_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    StereometriaVector q       = t->locus;
                   f32 tremor  = ((f32)heros_sors(t->x, t->y / III,
                       XVII) / 255.0f - 0.5f) * 0.05f;
                   f32 lux  = heros_pili(t->x, t->y, V);
                   f32 a    = _modulus(q.x);
                   f32 y    = q.y + tremor;
                   f32 imum = 2.72f + (a > 0.24f ? (a - 0.24f) * 0.40f
                       : 0.0f);

    si (genus == P_ROSTRUM)
    {
        lux = 1.0f + (lux - 1.0f) * 0.5f;
        si (   q.z > 0.52f && q.y < 2.712f && q.y > 2.688f)
        {
            heros_tingere(rgb, 92.0f, 74.0f, 70.0f, 1.0f);
            redde;
        }
        si (q.y > 2.80f && a < 0.060f + tremor * 0.4f)
        {
            _nigrum(rgb, lux);
            redde;
        }
        _pallidum(rgb, q.y < 2.688f ? lux * 0.90f : lux);
        redde;
    }
    si (q.z < -0.10f + tremor)
    {
        _canum(rgb, q.y < 2.62f ? lux * 0.86f : lux);
        redde;
    }
    si (   y > imum && y < 2.965f && a < 0.50f + tremor
        && (a > 0.07f || y > 2.86f))
    {
        _nigrum(rgb, lux);
        redde;
    }
    si (y >= 2.965f && y < 3.05f && a > 0.05f)
    {
        _pallidum(rgb, lux);
        redde;
    }
    si (y >= 3.05f)
    {
        _canum(rgb, lux * 0.80f);
        redde;
    }
    /* sub larva: pallidum, versus tergum canum */
    si (q.z < 0.20f + tremor)
    {
        _canum(rgb, lux * 1.12f);
        redde;
    }
    si (genus == P_IUBA && y < 2.63f)
    {
        _canum(rgb, lux * 1.18f);
        redde;
    }
    _pallidum(rgb, lux);
}

/* pannus caeruleus prope niger, penicilli tractibus */
interior vacuum
_laenam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    i32 k    = heros_sors((t->x + t->y) / IV, (t->y - t->x) / III, V);
    f32 lux  = heros_granum(t->x, t->y, VII);

    si (k < CXX)
    {
        heros_tingere(rgb, 17.0f, 19.0f, 27.0f, lux);
    }
    alioquin si (k < CCXX)
    {
        heros_tingere(rgb, 20.0f, 25.0f, 40.0f, lux);
    }
    alioquin
    {
        heros_tingere(rgb, 28.0f, 40.0f, 72.0f, lux);
    }
}

interior vacuum
_vitrum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    /* speculum caeli: supra caeruleum, infra viride; nitor obliquus */
    f32 x = _modulus(t->locus.x) - 0.185f;
    f32 y = t->locus.y - 2.865f;
    f32 m = (y + 0.12f) / 0.24f;
    f32 d = x * x + y * y;

    x = t->locus.x > 0.0f ? x : -x;
    si (   y - x * 0.6f > 0.030f && y - x * 0.6f < 0.075f
        && d < 0.0085f)
    {
        heros_tingere(rgb, 214.0f, 240.0f, 250.0f, 1.0f);
        redde;
    }
    m = m < 0.0f ? 0.0f : m > 1.0f ? 1.0f : m;
    heros_tingere(rgb, 58.0f - 26.0f * m, 184.0f - 74.0f * m, 176.0f
        + 44.0f * m, d > 0.0110f ? 0.62f : 1.0f);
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
        casus P_IUBA:
            _faciem_pingere(genus, t, rgb);
            redde;
        casus P_NASUS:
            heros_tingere(rgb, 24.0f, 21.0f, 23.0f, y < t->altitudo
                / III && x < I && x > -IV ? 2.6f : 1.0f);
            redde;
        casus P_OCULUS:
            si (   (x == -I || x == ZEPHYRUM) && y == t->altitudo / II
                - II)
            {
                heros_tingere(rgb, 250.0f, 246.0f, 238.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 22.0f, 15.0f, 12.0f, 1.0f);
            redde;
        casus P_AURIS:
            si (t->altitudo - y < III)
            {
                _pallidum(rgb, pili);
                redde;
            }
            _nigrum(rgb, pili * 1.5f);
            redde;
        casus P_AURIS_INTUS:
            heros_tingere(rgb, 122.0f, 110.0f, 104.0f, pili);
            redde;
        casus P_PECTUS:
            si (_modulus(t->locus.x) < 0.13f + 0.03f * pili)
            {
                heros_tingere(rgb, 178.0f, 166.0f, 152.0f, pili);
                redde;
            }
            heros_tingere(rgb, 122.0f, 110.0f, 100.0f, pili);
            redde;
        casus P_MANUS:
            heros_tingere(rgb, 50.0f, 43.0f, 42.0f, pili);
            redde;
        casus P_CAUDA:
        {
            /* anuli nigri et cani; apex niger */
            i32 fascia = (i32)(y + (s32)(heros_sors(x / II, V, LXI)
                % III)) / IX;

            si (fascia % II || t->altitudo - y < XI)
            {
                _nigrum(rgb, pili);
                redde;
            }
            heros_tingere(rgb, 168.0f, 158.0f, 146.0f, pili);
            redde;
        }
        casus P_VIBRISSA:
            heros_tingere(rgb, 240.0f, 236.0f, 228.0f, 1.0f);
            redde;
        casus P_LAENA:
        casus P_PETASUS:
            _laenam_pingere(t, rgb);
            redde;
        casus P_LAENA_INTUS:
            heros_tingere(rgb, 20.0f, 22.0f, 30.0f, lux);
            redde;
        casus P_COSTAE:
            heros_tingere(rgb, 19.0f, 22.0f, 32.0f, (i32)(x + 4096)
                % III == ZEPHYRUM ? 0.62f : 1.12f);
            redde;
        casus P_STELLA:
            /* radii alterni lucidi et umbrosi, ut pigmentum crassum */
            heros_tingere(rgb, 232.0f, 222.0f, 194.0f,
                (heros_sors(x / II, y / II, XIX) < LX ? 0.90f : 1.02f));
            redde;
        casus P_BRACAE:
        {
            i32 k = (i32)(x + 4096) % V;

            lux *= heros_sors(x, y / V, XXIII) < L ? 0.93f : 1.0f;
            si (k == ZEPHYRUM && heros_sors(x, y / II, XXIX) > XII)
            {
                heros_tingere(rgb, 206.0f, 122.0f, 74.0f, lux);
                redde;
            }
            si (k == II)
            {
                lux *= 0.90f;
            }
            heros_tingere(rgb, 230.0f, 210.0f, 182.0f, lux);
            redde;
        }
        casus P_LIMBUS:
            heros_tingere(rgb, 214.0f, 192.0f, 160.0f, (i32)(x + 4096)
                % IV < II ? 0.80f : 1.04f);
            redde;
        casus P_VITTA:
            heros_tingere(rgb, 214.0f, 92.0f, 36.0f, lux
                * (heros_sors(x / V, y, XXXI) < LXXX ? 0.88f : 1.04f));
            redde;
        casus P_FUNICULUS:
            heros_tingere(rgb, 212.0f, 98.0f, 40.0f, (i32)(x + y + 4096)
                % IV < II ? 0.86f : 1.06f);
            redde;
        casus P_METALLUM:
            heros_tingere(rgb, 142.0f, 140.0f, 136.0f, y < t->altitudo
                / III ? 1.24f : 0.86f);
            redde;
        casus P_VITRUM:
            _vitrum_pingere(t, rgb);
            redde;
        casus P_LORUM:
            heros_tingere(rgb, 74.0f, 66.0f, 62.0f, lux);
            redde;
        casus P_CALCEUS:
            heros_tingere(rgb, 34.0f, 34.0f, 42.0f, lux);
            redde;
        casus P_SOLEA:
            heros_tingere(rgb, 226.0f, 214.0f, 190.0f, y
                == t->altitudo / II ? 0.72f : lux);
            redde;
        casus P_VIRGA:
            heros_tingere(rgb, 122.0f, 78.0f, 48.0f, lux * (0.84f
                + 0.32f * (f32)heros_sors(x, y / VI, XXXVII) / 255.0f));
            redde;
        casus P_CUSPIS:
            heros_tingere(rgb, 222.0f, 176.0f, 96.0f, 1.0f);
            redde;
        ordinarius:   /* P_SCINTILLA */
            heros_tingere(rgb, 255.0f, 212.0f, 92.0f, y < t->altitudo
                / II ? 1.1f : 0.96f);
            redde;
    }
}


/* ==================================================
 * Caput
 * ================================================== */

/* pili genarum: acervus latus in cuspides exiens */
interior vacuum
_iubam (
    IncolaFabrica* f)
{
    hic_manens constans f32 GENAE[V][III] = {
        /* y, radius, dentes */
        { 2.93f, 0.99f, 0.0f }, { 2.79f, 1.17f, 0.045f },
        { 2.64f, 1.30f, 0.080f }, { 2.52f, 1.02f, 0.080f },
        { 2.52f, 0.68f, 0.0f }
    };
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = V;
    c.columnae  = XXXIII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        c.centra[o] = _v(0.0f, 2.68f, 0.03f);
        per (k = ZEPHYRUM; k < XXXIII; k++)
        {
            f32 a       = (16.0f + 328.0f * (f32)k / 32.0f) * GRADUS;
            f32 tergum  = 0.5f - 0.5f * (f32)cos((f64)a);
            f32 r       = GENAE[o][I];
            f32 y       = GENAE[o][ZEPHYRUM];

            r += (r > 1.0f ? -0.10f : 0.0f) * tergum;
            si (k % II)
            {
                y -= GENAE[o][II];
                r += o == II ? 0.10f : o == I ? 0.05f : 0.0f;
            }
            si (k == ZEPHYRUM || k == XXXII)
            {
                r = o == IV ? r : 0.95f;
            }
            c.puncta[o][k] = _v(0.45f * r * (f32)sin((f64)a), y, 0.04f
                + 0.375f * r * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_CAPUT, P_IUBA, &c, NIHIL);
    c.ordines   = IV;
    c.columnae  = IX;
    per (o = ZEPHYRUM; o < IV; o++)
    {
        c.centra[o] = _v(0.0f, 2.72f, 0.0f);
        per (k = ZEPHYRUM; k < IX; k++)
        {
            f32 a = (-44.0f + 11.0f * (f32)k) * GRADUS;
            f32 r = o == ZEPHYRUM ? 0.39f : o == I ? 0.43f : o == II
                ? 0.40f : 0.28f;
            f32 y = o == ZEPHYRUM ? 2.72f : o == I ? 2.62f : 2.49f;
            f32 m = ((f32)k - 4.0f) / 4.0f;

            y -= o == II && k % II ? 0.07f : 0.0f;
            r *= 1.0f - 0.16f * m * m;
            c.puncta[o][k] = _v(1.10f * r * (f32)sin((f64)a), y, 0.05f
                + r * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, HEROIS_CAPUT, P_IUBA, &c, NIHIL);
}

interior vacuum
_rostrum (
    IncolaFabrica* f)
{
    hic_manens constans f32 ROSTRUM[VII][IV] = {
        /* z, rx, ry, y */
        { 0.22f, 0.29f, 0.19f, 2.745f }, { 0.40f, 0.195f, 0.142f,
            2.745f },
        { 0.49f, 0.145f, 0.110f, 2.745f }, { 0.56f, 0.112f, 0.090f,
            2.748f },
        { 0.62f, 0.084f, 0.070f, 2.755f }, { 0.65f, 0.055f, 0.046f,
            2.755f },
        { 0.66f, 0.0f, 0.0f, 2.755f }
    };
    IncolaAnulus a[VII];
             i32 k;
             i32 j;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k].centrum  = _v(0.0f, ROSTRUM[k][III], ROSTRUM[k][ZEPHYRUM]);
        a[k].u        = _v(ROSTRUM[k][I], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, ROSTRUM[k][II], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_ROSTRUM, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    heros_globum(f, HEROIS_CAPUT, P_NASUS, 0.0f, 2.800f, 0.650f, 0.066f,
        0.050f, 0.048f, VIII, NIHIL);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        StereometriaVector via[III];
                       f32 radii[III];
                       f32 s = k % II ? -1.0f : 1.0f;
                       f32 h = (f32)(k / II) - 1.0f;

        via[ZEPHYRUM]  = _v(s * 0.11f, 2.735f - h * 0.022f, 0.55f);
        via[I]         = _v(s * 0.33f, 2.735f - h * 0.070f, 0.57f);
        via[II]        = _v(s * 0.54f, 2.700f - h * 0.120f, 0.50f);
        per (j = ZEPHYRUM; j < III; j++)
        {
            radii[j] = j == II ? 0.0f : 0.0065f;
        }
        heros_tubum(f, HEROIS_CAPUT, P_VIBRISSA, via, radii, III, III,
            NIHIL);
    }
}

/* auris rotunda, margine pallido */
interior vacuum
_aurem (
    IncolaFabrica* f,
              f32  s)
{
    hic_manens constans f32 AURIS[VI][II] = {
        /* y, dimidia latitudo */
        { 3.05f, 0.095f }, { 3.14f, 0.130f }, { 3.22f, 0.130f },
        { 3.29f, 0.098f }, { 3.335f, 0.050f }, { 3.35f, 0.0f }
    };
    s32 articulus = (s32)(s > 0.0f ? HEROIS_AURIS_SINISTRA
        : HEROIS_AURIS_DEXTRA);
    IncolaCancellus c;
                i32 l;
                i32 o;
                i32 k;

    per (l = ZEPHYRUM; l < II; l++)
    {
        c.ordines   = VI;
        c.columnae  = l ? V : VII;
        per (o = ZEPHYRUM; o < VI; o++)
        {
            f32 y = AURIS[o][ZEPHYRUM];
            f32 r = AURIS[o][I];
            f32 x = s * (0.415f + (y - 3.05f) * 0.22f);

            c.centra[o] = _v(x, y, l ? -20.0f : 0.02f);
            per (k = ZEPHYRUM; k < c.columnae; k++)
            {
                f32 g = l ? ((f32)k - 2.0f) * 0.5f : (-125.0f + (f32)k
                    * 250.0f / 6.0f) * GRADUS;
                f32 h = l ? g * 0.72f * r : r * (f32)sin((f64)g)
                    * 1.05f;
                f32 q = l ? 0.028f - 0.30f * r * (1.0f - g * g) : 0.0f
                    - r * 0.55f * (f32)cos((f64)g);

                si (!l && (k == ZEPHYRUM || k == VI))
                {
                    h = r * 0.70f * (k ? 1.0f : -1.0f);
                    q = 0.040f;
                }
                c.puncta[o][k] = _v(x + h, y, q - s * h * 0.25f);
            }
        }
        incola_fabrica_cancellum(f, articulus, l ? P_AURIS_INTUS
            : P_AURIS, &c, NIHIL);
    }
}

interior vacuum
_perspicilla (
    IncolaFabrica* f)
{
    hic_manens constans f32 MARGO[VI][II] = {
        /* radius, z */
        { 0.110f, -0.06f }, { 0.148f, -0.05f }, { 0.158f, 0.020f },
        { 0.150f, 0.060f }, { 0.126f, 0.060f }, { 0.122f, 0.025f }
    };
    IncolaAnulus a[VI];
             i32 k;
             i32 j;

    per (j = ZEPHYRUM; j < II; j++)
    {
                       f32 s = j ? -1.0f : 1.0f;
        StereometriaVector w = stereometria_normalizare(_v(s * 0.20f,
            0.0f, 1.0f));
        StereometriaVector medium = _v(s * 0.185f, 2.865f, 0.475f);

        per (k = ZEPHYRUM; k < VI; k++)
        {
            a[k].centrum = stereometria_addere(medium,
                stereometria_scalare(w, MARGO[k][I]));
            a[k].u = stereometria_scalare(_v(w.z, 0.0f, -w.x),
                MARGO[k][ZEPHYRUM]);
            a[k].v       = _v(0.0f, MARGO[k][ZEPHYRUM], 0.0f);
            a[k].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_METALLUM, a, VI,
            XVI, -180.0f, 180.0f, NIHIL);
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 r = 0.124f * (1.0f - (f32)k * 0.5f);

            a[k].centrum = stereometria_addere(medium,
                stereometria_scalare(w, 0.026f + 0.010f * (f32)k));
            a[k].u       = stereometria_scalare(_v(w.z, 0.0f, -w.x), r);
            a[k].v       = _v(0.0f, r, 0.0f);
            a[k].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_VITRUM, a, III,
            XVI, -180.0f, 180.0f, NIHIL);
        /* fibula lori */
        heros_capsam(f, HEROIS_PERSPICILLA, P_METALLUM, s * 0.415f,
            2.875f, 0.315f, 0.030f, 0.046f, 0.040f);
    }
    heros_capsam(f, HEROIS_PERSPICILLA, P_METALLUM, 0.0f, 2.885f,
        0.525f, 0.050f, 0.016f, 0.016f);
    /* lorum circa caput */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = k == ZEPHYRUM || k == III ? 0.96f : 1.045f;

        a[k] = heros_anulus(0.0f, k < II ? 2.915f : 2.835f, 0.05f,
            0.475f * r, 0.42f * r);
    }
    incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_LORUM, a, IV, XVI,
        48.0f, 312.0f, NIHIL);
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea CALVA[X] = {
        { 3.26f, 0.0f, 0.0f, 0.02f }, { 3.23f, 0.20f, 0.19f, 0.02f },
        { 3.15f, 0.335f, 0.31f, 0.04f }, { 3.04f, 0.425f, 0.39f,
            0.05f },
        { 2.92f, 0.470f, 0.415f, 0.06f }, { 2.78f, 0.465f, 0.40f,
            0.05f },
        { 2.66f, 0.415f, 0.35f, 0.04f }, { 2.56f, 0.32f, 0.28f, 0.02f },
        { 2.46f, 0.24f, 0.23f, 0.0f }, { 2.36f, 0.22f, 0.22f, 0.0f }
    };
    IncolaRegio oculus;
            i32 k;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    heros_lineas(f, HEROIS_CAPUT, P_CALVA, 0.0f, CALVA, X, XX, 0.02f,
        NIHIL);
    _iubam(f);
    _rostrum(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        incola_fabrica_globum(f, (s32)(HEROIS_OCULUS_SINISTER + k),
            P_OCULUS, _v(s * 0.185f, 2.870f, 0.440f), _v(0.060f, 0.0f,
                -s * 0.024f), _v(0.0f, 0.066f, 0.0f), _v(s * 0.014f,
                0.0f, 0.036f), X, &oculus);
        _aurem(f, s);
    }
}


/* ==================================================
 * Petasus
 * ================================================== */

interior vacuum
_petasum (
    IncolaFabrica* f)
{
    /* conus dextrorsum et retro flexus: x, y, z, radius */
    hic_manens constans f32 CONUS[VIII][IV] = {
        { 0.00f, 3.02f, -0.03f, 0.400f }, { 0.01f, 3.13f, -0.05f,
            0.365f },
        { 0.05f, 3.28f, -0.10f, 0.295f }, { 0.12f, 3.44f, -0.19f,
            0.220f },
        { 0.21f, 3.59f, -0.31f, 0.150f }, { 0.30f, 3.72f, -0.44f,
            0.085f },
        { 0.37f, 3.81f, -0.55f, 0.035f }, { 0.39f, 3.84f, -0.59f,
            0.0f }
    };
    hic_manens constans f32 ALA[V][II] = {
        /* pars radii, altitudo */
        { 0.56f, 0.030f }, { 0.80f, 0.012f }, { 1.0f, 0.0f },
        { 0.99f, -0.030f }, { 0.60f, -0.012f }
    };
    hic_manens constans f32 STELLAE[IX][III] = {
        /* t in cono, gradus, radius */
        { 1.75f, 20.0f, 0.104f }, { 1.95f, -48.0f, 0.091f },
        { 1.80f, 100.0f, 0.104f }, { 1.80f, 175.0f, 0.104f },
        { 1.95f, -115.0f, 0.098f }, { 3.05f, -10.0f, 0.085f },
        { 3.10f, 75.0f, 0.081f }, { 3.05f, -165.0f, 0.081f },
        { 3.15f, -90.0f, 0.076f }
    };
    IncolaAnulus conus[VIII];
    IncolaAnulus ala[V];
    IncolaAnulus vitta[IV];
             i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 r = CONUS[k][III];
        f32 m = (f32)k / 7.0f;

        conus[k].centrum = _v(CONUS[k][ZEPHYRUM], CONUS[k][I],
            CONUS[k][II]);
        conus[k].u       = _v(r * (1.0f - 0.10f * m), -r * 0.50f * m,
            0.0f);
        conus[k].v       = _v(0.0f, r * (0.24f + 0.45f * m), r * (0.97f
            - 0.20f * m));
        conus[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_PETASUS, conus, V, XVI,
        -180.0f, 180.0f, NIHIL);
    incola_fabrica_anulos(f, HEROIS_PETASI_APEX, P_PETASUS, conus + III,
        V, XII, -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 r = ALA[k][ZEPHYRUM];

        ala[k].centrum  = _v(0.0f, 3.00f + ALA[k][I], -0.03f);
        ala[k].u        = _v(0.68f * r, 0.0f, 0.0f);
        ala[k].v        = _v(0.0f, 0.170f * r, 0.60f * r);
        ala[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_PETASUS, ala, V, XX,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 e = k == ZEPHYRUM || k == III ? 0.0f : 0.026f;

        vitta[k] = stereometria_productum(conus[ZEPHYRUM].u,
            conus[ZEPHYRUM].u) > 0.0f ? conus[k < II ? I : ZEPHYRUM]
            : conus[I];
        vitta[k].u.x        += e;
        vitta[k].v.z        += e;
        vitta[k].centrum.y  += k < II ? 0.0f : 0.03f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_VITTA, vitta, IV, XVI,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        si (k < V)
        {
            heros_stellam(f, HEROIS_PILLEUS, P_STELLA, conus, VIII,
                STELLAE[k][ZEPHYRUM], STELLAE[k][I], STELLAE[k][II],
                (f32)(k * XVII), NIHIL);
            perge;
        }
        heros_stellam(f, HEROIS_PETASI_APEX, P_STELLA, conus, VIII,
            STELLAE[k][ZEPHYRUM] + 0.5f, STELLAE[k][I], STELLAE[k][II],
            (f32)(k * XVII), NIHIL);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        heros_stellam(f, HEROIS_PILLEUS, P_STELLA, ala, V, 1.0f,
            110.0f + 35.0f * (f32)k, 0.070f, (f32)(k * XXIII), NIHIL);
    }
    /* vitta frontis sub ala */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = k == ZEPHYRUM || k == III ? 0.97f : 1.05f;

        vitta[k]      = heros_anulus(0.0f, k < II ? 3.075f : 2.985f,
            0.05f, 0.445f * r, 0.405f * r);
        vitta[k].v.y  = 0.03f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_VITTA, vitta, IV, XX,
        -180.0f, 180.0f, NIHIL);
}


/* ==================================================
 * Corpus et vestes
 * ================================================== */

interior vacuum
_funiculum (
                   IncolaFabrica* f,
                             s32  articulus,
     constans StereometriaVector* via,
                             i32  numerus,
                             f32  radius)
{
    f32 radii[VIII];
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        radii[k] = radius;
    }
    heros_tubum(f, articulus, P_FUNICULUS, via, radii, numerus, V,
        NIHIL);
    heros_globum(f, articulus, P_FUNICULUS, via[numerus - I].x,
        via[numerus - I].y, via[numerus - I].z, radius * 1.7f, radius
        * 2.2f, radius * 1.7f, VI, NIHIL);
}

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea PECTUS[V] = {
        { 2.52f, 0.22f, 0.21f, 0.0f }, { 2.40f, 0.32f, 0.27f, 0.01f },
        { 2.15f, 0.375f, 0.315f, 0.02f }, { 1.95f, 0.390f, 0.330f,
            0.02f },
        { 1.78f, 0.380f, 0.320f, 0.02f }
    };
    hic_manens constans HerosLinea BRACAE[VI] = {
        { 1.84f, 0.340f, 0.290f, 0.02f }, { 1.83f, 0.415f, 0.355f,
            0.02f },
        { 1.62f, 0.460f, 0.372f, 0.02f }, { 1.36f, 0.480f, 0.300f,
            0.0f },
        { 1.12f, 0.420f, 0.260f, 0.0f }, { 1.00f, 0.0f, 0.0f, 0.0f }
    };
    /* ora rugosa supra cingulum */
    hic_manens constans HerosLinea ORA[III] = {
        { 1.925f, 0.425f, 0.365f, 0.02f }, { 1.835f, 0.405f, 0.345f,
            0.02f },
        { 1.800f, 0.425f, 0.365f, 0.02f }
    };
    /* laqueus sinister nodi et cauda eius; dexter speculo */
    hic_manens constans f32 LAQUEUS[VII][III] = {
        { 0.0f, 1.815f, 0.395f }, { 0.055f, 1.855f, 0.425f },
        { 0.105f, 1.820f, 0.425f }, { 0.115f, 1.720f, 0.425f },
        { 0.075f, 1.660f, 0.430f }, { 0.030f, 1.720f, 0.425f },
        { 0.0f, 1.810f, 0.400f }
    };
    i32 k;
    i32 j;

    heros_lineas(f, HEROIS_CORPUS, P_PECTUS, 0.0f, PECTUS, V, XVI, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_BRACAE, 0.0f, BRACAE, VI, XVI,
        0.0f, NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_LIMBUS, 0.0f, ORA, III, XXIV,
        0.04f, NIHIL);
    per (j = ZEPHYRUM; j < II; j++)
    {
        StereometriaVector via[VII];
                       f32 s = j ? -1.0f : 1.0f;

        per (k = ZEPHYRUM; k < VII; k++)
        {
            via[k] = _v(s * LAQUEUS[k][ZEPHYRUM], LAQUEUS[k][I],
                LAQUEUS[k][II]);
        }
        _funiculum(f, HEROIS_CORPUS, via, VII, 0.017f);
        via[ZEPHYRUM]  = _v(0.0f, 1.80f, 0.410f);
        via[I]         = _v(s * 0.035f, 1.66f, 0.435f);
        via[II]        = _v(s * 0.050f, j ? 1.50f : 1.44f, 0.440f);
        _funiculum(f, HEROIS_CORPUS, via, III, 0.017f);
    }
    heros_globum(f, HEROIS_CORPUS, P_FUNICULUS, 0.0f, 1.812f, 0.410f,
        0.034f, 0.034f, 0.030f, VI, NIHIL);
}

/* laena: ordo panni ad anulum, ut stellae in eo stent */
interior vacuum
_anulos_plagarum (
    constans HerosPlaga* p,
                    i32  numerus,
           IncolaAnulus* a)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k] = heros_anulus(0.0f, p[k].y, p[k].z, p[k].rx,
            p[k].radius_z);
    }
}

interior vacuum
_laenam (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga TORSUS[V] = {
        { 2.52f, 0.300f, 0.275f, -0.01f, 44.0f, 316.0f },
        { 2.42f, 0.440f, 0.350f, -0.02f, 38.0f, 322.0f },
        { 2.24f, 0.510f, 0.415f, -0.02f, 32.0f, 328.0f },
        { 1.98f, 0.545f, 0.455f, -0.03f, 30.0f, 330.0f },
        { 1.74f, 0.575f, 0.485f, -0.04f, 30.0f, 330.0f }
    };
    hic_manens constans HerosPlaga LACINIA[V] = {
        { 1.77f, 0.573f, 0.483f, -0.04f, 30.0f, 180.0f },
        { 1.52f, 0.605f, 0.510f, -0.05f, 30.0f, 178.5f },
        { 1.26f, 0.640f, 0.535f, -0.06f, 30.0f, 174.0f },
        { 1.02f, 0.665f, 0.555f, -0.07f, 31.0f, 167.0f },
        { 0.94f, 0.640f, 0.530f, -0.07f, 32.0f, 165.0f }
    };
    hic_manens constans HerosPlaga ORA_IMA[III] = {
        { 0.95f, 0.648f, 0.538f, -0.07f, 32.0f, 165.0f },
        { 0.90f, 0.660f, 0.550f, -0.07f, 32.0f, 164.0f },
        { 0.84f, 0.642f, 0.532f, -0.07f, 32.0f, 163.0f }
    };
    hic_manens constans HerosPlaga COLLARE[III] = {
        { 2.45f, 0.400f, 0.335f, -0.02f, 42.0f, 318.0f },
        { 2.55f, 0.355f, 0.320f, -0.03f, 46.0f, 314.0f },
        { 2.64f, 0.345f, 0.320f, -0.04f, 52.0f, 308.0f }
    };
    hic_manens constans f32 STELLAE_TORSI[XIII][III] = {
        /* y ut t, gradus, radius */
        { 2.05f, 47.0f, 0.116f }, { 3.30f, 52.0f, 0.116f },
        { 2.45f, -46.0f, 0.116f }, { 3.55f, -55.0f, 0.122f },
        { 1.55f, 180.0f, 0.116f }, { 1.95f, 146.0f, 0.134f },
        { 1.95f, 214.0f, 0.128f }, { 2.70f, 178.0f, 0.146f },
        { 3.15f, 140.0f, 0.134f }, { 3.15f, 220.0f, 0.134f },
        { 3.75f, 180.0f, 0.134f }, { 2.9f, 95.0f, 0.122f },
        { 2.9f, -95.0f, 0.122f }
    };
    hic_manens constans f32 STELLAE_LACINIAE[VII][III] = {
        { 0.75f, 47.0f, 0.110f }, { 2.15f, 50.0f, 0.165f },
        { 1.10f, 88.0f, 0.134f }, { 2.40f, 95.0f, 0.146f },
        { 0.95f, 135.0f, 0.146f }, { 2.20f, 140.0f, 0.152f },
        { 1.55f, 165.0f, 0.122f }
    };
    IncolaAnulus a[V];
             i32 k;
             i32 j;

    heros_pannum(f, HEROIS_CORPUS, P_LAENA, P_LAENA_INTUS, TORSUS, V,
        XX, 0.035f, FALSUM);
    heros_pannum(f, HEROIS_CORPUS, P_COSTAE, P_COSTAE, COLLARE, III,
        XVI, 0.045f, FALSUM);
    _anulos_plagarum(TORSUS, V, a);
    per (k = ZEPHYRUM; k < XIII; k++)
    {
        heros_stellam(f, HEROIS_CORPUS, P_STELLA, a, V,
            STELLAE_TORSI[k][ZEPHYRUM], STELLAE_TORSI[k][I],
            STELLAE_TORSI[k][II], (f32)(k * XIX % XXXVI) - 18.0f,
            NIHIL);
    }
    _anulos_plagarum(LACINIA, V, a);
    per (j = ZEPHYRUM; j < II; j++)
    {
        s32 articulus = (s32)(j ? HEROIS_LACINIA_DEXTRA
            : HEROIS_LACINIA_SINISTRA);
                       f32 s = j ? -1.0f : 1.0f;
        StereometriaVector via[IV];

        heros_pannum(f, articulus, P_LAENA, P_LAENA_INTUS, LACINIA, V,
            XII, 0.035f, j != ZEPHYRUM);
        heros_pannum(f, articulus, P_COSTAE, P_COSTAE, ORA_IMA, III,
            XII, 0.045f, j != ZEPHYRUM);
        per (k = ZEPHYRUM; k < VII; k++)
        {
            heros_stellam(f, articulus, P_STELLA, a, V,
                STELLAE_LACINIAE[k][ZEPHYRUM] + (j ? 0.20f : 0.0f), s
                * STELLAE_LACINIAE[k][I], STELLAE_LACINIAE[k][II],
                (f32)((k + j) * XXIII % XXXVI) - 18.0f, NIHIL);
        }
        /* funiculi cuculli */
        via[ZEPHYRUM]  = _v(s * 0.275f, 2.47f, 0.245f);
        via[I]         = _v(s * 0.270f, 2.33f, 0.345f);
        via[II]        = _v(s * 0.265f, 2.16f, 0.395f);
        via[III]       = _v(s * 0.260f, j ? 1.98f : 1.94f, 0.415f);
        _funiculum(f, HEROIS_CORPUS, via, IV, 0.016f);
        /* clausura tractilis: per oram anticam */
        via[ZEPHYRUM] = _v(s * 0.200f, 2.44f, 0.235f);
        per (k = I; k < IV; k++)
        {
            constans HerosPlaga* p = &TORSUS[k + I < IV ? k + I : IV];

            via[k] = _v(s * p->rx * (f32)sin((f64)(p->ab * GRADUS)),
                p->y, p->z + p->radius_z * (f32)cos((f64)(p->ab
                    * GRADUS)));
        }
        {
                           f32 radii[V];
            StereometriaVector ima[V];

            per (k = ZEPHYRUM; k < V; k++)
            {
                constans HerosPlaga* p = &LACINIA[k];

                radii[k]  = 0.013f;
                ima[k]    = _v(s * p->rx * (f32)sin((f64)(p->ab
                    * GRADUS)), p->y, p->z + p->radius_z
                    * (f32)cos((f64)(p->ab * GRADUS)));
            }
            heros_tubum(f, HEROIS_CORPUS, P_METALLUM, via, radii, IV,
                IV, NIHIL);
            heros_tubum(f, articulus, P_METALLUM, ima, radii, V, IV,
                NIHIL);
        }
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
        { 2.50f, 0.0f, 0.0f, 0.0f }, { 2.47f, 0.130f, 0.150f, 0.0f },
        { 2.34f, 0.225f, 0.235f, 0.0f }, { 2.12f, 0.260f, 0.265f,
            0.0f },
        { 1.88f, 0.265f, 0.265f, 0.0f }, { 1.72f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea INFERIOR[VI] = {
        { 2.10f, 0.0f, 0.0f, 0.0f }, { 2.04f, 0.18f, 0.18f, 0.0f },
        { 1.90f, 0.270f, 0.272f, 0.0f }, { 1.74f, 0.275f, 0.278f,
            0.01f },
        { 1.61f, 0.205f, 0.210f, 0.01f }, { 1.59f, 0.140f, 0.150f,
            0.01f }
    };
    hic_manens constans HerosLinea COSTAE[V] = {
        { 1.63f, 0.150f, 0.155f, 0.01f }, { 1.60f, 0.172f, 0.180f,
            0.01f },
        { 1.52f, 0.160f, 0.168f, 0.01f }, { 1.50f, 0.115f, 0.125f,
            0.01f },
        { 1.56f, 0.0f, 0.0f, 0.01f }
    };
    hic_manens constans HerosLinea PALMA[VI] = {
        { 1.60f, 0.0f, 0.0f, 0.0f }, { 1.56f, 0.080f, 0.090f, 0.0f },
        { 1.48f, 0.082f, 0.105f, 0.01f }, { 1.41f, 0.080f, 0.112f,
            0.02f },
        { 1.36f, 0.066f, 0.098f, 0.02f }, { 1.33f, 0.0f, 0.0f, 0.02f }
    };
    hic_manens constans f32 STELLAE[V][III] = {
        /* t, gradus ab extra, radius */
        { 2.40f, 20.0f, 0.116f }, { 3.30f, -45.0f, 0.122f },
        { 3.20f, 85.0f, 0.116f }, { 2.40f, 5.0f, 0.134f },
        { 2.55f, -75.0f, 0.110f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 x         = s * 0.48f;
    f32 h         = s * 0.43f;
    IncolaAnulus a[VI];
    i32 k;
    i32 j;

    si (quid & HEROS_MANICAE)
    {
        heros_lineas(f, superior, P_LAENA, x, MANICA, VI, XIV, 0.0f,
            &regiones[ZEPHYRUM]);
        heros_lineas(f, superior + I, P_LAENA, x, INFERIOR, VI, XIV,
            0.0f,
            &regiones[I]);
        heros_lineas(f, superior + I, P_COSTAE, x - s * 0.02f, COSTAE,
            V,
            XII, 0.0f, &regiones[II]);
    }
    si (quid & HEROS_MANUS)
    {
        si (quid == HEROS_MANUS)
        {
            heros_cubitum(f, superior + I, P_MANUS, latus);
        }
        heros_lineas(f, manus, P_MANUS, h, PALMA, VI, X, 0.0f,
            &regiones[III]);
        per (j = ZEPHYRUM; j < V; j++)
        {
            /* digiti quattuor et pollex, in manum clausam flexi */
            StereometriaVector via[IV];
                           f32 radii[IV];
                           f32 z = -0.055f + 0.052f * (f32)j;

            per (k = ZEPHYRUM; k < IV; k++)
            {
                radii[k] = k == III ? 0.0f : 0.027f - 0.003f * (f32)k;
            }
            via[ZEPHYRUM]  = _v(h + s * 0.045f, 1.39f, z);
            via[I]         = _v(h + s * 0.055f, 1.32f, z + 0.005f);
            via[II]        = _v(h + s * 0.020f, 1.275f, z + 0.015f);
            via[III]       = _v(h - s * 0.030f, 1.275f, z + 0.018f);
            si (j == IV)
            {
                via[ZEPHYRUM]  = _v(h - s * 0.03f, 1.49f, 0.09f);
                via[I]         = _v(h - s * 0.05f, 1.43f, 0.140f);
                via[II]        = _v(h - s * 0.05f, 1.38f, 0.150f);
                via[III]       = _v(h - s * 0.04f, 1.345f, 0.140f);
            }
            heros_tubum(f, manus, P_MANUS, via, radii, IV, V,
                &regiones[j
                == IV ? V : IV]);
        }
    }
    si (quid & HEROS_MANICAE)
    {
        per (k = ZEPHYRUM; k < V; k++)
        {
            constans HerosLinea* l = k < III ? MANICA : INFERIOR;

            per (j = ZEPHYRUM; j < VI; j++)
            {
                a[j] = heros_anulus(x, l[j].y, l[j].z, l[j].rx,
                    l[j].radius_z);
            }
            heros_stellam(f, k < III ? superior : superior + I,
                P_STELLA, a,
                VI, STELLAE[k][ZEPHYRUM], s * (90.0f + STELLAE[k][I]),
                STELLAE[k][II], (f32)(k * XXIX % XXXVI) - 18.0f, NIHIL);
        }
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.56f, 0.0f, 0.0f, 0.0f }, { 1.50f, 0.170f, 0.29f, 0.0f },
        { 1.32f, 0.225f, 0.355f, 0.0f }, { 0.98f, 0.280f, 0.350f,
            0.0f },
        { 0.76f, 0.255f, 0.290f, 0.0f }, { 0.60f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VII] = {
        { 1.00f, 0.0f, 0.0f, 0.0f }, { 0.94f, 0.23f, 0.27f, 0.0f },
        { 0.76f, 0.302f, 0.336f, 0.0f }, { 0.52f, 0.322f, 0.335f,
            0.01f },
        { 0.38f, 0.285f, 0.295f, 0.01f }, { 0.30f, 0.180f, 0.190f,
            0.01f },
        { 0.30f, 0.110f, 0.120f, 0.0f }
    };
    hic_manens constans HerosLinea ORA[III] = {
        { 0.315f, 0.160f, 0.170f, 0.01f }, { 0.285f, 0.178f, 0.190f,
            0.01f },
        { 0.255f, 0.140f, 0.150f, 0.01f }
    };
    hic_manens constans HerosLinea PILUS[III] = {
        { 0.32f, 0.110f, 0.120f, 0.0f }, { 0.18f, 0.105f, 0.120f,
            0.0f },
        { 0.10f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CALCEUS[VI] = {
        { 0.225f, 0.085f, 0.105f, -0.01f }, { 0.230f, 0.125f, 0.150f,
            0.0f },
        { 0.185f, 0.140f, 0.205f, 0.05f }, { 0.135f, 0.152f, 0.262f,
            0.10f },
        { 0.075f, 0.158f, 0.275f, 0.11f }, { 0.060f, 0.0f, 0.0f, 0.11f }
    };
    hic_manens constans HerosLinea SOLEA[V] = {
        { 0.085f, 0.0f, 0.0f, 0.11f }, { 0.080f, 0.172f, 0.290f,
            0.11f },
        { 0.040f, 0.176f, 0.295f, 0.11f }, { 0.0f, 0.170f, 0.288f,
            0.11f },
        { 0.0f, 0.0f, 0.0f, 0.11f }
    };
    s32 femur  = (s32)(HEROIS_CRUS_SINISTRUM + latus);
    s32 tibia  = (s32)(HEROIS_TIBIA_SINISTRA + latus);
    s32 pes    = (s32)(HEROIS_PES_SINISTER + latus);
    f32 s      = latus ? -1.0f : 1.0f;
    f32 x      = s * 0.285f;
    f32 p      = s * 0.255f;
    i32 k;
    i32 j;

    heros_lineas(f, femur, P_BRACAE, x, FEMUR, VI, XIV, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, tibia, P_BRACAE, x, TIBIA, VII, XIV, 0.0f,
        &regiones[I]);
    heros_lineas(f, tibia, P_LIMBUS, p, ORA, III, XIV, 0.03f,
        &regiones[II]);
    heros_lineas(f, tibia, P_MANUS, p, PILUS, III, X, 0.0f,
        &regiones[III]);
    heros_lineas(f, pes, P_CALCEUS, p, CALCEUS, VI, XIV, 0.0f,
        &regiones[IV]);
    heros_lineas(f, pes, P_SOLEA, p, SOLEA, V, XIV, 0.0f, &regiones[V]);
    /* ligulae: transversae duae et nodus cum laqueis */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 y = 0.215f - 0.030f * (f32)k;
        f32 z = 0.165f + 0.060f * (f32)k;

        heros_capsam(f, pes, P_FUNICULUS, p, y, z, 0.075f, 0.013f,
            0.014f);
        per (j = ZEPHYRUM; j < II; j++)
        {
            StereometriaVector via[IV];
                           f32 radii[IV];
                           f32 q = k ? -1.0f : 1.0f;
                           i32 l;

            per (l = ZEPHYRUM; l < IV; l++)
            {
                radii[l] = 0.014f;
            }
            via[ZEPHYRUM]  = _v(p, 0.235f, 0.175f);
            via[I]         = _v(p + q * 0.075f, j ? 0.235f : 0.280f,
                0.200f);
            via[II]        = _v(p + q * 0.130f, j ? 0.205f : 0.245f,
                0.215f);
            via[III]       = _v(p + q * 0.140f, j ? 0.175f : 0.215f,
                0.225f);
            heros_tubum(f, pes, P_FUNICULUS, via, radii, IV, IV,
                &regiones[VI]);
        }
    }
}

/* cauda sub laena latet, sub ora eius exit et ad solum curvatur */
interior vacuum
_caudam (
    IncolaFabrica* f)
{
    hic_manens constans f32 CAUDA[IX][III] = {
        /* y, z, radius */
        { 1.22f, -0.32f, 0.0f }, { 1.14f, -0.36f, 0.150f },
        { 0.94f, -0.47f, 0.215f }, { 0.74f, -0.64f, 0.250f },
        { 0.54f, -0.84f, 0.255f }, { 0.37f, -1.04f, 0.225f },
        { 0.27f, -1.22f, 0.165f }, { 0.25f, -1.36f, 0.085f },
        { 0.26f, -1.43f, 0.0f }
    };
    IncolaAnulus a[IX];
             i32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
              constans f32* ab = CAUDA[k ? k - I : k];
              constans f32* ad = CAUDA[k + I < IX ? k + I : k];
        StereometriaVector  t = stereometria_normalizare(_v(0.0f,
            ad[ZEPHYRUM] - ab[ZEPHYRUM], ad[I] - ab[I]));
        f32 r = CAUDA[k][II];

        a[k].centrum  = _v(0.0f, CAUDA[k][ZEPHYRUM], CAUDA[k][I]);
        a[k].u        = _v(r, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, -t.z * r, t.y * r);
        a[k].dentes   = r > 0.0f ? 0.07f : 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAUDA_APEX, P_CAUDA, a, IX, XIV,
        -180.0f, 180.0f, NIHIL);
}


/* ==================================================
 * Virga
 * ================================================== */

interior vacuum
_virgam (
    IncolaFabrica* f)
{
    hic_manens constans f32 VIRGA[VI][II] = {
        /* longitudo a manu, radius */
        { -0.115f, 0.0f }, { -0.11f, 0.024f }, { 0.08f, 0.023f },
        { 0.40f, 0.018f }, { HEROIS_VIRGAE_LONGITUDO, 0.013f },
        { HEROIS_VIRGAE_LONGITUDO + 0.005f, 0.0f }
    };
    StereometriaVector o = heros_articuli_locus(HEROIS_BACULUM);
    StereometriaVector c = heros_articuli_locus(HEROIS_SCINTILLA);
    StereometriaVector via[VI];
                   f32 radii[VI];
                   i32 k;
                   i32 j;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        via[k]    = _v(o.x, o.y - VIRGA[k][ZEPHYRUM], o.z);
        radii[k]  = VIRGA[k][I];
    }
    heros_tubum(f, HEROIS_BACULUM, P_VIRGA, via, radii, VI, VI, NIHIL);
    heros_globum(f, HEROIS_BACULUM, P_CUSPIS, c.x, c.y, c.z, 0.020f,
        0.026f, 0.020f, VI, NIHIL);
    /* stella coruscans: fusi tres decussati */
    per (k = ZEPHYRUM; k < III; k++)
    {
              IncolaAnulus a[III];
                       f32 l = k == ZEPHYRUM ? 0.40f : 0.32f;
        StereometriaVector w = k == ZEPHYRUM ? _v(0.0f, 1.0f, 0.0f)
            : k == I ? _v(1.0f, 0.0f, 0.0f) : _v(0.0f, 0.0f, 1.0f);
        StereometriaVector u = k == ZEPHYRUM ? _v(1.0f, 0.0f, 0.0f)
            : _v(0.0f, 1.0f, 0.0f);

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 r = j == I ? 0.080f : 0.0f;

            a[j].centrum  = stereometria_addere(c, stereometria_scalare(
                w, l * (1.0f - (f32)j)));
            a[j].u        = stereometria_scalare(u, r);
            a[j].v        = stereometria_scalare(stereometria_crux(w,
                u), r);
            a[j].dentes   = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_SCINTILLA, P_SCINTILLA, a, III,
            IV, -180.0f, 180.0f, NIHIL);
    }
}


/* ==================================================
 * Exposita
 * ================================================== */

Statua*
heros_procyon (
    Piscina* piscina)
{
    IncolaFabrica* f = incola_fabrica_creare(piscina, _pingere, NIHIL);
      IncolaRegio  regiones[XIV];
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
    _perspicilla(f);
    _petasum(f);
    _truncum(f);
    _laenam(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(f, k, HEROS_MANICAE | HEROS_MANUS,
            regiones);
        _crus(f, k, regiones + VI);
    }
    _caudam(f);
    _virgam(f);
    statua = incola_fabrica_finire(f, m.scala);
    si (statua)
    {
        /* quies: virga et stella eius latent; cycli eas dant */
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

hic_manens constans HerosPars PARTES[] = {
    { "caput", _caput, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "perspicilla", _perspicilla, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pilleus", _petasum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestis", _laenam, HEROIS_PROCYONIS_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _caudam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "baculum", _virgam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "procyon", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_procyonis_genus (vacuum)
{
    redde &GENUS;
}
