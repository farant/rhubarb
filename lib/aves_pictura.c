/* aves_pictura.c - vide aves_pictura.h
 *
 * Mensurae hic in LONGITUDINIBUS avis (rostrum - cauda circa I);
 * Species.scala eas in unitates mundi vertit.
 *
 * Corpus est FUSUS: circuli circa axem a cauda ad collum, quisque
 * latus XII; caput fusus alter, qui aliter spectare potest. Color
 * faciei ex loco eius in fuso eligitur. Alae, cauda, crista folia
 * tenuia sunt, utrimque picta. */

#include "aves_pictura.h"
#include "mathematica.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265f
#define GRADUS          (PI / 180.0f)
#define LATERA          XII
#define CIRCULI         VIII
#define CAPITIS         VI
#define TABULAE_LATUS   LXIV
#define CELLA           VIII      /* pixela coloris unius */
#define CELLARUM        VIII      /* per ordinem tabulae */
#define EXEMPLI_LATUS   XXXII     /* alae fasciatae et caudae */
#define PINNAE          V
#define PASSUUM         11.0f     /* per secundam */
#define SYLLABARUM      9.0f

nomen enumeratio {
    COLOR_NULLUS = ZEPHYRUM,
    T_DORSUM, T_CAPUT, T_PECTUS, T_GULA, T_VENTER, T_ALA, T_PINNA,
    T_ALA_INFRA, T_PINNA_INFRA, T_CAUDA, T_ROSTRUM, T_CRUS,
    G_DORSUM, G_CRISTA, G_FACIES, G_TORQUES, G_PECTUS, G_VENTER, G_ALA,
    G_ALA_INFRA, G_CAUDA_INFRA, G_ROSTRUM,
    OCULUS, ORBITA, VERMIS, GLANDIS, CUPULA, OS_INTUS,
    COLORES,
    EXEMPLUM_ALAE,       /* caeruleum, fasciae nigrae, apex albus */
    EXEMPLUM_CAUDAE
} Color;

hic_manens constans i8 RGB_COLORUM[COLORES][III] = {
    { 0, 0, 0 },
    { 104, 96, 88 }, { 46, 43, 45 }, { 222, 104, 46 }, { 226, 220,
        210 },
    { 232, 228, 218 }, { 92, 85, 79 }, { 62, 57, 55 }, { 196, 104, 58 },
    { 132, 124, 118 }, { 52, 49, 51 }, { 232, 176, 52 }, { 104, 76,
        58 },
    { 96, 122, 186 }, { 74, 106, 196 }, { 232, 234, 238 },
    { 26, 27, 36 }, { 190, 192, 202 }, { 236, 238, 242 },
    { 48, 104, 206 }, { 158, 166, 186 }, { 172, 180, 200 },
    { 38, 38, 44 },
    { 12, 11, 13 }, { 238, 236, 230 }, { 206, 130, 118 },
    { 150, 98, 48 }, { 108, 82, 54 }, { 196, 96, 80 }
};

nomen structura {
    f32 locus;       /* per axem, a coxa ad caput positivus */
    f32 latus;       /* radius in x */
    f32 altum;       /* radius dorso - ventrem */
    f32 sursum;      /* medium supra axem */
} Circulus;

nomen structura {
          f32 scala;
     Circulus corpus[CIRCULI];
     Circulus caput[CAPITIS];
          f32 collum;       /* caput a coxa per axem */
          f32 colli_altum;
          f32 rostri_longitudo;
          f32 rostri_crassitudo;
          f32 cauda;        /* longitudo ultra corpus */
          f32 caudae_latitudo;
          f32 brachium;
          f32 manus;
          f32 pinna;
          f32 ala_lata;
          f32 crus;         /* humus infra coxam */
          f32 erectus;      /* gradus: stantis axis */
} Species;

hic_manens constans Species SPECIES[AVIUM_GENERA] = {
    { 0.52f,
      { { -0.33f, 0.035f, 0.030f, 0.020f },
        { -0.24f, 0.082f, 0.078f, 0.000f },
        { -0.11f, 0.128f, 0.130f, -0.012f },
        { 0.03f, 0.150f, 0.158f, -0.020f },
        { 0.14f, 0.140f, 0.150f, -0.012f },
        { 0.23f, 0.108f, 0.114f, 0.004f },
        { 0.30f, 0.084f, 0.088f, 0.018f },
        { 0.36f, 0.040f, 0.040f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.088f, 0.090f, 0.000f },
        { 0.000f, 0.102f, 0.104f, 0.004f },
        { 0.055f, 0.086f, 0.088f, 0.000f },
        { 0.095f, 0.052f, 0.055f, -0.006f },
        { 0.112f, 0.026f, 0.030f, -0.010f } },
      0.315f, 0.034f, 0.120f, 0.027f, 0.36f, 0.066f, 0.27f, 0.15f,
      0.30f, 0.27f, 0.33f, 40.0f },
    { 0.60f,
      { { -0.33f, 0.036f, 0.030f, 0.016f },
        { -0.24f, 0.078f, 0.072f, 0.000f },
        { -0.11f, 0.120f, 0.120f, -0.010f },
        { 0.03f, 0.138f, 0.143f, -0.016f },
        { 0.14f, 0.128f, 0.136f, -0.010f },
        { 0.23f, 0.104f, 0.108f, 0.004f },
        { 0.30f, 0.086f, 0.090f, 0.018f },
        { 0.36f, 0.040f, 0.040f, 0.026f } },
      { { -0.110f, 0.050f, 0.055f, -0.004f },
        { -0.062f, 0.090f, 0.092f, 0.004f },
        { 0.000f, 0.102f, 0.102f, 0.006f },
        { 0.055f, 0.084f, 0.084f, 0.000f },
        { 0.095f, 0.054f, 0.056f, -0.006f },
        { 0.112f, 0.032f, 0.036f, -0.010f } },
      0.315f, 0.034f, 0.125f, 0.034f, 0.50f, 0.082f, 0.27f, 0.15f,
      0.27f, 0.32f, 0.29f, 34.0f }
};

/* corpus in mundo avis: medium, axis, dorsum versus */
nomen structura {
    StereometriaVector medium;
    StereometriaVector ante;
    StereometriaVector sursum;
    StereometriaVector latus;     /* sinistrum */
} Compages;

nomen structura {
      StatuaStructor* s;
                 s32  materia;
           AvisGenus  genus;
    constans Species* species;
                 f32  scala;
} Faber;

nomen structura {
    StereometriaVector p;
                   f32 u;
                   f32 v;
} Vertex;


/* ==================================================
 * Tabula colorum
 * ================================================== */

interior vacuum
_pixelum (
        Imago* tabula,
          i32  x,
          i32  y,
        Color  color)
{
    i8* p = tabula->pixela + (memoriae_index)((y * tabula->latitudo + x)
        * IV);

    p[ZEPHYRUM]  = RGB_COLORUM[color][ZEPHYRUM];
    p[I]         = RGB_COLORUM[color][I];
    p[II]        = RGB_COLORUM[color][II];
    p[III]       = CCLV;
}

/* s per longitudinem pinnae a radice, t trans pinnas */
interior Color
_color_exempli (
    i32 x,
    i32 y,
    b32 cauda)
{
    b32 finis = x >= EXEMPLI_LATUS - (cauda ? IV : V);

    si (finis)
    {
        /* cauda: anguli soli albi */
        redde !cauda || y < X || y >= EXEMPLI_LATUS - X ? G_VENTER
            : G_ALA;
    }
    si (x > (cauda ? VIII : VI) && x % V == ZEPHYRUM)
    {
        redde G_TORQUES;
    }
    redde G_ALA;
}

interior b32
_tabulam_pingere (
      Imago* tabula,
    Piscina* piscina)
{
    i32 x;
    i32 y;

    tabula->latitudo = TABULAE_LATUS;
    tabula->altitudo = TABULAE_LATUS;
    tabula->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)(TABULAE_LATUS * TABULAE_LATUS * IV));
    si (!tabula->pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < TABULAE_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < TABULAE_LATUS; x++)
        {
            i32 k = (y / CELLA) * CELLARUM + x / CELLA;

            si (y >= EXEMPLI_LATUS)
            {
                _pixelum(tabula, x, y, _color_exempli(x % EXEMPLI_LATUS,
                    y - EXEMPLI_LATUS, x >= EXEMPLI_LATUS));
            }
            alioquin
            {
                _pixelum(tabula, x, y, k < (i32)COLORES ? (Color)k
                    : COLOR_NULLUS);
            }
        }
    }
    redde VERUM;
}

/* @a, @b: locus in exemplo (0 .. 1); in colore plano nihil valent */
interior Vertex
_vertex (
    StereometriaVector p,
                 Color color,
                   f32 a,
                   f32 b)
{
    Vertex v;

    v.p = p;
    si (color > COLORES)
    {
        f32 pars = ((f32)EXEMPLI_LATUS - 1.0f) / (f32)TABULAE_LATUS;

        v.u = (color == EXEMPLUM_CAUDAE ? 0.5f : 0.0f)
            + 0.5f / (f32)TABULAE_LATUS + a * pars;
        v.v = 0.5f + 0.5f / (f32)TABULAE_LATUS + b * pars;
        redde v;
    }
    v.u = ((f32)((i32)color % CELLARUM) + 0.5f) / (f32)CELLARUM;
    v.v = ((f32)((i32)color / CELLARUM) + 0.5f) / (f32)CELLARUM;
    redde v;
}


/* ==================================================
 * Facies
 * ================================================== */

interior StereometriaVector
_ad (
    constans Compages* c,
                  f32  latus,
                  f32  sursum,
                  f32  ante)
{
    redde stereometria_addere(stereometria_addere(c->medium,
        stereometria_scalare(c->latus, latus)),
        stereometria_addere(stereometria_scalare(c->sursum, sursum),
            stereometria_scalare(c->ante, ante)));
}

interior vacuum
_triangulum (
                 Faber* f,
                Vertex  a,
                Vertex  b,
                Vertex  c,
    StereometriaVector  intus)
{
    f32 st[VI];

    st[ZEPHYRUM]  = a.u;
    st[I]         = a.v;
    st[II]        = b.u;
    st[III]       = b.v;
    st[IV]        = c.u;
    st[V]         = c.v;
    statua_structor_triangulum(f->s, f->materia,
        stereometria_scalare(a.p, f->scala),
        stereometria_scalare(b.p, f->scala),
        stereometria_scalare(c.p, f->scala),
        stereometria_scalare(intus, f->scala), st);
}

/* quadratum plani coloris */
interior vacuum
_facies (
                 Faber* f,
                 Color  color,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    Vertex v_a = _vertex(a, color, 0.0f, 0.0f);
    Vertex v_b = _vertex(b, color, 0.0f, 1.0f);
    Vertex v_c = _vertex(c, color, 1.0f, 1.0f);
    Vertex v_d = _vertex(d, color, 1.0f, 0.0f);

    _triangulum(f, v_a, v_b, v_c, intus);
    _triangulum(f, v_a, v_c, v_d, intus);
}

/* folium tenue: supra et infra coloribus suis. a, b ad radicem, c, d
 * ad apicem; exemplum a radice ad apicem currit. @supra: directio */
interior vacuum
_folium (
                 Faber* f,
                 Color  color,
                 Color  infra,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  supra)
{
    StereometriaVector medium  = stereometria_miscere(a, c, 0.5f);
    StereometriaVector longe   = stereometria_scalare(supra, 5.0f);

    _facies(f, color, a, b, c, d, stereometria_subtrahere(medium,
        longe));
    _facies(f, infra, a, b, c, d, stereometria_addere(medium, longe));
}

/* tubus tenuis trilaterus */
interior vacuum
_filum (
                 Faber* f,
                 Color  color,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  crassum_a,
                   f32  crassum_b)
{
    StereometriaVector medium = stereometria_miscere(a, b, 0.5f);
                   i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
                       f32 u = (f32)k * 2.0f * PI / 3.0f;
                       f32 v = (f32)(k + I) * 2.0f * PI / 3.0f;
        StereometriaVector m = stereometria_vector(
            (f32)mathematica_sinus((f64)u), 0.0f,
            (f32)mathematica_cosinus((f64)u));
        StereometriaVector n = stereometria_vector(
            (f32)mathematica_sinus((f64)v), 0.0f,
            (f32)mathematica_cosinus((f64)v));

        _facies(f, color,
            stereometria_addere(a, stereometria_scalare(m, crassum_a)),
            stereometria_addere(a, stereometria_scalare(n, crassum_a)),
            stereometria_addere(b, stereometria_scalare(n, crassum_b)),
            stereometria_addere(b, stereometria_scalare(m, crassum_b)),
            medium);
    }
}


/* ==================================================
 * Fusi: corpus et caput
 * ================================================== */

/* punctum in circulo; @gyrus 0 in dorso, PI in ventre */
interior StereometriaVector
_in_circulo (
    constans Compages* c,
    constans Circulus* k,
                  f32  gyrus,
                  f32  auctus)
{
    redde _ad(c, (k->latus + auctus)
        * (f32)mathematica_sinus((f64)gyrus),
        k->sursum + (k->altum + auctus)
        * (f32)mathematica_cosinus((f64)gyrus), k->locus);
}

/* circulus fusi corporis in loco quolibet */
interior Circulus
_circulus_medius (
    constans Species* s,
                 f32  locus)
{
    Circulus r = s->corpus[ZEPHYRUM];
         i32 k;

    per (k = I; k < CIRCULI; k++)
    {
        constans Circulus* a = &s->corpus[k - I];
        constans Circulus* b = &s->corpus[k];

        si (locus >= a->locus && locus <= b->locus)
        {
            f32 t = (locus - a->locus) / (b->locus - a->locus);

            r.latus   = a->latus + (b->latus - a->latus) * t;
            r.altum   = a->altum + (b->altum - a->altum) * t;
            r.sursum  = a->sursum + (b->sursum - a->sursum) * t;
        }
    }
    r.locus = locus;
    redde r;
}

/* @gradus: a dorso (0) ad ventrem (180) */
interior Color
_color_corporis (
    AvisGenus genus,
          i32 circulus,
          f32 gradus)
{
    si (genus == AVIS_TURDUS)
    {
        si (circulus <= I)
        {
            redde gradus < 100.0f ? T_DORSUM : T_VENTER;
        }
        si (circulus == VI)
        {
            redde T_CAPUT;
        }
        si (circulus == V)
        {
            redde gradus < 80.0f ? T_CAPUT : T_PECTUS;
        }
        redde gradus < 80.0f ? T_DORSUM : T_PECTUS;
    }
    si (circulus >= V)
    {
        /* torques niger a cervix ad pectus */
        redde gradus < 40.0f ? G_DORSUM : G_TORQUES;
    }
    si (gradus < 80.0f)
    {
        redde G_DORSUM;
    }
    redde circulus >= II && gradus < 140.0f ? G_PECTUS : G_VENTER;
}

interior Color
_color_capitis (
    AvisGenus genus,
          i32 circulus,
          f32 gradus)
{
    si (genus == AVIS_TURDUS)
    {
        redde gradus > 150.0f && circulus >= I ? T_GULA : T_CAPUT;
    }
    si (gradus < 50.0f)
    {
        redde G_CRISTA;
    }
    si (circulus == ZEPHYRUM)
    {
        redde G_TORQUES;
    }
    redde G_FACIES;
}

interior vacuum
_fusum (
                Faber* f,
    constans Compages* c,
    constans Circulus* circuli,
                  i32  numerus,
                  b32  caput)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k + I < numerus; k++)
    {
        StereometriaVector intus = _ad(c, 0.0f,
            (circuli[k].sursum + circuli[k + I].sursum) * 0.5f,
            (circuli[k].locus + circuli[k + I].locus) * 0.5f);

        per (j = ZEPHYRUM; j < LATERA; j++)
        {
              f32 u       = (f32)j * 2.0f * PI / (f32)LATERA;
              f32 v       = (f32)(j + I) * 2.0f * PI / (f32)LATERA;
              f32 gradus  = ((f32)j + 0.5f) * 360.0f / (f32)LATERA;
            Color color;

            gradus  = gradus > 180.0f ? 360.0f - gradus : gradus;
            color   = caput ? _color_capitis(f->genus, k, gradus)
                : _color_corporis(f->genus, k, gradus);
            _facies(f, color, _in_circulo(c, &circuli[k], u, 0.0f),
                _in_circulo(c, &circuli[k], v, 0.0f),
                _in_circulo(c, &circuli[k + I], v, 0.0f),
                _in_circulo(c, &circuli[k + I], u, 0.0f), intus);
        }
    }
}

/* rostrum: conus quadrilaterus; @hiatus gradus quibus patet. Redde:
 * apex */
interior StereometriaVector
_rostrum (
                Faber* f,
    constans Compages* c,
                  f32  hiatus)
{
    constans Species* s      = f->species;
               Color  color  = f->genus == AVIS_TURDUS ? T_ROSTRUM
                   : G_ROSTRUM;
                   f32 crassum = s->rostri_crassitudo;
                   f32 initium = 0.106f;
    StereometriaVector apex   = _ad(c, 0.0f, -0.018f, initium
        + s->rostri_longitudo);
                  s32 k;

    per (k = -I; k <= I; k += II)
    {
                       f32 l       = (f32)k;      /* superius, infra */
                       f32 flexus  = l * hiatus * 0.5f * GRADUS;
        StereometriaVector medium  = _ad(c, 0.0f, -0.010f
            + l * crassum * 0.3f, initium);
        StereometriaVector finis   = _ad(c, 0.0f, -0.018f
            + s->rostri_longitudo
                * (f32)mathematica_sinus((f64)flexus),
            initium + s->rostri_longitudo
                * (l > 0.0f ? 1.0f : 0.92f)
                * (f32)mathematica_cosinus((f64)flexus));
        StereometriaVector summa   = _ad(c, 0.0f, -0.010f
            + l * crassum, initium - 0.004f);
        StereometriaVector basis     = _ad(c, 0.0f, -0.010f, initium);
        StereometriaVector dextra  = _ad(c, -crassum, -0.010f, initium);
        StereometriaVector laeva   = _ad(c, crassum, -0.010f, initium);

        _triangulum(f, _vertex(summa, color, 0.0f, 0.0f),
            _vertex(dextra, color, 0.0f, 0.0f),
            _vertex(finis, color, 0.0f, 0.0f), medium);
        _triangulum(f, _vertex(summa, color, 0.0f, 0.0f),
            _vertex(laeva, color, 0.0f, 0.0f),
            _vertex(finis, color, 0.0f, 0.0f), medium);
        _triangulum(f, _vertex(dextra, OS_INTUS, 0.0f, 0.0f),
            _vertex(laeva, OS_INTUS, 0.0f, 0.0f),
            _vertex(finis, OS_INTUS, 0.0f, 0.0f),
            stereometria_addere(basis, stereometria_scalare(c->sursum,
                l)));
    }
    redde apex;
}

/* oculi cum orbita alba (turdus) aut linea nigra (garrulus) */
interior vacuum
_oculos (
                Faber* f,
    constans Compages* c)
{
    constans Circulus* k = &f->species->caput[II];
                  s32  l;

    per (l = -I; l <= I; l += II)
    {
        f32 x = (f32)l * (k->latus * 0.94f);
        i32 j;
        i32 orbis;

        per (orbis = ZEPHYRUM; orbis < II; orbis++)
        {
                         Color color   = orbis ? OCULUS
                             : f->genus == AVIS_TURDUS ? ORBITA
                             : G_TORQUES;
                           f32 radius  = orbis ? 0.021f : 0.030f;
                           f32 foras   = orbis ? 0.017f : 0.010f;
            StereometriaVector apex    = _ad(c, x + (f32)l * foras,
                0.030f, 0.040f);
            StereometriaVector intus   = _ad(c, 0.0f, 0.030f, 0.030f);

            per (j = ZEPHYRUM; j < VI; j++)
            {
                f32 u = (f32)j * PI / 3.0f;
                f32 v = (f32)(j + I) * PI / 3.0f;
                f32 b = x - (f32)l * (orbis ? 0.002f : 0.012f);

                _triangulum(f, _vertex(apex, color, 0.0f, 0.0f),
                    _vertex(_ad(c, b, 0.030f + radius
                        * (f32)mathematica_sinus((f64)u), 0.036f
                            + radius
                        * (f32)mathematica_cosinus((f64)u)), color,
                        0.0f, 0.0f),
                    _vertex(_ad(c, b, 0.030f + radius
                        * (f32)mathematica_sinus((f64)v), 0.036f
                            + radius
                        * (f32)mathematica_cosinus((f64)v)), color,
                        0.0f, 0.0f), intus);
            }
        }
    }
}

/* crista: tectum acutum a fronte ad cervicem; @erecta 0 .. 1 */
interior vacuum
_cristam (
                Faber* f,
    constans Compages* c,
                  f32  erecta)
{
    StereometriaVector frons   = _ad(c, 0.0f, 0.082f, 0.070f);
    StereometriaVector apex    = _ad(c, 0.0f, 0.125f + 0.105f * erecta,
        -0.165f + 0.055f * erecta);
    StereometriaVector cervix = _ad(c, 0.0f, 0.020f, -0.115f);
    StereometriaVector intus = _ad(c, 0.0f, 0.040f, -0.030f);
                   s32 l;

    per (l = -I; l <= I; l += II)
    {
        StereometriaVector latus = _ad(c, (f32)l * 0.074f, 0.070f,
            -0.020f);

        _triangulum(f, _vertex(frons, G_CRISTA, 0.0f, 0.0f),
            _vertex(latus, G_CRISTA, 0.0f, 0.0f),
            _vertex(apex, G_CRISTA, 0.0f, 0.0f), intus);
        _triangulum(f, _vertex(latus, G_CRISTA, 0.0f, 0.0f),
            _vertex(cervix, G_TORQUES, 0.0f, 0.0f),
            _vertex(apex, G_CRISTA, 0.0f, 0.0f), intus);
    }
}


/* ==================================================
 * Cauda, alae, crura
 * ================================================== */

/* @flexus: gradus supra axem corporis; @patens: latitudinis pars */
interior vacuum
_caudam (
                Faber* f,
    constans Compages* c,
                  f32  flexus,
                  f32  patens)
{
    constans Species* s   = f->species;
               Color  color  = f->genus == AVIS_TURDUS ? T_CAUDA
                   : EXEMPLUM_CAUDAE;
               Color infra  = f->genus == AVIS_TURDUS ? T_CAUDA
                   : G_CAUDA_INFRA;
                 f32 sinus  = (f32)mathematica_sinus((f64)(flexus
                     * GRADUS));
                 f32 cosinus = (f32)mathematica_cosinus((f64)(flexus
                     * GRADUS));
                 s32 l;

    per (l = -I; l <= I; l += II)
    {
        f32 radix = (f32)l * 0.036f;
        f32 finis = (f32)l * s->caudae_latitudo * patens;
        f32 longa = s->cauda;

        /* latera paulum declivia: dorsum caudae carinatum */
        _folium(f, color, infra, _ad(c, 0.0f, 0.040f, -0.27f),
            _ad(c, radix, 0.028f, -0.27f),
            _ad(c, finis, 0.022f + longa * 0.94f * sinus,
                -0.27f - longa * 0.94f * cosinus),
            _ad(c, 0.0f, 0.036f + longa * sinus,
                -0.27f - longa * cosinus), c->sursum);
        si (f->genus == AVIS_TURDUS)
        {
            /* anguli caudae albi */
            f32 initium = longa * 0.90f;

            _folium(f, T_VENTER, T_VENTER,
                _ad(c, finis * 0.62f, 0.032f + initium * sinus,
                    -0.27f - initium * cosinus),
                _ad(c, finis * 0.97f, 0.028f + initium * sinus,
                    -0.27f - initium * cosinus),
                _ad(c, finis * 1.02f, 0.026f + longa * 0.955f * sinus,
                    -0.27f - longa * 0.955f * cosinus),
                _ad(c, finis * 0.62f, 0.032f + longa * 0.985f * sinus,
                    -0.27f - longa * 0.985f * cosinus), c->sursum);
        }
    }
}

/* alae complicatae: scutum super latus corporis, ordines III, a
 * humero usque supra caudam */
interior vacuum
_alas_complicatas (
                Faber* f,
    constans Compages* c)
{
    hic_manens constans f32 LOCI[V]    = { 0.215f, 0.10f, -0.05f,
        -0.22f, -0.42f };
    hic_manens constans f32 SUMMI[V]   = { 62.0f, 44.0f, 36.0f, 26.0f,
        20.0f };
    hic_manens constans f32 INFIMI[V]     = { 84.0f, 112.0f, 112.0f,
        98.0f, 40.0f };
    StereometriaVector p[V][IV];
                   s32 l;
                   i32 k;
                   i32 j;

    per (l = -I; l <= I; l += II)
    {
        per (k = ZEPHYRUM; k < V; k++)
        {
            Circulus r = _circulus_medius(f->species, LOCI[k]);

            si (k == IV)
            {
                r.latus   = 0.050f;
                r.altum   = 0.035f;
                r.sursum  = 0.040f;
            }
            per (j = ZEPHYRUM; j < IV; j++)
            {
                f32 gradus = SUMMI[k] + (INFIMI[k] - SUMMI[k]) * (f32)j
                    / 3.0f;

                p[k][j] = _in_circulo(c, &r, (f32)l * gradus * GRADUS,
                    k == ZEPHYRUM ? 0.002f : j == ZEPHYRUM ? 0.008f
                    : 0.018f);
            }
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            per (j = ZEPHYRUM; j < III; j++)
            {
                             Color color;
                StereometriaVector intus = _ad(c, 0.0f, 0.0f,
                    (LOCI[k] + LOCI[k + I]) * 0.5f);

                si (f->genus == AVIS_TURDUS)
                {
                    color = j == II || k == III ? T_PINNA : T_ALA;
                    _facies(f, color, p[k][j], p[k][j + I],
                        p[k + I][j + I], p[k + I][j], intus);
                    perge;
                }
                si (j == ZEPHYRUM || k == ZEPHYRUM)
                {
                    _facies(f, j == ZEPHYRUM ? G_DORSUM : G_ALA,
                        p[k][j], p[k][j + I], p[k + I][j + I],
                        p[k + I][j], intus);
                    perge;
                }

                /* exemplum fasciatum per totam alam currit */
                {
                       f32 a = (f32)(k - I) / 3.0f;
                       f32 b = (f32)k / 3.0f;
                    Vertex v_a = _vertex(p[k][j], EXEMPLUM_ALAE, a,
                        0.0f);
                    Vertex v_b = _vertex(p[k][j + I], EXEMPLUM_ALAE, a,
                        1.0f);
                    Vertex v_c = _vertex(p[k + I][j + I],
                        EXEMPLUM_ALAE, b, 1.0f);
                    Vertex v_d = _vertex(p[k + I][j], EXEMPLUM_ALAE, b,
                        0.0f);

                    _triangulum(f, v_a, v_b, v_c, intus);
                    _triangulum(f, v_a, v_c, v_d, intus);
                }
            }
        }
        si (f->genus == AVIS_GARRULUS)
        {
            /* fascia alba tectricum */
            _facies(f, G_VENTER,
                stereometria_addere(stereometria_miscere(p[I][I],
                    p[II][I], 0.05f), stereometria_scalare(c->latus,
                    (f32)l * 0.013f)),
                stereometria_addere(stereometria_miscere(p[I][III],
                    p[II][III], 0.05f), stereometria_scalare(c->latus,
                    (f32)l * 0.013f)),
                stereometria_addere(stereometria_miscere(p[I][III],
                    p[II][III], 0.24f), stereometria_scalare(c->latus,
                    (f32)l * 0.013f)),
                stereometria_addere(stereometria_miscere(p[I][I],
                    p[II][I], 0.24f), stereometria_scalare(c->latus,
                    (f32)l * 0.013f)), _ad(c, 0.0f, 0.0f, 0.0f));
        }
    }
}

/* punctum alae patentis: @longe ab humero per brachium et manum,
 * @ante in directione axis */
interior StereometriaVector
_in_ala (
       constans Faber* f,
    constans Compages* c,
                  f32  latus,
                  f32  flexus,
                  f32  extremus,
                  f32  longe,
                  f32  ante)
{
    f32 brachium  = f->species->brachium;
    f32 intus     = longe < brachium ? longe : brachium;
    f32 foris     = longe - intus;

    redde _ad(c, latus * (0.07f
            + intus * (f32)mathematica_cosinus((f64)flexus)
            + foris * (f32)mathematica_cosinus((f64)extremus)),
        0.055f + intus * (f32)mathematica_sinus((f64)flexus)
            + foris * (f32)mathematica_sinus((f64)extremus), ante);
}

interior vacuum
_alas (
                Faber* f,
    constans Compages* c,
                  f32  flexus,
                  f32  extremus,
                  f32  retro)
{
    constans Species* s        = f->species;
                 b32  turdus   = f->genus == AVIS_TURDUS;
                 f32  b        = s->brachium;
                 f32  m        = b + s->manus;
                 f32  frons    = 0.17f;
                 f32  medium   = frons - s->ala_lata * 0.42f;
                 f32  tergum   = frons - s->ala_lata;
               Color  tegmen  = turdus ? T_ALA : G_ALA;
               Color  pinna    = turdus ? T_PINNA : EXEMPLUM_ALAE;
               Color  infra    = turdus ? T_ALA_INFRA : G_ALA_INFRA;
               Color  pinnae_infra = turdus ? T_PINNA_INFRA
                   : G_ALA_INFRA;
                 s32 l;
                 i32 j;

    flexus    *= GRADUS;
    extremus  *= GRADUS;
    per (l = -I; l <= I; l += II)
    {
        f32 x = (f32)l;

#define ALA(longe, ante) _in_ala(f, c, x, flexus, extremus, longe, ante)
        _folium(f, tegmen, infra, ALA(-0.03f, frons - 0.02f),
            ALA(b, frons + 0.035f), ALA(b, medium + 0.02f),
            ALA(-0.03f, medium), c->sursum);
        _folium(f, tegmen, infra, ALA(b, frons + 0.035f),
            ALA(m, frons - 0.035f - retro * 0.4f),
            ALA(m, medium - retro * 0.4f), ALA(b, medium + 0.02f),
            c->sursum);
        _folium(f, pinna, pinnae_infra, ALA(-0.03f, medium),
            ALA(b, medium + 0.02f), ALA(b, tergum), ALA(-0.03f, tergum
                + 0.03f), c->sursum);
        si (!turdus)
        {
            /* fascia alba inter tectrices et pinnas */
            _folium(f, G_VENTER, G_VENTER, ALA(0.04f, medium + 0.022f),
                ALA(b, medium + 0.042f), ALA(b, medium + 0.008f),
                ALA(0.04f, medium - 0.008f), c->sursum);
        }

        /* remiges manus ut flabellum */
        per (j = ZEPHYRUM; j < PINNAE; j++)
        {
            f32 t        = (f32)j / (f32)(PINNAE - I);
            f32 u        = (f32)(j + I) / (f32)(PINNAE - I);
            f32 radix    = m - s->manus * t;
            f32 radix_b  = m - s->manus * (u > 1.0f ? 1.0f : u);
            f32 angulus  = (8.0f + 74.0f * t) * GRADUS + retro * 1.8f;
            f32 latior   = angulus + 0.24f;
            f32 longa    = s->pinna * (1.0f - 0.36f * t);
            f32 ante     = medium + 0.055f * (1.0f - t)
                - retro * 0.4f * (1.0f - t);
            f32 ante_b   = medium + 0.055f * (1.0f - u)
                - retro * 0.4f * (1.0f - (u > 1.0f ? 1.0f : u));

            _folium(f, pinna, pinnae_infra, ALA(radix, ante),
                ALA(radix_b - 0.01f, ante_b),
                ALA(radix_b - 0.01f + longa * 0.93f
                    * (f32)mathematica_cosinus((f64)latior),
                    ante_b - longa * 0.93f
                    * (f32)mathematica_sinus((f64)latior)),
                ALA(radix + longa * (f32)mathematica_cosinus(
                    (f64)angulus), ante - longa
                    * (f32)mathematica_sinus((f64)angulus)),
                c->sursum);
        }
#undef ALA
    }
}

/* @passus: pes sinister ante (positivus), dexter retro */
interior vacuum
_crura (
                Faber* f,
    constans Compages* c,
                  f32  passus)
{
    Color color = f->genus == AVIS_TURDUS ? T_CRUS : G_ROSTRUM;
      s32 l;
      s32 k;

    per (l = -I; l <= I; l += II)
    {
                       f32 x = (f32)l * 0.062f;
                       f32 z = (f32)l * passus;
        StereometriaVector coxa  = stereometria_vector(x,
            c->medium.y - 0.075f, c->medium.z - 0.02f);
        StereometriaVector genu  = stereometria_vector(x,
            c->medium.y * 0.44f, c->medium.z - 0.055f + z * 0.35f);
        StereometriaVector talus = stereometria_vector(x,
            z < 0.0f ? 0.035f : 0.006f, c->medium.z + 0.015f + z);

        _filum(f, f->genus == AVIS_TURDUS ? T_VENTER : G_VENTER, coxa,
            genu, 0.034f, 0.013f);
        _filum(f, color, genu, talus, 0.013f, 0.010f);
        per (k = -I; k <= II; k++)
        {
            /* digiti III ante, unus retro */
            f32 angulus   = k == II ? PI : (f32)k * 0.42f;
            f32 extensio  = k == II ? 0.055f : 0.085f;

            _filum(f, color, talus, stereometria_vector(talus.x
                + (f32)mathematica_sinus((f64)angulus) * extensio,
                talus.y - 0.002f, talus.z
                + (f32)mathematica_cosinus((f64)angulus) * extensio),
                0.009f, 0.004f);
        }
    }
}


/* ==================================================
 * Positurae
 * ================================================== */

/* @axis: gradus supra planum */
interior Compages
_compages (
    StereometriaVector medium,
                   f32 axis,
                   f32 gyrus)
{
    Compages c;
         f32 s_a = (f32)mathematica_sinus((f64)(axis * GRADUS));
         f32 c_a = (f32)mathematica_cosinus((f64)(axis * GRADUS));
         f32 s_g = (f32)mathematica_sinus((f64)(gyrus * GRADUS));
         f32 c_g = (f32)mathematica_cosinus((f64)(gyrus * GRADUS));

    c.medium  = medium;
    c.ante    = stereometria_vector(c_a * s_g, s_a, c_a * c_g);
    c.latus   = stereometria_vector(c_g, 0.0f, -s_g);
    c.sursum  = stereometria_crux(c.ante, c.latus);
    redde c;
}

/* caput in fine colli. Redde: apex rostri */
interior StereometriaVector
_caput (
                Faber* f,
    constans Compages* corpus,
                  f32  elatio,
                  f32  gyrus,
                  f32  hiatus,
                  f32  crista)
{
    Compages c = _compages(_ad(corpus, 0.0f, f->species->colli_altum,
        f->species->collum), elatio, gyrus);

    _fusum(f, &c, f->species->caput, CAPITIS, VERUM);
    _oculos(f, &c);
    si (f->genus == AVIS_GARRULUS)
    {
        _cristam(f, &c, crista);
    }
    redde _rostrum(f, &c, hiatus);
}

/* phasis 0: alae summae; extremum post brachium venit, et manus in
 * ascensu retro trahitur */
interior StereometriaVector
_volantem (
    Faber* f,
      s32  ictus)
{
    Compages c = _compages(stereometria_vector(0.0f, 0.0f, 0.0f), 0.0f,
        0.0f);

    _fusum(f, &c, f->species->corpus, CIRCULI, FALSUM);
    _caudam(f, &c, 0.0f, ictus < 0 ? 2.0f : 1.35f);
    si (ictus < 0)
    {
        _alas(f, &c, 9.0f, 2.0f, 0.0f);
    }
    alioquin
    {
        f64 phasis    = (f64)ictus / (f64)AVIS_ICTUS * 2.0 * (f64)PI;
        f32 brachii   = 8.0f + 42.0f * (f32)mathematica_cosinus(phasis);
        f32 ascensus  = -(f32)mathematica_sinus(phasis);

        _alas(f, &c, brachii, brachii * 0.6f + 34.0f
            * (f32)mathematica_cosinus(phasis - 0.9), ascensus > 0.0f
            ? ascensus * 0.17f : 0.0f);
    }
    redde _caput(f, &c, 2.0f, 0.0f, 0.0f, 0.0f);
}

interior StereometriaVector
_stantem (
        Faber* f,
    AvisForma  forma)
{
      constans Species* s       = f->species;
                   f32  axis    = s->erectus;
                   f32  elatio  = 2.0f;
                   f32  gyrus   = 0.0f;
                   f32  hiatus  = 0.0f;
                   f32  crista  = 0.45f;
                   f32  altum   = s->crus;
                   f32  passus  = 0.0f;
                   f32  cauda   = -4.0f;
              Compages  c;
    StereometriaVector  apex;

    commutatio (forma)
    {
        casus AVIS_STANS_SINISTRORSUM:
            gyrus = 58.0f;
            frange;
        casus AVIS_STANS_DEXTRORSUM:
            gyrus = -58.0f;
            frange;
        casus AVIS_CURRENS_SINISTRO:
        casus AVIS_CURRENS_DEXTRO:
            axis    = 15.0f;
            altum   = s->crus * 0.90f;
            passus  = forma == AVIS_CURRENS_SINISTRO ? 0.15f : -0.15f;
            crista  = 0.1f;
            frange;
        casus AVIS_PRONA:
            axis    = -33.0f;
            elatio  = -63.0f;
            cauda   = 6.0f;
            crista  = 0.0f;
            frange;
        casus AVIS_TRAHENS:
            axis    = 14.0f;
            elatio  = -34.0f;
            altum   = s->crus * 0.80f;
            passus  = 0.05f;
            cauda   = -14.0f;
            crista  = 0.0f;
            frange;
        casus AVIS_CANTANS:
            axis    = s->erectus + 8.0f;
            elatio  = 24.0f;
            hiatus  = 38.0f;
            crista  = 1.0f;
            cauda   = -10.0f;
            frange;
        casus AVIS_STANS:
        casus AVIS_LABENS:
        casus AVIUM_FORMAE:
        ordinarius:
            frange;
    }
    c = _compages(stereometria_vector(0.0f, altum, 0.0f), axis, 0.0f);
    _fusum(f, &c, s->corpus, CIRCULI, FALSUM);
    _caudam(f, &c, cauda, 1.0f);
    _alas_complicatas(f, &c);
    _crura(f, &c, passus);
    apex = _caput(f, &c, elatio, gyrus, hiatus, crista);
    si (forma == AVIS_TRAHENS && f->genus == AVIS_TURDUS)
    {
        /* vermis tentus e humo */
        _filum(f, VERMIS, apex, stereometria_vector(0.0f, -0.05f,
            apex.z + 0.07f), 0.011f, 0.014f);
    }
    redde apex;
}

interior b32
_fabrum_parare (
             Faber* f,
           Piscina* piscina,
    constans Imago* colores,
         AvisGenus  genus)
{
    f->genus    = genus;
    f->species  = &SPECIES[genus];
    f->scala    = f->species->scala;
    f->s        = statua_structor_creare(piscina);
    si (!f->s)
    {
        redde FALSUM;
    }
    /* textura una omnibus communis, semel in machina */
    statua_structor_texturas_alienas(f->s, VERUM);
    f->materia = statua_structor_materia_texturae(f->s, colores);
    redde f->materia >= 0
        && statua_structor_materia_nivalis(f->s, f->materia, FALSUM)
        && statua_structor_materia_ubique(f->s, f->materia, VERUM);
}

interior b32
_finire (
              Faber*  f,
            Piscina*  piscina,
       FormaLocanda*  forma,
      StatuaSphaera** sphaerae)
{
    si (!forma_locanda_finire(piscina, f->s, forma))
    {
        redde FALSUM;
    }
    *sphaerae = statua_sphaerae_partium(forma->statua, piscina);
    redde *sphaerae != NIHIL;
}

/* glans in rostro: origo in medio */
interior b32
_glandem_struere (
    AvesPictura* p,
        Piscina* piscina)
{
       Faber f;
    Compages c = _compages(stereometria_vector(0.0f, 0.0f, 0.0f), 90.0f,
        0.0f);
    hic_manens constans Circulus NUX[V] = {
        { -0.060f, 0.010f, 0.010f, 0.0f },
        { -0.035f, 0.036f, 0.036f, 0.0f },
        { 0.010f, 0.040f, 0.040f, 0.0f },
        { 0.012f, 0.047f, 0.047f, 0.0f },
        { 0.042f, 0.018f, 0.018f, 0.0f }
    };
         i32 k;
         i32 j;

    si (!_fabrum_parare(&f, piscina, &p->colores, AVIS_GARRULUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        per (j = ZEPHYRUM; j < VI; j++)
        {
            f32 u = (f32)j * PI / 3.0f;
            f32 v = (f32)(j + I) * PI / 3.0f;

            _facies(&f, k < II ? GLANDIS : CUPULA,
                _in_circulo(&c, &NUX[k], u, 0.0f),
                _in_circulo(&c, &NUX[k], v, 0.0f),
                _in_circulo(&c, &NUX[k + I], v, 0.0f),
                _in_circulo(&c, &NUX[k + I], u, 0.0f),
                stereometria_vector(0.0f, NUX[k].locus, 0.0f));
        }
    }
    redde _finire(&f, piscina, &p->glans, &p->glandis_sphaera);
}

b32
aves_picturam_struere (
    AvesPictura* p,
        Piscina* piscina)
{
    i32 genus;
    i32 k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    si (   !_tabulam_pingere(&p->colores, piscina)
        || !_glandem_struere(p, piscina))
    {
        redde FALSUM;
    }
    per (genus = ZEPHYRUM; genus < (i32)AVIUM_GENERA; genus++)
    {
        per (k = ZEPHYRUM; k < (i32)AVIUM_FORMAE; k++)
        {
                         Faber f;
            StereometriaVector apex;

            si (!_fabrum_parare(&f, piscina, &p->colores,
                (AvisGenus)genus))
            {
                redde FALSUM;
            }
            apex = k < AVIS_ICTUS ? _volantem(&f, (s32)k)
                : k == (i32)AVIS_LABENS ? _volantem(&f, -I)
                : _stantem(&f, (AvisForma)k);
            p->rostra[genus][k] = stereometria_scalare(apex, f.scala);
            si (!_finire(&f, piscina, &p->formae[genus][k],
                &p->sphaerae[genus][k]))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

i32
aves_forma (
    constans Avis* a)
{
    si (a->sedes == AVIS_VOLAT)
    {
        redde a->quatit ? (i32)(a->ala * (f32)AVIS_ICTUS) % AVIS_ICTUS
            : (i32)AVIS_LABENS;
    }
    commutatio (a->actus)
    {
        casus AVIS_CURRIT:
            redde (i32)(a->aetas * PASSUUM) % II
                ? (i32)AVIS_CURRENS_SINISTRO
                : (i32)AVIS_CURRENS_DEXTRO;
        casus AVIS_PETIT:
            redde (i32)AVIS_PRONA;
        casus AVIS_TRAHIT:
            /* vicibus trahit et recuperat */
            redde (i32)(a->aetas * 3.0f) % III == II ? (i32)AVIS_PRONA
                : (i32)AVIS_TRAHENS;
        casus AVIS_CLAMAT:
            redde (i32)(a->aetas * SYLLABARUM) % III == II
                ? (i32)AVIS_STANS : (i32)AVIS_CANTANS;
        casus AVIS_QUIESCIT:
        ordinarius:
            frange;
    }
    redde a->caput > 0 ? (i32)AVIS_STANS_SINISTRORSUM
        : a->caput < 0 ? (i32)AVIS_STANS_DEXTRORSUM : (i32)AVIS_STANS;
}

StereometriaMatrix
aves_locatio (
    f32 x,
    f32 y,
    f32 z,
    f32 angulus,
    f32 elatio,
    f32 inclinatio,
    f32 scala)
{
    StereometriaQuaternio q = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), angulus);

    si (elatio != 0.0f)
    {
        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), -elatio));
    }
    si (inclinatio != 0.0f)
    {
        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
                0.0f, 1.0f), inclinatio));
    }
    redde stereometria_ex_trs(stereometria_vector(x, y, z), q,
        stereometria_vector(scala, scala, scala));
}

vacuum
aves_picturam_locare (
      constans AvesPictura* p,
                 AvisGenus  genus,
                       i32  forma,
        StereometriaMatrix  locatio,
                       b32  glans,
             StatuaLocatae* index)
{
    constans FormaLocanda* f = &p->formae[genus][forma];
             StatuaLocata  l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = f->statua;
    l.matrices  = f->matrices;
    l.sphaerae  = p->sphaerae[genus][forma];
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
    si (glans)
    {
        l.statua    = p->glans.statua;
        l.matrices  = p->glans.matrices;
        l.sphaerae  = p->glandis_sphaera;
        l.locatio   = stereometria_multiplicare(locatio,
            stereometria_translatio(p->rostra[genus][forma]));
        (vacuum)statua_locatae_addere(index, &l);
    }
}
