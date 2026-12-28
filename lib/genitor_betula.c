/* genitor_betula.c - betula: vide genitor_betula.h */
#include "genitor_betula.h"
#include "fixus.h"
#include "genitor_saxum.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

enumeratio {
    PAR_ALTITUDO = 0,
    PAR_TRUNCI,
    PAR_CRASSITUDO,
    PAR_INCLINATIO,
    PAR_CURVATURA,
    PAR_RAMI,
    PAR_COMA_INITIUM,
    PAR_RAMI_ANGULUS,
    PAR_RAMI_LONGITUDO,
    PAR_FLEXUS,
    PAR_FOLIA_DENSITAS,
    PAR_FOLIA_MAGNITUDO,
    PAR_MACULAE,
    PAR_FURCAE,
    PAR_RADICUM_ALTITUDO,
    PARAMETRA
};

hic_manens constans GenitorParametrum PARAMETRA_BETULAE[PARAMETRA] = {
    { "altitudo", "height", 5.0f, 16.0f, 9.5f, 0.5f },
    { "trunci", "stems", 1.0f, 3.0f, 1.0f, 1.0f },
    { "crassitudo", "trunk radius", 0.10f, 0.45f, 0.20f, 0.02f },
    { "inclinatio", "lean (degrees)", 0.0f, 25.0f, 5.0f, 1.0f },
    { "curvatura", "trunk curve", 0.0f, 1.0f, 0.35f, 0.05f },
    { "rami", "branches per stem", 4.0f, 24.0f, 13.0f, 1.0f },
    { "coma_initium", "crown starts at", 0.2f, 0.7f, 0.38f, 0.02f },
    { "rami_angulus", "branch angle (degrees)", 15.0f, 80.0f, 42.0f,
        1.0f },
    { "rami_longitudo", "branch length", 0.10f, 0.50f, 0.26f, 0.02f },
    { "flexus", "droop", 0.0f, 1.0f, 0.5f, 0.05f },
    { "folia_densitas", "leaf clumps per branch", 1.0f, 6.0f, 3.0f,
        1.0f },
    { "folia_magnitudo", "leaf clump size", 0.4f, 2.0f, 1.0f, 0.05f },
    { "maculae", "bark marks", 0.0f, 1.0f, 0.5f, 0.05f },
    { "furcae", "forking", 0.0f, 1.0f, 0.0f, 0.05f },
    { "grallae", "stilt root height", 0.0f, 2.0f, 0.0f, 0.1f }
};

/* BETULA LUTEA (Betula alleghaniensis): eaedem claves, fines et
 * ordinaria alia - altior, crassior, rami patentiores, coma lata */
hic_manens constans GenitorParametrum PARAMETRA_LUTEAE[PARAMETRA] = {
    { "altitudo", "height", 6.0f, 18.0f, 11.0f, 0.5f },
    { "trunci", "stems", 1.0f, 2.0f, 1.0f, 1.0f },
    { "crassitudo", "trunk radius", 0.14f, 0.60f, 0.28f, 0.02f },
    { "inclinatio", "lean (degrees)", 0.0f, 20.0f, 3.0f, 1.0f },
    { "curvatura", "trunk curve", 0.0f, 1.0f, 0.3f, 0.05f },
    { "rami", "branches per stem", 4.0f, 24.0f, 14.0f, 1.0f },
    { "coma_initium", "crown starts at", 0.2f, 0.7f, 0.42f, 0.02f },
    { "rami_angulus", "branch angle (degrees)", 15.0f, 85.0f, 58.0f,
        1.0f },
    { "rami_longitudo", "branch length", 0.10f, 0.55f, 0.34f, 0.02f },
    { "flexus", "droop", 0.0f, 1.0f, 0.3f, 0.05f },
    { "folia_densitas", "leaf clumps per branch", 1.0f, 6.0f, 3.0f,
        1.0f },
    { "folia_magnitudo", "leaf clump size", 0.4f, 2.0f, 1.15f, 0.05f },
    { "maculae", "bark curls", 0.0f, 1.0f, 0.5f, 0.05f },
    { "furcae", "forking", 0.0f, 1.0f, 0.6f, 0.05f },
    { "grallae", "stilt root height", 0.0f, 2.0f, 0.0f, 0.1f }
};

/* BETULA IN SAXO: lutea super saxum graniti nata. Claves luteae
 * eaedem eodem ordine ("grallae" hic: quantum pes trunci supra
 * saxum stat), deinde tres propriae */
enumeratio {
    PAR_SAXI_MENSURA = PARAMETRA,
    PAR_SAXI_ROTUNDITAS,
    PAR_RADICES,
    PARAMETRA_SUPER
};

hic_manens constans GenitorParametrum
    PARAMETRA_SUPER_SAXUM[PARAMETRA_SUPER] = {
    { "altitudo", "height", 6.0f, 18.0f, 9.5f, 0.5f },
    { "trunci", "stems (ignored: always one)", 1.0f, 2.0f, 1.0f,
        1.0f },
    { "crassitudo", "trunk radius", 0.14f, 0.60f, 0.26f, 0.02f },
    { "inclinatio", "lean (degrees)", 0.0f, 20.0f, 4.0f, 1.0f },
    { "curvatura", "trunk curve", 0.0f, 1.0f, 0.4f, 0.05f },
    { "rami", "branches per stem", 4.0f, 24.0f, 14.0f, 1.0f },
    { "coma_initium", "crown starts at", 0.2f, 0.7f, 0.42f, 0.02f },
    { "rami_angulus", "branch angle (degrees)", 15.0f, 85.0f, 58.0f,
        1.0f },
    { "rami_longitudo", "branch length", 0.10f, 0.55f, 0.34f, 0.02f },
    { "flexus", "droop", 0.0f, 1.0f, 0.3f, 0.05f },
    { "folia_densitas", "leaf clumps per branch", 1.0f, 6.0f, 3.0f,
        1.0f },
    { "folia_magnitudo", "leaf clump size", 0.4f, 2.0f, 1.15f, 0.05f },
    { "maculae", "bark curls", 0.0f, 1.0f, 0.5f, 0.05f },
    { "furcae", "forking", 0.0f, 1.0f, 0.6f, 0.05f },
    { "grallae", "trunk base above the rock", 0.0f, 1.0f, 0.3f,
        0.05f },
    { "saxum", "boulder size (share of joint cell)", 0.2f, 1.0f, 0.8f,
        0.05f },
    { "rotunditas", "boulder roundness", 0.0f, 1.0f, 0.55f, 0.05f },
    { "radices", "roots over the rock", 3.0f, 9.0f, 6.0f, 1.0f }
};

#define TRUNCI_PARTES     VIII
#define TRUNCI_LATERA     VI
#define RAMI_PARTES       III
#define RAMI_LATERA       IV
#define TEXTURA_LATITUDO  LXIV
#define TEXTURA_ALTITUDO  CCLVI
#define PI_NUMERUS        3.14159265f
#define ANGULUS_AUREUS    2.3999632f    /* radiani */

/* rivi fortuitorum: structura a tempore anni non pendet */
#define RIVUS_STRUCTURAE  I
#define RIVUS_CORTICIS    II
#define RIVUS_LAPSUS      III
#define RIVUS_FURCARUM    IV    /* proprius: furcae 0 nihil mutat */
#define RIVUS_RADICUM     V     /* proprius: radicum_altitudo 0 nihil mutat */
#define RADICIS_LATERA    V
#define RIVUS_SAXI        977u  /* cellula petrae ex semine */
#define RADICIS_PUNCTA    LXIV
#define RADICIS_GRADUS    0.28f /* passus radicis super saxum */

/* SPECIES: quae betulam albam a lutea distinguunt. Colores foliorum
 * (sRGB) clarus et obscurus per tempus (ver, aestas, autumnus, hiems
 * - hiems non pingitur); magnitudo glebarum et pars lapsa per tempus */
nomen structura {
    f32 folia_clara[IV][III];
    f32 folia_obscura[IV][III];
    f32 folia_magnitudo[IV];
    f32 folia_lapsa[IV];
    f32 virgae[III];        /* color ramorum (sRGB) */
    f32 coma_tenuatio;      /* quantum rami sursum breviantur */
    f32 pes_dilatatio;      /* pes trunci latior */
    f32 gleba_lata;         /* glebae in latum extentae */
    b32 cortex_luteus;      /* cortex aeneus crispus, non albus */
} BetulaSpecies;

hic_manens constans BetulaSpecies SPECIES_ALBA = {
    { { 164.0f, 204.0f, 92.0f },  { 96.0f, 152.0f, 66.0f },
      { 232.0f, 190.0f, 56.0f },  { 190.0f, 150.0f, 70.0f } },
    { { 136.0f, 184.0f, 76.0f },  { 72.0f, 128.0f, 56.0f },
      { 208.0f, 152.0f, 42.0f },  { 160.0f, 120.0f, 60.0f } },
    { 0.72f, 1.0f, 0.9f, 0.0f },
    { 0.12f, 0.0f, 0.3f, 1.0f },
    { 62.0f, 50.0f, 44.0f },
    0.72f, 0.35f, 1.0f, FALSUM
};

/* lutea: aestate obscurius viridis, autumno flava clara et diutius
 * tenet; rami fusci; coma lata et rotunda; pes validus */
hic_manens constans BetulaSpecies SPECIES_LUTEA = {
    { { 176.0f, 206.0f, 96.0f },  { 88.0f, 142.0f, 60.0f },
      { 244.0f, 206.0f, 58.0f },  { 196.0f, 160.0f, 70.0f } },
    { { 148.0f, 186.0f, 80.0f },  { 64.0f, 116.0f, 50.0f },
      { 224.0f, 176.0f, 40.0f },  { 166.0f, 128.0f, 58.0f } },
    { 0.75f, 1.0f, 0.95f, 0.0f },
    { 0.10f, 0.0f, 0.22f, 1.0f },
    { 96.0f, 74.0f, 50.0f },
    0.50f, 0.55f, 1.18f, VERUM
};

nomen structura {
    StereometriaVector pes;
    StereometriaVector axis;      /* longitudo I */
    StereometriaVector latus_a;   /* curvatura: duo latera */
    StereometriaVector latus_b;
                   f32 altitudo;
                   f32 radius;
                   f32 curva_a;
                   f32 curva_b;
                   f32 dilatatio;  /* pes latior (species) */
} Truncus;

interior StereometriaVector
_trunci_punctum (
    constans Truncus* t,
                 f32  pars)
{
    f32 a = t->curva_a * (f32)sin((f64)(PI_NUMERUS * pars));
    f32 b = t->curva_b * (f32)sin((f64)(2.0f * PI_NUMERUS * pars));
    f32 h = t->altitudo * pars;

    redde stereometria_vector(
        t->pes.x + t->axis.x * h + t->latus_a.x * a + t->latus_b.x * b,
        t->pes.y + t->axis.y * h + t->latus_a.y * a + t->latus_b.y * b,
        t->pes.z + t->axis.z * h + t->latus_a.z * a
            + t->latus_b.z * b);
}

/* radius: ad apicem tenuatur; ad pedem paulum dilatatur */
interior f32
_trunci_radius (
    constans Truncus* t,
                 f32  pars)
{
    redde t->radius * (0.08f
        + 0.92f * (f32)pow((f64)(1.0f - pars), 0.85)
        + t->dilatatio * (f32)exp((f64)(-14.0f * pars)));
}

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior vacuum
_pixelum (
    Imago* imago,
      s32  x,
      s32  y,
      f32  rubrum,
      f32  viride,
      f32  caeruleum)
{
    i8* p;

    si (y < ZEPHYRUM || y >= (s32)imago->altitudo)
    {
        redde;
    }
    /* circum truncum involvitur */
    x  = ((x % (s32)imago->latitudo) + (s32)imago->latitudo)
        % (s32)imago->latitudo;
    p  = imago->pixela + ((memoriae_index)y * imago->latitudo
        + (memoriae_index)x) * IV;
    p[ZEPHYRUM]  = (i8)(rubrum + 0.5f);
    p[I]         = (i8)(viride + 0.5f);
    p[II]        = (i8)(caeruleum + 0.5f);
    p[III]       = (i8)255;
}

/* cortex: albus cum lenticellis transversis obscuris; ad pedem
 * (ordines imi) obscurus et asper. Ordo 0 = apex trunci */
interior b32
_corticem_pingere (
      Imago* imago,
        f32  maculae,
        i32  semen,
    Piscina* piscina)
{
    Sors sors;
     i32 numerus = (i32)(24.0f + 150.0f * maculae);
     s32 x;
     s32 y;
     i32 k;

    imago->latitudo = TEXTURA_LATITUDO;
    imago->altitudo = TEXTURA_ALTITUDO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_CORTICIS);
    per (y = ZEPHYRUM; y < (s32)TEXTURA_ALTITUDO; y++)
    {
        /* fasciae latae paulum variae */
        f32 fascia = _inter(&sors, -7.0f, 5.0f);

        per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
        {
            _pixelum(imago, x, y, 238.0f + fascia, 234.0f + fascia,
                224.0f + fascia);
        }
    }
    /* maculae: lineolae transversae */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s32 lx      = sors_inter(&sors, ZEPHYRUM,
            (s32)TEXTURA_LATITUDO - I);
        s32 ly      = sors_inter(&sors, ZEPHYRUM,
            (s32)TEXTURA_ALTITUDO - I);
        s32 longa   = sors_inter(&sors, III, XVIII);
        s32 crassa  = sors_inter(&sors, I, II);
        f32 umbra   = _inter(&sors, 0.0f, 30.0f);

        per (y = ZEPHYRUM; y < crassa; y++)
        {
            per (x = ZEPHYRUM; x < longa; x++)
            {
                _pixelum(imago, lx + x, ly + y, 58.0f + umbra,
                    52.0f + umbra, 48.0f + umbra);
            }
        }
    }
    /* pes: cortex obscurus et fissus sursum rarescit */
    per (y = (s32)TEXTURA_ALTITUDO * III / IV;
        y < (s32)TEXTURA_ALTITUDO; y++)
    {
        f32 pars = (f32)(y - (s32)TEXTURA_ALTITUDO * III / IV)
            / (f32)(TEXTURA_ALTITUDO / IV);

        per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
        {
            si (sors_f32(&sors) < pars * 1.15f)
            {
                f32 umbra = _inter(&sors, 0.0f, 26.0f);

                _pixelum(imago, x, y, 62.0f + umbra, 56.0f + umbra,
                    52.0f + umbra);
            }
        }
    }
    redde VERUM;
}

/* cortex BETULAE LUTEAE: aeneus flavescens, fasciis argenteis;
 * notae longae fuscae; CRISPI - lamellae tenues transversae
 * se revolventes: linea clara, umbra sub ea, apex erectus; ad pedem
 * (arbor vetus) laminae griseae. Ordo 0 = apex trunci */
interior b32
_corticem_luteum_pingere (
      Imago* imago,
        f32  crispi,
        i32  semen,
    Piscina* piscina)
{
    Sors sors;
     i32 notae    = (i32)(20.0f + 90.0f * crispi);
     i32 numerus  = (i32)(30.0f + 170.0f * crispi);
     s32 x;
     s32 y;
     i32 k;

    imago->latitudo = TEXTURA_LATITUDO;
    imago->altitudo = TEXTURA_ALTITUDO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_CORTICIS);
    per (y = ZEPHYRUM; y < (s32)TEXTURA_ALTITUDO; y++)
    {
        f32 fascia    = _inter(&sors, -10.0f, 8.0f);
        f32 argentum  = sors_f32(&sors);

        /* fascia quaeque inter aeneum et argenteum */
        argentum = argentum * argentum * 0.55f;
        per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
        {
            _pixelum(imago, x, y,
                198.0f + fascia + (206.0f - 198.0f) * argentum,
                170.0f + fascia + (200.0f - 170.0f) * argentum,
                108.0f + fascia + (176.0f - 108.0f) * argentum);
        }
    }
    per (k = ZEPHYRUM; k < notae; k++)
    {
        s32 lx     = sors_inter(&sors, ZEPHYRUM,
            (s32)TEXTURA_LATITUDO - I);
        s32 ly     = sors_inter(&sors, ZEPHYRUM,
            (s32)TEXTURA_ALTITUDO - I);
        s32 longa = sors_inter(&sors, VI, XXX);
        f32 umbra = _inter(&sors, 0.0f, 24.0f);

        per (x = ZEPHYRUM; x < longa; x++)
        {
            _pixelum(imago, lx + x, ly, 112.0f + umbra, 84.0f + umbra,
                52.0f + umbra);
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s32 lx     = sors_inter(&sors, ZEPHYRUM,
            (s32)TEXTURA_LATITUDO - I);
        s32 ly     = sors_inter(&sors, II,
            (s32)TEXTURA_ALTITUDO - III);
        s32 longa  = sors_inter(&sors, IV, XIV);
        f32 lux    = _inter(&sors, -8.0f, 12.0f);

        per (x = ZEPHYRUM; x < longa; x++)
        {
            _pixelum(imago, lx + x, ly, 236.0f + lux, 214.0f + lux,
                160.0f + lux);
            _pixelum(imago, lx + x, ly + I, 104.0f, 80.0f, 50.0f);
        }
        /* apex lamellae se erigit */
        _pixelum(imago, lx + longa, ly - I, 240.0f, 222.0f, 172.0f);
        _pixelum(imago, lx + longa, ly, 240.0f, 222.0f, 172.0f);
    }
    per (y = (s32)TEXTURA_ALTITUDO * IV / V;
        y < (s32)TEXTURA_ALTITUDO; y++)
    {
        f32 pars = (f32)(y - (s32)TEXTURA_ALTITUDO * IV / V)
            / (f32)(TEXTURA_ALTITUDO / V);

        per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
        {
            si (sors_f32(&sors) < pars * 1.1f)
            {
                f32 umbra = _inter(&sors, 0.0f, 26.0f);

                _pixelum(imago, x, y, 92.0f + umbra, 82.0f + umbra,
                    70.0f + umbra);
            }
        }
    }
    redde VERUM;
}

/* pars vectoris 'v' ad axem 'axis' perpendicularis, longitudine I;
 * si nulla, latus quodlibet */
interior StereometriaVector
_transversum (
    StereometriaVector v,
    StereometriaVector axis)
{
    f32 p = stereometria_productum(v, axis);

    StereometriaVector r = stereometria_subtrahere(v,
        stereometria_scalare(axis, p));

    si (stereometria_longitudo(r) < 1.0e-4f)
    {
        r = stereometria_crux(axis,
            stereometria_vector(1.0f, 0.0f, 0.0f));
        si (stereometria_longitudo(r) < 1.0e-4f)
        {
            r = stereometria_crux(axis,
                stereometria_vector(0.0f, 0.0f, 1.0f));
        }
    }
    redde stereometria_normalizare(r);
}

nomen structura {
    StatuaStructor* structor;
    constans BetulaSpecies* species;
               s32  cortex;
               s32  virgae;
               s32  folia_clara;
               s32  folia_obscura;
               f32  folia_magnitudo;   /* ex tempore; 0 = nulla */
               f32  folia_lapsa;       /* pars lapsa ex tempore */
              Sors  figura;
              Sors  lapsus;
               f32  furcae;            /* 0 .. 1 (parametrum) */
              Sors  furcatio;
              Sors  radices;
} Opus;

/* gleba foliorum: fortuita structurae SEMPER trahuntur (arbor eadem
 * omni tempore), gleba ipsa tempore pendet */
interior vacuum
_glebam_foliorum (
                  Opus* o,
    StereometriaVector  centrum,
                   f32  mensura,
                   f32  flexus)
{
    f32 m        = mensura * _inter(&o->figura, 0.75f, 1.2f);
    b32 clara    = sors_f32(&o->figura) < 0.5f;
    i32 semen    = (i32)sors_intra(&o->figura, 1000000);
    f32 casus_g  = sors_f32(&o->lapsus);

    m *= o->folia_magnitudo;
    si (m < 0.05f || casus_g < o->folia_lapsa)
    {
        redde;
    }
    centrum.y -= flexus * m * 0.35f;
    statua_structor_gleba(o->structor,
        clara ? o->folia_clara : o->folia_obscura, centrum,
        stereometria_vector(m * o->species->gleba_lata,
            m * (0.8f + 0.45f * flexus),
            m * o->species->gleba_lata),
        0.55f, semen);
}

interior vacuum
_ramum_struere (
                  Opus* o,
    StereometriaVector  origo,
    StereometriaVector  directio,
                   f32  longitudo,
                   f32  radius,
                   f32  flexus,
                   i32  glebae,
                   f32  folia,
                   i32  furcae)
{
    StereometriaVector puncta[RAMI_PARTES + I];
    StereometriaVector directiones[RAMI_PARTES];
                   f32 gradus = longitudo / (f32)RAMI_PARTES;
                   i32 k;

    puncta[ZEPHYRUM] = origo;
    per (k = ZEPHYRUM; k < RAMI_PARTES; k++)
    {
        f32 r0 = radius * (1.0f - 0.8f * (f32)k / (f32)RAMI_PARTES);
        f32 r1 = radius * (1.0f - 0.8f * (f32)(k + I)
            / (f32)RAMI_PARTES);

        directiones[k] = directio;
        puncta[k + I] = stereometria_addere(puncta[k],
            stereometria_scalare(directio, gradus));
        statua_structor_tubus(o->structor, o->virgae, puncta[k], r0,
            puncta[k + I], r1, RAMI_LATERA, 0.0f, 1.0f, FALSUM);
        /* gravitas: pars quaeque magis deorsum */
        directio.y  -= flexus * 0.55f;
        directio    = stereometria_normalizare(directio);
    }
    per (k = ZEPHYRUM; k < glebae; k++)
    {
        f32 pars    = 0.4f + 0.6f * ((f32)k + 0.6f) / (f32)glebae;
        f32 locus   = pars * (f32)RAMI_PARTES;
        i32 pars_i  = (i32)locus;

        si (pars_i >= RAMI_PARTES)
        {
            pars_i = RAMI_PARTES - I;
        }
        _glebam_foliorum(o, stereometria_miscere(puncta[pars_i],
            puncta[pars_i + I], locus - (f32)pars_i), folia,
            flexus);
    }
    /* FURCAE: rami secundi ex nodis interioribus, in latus et paulum
     * sursum; ipsi non furcantur */
    per (k = ZEPHYRUM; k < furcae; k++)
    {
        i32 nodus   = I + k % (RAMI_PARTES - I);
        f32 signum  = sors_f32(&o->furcatio) < 0.5f ? -1.0f : 1.0f;
        f32 pars    = _inter(&o->furcatio, 0.45f, 0.65f)
            * (1.0f - 0.2f * (f32)(k / (RAMI_PARTES - I)));
        f32 r       = radius * 0.55f;

        StereometriaVector d      = directiones[nodus];
        StereometriaVector latus  = _transversum(stereometria_crux(d,
            stereometria_vector(0.0f, 1.0f, 0.0f)), d);
        StereometriaVector novus  = stereometria_normalizare(
            stereometria_vector(
                d.x * 0.75f + latus.x * 0.6f * signum,
                d.y * 0.75f + latus.y * 0.6f * signum + 0.18f,
                d.z * 0.75f + latus.z * 0.6f * signum));

        si (r < 0.02f)
        {
            r = 0.02f;
        }
        _ramum_struere(o, puncta[nodus], novus, longitudo * pars, r,
            flexus, glebae > I ? glebae - I : I, folia * 0.9f,
            ZEPHYRUM);
    }
}

interior vacuum
_truncum_struere (
                 Opus* o,
     constans Truncus* t,
     constans     f32* valores,
                  f32  altitudo_tota)
{
    i32 rami     = (i32)(valores[PAR_RAMI] + 0.5f);
    i32 glebae   = (i32)(valores[PAR_FOLIA_DENSITAS] + 0.5f);
    f32 initium  = valores[PAR_COMA_INITIUM];
    f32 phasis   = _inter(&o->figura, 0.0f, 2.0f * PI_NUMERUS);
    i32 k;

    per (k = ZEPHYRUM; k < TRUNCI_PARTES; k++)
    {
        f32 p0 = (f32)k / (f32)TRUNCI_PARTES;
        f32 p1 = (f32)(k + I) / (f32)TRUNCI_PARTES;

        statua_structor_tubus(o->structor, o->cortex,
            _trunci_punctum(t, p0), _trunci_radius(t, p0),
            _trunci_punctum(t, p1), _trunci_radius(t, p1),
            TRUNCI_LATERA, 1.0f - p0, 1.0f - p1, k == TRUNCI_PARTES
                - I);
    }
    per (k = ZEPHYRUM; k < rami; k++)
    {
        f32 pars = initium + (0.96f - initium)
            * ((f32)k + _inter(&o->figura, 0.0f, 0.7f)) / (f32)rami;
        f32 gyrus = phasis + (f32)k * ANGULUS_AUREUS
            + _inter(&o->figura, -0.3f, 0.3f);
        f32 angulus = (valores[PAR_RAMI_ANGULUS]
            + _inter(&o->figura, -8.0f, 8.0f)) * PI_NUMERUS / 180.0f;
        f32 ascensus = (pars - initium) / (1.0f - initium);
        f32 longitudo = altitudo_tota * valores[PAR_RAMI_LONGITUDO]
            * (1.0f - o->species->coma_tenuatio
                * (f32)pow((f64)ascensus, 1.5))
            * _inter(&o->figura, 0.8f, 1.2f);
        f32 radius = _trunci_radius(t, pars) * 0.42f;

        StereometriaVector origo    = _trunci_punctum(t, pars);
        StereometriaVector tangens  = stereometria_normalizare(
            stereometria_subtrahere(_trunci_punctum(t, pars + 0.02f),
                origo));
        StereometriaVector foras    = _transversum(
            stereometria_vector((f32)cos((f64)gyrus), 0.0f,
                (f32)sin((f64)gyrus)), tangens);
        StereometriaVector directio = stereometria_addere(
            stereometria_scalare(tangens, (f32)cos((f64)angulus)),
            stereometria_scalare(foras, (f32)sin((f64)angulus)));

        si (radius < 0.03f)
        {
            radius = 0.03f;
        }
        _ramum_struere(o, origo, directio, longitudo, radius,
            valores[PAR_FLEXUS], glebae,
            valores[PAR_FOLIA_MAGNITUDO]
                * (0.55f + 0.45f * longitudo
                    / (altitudo_tota * 0.26f + 0.001f)) * 0.9f,
            sors_f32(&o->furcatio) < o->furcae ? I : ZEPHYRUM);
    }
    /* BRACCHIA: truncus in coma dividitur - unus aut duo rami magni
     * fere erecti, ipsi ter furcati */
    si (o->furcae > 0.3f)
    {
        i32 bracchia  = o->furcae > 0.75f ? II : I;
        f32 gyrus_b   = _inter(&o->furcatio, 0.0f, 2.0f * PI_NUMERUS);

        per (k = ZEPHYRUM; k < bracchia; k++)
        {
            f32 pars     = _inter(&o->furcatio, 0.42f, 0.58f);
            f32 gyrus    = gyrus_b + (f32)k * PI_NUMERUS
                + _inter(&o->furcatio, -0.5f, 0.5f);
            f32 angulus  = _inter(&o->furcatio, 26.0f, 38.0f)
                * PI_NUMERUS / 180.0f;
            f32 longitudo = altitudo_tota * (1.0f - pars)
                * _inter(&o->furcatio, 0.75f, 0.95f)
                * (0.6f + 0.4f * o->furcae);

            StereometriaVector origo    = _trunci_punctum(t, pars);
            StereometriaVector tangens  = stereometria_normalizare(
                stereometria_subtrahere(
                    _trunci_punctum(t, pars + 0.02f), origo));
            StereometriaVector foras    = _transversum(
                stereometria_vector((f32)cos((f64)gyrus), 0.0f,
                    (f32)sin((f64)gyrus)), tangens);
            StereometriaVector directio = stereometria_addere(
                stereometria_scalare(tangens,
                    (f32)cos((f64)angulus)),
                stereometria_scalare(foras, (f32)sin((f64)angulus)));

            _ramum_struere(o, origo, directio, longitudo,
                _trunci_radius(t, pars) * 0.8f,
                valores[PAR_FLEXUS] * 0.25f, glebae + I,
                valores[PAR_FOLIA_MAGNITUDO], III);
        }
    }
    /* apex: gleba una */
    _glebam_foliorum(o, _trunci_punctum(t, 1.0f),
        valores[PAR_FOLIA_MAGNITUDO] * 0.9f, valores[PAR_FLEXUS]);
}

/* RADICES GRALLATORIAE: arbor in trunco aut stipite nata, quo
 * putrefacto pes trunci 'altitudo' supra humum pendet, radicibus
 * arcuatis sustentus. Quattuor ad sex radices e pede trunci foras et
 * deorsum eunt, sub humum merguntur; conus sub trunco pedem claudit.
 * Cortex imus (vetus, obscurus) eas vestit */
interior vacuum
_radices_struere (
                Opus* o,
    constans Truncus* t,
                 f32  altitudo)
{
    i32 numerus  = IV + (i32)sors_intra(&o->radices, III);
    f32 gyrus    = _inter(&o->radices, 0.0f, 2.0f * PI_NUMERUS);
    f32 radius   = t->radius;
    i32 k;

    /* pes trunci deorsum in conum clauditur */
    statua_structor_tubus(o->structor, o->cortex, t->pes,
        _trunci_radius(t, 0.0f),
        stereometria_vector(t->pes.x, t->pes.y - altitudo * 0.4f,
            t->pes.z), 0.0f, TRUNCI_LATERA, 1.0f, 0.95f, FALSUM);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 a        = gyrus + (f32)k * 2.0f * PI_NUMERUS / (f32)numerus
            + _inter(&o->radices, -0.3f, 0.3f);
        f32 patens   = altitudo * _inter(&o->radices, 0.7f, 1.1f)
            + radius * 1.5f;
        f32 crassa   = radius * _inter(&o->radices, 0.55f, 0.78f);
        f32 obliqua  = _inter(&o->radices, -0.15f, 0.15f) * patens;

        StereometriaVector foras  = stereometria_vector(
            (f32)cos((f64)a), 0.0f, (f32)sin((f64)a));
        StereometriaVector latus  = stereometria_vector(-foras.z, 0.0f,
            foras.x);
        StereometriaVector puncta[IV];
                       f32 radii[IV];
                       f32 longe[IV];
                       f32 alte[IV];
                       i32 j;

        longe[ZEPHYRUM]  = radius * 0.5f;
        longe[I]         = radius + 0.42f * patens;
        longe[II]        = radius + 0.82f * patens;
        longe[III]       = radius + 1.05f * patens;
        alte[ZEPHYRUM]   = t->pes.y + 0.25f * altitudo + 0.12f;
        alte[I]          = t->pes.y - 0.16f * altitudo;
        alte[II]         = t->pes.y - 0.78f * altitudo;
        alte[III]        = -0.35f;
        radii[ZEPHYRUM]  = crassa;
        radii[I]         = crassa * 0.86f;
        radii[II]        = crassa * 0.70f;
        radii[III]       = crassa * 0.50f;
        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 l = (j == I || j == II) ? obliqua * (f32)j * 0.5f
                : 0.0f;

            puncta[j] = stereometria_vector(
                t->pes.x + foras.x * longe[j] + latus.x * l, alte[j],
                t->pes.z + foras.z * longe[j] + latus.z * l);
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            statua_structor_tubus(o->structor, o->cortex, puncta[j],
                radii[j], puncta[j + I], radii[j + I], RADICIS_LATERA,
                0.90f + 0.03f * (f32)j, 0.93f + 0.03f * (f32)j,
                FALSUM);
        }
    }
}

interior vacuum
_colorem_miscere (
    constans f32  colores[IV][III],
    constans f32* pondera,
             f32* exitus)
{
    i32 k;
    i32 c;

    per (c = ZEPHYRUM; c < III; c++)
    {
        exitus[c] = 0.0f;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            exitus[c] += colores[k][c] * pondera[k];
        }
    }
}

/* opus parare: structor, cortex, materiae, rivi fortuitorum.
 * @cortex: imago vocantis (materiae eam tenent). Redde: FALSUM si
 * memoria deficit */
interior b32
_opus_parare (
                       Opus* o,
                      Imago* cortex,
    constans GenitorPetitio* petitio,
     constans BetulaSpecies* species,
                    Piscina* piscina)
{
    constans f32* v = petitio->valores;
             f32  pondera[IV];
             f32  clarus[III];
             f32  obscurus[III];
             i32  k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->structor  = statua_structor_creare(piscina);
    o->species   = species;
    si (!o->structor)
    {
        redde FALSUM;
    }
    si (species->cortex_luteus
        ? !_corticem_luteum_pingere(cortex, v[PAR_MACULAE],
            petitio->semen, piscina)
        : !_corticem_pingere(cortex, v[PAR_MACULAE], petitio->semen,
            piscina))
    {
        redde FALSUM;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    _colorem_miscere(species->folia_clara, pondera, clarus);
    _colorem_miscere(species->folia_obscura, pondera, obscurus);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o->folia_magnitudo  += species->folia_magnitudo[k]
            * pondera[k];
        o->folia_lapsa      += species->folia_lapsa[k] * pondera[k];
    }
    o->cortex         = statua_structor_materia_texturae(o->structor,
        cortex);
    o->virgae         = statua_structor_materia(o->structor,
        species->virgae[ZEPHYRUM], species->virgae[I],
        species->virgae[II], FALSUM);
    o->folia_clara    = statua_structor_materia(o->structor,
        clarus[ZEPHYRUM], clarus[I], clarus[II], FALSUM);
    o->folia_obscura  = statua_structor_materia(o->structor,
        obscurus[ZEPHYRUM], obscurus[I], obscurus[II], FALSUM);
    /* VENTUS: arbor tota flectitur (omnes materiae pariter, ne
     * partes discedant); folia insuper tremunt */
    (vacuum)statua_structor_materiam_ventilare(o->structor, o->cortex,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o->structor, o->virgae,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o->structor,
        o->folia_clara, 1.0f, 1.0f);
    (vacuum)statua_structor_materiam_ventilare(o->structor,
        o->folia_obscura, 1.0f, 1.0f);
    sors_seminare(&o->figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    sors_seminare(&o->lapsus, (i64)petitio->semen, (i64)RIVUS_LAPSUS);
    sors_seminare(&o->furcatio, (i64)petitio->semen,
        (i64)RIVUS_FURCARUM);
    o->furcae = v[PAR_FURCAE];
    sors_seminare(&o->radices, (i64)petitio->semen,
        (i64)RIVUS_RADICUM);
    redde VERUM;
}

interior Statua*
_speciem_gignere (
    constans GenitorPetitio* petitio,
     constans BetulaSpecies* species,
                    Piscina* piscina)
{
    constans f32* v = petitio->valores;
            Opus  o;
           Imago  cortex;
             i32  trunci = (i32)(v[PAR_TRUNCI] + 0.5f);
             f32  gyrus;
             i32  k;

    si (!_opus_parare(&o, &cortex, petitio, species, piscina))
    {
        redde NIHIL;
    }

    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < trunci; k++)
    {
        Truncus t;
            f32 inclinatio = (v[PAR_INCLINATIO]
                + (trunci > I ? 9.0f : 0.0f)
                + _inter(&o.figura, -2.0f, 2.0f))
                * PI_NUMERUS / 180.0f;
            f32 a = gyrus + (f32)k * 2.0f * PI_NUMERUS
                / (f32)trunci + _inter(&o.figura, -0.25f, 0.25f);
            f32 minor = 1.0f - 0.14f * (f32)k;

        StereometriaVector foras = stereometria_vector(
            (f32)cos((f64)a), 0.0f, (f32)sin((f64)a));

        memset(&t, ZEPHYRUM, magnitudo(t));
        si (inclinatio < 0.0f)
        {
            inclinatio = 0.0f;
        }
        t.dilatatio  = species->pes_dilatatio;
        t.altitudo   = v[PAR_ALTITUDO] * minor;
        t.radius     = v[PAR_CRASSITUDO] * minor;
        t.pes       = trunci > I
            ? stereometria_scalare(foras, v[PAR_CRASSITUDO] * 0.9f)
            : stereometria_vector(0.0f, 0.0f, 0.0f);
        /* sub humum: clivus pedem non nudat; radicum_altitudo pedem tollunt */
        t.pes.y     = v[PAR_RADICUM_ALTITUDO]
            > 0.05f ? v[PAR_RADICUM_ALTITUDO] : -0.25f;
        t.axis      = stereometria_vector(
            foras.x * (f32)sin((f64)inclinatio),
            (f32)cos((f64)inclinatio),
            foras.z * (f32)sin((f64)inclinatio));
        t.latus_a   = _transversum(stereometria_vector(-foras.z,
            0.0f, foras.x), t.axis);
        t.latus_b   = stereometria_crux(t.axis, t.latus_a);
        t.curva_a   = v[PAR_CURVATURA] * t.altitudo * 0.07f
            * _inter(&o.figura, -1.0f, 1.0f);
        t.curva_b   = v[PAR_CURVATURA] * t.altitudo * 0.035f
            * _inter(&o.figura, -1.0f, 1.0f);
        _truncum_struere(&o, &t, v, t.altitudo);
        si (v[PAR_RADICUM_ALTITUDO] > 0.05f)
        {
            _radices_struere(&o, &t, v[PAR_RADICUM_ALTITUDO]);
        }
    }
    redde statua_structor_finire(o.structor);
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _speciem_gignere(petitio, &SPECIES_ALBA, piscina);
}

interior Statua*
_luteam_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _speciem_gignere(petitio, &SPECIES_LUTEA, piscina);
}


/* ================================================================
 * BETULA IN SAXO
 * ================================================================ */

/* saxum ut triangula (III anguli per triangulum), iam in loco */
nomen structura {
    constans StereometriaVector* anguli;
                            i32  numerus;   /* triangulorum */
} Rupes;

/* superficies saxi desuper: punctum summum supra (x, z) et normalis
 * eius (sursum versa). Redde: FALSUM si saxum ibi non est */
interior b32
_rupis_superficies (
        constans Rupes* r,
                   f32  x,
                   f32  z,
    StereometriaVector* locus,
    StereometriaVector* normalis)
{
    b32 inventum = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < r->numerus; k++)
    {
        StereometriaVector a = r->anguli[k * III];
        StereometriaVector b = r->anguli[k * III + I];
        StereometriaVector c = r->anguli[k * III + II];
        StereometriaVector n;
                       f32 divisor = (b.z - c.z) * (a.x - c.x)
                           + (c.x - b.x) * (a.z - c.z);
                       f32 u;
                       f32 w;
                       f32 y;

        si (divisor > -1.0e-9f && divisor < 1.0e-9f)
        {
            perge;
        }
        u = ((b.z - c.z) * (x - c.x) + (c.x - b.x) * (z - c.z))
            / divisor;
        w = ((c.z - a.z) * (x - c.x) + (a.x - c.x) * (z - c.z))
            / divisor;
        si (u < 0.0f || w < 0.0f || u + w > 1.0f)
        {
            perge;
        }
        y = u * a.y + w * b.y + (1.0f - u - w) * c.y;
        si (inventum && y <= locus->y)
        {
            perge;
        }
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(b, a),
            stereometria_subtrahere(c, a)));
        si (n.y < 0.0f)
        {
            n = stereometria_scalare(n, -1.0f);
        }
        *locus     = stereometria_vector(x, y, z);
        *normalis  = n;
        inventum   = VERUM;
    }
    redde inventum;
}

/* radix una super saxum: a pede trunci foras graditur, superficiem
 * sequitur (in saxum paulum pressa), ad marginem saxi descendit et
 * in humum mergitur */
interior vacuum
_radicem_super_saxum (
                  Opus* o,
                   s32  materia,
        constans Rupes* r,
    StereometriaVector  pes,
                   f32  pedis_radius,
                   f32  angulus,
                   f32  crassa)
{
    StereometriaVector puncta[RADICIS_PUNCTA];
                   f32 radii[RADICIS_PUNCTA];
    StereometriaVector locus;
    StereometriaVector normalis;
                   f32 x = pes.x + (f32)cos((f64)angulus)
                       * pedis_radius;
                   f32 z = pes.z + (f32)sin((f64)angulus)
                       * pedis_radius;
                   f32 prior_x  = x;
                   f32 prior_z  = z;
                   f32 prior_y  = pes.y;
                   f32 gradus   = RADICIS_GRADUS;
                   i32 numerus  = ZEPHYRUM;
                   i32 k;

    /* in trunco, supra pedem */
    puncta[numerus]  = stereometria_vector(
        pes.x + (f32)cos((f64)angulus) * pedis_radius * 0.4f,
        pes.y + 0.35f + crassa,
        pes.z + (f32)sin((f64)angulus) * pedis_radius * 0.4f);
    radii[numerus++] = crassa;
    per (k = ZEPHYRUM; numerus < RADICIS_PUNCTA - III; k++)
    {
        f32 tenuis = crassa * (1.0f - 0.03f * (f32)numerus);

        si (tenuis < crassa * 0.45f)
        {
            tenuis = crassa * 0.45f;
        }
        si (   _rupis_superficies(r, x, z, &locus, &normalis)
            && locus.y > 0.04f)
        {
            f32 lapsus_y = locus.y - prior_y;

            /* ad costam saxi altitudo cito mutatur: passus
             * dimidiatur, ne chorda per saxum eat */
            si (   numerus > I && gradus > 0.05f
                && (lapsus_y > 0.10f || lapsus_y < -0.10f))
            {
                gradus  *= 0.5f;
                x       = prior_x + (f32)cos((f64)angulus) * gradus;
                z       = prior_z + (f32)sin((f64)angulus) * gradus;
                perge;
            }
            puncta[numerus]  = stereometria_addere(locus,
                stereometria_scalare(normalis, tenuis * 0.4f));
            radii[numerus++]  = tenuis;
            prior_x           = x;
            prior_z           = z;
            prior_y           = locus.y;
            angulus  += _inter(&o->radices, -0.14f, 0.14f)
                * gradus / RADICIS_GRADUS;
            gradus   = gradus * 1.6f > RADICIS_GRADUS
                ? RADICIS_GRADUS : gradus * 1.6f;
            x += (f32)cos((f64)angulus) * gradus;
            z += (f32)sin((f64)angulus) * gradus;
            perge;
        }
        /* extra saxum: passus dimidiatur donec margo prope sit */
        si (gradus > 0.04f)
        {
            gradus  *= 0.5f;
            x       = prior_x + (f32)cos((f64)angulus) * gradus;
            z       = prior_z + (f32)sin((f64)angulus) * gradus;
            perge;
        }
        frange;
    }
    /* extra marginem: per latus saxi deorsum, deinde in humum */
    {
        f32 cosinus  = (f32)cos((f64)angulus);
        f32 sinus    = (f32)sin((f64)angulus);
        f32 tenuis   = radii[numerus - I] * 0.9f;

        si (prior_y > 0.35f)
        {
            puncta[numerus]  = stereometria_vector(
                x + cosinus * tenuis * 0.7f, prior_y * 0.4f,
                z + sinus * tenuis * 0.7f);
            radii[numerus++] = tenuis;
        }
        puncta[numerus]  = stereometria_vector(
            x + cosinus * (tenuis * 0.7f + 0.3f), -0.35f,
            z + sinus * (tenuis * 0.7f + 0.3f));
        radii[numerus++] = tenuis * 0.8f;
    }
    per (k = ZEPHYRUM; k + I < numerus; k++)
    {
        statua_structor_tubus(o->structor, materia, puncta[k],
            radii[k], puncta[k + I], radii[k + I], RADICIS_LATERA,
            0.90f + 0.004f * (f32)k, 0.904f + 0.004f * (f32)k,
            FALSUM);
    }
}

/* valor parametri saxi ex titulo (0 si ignotus) */
interior f32
_saxi_valor (
    constans GenitorPetitio* p,
         constans character* titulus)
{
    s32 k = genitor_parametrum_invenire(genitor_saxum(), titulus);

    redde k < ZEPHYRUM ? 0.0f : p->valores[k];
}

interior Statua*
_super_saxum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
              constans f32* v      = petitio->valores;
          constans Genitor* saxum  = genitor_saxum();
                      Opus  o;
                     Imago  cortex;
            GenitorPetitio  ps;
       GenitorSaxumCellula  c;
          GenitorSaxumRete  rete;
                     Rupes  rupes;
                   Truncus  t;
        StereometriaVector  intus;
        StereometriaVector  sedes;
        StereometriaVector  normalis;
        StereometriaVector  foras;
                       s32  radix_materia;
                       f32  imum;
                       f32  summum;
                       f32  motus;
                       f32  inclinatio;
                       f32  gyrus;
                       f32  pedis_radius;
                       f32  sedes_x;
                       f32  sedes_z;
                       i32  radices  = (i32)(v[PAR_RADICES] + 0.5f);
                       i32  semen    = petitio->semen;
                       i32  k;

    si (!_opus_parare(&o, &cortex, petitio, &SPECIES_LUTEA, piscina))
    {
        redde NIHIL;
    }
    /* radices: cortex idem sed VENTO NON MOTUS (saxum tenent) */
    radix_materia = statua_structor_materia_texturae(o.structor,
        &cortex);

    /* SAXUM: cellula una petrae, ordinaria genitoris saxi praeter
     * mensuram et rotunditatem */
    genitor_petitio_ordinaria(saxum, &ps);
    (vacuum)genitor_valorem_ponere(saxum, &ps,
        genitor_parametrum_invenire(saxum, "mensura"),
        v[PAR_SAXI_MENSURA]);
    (vacuum)genitor_valorem_ponere(saxum, &ps,
        genitor_parametrum_invenire(saxum, "rotunditas"),
        v[PAR_SAXI_ROTUNDITAS]);
    c.valores           = ps.valores;
    c.indices[ZEPHYRUM] = (s32)(fixus_dispersio(semen, I, RIVUS_SAXI)
        & 63u) - XXXII;
    c.indices[I]        = (s32)(fixus_dispersio(semen, II, RIVUS_SAXI)
        & 63u) - XXXII;
    c.indices[II]       = (s32)(fixus_dispersio(semen, III, RIVUS_SAXI)
        & 7u);
    c.mensura     = _saxi_valor(&ps, "mensura");
    c.rotunditas  = _saxi_valor(&ps, "rotunditas");
    c.obliquitas  = _saxi_valor(&ps, "obliquitas");
    c.facies      = (s32)(_saxi_valor(&ps, "facies") + 0.5f);
    c.fracturae   = ZEPHYRUM;
    c.fragmenta   = (s32)(_saxi_valor(&ps, "fragmenta") + 0.5f);
    c.tabula      = (s32)(_saxi_valor(&ps, "tabula") + 0.5f);
    c.tecta       = ZEPHYRUM;
    si (!genitor_saxum_cellulam(o.structor, piscina, &c, &rete))
    {
        redde NIHIL;
    }
    /* in loco: medium saxi supra originem, pars sexta sub humo */
    imum    = rete.anguli[ZEPHYRUM].y;
    summum  = imum;
    per (k = ZEPHYRUM; k < (i32)rete.numerus * III; k++)
    {
        f32 y = rete.anguli[k].y;

        imum    = y < imum ? y : imum;
        summum  = y > summum ? y : summum;
    }
    motus = -imum - 0.16f * (summum - imum);
    per (k = ZEPHYRUM; k < (i32)rete.numerus * III; k++)
    {
        rete.anguli[k].x -= rete.medium.x;
        rete.anguli[k].y += motus;
        rete.anguli[k].z -= rete.medium.z;
    }
    intus = stereometria_vector(0.0f, rete.medium.y + motus, 0.0f);
    per (k = ZEPHYRUM; k < (i32)rete.numerus; k++)
    {
        statua_structor_triangulum(o.structor, rete.materia,
            rete.anguli[k * III], rete.anguli[k * III + I],
            rete.anguli[k * III + II], intus,
            &rete.coordinatae[k * VI]);
    }
    rupes.anguli   = rete.anguli;
    rupes.numerus  = (i32)rete.numerus;

    /* SEDES: prope medium, in summo saxi */
    /* z ANTE x trahitur: ordo argumentorum in C liber est, et MSVC
     * et gcc hunc sequebantur */
    sedes_z  = _inter(&o.radices, -0.15f, 0.15f);
    sedes_x  = _inter(&o.radices, -0.15f, 0.15f);
    si (!_rupis_superficies(&rupes, sedes_x, sedes_z, &sedes, &normalis)
        && !_rupis_superficies(&rupes, 0.0f, 0.0f, &sedes, &normalis))
    {
        sedes = stereometria_vector(0.0f, summum + motus, 0.0f);
    }

    /* TRUNCUS unus, ut luteae */
    gyrus       = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    inclinatio  = (v[PAR_INCLINATIO] + _inter(&o.figura, -2.0f, 2.0f))
        * PI_NUMERUS / 180.0f;
    si (inclinatio < 0.0f)
    {
        inclinatio = 0.0f;
    }
    foras = stereometria_vector((f32)cos((f64)gyrus), 0.0f,
        (f32)sin((f64)gyrus));
    memset(&t, ZEPHYRUM, magnitudo(t));
    t.dilatatio  = SPECIES_LUTEA.pes_dilatatio;
    t.altitudo   = v[PAR_ALTITUDO];
    t.radius     = v[PAR_CRASSITUDO];
    t.pes        = sedes;
    t.pes.y      += v[PAR_RADICUM_ALTITUDO];
    t.axis       = stereometria_vector(
        foras.x * (f32)sin((f64)inclinatio),
        (f32)cos((f64)inclinatio),
        foras.z * (f32)sin((f64)inclinatio));
    t.latus_a    = _transversum(stereometria_vector(-foras.z, 0.0f,
        foras.x), t.axis);
    t.latus_b    = stereometria_crux(t.axis, t.latus_a);
    t.curva_a    = v[PAR_CURVATURA] * t.altitudo * 0.07f
        * _inter(&o.figura, -1.0f, 1.0f);
    t.curva_b    = v[PAR_CURVATURA] * t.altitudo * 0.035f
        * _inter(&o.figura, -1.0f, 1.0f);
    _truncum_struere(&o, &t, v, t.altitudo);
    pedis_radius = _trunci_radius(&t, 0.0f);
    /* pes deorsum in saxum clauditur */
    statua_structor_tubus(o.structor, o.cortex, t.pes, pedis_radius,
        stereometria_vector(t.pes.x,
            sedes.y - 0.3f, t.pes.z),
        pedis_radius * 0.35f, TRUNCI_LATERA, 1.0f, 0.95f, FALSUM);

    /* RADICES super saxum */
    gyrus = _inter(&o.radices, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < radices; k++)
    {
        f32 a = gyrus + (f32)k * 2.0f * PI_NUMERUS / (f32)radices
            + _inter(&o.radices, -0.25f, 0.25f);
        f32 crassa = t.radius * _inter(&o.radices, 0.45f, 0.72f);

        _radicem_super_saxum(&o, radix_materia, &rupes, t.pes,
            pedis_radius, a, crassa);
    }
    redde statua_structor_finire(o.structor);
}

constans Genitor*
genitor_betula_in_saxo (vacuum)
{
    hic_manens constans Genitor IN_SAXO = {
        "betula_in_saxo", "yellow birch on a granite boulder",
        PARAMETRA_SUPER_SAXUM, PARAMETRA_SUPER, _super_saxum_gignere,
        NIHIL, NIHIL, FALSUM
    };

    redde &IN_SAXO;
}

constans Genitor*
genitor_betula_lutea (vacuum)
{
    hic_manens constans Genitor LUTEA = {
        "betula_lutea", "yellow birch", PARAMETRA_LUTEAE, PARAMETRA,
        _luteam_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &LUTEA;
}

constans Genitor*
genitor_betula (vacuum)
{
    hic_manens constans Genitor BETULA = {
        "betula", "birch tree", PARAMETRA_BETULAE, PARAMETRA, _gignere,
        NIHIL, NIHIL, FALSUM
    };

    redde &BETULA;
}
