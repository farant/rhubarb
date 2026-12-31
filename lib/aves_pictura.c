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
#define TABULAE_LATUS   CXXVIII
#define CELLA           VIII      /* pixela coloris unius */
#define CELLARUM        XVI       /* per ordinem tabulae */
#define EXEMPLI_LATUS   XXXII     /* alae fasciatae et caudae */
#define EXEMPLA_AB      LXIV      /* ordo pixelorum ubi incipiunt */
#define EXEMPLORUM      IV        /* per ordinem tabulae */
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
    C_RUBER, C_DORSUM, C_PERSONA, C_ROSTRUM, C_ALA, C_PINNA,
    C_ALA_INFRA, C_CRUS,
    D_FLAVUS, D_FLAVUS_INFRA, D_NIGER, D_ROSTRUM, D_ALBUS, D_CRUS,
    P_NIGER, P_GENA, P_DORSUM, P_LATUS, P_VENTER, P_ALA, P_PINNA,
    P_INFRA,
    L_ALBUS, L_DORSUM, L_APEX, L_ROSTRUM, L_CRUS, L_INFRA,
    N_NIGER, N_ALA, N_CRISTA, N_ALBUS, N_ROSTRUM, N_ORBITA,
    COLORES,
    EXEMPLUM_ALAE,       /* caeruleum, fasciae nigrae, apex albus */
    EXEMPLUM_CAUDAE,
    EXEMPLUM_CARDUELIS   /* nigrum, fasciae II albae */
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
    { 150, 98, 48 }, { 108, 82, 54 }, { 196, 96, 80 },
    { 210, 34, 34 }, { 164, 40, 42 }, { 34, 22, 24 }, { 240, 98, 44 },
    { 158, 36, 38 }, { 118, 32, 36 }, { 212, 100, 92 }, { 112, 62, 60 },
    { 248, 208, 36 }, { 236, 206, 96 }, { 30, 29, 32 },
    { 236, 150, 92 }, { 240, 238, 228 }, { 190, 138, 104 },
    { 32, 31, 34 }, { 242, 242, 238 }, { 136, 134, 128 },
    { 218, 184, 144 }, { 236, 228, 214 }, { 112, 114, 120 },
    { 78, 80, 88 }, { 176, 176, 176 },
    { 246, 246, 244 }, { 160, 170, 182 }, { 36, 36, 42 },
    { 240, 194, 54 }, { 226, 168, 160 }, { 222, 226, 232 },
    { 36, 34, 40 }, { 52, 49, 56 }, { 216, 36, 30 }, { 240, 238, 230 },
    { 104, 106, 112 }, { 238, 206, 96 }
};

nomen structura {
    f32 locus;       /* per axem, a coxa ad caput positivus */
    f32 latus;       /* radius in x */
    f32 altum;       /* radius dorso - ventrem */
    f32 sursum;      /* medium supra axem */
} Circulus;

/* COLOR_NULLUS: pars deest */
nomen structura {
    Color rostrum;
    Color orbita;
    Color femur;
    Color crus;
    Color crista;
    Color cristae_tergum;
    Color cauda;
    Color cauda_infra;
    Color caudae_anguli;
    Color ala;
    Color pinna;
    Color ala_infra;
    Color pinna_infra;
    Color apex;            /* remiges extremae */
    Color fascia;          /* inter tectrices et pinnas */
    Color scapula;         /* ala complicata cum exemplo: margo */
    Color exemplum;
} Tinctura;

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
          f32 capitis_scala;
          f32 cristae_scala;
          b32 clausa;       /* inter ictus alas claudit */
          b32 scandit;      /* in truncis haeret */
     Tinctura tinctura;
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
      0.30f, 0.27f, 0.33f, 40.0f, 1.0f, 1.0f, FALSUM, FALSUM,
      { T_ROSTRUM, ORBITA, T_VENTER, T_CRUS, COLOR_NULLUS, COLOR_NULLUS,
        T_CAUDA, T_CAUDA, T_VENTER, T_ALA, T_PINNA, T_ALA_INFRA,
        T_PINNA_INFRA, COLOR_NULLUS, COLOR_NULLUS, COLOR_NULLUS,
        COLOR_NULLUS } },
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
      0.27f, 0.32f, 0.29f, 34.0f, 1.0f, 1.0f, FALSUM, FALSUM,
      { G_ROSTRUM, G_TORQUES, G_VENTER, G_ROSTRUM, G_CRISTA, G_TORQUES,
        EXEMPLUM_CAUDAE, G_CAUDA_INFRA, COLOR_NULLUS, G_ALA,
        EXEMPLUM_ALAE, G_ALA_INFRA, G_ALA_INFRA, COLOR_NULLUS, G_VENTER,
        G_DORSUM, EXEMPLUM_ALAE } },
    { 0.48f,
      { { -0.330f, 0.034f, 0.029f, 0.020f },
        { -0.240f, 0.079f, 0.075f, 0.000f },
        { -0.110f, 0.123f, 0.125f, -0.012f },
        { 0.030f, 0.144f, 0.152f, -0.020f },
        { 0.140f, 0.134f, 0.144f, -0.012f },
        { 0.230f, 0.108f, 0.114f, 0.004f },
        { 0.300f, 0.084f, 0.088f, 0.018f },
        { 0.360f, 0.040f, 0.040f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.088f, 0.090f, 0.000f },
        { 0.000f, 0.102f, 0.104f, 0.004f },
        { 0.055f, 0.086f, 0.088f, 0.000f },
        { 0.095f, 0.052f, 0.055f, -0.006f },
        { 0.112f, 0.026f, 0.030f, -0.010f } },
      0.315f, 0.034f, 0.085f, 0.050f, 0.440f, 0.070f, 0.250f,
      0.140f, 0.260f, 0.290f, 0.300f, 44.000f, 1.020f, 1.120f,
      FALSUM, FALSUM,
      { C_ROSTRUM, C_PERSONA, C_RUBER, C_CRUS, C_RUBER, C_DORSUM,
        C_DORSUM, C_DORSUM, COLOR_NULLUS, C_ALA, C_PINNA, C_ALA_INFRA,
        C_ALA_INFRA, COLOR_NULLUS, COLOR_NULLUS, COLOR_NULLUS,
        COLOR_NULLUS } },
    { 0.36f,
      { { -0.330f, 0.036f, 0.031f, 0.020f },
        { -0.240f, 0.085f, 0.081f, 0.000f },
        { -0.110f, 0.133f, 0.135f, -0.012f },
        { 0.030f, 0.156f, 0.164f, -0.020f },
        { 0.140f, 0.146f, 0.156f, -0.012f },
        { 0.230f, 0.114f, 0.121f, 0.004f },
        { 0.300f, 0.089f, 0.093f, 0.018f },
        { 0.360f, 0.042f, 0.042f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.088f, 0.090f, 0.000f },
        { 0.000f, 0.102f, 0.104f, 0.004f },
        { 0.055f, 0.086f, 0.088f, 0.000f },
        { 0.095f, 0.052f, 0.055f, -0.006f },
        { 0.112f, 0.026f, 0.030f, -0.010f } },
      0.300f, 0.036f, 0.075f, 0.036f, 0.260f, 0.074f, 0.250f,
      0.140f, 0.260f, 0.260f, 0.280f, 38.000f, 1.060f, 1.000f,
      VERUM, FALSUM,
      { D_ROSTRUM, D_NIGER, D_ALBUS, D_CRUS, COLOR_NULLUS, COLOR_NULLUS,
        D_NIGER, D_ALBUS, D_ALBUS, D_NIGER, D_NIGER, D_FLAVUS_INFRA,
        P_INFRA, COLOR_NULLUS, D_ALBUS, D_NIGER, EXEMPLUM_CARDUELIS } },
    { 0.35f,
      { { -0.330f, 0.038f, 0.032f, 0.020f },
        { -0.240f, 0.089f, 0.084f, 0.000f },
        { -0.110f, 0.138f, 0.140f, -0.012f },
        { 0.030f, 0.162f, 0.171f, -0.020f },
        { 0.140f, 0.151f, 0.162f, -0.012f },
        { 0.230f, 0.130f, 0.137f, 0.004f },
        { 0.300f, 0.101f, 0.106f, 0.018f },
        { 0.360f, 0.048f, 0.048f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.088f, 0.090f, 0.000f },
        { 0.000f, 0.102f, 0.104f, 0.004f },
        { 0.055f, 0.086f, 0.088f, 0.000f },
        { 0.095f, 0.052f, 0.055f, -0.006f },
        { 0.112f, 0.026f, 0.030f, -0.010f } },
      0.290f, 0.044f, 0.050f, 0.022f, 0.400f, 0.056f, 0.240f,
      0.140f, 0.250f, 0.270f, 0.280f, 34.000f, 1.220f, 1.000f,
      VERUM, FALSUM,
      { P_NIGER, P_NIGER, P_LATUS, P_PINNA, COLOR_NULLUS, COLOR_NULLUS,
        P_PINNA, P_INFRA, COLOR_NULLUS, P_ALA, P_PINNA, P_INFRA,
        P_INFRA, COLOR_NULLUS, COLOR_NULLUS, COLOR_NULLUS,
        COLOR_NULLUS } },
    { 1.00f,
      { { -0.330f, 0.030f, 0.026f, 0.020f },
        { -0.240f, 0.071f, 0.067f, 0.000f },
        { -0.110f, 0.110f, 0.112f, -0.012f },
        { 0.030f, 0.129f, 0.136f, -0.020f },
        { 0.140f, 0.120f, 0.129f, -0.012f },
        { 0.230f, 0.099f, 0.105f, 0.004f },
        { 0.300f, 0.077f, 0.081f, 0.018f },
        { 0.360f, 0.037f, 0.037f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.088f, 0.090f, 0.000f },
        { 0.000f, 0.102f, 0.104f, 0.004f },
        { 0.055f, 0.086f, 0.088f, 0.000f },
        { 0.095f, 0.052f, 0.055f, -0.006f },
        { 0.112f, 0.026f, 0.030f, -0.010f } },
      0.330f, 0.050f, 0.130f, 0.030f, 0.200f, 0.105f, 0.420f,
      0.240f, 0.400f, 0.230f, 0.270f, 12.000f, 0.860f, 1.000f,
      FALSUM, FALSUM,
      { L_ROSTRUM, L_ROSTRUM, L_ALBUS, L_CRUS, COLOR_NULLUS,
          COLOR_NULLUS,
        L_ALBUS, L_ALBUS, COLOR_NULLUS, L_DORSUM, L_DORSUM, L_ALBUS,
        L_INFRA, L_APEX, COLOR_NULLUS, COLOR_NULLUS, COLOR_NULLUS } },
    { 0.82f,
      { { -0.330f, 0.028f, 0.024f, 0.020f },
        { -0.240f, 0.066f, 0.062f, 0.000f },
        { -0.110f, 0.102f, 0.104f, -0.012f },
        { 0.030f, 0.120f, 0.126f, -0.020f },
        { 0.140f, 0.112f, 0.120f, -0.012f },
        { 0.230f, 0.080f, 0.084f, 0.004f },
        { 0.300f, 0.062f, 0.065f, 0.018f },
        { 0.360f, 0.030f, 0.030f, 0.026f } },
      { { -0.105f, 0.045f, 0.050f, -0.010f },
        { -0.060f, 0.080f, 0.082f, 0.000f },
        { 0.000f, 0.092f, 0.092f, 0.004f },
        { 0.055f, 0.076f, 0.076f, 0.000f },
        { 0.095f, 0.048f, 0.050f, -0.006f },
        { 0.112f, 0.030f, 0.032f, -0.010f } },
      0.375f, 0.030f, 0.185f, 0.030f, 0.440f, 0.058f, 0.290f,
      0.160f, 0.300f, 0.310f, 0.240f, 44.000f, 0.940f, 1.160f,
      VERUM, VERUM,
      { N_ROSTRUM, N_ORBITA, N_NIGER, N_ROSTRUM, N_CRISTA, N_CRISTA,
        N_NIGER, N_NIGER, COLOR_NULLUS, N_ALA, N_NIGER, N_ALBUS,
        P_ALA, COLOR_NULLUS, COLOR_NULLUS, COLOR_NULLUS,
            COLOR_NULLUS } }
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
    i32 exemplum)
{
    b32 cauda = exemplum == I;
    b32 finis = x >= EXEMPLI_LATUS - (cauda ? IV : V);

    si (exemplum == II)
    {
        /* carduelis: fascia tectricum et margines pinnarum */
        redde (x >= III && x < VIII) || (x >= XVI && x < XIX
            && y >= VIII) || (x >= XXVI && y % VIII < II)
            ? D_ALBUS : D_NIGER;
    }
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

            si (y >= EXEMPLA_AB)
            {
                _pixelum(tabula, x, y, _color_exempli(x % EXEMPLI_LATUS,
                    y % EXEMPLI_LATUS, x / EXEMPLI_LATUS
                        + (y - EXEMPLA_AB) / EXEMPLI_LATUS
                        * EXEMPLORUM));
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
        f32 pars  = ((f32)EXEMPLI_LATUS - 1.0f) / (f32)TABULAE_LATUS;
        i32 k     = (i32)color - (i32)COLORES - I;

        v.u = ((f32)(k % EXEMPLORUM * EXEMPLI_LATUS) + 0.5f)
            / (f32)TABULAE_LATUS + a * pars;
        v.v = ((f32)(EXEMPLA_AB + k / EXEMPLORUM * EXEMPLI_LATUS)
            + 0.5f) / (f32)TABULAE_LATUS + b * pars;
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

interior Color
_color_corporis_novi (
    AvisGenus genus,
          i32 circulus,
          f32 gradus)
{
    commutatio (genus)
    {
        casus AVIS_CARDINALIS:
            redde gradus < 62.0f && circulus < V ? C_DORSUM : C_RUBER;
        casus AVIS_CARDUELIS:
            redde circulus <= I && gradus < 170.0f ? D_ALBUS : D_FLAVUS;
        casus AVIS_PARUS:
            si (circulus >= V)
            {
                redde gradus < 60.0f ? P_DORSUM : gradus < 110.0f
                    ? P_GENA : circulus == VI ? P_NIGER : P_VENTER;
            }
            redde gradus < 78.0f ? P_DORSUM : gradus < 135.0f
                ? P_LATUS : P_VENTER;
        casus AVIS_LARUS:
            redde gradus < 75.0f && circulus >= I && circulus < V
                ? L_DORSUM : L_ALBUS;
        casus AVIS_PICUS:
            /* stria alba a gena per collum */
            redde circulus >= V && gradus > 60.0f && gradus < 125.0f
                ? N_ALBUS : N_NIGER;
        casus AVIS_TURDUS:
        casus AVIS_GARRULUS:
        casus AVIUM_GENERA:
        ordinarius:
            frange;
    }
    redde COLOR_NULLUS;
}

interior Color
_color_capitis_novi (
    AvisGenus genus,
          i32 circulus,
          f32 gradus)
{
    commutatio (genus)
    {
        casus AVIS_CARDINALIS:
            /* persona nigra circa rostrum */
            redde circulus == IV || (circulus == III && gradus > 100.0f)
                ? C_PERSONA : C_RUBER;
        casus AVIS_CARDUELIS:
            redde circulus >= II && gradus < 65.0f ? D_NIGER : D_FLAVUS;
        casus AVIS_PARUS:
            si (gradus < 80.0f || circulus == IV)
            {
                redde P_NIGER;
            }
            redde gradus > 125.0f ? P_NIGER : P_GENA;
        casus AVIS_LARUS:
            redde L_ALBUS;
        casus AVIS_PICUS:
            si (gradus < 60.0f)
            {
                redde N_CRISTA;
            }
            redde gradus < 95.0f ? N_NIGER : gradus > 160.0f
                || gradus < 125.0f ? N_ALBUS : circulus >= II
                ? N_CRISTA : N_NIGER;
        casus AVIS_TURDUS:
        casus AVIS_GARRULUS:
        casus AVIUM_GENERA:
        ordinarius:
            frange;
    }
    redde COLOR_NULLUS;
}

/* @gradus: a dorso (0) ad ventrem (180) */
interior Color
_color_corporis (
    AvisGenus genus,
          i32 circulus,
          f32 gradus)
{
    si (genus > AVIS_GARRULUS)
    {
        redde _color_corporis_novi(genus, circulus, gradus);
    }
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
    si (genus > AVIS_GARRULUS)
    {
        redde _color_capitis_novi(genus, circulus, gradus);
    }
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
      constans Species* s        = f->species;
                 Color  color    = s->tinctura.rostrum;
                   f32  crassum  = s->rostri_crassitudo;
                   f32  initium  = 0.106f;
    StereometriaVector  apex   = _ad(c, 0.0f, -0.018f, initium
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
        StereometriaVector basis   = _ad(c, 0.0f, -0.010f, initium);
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
                             : f->species->tinctura.orbita;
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
    constans Tinctura* t      = &f->species->tinctura;
                  f32  k      = f->species->cristae_scala;
    StereometriaVector frons  = _ad(c, 0.0f, 0.082f, 0.070f);
    StereometriaVector apex    = _ad(c, 0.0f, (0.125f + 0.105f * erecta)
        * k,
        (-0.165f + 0.055f * erecta) * k);
    StereometriaVector cervix  = _ad(c, 0.0f, 0.020f, -0.115f);
    StereometriaVector intus   = _ad(c, 0.0f, 0.040f, -0.030f);
                   s32 l;

    per (l = -I; l <= I; l += II)
    {
        StereometriaVector latus = _ad(c, (f32)l * 0.074f, 0.070f,
            -0.020f);

        _triangulum(f, _vertex(frons, t->crista, 0.0f, 0.0f),
            _vertex(latus, t->crista, 0.0f, 0.0f),
            _vertex(apex, t->crista, 0.0f, 0.0f), intus);
        _triangulum(f, _vertex(latus, t->crista, 0.0f, 0.0f),
            _vertex(cervix, t->cristae_tergum, 0.0f, 0.0f),
            _vertex(apex, t->crista, 0.0f, 0.0f), intus);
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
    constans Species* s      = f->species;
               Color  color  = s->tinctura.cauda;
               Color  infra  = s->tinctura.cauda_infra;
                 f32  sinus  = (f32)mathematica_sinus((f64)(flexus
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
        si (s->tinctura.caudae_anguli)
        {
            /* anguli caudae albi */
            f32 initium = longa * 0.90f;

            _folium(f, s->tinctura.caudae_anguli,
                s->tinctura.caudae_anguli,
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
     constans Tinctura* t = &f->species->tinctura;
    StereometriaVector  p[V][IV];
                   s32  l;
                   i32  k;
                   i32  j;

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

                si (!t->exemplum)
                {
                    color = k == III && t->apex ? t->apex
                        : j == II || k == III ? t->pinna : t->ala;
                    _facies(f, color, p[k][j], p[k][j + I],
                        p[k + I][j + I], p[k + I][j], intus);
                    perge;
                }
                si (j == ZEPHYRUM || k == ZEPHYRUM)
                {
                    _facies(f, j == ZEPHYRUM ? t->scapula : t->ala,
                        p[k][j], p[k][j + I], p[k + I][j + I],
                        p[k + I][j], intus);
                    perge;
                }

                /* exemplum fasciatum per totam alam currit */
                {
                       f32 a = (f32)(k - I) / 3.0f;
                       f32 b = (f32)k / 3.0f;
                    Vertex v_a = _vertex(p[k][j], t->exemplum, a,
                        0.0f);
                    Vertex v_b = _vertex(p[k][j + I], t->exemplum, a,
                        1.0f);
                    Vertex v_c = _vertex(p[k + I][j + I],
                        t->exemplum, b, 1.0f);
                    Vertex v_d = _vertex(p[k + I][j], t->exemplum, b,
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
     constans Species* s             = f->species;
    constans Tinctura* t_s           = &s->tinctura;
                  f32  b             = s->brachium;
                  f32  m             = b + s->manus;
                  f32  frons         = 0.17f;
                  f32  medium        = frons - s->ala_lata * 0.42f;
                  f32  tergum        = frons - s->ala_lata;
                Color  tegmen        = t_s->ala;
                Color  pinna         = t_s->pinna;
                Color  infra         = t_s->ala_infra;
                Color  pinnae_infra  = t_s->pinna_infra;
                  s32  l;
                  i32  j;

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
        si (t_s->fascia)
        {
            /* fascia alba inter tectrices et pinnas */
            _folium(f, t_s->fascia, t_s->fascia, ALA(0.04f, medium
                + 0.022f),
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
            f32 latior   = angulus + (f->genus > AVIS_GARRULUS ? 0.36f
                : 0.24f);
            f32 longa    = s->pinna * (1.0f - 0.36f * t);
            f32 ante     = medium + 0.055f * (1.0f - t)
                - retro * 0.4f * (1.0f - t);
            f32 ante_b   = medium + 0.055f * (1.0f - u)
                - retro * 0.4f * (1.0f - (u > 1.0f ? 1.0f : u));

            _folium(f, t_s->apex && j < III ? t_s->apex : pinna,
                t_s->apex && j < II ? t_s->apex : pinnae_infra,
                ALA(radix, ante),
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
    Color color = f->species->tinctura.crus;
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

        _filum(f, f->species->tinctura.femur, coxa,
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

/* pedes in trunco (z = 0), digiti sursum et deorsum */
interior vacuum
_crura_haerentis (
                Faber* f,
    constans Compages* c)
{
    Color color = f->species->tinctura.crus;
      s32 l;
      s32 k;

    per (l = -I; l <= I; l += II)
    {
                       f32 x      = (f32)l * 0.085f;
        StereometriaVector coxa   = _ad(c, (f32)l * 0.055f, -0.07f,
            -0.05f);
        StereometriaVector talus  = stereometria_vector(x,
            0.02f + (f32)l * 0.03f, -0.012f);

        _filum(f, color, coxa, talus, 0.018f, 0.011f);
        per (k = -I; k <= II; k++)
        {
            f32 angulus = k == II ? PI : (f32)k * 0.5f;

            _filum(f, color, talus, stereometria_vector(talus.x
                + (f32)mathematica_sinus((f64)angulus) * 0.075f,
                talus.y + (f32)mathematica_cosinus((f64)angulus)
                * 0.075f, -0.004f), 0.010f, 0.005f);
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
         f32 k = f->species->capitis_scala;

    c.ante    = stereometria_scalare(c.ante, k);
    c.sursum  = stereometria_scalare(c.sursum, k);
    c.latus   = stereometria_scalare(c.latus, k);
    _fusum(f, &c, f->species->caput, CAPITIS, VERUM);
    _oculos(f, &c);
    si (f->species->tinctura.crista)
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
    _caudam(f, &c, 0.0f, ictus >= 0 ? 1.35f : f->species->clausa
        ? 0.9f : 2.0f);
    si (ictus < 0 && f->species->clausa)
    {
        _alas_complicatas(f, &c);
    }
    alioquin si (ictus < 0)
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

/* in trunco: origo sub pedibus in cortice, truncus ad +z, cauda
 * cortici innititur. @tundit: rostrum lignum tangit */
interior StereometriaVector
_haerentem (
    Faber* f,
      b32  tundit)
{
    Compages c = _compages(stereometria_vector(0.0f, 0.05f, tundit
        ? -0.170f : -0.190f), tundit ? 97.0f : 106.0f, 0.0f);

    _fusum(f, &c, f->species->corpus, CIRCULI, FALSUM);
    _caudam(f, &c, tundit ? -11.0f : -3.0f, 1.1f);
    _alas_complicatas(f, &c);
    _crura_haerentis(f, &c);
    redde _caput(f, &c, tundit ? -4.0f : 12.0f, 0.0f, 0.0f, 0.6f);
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
        casus AVIS_HAERENS:
        casus AVIS_TUNDENS:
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

            si (k >= (i32)AVIS_HAERENS && !SPECIES[genus].scandit)
            {
                perge;
            }
            si (!_fabrum_parare(&f, piscina, &p->colores,
                (AvisGenus)genus))
            {
                redde FALSUM;
            }
            apex = k < AVIS_ICTUS ? _volantem(&f, (s32)k)
                : k == (i32)AVIS_LABENS ? _volantem(&f, -I)
                : k >= (i32)AVIS_HAERENS ? _haerentem(&f,
                    k == (i32)AVIS_TUNDENS) : _stantem(&f,
                    (AvisForma)k);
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
    si (a->sedes == AVIS_IN_TRUNCO)
    {
        f32 ictus = a->actus == AVIS_TUNDIT ? 28.0f
            : a->actus == AVIS_PETIT ? 5.0f : 0.0f;

        redde (i32)(a->aetas * ictus) % II ? (i32)AVIS_TUNDENS
            : (i32)AVIS_HAERENS;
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
        casus AVIS_TUNDIT:
        casus AVIUM_ACTUS:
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

    si (!f->statua)
    {
        redde;
    }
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
