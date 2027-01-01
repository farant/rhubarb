/* heros_alopex.c - vide heros_alopex.h
 *
 * Mensurae ex tabula Francisci (frons, obliquus, latus, tergum), et
 * colores eius. Omnes partes in corpore COMMUNI scribuntur
 * (heros_articuli_locus); caput maius e plagula venit. */

#include "heros_alopex.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define ULTRA        20.0f
#define OCULUS_X     0.205f
#define OCULUS_Y     2.975f
#define VILLORUM     XXXIII    /* columnae villorum maximae */
#define LORI_PUNCTA  X
#define LORI_FLEXUS  VI        /* abhinc in lacinia */

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_NASUS, P_OCULUS, P_AURIS,
    P_AURIS_INTUS, P_PILUS, P_CAUDA,
    P_PAENULA, P_PAENULAE_INTUS, P_CUCULLUS, P_CUCULLUS_SURSUM,
        P_MANICA, P_VILLUS, P_ZONA,
    P_LANA, P_GLOBULUS, P_CHIROTHECA,
    P_FOCALE, P_FOCALIS_FINIS, P_FIMBRIA,
    P_ARMILLA, P_VITRUM, P_LORUM_VITRI,
    P_PERA, P_OPERCULUM, P_LORUM, P_AES,
    P_CALIGA, P_CALCEUS, P_SOLEA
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

/* pars fracta, semper 0 .. 1 */
interior f32
_fractum (
    f32 x)
{
    redde x - (f32)floor((f64)x);
}


/* ==================================================
 * Pictores
 * ================================================== */

interior vacuum
_album (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 236.0f, 233.0f, 226.0f, 1.0f + (lux - 1.0f)
        * 0.6f);
}

interior vacuum
_carbonem (
     i8* rgb,
    f32  lux)
{
    heros_tingere(rgb, 64.0f, 61.0f, 62.0f, lux);
}

/* facies alba; circa oculos et in media fronte umbra; occiput nigrum */
interior vacuum
_faciem_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    StereometriaVector q       = t->locus;
                   f32 tremor  = ((f32)heros_sors(t->x, t->y / III,
                       XVII) / 255.0f - 0.5f) * 0.08f;
                   f32 lux  = heros_pili(t->x, t->y, V);
                   f32 a    = _modulus(q.x);
                   f32 dx   = a - OCULUS_X;
                   f32 dy   = q.y - OCULUS_Y;
                   f32 os   = 2.772f + a * a * 1.6f;

    si (genus == P_ROSTRUM && q.z > 0.32f)
    {
        si (   (a < 0.115f && _modulus(q.y - os) < 0.012f)
            || (a < 0.012f && q.y > os
            && q.y < 2.86f && q.z > 0.50f))
        {
            heros_tingere(rgb, 92.0f, 78.0f, 76.0f, 1.0f);
            redde;
        }
        _album(rgb, q.y < os ? 0.88f : 1.0f + (lux - 1.0f) * 0.4f);
        redde;
    }
    si (q.z < -0.10f + tremor && q.y > 2.72f + tremor)
    {
        _carbonem(rgb, lux);
        redde;
    }
    si (   q.z > 0.0f && dx * dx / 0.050f + dy * dy / 0.0175f < 1.0f
        + tremor * 4.0f)
    {
        heros_tingere(rgb, 108.0f, 104.0f, 104.0f, lux);
        redde;
    }
    si (   q.z > 0.0f && q.y > 3.03f && q.y < 3.24f && a < 0.060f
        + tremor)
    {
        heros_tingere(rgb, 150.0f, 146.0f, 144.0f, lux);
        redde;
    }
    _album(rgb, q.y < 2.66f ? lux * 0.90f : lux);
}

interior vacuum
_oculum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y - t->altitudo / II;
    s32 d = x * x + y * y;

    si ((x == -I || x == ZEPHYRUM) && (y == -II || y == -I))
    {
        heros_tingere(rgb, 252.0f, 250.0f, 246.0f, 1.0f);
        redde;
    }
    si (d > V && d <= XVI)
    {
        heros_tingere(rgb, 120.0f, 92.0f, 58.0f, y > ZEPHYRUM ? 1.2f
            : 0.8f);
        redde;
    }
    heros_tingere(rgb, 20.0f, 18.0f, 20.0f, 1.0f);
}

/* rhombi suti: @u circuitus, @y altitudo, in texellis */
interior vacuum
_acu_pingere (
     i8* rgb,
    f32  u,
    f32  y,
    f32  lux)
{
    f32 a = _modulus(_fractum((u + y) / 12.0f) - 0.5f) * 2.0f;
    f32 b = _modulus(_fractum((u - y) / 12.0f) - 0.5f) * 2.0f;
    f32 m = a > b ? a : b;

    /* sutura depressa, medium rhombi tumidum */
    lux *= m > 0.90f ? 0.66f : m > 0.68f ? 0.93f : m < 0.34f ? 1.10f
        : 1.02f;
    heros_tingere(rgb, 126.0f, 123.0f, 88.0f, lux);
}

/* funes contorti inter costas */
interior vacuum
_lanam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 u    = (f32)atan2((f64)t->locus.x, (f64)t->locus.z) * 16.0f;
    f32 y    = t->locus.y * INCOLA_DENSITAS;
    f32 c    = (_fractum(u / 8.0f + 0.5f) - 0.5f) * 8.0f;
    f32 lux  = heros_granum(t->x, t->y, XI);
    f32 funis;

    si (t->locus.z < -0.05f)
    {
        /* a tergo sub paenula: per fissuram caudae ne luceat */
        heros_tingere(rgb, 96.0f, 92.0f, 70.0f, lux * 0.8f);
        redde;
    }
    si (t->locus.y < 1.235f)
    {
        /* ora costata */
        lux *= t->x & I ? 0.82f : 1.04f;
    }
    alioquin si (_modulus(c) > 3.0f)
    {
        lux *= 0.76f;
    }
    alioquin
    {
        funis  = _fractum((y + _modulus(c) * 1.3f) / 5.0f);
        lux    *= funis < 0.28f ? 0.80f : funis < 0.7f ? 1.10f : 1.0f;
    }
    heros_tingere(rgb, 224.0f, 138.0f, 138.0f, lux);
}

interior vacuum
_vestem_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    StereometriaVector q    = t->locus;
                   f32 lux  = heros_granum(t->x, t->y, genus);

    commutatio (genus)
    {
        casus P_PAENULA:
            _acu_pingere(rgb, (f32)atan2((f64)q.x, (f64)q.z) * 25.0f,
                q.y * INCOLA_DENSITAS, lux);
            redde;
        casus P_MANICA:
            _acu_pingere(rgb, (f32)atan2((f64)(_modulus(q.x) - 0.42f),
                (f64)q.z) * 8.75f, q.y * INCOLA_DENSITAS, lux);
            redde;
        casus P_CUCULLUS:
            /* a tergo spectatus */
            _acu_pingere(rgb, q.x * INCOLA_DENSITAS, q.y
                * INCOLA_DENSITAS, lux);
            redde;
        casus P_CUCULLUS_SURSUM:
            si (q.z < -0.36f)
            {
                _acu_pingere(rgb, q.x * INCOLA_DENSITAS, q.y
                    * INCOLA_DENSITAS, lux);
                redde;
            }
            _acu_pingere(rgb, (f32)atan2((f64)q.x, (f64)(q.y - 3.0f))
                * 28.65f, q.z * INCOLA_DENSITAS, lux);
            redde;
        casus P_ZONA:
            /* clausura metallica ad oram */
            lux *= t->y & I ? 0.70f : 1.25f;
            heros_tingere(rgb, 78.0f, 76.0f, 66.0f, lux);
            redde;
        casus P_VILLUS:
        {
            /* cirri molles: pili trans oram iacent */
            i32 k = heros_sors(t->y, (t->x + (s32)(heros_sors(t->y, I,
                XXXI) % V) + 1024) / V, XXIX);

            heros_tingere(rgb, 124.0f, 112.0f, 92.0f, lux * (k < LXX
                ? 0.86f : k < CC ? 1.0f : 1.13f));
            redde;
        }
        casus P_LANA:
            _lanam_pingere(t, rgb);
            redde;
        casus P_CHIROTHECA:
            lux *= (t->x + t->y / II) & I ? 0.84f : 1.16f;
            heros_tingere(rgb, 40.0f, 39.0f, 43.0f, lux);
            redde;
        casus P_FOCALE:
        {
            /* virgae circa collum, obliquae */
            f32 s = (f32)atan2((f64)q.x, (f64)q.z) / (46.0f * GRADUS)
                + q.y * 1.3f + (q.y > 2.585f ? 0.34f : 0.0f);

            lux *= (i32)(t->y + 4096) % III == ZEPHYRUM ? 0.90f : 1.02f;
            si (_fractum(s) < 0.5f)
            {
                heros_tingere(rgb, 70.0f, 69.0f, 73.0f, lux);
                redde;
            }
            heros_tingere(rgb, 238.0f, 138.0f, 126.0f, lux);
            redde;
        }
        casus P_FOCALIS_FINIS:
            lux *= (i32)(t->x + 4096) % III == ZEPHYRUM ? 0.90f : 1.02f;
            si (_fractum((q.y - 0.96f) / 0.34f) > 0.5f)
            {
                heros_tingere(rgb, 70.0f, 69.0f, 73.0f, lux);
                redde;
            }
            heros_tingere(rgb, 238.0f, 138.0f, 126.0f, lux);
            redde;
        casus P_FIMBRIA:
            heros_tingere(rgb, 226.0f, 124.0f, 114.0f, lux);
            redde;
        ordinarius:   /* P_PAENULAE_INTUS */
            heros_tingere(rgb, 96.0f, 92.0f, 70.0f, lux);
            redde;
    }
}

interior vacuum
_corium_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    s32 x = t->x < ZEPHYRUM ? -t->x - I : t->x;
    s32 y = t->y;
    f32 lux   = heros_granum(x, y, genus) * (heros_sors(t->x / IV, y
        / III, XXXVII) < XL ? 0.93f : 1.0f);
    s32 ora   = t->latitudo / II - x;

    si (genus == P_LORUM)
    {
        heros_tingere(rgb, 132.0f, 78.0f, 52.0f, lux);
        redde;
    }
    si (ora <= I || y == ZEPHYRUM || y >= t->altitudo - I)
    {
        lux *= 0.70f;
    }
    alioquin si (   genus == P_OPERCULUM && (ora == III || y
                 == t->altitudo - III) && (x + y) % III)
    {
        /* sutura */
        lux *= 1.35f;
    }
    heros_tingere(rgb, 158.0f, 96.0f, 64.0f, genus == P_PERA ? lux
        * 0.90f : lux);
}

/* ligulae in tibia ante decussatae */
interior vacuum
_caligam_pingere (
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 x    = _modulus(_modulus(t->locus.x) - 0.225f);
    f32 y    = t->locus.y;
    f32 lux  = heros_granum(t->x, t->y, genus);

    si (genus == P_SOLEA)
    {
        heros_tingere(rgb, 30.0f, 29.0f, 29.0f, t->x & II ? lux
            : lux * 0.6f);
        redde;
    }
    si (t->locus.z > 0.05f && y > 0.17f && y < 0.700f && x < 0.085f)
    {
        f32 s = _fractum(y / 0.088f);
        f32 d = _modulus(_modulus(s - 0.5f) * 2.0f - x / 0.075f);

        si (x > 0.060f && s > 0.35f && s < 0.65f)
        {
            heros_tingere(rgb, 168.0f, 160.0f, 142.0f, lux);
            redde;
        }
        si (d < 0.22f && x < 0.075f)
        {
            heros_tingere(rgb, 98.0f, 95.0f, 90.0f, lux);
            redde;
        }
        heros_tingere(rgb, 30.0f, 30.0f, 32.0f, lux);
        redde;
    }
    si (genus == P_CALCEUS && _modulus(t->locus.z - 0.215f) < 0.012f)
    {
        lux *= 1.7f;
    }
    si (   genus == P_CALCEUS && t->locus.z > 0.26f && y > 0.13f && x
        < 0.06f)
    {
        lux *= 1.6f;
    }
    si (   genus == P_CALIGA && x * x + t->locus.z * t->locus.z < 0.019f
        && y > 0.64f)
    {
        /* os caligae ab intus */
        lux *= 0.45f;
    }
    alioquin si (y > 0.690f)
    {
        lux *= 1.3f;
    }
    heros_tingere(rgb, 47.0f, 46.0f, 48.0f, lux);
}

interior vacuum
_pingere (
            constans vacuum* ctx,
                        i32  genus,
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 lux = heros_pili(t->x, t->y, genus);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_CALVA:
        casus P_ROSTRUM:
            _faciem_pingere(genus, t, rgb);
            redde;
        casus P_NASUS:
            heros_tingere(rgb, 26.0f, 23.0f, 25.0f, t->y < t->altitudo
                / III && t->x < I && t->x > -IV ? 2.6f : 1.0f);
            redde;
        casus P_OCULUS:
            _oculum_pingere(t, rgb);
            redde;
        casus P_AURIS:
        casus P_PILUS:
            _carbonem(rgb, lux);
            redde;
        casus P_AURIS_INTUS:
            /* ora obscura, villi pallidi */
            si (   t->x <= -t->latitudo / II || t->x >= t->latitudo / II
                - I)
            {
                _carbonem(rgb, lux);
                redde;
            }
            heros_tingere(rgb, 208.0f, 196.0f, 190.0f, lux);
            redde;
        casus P_CAUDA:
        {
            f32 limen = 0.80f + ((f32)heros_sors(t->x / II, ZEPHYRUM,
                LXI) / 255.0f - 0.5f) * 0.34f;

            si (t->locus.y < limen)
            {
                _album(rgb, lux);
                redde;
            }
            _carbonem(rgb, lux);
            redde;
        }
        casus P_GLOBULUS:
            heros_tingere(rgb, 46.0f, 40.0f, 38.0f, t->y < t->altitudo
                / III ? 1.7f : 1.0f);
            redde;
        casus P_ARMILLA:
            heros_tingere(rgb, 176.0f, 154.0f, 112.0f, heros_granum(
                t->x, t->y, genus));
            redde;
        casus P_LORUM_VITRI:
            heros_tingere(rgb, 128.0f, 110.0f, 80.0f, t->y & I ? 0.9f
                : 1.1f);
            redde;
        casus P_VITRUM:
        {
            /* lumen obliquum in vitro */
            f32 s = t->locus.x + (t->locus.y - OCULUS_Y) * 0.8f
                - (t->locus.x > 0.0f ? OCULUS_X : -OCULUS_X);

            heros_tingere(rgb, 46.0f, 47.0f, 42.0f, _modulus(s + 0.045f)
                < 0.016f ? 2.1f : t->locus.y
                > OCULUS_Y ? 0.85f : 1.15f);
            redde;
        }
        casus P_AES:
            heros_tingere(rgb, 190.0f, 158.0f, 96.0f, heros_granum(t->x,
                t->y, genus));
            redde;
        casus P_PERA:
        casus P_OPERCULUM:
        casus P_LORUM:
            _corium_pingere(genus, t, rgb);
            redde;
        casus P_CALIGA:
        casus P_CALCEUS:
        casus P_SOLEA:
            _caligam_pingere(genus, t, rgb);
            redde;
        ordinarius:
            _vestem_pingere(genus, t, rgb);
            redde;
    }
}


/* ==================================================
 * Villi
 * ================================================== */

/* ordo villorum pendentium: radix, tumor, cuspides */
nomen structura {
    f32 y;
    f32 z;
    f32 rx;
    f32 radius_z;
} Corona;

/* Corona dentata: columnae impares in cuspidem descendunt, pares inter
 * eas recedunt. Anguli a fronte, gradus */
interior vacuum
_villos (
       IncolaFabrica* f,
                 s32  articulus,
                 i32  genus,
     constans Corona* corona,
                 i32  columnae,
                 f32  ab,
                 f32  ad)
{
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = III;
    c.columnae  = columnae;
    per (o = ZEPHYRUM; o < III; o++)
    {
        c.centra[o] = _v(0.0f, corona[ZEPHYRUM].y, corona[ZEPHYRUM].z);
        per (k = ZEPHYRUM; k < columnae; k++)
        {
            f32 a  = (ab + (ad - ab) * (f32)k / (f32)(columnae - I))
                * GRADUS;
            f32 y   = corona[o].y;
            f32 z   = corona[o].z;
            f32 rx   = corona[o].rx;
            f32 r_z  = corona[o].radius_z;

            si (o == II && k % II == ZEPHYRUM)
            {
                /* recessus inter cuspides */
                y = corona[I].y + (corona[II].y
                    - corona[I].y) * 0.48f;
                z = corona[I].z + (corona[II].z
                    - corona[I].z) * 0.48f;
                rx = corona[I].rx * 0.97f;
                r_z = corona[I].radius_z * 0.97f;
            }
            alioquin si (o == II)
            {
                /* cuspides inaequales */
                y += (f32)((k * XI + III) % VII) * 0.018f
                    - 0.054f;
            }
            c.puncta[o][k] = _v(rx * (f32)sin((f64)a), y, z + r_z
                * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, NIHIL);
}


/* ==================================================
 * Caput
 * ================================================== */

interior vacuum
_rostrum (
    IncolaFabrica* f)
{
    hic_manens constans f32 ROSTRUM[VII][IV] = {
        /* z, rx, ry, y */
        { 0.22f, 0.300f, 0.200f, 2.815f },
        { 0.40f, 0.205f, 0.150f, 2.815f },
        { 0.49f, 0.155f, 0.120f, 2.820f },
        { 0.56f, 0.120f, 0.098f, 2.825f },
        { 0.61f, 0.086f, 0.074f, 2.832f },
        { 0.635f, 0.050f, 0.046f, 2.835f }, { 0.64f, 0.0f, 0.0f,
            2.835f }
    };
    IncolaAnulus a[VII];
             i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k].centrum  = _v(0.0f, ROSTRUM[k][III], ROSTRUM[k][ZEPHYRUM]);
        a[k].u        = _v(ROSTRUM[k][I], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, ROSTRUM[k][II], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CAPUT, P_ROSTRUM, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    heros_globum(f, HEROIS_CAPUT, P_NASUS, 0.0f, 2.878f, 0.622f, 0.060f,
        0.044f, 0.044f, VIII, NIHIL);
}

/* concha antica pallida, tergum nigrum; apex rotundior quam vulpis */
interior vacuum
_aurem (
    IncolaFabrica* f,
              f32  s)
{
    hic_manens constans f32 AURIS[V][IV] = {
        /* y, x, dimidia latitudo, profunditas */
        { 3.10f, 0.285f, 0.120f, 0.065f }, { 3.24f, 0.335f, 0.160f,
            0.085f },
        { 3.37f, 0.380f, 0.132f, 0.062f }, { 3.47f, 0.410f, 0.078f,
            0.036f },
        { 3.53f, 0.425f, 0.0f, 0.0f }
    };
    s32 articulus = (s32)(s > 0.0f ? HEROIS_AURIS_SINISTRA
        : HEROIS_AURIS_DEXTRA);
    IncolaCancellus c;
                i32 o;
                i32 k;
                i32 l;

    per (l = ZEPHYRUM; l < II; l++)
    {
        /* l 0: tergum et margo; l I: concha */
        c.ordines   = V;
        c.columnae  = l ? V : VII;
        per (o = ZEPHYRUM; o < V; o++)
        {
            f32 y = AURIS[o][ZEPHYRUM];
            f32 x = s * AURIS[o][I];
            f32 r = AURIS[o][II];
            f32 z = AURIS[o][III];

            c.centra[o] = _v(x, y, l ? -ULTRA : 0.02f);
            per (k = ZEPHYRUM; k < c.columnae; k++)
            {
                f32 m = l ? ((f32)k - 2.0f) * 0.5f : 0.0f;
                f32 h = m * 0.74f * r;
                f32 q = 0.030f - 0.75f * z * (1.0f - m * m);

                si (!l)
                {
                    f32 g = (-125.0f + (f32)k * 250.0f / 6.0f)
                        * GRADUS;

                    h = r * (f32)sin((f64)g) * 1.05f;
                    q = 0.010f - z * (f32)cos((f64)g);
                    si (k == ZEPHYRUM || k == VI)
                    {
                        h = r * 0.70f * (k ? 1.0f : -1.0f);
                        q = 0.040f;
                    }
                }
                c.puncta[o][k] = _v(x + h * 0.94f, y, q - s * h
                    * 0.34f);
            }
        }
        incola_fabrica_cancellum(f, articulus, l ? P_AURIS_INTUS
            : P_AURIS, &c, NIHIL);
    }
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea CALVA[X] = {
        { 3.37f, 0.0f, 0.0f, 0.0f }, { 3.33f, 0.22f, 0.20f, 0.01f },
        { 3.24f, 0.370f, 0.33f, 0.03f }, { 3.10f, 0.460f, 0.39f,
            0.04f },
        { 2.96f, 0.495f, 0.41f, 0.05f }, { 2.82f, 0.485f, 0.39f,
            0.05f },
        { 2.70f, 0.430f, 0.35f, 0.04f }, { 2.60f, 0.33f, 0.28f, 0.02f },
        { 2.48f, 0.24f, 0.23f, 0.0f }, { 2.36f, 0.21f, 0.21f, 0.0f }
    };
    /* tempora, genae, gula: quisque ordo sub priore exit */
    hic_manens constans Corona CORONAE[IV][III] = {
        { { 3.20f, 0.03f, 0.390f, 0.345f }, { 3.08f, 0.04f, 0.500f,
            0.405f },
            { 2.94f, 0.02f, 0.590f, 0.440f } },
        { { 3.02f, 0.04f, 0.470f, 0.390f }, { 2.90f, 0.05f, 0.545f,
            0.420f },
            { 2.76f, 0.03f, 0.625f, 0.455f } },
        { { 2.86f, 0.05f, 0.470f, 0.380f }, { 2.77f, 0.05f, 0.520f,
            0.415f },
            { 2.63f, 0.07f, 0.525f, 0.470f } },
        /* vertex */
        { { 3.36f, 0.0f, 0.080f, 0.080f }, { 3.31f, 0.02f, 0.300f,
            0.270f },
            { 3.18f, 0.02f, 0.450f, 0.390f } }
    };
    hic_manens constans f32 ANGULI[IV][II] = {
        { 52.0f, 308.0f }, { 42.0f, 318.0f }, { 0.0f, 360.0f },
        { 60.0f, 300.0f }
    };
    IncolaRegio oculus;
            i32 k;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    heros_lineas(f, HEROIS_CAPUT, P_CALVA, 0.0f, CALVA, X, XX, 0.02f,
        NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _villos(f, HEROIS_CAPUT, P_CALVA, CORONAE[k], k == II
            ? VILLORUM : XXXI, ANGULI[k][ZEPHYRUM], ANGULI[k][I]);
    }
    _rostrum(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        incola_fabrica_cardinem_ponere(f, (s32)(HEROIS_OCULUS_SINISTER
            + k), _v(s * OCULUS_X, OCULUS_Y, 0.430f));
        incola_fabrica_globum(f, (s32)(HEROIS_OCULUS_SINISTER + k),
            P_OCULUS, _v(s * OCULUS_X, OCULUS_Y, 0.428f), _v(0.072f,
                0.0f, -s * 0.032f), _v(0.0f, 0.078f, 0.0f), _v(s
                    * 0.020f, 0.0f, 0.040f), X, &oculus);
        _aurem(f, s);
    }
}

/* vitra oblonga in armilla fulva; lorum in villos intrat */
interior vacuum
_perspicilla (
    IncolaFabrica* f)
{
    hic_manens constans f32 MARGO[VI][II] = {
        /* radius (pars), z */
        { 0.76f, -0.08f }, { 1.00f, -0.06f }, { 1.08f, 0.015f },
        { 1.02f, 0.050f }, { 0.85f, 0.050f }, { 0.82f, 0.022f }
    };
    IncolaAnulus a[VI];
             i32 k;
             i32 j;

    per (j = ZEPHYRUM; j < II; j++)
    {
                       f32 s = j ? -1.0f : 1.0f;
        StereometriaVector w = stereometria_normalizare(_v(s * 0.26f,
            0.0f, 1.0f));
        StereometriaVector medium = _v(s * OCULUS_X, OCULUS_Y, 0.485f);

        per (k = ZEPHYRUM; k < VI; k++)
        {
            a[k].centrum = stereometria_addere(medium,
                stereometria_scalare(w, MARGO[k][I]));
            a[k].u = stereometria_scalare(_v(w.z, 0.0f, -w.x), 0.156f
                * MARGO[k][ZEPHYRUM]);
            a[k].v       = _v(0.0f, 0.116f * MARGO[k][ZEPHYRUM], 0.0f);
            a[k].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_ARMILLA, a, VI,
            XVI, -180.0f, 180.0f, NIHIL);
        per (k = ZEPHYRUM; k < III; k++)
        {
            f32 r = 0.84f * (1.0f - (f32)k * 0.5f);

            a[k].centrum = stereometria_addere(medium,
                stereometria_scalare(w, 0.020f + 0.012f * (f32)k));
            a[k].u = stereometria_scalare(_v(w.z, 0.0f, -w.x), 0.156f
                * r);
            a[k].v       = _v(0.0f, 0.116f * r, 0.0f);
            a[k].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_VITRUM, a, III,
            XVI, -180.0f, 180.0f, NIHIL);
        heros_capsam(f, HEROIS_PERSPICILLA, P_ARMILLA, s * 0.405f,
            OCULUS_Y, 0.345f, 0.040f, 0.030f, 0.045f);
    }
    heros_capsam(f, HEROIS_PERSPICILLA, P_ARMILLA, 0.0f, OCULUS_Y
        + 0.030f, 0.520f, 0.062f, 0.015f, 0.016f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 r = k == ZEPHYRUM || k == III ? 1.00f : 1.10f;

        a[k] = heros_anulus(0.0f, k < II ? OCULUS_Y + 0.034f : OCULUS_Y
            - 0.034f, 0.05f, 0.495f * r, 0.41f * r);
    }
    incola_fabrica_anulos(f, HEROIS_PERSPICILLA, P_LORUM_VITRI, a, IV,
        XX, 44.0f, 316.0f, NIHIL);
}


/* ==================================================
 * Corpus et vestes
 * ================================================== */

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea LANA[VIII] = {
        { 2.52f, 0.22f, 0.21f, 0.0f }, { 2.42f, 0.33f, 0.27f, 0.0f },
        { 2.15f, 0.370f, 0.315f, 0.01f }, { 1.80f, 0.375f, 0.330f,
            0.02f },
        { 1.50f, 0.395f, 0.345f, 0.02f }, { 1.26f, 0.410f, 0.355f,
            0.01f },
        { 1.17f, 0.400f, 0.345f, 0.01f }, { 1.17f, 0.20f, 0.18f, 0.01f }
    };
    hic_manens constans HerosLinea PELVIS[III] = {
        { 1.30f, 0.340f, 0.285f, 0.0f }, { 1.14f, 0.310f, 0.255f,
            0.0f },
        { 1.06f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans f32 GLOBULI[VI][II] = {
        /* y, z */
        { 2.290f, 0.315f }, { 2.095f, 0.334f }, { 1.900f, 0.350f },
        { 1.705f, 0.361f }, { 1.510f, 0.370f }, { 1.315f, 0.370f }
    };
    IncolaRegio regio;
            i32 k;

    heros_lineas(f, HEROIS_CORPUS, P_LANA, 0.0f, LANA, VIII, XVI, 0.0f,
        NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_PILUS, 0.0f, PELVIS, III, XIV,
        0.0f, NIHIL);
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < VI; k++)
    {
        heros_bullam(f, HEROIS_CORPUS, P_GLOBULUS, _v(0.0f,
            GLOBULI[k][ZEPHYRUM], GLOBULI[k][I]), _v(0.0f, 0.0f, 1.0f),
            0.042f, &regio);
    }
}

/* ora antica metallica: taenia per puncta plagae */
interior vacuum
_zonam (
         IncolaFabrica* f,
                   s32  articulus,
    constans HerosPlaga* p,
                   i32  numerus,
                   f32  s)
{
    StereometriaVector via[VIII];
    StereometriaVector normae[VIII];
                   i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 a = (p[k].ab + 1.0f) * GRADUS;

        via[k] = _v(s * p[k].rx * 1.005f * (f32)sin((f64)a), p[k].y,
            p[k].z + p[k].radius_z * 1.005f * (f32)cos((f64)a));
        normae[k] = _v(s * (f32)sin((f64)a), 0.0f, (f32)cos((f64)a));
    }
    heros_taeniam(f, articulus, P_ZONA, via, normae, numerus, 0.016f,
        0.010f);
}

interior vacuum
_paenulam (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga TORSUS[V] = {
        { 2.52f, 0.300f, 0.265f, -0.01f, 42.0f, 318.0f },
        { 2.43f, 0.430f, 0.330f, -0.01f, 42.0f, 318.0f },
        { 2.24f, 0.470f, 0.375f, 0.0f, 39.0f, 321.0f },
        { 1.98f, 0.480f, 0.395f, 0.0f, 36.0f, 324.0f },
        { 1.74f, 0.502f, 0.415f, 0.0f, 35.0f, 325.0f }
    };
    /* infra cingulum; a tergo fissura caudae alte incisa */
    hic_manens constans HerosPlaga LACINIA[VIII] = {
        { 1.77f, 0.500f, 0.413f, 0.0f, 35.0f, 180.0f },
        { 1.60f, 0.530f, 0.432f, 0.0f, 35.0f, 180.0f },
        { 1.43f, 0.562f, 0.450f, 0.0f, 35.0f, 179.5f },
        { 1.26f, 0.594f, 0.468f, 0.0f, 35.0f, 168.0f },
        { 1.09f, 0.626f, 0.484f, 0.0f, 35.5f, 158.0f },
        { 0.92f, 0.656f, 0.500f, 0.0f, 36.0f, 149.0f },
        { 0.76f, 0.684f, 0.514f, 0.0f, 37.0f, 145.0f },
        { 0.62f, 0.706f, 0.526f, 0.0f, 40.0f, 141.0f }
    };
    i32 k;

    heros_pannum(f, HEROIS_CORPUS, P_PAENULA, P_PAENULAE_INTUS, TORSUS,
        V, XVI, 0.040f, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s      = k ? -1.0f : 1.0f;
        s32 latus  = (s32)(HEROIS_LACINIA_SINISTRA + k);

        heros_pannum(f, latus, P_PAENULA, P_PAENULAE_INTUS, LACINIA,
            VIII, XI, 0.035f, k ? VERUM : FALSUM);
        _zonam(f, HEROIS_CORPUS, TORSUS, V, s);
        _zonam(f, latus, LACINIA, VIII, s);
        /* os sinus */
        heros_capsam(f, latus, P_PAENULAE_INTUS, s * 0.452f, 1.36f,
            0.305f, 0.014f, 0.105f, 0.026f);
    }
}

/* ora cuculli: via est centrum + u sin + v cos, n extra ad frontem */
nomen structura {
    StereometriaVector centrum;
    StereometriaVector u;
    StereometriaVector v;
    StereometriaVector n;
                   f32 arcus;     /* gradus ab apice utrimque */
                   f32 crassitudo;
} Ora;

interior vacuum
_oram_locare (
             constans Ora* ora,
                      f32  gradus,
       StereometriaVector* locus,
       StereometriaVector* extra)
{
    f32 s = (f32)sin((f64)(gradus * GRADUS));
    f32 c = (f32)cos((f64)(gradus * GRADUS));

    *locus = stereometria_addere(ora->centrum, stereometria_addere(
        stereometria_scalare(ora->u, s), stereometria_scalare(ora->v,
            c)));
    *extra = stereometria_normalizare(stereometria_addere(
        stereometria_scalare(stereometria_normalizare(ora->u), s),
        stereometria_scalare(stereometria_normalizare(ora->v), c)));
}

/* cuspides villi circa oram; @sensus -I: frons, I: tergum */
interior vacuum
_villos_orae (
    IncolaFabrica* f,
              s32  articulus,
     constans Ora* ora,
              f32  ante,
              f32  foras,
              f32  sensus)
{
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = III;
    c.columnae  = XXVII;
    per (k = ZEPHYRUM; k < XXVII; k++)
    {
        StereometriaVector locus;
        StereometriaVector extra;

        _oram_locare(ora, sensus * ora->arcus * (-1.0f + (f32)k
            / 13.0f), &locus, &extra);
        per (o = ZEPHYRUM; o < III; o++)
        {
            f32 d = o == ZEPHYRUM ? 0.03f : o == I ? 0.125f
                : k % II ? foras + (f32)((k * XI + III) % XIII)
                    * 0.009f - 0.04f : 0.145f;
            f32 n = o == ZEPHYRUM ? ante * 2.6f : o == I ? ante * 1.7f
                : ante * 0.4f;

            c.centra[o] = stereometria_addere(ora->centrum,
                stereometria_scalare(ora->n, -10.0f * ante));
            c.puncta[o][k] = stereometria_addere(locus,
                stereometria_addere(stereometria_scalare(extra, d),
                    stereometria_scalare(ora->n, n)));
        }
    }
    incola_fabrica_cancellum(f, articulus, P_VILLUS, &c, NIHIL);
}

interior vacuum
_oram_villosam (
    IncolaFabrica* f,
              s32  articulus,
     constans Ora* ora)
{
    IncolaAnulus a[XV];
             i32 k;

    per (k = ZEPHYRUM; k < XV; k++)
    {
        f32 r = k == ZEPHYRUM || k == XIV ? 0.0f : k == I || k == XIII
            ? 0.75f * ora->crassitudo : ora->crassitudo;
        StereometriaVector extra;

        _oram_locare(ora, (ora->arcus + 6.0f) * (-1.0f + (f32)k / 7.0f),
            &a[k].centrum, &extra);
        a[k].u       = stereometria_scalare(extra, r);
        a[k].v       = stereometria_scalare(ora->n, r * 1.05f);
        a[k].dentes  = k % II ? 0.34f : -0.16f;
    }
    incola_fabrica_anulos(f, articulus, P_VILLUS, a, XV, XIV, -180.0f,
        180.0f, NIHIL);
    _villos_orae(f, articulus, ora, 0.045f, 0.225f, -1.0f);
    _villos_orae(f, articulus, ora, -0.045f, 0.205f, 1.0f);
}

/* cucullus deiectus: saccus a tergo, ora villosa caput cingit */
interior vacuum
_cucullum (
    IncolaFabrica* f)
{
    hic_manens constans f32 SACCUS[VII][III] = {
        /* retro, latitudo, altitudo */
        { 0.10f, 0.0f, 0.0f }, { 0.0f, 0.620f, 0.470f },
        { 0.10f, 0.630f, 0.480f }, { 0.22f, 0.580f, 0.440f },
        { 0.33f, 0.430f, 0.330f }, { 0.39f, 0.220f, 0.170f },
        { 0.41f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VII];
             Ora ora;
             i32 k;

    /* discus interior, deinde saccus retro tumens in apicem */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 d = SACCUS[k][ZEPHYRUM];

        a[k].centrum  = _v(0.0f, 3.07f - 0.55f * d, -0.24f - 0.835f
            * d);
        a[k].u        = _v(SACCUS[k][I], 0.0f, 0.0f);
        a[k].v = stereometria_scalare(_v(0.0f, 0.835f, -0.55f),
            SACCUS[k][II]);
        a[k].dentes = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_CUCULLUS, P_CUCULLUS, a, VII, XX,
        -180.0f, 180.0f, NIHIL);
    ora.centrum     = _v(0.0f, 3.07f, -0.24f);
    ora.u           = _v(0.665f, 0.0f, 0.0f);
    ora.v           = _v(0.0f, 0.417f, -0.275f);
    ora.n           = _v(0.0f, 0.54f, 0.84f);
    ora.arcus       = 122.0f;
    ora.crassitudo  = 0.128f;
    _oram_villosam(f, HEROIS_CUCULLUS, &ora);
}

/* idem sursum tractus: caput totum tegit, aures intus sub tumoribus */
interior vacuum
_cucullum_sursum (
    IncolaFabrica* f)
{
    hic_manens constans f32 TECTUM[VIII][IV] = {
        /* z, latitudo, altitudo, y medii; primus: discus
         * interior, per quem caput exit */
        { -0.04f, 0.0f, 0.0f, 3.00f }, { 0.31f, 0.620f, 0.520f,
            3.00f }, { 0.16f, 0.690f, 0.585f, 3.00f },
        { -0.06f, 0.715f, 0.610f, 2.99f }, { -0.27f, 0.660f, 0.575f,
            2.97f },
        { -0.43f, 0.510f, 0.460f, 2.94f }, { -0.53f, 0.270f, 0.250f,
            2.92f },
        { -0.56f, 0.0f, 0.0f, 2.91f }
    };
    hic_manens constans HerosLinea AURIS[V] = {
        { 3.85f, 0.0f, 0.0f, 0.02f }, { 3.81f, 0.060f, 0.050f,
            0.02f },
        { 3.69f, 0.135f, 0.100f, 0.01f }, { 3.54f, 0.205f, 0.145f,
            0.0f },
        { 3.34f, 0.215f, 0.165f, 0.0f }
    };
    IncolaAnulus a[VIII];
             Ora ora;
             i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        a[k].centrum  = _v(0.0f, TECTUM[k][III], TECTUM[k][ZEPHYRUM]);
        a[k].u        = _v(TECTUM[k][I], 0.0f, 0.0f);
        a[k].v        = _v(0.0f, TECTUM[k][II], 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_CUCULLUS_SURSUM, a, VIII,
        XX, -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        heros_lineas(f, HEROIS_PILLEUS, P_CUCULLUS, k ? -0.39f : 0.39f,
            AURIS, V, XII, 0.0f, NIHIL);
    }
    ora.centrum     = _v(0.0f, 3.00f, 0.33f);
    ora.u           = _v(0.615f, 0.0f, 0.0f);
    ora.v           = _v(0.0f, 0.525f, 0.0f);
    ora.n           = _v(0.0f, 0.0f, 1.0f);
    ora.arcus       = 142.0f;
    ora.crassitudo  = 0.105f;
    _oram_villosam(f, HEROIS_PILLEUS, &ora);
}


/* ==================================================
 * Focale et pera
 * ================================================== */

interior vacuum
_focale (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea SPIRAE[II][VI] = {
        /* spira ima, summa; utraque inclinata */
        {
            { 2.62f, 0.44f, 0.38f, 0.0f }, { 2.61f, 0.580f, 0.500f,
                0.01f },
            { 2.52f, 0.640f, 0.545f, 0.02f }, { 2.40f, 0.625f, 0.535f,
                0.02f },
            { 2.33f, 0.530f, 0.450f, 0.02f }, { 2.36f, 0.38f, 0.32f,
                0.0f }
        },
        {
            { 2.78f, 0.38f, 0.34f, 0.0f }, { 2.79f, 0.500f, 0.440f,
                0.01f },
            { 2.72f, 0.585f, 0.505f, 0.02f }, { 2.61f, 0.595f, 0.515f,
                0.02f },
            { 2.54f, 0.540f, 0.465f, 0.02f }, { 2.54f, 0.36f, 0.32f,
                0.0f }
        }
    };
    hic_manens constans f32 FINIS[VIII][III] = {
        /* x, y, z: ab umero sinistro post bracchium deorsum */
        { 0.400f, 2.660f, -0.270f }, { 0.530f, 2.600f, -0.310f },
        { 0.620f, 2.440f, -0.350f }, { 0.665f, 2.180f, -0.385f },
        { 0.705f, 1.860f, -0.425f }, { 0.750f, 1.500f, -0.465f },
        { 0.795f, 1.180f, -0.495f }, { 0.825f, 0.960f, -0.515f }
    };
    StereometriaVector via[VIII];
    StereometriaVector normae[VIII];
           IncolaRegio regio;
          IncolaAnulus a[VI];
                   i32 j;
                   i32 k;

    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 inclinatio = j ? 0.045f : -0.040f;

        per (k = ZEPHYRUM; k < VI; k++)
        {
            constans HerosLinea* l = &SPIRAE[j][k];

            a[k]         = heros_anulus(0.0f, l->y, l->z, l->rx,
                l->radius_z);
            a[k].u.y     = inclinatio;
            a[k].v.y     = -0.030f;
            a[k].dentes  = k && k < V ? 0.035f : 0.0f;
        }
        incola_fabrica_anulos(f, HEROIS_CORPUS, P_FOCALE, a, VI, XX,
            -180.0f, 180.0f, NIHIL);
    }
    incola_fabrica_cardinem_ponere(f, HEROIS_FOCALE, _v(0.46f, 2.60f,
        -0.29f));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        via[k] = _v(FINIS[k][ZEPHYRUM], FINIS[k][I], FINIS[k][II]);
        normae[k] = k < II ? _v(0.55f, 0.80f, -0.30f) : _v(0.84f, 0.10f,
            -0.54f);
    }
    heros_taeniam(f, HEROIS_FOCALE, P_FOCALIS_FINIS, via, normae, VIII,
        0.185f, 0.026f);
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < VII; k++)
    {
        StereometriaVector filum[III];
                       f32 radii[III];
                       f32 m = ((f32)k - 3.0f) * 0.055f;
                       f32 e = k % II ? 0.012f : -0.012f;

        filum[ZEPHYRUM] = _v(0.820f + m * 0.54f, 0.975f, -0.513f + m
            * 0.84f);
        filum[I]   = _v(0.833f + m * 0.54f + e, 0.90f, -0.520f + m
            * 0.84f + e);
        filum[II]  = _v(0.840f + m * 0.56f - e, 0.81f, -0.525f + m
            * 0.88f);
        radii[ZEPHYRUM]  = 0.020f;
        radii[I]         = 0.022f;
        radii[II]        = 0.0f;
        heros_tubum(f, HEROIS_FOCALE, P_FIMBRIA, filum, radii, III, V,
            &regio);
    }
}

/* superficies paenulae ad latus dextrum: @s I frons, -I tergum */
interior vacuum
_lorum (
    IncolaFabrica* f)
{
    /* x, y, z (frons; tergum contrarium) */
    hic_manens constans f32 LORUM[LORI_PUNCTA][III] = {
        { -0.330f, 2.575f, 0.00f }, { -0.380f, 2.500f, 0.155f },
        { -0.385f, 2.360f, 0.255f }, { -0.395f, 2.200f, 0.270f },
        { -0.410f, 2.000f, 0.275f }, { -0.430f, 1.800f, 0.275f },
        { -0.485f, 1.640f, 0.260f }, { -0.570f, 1.500f, 0.235f },
        { -0.680f, 1.380f, 0.215f }, { -0.765f, 1.290f, 0.205f }
    };
    StereometriaVector via[LORI_PUNCTA];
    StereometriaVector normae[LORI_PUNCTA];
                   i32 j;
                   i32 k;

    per (j = ZEPHYRUM; j < II; j++)
    {
        per (k = ZEPHYRUM; k < LORI_PUNCTA; k++)
        {
            f32 z = (j ? -1.0f : 1.0f) * LORUM[k][II];

            via[k]    = _v(LORUM[k][ZEPHYRUM], LORUM[k][I], z);
            normae[k] = k ? _v(LORUM[k][ZEPHYRUM], 0.1f, z * 1.5f)
                : _v(-0.5f, 1.0f, 0.0f);
        }
        heros_taeniam(f, HEROIS_CORPUS, P_LORUM, via, normae,
            LORI_FLEXUS + I, 0.046f, 0.016f);
        heros_taeniam(f, HEROIS_LACINIA_DEXTRA, P_LORUM, via
            + LORI_FLEXUS, normae + LORI_FLEXUS, LORI_PUNCTA
                - LORI_FLEXUS, 0.046f, 0.016f);
    }
}

/* ad coxam dextram; operculum foras */
interior vacuum
_peram (
    IncolaFabrica* f)
{
    StereometriaVector o = _v(-0.875f, 1.07f, 0.0f);
    StereometriaVector u = _v(0.0f, 0.0f, 1.0f);
    StereometriaVector v = stereometria_normalizare(_v(0.13f, 1.0f,
        0.0f));
    StereometriaVector w = stereometria_crux(u, v);
                   i32 k;

    incola_fabrica_cardinem_ponere(f, HEROIS_PERA, _v(-0.775f, 1.32f,
        0.0f));
    _lorum(f);
    incola_fabrica_capsam(f, HEROIS_PERA, P_PERA, P_PERA, o,
        stereometria_scalare(u, 0.285f), stereometria_scalare(v,
            0.205f), stereometria_scalare(w, 0.110f));
    incola_fabrica_capsam(f, HEROIS_PERA, P_OPERCULUM, P_OPERCULUM,
        stereometria_addere(o, stereometria_addere(stereometria_scalare(
            v, 0.095f), stereometria_scalare(w, 0.014f))),
        stereometria_scalare(u, 0.302f), stereometria_scalare(v,
            0.130f), stereometria_scalare(w, 0.120f));
    /* ligula et fibula */
    incola_fabrica_capsam(f, HEROIS_PERA, P_LORUM, P_LORUM,
        stereometria_addere(o, stereometria_addere(stereometria_scalare(
            v, -0.045f), stereometria_scalare(w, 0.136f))),
        stereometria_scalare(u, 0.034f), stereometria_scalare(v,
            0.090f), stereometria_scalare(w, 0.012f));
    incola_fabrica_capsam(f, HEROIS_PERA, P_AES, P_AES,
        stereometria_addere(o, stereometria_addere(stereometria_scalare(
            v, -0.060f), stereometria_scalare(w, 0.156f))),
        stereometria_scalare(u, 0.046f), stereometria_scalare(v,
            0.030f), stereometria_scalare(w, 0.010f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        heros_capsam(f, HEROIS_PERA, P_AES, -0.800f, 1.285f, k
            ? -0.215f : 0.215f, 0.024f, 0.045f, 0.046f);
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
        { 2.48f, 0.0f, 0.0f, 0.0f }, { 2.45f, 0.110f, 0.135f, 0.0f },
        { 2.34f, 0.175f, 0.200f, 0.0f }, { 2.12f, 0.188f, 0.205f,
            0.0f },
        { 1.88f, 0.188f, 0.200f, 0.0f }, { 1.76f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea INFERIOR[V] = {
        { 2.04f, 0.0f, 0.0f, 0.0f }, { 2.00f, 0.145f, 0.155f, 0.0f },
        { 1.89f, 0.190f, 0.202f, 0.0f }, { 1.74f, 0.192f, 0.204f,
            0.0f },
        { 1.60f, 0.170f, 0.182f, 0.0f }
    };
    hic_manens constans HerosLinea VILLUS[VII] = {
        { 1.755f, 0.150f, 0.160f, 0.0f }, { 1.750f, 0.205f, 0.217f,
            0.0f },
        { 1.690f, 0.236f, 0.248f, 0.0f }, { 1.610f, 0.240f, 0.252f,
            0.0f },
        { 1.545f, 0.222f, 0.234f, 0.0f }, { 1.520f, 0.150f, 0.160f,
            0.0f },
        { 1.560f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea MANUS[VII] = {
        { 1.620f, 0.0f, 0.0f, 0.0f }, { 1.580f, 0.098f, 0.106f, 0.0f },
        { 1.480f, 0.104f, 0.128f, 0.01f }, { 1.390f, 0.108f, 0.140f,
            0.02f },
        { 1.310f, 0.098f, 0.128f, 0.03f }, { 1.250f, 0.066f, 0.088f,
            0.03f },
        { 1.230f, 0.0f, 0.0f, 0.03f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 x         = s * 0.42f;
    StereometriaVector pollex[IV];
    f32 radii[IV];

    si (quid & HEROS_MANICAE)
    {
        heros_lineas(f, superior, P_MANICA, x, MANICA, VI, XIV, 0.0f,
            &regiones[ZEPHYRUM]);
        heros_lineas(f, superior + I, P_MANICA, x, INFERIOR, V, XIV,
            0.0f, &regiones[I]);
        heros_lineas(f, superior + I, P_VILLUS, x, VILLUS, VII, XVI,
            0.13f, &regiones[II]);
    }
    si (quid & HEROS_MANUS)
    {
        si (quid == HEROS_MANUS)
        {
            heros_cubitum(f, superior + I, P_PILUS, latus);
        }
        heros_lineas(f, manus, P_CHIROTHECA, x, MANUS, VII, XII, 0.0f,
            &regiones[III]);
        pollex[ZEPHYRUM]  = _v(x - s * 0.02f, 1.51f, 0.08f);
        pollex[I]         = _v(x - s * 0.05f, 1.46f, 0.150f);
        pollex[II]        = _v(x - s * 0.06f, 1.39f, 0.175f);
        pollex[III]       = _v(x - s * 0.06f, 1.35f, 0.175f);
        radii[ZEPHYRUM]   = 0.050f;
        radii[I]          = 0.050f;
        radii[II]         = 0.044f;
        radii[III]        = 0.0f;
        heros_tubum(f, manus, P_CHIROTHECA, pollex, radii, IV, VII,
            &regiones[IV]);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.34f, 0.0f, 0.0f, 0.0f }, { 1.28f, 0.120f, 0.160f, 0.0f },
        { 1.16f, 0.165f, 0.200f, 0.0f }, { 0.98f, 0.162f, 0.186f,
            0.0f },
        { 0.74f, 0.152f, 0.164f, 0.0f }, { 0.57f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CALIGA[VIII] = {
        { 0.680f, 0.0f, 0.0f, 0.0f }, { 0.738f, 0.158f, 0.170f, 0.0f },
        { 0.748f, 0.180f, 0.192f, 0.0f }, { 0.700f, 0.184f, 0.196f,
            0.0f },
        { 0.600f, 0.168f, 0.184f, -0.005f }, { 0.400f, 0.142f, 0.160f,
            -0.005f },
        { 0.240f, 0.138f, 0.158f, 0.0f }, { 0.140f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CALCEUS[VII] = {
        { 0.320f, 0.0f, 0.0f, 0.0f }, { 0.285f, 0.128f, 0.156f, 0.0f },
        { 0.225f, 0.142f, 0.182f, 0.020f }, { 0.170f, 0.150f, 0.232f,
            0.070f },
        { 0.115f, 0.158f, 0.262f, 0.100f }, { 0.070f, 0.158f, 0.264f,
            0.100f },
        { 0.060f, 0.0f, 0.0f, 0.100f }
    };
    hic_manens constans HerosLinea SOLEA[V] = {
        { 0.085f, 0.0f, 0.0f, 0.100f }, { 0.080f, 0.170f, 0.276f,
            0.100f },
        { 0.035f, 0.174f, 0.280f, 0.100f }, { 0.0f, 0.168f, 0.274f,
            0.100f },
        { 0.0f, 0.0f, 0.0f, 0.100f }
    };
    s32 tibia  = (s32)(HEROIS_TIBIA_SINISTRA + latus);
    s32 pes    = (s32)(HEROIS_PES_SINISTER + latus);
    f32 x      = latus ? -0.225f : 0.225f;

    heros_lineas(f, (s32)(HEROIS_CRUS_SINISTRUM + latus), P_PILUS, x,
        FEMUR, VI, XII, 0.05f, &regiones[ZEPHYRUM]);
    heros_lineas(f, tibia, P_CALIGA, x, CALIGA, VIII, XIV, 0.0f,
        &regiones[I]);
    heros_lineas(f, pes, P_CALCEUS, x, CALCEUS, VII, XIV, 0.0f,
        &regiones[II]);
    heros_lineas(f, pes, P_SOLEA, x, SOLEA, V, XIV, 0.0f,
        &regiones[III]);
}

/* cauda ampla: per fissuram exit, villis tribus ordinibus */
interior vacuum
_caudam (
    IncolaFabrica* f)
{
    hic_manens constans f32 CAUDA[XIII][III] = {
        /* y, z, radius */
        { 1.58f, -0.30f, 0.0f }, { 1.54f, -0.36f, 0.115f },
        { 1.42f, -0.47f, 0.190f }, { 1.28f, -0.56f, 0.240f },
        { 1.10f, -0.64f, 0.280f }, { 0.94f, -0.69f, 0.0f },
        { 1.24f, -0.58f, 0.0f }, { 1.14f, -0.62f, 0.255f },
        { 0.90f, -0.72f, 0.325f }, { 0.66f, -0.81f, 0.360f },
        { 0.44f, -0.89f, 0.320f }, { 0.26f, -0.96f, 0.200f },
        { 0.10f, -1.03f, 0.0f }
    };
    hic_manens constans Corona CORONAE[III][III] = {
        { { 1.06f, -0.65f, 0.240f, 0.240f }, { 0.94f, -0.70f, 0.355f,
            0.340f },
            { 0.72f, -0.80f, 0.430f, 0.400f } },
        { { 0.82f, -0.75f, 0.280f, 0.270f }, { 0.69f, -0.80f, 0.395f,
            0.375f },
            { 0.44f, -0.90f, 0.440f, 0.410f } },
        { { 0.58f, -0.84f, 0.270f, 0.265f }, { 0.44f, -0.89f, 0.355f,
            0.340f },
            { 0.18f, -1.01f, 0.350f, 0.330f } }
    };
    IncolaAnulus a[VII];
             i32 k;
             i32 l;

    per (l = ZEPHYRUM; l < II; l++)
    {
        i32 primus   = l ? VI : ZEPHYRUM;
        i32 numerus  = l ? VII : VI;

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans f32* c = CAUDA[primus + k];

            a[k]         = heros_anulus(0.0f, c[ZEPHYRUM], c[I], c[II],
                c[II] * 0.92f);
            a[k].v.y     = c[II] * 0.38f;
            a[k].dentes  = 0.09f;
        }
        incola_fabrica_anulos(f, l ? HEROIS_CAUDA_APEX : HEROIS_CAUDA,
            P_CAUDA, a, numerus, XIV, -180.0f, 180.0f, NIHIL);
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        _villos(f, HEROIS_CAUDA_APEX, P_CAUDA, CORONAE[k], XXVII, 0.0f,
            360.0f);
    }
}


/* ==================================================
 * Partes
 * ================================================== */

interior vacuum
_ambo_bracchia (
    IncolaFabrica* f,
              i32  quid)
{
    IncolaRegio regiones[V];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, quid, regiones);
    _bracchium(f, I, quid, regiones);
}

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    _ambo_bracchia(f, HEROS_MANICAE | HEROS_MANUS);
}

interior vacuum
_pars_manicarum (
    IncolaFabrica* f)
{
    _ambo_bracchia(f, HEROS_MANICAE);
}

interior vacuum
_pars_manuum (
    IncolaFabrica* f)
{
    _ambo_bracchia(f, HEROS_MANUS);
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
    { "perspicilla", _perspicilla, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestis", _paenulam, HEROIS_ALOPECIS_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "collare", _cucullum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pilleus", _cucullum_sursum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "focale", _focale, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pera", _peram, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _caudam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "alopex", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_alopecis_genus (vacuum)
{
    redde &GENUS;
}
