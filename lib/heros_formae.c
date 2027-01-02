/* heros_formae.c - vide heros_formae.h */

#include "heros_formae.h"
#include <math.h>

#define GRADUS       (STEREOMETRIA_PI / 180.0f)
#define ULTRA        20.0f     /* centrum ultra pannum: facies interior */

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

i32
heros_sors (
    s32 x,
    s32 y,
    i32 semen)
{
    i32 h = (i32)x * 374761393u + (i32)y * 668265263u + semen
        * 2246822519u;

    h = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) & CCLV;
}

vacuum
heros_tingere (
     i8* rgb,
    f32  r,
    f32  g,
    f32  b,
    f32  lux)
{
    f32 c[III];
    i32 k;

    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 valor = c[k] * lux;

        rgb[k] = (i8)(valor > 255.0f ? 255.0f : valor);
    }
}

/* fila pilorum, secundum y longa */
f32
heros_pili (
    s32 x,
    s32 y,
    i32 semen)
{
    s32 m = (s32)(heros_sors(x, III, semen) % V);
    i32 k = heros_sors(x, (y + 1024 + m) / IV, semen + I);

    redde k < LXX ? 0.82f : k < CXC ? 1.0f : 1.16f;
}

f32
heros_granum (
    s32 x,
    s32 y,
    i32 semen)
{
    redde 0.95f + 0.10f * (f32)heros_sors(x, y, semen) / 255.0f;
}

IncolaAnulus
heros_anulus (
    f32 x,
    f32 y,
    f32 z,
    f32 rx,
    f32 radius_z)
{
    IncolaAnulus a;

    a.centrum  = _v(x, y, z);
    a.u        = _v(rx, 0.0f, 0.0f);
    a.v        = _v(0.0f, 0.0f, radius_z);
    a.dentes   = 0.0f;
    redde a;
}

/* anuli horizontales a lineis, totus ambitus */
vacuum
heros_lineas (
          IncolaFabrica* f,
                    s32  articulus,
                    i32  genus,
                    f32  x,
    constans HerosLinea* l,
                    i32  numerus,
                    i32  latera,
                    f32  dentes,
            IncolaRegio* regio)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k] = heros_anulus(x, l[k].y, l[k].z, l[k].rx, l[k].radius_z);
        si (k && k + I < numerus)
        {
            a[k].dentes = dentes;
        }
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, regio);
}

/* tubus per puncta; radii singulorum */
vacuum
heros_tubum (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
                    constans f32* radii,
                             i32  numerus,
                             i32  latera,
                     IncolaRegio* regio)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector t = stereometria_normalizare(
            stereometria_subtrahere(via[k + I < numerus ? k + I : k],
                via[k ? k - I : k]));
        StereometriaVector u = stereometria_normalizare(
            stereometria_crux(t, _modulus(t.z) > 0.9f ? _v(0.0f, 1.0f,
                0.0f) : _v(0.0f, 0.0f, 1.0f)));

        a[k].centrum  = via[k];
        a[k].u        = stereometria_scalare(u, radii[k]);
        a[k].v        = stereometria_scalare(stereometria_crux(t, u),
            radii[k]);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f, articulus, genus, a, numerus, latera,
        -180.0f, 180.0f, regio);
}

vacuum
heros_globum (
      IncolaFabrica* f,
                s32  articulus,
                i32  genus,
                f32  x,
                f32  y,
                f32  z,
                f32  rx,
                f32  ry,
                f32  radius_z,
                i32  latera,
        IncolaRegio* regio)
{
    incola_fabrica_globum(f, articulus, genus, _v(x, y, z), _v(rx, 0.0f,
        0.0f), _v(0.0f, ry, 0.0f), _v(0.0f, 0.0f, radius_z), latera,
        regio);
}

vacuum
heros_capsam (
    IncolaFabrica* f,
              s32  articulus,
              i32  genus,
              f32  x,
              f32  y,
              f32  z,
              f32  dx,
              f32  dy,
              f32  discessus_z)
{
    incola_fabrica_capsam(f, articulus, genus, genus, _v(x, y, z),
        _v(dx, 0.0f, 0.0f), _v(0.0f, dy, 0.0f), _v(0.0f, 0.0f,
        discessus_z));
}

/* discus parvus in superficie, normali @n */
vacuum
heros_bullam (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  centrum,
    StereometriaVector  n,
                   f32  radius,
           IncolaRegio* regio)
{
    StereometriaVector w = stereometria_normalizare(n);
    StereometriaVector u = stereometria_normalizare(stereometria_crux(
        _v(0.0f, 1.0f, 0.0f), w));
    StereometriaVector v = stereometria_crux(w, u);
       IncolaCancellus c;
                   i32 o;
                   i32 k;

    /* facies plana cum margine: ordines a summo ad imum, columnae
     * trans; angulus rotundatur */
    c.ordines   = V;
    c.columnae  = VII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        f32 h = 1.0f - (f32)o * 0.5f;
        f32 l = (f32)sqrt((f64)(1.0f - h * h * 0.93f));

        c.centra[o] = stereometria_subtrahere(centrum,
            stereometria_scalare(w, radius));
        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 m = k == ZEPHYRUM ? -1.0f : k == VI ? 1.0f
                : ((f32)k - 3.0f) * 0.5f;
            b32 margo = k == ZEPHYRUM || k == VI;
            f32 e = margo ? -0.45f : _modulus(m) > 0.9f || o
                == ZEPHYRUM || o == IV ? 0.18f : 0.34f;

            c.puncta[o][k] = stereometria_addere(centrum,
                stereometria_addere(stereometria_addere(
                    stereometria_scalare(u, m * l * radius),
                    stereometria_scalare(v, h * radius)),
                    stereometria_scalare(w, e * radius)));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, regio);
}

/* taenia plana per @viam; @normae: quo facies spectet */
vacuum
heros_taeniam (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
     constans StereometriaVector* normae,
                             i32  numerus,
                             f32  lata,
                             f32  crassa)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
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

/* circulus clausus circa @medium in plano @u @v */
vacuum
heros_circulum (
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

/* PANNUS: superficies exterior, interior, et margines omnes. Ordines
 * inter angulos suos currunt, ergo ora libere secantur */
vacuum
heros_pannum (
     IncolaFabrica* f,
               s32  articulus,
               i32  genus,
               i32  genus_intus,
    constans HerosPlaga* p,
               i32  numerus,
               i32  latera,
               f32  crassitudo,
               b32  speculum)
{
       IncolaCancellus extra;
       IncolaCancellus intus;
       IncolaCancellus ora;
    StereometriaVector medium;
                   f32 g;
                   i32 o;
                   i32 k;
                   i32 l;

    extra.ordines = numerus;
    extra.columnae = latera + I;
    intus.ordines = numerus;
    intus.columnae = latera + I;
    g = (p[numerus / II].ab + p[numerus / II].ad) * 0.5f * GRADUS;
    medium = _v((speculum ? -ULTRA : ULTRA) * (f32)sin((f64)g),
        p[numerus / II].y, ULTRA * (f32)cos((f64)g));
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        extra.centra[o] = _v(0.0f, p[o].y, p[o].z);
        intus.centra[o] = medium;
        per (k = ZEPHYRUM; k <= latera; k++)
        {
            f32 a = (p[o].ab + (p[o].ad - p[o].ab) * (f32)k
                / (f32)latera) * GRADUS;
            f32 s = (speculum ? -1.0f : 1.0f) * (f32)sin((f64)a);
            f32 c = (f32)cos((f64)a);

            extra.puncta[o][k] = _v(p[o].rx * s, p[o].y, p[o].z
                + p[o].radius_z * c);
            intus.puncta[o][k] = _v((p[o].rx - crassitudo) * s, p[o].y,
                p[o].z + (p[o].radius_z - crassitudo) * c);
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &extra, NIHIL);
    si (genus_intus != (i32)HEROS_SINE_INTUS)
    {
        incola_fabrica_cancellum(f, articulus, genus_intus, &intus,
            NIHIL);
    }
    /* ora ima, deinde latera duo */
    ora.ordines   = II;
    ora.columnae  = latera + I;
    per (k = ZEPHYRUM; k <= latera; k++)
    {
        ora.puncta[ZEPHYRUM][k]  = extra.puncta[numerus - I][k];
        ora.puncta[I][k]         = intus.puncta[numerus - I][k];
    }
    ora.centra[ZEPHYRUM] = _v(0.0f, p[numerus - I].y + ULTRA, 0.0f);
    si (p[numerus - I].y > p[ZEPHYRUM].y)
    {
        ora.centra[ZEPHYRUM].y -= 2.0f * ULTRA;
    }
    ora.centra[I] = ora.centra[ZEPHYRUM];
    incola_fabrica_cancellum(f, articulus, genus, &ora, NIHIL);
    si (p[ZEPHYRUM].ad - p[ZEPHYRUM].ab > 359.0f)
    {
        redde;
    }
    per (l = ZEPHYRUM; l < II; l++)
    {
        i32 q = l ? latera : ZEPHYRUM;
        i32 r = l ? latera - I : I;

        ora.ordines   = numerus;
        ora.columnae  = II;
        per (o = ZEPHYRUM; o < numerus; o++)
        {
            ora.puncta[o][ZEPHYRUM]  = extra.puncta[o][q];
            ora.puncta[o][I]         = intus.puncta[o][q];
            ora.centra[o] = stereometria_miscere(extra.puncta[o][r],
                intus.puncta[o][r], 0.5f);
        }
        incola_fabrica_cancellum(f, articulus, genus, &ora, NIHIL);
    }
}


/* ==================================================
 * Stella
 * ================================================== */

StereometriaVector
heros_in_anulis (
    constans IncolaAnulus* a,
                      i32  numerus,
                      f32  t,
                      f32  gradus)
{
                   f32 s = (f32)sin((f64)(gradus * GRADUS));
                   f32 c = (f32)cos((f64)(gradus * GRADUS));
                   i32 k = t > 0.0f ? (i32)t : ZEPHYRUM;
    StereometriaVector p[II];
                   i32 j;

    si (k + II > numerus)
    {
        k = numerus - II;
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        p[j] = stereometria_addere(a[k + j].centrum,
            stereometria_addere(stereometria_scalare(a[k + j].u, s),
                stereometria_scalare(a[k + j].v, c)));
    }
    redde stereometria_miscere(p[ZEPHYRUM], p[I], t - (f32)k);
}

/* normalis superficiei et longitudo gradus ordinisque; FALSUM in polo */
interior b32
_tangere (
    constans IncolaAnulus* anuli,
                      i32  numerus,
                      f32  t,
                      f32  gradus,
       StereometriaVector* n,
                      f32* per_gradum,
                      f32* per_ordinem)
{
    StereometriaVector medium = heros_in_anulis(anuli, numerus, t,
        gradus);
    StereometriaVector da;
    StereometriaVector dt;

    da = stereometria_scalare(stereometria_subtrahere(heros_in_anulis(
        anuli, numerus, t, gradus + 3.0f), heros_in_anulis(anuli,
            numerus, t, gradus - 3.0f)), 1.0f / 6.0f);
    dt = stereometria_scalare(stereometria_subtrahere(heros_in_anulis(
        anuli, numerus, t + 0.05f, gradus), heros_in_anulis(anuli,
            numerus, t - 0.05f, gradus)), 10.0f);
    *per_gradum   = stereometria_longitudo(da);
    *per_ordinem  = stereometria_longitudo(dt);
    si (*per_gradum < 0.0001f || *per_ordinem < 0.0001f)
    {
        redde FALSUM;
    }
    *n = stereometria_normalizare(stereometria_crux(dt, da));
    si (stereometria_productum(*n, stereometria_subtrahere(medium,
        anuli[(i32)t].centrum)) < 0.0f)
    {
        *n = stereometria_scalare(*n, -1.0f);
    }
    redde VERUM;
}

vacuum
heros_maculam (
           IncolaFabrica* f,
                     s32  articulus,
                     i32  genus,
    constans IncolaAnulus* anuli,
                     i32  numerus,
                     f32  t,
                     f32  gradus,
                     f32  radius,
             IncolaRegio* regio)
{
    StereometriaVector medium = heros_in_anulis(anuli, numerus, t,
        gradus);
    StereometriaVector n;
       IncolaCancellus c;
                   f32 per_gradum;
                   f32 per_ordinem;
                   i32 o;
                   i32 k;

    si (!_tangere(anuli, numerus, t, gradus, &n, &per_gradum,
        &per_ordinem))
    {
        redde;
    }
    c.ordines   = II;
    c.columnae  = IX;
    per (o = ZEPHYRUM; o < II; o++)
    {
        c.centra[o] = stereometria_subtrahere(medium,
            stereometria_scalare(n, radius));
        per (k = ZEPHYRUM; k < IX; k++)
        {
            f32 g = (f32)k * 45.0f * GRADUS;
            f32 r = o ? radius : 0.0f;

            c.puncta[o][k] = stereometria_addere(heros_in_anulis(anuli,
                numerus, t - r * (f32)cos((f64)g) / per_ordinem, gradus
                    + r * (f32)sin((f64)g) / per_gradum),
                stereometria_scalare(n, o ? 0.004f : radius * 0.28f));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, regio);
}

vacuum
heros_stellam (
           IncolaFabrica* f,
                     s32  articulus,
                     i32  genus,
    constans IncolaAnulus* anuli,
                     i32  numerus,
                     f32  t,
                     f32  gradus,
                     f32  radius,
                     f32  versio,
             IncolaRegio* regio)
{
    StereometriaVector medium = heros_in_anulis(anuli, numerus, t,
        gradus);
    StereometriaVector n;
       IncolaCancellus c;
                   f32 per_gradum;
                   f32 per_ordinem;
                   i32 o;
                   i32 k;

    si (!_tangere(anuli, numerus, t, gradus, &n, &per_gradum,
        &per_ordinem))
    {
        redde;
    }
    /* medium altum, ora cuspidum humilior, crepido sub pannum */
    c.ordines   = III;
    c.columnae  = XI;
    per (o = ZEPHYRUM; o < III; o++)
    {
        c.centra[o] = stereometria_subtrahere(medium,
            stereometria_scalare(n, radius));
        per (k = ZEPHYRUM; k < XI; k++)
        {
            f32 g = ((f32)k * 36.0f + versio) * GRADUS;
            f32 r = o == ZEPHYRUM ? 0.0f : k % II ? radius * 0.46f
                : radius;
            StereometriaVector q = heros_in_anulis(anuli, numerus, t - r
                * (f32)cos((f64)g) / per_ordinem, gradus + r
                * (f32)sin((f64)g) / per_gradum);

            c.puncta[o][k] = stereometria_addere(q,
                stereometria_scalare(n, o == ZEPHYRUM ? 0.034f : o == I
                    ? 0.014f : -0.012f));
        }
    }
    incola_fabrica_cancellum(f, articulus, genus, &c, regio);
}

vacuum
heros_cubitum (
    IncolaFabrica* f,
              s32  articulus,
              i32  genus,
              i32  latus)
{
    hic_manens constans HerosLinea CUBITUS[VI] = {
        { 1.90f, 0.0f, 0.0f, 0.0f }, { 1.84f, 0.100f, 0.102f, 0.0f },
        { 1.70f, 0.096f, 0.100f, 0.0f }, { 1.58f, 0.084f, 0.090f,
            0.0f },
        { 1.49f, 0.078f, 0.084f, 0.0f }, { 1.45f, 0.0f, 0.0f, 0.0f }
    };

    heros_lineas(f, articulus, genus, latus ? -0.42f : 0.42f, CUBITUS,
        VI, X, 0.0f, NIHIL);
}
