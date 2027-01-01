/* heros_cunicula.c - cunicula sarcinatrix (heros_cunicula.h)
 *
 * Mensurae ex tabula Francisci (frons, obliquus, latus, tergum), capite
 * paulo maiore ut ceteris heroibus conveniat. Exemplar emptum non
 * adhibetur. */

#include "heros_cunicula.h"
#include "heros.h"
#include "heros_formae.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define GRADUS         (STEREOMETRIA_PI / 180.0f)
#define ULTRA          20.0f

#define STOLAE_SUMMUM  1.88f
#define STOLAE_IMUM    0.28f
#define STOLAE_ORDINES IX
#define STOLAE_LATERA  VIII      /* cuiusque plagae */
#define STOLAE_RATIO   0.90f     /* radius_z / radius_x */
#define VIAE_MAXIMAE   XVI

nomen enumeratio {
    P_PILI = ZEPHYRUM, P_ROSTRUM, P_NASUS, P_OCULUS, P_PALPEBRA,
    P_AURIS_INTUS, P_CAUDA, P_VIBRISSA, P_TAENIA, P_MENSURA, P_LANA,
    P_LANA_INTUS, P_CAMISIA, P_STOLA, P_STOLA_INTUS, P_AES, P_CHALYBS,
    P_LIGNUM, P_FILUM, P_BULLA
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
 * Stola: forma
 * ================================================== */

/* radius x stolae ad altitudinem @y */
interior f32
_stolae_radius (
    f32 y)
{
    f32 u = (STOLAE_SUMMUM - y) / (STOLAE_SUMMUM - STOLAE_IMUM);

    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    redde 0.365f + 0.455f * (f32)pow((f64)u, 0.62);
}

/* a tergo plenior */
interior f32
_stolae_medium (
    f32 y)
{
    redde -0.075f * (STOLAE_SUMMUM - y) / (STOLAE_SUMMUM - STOLAE_IMUM);
}


/* ==================================================
 * Pictores
 * ================================================== */

interior vacuum
_pilos_pingere (
     i8* rgb,
    f32  r,
    f32  g,
    f32  b,
    f32  pili,
    f32  vis)
{
    heros_tingere(rgb, r, g, b, 1.0f + (pili - 1.0f) * vis);
}

/* spicae: puncta V, columnis sulco umbroso divisis */
interior vacuum
_lanam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    i32 c    = (i32)(t->x + 4096) % VI;
    i32 d    = c < III ? II - c : c - III;
    i32 o    = (i32)(t->y + 4096 + (s32)d) % IV;
    f32 lux  = o == ZEPHYRUM ? 0.58f : o == I ? 1.24f : 1.02f;

    si (c == ZEPHYRUM)
    {
        lux *= 0.66f;
    }
    heros_tingere(rgb, 66.0f, 70.0f, 58.0f, lux * heros_granum(t->x,
        t->y, VII));
}

/* lintea stolae: coralina striata, rosea, fusca tessellata, meandrus,
 * rubra tessellata */
nomen enumeratio {
    L_STRIAE = ZEPHYRUM, L_ROSAE, L_FUSCUM, L_MAEANDER, L_RUBRUM
} Linteum;

/* columna cuiusque: 0 = -45 gradus, deinde sinistrorsum */
hic_manens constans i8 LINTEA[XXXII] = {
    L_FUSCUM, L_STRIAE, L_RUBRUM, L_RUBRUM, L_STRIAE, L_ROSAE, L_ROSAE,
    L_FUSCUM, L_STRIAE, L_ROSAE, L_ROSAE, L_STRIAE, L_FUSCUM, L_FUSCUM,
    L_STRIAE, L_ROSAE, L_ROSAE, L_STRIAE, L_FUSCUM, L_RUBRUM, L_RUBRUM,
    L_STRIAE, L_ROSAE, L_ROSAE, L_STRIAE, L_FUSCUM, L_FUSCUM, L_STRIAE,
    L_ROSAE, L_ROSAE, L_MAEANDER, L_MAEANDER
};

interior vacuum
_rosas_pingere (
     i8* rgb,
    f32  trans,      /* a medio lintei, texella */
    s32  y,
    i32  linteum,
    f32  lux)
{
    hic_manens constans f32 ROSA[III] = { 206.0f, 98.0f, 78.0f };
                        i32 q = (i32)(y + 4096 + (s32)linteum * V);
                        i32 o = q % XI;
                        f32 latus = (q / XI) % II ? 1.4f : -1.4f;
                        f32 dx = trans - latus;
                        f32 dy = (f32)o - 3.0f;
                        f32 r = dx * dx + dy * dy;

    si (r < 6.2f)
    {
        /* rosa: centrum obscurius, ora clarior */
        heros_tingere(rgb, ROSA[ZEPHYRUM], ROSA[I], ROSA[II], r < 0.8f
            ? 0.72f : dy < 0.0f ? 1.16f : 0.96f);
        redde;
    }
    si (   (o == VII && _modulus(dx + latus) < 1.2f)
        || (o == VIII && _modulus(dx + latus * 1.6f) < 1.2f))
    {
        heros_tingere(rgb, 104.0f, 122.0f, 70.0f, 1.0f);
        redde;
    }
    heros_tingere(rgb, 236.0f, 202.0f, 156.0f, lux);
}

interior vacuum
_fuscum_pingere (
     i8* rgb,
    s32  x,
    s32  y,
    f32  lux)
{
    i32 a = (i32)(x + 4096) % III;
    i32 b = (i32)(y + 4096) % V;

    si (a != ZEPHYRUM && b > I && b < IV)
    {
        heros_tingere(rgb, 206.0f, 164.0f, 118.0f, lux * (b == II
            ? 1.0f : 0.80f));
        redde;
    }
    heros_tingere(rgb, 58.0f, 60.0f, 56.0f, lux * (a == ZEPHYRUM
        ? 0.90f : 1.16f));
}

interior vacuum
_rubrum_pingere (
     i8* rgb,
    s32  x,
    s32  y,
    f32  lux)
{
    i32 a = (i32)(x + y + 4096) % VII;
    i32 b = (i32)(x - y + 8192) % VII;

    si (a == ZEPHYRUM || b == ZEPHYRUM)
    {
        heros_tingere(rgb, 226.0f, 162.0f, 124.0f, lux);
        redde;
    }
    heros_tingere(rgb, 158.0f, 74.0f, 60.0f, lux * (a < IV && b < IV
        ? 0.80f : a < IV || b < IV ? 1.0f : 1.14f));
}

/* maeander: quadrata angulata in textu */
interior b32
_maeander (
    s32 x,
    s32 y)
{
    hic_manens constans character* FORMA[VI] = {
        "######", "#....#", "#.##.#", "#.#..#", "#.####", "......"
    };

    redde FORMA[(i32)(y + 4098) % VI][(i32)(x + 4098) % VI] == '#';
}

interior vacuum
_stolam_pingere (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    f32 y   = t->locus.y;
    f32 rx  = _stolae_radius(y);
    f32 a   = (f32)atan2((f64)(t->locus.x / rx), (f64)((t->locus.z
        - _stolae_medium(y)) / (rx * STOLAE_RATIO))) / GRADUS;
    f32 u      = (a + 405.0f) / 11.25f;
    i32 c      = (i32)u % XXXII;
    f32 pars   = u - (f32)(i32)u;
    f32 lata   = rx * 0.95f * 11.25f * GRADUS * INCOLA_DENSITAS;
    f32 lux    = heros_granum(t->x, t->y, XIX);
    i32 genus  = LINTEA[c];
    i32 prior  = LINTEA[(c + XXXI) % XXXII];
    i32 post   = LINTEA[(c + I) % XXXII];
    f32 trans;                      /* a sutura sinistra lintei */
    f32 tota  = lata;
    s32 x;
    s32 v     = t->y;

    /* infima pars: fimbria foraminibus, supra eam limbus fuscus */
    si (y < STOLAE_IMUM + 0.075f)
    {
        i32 q = (i32)(t->x + 4096) % IV;

        lux *= (q == I && y < STOLAE_IMUM + 0.052f && y > STOLAE_IMUM
            + 0.024f) ? 0.62f : 1.0f;
        heros_tingere(rgb, 240.0f, 224.0f, 190.0f, lux);
        redde;
    }
    trans = pars * lata;
    si (prior == genus)
    {
        trans  += lata;
        tota   = 2.0f * lata;
    }
    alioquin si (post == genus)
    {
        tota = 2.0f * lata;
    }
    x = (s32)trans;
    /* sutura inter lintea umbram facit; rugae ad cingulum */
    si (trans < 1.0f)
    {
        lux *= 0.74f;
    }
    si (y > STOLAE_SUMMUM - 0.45f && c % II)
    {
        lux *= 0.90f;
    }
    si (y < STOLAE_IMUM + 0.20f)
    {
        _fuscum_pingere(rgb, t->x, v, lux * (y > STOLAE_IMUM + 0.18f
            ? 0.70f : 1.0f));
        redde;
    }
    commutatio (genus)
    {
        casus L_STRIAE:
            si (x % II)
            {
                heros_tingere(rgb, 236.0f, 164.0f, 130.0f, lux);
                redde;
            }
            heros_tingere(rgb, 200.0f, 92.0f, 76.0f, lux);
            redde;
        casus L_ROSAE:
            _rosas_pingere(rgb, trans - tota * 0.5f, v, prior == genus
                ? c - I : c, lux);
            redde;
        casus L_FUSCUM:
            _fuscum_pingere(rgb, x, v, lux);
            redde;
        casus L_MAEANDER:
            si (_maeander(x, v))
            {
                heros_tingere(rgb, 52.0f, 46.0f, 40.0f, lux);
                redde;
            }
            heros_tingere(rgb, 206.0f, 170.0f, 112.0f, lux);
            redde;
        ordinarius:   /* L_RUBRUM */
            _rubrum_pingere(rgb, x, v, lux);
            redde;
    }
}

/* os: linea sub naso, deinde risus parvus */
interior vacuum
_rostrum_pingere (
    constans IncolaTexellum* t,
                         i8* rgb,
                        f32  pili)
{
    f32 x = _modulus(t->locus.x);
    f32 y = t->locus.y;

    si (   t->locus.z > 0.40f && ((x < 0.014f && y < 2.80f
        && y > 2.725f)
        || (x < 0.105f && _modulus(y - 2.715f - x * 0.28f) < 0.013f)))
    {
        heros_tingere(rgb, 88.0f, 54.0f, 40.0f, 1.0f);
        redde;
    }
    _pilos_pingere(rgb, 182.0f, 142.0f, 110.0f, pili, 0.45f);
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
        casus P_PILI:
            _pilos_pingere(rgb, 150.0f, 112.0f, 84.0f, pili, 0.75f);
            redde;
        casus P_ROSTRUM:
            _rostrum_pingere(t, rgb, pili);
            redde;
        casus P_NASUS:
            heros_tingere(rgb, 128.0f, 74.0f, 62.0f, lux);
            redde;
        casus P_OCULUS:
            si (   (x == -I || x == -II) && (y == t->altitudo / II - II
                || y == t->altitudo / II - III))
            {
                heros_tingere(rgb, 250.0f, 246.0f, 238.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 26.0f, 18.0f, 15.0f, 1.0f);
            redde;
        casus P_PALPEBRA:
            heros_tingere(rgb, 206.0f, 162.0f, 120.0f, lux);
            redde;
        casus P_AURIS_INTUS:
            _pilos_pingere(rgb, 206.0f, 126.0f, 100.0f, pili, 0.40f);
            redde;
        casus P_CAUDA:
            _pilos_pingere(rgb, 180.0f, 142.0f, 112.0f, pili, 0.70f);
            redde;
        casus P_VIBRISSA:
            heros_tingere(rgb, 232.0f, 204.0f, 164.0f, 1.0f);
            redde;
        casus P_TAENIA:
            heros_tingere(rgb, 216.0f, 104.0f, 82.0f, (i32)(y + 4096)
                % III == ZEPHYRUM ? 0.72f : lux * 1.04f);
            redde;
        casus P_MENSURA:
            si (   (i32)(y + 4096) % III == ZEPHYRUM && (x
                >= ZEPHYRUM || (i32)(y + 4096) % IX == ZEPHYRUM))
            {
                heros_tingere(rgb, 104.0f, 84.0f, 56.0f, 1.0f);
                redde;
            }
            heros_tingere(rgb, 240.0f, 214.0f, 152.0f, lux);
            redde;
        casus P_LANA:
            _lanam_pingere(t, rgb);
            redde;
        casus P_LANA_INTUS:
            heros_tingere(rgb, 42.0f, 44.0f, 38.0f, lux);
            redde;
        casus P_CAMISIA:
            heros_tingere(rgb, 246.0f, 232.0f, 206.0f, lux
                * (heros_sors(x / II, y / VI, XXIII) < XL ? 0.92f
                    : 1.0f));
            redde;
        casus P_STOLA:
            _stolam_pingere(t, rgb);
            redde;
        casus P_STOLA_INTUS:
            heros_tingere(rgb, 134.0f, 92.0f, 74.0f, lux);
            redde;
        casus P_AES:
            heros_tingere(rgb, 152.0f, 122.0f, 72.0f, lux * (y
                < t->altitudo / III ? 1.22f : 0.94f));
            redde;
        casus P_CHALYBS:
            heros_tingere(rgb, 196.0f, 194.0f, 184.0f, lux);
            redde;
        casus P_LIGNUM:
            heros_tingere(rgb, 196.0f, 146.0f, 94.0f, lux);
            redde;
        casus P_FILUM:
            heros_tingere(rgb, 164.0f, 86.0f, 56.0f, (i32)(y + 4096)
                % II ? 0.76f : 1.10f);
            redde;
        ordinarius:   /* P_BULLA */
            heros_tingere(rgb, 236.0f, 138.0f, 52.0f, lux);
            redde;
    }
}


/* ==================================================
 * Formae communes
 * ================================================== */

/* taenia plana per @viam; @normae: quo facies spectet */
interior vacuum
_taeniam (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
     constans StereometriaVector* normae,
                             i32  numerus,
                             f32  lata,
                             f32  crassa)
{
    IncolaAnulus a[VIAE_MAXIMAE];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector t = stereometria_normalizare(
            stereometria_subtrahere(via[k + I < numerus ? k + I : k],
                via[k ? k - I : k]));
        StereometriaVector w = stereometria_normalizare(
            stereometria_crux(t, normae[k]));

        a[k].centrum  = via[k];
        a[k].u        = stereometria_scalare(w, lata);
        a[k].v        = stereometria_scalare(stereometria_crux(w, t),
            crassa);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, VI, -180.0f,
        180.0f, NIHIL);
}

/* cirrus: conus acutus ab @a versus @b */
interior vacuum
_cirrum (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius,
           IncolaRegio* regio)
{
    StereometriaVector via[III];
                   f32 radii[III];

    via[ZEPHYRUM]    = a;
    via[I]           = stereometria_miscere(a, b, 0.45f);
    via[II]          = b;
    radii[ZEPHYRUM]  = radius;
    radii[I]         = radius * 0.72f;
    radii[II]        = 0.0f;
    heros_tubum(f, articulus, genus, via, radii, III, IV, regio);
}

/* circulus clausus circa @medium in plano @u @v */
interior vacuum
_circulum (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  medium,
    StereometriaVector  u,
    StereometriaVector  v,
                   f32  crassus)
{
    StereometriaVector via[XI];
                   f32 radii[XI];
                   i32 k;

    per (k = ZEPHYRUM; k < XI; k++)
    {
        f64 a = (f64)((f32)k * 36.0f * GRADUS);

        via[k] = stereometria_addere(medium, stereometria_addere(
            stereometria_scalare(u, (f32)sin(a)),
            stereometria_scalare(v,
                (f32)cos(a))));
        radii[k] = crassus;
    }
    heros_tubum(f, articulus, genus, via, radii, XI, IV, NIHIL);
}


/* ==================================================
 * Caput
 * ================================================== */

/* auris: testa plana, ora villosa, intus rosea */
interior vacuum
_aurem (
    IncolaFabrica* f,
              i32  latus)
{
    hic_manens constans f32 LATA[VII] = {
        0.075f, 0.125f, 0.165f, 0.172f, 0.145f, 0.090f, 0.0f
    };
    /* dextra fere recta, sinistra foras inclinata */
    StereometriaVector ima    = latus ? _v(-0.175f, 3.14f, -0.04f)
        : _v(0.180f, 3.14f, -0.04f);
    StereometriaVector summa  = latus ? _v(-0.420f, 3.93f, -0.20f)
        : _v(0.800f, 3.72f, -0.22f);
    StereometriaVector t = stereometria_normalizare(
        stereometria_subtrahere(summa, ima));
    /* cavum antrorsum et paulum foras spectat */
    StereometriaVector n = stereometria_normalizare(latus ? _v(0.10f,
        0.10f, 1.0f) : _v(0.10f, -0.22f, 1.0f));
    StereometriaVector w = stereometria_normalizare(stereometria_crux(t,
        n));
                   s32 nodus  = (s32)(HEROIS_AURIS_SINISTRA + latus);
          IncolaAnulus a[VII];
       IncolaCancellus c;
           IncolaRegio regio;
                   i32 k;
                   i32 j;

    n = stereometria_crux(w, t);
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    c.ordines   = VII;
    c.columnae  = V;
    per (k = ZEPHYRUM; k < VII; k++)
    {
                       f32 u = (f32)k / 6.0f;
        StereometriaVector o = stereometria_addere(stereometria_miscere(
            ima, summa, u), stereometria_scalare(n, -0.05f
            * (f32)sin((f64)(u * 3.1f))));

        a[k].centrum  = stereometria_addere(o, stereometria_scalare(n,
            -0.022f));
        a[k].u        = stereometria_scalare(w, LATA[k]);
        a[k].v        = stereometria_scalare(n, k == VI ? 0.0f
            : k == V ? 0.040f : 0.052f);
        a[k].dentes   = k && k < VI ? 0.10f : 0.0f;
        c.centra[k]   = stereometria_addere(o, stereometria_scalare(n,
            -1.0f));
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 m = ((f32)j - 2.0f) * 0.5f;
            f32 l = k == ZEPHYRUM ? 0.03f : LATA[k] * 0.68f;

            /* cuspis pilis relinquitur */
            c.puncta[k][j] = stereometria_addere(k == VI
                ? stereometria_miscere(ima, summa, 0.90f) : o,
                stereometria_addere(stereometria_scalare(w, m * l),
                    stereometria_scalare(n, k == VI ? -0.022f : 0.022f
                        + 0.014f * m * m)));
        }
    }
    incola_fabrica_anulos(f, nodus, P_PILI, a, VII, XII, -180.0f,
        180.0f, NIHIL);
    incola_fabrica_cancellum(f, nodus, P_AURIS_INTUS, &c, NIHIL);
    per (k = ZEPHYRUM; k < XIV; k++)
    {
        f32 s = k % II ? -1.0f : 1.0f;
        f32 u = 0.16f + 0.72f * (f32)(k / II) / 6.0f;
        i32 q = (i32)(u * 6.0f);
        f32 l   = LATA[q] + (LATA[q + I] - LATA[q]) * (u * 6.0f
            - (f32)q);
        f32 r   = (f32)heros_sors((s32)k, (s32)latus, LXXI) / 255.0f;
        StereometriaVector o = stereometria_addere(stereometria_miscere(
            ima, summa, u), stereometria_scalare(w, s * l * 0.74f));

        o = stereometria_addere(o, stereometria_scalare(n, -0.05f
            * (f32)sin((f64)(u * 3.1f)) - 0.02f));
        _cirrum(f, nodus, P_PILI, o, stereometria_addere(o,
            stereometria_addere(stereometria_scalare(w, s * (0.012f
                + 0.026f * r)), stereometria_scalare(t, 0.130f + 0.060f
                * r))), 0.056f, &regio);
    }
    /* cirrus medius cuspidem tegit */
    _cirrum(f, nodus, P_PILI, stereometria_addere(stereometria_miscere(
        ima, summa, 0.82f), stereometria_scalare(n, -0.045f)),
        stereometria_addere(summa, stereometria_scalare(t, 0.050f)),
        0.080f, &regio);
}

interior vacuum
_caput (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea CALVA[X] = {
        { 3.33f, 0.0f, 0.0f, -0.03f }, { 3.30f, 0.17f, 0.18f, -0.03f },
        { 3.20f, 0.295f, 0.31f, -0.02f }, { 3.06f, 0.365f, 0.385f,
            0.0f },
        { 2.92f, 0.395f, 0.415f, 0.02f }, { 2.78f, 0.415f, 0.42f,
            0.02f },
        { 2.65f, 0.395f, 0.39f, 0.01f }, { 2.54f, 0.305f, 0.30f,
            0.0f },
        { 2.45f, 0.21f, 0.21f, 0.0f }, { 2.36f, 0.20f, 0.20f, 0.0f }
    };
    IncolaRegio regiones[IV];
            i32 k;
            i32 j;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    heros_lineas(f, HEROIS_CAPUT, P_PILI, 0.0f, CALVA, X, XX, 0.0f,
        NIHIL);
    /* rostrum: rotundum, genis tumidis */
    heros_globum(f, HEROIS_CAPUT, P_ROSTRUM, 0.0f, 2.765f, 0.350f,
        0.205f, 0.155f, 0.190f, XIV, NIHIL);
    heros_globum(f, HEROIS_CAPUT, P_NASUS, 0.0f, 2.825f, 0.520f, 0.050f,
        0.034f, 0.030f, VIII, NIHIL);
    /* frons nasi inter oculos descendit */
    heros_globum(f, HEROIS_CAPUT, P_PILI, 0.0f, 2.885f, 0.325f, 0.150f,
        0.175f, 0.140f, XIV, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s      = k ? -1.0f : 1.0f;
        s32 nodus  = (s32)(HEROIS_OCULUS_SINISTER + k);

        incola_fabrica_globum(f, nodus, P_PALPEBRA, _v(s * 0.232f,
            2.945f, 0.330f), _v(0.092f, 0.0f, -s * 0.066f), _v(0.0f,
                0.098f, -0.012f), _v(s * 0.026f, 0.004f, 0.036f), XII,
            &regiones[ZEPHYRUM]);
        incola_fabrica_globum(f, nodus, P_OCULUS, _v(s * 0.240f, 2.945f,
            0.346f), _v(0.066f, 0.0f, -s * 0.048f), _v(0.0f, 0.076f,
                -0.010f), _v(s * 0.036f, 0.004f, 0.050f), XII,
            &regiones[I]);
        /* genae villosae */
        per (j = ZEPHYRUM; j < VII; j++)
        {
            f32 g   = (52.0f + 17.0f * (f32)j) * GRADUS;
            f32 y   = 2.72f - 0.045f * (f32)(j % III);
            f32 sa  = s * (f32)sin((f64)g);
            f32 ca  = (f32)cos((f64)g);

            _cirrum(f, HEROIS_CAPUT, P_PILI, _v(0.355f * sa, y, 0.01f
                + 0.355f * ca), _v(0.455f * sa, y - 0.125f, 0.01f
                    + 0.445f * ca), 0.075f, &regiones[II]);
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            StereometriaVector via[III];
                           f32 radii[III];
                           f32 h = (f32)j - 1.0f;

            via[ZEPHYRUM] = _v(s * 0.150f, 2.765f + 0.030f * h, 0.450f);
            via[I] = _v(s * 0.420f, 2.785f + 0.085f * h, 0.480f);
            via[II] = _v(s * 0.690f, 2.760f + 0.165f * h, 0.420f);
            radii[ZEPHYRUM] = 0.010f;
            radii[I] = 0.008f;
            radii[II] = 0.004f;
            heros_tubum(f, HEROIS_CAPUT, P_VIBRISSA, via, radii, III,
                III, &regiones[III]);
        }
        _aurem(f, k);
    }
}

/* taenia circa frontem ante aures, nodus ad tempus sinistrum */
interior vacuum
_taeniam_capitis (
    IncolaFabrica* f)
{
    hic_manens constans f32 CUSPIDES[II][V][III] = {
        { { 0.420f, 3.045f, -0.050f }, { 0.560f, 3.090f, -0.070f },
            { 0.700f, 3.110f, -0.080f }, { 0.840f, 3.180f, -0.100f },
            { 0.960f, 3.260f, -0.110f } },
        { { 0.420f, 3.030f, -0.050f }, { 0.520f, 2.950f, -0.070f },
            { 0.620f, 2.840f, -0.090f }, { 0.750f, 2.780f, -0.100f },
            { 0.880f, 2.760f, -0.110f } }
    };
          IncolaAnulus a[IV];
    StereometriaVector via[V];
    StereometriaVector normae[V];
                   i32 k;
                   i32 j;

    /* fronte altior, occipite humilior */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 h = k == ZEPHYRUM ? 0.056f : k == I ? 0.050f : k == II
            ? -0.050f : -0.056f;
        f32 r = k == ZEPHYRUM || k == III ? 0.0f : 0.034f;

        a[k].centrum  = _v(0.0f, 3.070f + h, 0.0f);
        a[k].u        = _v(0.366f - h * 0.35f + r, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, 0.045f, 0.388f - h * 0.35f + r);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, HEROIS_PILLEUS, P_TAENIA, a, IV, XX,
        -180.0f, 180.0f, NIHIL);
    heros_globum(f, HEROIS_PILLEUS, P_TAENIA, 0.420f, 3.045f, -0.050f,
        0.052f, 0.066f, 0.062f, VIII, NIHIL);
    per (j = ZEPHYRUM; j < II; j++)
    {
        per (k = ZEPHYRUM; k < V; k++)
        {
            via[k] = _v(CUSPIDES[j][k][ZEPHYRUM], CUSPIDES[j][k][I],
                CUSPIDES[j][k][II]);
            normae[k] = _v(0.10f, 0.15f * (f32)k, 1.0f);
        }
        _taeniam(f, HEROIS_PETASI_APEX, P_TAENIA, via, normae, V, j
            ? 0.058f : 0.054f, 0.014f);
    }
}


/* ==================================================
 * Corpus et vestes
 * ================================================== */

#define TORSI_LINEAE  VI

hic_manens constans HerosPlaga TORSUS[TORSI_LINEAE] = {
    { 2.50f, 0.300f, 0.280f, -0.02f, 34.0f, 326.0f },
    { 2.40f, 0.450f, 0.385f, -0.02f, 27.0f, 333.0f },
    { 2.22f, 0.530f, 0.445f, -0.02f, 23.0f, 337.0f },
    { 2.04f, 0.550f, 0.475f, -0.02f, 22.0f, 338.0f },
    { 1.86f, 0.565f, 0.505f, -0.02f, 23.0f, 337.0f },
    { 1.70f, 0.570f, 0.520f, -0.02f, 26.0f, 334.0f }
};

/* punctum in superficie tunicae laneae */
interior StereometriaVector
_in_lana (
    f32 y,
    f32 gradus,
    f32 supra)
{
    i32 k = ZEPHYRUM;
    f32 m;
    f32 rx;
    f32 radius_z;

    dum (k + II < TORSI_LINEAE && TORSUS[k + I].y > y)
    {
        k++;
    }
    m   = (TORSUS[k].y - y) / (TORSUS[k].y - TORSUS[k + I].y);
    rx  = TORSUS[k].rx + (TORSUS[k + I].rx - TORSUS[k].rx) * m + supra;
    radius_z = TORSUS[k].radius_z + (TORSUS[k + I].radius_z
        - TORSUS[k].radius_z) * m + supra;
    redde _v(rx * (f32)sin((f64)(gradus * GRADUS)), y, -0.02f + radius_z
        * (f32)cos((f64)(gradus * GRADUS)));
}

interior vacuum
_truncum (
    IncolaFabrica* f)
{
    hic_manens constans HerosLinea CAMISIA[VI] = {
        { 2.46f, 0.230f, 0.225f, 0.0f }, { 2.40f, 0.330f, 0.300f,
            0.0f },
        { 2.20f, 0.400f, 0.375f, 0.01f }, { 2.02f, 0.400f, 0.400f,
            0.01f },
        { 1.88f, 0.365f, 0.375f, 0.0f }, { 1.78f, 0.370f, 0.360f, 0.0f }
    };
    /* interula sub stola */
    hic_manens constans HerosLinea INTERULA[V] = {
        { 1.84f, 0.340f, 0.320f, 0.0f }, { 1.60f, 0.400f, 0.350f,
            -0.01f },
        { 1.34f, 0.440f, 0.370f, -0.01f }, { 1.08f, 0.420f, 0.350f,
            -0.01f },
        { 1.00f, 0.0f, 0.0f, 0.0f }
    };
    i32 k;

    heros_lineas(f, HEROIS_CORPUS, P_CAMISIA, 0.0f, CAMISIA, VI, XVI,
        0.0f, NIHIL);
    heros_lineas(f, HEROIS_CORPUS, P_STOLA_INTUS, 0.0f, INTERULA, V,
        XII, 0.0f, NIHIL);
    heros_pannum(f, HEROIS_CORPUS, P_LANA, P_LANA_INTUS, TORSUS,
        TORSI_LINEAE, XXIV, 0.050f, FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* ora crassa: a collo per frontem ad imum */
        StereometriaVector via[VI];
                       f32 radii[VI];
                       i32 j;

        per (j = ZEPHYRUM; j < VI; j++)
        {
            via[j] = _in_lana(TORSUS[j].y, (k ? -1.0f : 1.0f)
                * TORSUS[j].ab, -0.020f);
            radii[j] = 0.040f;
        }
        heros_tubum(f, HEROIS_CORPUS, P_LANA, via, radii, VI, VI,
            NIHIL);
    }
}

interior vacuum
_caudam (
    IncolaFabrica* f)
{
    i32 k;

    heros_globum(f, HEROIS_CAUDA, P_CAUDA, 0.0f, 1.640f, -0.640f,
        0.160f, 0.155f, 0.140f, XII, NIHIL);
    {
        IncolaRegio regio;

        memset(&regio, ZEPHYRUM, magnitudo(regio));
        per (k = ZEPHYRUM; k < IX; k++)
        {
                           f64 a = (f64)((f32)k * 40.0f * GRADUS);
            StereometriaVector o = _v(0.105f * (f32)sin(a), 1.640f
                + 0.100f * (f32)cos(a), -0.690f);

            _cirrum(f, HEROIS_CAUDA, P_CAUDA, o, _v(0.172f
                * (f32)sin(a + 0.4), 1.640f + 0.166f * (f32)cos(a
                    + 0.4), -0.700f),
                0.074f, &regio);
        }
    }
}

/* plaga stolae: rugae columnis alternis, ad cingulum altiores */
interior vacuum
_stolam (
    IncolaFabrica* f)
{
    hic_manens constans s32 NODI[IV] = {
        (s32)HEROIS_STOLA_ANTERIOR, (s32)HEROIS_LACINIA_SINISTRA,
        (s32)HEROIS_STOLA_POSTERIOR, (s32)HEROIS_LACINIA_DEXTRA
    };
    IncolaCancellus extra;
    IncolaCancellus intus;
    IncolaCancellus ora;
        IncolaRegio regiones[II];
                i32 p;
                i32 o;
                i32 k;

    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    extra.ordines   = STOLAE_ORDINES;
    extra.columnae  = STOLAE_LATERA + I;
    intus.ordines   = STOLAE_ORDINES;
    intus.columnae  = STOLAE_LATERA + I;
    ora.ordines     = II;
    ora.columnae    = STOLAE_LATERA + I;
    per (p = ZEPHYRUM; p < IV; p++)
    {
        f64 g = (f64)((f32)p * 90.0f * GRADUS);

        per (o = ZEPHYRUM; o < STOLAE_ORDINES; o++)
        {
            f32 u     = (f32)o / (f32)(STOLAE_ORDINES - I);
            f32 y     = STOLAE_SUMMUM - (STOLAE_SUMMUM - STOLAE_IMUM)
                * u;
            f32 z     = _stolae_medium(y);
            f32 ruga  = 0.045f - 0.018f * u;

            extra.centra[o]  = _v(0.0f, y, z);
            intus.centra[o]  = _v(ULTRA * (f32)sin(g), y, ULTRA
                * (f32)cos(g));
            per (k = ZEPHYRUM; k <= STOLAE_LATERA; k++)
            {
                f64 a = (f64)(((f32)p * 90.0f - 45.0f + (f32)k
                    * 11.25f) * GRADUS);
                f32 r = _stolae_radius(y) * (k % II ? 1.0f - ruga
                    : 1.0f + ruga);
                f32 s = (f32)sin(a);
                f32 c = (f32)cos(a);

                extra.puncta[o][k] = _v(r * s, y, z + r * STOLAE_RATIO
                    * c);
                intus.puncta[o][k] = _v((r - 0.022f) * s, y, z + (r
                    * STOLAE_RATIO - 0.022f) * c);
            }
        }
        ora.centra[ZEPHYRUM]  = _v(0.0f, ULTRA, 0.0f);
        ora.centra[I]         = ora.centra[ZEPHYRUM];
        per (k = ZEPHYRUM; k <= STOLAE_LATERA; k++)
        {
            ora.puncta[ZEPHYRUM][k]  = extra.puncta[STOLAE_ORDINES
                - I][k];
            ora.puncta[I][k]         = intus.puncta[STOLAE_ORDINES
                - I][k];
        }
        incola_fabrica_cancellum(f, NODI[p], P_STOLA, &extra, NIHIL);
        incola_fabrica_cancellum(f, NODI[p], P_STOLA_INTUS, &intus,
            &regiones[ZEPHYRUM]);
        incola_fabrica_cancellum(f, NODI[p], P_STOLA_INTUS, &ora,
            &regiones[I]);
    }
}

/* taenia mensoria: circa collum, sinus in pectore, cauda volans */
interior vacuum
_mensuram (
    IncolaFabrica* f)
{
    hic_manens constans f32 VOLANS[VII][III] = {
        { 0.300f, 2.485f, 0.150f }, { 0.460f, 2.560f, 0.160f },
        { 0.640f, 2.600f, 0.140f }, { 0.800f, 2.540f, 0.130f },
        { 0.880f, 2.400f, 0.150f }, { 0.980f, 2.290f, 0.140f },
        { 1.120f, 2.250f, 0.160f }
    };
    StereometriaVector via[XIII];
    StereometriaVector normae[XIII];
                   i32 k;

    per (k = ZEPHYRUM; k < XIII; k++)
    {
        f64 a = (f64)((f32)k * 30.0f * GRADUS);

        normae[k]  = _v((f32)sin(a), 0.45f, (f32)cos(a));
        via[k]     = _v(0.335f * (f32)sin(a), 2.475f - 0.035f
            * (f32)cos(a), 0.0f + 0.330f * (f32)cos(a));
    }
    _taeniam(f, HEROIS_CORPUS, P_MENSURA, via, normae, XIII, 0.052f,
        0.014f);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 u = (f32)k / 4.0f - 1.0f;      /* -1 dextra, 1 sinistra */

        via[k] = _v(0.215f * u + 0.02f, 2.115f + 0.330f * u * u
            * (0.55f + 0.45f * u * u), 0.485f - 0.170f * u * u);
        normae[k] = _v(0.25f * u, 0.20f, 1.0f);
    }
    _taeniam(f, HEROIS_CORPUS, P_MENSURA, via, normae, IX, 0.046f,
        0.013f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        via[k] = _v(VOLANS[k][ZEPHYRUM], VOLANS[k][I], VOLANS[k][II]);
        normae[k] = _v(0.15f, 0.55f - 0.10f * (f32)k, 1.0f);
    }
    _taeniam(f, HEROIS_FOCALE, P_MENSURA, via, normae, VII, 0.050f,
        0.013f);
}

/* forfex ad pectus dextrum, spira ad sinistrum, bulla ad oram */
interior vacuum
_instrumenta (
    IncolaFabrica* f)
{
    StereometriaVector o = _in_lana(2.120f, -41.0f, 0.030f);
    StereometriaVector n = stereometria_normalizare(_v(o.x * 0.75f,
        0.06f, o.z));
    StereometriaVector u = stereometria_normalizare(stereometria_crux(
        _v(0.0f, 1.0f, 0.0f), n));
    StereometriaVector v = stereometria_crux(n, u);
                   i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector b = stereometria_normalizare(
            stereometria_addere(v, stereometria_scalare(u, s * 0.36f)));
        StereometriaVector l = stereometria_crux(b, n);
        StereometriaVector m = stereometria_addere(o,
            stereometria_scalare(n, 0.008f * s));

        /* acies ab ansa opposita per clavum descendit */
        _circulum(f, HEROIS_CORPUS, P_AES, stereometria_addere(
            stereometria_addere(m, stereometria_scalare(u, s * 0.022f)),
            stereometria_scalare(b, 0.155f)), stereometria_scalare(l,
            0.046f), stereometria_scalare(b, 0.058f), 0.017f);
        incola_fabrica_capsam(f, HEROIS_CORPUS, P_CHALYBS, P_CHALYBS,
            stereometria_addere(m, stereometria_scalare(b, -0.085f)),
            stereometria_scalare(l, 0.022f), stereometria_scalare(b,
                0.165f), stereometria_scalare(n, 0.009f));
    }
    heros_bullam(f, HEROIS_CORPUS, P_AES, stereometria_addere(o,
        stereometria_scalare(n, 0.018f)), n, 0.024f, NIHIL);

    o = _in_lana(2.040f, 40.0f, 0.075f);
    heros_globum(f, HEROIS_CORPUS, P_FILUM, o.x, o.y, o.z, 0.056f,
        0.098f, 0.056f, X, NIHIL);
    {
        hic_manens constans HerosLinea DISCUS[IV] = {
            { 0.020f, 0.0f, 0.0f, 0.0f }, { 0.018f, 0.070f, 0.070f,
                0.0f },
            { -0.018f, 0.070f, 0.070f, 0.0f }, { -0.020f, 0.0f, 0.0f,
                0.0f }
        };
        HerosLinea d[IV];
               i32 j;

        per (k = ZEPHYRUM; k < II; k++)
        {
            per (j = ZEPHYRUM; j < IV; j++)
            {
                d[j]    = DISCUS[j];
                d[j].y  += o.y + (k ? -0.095f : 0.095f);
                d[j].z  = o.z;
            }
            heros_lineas(f, HEROIS_CORPUS, P_LIGNUM, o.x, d, IV, X,
                0.0f, NIHIL);
        }
    }
    {
        StereometriaVector via[II];
                       f32 radii[II];

        via[ZEPHYRUM]    = _in_lana(2.265f, 37.0f, 0.030f);
        via[I]           = stereometria_addere(o, _v(0.0f, 0.10f,
            0.0f));
        radii[ZEPHYRUM]  = 0.020f;
        radii[I]         = 0.020f;
        heros_tubum(f, HEROIS_CORPUS, P_TAENIA, via, radii, II, IV,
            NIHIL);
        heros_bullam(f, HEROIS_CORPUS, P_BULLA, via[ZEPHYRUM], _v(0.6f,
            0.1f, 0.8f), 0.052f, NIHIL);
    }
    heros_bullam(f, HEROIS_CORPUS, P_BULLA, _in_lana(1.780f, -31.0f,
        0.012f), _v(-0.5f, 0.0f, 0.86f), 0.040f, NIHIL);
}


/* ==================================================
 * Membra
 * ================================================== */

interior vacuum
_bracchium (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea MANICA[VI] = {
        { 2.47f, 0.0f, 0.0f, 0.0f }, { 2.44f, 0.100f, 0.120f, 0.0f },
        { 2.33f, 0.170f, 0.190f, 0.0f }, { 2.12f, 0.188f, 0.205f,
            0.0f },
        { 1.88f, 0.196f, 0.210f, 0.0f }, { 1.80f, 0.0f, 0.0f, 0.0f }
    };
    /* manica ad cubitum aperta */
    hic_manens constans HerosLinea ORA[VI] = {
        { 2.02f, 0.0f, 0.0f, 0.0f }, { 1.98f, 0.160f, 0.172f, 0.0f },
        { 1.86f, 0.205f, 0.218f, 0.0f }, { 1.735f, 0.222f, 0.234f,
            0.0f },
        { 1.710f, 0.195f, 0.207f, 0.0f }, { 1.780f, 0.080f, 0.080f,
            0.0f }
    };
    hic_manens constans HerosLinea CUBITUS[VI] = {
        { 1.90f, 0.0f, 0.0f, 0.0f }, { 1.84f, 0.105f, 0.105f, 0.0f },
        { 1.70f, 0.102f, 0.106f, 0.0f }, { 1.58f, 0.088f, 0.094f,
            0.0f },
        { 1.50f, 0.080f, 0.086f, 0.0f }, { 1.46f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea PALMA[VII] = {
        { 1.60f, 0.0f, 0.0f, 0.0f }, { 1.56f, 0.080f, 0.088f, 0.0f },
        { 1.48f, 0.094f, 0.108f, 0.005f }, { 1.40f, 0.098f, 0.116f,
            0.010f },
        { 1.32f, 0.088f, 0.106f, 0.015f }, { 1.27f, 0.056f, 0.070f,
            0.015f },
        { 1.255f, 0.0f, 0.0f, 0.015f }
    };
    s32 superior  = (s32)(HEROIS_BRACCHIUM_SINISTRUM + II * latus);
    s32 manus     = (s32)(HEROIS_MANUS_SINISTRA + latus);
    f32 s         = latus ? -1.0f : 1.0f;
    f32 x         = s * 0.44f;
    f32 h         = s * 0.42f;
    StereometriaVector via[IV];
                   f32 radii[IV];

    heros_lineas(f, superior, P_LANA, x, MANICA, VI, XIV, 0.0f,
        &regiones[ZEPHYRUM]);
    heros_lineas(f, superior + I, P_LANA, x, ORA, VI, XIV, 0.0f,
        &regiones[I]);
    heros_lineas(f, superior + I, P_PILI, h, CUBITUS, VI, X, 0.0f,
        &regiones[II]);
    heros_lineas(f, manus, P_PILI, h, PALMA, VII, X, 0.0f,
        &regiones[III]);
    via[ZEPHYRUM]    = _v(h - s * 0.030f, 1.500f, 0.060f);
    via[I]           = _v(h - s * 0.045f, 1.435f, 0.125f);
    via[II]          = _v(h - s * 0.045f, 1.380f, 0.145f);
    via[III]         = _v(h - s * 0.040f, 1.345f, 0.140f);
    radii[ZEPHYRUM]  = 0.040f;
    radii[I]         = 0.040f;
    radii[II]        = 0.032f;
    radii[III]       = 0.0f;
    heros_tubum(f, manus, P_PILI, via, radii, IV, VI, &regiones[IV]);
}

/* acus in pulvino rotundo ad carpum dextrum */
interior vacuum
_pulvinum (
    IncolaFabrica* f)
{
    s32 nodus  = (s32)HEROIS_ANTEBRACCHIUM_DEXTRUM;
    f32 x      = -0.565f;
    f32 y      = 1.600f;
    i32 k;

    _circulum(f, nodus, P_AES, _v(-0.42f, y, 0.0f), _v(0.112f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 0.118f), 0.018f);
    incola_fabrica_globum(f, nodus, P_AES, _v(x, y, 0.0f), _v(0.0f,
        0.0f, 0.125f), _v(0.0f, 0.125f, 0.0f), _v(-0.055f, 0.0f, 0.0f),
        XII, NIHIL);
    incola_fabrica_globum(f, nodus, P_FILUM, _v(x - 0.035f, y, 0.0f),
        _v(0.0f, 0.0f, 0.078f), _v(0.0f, 0.078f, 0.0f), _v(-0.045f,
            0.0f, 0.0f), X, NIHIL);
    per (k = ZEPHYRUM; k < VI; k++)
    {
                       f64 a = (f64)((20.0f + (f32)k * 60.0f) * GRADUS);
        StereometriaVector via[II];
                       f32 radii[II];

        via[ZEPHYRUM] = _v(x - 0.020f, y + 0.070f * (f32)cos(a), 0.070f
            * (f32)sin(a));
        via[I] = _v(x - 0.055f, y + 0.190f * (f32)cos(a), 0.190f
            * (f32)sin(a));
        radii[ZEPHYRUM]  = 0.010f;
        radii[I]         = 0.010f;
        heros_tubum(f, nodus, P_CHALYBS, via, radii, II, III, NIHIL);
        heros_globum(f, nodus, P_CHALYBS, via[I].x, via[I].y, via[I].z,
            0.026f, 0.026f, 0.026f, VI, NIHIL);
    }
}

interior vacuum
_crus (
    IncolaFabrica* f,
              i32  latus,
      IncolaRegio* regiones)
{
    hic_manens constans HerosLinea FEMUR[VI] = {
        { 1.30f, 0.0f, 0.0f, 0.0f }, { 1.24f, 0.130f, 0.150f, 0.0f },
        { 1.08f, 0.165f, 0.185f, 0.0f }, { 0.86f, 0.140f, 0.155f,
            0.0f },
        { 0.68f, 0.110f, 0.120f, 0.0f }, { 0.62f, 0.0f, 0.0f, 0.0f }
    };
    hic_manens constans HerosLinea TIBIA[VI] = {
        { 0.79f, 0.0f, 0.0f, 0.0f }, { 0.75f, 0.095f, 0.100f, 0.0f },
        { 0.62f, 0.112f, 0.122f, 0.0f }, { 0.38f, 0.098f, 0.104f,
            0.0f },
        { 0.18f, 0.100f, 0.106f, 0.0f }, { 0.11f, 0.0f, 0.0f, 0.0f }
    };
    /* planta longa cuniculi */
    hic_manens constans HerosLinea PES[VI] = {
        { 0.27f, 0.0f, 0.0f, 0.0f }, { 0.23f, 0.098f, 0.104f, 0.0f },
        { 0.15f, 0.112f, 0.180f, 0.06f }, { 0.08f, 0.126f, 0.255f,
            0.125f },
        { 0.0f, 0.120f, 0.250f, 0.130f }, { 0.0f, 0.0f, 0.0f, 0.130f }
    };
    s32 pes  = (s32)(HEROIS_PES_SINISTER + latus);
    f32 x    = latus ? -0.225f : 0.225f;
    i32 k;

    heros_lineas(f, (s32)(HEROIS_CRUS_SINISTRUM + latus), P_PILI, x,
        FEMUR, VI, XII, 0.0f, &regiones[ZEPHYRUM]);
    heros_lineas(f, (s32)(HEROIS_TIBIA_SINISTRA + latus), P_PILI, x,
        TIBIA, VI, XII, 0.0f, &regiones[I]);
    heros_lineas(f, pes, P_PILI, x, PES, VI, XII, 0.0f, &regiones[II]);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 d = (f32)k - 1.0f;

        heros_globum(f, pes, P_PILI, x + 0.072f * d, 0.050f, 0.345f
            - 0.020f * d * d, 0.046f, 0.050f, 0.060f, VIII,
            &regiones[III]);
    }
}


/* ==================================================
 * Exposita
 * ================================================== */

/* vestium penduli cardines suos habent */
interior StereometriaVector
_cardo (
    i32 articulus)
{
    si (articulus == (i32)HEROIS_PETASI_APEX)
    {
        redde _v(0.420f, 3.040f, -0.050f);
    }
    si (articulus == (i32)HEROIS_FOCALE)
    {
        redde _v(0.300f, 2.480f, 0.150f);
    }
    redde heros_articuli_locus(articulus);
}

Statua*
heros_cunicula (
    Piscina* piscina)
{
    IncolaFabrica* f = incola_fabrica_creare(piscina, _pingere, NIHIL);
      IncolaRegio  regiones[IX];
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
            heros_articuli_parens(k), _cardo(k),
            stereometria_quaternio_identitas());
    }
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _caput(f);
    _taeniam_capitis(f);
    _truncum(f);
    _caudam(f);
    _stolam(f);
    _mensuram(f);
    _instrumenta(f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(f, k, regiones);
        _crus(f, k, regiones + V);
    }
    _pulvinum(f);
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
    _bracchium(f, ZEPHYRUM, regiones);
    _bracchium(f, I, regiones);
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
    { "pilleus", _taeniam_capitis, 0.0f, HEROIS_PETASI_APEX, { 0.420f,
        3.040f, -0.050f } },
    { "truncus", _truncum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "vestis", _stolam, HEROIS_CUNICULAE_VESTIS, -1, { 0.0f, 0.0f,
        0.0f } },
    { "focale", _mensuram, 0.0f, HEROIS_FOCALE, { 0.300f, 2.480f,
        0.150f } },
    { "instrumenta", _instrumenta, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "bracchia", _pars_bracchiorum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "crura", _pars_crurum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "cauda", _caudam, 0.0f, -1, { 0.0f, 0.0f, 0.0f } },
    { "pulvinus", _pulvinum, 0.0f, -1, { 0.0f, 0.0f, 0.0f } }
};

hic_manens constans HerosGenus GENUS = {
    "cunicula", _pingere, PARTES,
    (i32)(magnitudo(PARTES) / magnitudo(PARTES[ZEPHYRUM]))
};

constans HerosGenus*
heros_cuniculae_genus (vacuum)
{
    redde &GENUS;
}
