/* genitor_filix.c - filices silvae: vide genitor_filix.h */
#include "genitor_filix.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* parametra utriusque generis eodem ordine */
enumeratio {
    PAR_ALTITUDO = 0,
    PAR_FRONDES,
    PAR_PINNAE,
    PAR_LATITUDO,
    PAR_ARCUS,
    PAR_PATENTIA,
    PARAMETRA
};

hic_manens constans GenitorParametrum
PARAMETRA_ATHYRII[PARAMETRA] = {
    { "altitudo", "frond length scale", 0.4f, 1.6f, 1.0f, 0.05f },
    { "frondes", "fronds", 3.0f, 18.0f, 9.0f, 1.0f },
    { "pinnae", "leaflet pairs per frond", 5.0f, 20.0f, 13.0f, 1.0f },
    { "latitudo", "frond width scale", 0.5f, 1.8f, 1.0f, 0.05f },
    { "arcus", "arch (stiff 0 .. drooping 1)", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "patentia", "spread (upright 0 .. flat 1)", 0.0f, 1.0f, 0.35f,
        0.05f }
};

hic_manens constans GenitorParametrum
PARAMETRA_POLYSTICHI[PARAMETRA] = {
    { "altitudo", "frond length scale", 0.4f, 1.6f, 1.0f, 0.05f },
    { "frondes", "fronds", 3.0f, 18.0f, 11.0f, 1.0f },
    { "pinnae", "leaflet pairs per frond", 5.0f, 20.0f, 14.0f, 1.0f },
    { "latitudo", "frond width scale", 0.5f, 1.8f, 1.0f, 0.05f },
    { "arcus", "arch (stiff 0 .. drooping 1)", 0.0f, 1.0f, 0.45f,
        0.05f },
    { "patentia", "spread (upright 0 .. flat 1)", 0.0f, 1.0f, 0.5f,
        0.05f }
};

/* lingua indivisa: 'pinnae' hic partes laminae sunt */
hic_manens constans GenitorParametrum
PARAMETRA_PHYLLITIDIS[PARAMETRA] = {
    { "altitudo", "frond length scale", 0.4f, 1.6f, 1.0f, 0.05f },
    { "frondes", "fronds", 3.0f, 18.0f, 10.0f, 1.0f },
    { "pinnae", "segments per frond", 5.0f, 20.0f, 7.0f, 1.0f },
    { "latitudo", "frond width scale", 0.5f, 1.8f, 1.0f, 0.05f },
    { "arcus", "arch (stiff 0 .. drooping 1)", 0.0f, 1.0f, 0.45f,
        0.05f },
    { "patentia", "spread (upright 0 .. flat 1)", 0.0f, 1.0f, 0.15f,
        0.05f }
};

#define GRADUS_IN_RADIOS   0.01745329252f
#define GYRUS_AUREUS       2.39996f
#define RIVUS_STRUCTURAE   CIII

nomen structura {
    f32 longitudo;         /* frondis mediae */
    f32 latitudo;          /* pinnae longissimae, pars longitudinis */
    f32 petiolus;          /* pars frondis ima sine pinnis */
    f32 forma;             /* ubi latissima sit: 1 media, minor infra */
    f32 plenitudo;         /* latitudo pinnae, pars intervalli */
    f32 hieme_iacet;       /* 0 .. 1: quantum frondes hieme cadant */
    b32 indivisa;          /* lamina una, sine pinnis */
    f32 clara[IV][III];    /* ver, aestas, autumnus, hiems */
    f32 obscura[IV][III];
    f32 caulis[IV][III];
} Species;

hic_manens constans Species ATHYRIUM = {
    1.10f, 0.23f, 0.16f, 0.80f, 0.92f, 1.0f, FALSUM,
    { { 150.0f, 196.0f, 84.0f },  { 110.0f, 164.0f, 70.0f },
      { 206.0f, 176.0f, 80.0f },  { 142.0f, 104.0f, 66.0f } },
    { { 118.0f, 170.0f, 68.0f },  { 90.0f, 146.0f, 60.0f },
      { 190.0f, 154.0f, 70.0f },  { 112.0f, 80.0f, 52.0f } },
    { { 150.0f, 168.0f, 92.0f },  { 112.0f, 128.0f, 66.0f },
      { 150.0f, 112.0f, 62.0f },  { 104.0f, 76.0f, 52.0f } }
};

hic_manens constans Species POLYSTICHUM = {
    0.80f, 0.15f, 0.14f, 0.72f, 0.80f, 0.6f, FALSUM,
    { { 92.0f, 142.0f, 66.0f },   { 62.0f, 112.0f, 58.0f },
      { 58.0f, 102.0f, 56.0f },   { 60.0f, 96.0f, 60.0f } },
    { { 66.0f, 114.0f, 54.0f },   { 50.0f, 96.0f, 50.0f },
      { 48.0f, 90.0f, 50.0f },    { 42.0f, 72.0f, 48.0f } },
    { { 116.0f, 112.0f, 70.0f },  { 92.0f, 90.0f, 56.0f },
      { 92.0f, 82.0f, 54.0f },    { 88.0f, 78.0f, 56.0f } }
};

/* semper viridis, nitida, clare viridis */
hic_manens constans Species PHYLLITIS = {
    0.62f, 0.10f, 0.12f, 0.0f, 0.0f, 0.15f, VERUM,
    { { 140.0f, 190.0f, 74.0f },  { 96.0f, 158.0f, 62.0f },
      { 88.0f, 144.0f, 60.0f },   { 82.0f, 128.0f, 60.0f } },
    { { 108.0f, 164.0f, 60.0f },  { 72.0f, 132.0f, 54.0f },
      { 66.0f, 120.0f, 52.0f },   { 62.0f, 106.0f, 52.0f } },
    { { 128.0f, 116.0f, 66.0f },  { 104.0f, 92.0f, 54.0f },
      { 96.0f, 82.0f, 50.0f },    { 88.0f, 76.0f, 50.0f } }
};

nomen structura {
     StatuaStructor* structor;
    constans Species* species;
               Sors  figura;
                s32  clara;
                s32  obscura;
                s32  caulis;
} Opus;

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior s32
_materiam_temporis (
    StatuaStructor* structor,
      constans f32  colores[IV][III],
      constans f32* pondera)
{
    f32 color[III];
    s32 materia;
    i32 c;
    i32 k;

    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = 0.0f;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            color[c] += colores[k][c] * pondera[k];
        }
    }
    materia = statua_structor_materia(structor, color[ZEPHYRUM],
        color[I], color[II], VERUM);
    (vacuum)statua_structor_materiam_ventilare(structor, materia,
        0.5f, 0.3f);
    redde materia;
}

/* a + d * t */
interior StereometriaVector
_ultra (
    StereometriaVector a,
    StereometriaVector d,
                   f32 t)
{
    redde stereometria_addere(a, stereometria_scalare(d, t));
}

/* pinna: lamina lanceolata, a costa oblique ad apicem frondis exit,
 * paulum surgit, deinde cadit */
interior vacuum
_pinnam_struere (
                 Opus* o,
                  s32  materia,
   StereometriaVector  origo,
   StereometriaVector  costa,       /* unitas, ad apicem frondis */
   StereometriaVector  latus,       /* unitas, a costa foras */
                  f32  obliqua,     /* sinus anguli ad apicem */
                  f32  longitudo,
                  f32  latitudo)
{
    StereometriaVector d = stereometria_addere(
        stereometria_scalare(latus,
            (f32)sqrt((f64)(1.0f - obliqua * obliqua))),
        stereometria_scalare(costa, obliqua));
    StereometriaVector medium;
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector apex;
    StereometriaVector infra;

    medium    = _ultra(origo, d, longitudo * 0.36f);
    medium.y += longitudo * 0.07f;
    a         = _ultra(medium, costa, latitudo * 0.5f);
    b         = _ultra(medium, costa, latitudo * -0.5f);
    apex      = _ultra(origo, d, longitudo);
    apex.y   -= longitudo * 0.10f;
    infra     = medium;
    infra.y  -= 1.0f;
    statua_structor_triangulum(o->structor, materia, origo, a, b,
        infra, NIHIL);
    statua_structor_triangulum(o->structor, materia, a, apex, b,
        infra, NIHIL);
}

interior vacuum
_frondem_struere (
    Opus* o,
     f32  versus,
     f32  elevatio,
     f32  lapsus,
     f32  longitudo,
     f32  latitudo,
     i32  pinnae)
{
    StereometriaVector transversum = stereometria_vector(
        -(f32)sin((f64)versus), 0.0f, (f32)cos((f64)versus));
    StereometriaVector contrarium  = stereometria_scalare(transversum,
        -1.0f);
    StereometriaVector punctum     = stereometria_vector(
        0.04f * (f32)cos((f64)versus), -0.03f,
        0.04f * (f32)sin((f64)versus));
                   f32 petiolus    = o->species->petiolus;
                   f32 gradus      = (1.0f - petiolus) / (f32)pinnae;
                   f32 prior       = 0.0f;
    StereometriaVector nodus       = punctum;
                   i32 k;

    per (k = ZEPHYRUM; k <= pinnae; k++)
    {
        f32 t     = petiolus + gradus * (f32)k;
        f32 e     = elevatio - lapsus * (prior + t) * 0.5f;
        f32 planum  = (f32)cos((f64)e);
        f32 pars  = (f32)k / (f32)pinnae;
        f32 forma;
        f32 longa;

        StereometriaVector costa = stereometria_vector(
            planum * (f32)cos((f64)versus), (f32)sin((f64)e),
            planum * (f32)sin((f64)versus));

        punctum  = _ultra(punctum, costa, (t - prior) * longitudo);
        prior    = t;
        /* costa: tubus per tertiam quamque pinnam */
        si (k % III == ZEPHYRUM || k == pinnae)
        {
            f32 imus = 0.011f * (1.0f - 0.8f * pars);

            statua_structor_tubus(o->structor, o->caulis, nodus,
                imus + 0.002f, punctum, k == pinnae ? 0.0f : imus,
                III, 0.0f, 1.0f, FALSUM);
            nodus = punctum;
        }
        si (k == pinnae)
        {
            frange;
        }
        /* longitudo pinnarum: ab ima crescit, ad apicem cadit */
        forma = (f32)sin((f64)(3.14159265f
            * (f32)pow((f64)(0.16f + 0.84f * pars),
                (f64)o->species->forma)));
        longa = longitudo * latitudo * (0.10f + 0.90f * forma);
        {
            f32 obliqua  = 0.12f + 0.55f * pars * pars;
            f32 lata     = gradus * longitudo * o->species->plenitudo;

            _pinnam_struere(o, o->clara, punctum, costa, transversum,
                obliqua, longa * _inter(&o->figura, 0.88f, 1.08f),
                lata);
            _pinnam_struere(o, o->obscura, punctum, costa, contrarium,
                obliqua, longa * _inter(&o->figura, 0.88f, 1.08f),
                lata);
        }
    }
}

/* lingua: lamina una, basi cordata, marginibus undosis; pars dextra
 * et sinistra paulum surgunt (costa imum sulci est) */
interior vacuum
_linguam_struere (
    Opus* o,
     f32  versus,
     f32  elevatio,
     f32  lapsus,
     f32  longitudo,
     f32  latitudo,
     i32  partes)
{
    StereometriaVector transversum = stereometria_vector(
        -(f32)sin((f64)versus), 0.0f, (f32)cos((f64)versus));
    StereometriaVector radix = stereometria_vector(
        0.03f * (f32)cos((f64)versus), -0.03f,
        0.03f * (f32)sin((f64)versus));
    StereometriaVector punctum  = radix;
    StereometriaVector dextra   = radix;
    StereometriaVector sinistra = radix;
                   f32 petiolus = o->species->petiolus;
                   i32 k;

    per (k = ZEPHYRUM; k <= partes; k++)
    {
        f32 pars   = (f32)k / (f32)partes;
        f32 t      = petiolus + (1.0f - petiolus) * pars;
        f32 e      = elevatio - lapsus * t;
        f32 gradus = longitudo * (k == ZEPHYRUM ? petiolus
            : (1.0f - petiolus) / (f32)partes);
        f32 lata   = k == partes ? 0.0f : 0.5f * longitudo * latitudo
            * (k == ZEPHYRUM ? 0.85f : 1.0f - 0.55f * pars * pars
                * pars)
            * _inter(&o->figura, 0.90f, 1.10f);
        f32 unda   = (k & I ? 0.012f : -0.006f)
            * _inter(&o->figura, 0.6f, 1.4f);
        StereometriaVector novum;
        StereometriaVector d;
        StereometriaVector s;
        StereometriaVector infra;

        novum     = _ultra(punctum, stereometria_vector(
            (f32)cos((f64)e) * (f32)cos((f64)versus),
            (f32)sin((f64)e),
            (f32)cos((f64)e) * (f32)sin((f64)versus)), gradus);
        d         = _ultra(novum, transversum, lata);
        s         = _ultra(novum, transversum, -lata);
        d.y      += lata * 0.35f + (k == partes ? 0.0f : unda);
        s.y      += lata * 0.35f - (k == partes ? 0.0f : unda);
        infra     = novum;
        infra.y  -= 1.0f;
        si (k == ZEPHYRUM)
        {
            statua_structor_tubus(o->structor, o->caulis, punctum,
                0.012f, novum, 0.009f, III, 0.0f, 1.0f, FALSUM);
        }
        alioquin
        {
            statua_structor_triangulum(o->structor, o->clara,
                punctum, dextra, d, infra, NIHIL);
            statua_structor_triangulum(o->structor, o->clara,
                punctum, d, novum, infra, NIHIL);
            statua_structor_triangulum(o->structor, o->obscura,
                punctum, novum, s, infra, NIHIL);
            statua_structor_triangulum(o->structor, o->obscura,
                punctum, s, sinistra, infra, NIHIL);
        }
        punctum   = novum;
        dextra    = d;
        sinistra  = s;
    }
}

interior Statua*
_filicem_gignere (
           constans Species* species,
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    constans f32* v = petitio->valores;
            Opus  o;
             f32  pondera[IV];
             f32  iacet;
             f32  vernum;
             i32  frondes  = (i32)(v[PAR_FRONDES] + 0.5f);
             i32  pinnae   = (i32)(v[PAR_PINNAE] + 0.5f);
             i32  k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.species   = species;
    o.structor  = statua_structor_creare(piscina);
    si (!o.structor)
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    /* vere breviores et rectiores; hieme humi iacent */
    vernum     = pondera[ZEPHYRUM];
    iacet      = pondera[III] * species->hieme_iacet;
    o.clara    = _materiam_temporis(o.structor, species->clara,
        pondera);
    o.obscura  = _materiam_temporis(o.structor, species->obscura,
        pondera);
    o.caulis   = _materiam_temporis(o.structor, species->caulis,
        pondera);
    sors_seminare(&o.figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);

    per (k = ZEPHYRUM; k < frondes; k++)
    {
        /* interiores rectae et breves, exteriores patentes */
        f32 pars    = ((f32)k + 0.5f) / (f32)frondes;
        f32 versus  = (f32)k * GYRUS_AUREUS
            + _inter(&o.figura, -0.3f, 0.3f);
        f32 elevatio = 84.0f - (18.0f + 62.0f * v[PAR_PATENTIA])
            * (0.35f + 0.65f * pars)
            * _inter(&o.figura, 0.8f, 1.2f);
        f32 lapsus  = 125.0f * v[PAR_ARCUS]
            * _inter(&o.figura, 0.75f, 1.2f);
        f32 longa   = species->longitudo * v[PAR_ALTITUDO]
            * (0.72f + 0.28f * pars) * _inter(&o.figura, 0.8f, 1.1f);

        elevatio  += (88.0f - elevatio) * 0.35f * vernum;
        longa     *= 1.0f - 0.25f * vernum;
        elevatio  += (12.0f - elevatio) * iacet;
        lapsus    += (22.0f - lapsus) * iacet;
        si (species->indivisa)
        {
            _linguam_struere(&o, versus, elevatio * GRADUS_IN_RADIOS,
                lapsus * GRADUS_IN_RADIOS, longa,
                1.5f * species->latitudo * v[PAR_LATITUDO], pinnae);
            perge;
        }
        _frondem_struere(&o, versus, elevatio * GRADUS_IN_RADIOS,
            lapsus * GRADUS_IN_RADIOS, longa,
            species->latitudo * v[PAR_LATITUDO], pinnae);
    }
    redde statua_structor_finire(o.structor);
}

interior Statua*
_athyrium_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _filicem_gignere(&ATHYRIUM, petitio, piscina);
}

interior Statua*
_polystichum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _filicem_gignere(&POLYSTICHUM, petitio, piscina);
}

interior Statua*
_phyllitidem_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _filicem_gignere(&PHYLLITIS, petitio, piscina);
}

constans Genitor*
genitor_athyrium (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "athyrium", "lady fern", PARAMETRA_ATHYRII, PARAMETRA,
        _athyrium_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_polystichum (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "polystichum", "Christmas fern (evergreen)",
        PARAMETRA_POLYSTICHI, PARAMETRA, _polystichum_gignere, NIHIL,
        NIHIL, FALSUM
    };

    redde &GENITOR;
}
constans Genitor*
genitor_phyllitis (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "phyllitis", "hart's-tongue fern (evergreen)",
        PARAMETRA_PHYLLITIDIS, PARAMETRA, _phyllitidem_gignere,
        NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

