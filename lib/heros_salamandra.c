/* heros_salamandra.c - salamandra fabra (heros_salamandra.h)
 *
 * Mensurae ex tabula Francisci (frons, obliquus, latus, tergum). Omnes
 * partes in corpore COMMUNI scribuntur (heros_articuli_locus); pars
 * quaeque munus proprium est, ut alia figura eam sumere possit.
 *
 * Maculae ante cutem eliguntur: pictor halum circa eas in cute pingit,
 * deinde ipsae ut tumores lucentes imponuntur. */

#include "heros_salamandra.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS             (STEREOMETRIA_PI / 180.0f)
#define ULTRA              20.0f
#define MACULAE_MAXIMAE    CCLVI
#define CAUDAE_ANULI       XVI
#define CAUDAE_NODI        X
#define ORA_IMA            0.39f     /* praecinctorii */
#define ORA_SUMMA          2.21f
#define PELLIS_IMA         0.50f     /* praecinctorii coriacei */
#define MACULAE_LATAE      1.75f
#define OS_ALTITUDO        2.735f
#define PARTES_SALAMANDRAE XII       /* ceterae cognati sunt */

/* a P_MACULA omnia lucent */
nomen enumeratio {
    P_CUTIS = ZEPHYRUM, P_OCULUS, P_AES, P_VITRUM, P_CORIUM, P_TESSELLA,
    P_BULLA, P_LINTEUM, P_LINTEUM_INTUS, P_SINUS, P_LORUM, P_LANA,
    P_MANUS, P_LIGNUM, P_FERRUGO, P_FERRUM, P_FAVILLA, P_NIGRUM,
    P_PELLIS, P_CHALYBS, P_MACULA, P_MACULA_FLAVA, P_FERVENS, P_FLAMMA
} Pictura;

nomen structura {
    StereometriaVector locus;
                   f32 radius;
} Macula;

nomen structura {
            Macula singulae[MACULAE_MAXIMAE];
               i32 numerus;
       IncolaRegio regiones[II];
               b32 latae;     /* pauciores, ampliores, flavae */
} Maculae;

/* maculae in superficie spargendae */
nomen structura {
    i32 numerus;
    f32 t_a;
    f32 t_b;
    f32 gradus_a;
    f32 gradus_b;
    f32 radius_a;      /* ad t_a */
    f32 radius_b;
    i32 semen;
} Sparsio;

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

/* squamae: cellulae circa puncta sparsa; 0 in sulco, 1 in medio */
interior f32
_squamae (
    s32 x,
    s32 y)
{
    f32 px      = (f32)(x + 4096) / 5.2f;
    f32 py      = (f32)(y + 4096) / 4.6f;
    s32 a       = (s32)px;
    s32 b       = (s32)py;
    f32 prima   = 9.0f;
    f32 altera  = 9.0f;
    s32 i;
    s32 j;

    per (j = -1; j <= 1; j++)
    {
        per (i = -1; i <= 1; i++)
        {
            i32 h = heros_sors(a + i, b + j, XXXVII);
            f32 dx = (f32)(a + i) + 0.2f + 0.6f * (f32)(h & XV) / 15.0f
                - px;
            f32 dy = (f32)(b + j) + 0.2f + 0.6f * (f32)(h >> IV) / 15.0f
                - py;
            f32 d = (f32)sqrt((f64)(dx * dx + dy * dy));

            si (d < prima)
            {
                altera  = prima;
                prima   = d;
            }
            alioquin si (d < altera)
            {
                altera = d;
            }
        }
    }
    redde altera - prima < 0.5f ? (altera - prima) / 0.5f : 1.0f;
}

interior vacuum
_cutem_pingere (
            constans Maculae* m,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    f32 s      = _squamae(t->x, t->y);
    f32 lux    = 0.42f + 0.80f * s;
    f32 ardor  = 0.0f;
    f32 x      = _modulus(t->locus.x);
    f32 y      = t->locus.y;
    i32 k;

    per (k = ZEPHYRUM; m && k < m->numerus; k++)
    {
        StereometriaVector d = stereometria_subtrahere(t->locus,
            m->singulae[k].locus);
        f32 r = m->singulae[k].radius;
        f32 q = d.x * d.x + d.y * d.y + d.z * d.z;

        si (q < r * r * 4.0f)
        {
            f32 u = 2.0f - (f32)sqrt((f64)q) / r;

            ardor = u > ardor ? u : ardor;
        }
    }
    /* os: linea nigra, labium inferius clarius; nares */
    si (t->locus.z > 0.22f && y > 2.60f)
    {
        f32 o   = OS_ALTITUDO + 0.018f * (f32)cos((f64)(x * 14.0f));
        f32 dx  = x - 0.085f;
        f32 dy  = y - 2.875f;

        si (_modulus(y - o) < 0.013f)
        {
            heros_tingere(rgb, 10.0f, 9.0f, 9.0f, 1.0f);
            redde;
        }
        si (y < o && y > o - 0.036f)
        {
            lux = 2.20f;
        }
        si (dx * dx + dy * dy < 0.00045f && t->locus.z > 0.40f)
        {
            heros_tingere(rgb, 6.0f, 6.0f, 6.0f, 1.0f);
            redde;
        }
    }
    ardor = ardor > 1.0f ? 1.0f : ardor * ardor;
    heros_tingere(rgb, 53.0f + 155.0f * ardor, 52.0f + 56.0f * ardor,
        50.0f + 8.0f * ardor, lux * (1.0f - 0.25f * ardor));
}

/* rosea et alba; fila quaeque per III texella */
interior vacuum
_tessellas_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    b32 a = (i32)(t->x + 4098) % VI < III;
    b32 b = (i32)(t->y + 4098) % VI < III;
    f32 lux  = heros_granum(t->x, t->y, XI) * (0.92f + 0.14f * _nubes(
        t->locus.x * 5.0f, t->locus.y * 4.0f, LIII));

    si (a && b)
    {
        heros_tingere(rgb, 184.0f, 120.0f, 108.0f, lux);
        redde;
    }
    si (a || b)
    {
        heros_tingere(rgb, 220.0f, 172.0f, 158.0f, lux);
        redde;
    }
    heros_tingere(rgb, 243.0f, 226.0f, 212.0f, lux);
}

/* linteum crassum, fuligine et rubigine maculatum */
interior vacuum
_linteum_pingere (
    constans IncolaTexellum* t,
                        b32  sordidum,
                         i8* rgb)
{
    f32 textus = ((t->x + t->y + 8192) % II ? 1.03f : 0.97f)
        * heros_granum(t->x, t->y, XXXI);
    f32 sordes = 0.0f;

    si (sordidum)
    {
        /* circa corpus, ne latera virgata fiant */
        f32 x  = (f32)atan2((f64)t->locus.x, (f64)t->locus.z) * 0.5f
            + 7.0f;
        f32 y  = t->locus.y;
        f32 n  = _nubes(x * 6.5f, y * 5.0f, LXI) * 0.50f + _nubes(x
            * 19.0f, y * 10.0f, LXVII) * 0.30f + _nubes(x * 44.0f, y
                * 20.0f, LXXI) * 0.20f;

        sordes = (n - 0.56f) * 4.2f;
        sordes = sordes < 0.0f ? 0.0f : sordes
            > 0.72f ? 0.72f : sordes;
    }
    heros_tingere(rgb, _miscere(196.0f, 112.0f, sordes),
        _miscere(178.0f,
        82.0f, sordes), _miscere(148.0f, 58.0f, sordes), textus);
}

interior b32
_suturam (
    s32 a)
{
    redde (i32)(a + 4096) % IV < II;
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
    f32 u    = (f32)y / (f32)(t->altitudo > I ? t->altitudo - I : I);

    (vacuum)ctx;
    commutatio (genus)
    {
        casus P_CUTIS:
            _cutem_pingere((constans Maculae*)t->notae, t, rgb);
            redde;
        casus P_OCULUS:
            si (x >= -I && x <= ZEPHYRUM)
            {
                heros_tingere(rgb, 14.0f, 10.0f, 8.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 226.0f, 150.0f, 52.0f, lux);
            redde;
        casus P_AES:
            heros_tingere(rgb, 130.0f, 100.0f, 62.0f, lux * (0.80f
                + 0.42f * _nubes((f32)x * 0.35f, (f32)y * 0.35f, V)));
            redde;
        casus P_VITRUM:
        {
            /* fumus intus, lux superne */
            f32 n = _nubes(t->locus.x * 11.0f + 9.0f,
                t->locus.y * 14.0f,
                XIII);
            f32 h  = (t->locus.y - (t->locus.y > 3.18f ? 3.29f
                : 3.03f)) * 7.0f;
            f32 w  = (f32)(x < ZEPHYRUM ? -x : x) * 2.0f / (f32)(
                t->latitudo > ZEPHYRUM ? t->latitudo : I);

            /* ora obscura, infra ardor ignis reflexus */
            w = _modulus(h) > w ? _modulus(h) : w;
            heros_tingere(rgb, 206.0f + 40.0f * n - 14.0f * h, 138.0f
                + 70.0f * n + 14.0f * h, 58.0f + 84.0f * n + 40.0f * h,
                w > 0.78f ? 0.66f : 1.0f);
            redde;
        }
        casus P_CORIUM:
            heros_tingere(rgb, 142.0f, 98.0f, 78.0f, lux * (y == I || y
                == t->altitudo - II ? 0.78f : 1.02f));
            redde;
        casus P_TESSELLA:
            _tessellas_pingere(t, rgb);
            redde;
        casus P_BULLA:
            heros_tingere(rgb, 150.0f, 126.0f, 96.0f, lux);
            redde;
        casus P_LINTEUM:
            si (   (_modulus(t->locus.y - ORA_IMA - 0.055f) < 0.012f
                || _modulus(t->locus.y - ORA_SUMMA + 0.055f) < 0.012f)
                && _suturam(x))
            {
                heros_tingere(rgb, 112.0f, 92.0f, 68.0f, 1.0f);
                redde;
            }
            _linteum_pingere(t, VERUM, rgb);
            redde;
        casus P_LINTEUM_INTUS:
            heros_tingere(rgb, 128.0f, 108.0f, 80.0f, lux);
            redde;
        casus P_SINUS:
        {
            s32 a = t->latitudo / II - (x < ZEPHYRUM ? -x : x);

            si (   (a == II && _suturam(y)) || ((y == II || y
                == t->altitudo - III) && _suturam(x)))
            {
                heros_tingere(rgb, 112.0f, 92.0f, 68.0f, 1.0f);
                redde;
            }
            _linteum_pingere(t, a > III, rgb);
            si (a <= I || y == ZEPHYRUM || y >= t->altitudo - I)
            {
                heros_tingere(rgb, 142.0f, 122.0f, 94.0f, lux);
            }
            redde;
        }
        casus P_LORUM:
            heros_tingere(rgb, 196.0f, 178.0f, 146.0f, lux * ((x + y
                + 8192) % II ? 1.02f : 0.95f));
            redde;
        casus P_LANA:
            heros_tingere(rgb, 172.0f, 120.0f, 112.0f, lux * ((i32)(x
                + 4096) % III == ZEPHYRUM ? 0.62f : 1.06f));
            redde;
        casus P_MANUS:
            heros_tingere(rgb, 176.0f, 126.0f, 118.0f, lux * ((i32)(x
                + y + 4096) % II ? 0.93f : 1.05f));
            redde;
        casus P_LIGNUM:
            heros_tingere(rgb, 132.0f, 94.0f, 60.0f,
                lux * (heros_sors(x,
                y / VII, XVII) < XC ? 0.74f : 1.06f));
            redde;
        casus P_FERRUGO:
        {
            f32 n = _nubes((f32)x * 0.24f + 40.0f, (f32)y * 0.24f
                + 40.0f, XIX) * 0.45f + _nubes((f32)x * 0.8f + 90.0f,
                    (f32)y * 0.8f + 90.0f, XXIX) * 0.55f;

            /* ad collum detrita, ad cuspidem nigra */
            n = (n - 0.60f + 0.16f * (1.0f - 2.0f * u)) * 4.0f;
            n = n < 0.0f ? 0.0f : n > 1.0f ? 1.0f : n;
            heros_tingere(rgb, _miscere(58.0f, 140.0f, n), _miscere(
                56.0f, 118.0f, n), _miscere(48.0f, 92.0f, n), lux);
            redde;
        }
        casus P_FERRUM:
            heros_tingere(rgb, 58.0f, 58.0f, 60.0f, lux);
            redde;
        casus P_FAVILLA:
            heros_tingere(rgb, 170.0f, 104.0f, 88.0f, lux * (0.84f
                + 0.30f * _squamae(x, y)));
            redde;
        casus P_NIGRUM:
            heros_tingere(rgb, 16.0f, 10.0f, 10.0f, 1.0f);
            redde;
        casus P_PELLIS:
        {
            /* corium crassum, favillis adustum, infra tritum */
            f32 w = (f32)atan2((f64)t->locus.x, (f64)t->locus.z) + 7.0f;
            f32 n = _nubes(w * 4.0f, t->locus.y * 4.0f, LXXIII) * 0.55f
                + _nubes(w * 15.0f, t->locus.y * 13.0f, LXXIX) * 0.45f;

            si (   (_modulus(t->locus.y - PELLIS_IMA - 0.055f) < 0.012f
                || _modulus(t->locus.y - ORA_SUMMA + 0.055f) < 0.012f)
                && _suturam(x))
            {
                heros_tingere(rgb, 176.0f, 138.0f, 92.0f, 1.0f);
                redde;
            }
            n = (n - 0.52f) * 3.6f;
            n = n < 0.0f ? 0.0f : n > 0.8f ? 0.8f : n;
            heros_tingere(rgb, _miscere(122.0f, 52.0f, n), _miscere(
                78.0f, 36.0f, n), _miscere(50.0f, 30.0f, n), lux);
            redde;
        }
        casus P_CHALYBS:
            heros_tingere(rgb, 126.0f, 128.0f, 134.0f, lux * (0.74f
                + 0.42f * _nubes((f32)x * 0.5f + 30.0f, (f32)y * 0.5f
                    + 30.0f, XXXVII)));
            redde;
        casus P_FERVENS:
            u = _nubes((f32)x * 0.5f + 50.0f, (f32)y * 0.5f + 50.0f,
                XLI);
            heros_tingere(rgb, 255.0f, _miscere(96.0f, 190.0f, u),
                _miscere(30.0f, 84.0f, u), 1.0f);
            redde;
        casus P_MACULA:
            heros_tingere(rgb, 255.0f, _miscere(196.0f, 116.0f, u * u),
                _miscere(158.0f, 62.0f, u * u), 1.0f);
            redde;
        casus P_MACULA_FLAVA:
            heros_tingere(rgb, 255.0f, _miscere(206.0f, 126.0f, u * u),
                _miscere(104.0f, 34.0f, u * u), 1.0f);
            redde;
        ordinarius:   /* P_FLAMMA: ab ima flava ad rubram */
            u = (t->locus.y - 2.50f) / 0.64f + 0.18f * (_nubes((f32)x
                * 0.6f + 20.0f, (f32)y * 0.25f + 20.0f, VII) - 0.5f);
            u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
            heros_tingere(rgb, 255.0f, _miscere(206.0f, 78.0f, u),
                _miscere(128.0f, 26.0f, u), 1.0f);
            redde;
    }
}


/* ==================================================
 * Cutis maculata
 * ================================================== */

/* cutis per @a, ab ordine @primo; maculae in spatiis @s sparsae */
interior vacuum
_cutem (
              IncolaFabrica* f,
                    Maculae* m,
                        s32  articulus,
      constans IncolaAnulus* a,
                        i32  numerus,
                        i32  latera,
           constans Sparsio* s,
                        i32  sparsiones)
{
    f32 t[LXIV];
    f32 g[LXIV];
    f32 r[LXIV];
    i32 n = ZEPHYRUM;
    i32 k;
    i32 j;
    i32 l;

    per (k = ZEPHYRUM; k < sparsiones; k++)
    {
        i32 posita = ZEPHYRUM;
        i32 petitae = m->latae ? (s[k].numerus + I) / II
            : s[k].numerus;

        per (j = ZEPHYRUM; j < s[k].numerus * XL && posita
            < petitae && n < LXIV && m->numerus
            < MACULAE_MAXIMAE; j++)
        {
            f32 u = (f32)heros_sors((s32)j, ZEPHYRUM, s[k].semen)
                / 255.0f;
            f32 w = (f32)heros_sors((s32)j, I, s[k].semen) / 255.0f;
            f32 q = 0.70f + 0.55f * (f32)heros_sors((s32)j, II,
                s[k].semen) / 255.0f;
            Macula nova;

            t[n] = _miscere(s[k].t_a, s[k].t_b, u);
            g[n] = _miscere(s[k].gradus_a, s[k].gradus_b, w);
            r[n] = _miscere(s[k].radius_a, s[k].radius_b,
                u) * q * (m->latae ? MACULAE_LATAE : 1.0f);
            nova.locus   = heros_in_anulis(a, numerus, t[n], g[n]);
            nova.radius  = r[n];
            per (l = ZEPHYRUM; l < m->numerus; l++)
            {
                f32 d = (nova.radius + m->singulae[l].radius) * 1.45f;

                si (stereometria_longitudo(stereometria_subtrahere(
                    nova.locus, m->singulae[l].locus)) < d)
                {
                    frange;
                }
            }
            si (l < m->numerus)
            {
                perge;
            }
            m->singulae[m->numerus++] = nova;
            posita++;
            n++;
        }
    }
    incola_fabrica_anulos(f, articulus, P_CUTIS, a, numerus, latera,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 flava = m->latae || heros_sors((s32)k, III, s->semen) < LX
            ? I : ZEPHYRUM;

        heros_maculam(f, articulus, (i32)P_MACULA + flava, a, numerus,
            t[k], g[k], r[k], &m->regiones[flava]);
    }
}

interior vacuum
_cutem_linearum (
           IncolaFabrica* f,
                 Maculae* m,
                     s32  articulus,
                     f32  x,
     constans HerosLinea* l,
                     i32  numerus,
                     i32  latera,
        constans Sparsio* s,
                     i32  sparsiones)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k] = heros_anulus(x, l[k].y, l[k].z, l[k].rx, l[k].radius_z);
    }
    _cutem(f, m, articulus, a, numerus, latera, s, sparsiones);
}


/* ==================================================
 * Caput
 * ================================================== */

/* cranium rotundum, rostrum latum et planum */
interior vacuum
_caput (
    IncolaFabrica* f,
          Maculae* m)
{
    hic_manens constans HerosLinea CALVA[XIII] = {
        { 3.33f, 0.0f, 0.0f, -0.02f }, { 3.305f, 0.150f, 0.150f,
            -0.02f },
        { 3.23f, 0.285f, 0.275f, -0.01f }, { 3.11f, 0.380f, 0.350f,
            0.0f },
        { 2.99f, 0.425f, 0.385f, 0.015f }, { 2.90f, 0.440f, 0.430f,
            0.070f },
        { 2.82f, 0.445f, 0.475f, 0.115f }, { 2.75f, 0.435f, 0.480f,
            0.115f },
        { 2.68f, 0.395f, 0.430f, 0.085f }, { 2.61f, 0.300f, 0.315f,
            0.035f },
        { 2.53f, 0.225f, 0.225f, 0.0f }, { 2.40f, 0.215f, 0.210f,
            0.0f },
        { 2.34f, 0.0f, 0.0f, 0.0f }
    };
    /* vertex et occiput; gula et genae */
    hic_manens constans Sparsio SPARSIO[IV] = {
        { XXII, 0.9f, 2.9f, -180.0f, 180.0f, 0.026f, 0.030f, CI },
        { XIV, 3.3f, 7.0f, 75.0f, 285.0f, 0.026f, 0.032f, CII },
        { IX, 7.9f, 9.5f, -70.0f, 70.0f, 0.026f, 0.026f, CIII },
        { IV, 7.0f, 8.0f, 50.0f, 78.0f, 0.024f, 0.024f, CIV }
    };
    i32 k;

    _cutem_linearum(f, m, HEROIS_CAPUT, 0.0f, CALVA, XIII, XXIV,
        SPARSIO,
        IV);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        incola_fabrica_globum(f, (s32)(HEROIS_OCULUS_SINISTER + k),
            P_OCULUS, _v(s * 0.225f, 3.03f, 0.325f), _v(0.070f, 0.0f, -s
                * 0.045f), _v(0.0f, 0.075f, -0.010f), _v(s * 0.030f,
                    0.006f, 0.046f), X, NIHIL);
    }
}

/* cylindri aenei cum vitris, pons, lorum circa caput, cuspides lori */
interior vacuum
_perspicilla (
    IncolaFabrica* f)
{
    /* radius, altitudo ab occipite cylindri */
    hic_manens constans f32 CYLINDRUS[VIII][II] = {
        { 0.140f, 0.0f }, { 0.160f, 0.030f }, { 0.160f, 0.125f },
        { 0.186f, 0.130f }, { 0.190f, 0.185f }, { 0.176f, 0.208f },
        { 0.140f, 0.208f }, { 0.130f, 0.170f }
    };
    hic_manens constans f32 CUSPIS[IV][III] = {
        { 0.455f, 3.045f, 0.060f }, { 0.492f, 2.970f, 0.030f },
        { 0.515f, 2.860f, 0.000f }, { 0.540f, 2.745f, -0.030f }
    };
    IncolaRegio regiones[IV];
            s32 nodus = (s32)HEROIS_PERSPICILLA;
            i32 k;
            i32 j;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector n = stereometria_normalizare(_v(s * 0.20f,
            0.02f, 1.0f));
        StereometriaVector u = stereometria_normalizare(
            stereometria_crux(_v(0.0f, 1.0f, 0.0f), n));
        StereometriaVector v = stereometria_crux(n, u);
        StereometriaVector o = _v(s * 0.245f, 3.03f, 0.265f);
        StereometriaVector via[IV];
        StereometriaVector normae[IV];
              IncolaAnulus a[VIII];

        per (j = ZEPHYRUM; j < VIII; j++)
        {
            a[j].centrum = stereometria_addere(o,
                stereometria_scalare(n,
                CYLINDRUS[j][I]));
            a[j].u       = stereometria_scalare(u, CYLINDRUS[j][
                ZEPHYRUM]);
            a[j].v       = stereometria_scalare(v, CYLINDRUS[j][
                ZEPHYRUM]);
            a[j].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f, nodus, P_AES, a, VIII, XVI, -180.0f,
            180.0f, &regiones[ZEPHYRUM]);
        incola_fabrica_globum(f, nodus, P_VITRUM, stereometria_addere(o,
            stereometria_scalare(n, 0.168f)), stereometria_scalare(u,
                0.134f), stereometria_scalare(v, 0.134f),
                stereometria_scalare(n, 0.022f), XII, NIHIL);
        per (j = ZEPHYRUM; j < VIII; j++)
        {
            f64 g = (f64)((22.5f + 45.0f * (f32)j) * GRADUS);

            heros_bullam(f, nodus, P_AES, stereometria_addere(o,
                stereometria_addere(stereometria_scalare(n, 0.206f),
                    stereometria_addere(stereometria_scalare(u, 0.159f
                        * (f32)sin(g)), stereometria_scalare(v, 0.159f
                            * (f32)cos(g))))), n, 0.018f, &regiones[I]);
        }
        /* fibula ad tempus; cuspis lori pendet */
        heros_capsam(f, nodus, P_AES, s * 0.428f, 3.045f, 0.190f,
            0.028f,
            0.058f, 0.045f);
        heros_globum(f, nodus, P_AES, s * 0.445f, 3.045f, 0.080f,
            0.032f,
            0.054f, 0.054f, VIII, &regiones[II]);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            via[j]     = _v(s * CUSPIS[j][ZEPHYRUM], CUSPIS[j][I],
                CUSPIS[j][II]);
            normae[j]  = _v(s, 0.1f, 0.35f);
        }
        heros_taeniam(f, nodus, P_CORIUM, via, normae, IV, 0.046f,
            0.014f);
    }
    incola_fabrica_capsam(f, nodus, P_AES, P_AES, _v(0.0f, 3.035f,
        0.425f), _v(0.070f, 0.0f, 0.0f), _v(0.0f, 0.030f, 0.0f),
        _v(0.0f,
            0.0f, 0.022f));
    {
        /* lorum: a tempore ad tempus per occiput */
        HerosPlaga p[II];

        p[ZEPHYRUM].y         = 3.090f;
        p[ZEPHYRUM].rx        = 0.412f;
        p[ZEPHYRUM].radius_z  = 0.382f;
        p[ZEPHYRUM].z         = 0.004f;
        p[ZEPHYRUM].ab        = 62.0f;
        p[ZEPHYRUM].ad        = 298.0f;
        p[I]                  = p[ZEPHYRUM];
        p[I].y                = 3.000f;
        p[I].rx               = 0.444f;
        p[I].radius_z         = 0.406f;
        p[I].z                = 0.014f;
        heros_pannum(f, nodus, P_CORIUM, HEROS_SINE_INTUS, p, II, XX,
            0.030f, FALSUM);
    }
}


/* ==================================================
 * Truncus et vestes
 * ================================================== */

interior vacuum
_camisiam (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea TORSUS[VII] = {
        { 2.52f, 0.235f, 0.230f, 0.0f }, { 2.45f, 0.330f, 0.285f,
            0.0f },
        { 2.34f, 0.395f, 0.330f, 0.0f }, { 2.12f, 0.415f, 0.360f,
            0.0f },
        { 1.86f, 0.420f, 0.370f, 0.0f }, { 1.66f, 0.425f, 0.375f,
            0.0f },
        { 1.62f, 0.0f, 0.0f, 0.0f }
    };
    /* collare versum, a fronte apertum */
    hic_manens constans HerosPlaga COLLARE[III] = {
        { 2.620f, 0.245f, 0.240f, 0.0f, 24.0f, 336.0f },
        { 2.585f, 0.285f, 0.280f, 0.0f, 20.0f, 340.0f },
        { 2.465f, 0.355f, 0.345f, 0.0f, 13.0f, 347.0f }
    };
    i32 k;

    heros_lineas(f, HEROIS_CORPUS, P_TESSELLA, 0.0f, TORSUS, VII, XX,
        0.0f, NIHIL);
    heros_pannum(f, HEROIS_CORPUS, P_TESSELLA, P_TESSELLA, COLLARE, III,
        XX, 0.022f, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* cuspis collaris */
                    f32 s = k ? -1.0f : 1.0f;
        IncolaCancellus c;
                    i32 o;

        c.ordines                     = II;
        c.columnae                    = III;
        c.puncta[ZEPHYRUM][ZEPHYRUM]  = _v(s * 0.060f, 2.600f, 0.262f);
        c.puncta[ZEPHYRUM][I]         = _v(s * 0.160f, 2.606f, 0.240f);
        c.puncta[ZEPHYRUM][II]        = _v(s * 0.240f, 2.600f, 0.180f);
        c.puncta[I][ZEPHYRUM]         = _v(s * 0.125f, 2.345f, 0.388f);
        c.puncta[I][I]                = _v(s * 0.215f, 2.420f, 0.338f);
        c.puncta[I][II]               = _v(s * 0.300f, 2.462f, 0.250f);
        c.centra[ZEPHYRUM]            = _v(0.0f, 2.45f, 0.0f);
        c.centra[I]                   = c.centra[ZEPHYRUM];
        incola_fabrica_cancellum(f, HEROIS_CORPUS, P_TESSELLA, &c,
            NIHIL);
        per (o = ZEPHYRUM; o < II; o++)
        {
            c.centra[o] = _v(s * ULTRA * 0.4f, 2.45f, ULTRA);
        }
        incola_fabrica_cancellum(f, HEROIS_CORPUS, P_TESSELLA, &c,
            NIHIL);
        heros_bullam(f, HEROIS_CORPUS, P_BULLA, _v(0.0f, k ? 2.27f
            : 2.395f, k ? 0.350f : 0.322f), _v(0.0f, 0.15f, 1.0f),
            0.027f, NIHIL);
    }
}

interior vacuum
_coxas (
    IncolaFabrica* f,
          Maculae* m)
{
    hic_manens constans HerosLinea COXAE[V] = {
        { 1.72f, 0.390f, 0.345f, 0.0f }, { 1.50f, 0.415f, 0.370f,
            0.0f },
        { 1.28f, 0.405f, 0.360f, 0.0f }, { 1.08f, 0.330f, 0.300f,
            0.0f },
        { 1.00f, 0.0f, 0.0f, 0.0f }
    };

    _cutem_linearum(f, m, HEROIS_CORPUS, 0.0f, COXAE, V, XVI, NIHIL,
        ZEPHYRUM);
}

/* praecinctorium: pectorale et cingulum in corpore, falda in laciniis;
 * a tergo caudae patet */
interior vacuum
_praecinctorium (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga PECTORALE[VI] = {
        { ORA_SUMMA, 0.462f, 0.405f, 0.0f, -52.0f, 52.0f },
        { 2.080f, 0.468f, 0.415f, 0.0f, -56.0f, 56.0f },
        { 1.950f, 0.472f, 0.424f, 0.0f, -66.0f, 66.0f },
        { 1.840f, 0.476f, 0.430f, 0.0f, -84.0f, 84.0f },
        { 1.760f, 0.480f, 0.434f, 0.0f, -112.0f, 112.0f },
        { 1.660f, 0.486f, 0.440f, 0.0f, -130.0f, 130.0f }
    };
    hic_manens constans HerosPlaga CINGULUM[II] = {
        { 1.780f, 0.470f, 0.425f, 0.0f, 118.0f, 242.0f },
        { 1.690f, 0.474f, 0.430f, 0.0f, 118.0f, 242.0f }
    };
    hic_manens constans HerosPlaga FALDA[VII] = {
        { 1.700f, 0.490f, 0.444f, 0.0f, 0.0f, 130.0f },
        { 1.480f, 0.500f, 0.455f, 0.0f, 0.0f, 134.0f },
        { 1.260f, 0.512f, 0.466f, 0.0f, 0.0f, 136.0f },
        { 1.040f, 0.524f, 0.478f, 0.0f, 0.0f, 136.0f },
        { 0.820f, 0.536f, 0.490f, 0.0f, 0.0f, 136.0f },
        { 0.600f, 0.550f, 0.502f, 0.0f, 0.0f, 136.0f },
        { ORA_IMA, 0.562f, 0.514f, 0.0f, 0.0f, 136.0f }
    };
    hic_manens constans HerosPlaga SINUS[III] = {
        { 1.450f, 0.524f, 0.480f, 0.0f, 33.0f, 76.0f },
        { 1.240f, 0.536f, 0.490f, 0.0f, 33.0f, 75.0f },
        { 1.000f, 0.546f, 0.500f, 0.0f, 35.0f, 72.0f }
    };
    i32 k;

    heros_pannum(f, HEROIS_CORPUS, P_LINTEUM, P_LINTEUM_INTUS,
        PECTORALE,
        VI, XX, 0.026f, FALSUM);
    heros_pannum(f, HEROIS_CORPUS, P_LORUM, P_LINTEUM_INTUS, CINGULUM,
        II, X, 0.022f, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 nodus = (s32)(HEROIS_LACINIA_SINISTRA + k);

        heros_pannum(f, nodus, P_LINTEUM, P_LINTEUM_INTUS, FALDA, VII,
            X,
            0.026f, (b32)k);
        heros_pannum(f, nodus, P_SINUS, HEROS_SINE_INTUS, SINUS, III,
            VI,
            0.030f, (b32)k);
    }
}

/* lora: a pectorali per umeros, in tergo decussata */
interior vacuum
_lora (
    IncolaFabrica* f)
{
    hic_manens constans f32 VIA[XI][III] = {
        { 0.300f, 2.170f, 0.372f }, { 0.298f, 2.290f, 0.336f },
        { 0.288f, 2.400f, 0.262f }, { 0.276f, 2.482f, 0.130f },
        { 0.262f, 2.500f, -0.020f }, { 0.236f, 2.450f, -0.200f },
        { 0.172f, 2.310f, -0.330f }, { 0.070f, 2.130f, -0.385f },
        { -0.040f, 1.980f, -0.396f }, { -0.140f, 1.850f, -0.410f },
        { -0.215f, 1.730f, -0.408f }
    };
    IncolaRegio regio;
            i32 k;
            i32 j;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector via[XI];
        StereometriaVector normae[XI];

        per (j = ZEPHYRUM; j < XI; j++)
        {
            f32 y = VIA[j][I] < 2.18f ? VIA[j][I] - 0.02f : 2.16f;

            /* alterum super alterum transit */
            via[j]     = _v(s * VIA[j][ZEPHYRUM], VIA[j][I], VIA[j][II]
                - (k && j > V ? 0.016f : 0.0f));
            normae[j]  = _v(s * VIA[j][ZEPHYRUM] * 0.45f, VIA[j][I] - y,
                VIA[j][II]);
        }
        heros_taeniam(f, HEROIS_CORPUS, P_LORUM, via, normae, XI,
            0.060f,
            0.018f);
        heros_circulum(f, HEROIS_CORPUS, P_FERRUM, _v(s * 0.300f,
            2.215f,
            0.385f), _v(0.072f, 0.0f, -s * 0.030f), _v(0.0f, 0.052f,
                -0.006f), 0.013f);
        heros_bullam(f, HEROIS_CORPUS, P_BULLA, _v(s * 0.302f, 2.155f,
            0.338f + 0.040f), _v(s * 0.42f, 0.0f, 0.9f), 0.036f,
            &regio);
        heros_bullam(f, HEROIS_CORPUS, P_BULLA, _v(s * 0.215f, 1.735f,
            -0.420f), _v(s * 0.35f, 0.0f, -0.9f), 0.038f, &regio);
    }
}


/* ==================================================
 * Membra
 * ================================================== */

/* @regiones: III */
interior vacuum
_pugnum (
    IncolaFabrica* f,
              i32  latus,
              i32  genus,
      IncolaRegio* regiones)
{
                   s32 manus  = (s32)(HEROIS_MANUS_SINISTRA + latus);
                   f32 s      = latus ? -1.0f : 1.0f;
                   f32 h      = s * 0.42f;
    StereometriaVector via[V];
                   f32 radii[V];
                   i32 k;

    /* pugnus: palma, digiti IV circa manubrium, pollex */
    heros_globum(f, manus, genus, h, 1.425f, -0.030f, 0.108f,
        0.130f,
        0.102f, XII, &regiones[ZEPHYRUM]);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 y = 1.498f - 0.052f * (f32)k;
        i32 j;

        via[ZEPHYRUM]  = _v(h + s * 0.078f, y, -0.010f);
        via[I]         = _v(h + s * 0.086f, y - 0.004f, 0.062f);
        via[II]        = _v(h + s * 0.012f, y - 0.006f, 0.092f);
        via[III]       = _v(h - s * 0.062f, y - 0.004f, 0.062f);
        via[IV]        = _v(h - s * 0.066f, y, 0.020f);
        per (j = ZEPHYRUM; j < V; j++)
        {
            radii[j] = j == IV ? 0.0f : 0.037f;
        }
        heros_tubum(f, manus, genus, via, radii, V, VI,
            &regiones[I]);
    }
    via[ZEPHYRUM]    = _v(h - s * 0.060f, 1.470f, -0.030f);
    via[I]           = _v(h - s * 0.096f, 1.460f, 0.040f);
    via[II]          = _v(h - s * 0.050f, 1.462f, 0.108f);
    via[III]         = _v(h - s * 0.004f, 1.464f, 0.122f);
    radii[ZEPHYRUM]  = 0.040f;
    radii[I]         = 0.038f;
    radii[II]        = 0.032f;
    radii[III]       = 0.0f;
    heros_tubum(f, manus, genus, via, radii, IV, VI,
        &regiones[II]);
}

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
              i32  quid,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea MANICA[VI] = {
        { 2.48f, 0.0f, 0.0f, 0.0f }, { 2.45f, 0.095f, 0.115f, 0.0f },
        { 2.34f, 0.162f, 0.178f, 0.0f }, { 2.12f, 0.178f, 0.194f,
            0.0f },
        { 1.92f, 0.178f, 0.194f, 0.0f }, { 1.74f, 0.0f, 0.0f, 0.0f }
    };
    /* supra manicam laneam tumet */
    hic_manens constans HerosLinea CUBITUS[VI] = {
        { 2.09f, 0.0f, 0.0f, 0.0f }, { 2.01f, 0.176f, 0.190f, 0.0f },
        { 1.90f, 0.198f, 0.214f, 0.0f }, { 1.77f, 0.190f, 0.204f,
            0.0f },
        { 1.70f, 0.130f, 0.138f, 0.0f }, { 1.69f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea LANA[VI] = {
        { 1.76f, 0.110f, 0.115f, 0.0f }, { 1.735f, 0.146f, 0.152f,
            0.0f },
        { 1.62f, 0.152f, 0.158f, 0.0f }, { 1.52f, 0.138f, 0.144f,
            0.0f },
        { 1.495f, 0.110f, 0.116f, 0.0f }, { 1.49f, 0.0f, 0.0f, 0.0f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 x         = s * 0.43f;
    f32 h         = s * 0.42f;

    si (quid & HEROS_MANICAE)
    {
        heros_lineas(f, superior, P_TESSELLA, x, MANICA, VI, XIV, 0.0f,
            &regiones[ZEPHYRUM]);
        heros_lineas(f, superior + I, P_TESSELLA, h, CUBITUS, VI, XIV,
            0.0f,
            &regiones[I]);
        heros_lineas(f, superior + I, P_LANA, h, LANA, VI, XVI, 0.0f,
            &regiones[II]);
    }
    si (quid & HEROS_MANUS)
    {
        si (quid == HEROS_MANUS)
        {
            heros_cubitum(f, superior + I, P_MANUS, latus);
        }
        _pugnum(f, latus, P_MANUS, &regiones[III]);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
          Maculae* m,
              i32  latus)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.32f, 0.0f, 0.0f, 0.0f }, { 1.26f, 0.150f, 0.165f, 0.0f },
        { 1.08f, 0.182f, 0.200f, 0.0f }, { 0.86f, 0.158f, 0.172f,
            0.0f },
        { 0.68f, 0.128f, 0.136f, 0.0f }, { 0.60f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VI] = {
        { 0.80f, 0.0f, 0.0f, 0.0f }, { 0.76f, 0.112f, 0.118f, 0.0f },
        { 0.60f, 0.132f, 0.140f, 0.0f }, { 0.36f, 0.112f, 0.118f,
            0.0f },
        { 0.16f, 0.104f, 0.110f, 0.0f }, { 0.10f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PES[VI] = {
        { 0.27f, 0.0f, 0.0f, 0.0f }, { 0.22f, 0.104f, 0.112f, 0.0f },
        { 0.14f, 0.116f, 0.150f, 0.035f }, { 0.06f, 0.140f, 0.190f,
            0.070f },
        { 0.0f, 0.136f, 0.190f, 0.075f }, { 0.0f, 0.0f, 0.0f, 0.075f }
    };
    /* gradus digitorum, foras */
    hic_manens constans f32 DIGITI[IV][II] = {
        { -34.0f, 0.205f }, { -8.0f, 0.255f }, { 18.0f, 0.260f },
        { 50.0f, 0.220f }
    };
    hic_manens constans Sparsio IN_FEMORE  = { VI, 1.2f, 3.9f, -180.0f,
        180.0f, 0.026f, 0.026f, CXI };
    hic_manens constans Sparsio IN_TIBIA   = { VIII, 1.4f, 3.8f,
        -180.0f,
        180.0f, 0.026f, 0.022f, CXIII };
    hic_manens constans Sparsio IN_PEDE    = { III, 1.6f, 2.7f, -90.0f,
        90.0f, 0.018f, 0.018f, CXVII };
        Sparsio s[III];
    IncolaRegio regio;
            f32 signum  = latus ? -1.0f : 1.0f;
            f32 x       = signum * 0.225f;
            s32 pes     = (s32)(HEROIS_PES_SINISTER + latus);
            i32 k;

    s[ZEPHYRUM]  = IN_FEMORE;
    s[I]         = IN_TIBIA;
    s[II]        = IN_PEDE;
    per (k = ZEPHYRUM; k < III; k++)
    {
        s[k].semen += latus * VII;
    }
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    _cutem_linearum(f, m, (s32)(HEROIS_CRUS_SINISTRUM + latus), x,
        FEMUR,
        VI, XII, s, I);
    _cutem_linearum(f, m, (s32)(HEROIS_TIBIA_SINISTRA + latus), x,
        TIBIA,
        VI, XII, s + I, I);
    _cutem_linearum(f, m, pes, x, PES, VI, XII, s + II, I);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector via[V];
                       f32 radii[V];
                       f64 g = (f64)(DIGITI[k][ZEPHYRUM] * GRADUS);
                       f32 a = signum * (f32)sin(g);
                       f32 c = (f32)cos(g);
                       f32 l = DIGITI[k][I];

        via[ZEPHYRUM] = _v(x + a * 0.08f, 0.070f, 0.06f + c * 0.06f);
        via[I] = _v(x + a * l * 0.55f, 0.062f, 0.06f + c * l * 0.55f);
        via[II] = _v(x + a * l * 0.85f, 0.040f, 0.06f + c * l * 0.85f);
        via[III] = _v(x + a * l, 0.034f, 0.06f + c * l);
        via[IV] = _v(x + a * (l + 0.050f), 0.014f, 0.06f + c * (l
            + 0.050f));
        radii[ZEPHYRUM]  = 0.050f;
        radii[I]         = 0.036f;
        radii[II]        = 0.034f;
        radii[III]       = 0.024f;
        radii[IV]        = 0.0f;
        heros_tubum(f, pes, P_CUTIS, via, radii, V, VI, &regio);
    }
}


/* ==================================================
 * Cauda
 * ================================================== */

/* x, y, z, radius; imo in humo iacet, ad sinistram sursum flectitur */
hic_manens constans f32 CAUDA[CAUDAE_NODI][IV] = {
    { 0.000f, 1.620f, -0.200f, 0.285f },
    { 0.000f, 1.300f, -0.400f, 0.330f },
    { 0.010f, 0.900f, -0.600f, 0.325f },
    { 0.090f, 0.520f, -0.810f, 0.300f },
    { 0.350f, 0.290f, -0.970f, 0.262f },
    { 0.680f, 0.300f, -1.010f, 0.212f },
    { 0.920f, 0.540f, -0.980f, 0.160f },
    { 1.030f, 0.920f, -0.920f, 0.112f },
    { 1.010f, 1.290f, -0.880f, 0.064f },
    { 0.930f, 1.620f, -0.850f, 0.000f }
};

/* ubi articuli caudae sint, in nodis CAUDAE */
#define NODUS_APICIS     II
#define NODUS_CUSPIDIS   V

/* curva per nodos lenis (Catmull-Rom) */
interior vacuum
_in_cauda (
                   f32  t,
    StereometriaVector* locus,
                   f32* radius)
{
    f32 r[IV];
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
    *locus   = _v(r[ZEPHYRUM], r[I], r[II]);
    *radius  = r[III] < 0.0f ? 0.0f : r[III];
}

/* pars caudae inter nodos @ab et @ad; capita in partes vicinas intrant,
 * ut flexa non hiet */
interior vacuum
_partem_caudae (
           IncolaFabrica* f,
                 Maculae* m,
                     s32  articulus,
                     f32  ab,
                     f32  ad,
                     i32  latera,
        constans Sparsio* s)
{
          IncolaAnulus a[X];
    StereometriaVector u = _v(1.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 t = k == ZEPHYRUM ? ab - 0.30f : k == IX && ad < 8.9f ? ad
            + 0.25f : _miscere(ab - 0.10f, ad < 8.9f ? ad + 0.10f : ad,
                (f32)(k - I) / (ad < 8.9f ? 7.0f : 8.0f));
        StereometriaVector p;
        StereometriaVector q;
        StereometriaVector n;
                       f32 r;
                       f32 alius;

        t = t < 0.0f ? 0.0f : t;
        _in_cauda(t, &p, &r);
        _in_cauda(t > 0.05f ? t - 0.05f : 0.0f, &q, &alius);
        _in_cauda(t < 8.9f ? t + 0.05f : 9.0f, &n, &alius);
        n = stereometria_normalizare(stereometria_subtrahere(n, q));
        /* axis transversus sine torsione sequitur */
        u = stereometria_normalizare(stereometria_subtrahere(u,
            stereometria_scalare(n, stereometria_productum(u, n))));
        si (k == ZEPHYRUM || (k == IX && ad < 8.9f))
        {
            r = 0.0f;
        }
        a[k].centrum  = p;
        a[k].u        = stereometria_scalare(u, r);
        a[k].v = stereometria_scalare(stereometria_crux(u, n),
            r);
        a[k].dentes = 0.0f;
    }
    _cutem(f, m, articulus, a, X, latera, s, I);
}

interior vacuum
_caudam (
    IncolaFabrica* f,
          Maculae* m)
{
    hic_manens constans Sparsio IN_CAUDA   = { XXII, 1.4f, 7.8f,
        -180.0f,
        180.0f, 0.044f, 0.054f, CXXI };
    hic_manens constans Sparsio IN_APICE   = { XXXVI, 1.3f, 7.8f,
        -180.0f, 180.0f, 0.058f, 0.046f, CXXIII };
    hic_manens constans Sparsio IN_CUSPIDE = { XXXII, 1.2f, 7.8f,
        -180.0f, 180.0f, 0.044f, 0.018f, CXXVII };

    _partem_caudae(f, m, HEROIS_CAUDA, 0.0f, (f32)NODUS_APICIS, XVI,
        &IN_CAUDA);
    _partem_caudae(f, m, HEROIS_CAUDA_APEX, (f32)NODUS_APICIS,
        (f32)NODUS_CUSPIDIS, XVI, &IN_APICE);
    _partem_caudae(f, m, HEROIS_CAUDA_CUSPIS, (f32)NODUS_CUSPIDIS, 9.0f,
        XII, &IN_CUSPIDE);
}


/* ==================================================
 * Instrumenta
 * ================================================== */

/* spatium instrumenti: @a secundum manubrium (cuspis +), @b trans, @n
 * frons */
nomen structura {
    StereometriaVector o;
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector n;
} Sedes;

interior Sedes
_sedes (
    StereometriaVector o,
    StereometriaVector a,
    StereometriaVector n)
{
    Sedes s;

    s.o = o;
    s.a = stereometria_normalizare(a);
    s.b = stereometria_normalizare(stereometria_crux(s.a, n));
    s.n = stereometria_crux(s.b, s.a);
    redde s;
}

interior StereometriaVector
_in_sede (
    constans Sedes* s,
               f32  a,
               f32  b,
               f32  n)
{
    redde stereometria_addere(s->o, stereometria_addere(
        stereometria_scalare(s->a, a), stereometria_addere(
            stereometria_scalare(s->b, b), stereometria_scalare(s->n,
                n))));
}

/* virga recta inter altitudines */
interior vacuum
_virgam (
     IncolaFabrica* f,
               s32  nodus,
               i32  genus,
    constans Sedes* s,
      constans f32* alta,
      constans f32* radii,
               i32  numerus,
               i32  latera)
{
    IncolaAnulus a[VIII];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k].centrum  = _in_sede(s, alta[k], 0.0f, 0.0f);
        a[k].u        = stereometria_scalare(s->b, radii[k]);
        a[k].v        = stereometria_scalare(s->n, radii[k]);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, nodus, genus, a, numerus, latera, -180.0f,
        180.0f, NIHIL);
}

/* pala: ansa ad imum, lamina rubiginosa ad summum */
interior vacuum
_palam (
     IncolaFabrica* f,
               s32  nodus,
    constans Sedes* s)
{
    hic_manens constans f32 HASTA[VI]         = { -1.20f, -1.19f,
        -0.40f,
        0.40f, 0.78f, 0.80f };
    hic_manens constans f32 HASTAE_RADII[VI]  = { 0.0f, 0.036f, 0.033f,
        0.033f, 0.036f, 0.0f };
    hic_manens constans f32 COLLUM[V]         = { 0.60f, 0.61f, 0.76f,
        0.98f, 1.06f };
    hic_manens constans f32 COLLI_RADII[V]    = { 0.0f, 0.044f, 0.046f,
        0.032f, 0.0f };
    /* altitudo, dimidia latitudo */
    hic_manens constans f32 LAMINA[IX][II] = {
        { 0.730f, 0.185f }, { 0.755f, 0.250f }, { 0.880f, 0.262f },
        { 1.020f, 0.256f }, { 1.150f, 0.232f }, { 1.260f, 0.188f },
        { 1.345f, 0.126f }, { 1.405f, 0.062f }, { 1.430f, 0.012f }
    };
    IncolaCancellus facies[II];
                i32 o;
                i32 k;

    _virgam(f, nodus, P_LIGNUM, s, HASTA, HASTAE_RADII, VI, VIII);
    _virgam(f, nodus, P_FERRUM, s, COLLUM, COLLI_RADII, V, VIII);
    per (k = ZEPHYRUM; k < II; k++)
    {
        facies[k].ordines   = IX;
        facies[k].columnae  = VII;
    }
    per (o = ZEPHYRUM; o < IX; o++)
    {
        facies[ZEPHYRUM].centra[o]  = _in_sede(s, LAMINA[o][ZEPHYRUM],
            0.0f, -ULTRA);
        facies[I].centra[o]         = _in_sede(s, LAMINA[o][ZEPHYRUM],
            0.0f, ULTRA);
        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 m      = ((f32)k - 3.0f) / 3.0f;
            f32 cavum  = 0.050f * m * m - 0.014f;
            f32 crassum = k == ZEPHYRUM || k == VI || o == ZEPHYRUM || o
                == VIII ? 0.0f : 0.011f;

            facies[ZEPHYRUM].puncta[o][k] = _in_sede(s, LAMINA[o][
                ZEPHYRUM], m * LAMINA[o][I], cavum + crassum);
            facies[I].puncta[o][k] = _in_sede(s, LAMINA[o][ZEPHYRUM], m
                * LAMINA[o][I], cavum - crassum);
        }
    }
    incola_fabrica_cancellum(f, nodus, P_FERRUGO, &facies[ZEPHYRUM],
        NIHIL);
    incola_fabrica_cancellum(f, nodus, P_FERRUGO, &facies[I], NIHIL);
    {
        /* ansa: arcus ligneus et transtrum */
        StereometriaVector via[V];
                       f32 radii[V];

        per (o = ZEPHYRUM; o < II; o++)
        {
            f32 l = o ? -1.0f : 1.0f;

            via[ZEPHYRUM]  = _in_sede(s, -1.13f, 0.0f, 0.0f);
            via[I]         = _in_sede(s, -1.22f, l * 0.030f, 0.0f);
            via[II]        = _in_sede(s, -1.30f, l * 0.082f, 0.0f);
            via[III]       = _in_sede(s, -1.39f, l * 0.092f, 0.0f);
            via[IV]        = _in_sede(s, -1.47f, l * 0.088f, 0.0f);
            per (k = ZEPHYRUM; k < V; k++)
            {
                radii[k] = 0.027f;
            }
            heros_tubum(f, nodus, P_LIGNUM, via, radii, V, VI, NIHIL);
        }
        via[ZEPHYRUM]    = _in_sede(s, -1.465f, -0.130f, 0.0f);
        via[I]           = _in_sede(s, -1.465f, -0.128f, 0.0f);
        via[II]          = _in_sede(s, -1.465f, 0.128f, 0.0f);
        via[III]         = _in_sede(s, -1.465f, 0.130f, 0.0f);
        radii[ZEPHYRUM]  = 0.0f;
        radii[I]         = 0.037f;
        radii[II]        = 0.037f;
        radii[III]       = 0.0f;
        heros_tubum(f, nodus, P_LIGNUM, via, radii, IV, VIII, NIHIL);
    }
}

/* rutabulum: virga ferrea, uncus duplex ad cuspidem, simplex post */
interior vacuum
_rutabulum (
     IncolaFabrica* f,
               s32  nodus,
    constans Sedes* s)
{
    StereometriaVector via[VI];
                   f32 radii[VI];
                   i32 k;

    via[ZEPHYRUM]  = _in_sede(s, -0.44f, 0.0f, 0.085f);
    via[I]         = _in_sede(s, -0.47f, 0.0f, 0.030f);
    via[II]        = _in_sede(s, -0.42f, 0.0f, 0.0f);
    via[III]       = _in_sede(s, 0.74f, 0.0f, 0.0f);
    via[IV]        = _in_sede(s, 0.80f, 0.0f, -0.030f);
    via[V]         = _in_sede(s, 0.79f, 0.0f, -0.130f);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        radii[k] = k == ZEPHYRUM || k == V ? 0.014f : 0.021f;
    }
    heros_tubum(f, nodus, P_FERRUM, via, radii, VI, VI, NIHIL);
    via[ZEPHYRUM]    = _in_sede(s, 0.66f, 0.0f, 0.0f);
    via[I]           = _in_sede(s, 0.70f, 0.0f, -0.030f);
    via[II]          = _in_sede(s, 0.69f, 0.0f, -0.115f);
    radii[ZEPHYRUM]  = 0.018f;
    radii[I]         = 0.018f;
    radii[II]        = 0.012f;
    heros_tubum(f, nodus, P_FERRUM, via, radii, III, VI, NIHIL);
}


/* ==================================================
 * Favilla
 * ================================================== */

interior vacuum
_favillam (
    IncolaFabrica* f)
{
    hic_manens constans f32 FLAMMA[VII][IV] = {
        { 0.500f, 2.500f, -0.110f, 0.0f },
        { 0.500f, 2.530f, -0.110f, 0.105f },
        { 0.510f, 2.640f, -0.120f, 0.136f },
        { 0.535f, 2.790f, -0.140f, 0.100f },
        { 0.520f, 2.940f, -0.156f, 0.066f },
        { 0.480f, 3.070f, -0.160f, 0.034f },
        { 0.500f, 3.200f, -0.170f, 0.0f }
    };
    StereometriaVector via[VII];
                   f32 radii[VII];
           IncolaRegio regiones[II];
                   s32 nodus = (s32)HEROIS_FAVILLA;
                   i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    heros_globum(f, nodus, P_FAVILLA, 0.480f, 2.590f, 0.040f, 0.094f,
        0.092f, 0.090f, XII, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        heros_globum(f, nodus, P_NIGRUM, 0.480f + s * 0.040f, 2.596f,
            0.120f, 0.021f, 0.025f, 0.012f, VIII, &regiones[ZEPHYRUM]);
    }
    /* crura IV brevia, umero insident */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 s = k % II ? -1.0f : 1.0f;
        f32 z = k < II ? 0.050f : -0.030f;

        via[ZEPHYRUM]    = _v(0.480f + s * 0.036f, 2.530f, 0.04f + z
            * 0.6f);
        via[I]           = _v(0.480f + s * 0.090f, 2.480f, 0.04f + z);
        via[II]          = _v(0.480f + s * 0.104f, 2.410f, 0.04f + z
            * 1.3f);
        radii[ZEPHYRUM]  = 0.034f;
        radii[I]         = 0.027f;
        radii[II]        = 0.014f;
        heros_tubum(f, nodus, P_FAVILLA, via, radii, III, VI,
            &regiones[I]);
    }
    per (k = ZEPHYRUM; k < VII; k++)
    {
        via[k] = _v(FLAMMA[k][ZEPHYRUM], FLAMMA[k][I],
            FLAMMA[k][II]);
        radii[k] = FLAMMA[k][III];
    }
    heros_tubum(f, HEROIS_FLAMMA, P_FLAMMA, via, radii, VII, VIII,
        NIHIL);
    /* linguae minores, foras et retro */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -0.8f : 1.0f;

        via[ZEPHYRUM]    = _v(0.505f + s * 0.060f, 2.600f, -0.130f);
        via[I]           = _v(0.515f + s * 0.125f, 2.740f, -0.150f);
        via[II]          = _v(0.505f + s * 0.120f, 2.850f, -0.170f);
        via[III]         = _v(0.525f + s * 0.145f, 2.960f, -0.180f);
        radii[ZEPHYRUM]  = 0.070f;
        radii[I]         = 0.050f;
        radii[II]        = 0.026f;
        radii[III]       = 0.0f;
        heros_tubum(f, HEROIS_FLAMMA, P_FLAMMA, via, radii, IV, VI,
            NIHIL);
    }
}


/* ==================================================
 * Cognatus faber ferrarius
 * ================================================== */

/* perspicilla in frontem sublata: oculi patent */
interior vacuum
_frontalia (
    IncolaFabrica* f)
{
    hic_manens constans f32 CYLINDRUS[VIII][II] = {
        { 0.140f, 0.0f }, { 0.152f, 0.030f }, { 0.152f, 0.110f },
        { 0.176f, 0.115f }, { 0.180f, 0.165f }, { 0.166f, 0.185f },
        { 0.132f, 0.185f }, { 0.124f, 0.150f }
    };
    IncolaRegio regio;
            s32 nodus = (s32)HEROIS_PERSPICILLA;
     HerosPlaga p[II];
            i32 k;
            i32 j;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector n = stereometria_normalizare(_v(s * 0.20f,
            0.62f, 0.78f));
        StereometriaVector u = stereometria_normalizare(
            stereometria_crux(_v(0.0f, 1.0f, 0.0f), n));
        StereometriaVector v = stereometria_crux(n, u);
        StereometriaVector o = _v(s * 0.190f, 3.170f, 0.190f);
              IncolaAnulus a[VIII];

        per (j = ZEPHYRUM; j < VIII; j++)
        {
            a[j].centrum = stereometria_addere(o,
                stereometria_scalare(n, CYLINDRUS[j][I]));
            a[j].u = stereometria_scalare(u, CYLINDRUS[j][ZEPHYRUM]);
            a[j].v = stereometria_scalare(v, CYLINDRUS[j][ZEPHYRUM]);
            a[j].dentes = 0.0f;
        }
        incola_fabrica_anulos(f, nodus, P_AES, a, VIII, XVI, -180.0f,
            180.0f, &regio);
        incola_fabrica_globum(f, nodus, P_VITRUM, stereometria_addere(o,
            stereometria_scalare(n, 0.148f)), stereometria_scalare(u,
                0.128f), stereometria_scalare(v, 0.128f),
                stereometria_scalare(n, 0.022f), XII, NIHIL);
    }
    incola_fabrica_capsam(f, nodus, P_AES, P_AES, _v(0.0f, 3.262f,
        0.306f), _v(0.040f, 0.0f, 0.0f), _v(0.0f, 0.022f, -0.018f),
        _v(0.0f, 0.016f, 0.020f));
    /* lorum circa occiput */
    p[ZEPHYRUM].y         = 3.190f;
    p[ZEPHYRUM].rx        = 0.345f;
    p[ZEPHYRUM].radius_z  = 0.326f;
    p[ZEPHYRUM].z         = -0.004f;
    p[ZEPHYRUM].ab        = 50.0f;
    p[ZEPHYRUM].ad        = 310.0f;
    p[I]                  = p[ZEPHYRUM];
    p[I].y                = 3.105f;
    p[I].rx               = 0.396f;
    p[I].radius_z         = 0.366f;
    p[I].z                = 0.002f;
    heros_pannum(f, nodus, P_CORIUM, HEROS_SINE_INTUS, p, II, XX,
        0.030f, FALSUM);
}

/* praecinctorium coriaceum, cingulum latum cum caelis */
interior vacuum
_corium (
    IncolaFabrica* f)
{
    hic_manens constans HerosPlaga PECTORALE[VI] = {
        { ORA_SUMMA, 0.466f, 0.409f, 0.0f, -50.0f, 50.0f },
        { 2.080f, 0.474f, 0.421f, 0.0f, -60.0f, 60.0f },
        { 1.950f, 0.478f, 0.430f, 0.0f, -74.0f, 74.0f },
        { 1.840f, 0.482f, 0.436f, 0.0f, -92.0f, 92.0f },
        { 1.760f, 0.486f, 0.440f, 0.0f, -108.0f, 108.0f },
        { 1.660f, 0.490f, 0.444f, 0.0f, -118.0f, 118.0f }
    };
    hic_manens constans HerosPlaga FALDA[VI] = {
        { 1.700f, 0.492f, 0.446f, 0.0f, 0.0f, 116.0f },
        { 1.460f, 0.506f, 0.461f, 0.0f, 0.0f, 116.0f },
        { 1.220f, 0.522f, 0.476f, 0.0f, 0.0f, 114.0f },
        { 0.980f, 0.538f, 0.492f, 0.0f, 0.0f, 111.0f },
        { 0.740f, 0.554f, 0.506f, 0.0f, 0.0f, 106.0f },
        { PELLIS_IMA, 0.570f, 0.520f, 0.0f, 0.0f, 98.0f }
    };
    hic_manens constans HerosPlaga CINGULUM[III] = {
        { 1.775f, 0.512f, 0.466f, 0.0f, -178.0f, 178.0f },
        { 1.705f, 0.520f, 0.474f, 0.0f, -178.0f, 178.0f },
        { 1.635f, 0.516f, 0.470f, 0.0f, -178.0f, 178.0f }
    };
    hic_manens constans f32 CLAVI[V] = { 2.145f, 2.00f, 1.86f, 1.48f,
        1.20f };
    IncolaRegio regio;
            i32 k;
            i32 j;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    heros_pannum(f, HEROIS_CORPUS, P_PELLIS, P_LINTEUM_INTUS, PECTORALE,
        VI, XX, 0.034f, FALSUM);
    heros_pannum(f, HEROIS_CORPUS, P_CORIUM, HEROS_SINE_INTUS, CINGULUM,
        III, XXIV, 0.030f, FALSUM);
    heros_capsam(f, HEROIS_CORPUS, P_AES, 0.0f, 1.705f, 0.492f, 0.095f,
        0.078f, 0.016f);
    heros_capsam(f, HEROIS_CORPUS, P_NIGRUM, 0.0f, 1.705f, 0.502f,
        0.060f, 0.045f, 0.010f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        heros_pannum(f, (s32)(HEROIS_LACINIA_SINISTRA + k), P_PELLIS,
            P_LINTEUM_INTUS, FALDA, VI, X, 0.034f, (b32)k);
        /* clavi aenei in pectoralis ora */
        per (j = ZEPHYRUM; j < III; j++)
        {
            f64 g = (f64)((44.0f + 10.0f * (f32)j) * GRADUS);

            heros_bullam(f, HEROIS_CORPUS, P_AES, _v(s * (0.478f
                + 0.006f * (f32)j) * (f32)sin(g), CLAVI[j], (0.424f
                    + 0.011f * (f32)j) * (f32)cos(g)), _v(s
                        * (f32)sin(g), 0.0f, (f32)cos(g)), 0.030f,
                        &regio);
        }
    }
    /* caela III et terebra in cingulo, ad latus dextrum */
    per (k = ZEPHYRUM; k < III; k++)
    {
                       f64 g = (f64)((-58.0f - 13.0f * (f32)k)
                           * GRADUS);
        StereometriaVector via[IV];
                       f32 radii[IV];
                       f32 x = 0.548f * (f32)sin(g);
                       f32 z = 0.502f * (f32)cos(g);
                       f32 h = 0.035f * (f32)(k % II);

        via[ZEPHYRUM]    = _v(x, 1.905f + h, z);
        via[I]           = _v(x, 1.890f + h, z);
        via[II]          = _v(x * 1.01f, 1.600f + h, z * 1.01f);
        via[III]         = _v(x * 1.02f, 1.515f + h, z * 1.02f);
        radii[ZEPHYRUM]  = 0.0f;
        radii[I]         = 0.030f;
        radii[II]        = 0.024f;
        radii[III]       = 0.0f;
        heros_tubum(f, HEROIS_CORPUS, k == I ? P_LIGNUM : P_FERRUM, via,
            radii, IV, VI, NIHIL);
    }
}

/* manica supra cubitum convoluta */
interior vacuum
_manicam_brevem (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea MANICA[VI] = {
        { 2.48f, 0.0f, 0.0f, 0.0f }, { 2.45f, 0.105f, 0.125f, 0.0f },
        { 2.34f, 0.176f, 0.192f, 0.0f }, { 2.18f, 0.194f, 0.210f,
            0.0f },
        { 2.09f, 0.192f, 0.208f, 0.0f }, { 2.08f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea VOLUMEN[VI] = {
        { 2.17f, 0.170f, 0.185f, 0.0f }, { 2.155f, 0.214f, 0.230f,
            0.0f },
        { 2.10f, 0.224f, 0.240f, 0.0f }, { 2.045f, 0.212f, 0.228f,
            0.0f },
        { 2.03f, 0.160f, 0.170f, 0.0f }, { 2.029f, 0.0f, 0.0f, 0.0f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    f32 x         = latus ? -0.43f : 0.43f;

    heros_lineas(f, superior, P_TESSELLA, x, MANICA, VI, XIV, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, superior, P_TESSELLA, x, VOLUMEN, VI, XIV, 0.0f,
        &regiones[I]);
}

/* cutis nuda maculata, lorum ad carpum */
interior vacuum
_lacertum (
    IncolaFabrica* f,
          Maculae* m,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea HUMERUS[V] = {
        { 2.14f, 0.0f, 0.0f, 0.0f }, { 2.12f, 0.155f, 0.165f, 0.0f },
        { 1.98f, 0.165f, 0.175f, 0.0f }, { 1.84f, 0.150f, 0.160f,
            0.0f },
        { 1.74f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea CUBITUS[VII] = {
        { 2.04f, 0.0f, 0.0f, 0.0f }, { 1.98f, 0.142f, 0.152f, 0.0f },
        { 1.88f, 0.176f, 0.186f, 0.0f }, { 1.76f, 0.172f, 0.180f,
            0.0f },
        { 1.62f, 0.126f, 0.132f, 0.0f }, { 1.51f, 0.104f, 0.108f,
            0.0f },
        { 1.48f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea LORUM[IV] = {
        { 1.615f, 0.110f, 0.114f, 0.0f }, { 1.605f, 0.142f, 0.148f,
            0.0f },
        { 1.525f, 0.126f, 0.131f, 0.0f }, { 1.515f, 0.090f, 0.094f,
            0.0f }
    };
    hic_manens constans Sparsio IN_HUMERO = { IV, 1.6f, 3.0f, -180.0f,
        180.0f, 0.026f, 0.026f, CXXXI };
    hic_manens constans Sparsio IN_CUBITO = { XII, 1.4f, 4.2f, -180.0f,
        180.0f, 0.030f, 0.022f, CXXXVII };
    Sparsio s[II];
        s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
        f32 signum    = latus ? -1.0f : 1.0f;

    s[ZEPHYRUM]        = IN_HUMERO;
    s[I]               = IN_CUBITO;
    s[ZEPHYRUM].semen += latus * VII;
    s[I].semen        += latus * VII;
    _cutem_linearum(f, m, superior, signum * 0.43f, HUMERUS, V, XII, s,
        I);
    _cutem_linearum(f, m, superior + I, signum * 0.42f, CUBITUS, VII,
        XIV, s + I, I);
    heros_lineas(f, superior + I, P_CORIUM, signum * 0.42f, LORUM, IV,
        XIV, 0.0f, &regiones[ZEPHYRUM]);
    _pugnum(f, latus, P_CUTIS, &regiones[I]);
}

/* malleus fabrilis: caput ad summum, facies plana qua ferit retro,
 * acies ante */
interior vacuum
_malleum (
     IncolaFabrica* f,
               s32  nodus,
    constans Sedes* s)
{
    hic_manens constans f32 HASTA[VI]   = { -0.30f, -0.29f, -0.10f,
        0.30f, 0.70f, 0.71f };
    hic_manens constans f32 RADII[VI]   = { 0.0f, 0.046f, 0.040f,
        0.034f, 0.036f, 0.0f };
    /* secundum faciem; dimidia altitudo et latitudo */
    hic_manens constans f32 CAPUT[VIII][III] = {
        { 0.265f, 0.0f, 0.0f }, { 0.265f, 0.112f, 0.112f },
        { 0.235f, 0.124f, 0.124f }, { 0.120f, 0.100f, 0.100f },
        { -0.100f, 0.100f, 0.100f }, { -0.235f, 0.030f, 0.112f },
        { -0.250f, 0.018f, 0.104f }, { -0.250f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VIII];
             i32 k;

    _virgam(f, nodus, P_LIGNUM, s, HASTA, RADII, VI, VIII);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        a[k].centrum  = _in_sede(s, 0.60f, 0.0f,
            -CAPUT[k][ZEPHYRUM]);
        a[k].u        = stereometria_scalare(s->b, -CAPUT[k][II]);
        a[k].v        = stereometria_scalare(s->a, CAPUT[k][I]);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, nodus, P_CHALYBS, a, VIII, VIII, -180.0f,
        180.0f, NIHIL);
}

/* forceps solea equina candente */
interior vacuum
_forcipem (
     IncolaFabrica* f,
               s32  nodus,
    constans Sedes* s)
{
    StereometriaVector via[IX];
                   f32 radii[IX];
                   i32 k;
                   i32 j;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 l = k ? -1.0f : 1.0f;

        via[ZEPHYRUM]  = _in_sede(s, -0.46f, l * 0.085f, 0.0f);
        via[I]         = _in_sede(s, -0.20f, l * 0.050f, 0.0f);
        via[II]        = _in_sede(s, 0.16f, l * 0.038f, 0.0f);
        via[III]       = _in_sede(s, 0.36f, 0.0f, l * 0.016f);
        via[IV]        = _in_sede(s, 0.48f, -l * 0.062f, 0.0f);
        via[V]         = _in_sede(s, 0.58f, -l * 0.050f, l * 0.030f);
        via[VI]        = _in_sede(s, 0.70f, -l * 0.012f, l * 0.036f);
        per (j = ZEPHYRUM; j < VII; j++)
        {
            radii[j] = j == ZEPHYRUM || j == VI ? 0.016f : 0.023f;
        }
        heros_tubum(f, nodus, P_FERRUM, via, radii, VII, VI, NIHIL);
    }
    heros_bullam(f, nodus, P_FERRUM, _in_sede(s, 0.36f, 0.0f, 0.040f),
        s->n, 0.036f, NIHIL);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f64 g = (f64)((180.0f + 145.0f * ((f32)k - 4.0f) / 4.0f)
            * GRADUS);

        via[k]    = _in_sede(s, 0.845f + 0.165f * (f32)cos(g), 0.145f
            * (f32)sin(g), 0.0f);
        radii[k]  = k == ZEPHYRUM || k == VIII ? 0.026f : 0.036f;
    }
    heros_tubum(f, nodus, P_FERVENS, via, radii, IX, VI, NIHIL);
}


/* ==================================================
 * Exposita
 * ================================================== */

interior StereometriaVector
_nodus_caudae (
    i32 k)
{
    redde _v(CAUDA[k][ZEPHYRUM], CAUDA[k][I], CAUDA[k][II]);
}

/* quae in corpore communi aliter sedent */


/* ==================================================
 * Partes
 * ================================================== */

/* maculae partis unius: pictor eas per notas texelli legit */
interior vacuum
_maculas_incipere (
    IncolaFabrica* f,
          Maculae* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    incola_fabrica_notare(f, m);
    incola_fabrica_lucere(f, P_MACULA);
}

interior vacuum
_pars_capitis (
    IncolaFabrica* f)
{
    Maculae m;

    _maculas_incipere(f, &m);
    incola_fabrica_cardinem_ponere(f, HEROIS_OCULUS_SINISTER, _v(0.225f,
        3.030f, 0.325f));
    incola_fabrica_cardinem_ponere(f, HEROIS_OCULUS_DEXTER, _v(-0.225f,
        3.030f, 0.325f));
    _caput(f, &m);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_bracchiorum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VI];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _bracchium(f, ZEPHYRUM, HEROS_MANICAE | HEROS_MANUS,
        regiones);
    _bracchium(f, I, HEROS_MANICAE | HEROS_MANUS,
        regiones);
}

/* coxae sub vestimento, crura, pedes */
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
    Maculae m;

    _maculas_incipere(f, &m);
    _coxas(f, &m);
    _crus(f, &m, ZEPHYRUM);
    _crus(f, &m, I);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_caudae (
    IncolaFabrica* f)
{
    Maculae m;

    _maculas_incipere(f, &m);
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_APEX, _nodus_caudae(
        NODUS_APICIS));
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_CUSPIS,
        _nodus_caudae(
        NODUS_CUSPIDIS));
    _caudam(f, &m);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_vestis (
    IncolaFabrica* f)
{
    _praecinctorium(f);
    _lora(f);
}

interior vacuum
_pars_favillae (
    IncolaFabrica* f)
{
    incola_fabrica_lucere(f, P_MACULA);
    incola_fabrica_cardinem_ponere(f, HEROIS_FAVILLA, _v(0.480f, 2.440f,
        0.020f));
    incola_fabrica_cardinem_ponere(f, HEROIS_FLAMMA, _v(0.500f, 2.480f,
        -0.120f));
    _favillam(f);
}

/* in manu; quiescens in tergo oblique, ansa ad coxam sinistram ante
 * caudam */
interior vacuum
_pars_palae (
    IncolaFabrica* f)
{
    StereometriaVector tergum = _v(0.050f, 2.100f, -0.520f);
                 Sedes s = _sedes(heros_articuli_locus(HEROIS_BACULUM),
                     _v(0.0f, 1.0f, 0.0f), _v(0.0f, 0.0f, 1.0f));

    _palam(f, HEROIS_BACULUM, &s);
    incola_fabrica_cardinem_ponere(f, HEROIS_BACULUM_SARCINAE, tergum);
    s = _sedes(tergum, _v(-0.75f, 1.0f, 0.0f), _v(0.0f, 0.0f, -1.0f));
    _palam(f, HEROIS_BACULUM_SARCINAE, &s);
}

/* cubito flexo fere iacet, intro versum */
interior vacuum
_pars_rutabuli (
    IncolaFabrica* f)
{
    Sedes s = _sedes(heros_articuli_locus(HEROIS_RUTABULUM), _v(
        HEROIS_RUTABULI_DIRECTIO), _v(0.0f, 0.62f, 0.72f));

    _rutabulum(f, HEROIS_RUTABULUM, &s);
}

/* cognatus: cutis eadem, maculis latis et flavis */
interior vacuum
_latas_incipere (
    IncolaFabrica* f,
          Maculae* m)
{
    _maculas_incipere(f, m);
    m->latae = VERUM;
}

interior vacuum
_pars_verticis (
    IncolaFabrica* f)
{
    Maculae m;

    _latas_incipere(f, &m);
    incola_fabrica_cardinem_ponere(f, HEROIS_OCULUS_SINISTER, _v(0.225f,
        3.030f, 0.325f));
    incola_fabrica_cardinem_ponere(f, HEROIS_OCULUS_DEXTER, _v(-0.225f,
        3.030f, 0.325f));
    _caput(f, &m);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_frontalium (
    IncolaFabrica* f)
{
    _frontalia(f);
}

interior vacuum
_pars_corii (
    IncolaFabrica* f)
{
    _corium(f);
    _lora(f);
}

interior vacuum
_pars_lacertorum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[VI];
        Maculae m;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _latas_incipere(f, &m);
    _lacertum(f, &m, ZEPHYRUM, regiones);
    _lacertum(f, &m, I, regiones);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_voluminum (
    IncolaFabrica* f)
{
    IncolaRegio regiones[II];

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _manicam_brevem(f, ZEPHYRUM, regiones);
    _manicam_brevem(f, I, regiones);
}

interior vacuum
_pars_vestigiorum (
    IncolaFabrica* f)
{
    Maculae m;

    _latas_incipere(f, &m);
    _coxas(f, &m);
    _crus(f, &m, ZEPHYRUM);
    _crus(f, &m, I);
    incola_fabrica_notare(f, NIHIL);
}

interior vacuum
_pars_cerci (
    IncolaFabrica* f)
{
    Maculae m;

    _latas_incipere(f, &m);
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_APEX, _nodus_caudae(
        NODUS_APICIS));
    incola_fabrica_cardinem_ponere(f, HEROIS_CAUDA_CUSPIS,
        _nodus_caudae(NODUS_CUSPIDIS));
    _caudam(f, &m);
    incola_fabrica_notare(f, NIHIL);
}

/* in manu; quiescens in cingulo a tergo, capite sursum */
interior vacuum
_pars_mallei (
    IncolaFabrica* f)
{
    StereometriaVector tergum = _v(0.300f, 1.640f, -0.500f);
                 Sedes s = _sedes(heros_articuli_locus(HEROIS_BACULUM),
                     _v(0.0f, 1.0f, 0.0f), _v(0.0f, 0.0f, 1.0f));

    _malleum(f, HEROIS_BACULUM, &s);
    incola_fabrica_cardinem_ponere(f, HEROIS_BACULUM_SARCINAE, tergum);
    s = _sedes(tergum, _v(0.15f, 1.0f, 0.0f), _v(1.0f, 0.0f, 0.0f));
    _malleum(f, HEROIS_BACULUM_SARCINAE, &s);
}

interior vacuum
_pars_forcipis (
    IncolaFabrica* f)
{
    Sedes s = _sedes(heros_articuli_locus(HEROIS_RUTABULUM), _v(
        HEROIS_RUTABULI_DIRECTIO), _v(0.0f, 0.62f, 0.72f));

    incola_fabrica_lucere(f, P_MACULA);
    _forcipem(f, HEROIS_RUTABULUM, &s);
}

hic_manens constans HerosPars PARTES[] = {
    { "caput", _pars_capitis, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "perspicilla", _perspicilla, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "truncus", _camisiam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestis", _pars_vestis, HEROIS_SALAMANDRAE_VESTIS, -1, { 0.0f,
        0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manicae", _pars_manicarum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "manus", _pars_manuum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _pars_caudae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "favilla", _pars_favillae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pala", _pars_palae, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "rutabulum", _pars_rutabuli, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    /* cognati fabri ferrarii: heroes/smith.stml */
    { "vertex", _pars_verticis, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "frontalia", _pars_frontalium, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "corium", _pars_corii, HEROIS_SALAMANDRAE_VESTIS, -1, { 0.0f,
        0.0f, 0.0f } },
    { "lacerti", _pars_lacertorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "volumina", _pars_voluminum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestigia", _pars_vestigiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cercus", _pars_cerci, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "malleus", _pars_mallei, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "forceps", _pars_forcipis, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "salamandra", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_salamandrae_genus (vacuum)
{
    redde &GENUS;
}

Statua*
heros_salamandra (
    Piscina* piscina)
{
    IncolaFabrica* f = incola_fabrica_creare(piscina, _pingere, NIHIL);
           Statua* statua;
    HerosMensurae  mensurae;
              i32  k;

    si (!f)
    {
        redde NIHIL;
    }
    heros_mensurae(&mensurae);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        (vacuum)incola_fabrica_articulus(f, heros_articuli_titulus(k),
            heros_articuli_parens(k), heros_articuli_locus(k),
            stereometria_quaternio_identitas());
    }
    per (k = ZEPHYRUM; k < PARTES_SALAMANDRAE; k++)
    {
        /* bracchia manicas manusque iam continent */
        si (   PARTES[k].struere != _pars_manicarum
            && PARTES[k].struere != _pars_manuum)
        {
            PARTES[k].struere(f);
        }
    }
    statua = incola_fabrica_finire(f, mensurae.scala);
    si (statua)
    {
        /* quies: pala in tergo; cycli eam in manum dant */
        statua->nodi[HEROIS_BACULUM].scala    = _v(0.0f, 0.0f, 0.0f);
        statua->nodi[HEROIS_RUTABULUM].scala  = _v(0.0f, 0.0f, 0.0f);
        statua->nodi[HEROIS_SCINTILLA].scala  = _v(0.0f, 0.0f, 0.0f);
    }
    redde statua;
}
