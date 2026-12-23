/* genitor_betula.c - betula: vide genitor_betula.h */
#include "genitor_betula.h"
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
    { "maculae", "bark marks", 0.0f, 1.0f, 0.5f, 0.05f }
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

/* colores foliorum (sRGB): clarus et obscurus per tempus (ver,
 * aestas, autumnus, hiems - hiems non pingitur) */
hic_manens constans f32 FOLIA_CLARA[IV][III] = {
    { 164.0f, 204.0f, 92.0f },  { 96.0f, 152.0f, 66.0f },
    { 232.0f, 190.0f, 56.0f },  { 190.0f, 150.0f, 70.0f }
};
hic_manens constans f32 FOLIA_OBSCURA[IV][III] = {
    { 136.0f, 184.0f, 76.0f },  { 72.0f, 128.0f, 56.0f },
    { 208.0f, 152.0f, 42.0f },  { 160.0f, 120.0f, 60.0f }
};
/* magnitudo glebarum et pars lapsa per tempus */
hic_manens constans f32 FOLIA_MAGNITUDO[IV] = {
    0.72f, 1.0f, 0.9f, 0.0f
};
hic_manens constans f32 FOLIA_LAPSA[IV] = {
    0.12f, 0.0f, 0.3f, 1.0f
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
        + 0.35f * (f32)exp((f64)(-14.0f * pars)));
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
               s32  cortex;
               s32  virgae;
               s32  folia_clara;
               s32  folia_obscura;
               f32  folia_magnitudo;   /* ex tempore; 0 = nulla */
               f32  folia_lapsa;       /* pars lapsa ex tempore */
              Sors  figura;
              Sors  lapsus;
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
        stereometria_vector(m, m * (0.8f + 0.45f * flexus), m),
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
                   f32  folia)
{
    StereometriaVector puncta[RAMI_PARTES + I];
                   f32 gradus = longitudo / (f32)RAMI_PARTES;
                   i32 k;

    puncta[ZEPHYRUM] = origo;
    per (k = ZEPHYRUM; k < RAMI_PARTES; k++)
    {
        f32 r0 = radius * (1.0f - 0.8f * (f32)k / (f32)RAMI_PARTES);
        f32 r1 = radius * (1.0f - 0.8f * (f32)(k + I)
            / (f32)RAMI_PARTES);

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
            * (1.0f - 0.72f * (f32)pow((f64)ascensus, 1.5))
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
                    / (altitudo_tota * 0.26f + 0.001f)) * 0.9f);
    }
    /* apex: gleba una */
    _glebam_foliorum(o, _trunci_punctum(t, 1.0f),
        valores[PAR_FOLIA_MAGNITUDO] * 0.9f, valores[PAR_FLEXUS]);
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

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    constans f32* v = petitio->valores;
            Opus  o;
           Imago  cortex;
             f32  pondera[IV];
             f32  clarus[III];
             f32  obscurus[III];
             i32  trunci = (i32)(v[PAR_TRUNCI] + 0.5f);
             f32  gyrus;
             i32  k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.structor = statua_structor_creare(piscina);
    si (   !o.structor
        || !_corticem_pingere(&cortex, v[PAR_MACULAE],
            petitio->semen, piscina))
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    _colorem_miscere(FOLIA_CLARA, pondera, clarus);
    _colorem_miscere(FOLIA_OBSCURA, pondera, obscurus);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o.folia_magnitudo  += FOLIA_MAGNITUDO[k] * pondera[k];
        o.folia_lapsa      += FOLIA_LAPSA[k] * pondera[k];
    }
    o.cortex         = statua_structor_materia_texturae(o.structor,
        &cortex);
    o.virgae         = statua_structor_materia(o.structor, 62.0f, 50.0f,
        44.0f, FALSUM);
    o.folia_clara    = statua_structor_materia(o.structor,
        clarus[ZEPHYRUM], clarus[I], clarus[II], FALSUM);
    o.folia_obscura  = statua_structor_materia(o.structor,
        obscurus[ZEPHYRUM], obscurus[I], obscurus[II], FALSUM);
    /* VENTUS: arbor tota flectitur (omnes materiae pariter, ne
     * partes discedant); folia insuper tremunt */
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.cortex,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.virgae,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor,
        o.folia_clara, 1.0f, 1.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor,
        o.folia_obscura, 1.0f, 1.0f);
    sors_seminare(&o.figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    sors_seminare(&o.lapsus, (i64)petitio->semen, (i64)RIVUS_LAPSUS);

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
        t.altitudo  = v[PAR_ALTITUDO] * minor;
        t.radius    = v[PAR_CRASSITUDO] * minor;
        t.pes       = trunci > I
            ? stereometria_scalare(foras, v[PAR_CRASSITUDO] * 0.9f)
            : stereometria_vector(0.0f, 0.0f, 0.0f);
        t.pes.y     = -0.25f;    /* sub humum: clivus pedem non nudat */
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
    }
    redde statua_structor_finire(o.structor);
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
