/* genitor_conifera.c - picea rubens et pinus strobus: vide
 * genitor_conifera.h */
#include "genitor_conifera.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* parametra omnium generum eodem ordine; PAR_HABITUS piceae
 * declinatio ramorum est, pino inaequalitas comae, abieti ventus */
enumeratio {
    PAR_AETAS = 0,
    PAR_APERTURA,
    PAR_ALTITUDO,
    PAR_CRASSITUDO,
    PAR_COMA_LATITUDO,
    PAR_ORDINES,
    PAR_RAMI,
    PAR_HABITUS,
    PAR_FOLIA_DENSITAS,
    PAR_CORTEX,
    PARAMETRA
};

hic_manens constans GenitorParametrum PARAMETRA_PICEAE[PARAMETRA] = {
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f },
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f },
    { "crassitudo", "trunk scale", 0.7f, 1.5f, 1.0f, 0.05f },
    { "coma_latitudo", "crown width scale", 0.6f, 1.5f, 1.0f, 0.05f },
    { "ordines", "whorl density", 0.6f, 1.6f, 1.0f, 0.05f },
    { "rami", "boughs per whorl", 3.0f, 8.0f, 5.0f, 1.0f },
    { "declinatio", "bough droop", 0.0f, 1.0f, 0.6f, 0.05f },
    { "folia_densitas", "bough fullness", 0.6f, 1.5f, 1.0f, 0.05f },
    { "squamae", "bark scales", 0.0f, 1.0f, 0.8f, 0.05f }
};

hic_manens constans GenitorParametrum PARAMETRA_PINUS[PARAMETRA] = {
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f },
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f },
    { "crassitudo", "trunk scale", 0.7f, 1.5f, 1.0f, 0.05f },
    { "coma_latitudo", "crown width scale", 0.6f, 1.5f, 1.0f, 0.05f },
    { "ordines", "whorl density", 0.6f, 1.6f, 1.0f, 0.05f },
    { "rami", "branches per whorl", 3.0f, 7.0f, 5.0f, 1.0f },
    { "inaequalitas", "crown irregularity", 0.0f, 1.0f, 0.6f, 0.05f },
    { "folia_densitas", "needle clump density", 0.6f, 1.5f, 1.0f,
        0.05f },
    { "iuga", "bark ridges", 0.0f, 1.0f, 0.8f, 0.05f }
};

hic_manens constans GenitorParametrum PARAMETRA_ABIETIS[PARAMETRA] = {
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f },
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, 0.5f,
        0.05f },
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f },
    { "crassitudo", "trunk scale", 0.7f, 1.5f, 1.0f, 0.05f },
    { "coma_latitudo", "crown width scale", 0.6f, 1.5f, 1.0f, 0.05f },
    { "ordines", "whorl density", 0.6f, 1.6f, 1.0f, 0.05f },
    { "rami", "boughs per whorl", 4.0f, 8.0f, 5.0f, 1.0f },
    { "ventus", "wind exposure (forest 0 .. tree line 1)", 0.0f, 1.0f,
        0.0f, 0.05f },
    { "folia_densitas", "bough fullness", 0.6f, 1.5f, 1.0f, 0.05f },
    { "vesiculae", "bark blisters", 0.0f, 1.0f, 0.7f, 0.05f }
};

#define TRUNCI_PARTES     X
#define TRUNCI_LATERA     VII
#define RAMI_PARTES       III
#define RAMI_LATERA       IV
#define ORDINES_PICEAE    XXVIII
#define ORDINES_PINUS     XVI
#define ORDINES_ABIETIS   XXXII
/* altitudo sub qua nix hiemalis ramos abietis a vento tegit */
#define ABIETIS_TUTUM     0.9f
#define TEXTURA_LATITUDO  LXIV
#define TEXTURA_ALTITUDO  CCLVI
#define TEXTURA_UNITATES  6.0f    /* textura semel per tot unitates */
#define PI_NUMERUS        3.14159265f
#define GRADUS_IN_RADIOS  (PI_NUMERUS / 180.0f)

/* rivi fortuitorum */
#define RIVUS_STRUCTURAE  I
#define RIVUS_CORTICIS    II

/* colores acuum (sRGB) per tempus anni: ver, aestas, autumnus,
 * hiems; exteriores (soli expositae) et interiores */
hic_manens constans f32 PICEAE_EXTERIORA[IV][III] = {
    { 104.0f, 150.0f, 70.0f },  { 64.0f, 104.0f, 58.0f },
    { 62.0f, 98.0f, 54.0f },    { 52.0f, 86.0f, 52.0f }
};
hic_manens constans f32 PICEAE_INTERIORA[IV][III] = {
    { 60.0f, 98.0f, 52.0f },    { 42.0f, 76.0f, 46.0f },
    { 42.0f, 74.0f, 44.0f },    { 36.0f, 64.0f, 42.0f }
};
hic_manens constans f32 PINUS_EXTERIORA[IV][III] = {
    { 112.0f, 160.0f, 112.0f }, { 84.0f, 134.0f, 104.0f },
    { 96.0f, 132.0f, 92.0f },   { 70.0f, 112.0f, 92.0f }
};
hic_manens constans f32 PINUS_INTERIORA[IV][III] = {
    { 66.0f, 110.0f, 84.0f },   { 54.0f, 96.0f, 78.0f },
    { 72.0f, 100.0f, 68.0f },   { 46.0f, 82.0f, 70.0f }
};

/* abies: obscura, paulum caerulea */
hic_manens constans f32 ABIETIS_EXTERIORA[IV][III] = {
    { 96.0f, 150.0f, 84.0f },   { 52.0f, 98.0f, 64.0f },
    { 50.0f, 94.0f, 62.0f },    { 42.0f, 82.0f, 60.0f }
};
hic_manens constans f32 ABIETIS_INTERIORA[IV][III] = {
    { 54.0f, 96.0f, 60.0f },    { 34.0f, 70.0f, 50.0f },
    { 34.0f, 68.0f, 48.0f },    { 30.0f, 60.0f, 46.0f }
};

/* cortex: fundus, facies laminae, sulcus, ora clara; mensurae
 * laminarum in pixelis */
nomen structura {
    f32 fundus[III];
    f32 facies[III];
    f32 sulcus[III];
    f32 ora[III];
    s32 lata_minima;
    s32 lata_maxima;
    s32 longa_minima;
    s32 longa_maxima;
} Cortex;

hic_manens constans Cortex CORTEX_PICEAE = {
    { 110.0f, 90.0f, 78.0f },   { 118.0f, 94.0f, 80.0f },
    { 62.0f, 48.0f, 42.0f },    { 140.0f, 116.0f, 102.0f },
    IV, VII, VI, XIV
};
hic_manens constans Cortex CORTEX_PINUS = {
    { 128.0f, 130.0f, 118.0f }, { 116.0f, 104.0f, 94.0f },
    { 62.0f, 54.0f, 50.0f },    { 134.0f, 122.0f, 112.0f },
    VII, XII, XL, CX
};

/* abies: levis et cinereus, vesiculis resinae parvis */
hic_manens constans Cortex CORTEX_ABIETIS = {
    { 134.0f, 134.0f, 126.0f }, { 126.0f, 126.0f, 118.0f },
    { 72.0f, 70.0f, 64.0f },    { 154.0f, 154.0f, 146.0f },
    III, VI, III, VII
};

nomen structura {
    StereometriaVector pes;
    StereometriaVector latus_a;   /* curvatura: duo latera */
    StereometriaVector latus_b;
                   f32 altitudo;
                   f32 radius;
                   f32 curva_a;
                   f32 curva_b;
                   f32 inclinatio;  /* apex tantum versus latus_a
                                     * motus (ventus); 0: nulla */
} Truncus;

nomen structura {
    StatuaStructor* structor;
               s32  cortex;
               s32  virgae;
               s32  folia_exteriora;
               s32  folia_interiora;
              Sors  figura;
} Opus;

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 pondus)
{
    redde a + (b - a) * pondus;
}

interior f32
_cogere (
    f32 valor,
    f32 imum,
    f32 summum)
{
    redde valor < imum ? imum : (valor > summum ? summum : valor);
}

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior StereometriaVector
_trunci_punctum (
    constans Truncus* t,
                 f32  pars)
{
    f32 a = t->curva_a * (f32)sin((f64)(PI_NUMERUS * pars));
    f32 b = t->curva_b * (f32)sin((f64)(2.0f * PI_NUMERUS * pars));

    si (t->inclinatio != 0.0f)
    {
        a += t->inclinatio * pars * pars;
    }
    redde stereometria_vector(
        t->pes.x + t->latus_a.x * a + t->latus_b.x * b,
        t->pes.y + t->altitudo * pars,
        t->pes.z + t->latus_a.z * a + t->latus_b.z * b);
}

/* radius: recte ad apicem tenuatur; ad pedem paulum dilatatur */
interior f32
_trunci_radius (
    constans Truncus* t,
                 f32  pars)
{
    redde t->radius * (0.05f + 0.95f * (1.0f - pars)
        + 0.28f * (f32)exp((f64)(-pars * t->altitudo / 0.6f)));
}

vacuum
genitor_picea_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae)
{
    constans f32* v;
             f32  aetas;
             f32  apertura;

    si (!petitio || !mensurae)
    {
        redde;
    }
    v         = petitio->valores;
    aetas     = v[PAR_AETAS];
    apertura  = v[PAR_APERTURA];

    mensurae->altitudo = (4.5f + 14.0f * (f32)pow((f64)aetas, 0.8))
        * (1.0f - 0.12f * apertura) * v[PAR_ALTITUDO];
    mensurae->radius_trunci = (0.07f
        + 0.33f * (f32)pow((f64)aetas, 1.2))
        * (1.0f + 0.25f * apertura) * v[PAR_CRASSITUDO];
    mensurae->coma_initium = mensurae->altitudo
        * _miscere(0.10f + 0.38f * aetas, 0.04f + 0.04f * aetas,
            apertura);
    mensurae->coma_radius = mensurae->altitudo
        * _miscere(0.19f, 0.26f, apertura) * (0.85f + 0.15f * aetas)
        * v[PAR_COMA_LATITUDO];
}

/* radius tapetis: rami imi longi quos nix tegit, vento crescente */
interior f32
_abietis_tapete (
    constans f32* v)
{
    f32 ventus = v[PAR_HABITUS];

    redde (0.8f + 1.4f * v[PAR_AETAS])
        * (f32)sqrt((f64)ventus)
        * _cogere((ventus - 0.05f) / 0.15f, 0.0f, 1.0f)
        * v[PAR_COMA_LATITUDO];
}

/* radius coni comae (sine tapete) */
interior f32
_abietis_conus (
    constans f32* v,
             f32  altitudo)
{
    redde altitudo * _miscere(0.18f, 0.25f, v[PAR_APERTURA])
        * (0.85f + 0.15f * v[PAR_AETAS]) * v[PAR_COMA_LATITUDO];
}

vacuum
genitor_abies_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae)
{
    constans f32* v;
             f32  aetas;
             f32  apertura;
             f32  ventus;
             f32  tapete;

    si (!petitio || !mensurae)
    {
        redde;
    }
    v         = petitio->valores;
    aetas     = v[PAR_AETAS];
    apertura  = v[PAR_APERTURA];
    ventus    = v[PAR_HABITUS];

    mensurae->altitudo = (4.0f + 11.0f * (f32)pow((f64)aetas, 0.8))
        * (1.0f - 0.12f * apertura) * v[PAR_ALTITUDO]
        * _miscere(1.0f, 0.14f, (f32)pow((f64)ventus, 0.8));
    mensurae->radius_trunci = (0.06f
        + 0.26f * (f32)pow((f64)aetas, 1.2))
        * (1.0f + 0.25f * apertura) * v[PAR_CRASSITUDO]
        * _miscere(1.0f, 0.5f, ventus);
    mensurae->coma_initium = mensurae->altitudo
        * _miscere(0.10f + 0.38f * aetas, 0.04f + 0.04f * aetas,
            apertura)
        * _cogere(1.0f - 2.0f * ventus, 0.0f, 1.0f);
    mensurae->coma_radius  = _abietis_conus(v, mensurae->altitudo);
    tapete                 = _abietis_tapete(v);
    si (tapete > mensurae->coma_radius)
    {
        mensurae->coma_radius = tapete;
    }
}

vacuum
genitor_pinus_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae)
{
    constans f32* v;
             f32  aetas;
             f32  apertura;

    si (!petitio || !mensurae)
    {
        redde;
    }
    v         = petitio->valores;
    aetas     = v[PAR_AETAS];
    apertura  = v[PAR_APERTURA];

    mensurae->altitudo = (5.5f + 19.0f * (f32)pow((f64)aetas, 0.8))
        * (1.0f - 0.15f * apertura) * v[PAR_ALTITUDO];
    mensurae->radius_trunci = (0.08f
        + 0.50f * (f32)pow((f64)aetas, 1.25))
        * (1.0f + 0.30f * apertura) * v[PAR_CRASSITUDO];
    mensurae->coma_initium = mensurae->altitudo
        * _miscere(0.18f + 0.40f * aetas, 0.10f + 0.14f * aetas,
            apertura);
    mensurae->coma_radius = mensurae->altitudo
        * _miscere(0.20f, 0.30f, apertura) * (0.80f + 0.20f * aetas)
        * v[PAR_COMA_LATITUDO];
}

/* pixelum cum eo quod iam est miscere (pondus I: totum novum);
 * circum truncum involvitur */
interior vacuum
_pixelum (
           Imago* imago,
             s32  x,
             s32  y,
    constans f32* color,
             f32  additum,
             f32  pondus)
{
     i8* p;
    i32  c;

    si (y < ZEPHYRUM || y >= (s32)imago->altitudo)
    {
        redde;
    }
    x  = ((x % (s32)imago->latitudo) + (s32)imago->latitudo)
        % (s32)imago->latitudo;
    p  = imago->pixela + ((memoriae_index)y * imago->latitudo
        + (memoriae_index)x) * IV;
    per (c = ZEPHYRUM; c < III; c++)
    {
        p[c] = (i8)(_cogere(_miscere((f32)p[c], color[c] + additum,
            pondus), 0.0f, 255.0f) + 0.5f);
    }
    p[III] = (i8)255;
}

/*
 * cortex: fundus cum striis erectis tenuibus; super eum LAMINAE (vis
 * 0 .. 1): columnae in laminas sectae, sulcus obscurus ad latus et
 * inter laminas, ora clara iuxta sulcum. Laminae parvae squamae
 * piceae sunt, longae iuga pinus.
 */
interior b32
_corticem_pingere (
              Imago* imago,
    constans Cortex* cortex,
                f32  vis,
                i32  semen,
            Piscina* piscina)
{
    Sors sors;
     s32 x;
     s32 y;

    imago->latitudo = TEXTURA_LATITUDO;
    imago->altitudo = TEXTURA_ALTITUDO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    memset(imago->pixela, ZEPHYRUM,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_CORTICIS);
    per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
    {
        f32 stria = _inter(&sors, -6.0f, 6.0f);

        per (y = ZEPHYRUM; y < (s32)TEXTURA_ALTITUDO; y++)
        {
            _pixelum(imago, x, y, cortex->fundus,
                stria + _inter(&sors, -3.0f, 3.0f), 1.0f);
        }
    }
    x = ZEPHYRUM;
    dum (x < (s32)TEXTURA_LATITUDO)
    {
        s32 lata = sors_inter(&sors, cortex->lata_minima,
            cortex->lata_maxima);

        si ((s32)TEXTURA_LATITUDO - x - lata < cortex->lata_minima)
        {
            lata = (s32)TEXTURA_LATITUDO - x;
        }
        y = -sors_inter(&sors, ZEPHYRUM, cortex->longa_minima);
        dum (y < (s32)TEXTURA_ALTITUDO)
        {
            s32 longa = sors_inter(&sors, cortex->longa_minima,
                cortex->longa_maxima);
            f32 tonus = _inter(&sors, -12.0f, 12.0f);
            s32 i;
            s32 j;

            per (j = ZEPHYRUM; j < longa; j++)
            {
                per (i = ZEPHYRUM; i < lata; i++)
                {
                    f32 granum = _inter(&sors, -5.0f, 5.0f);

                    si (i == ZEPHYRUM || j == longa - I)
                    {
                        _pixelum(imago, x + i, y + j, cortex->sulcus,
                            granum, vis);
                    }
                    alioquin si (i == I)
                    {
                        _pixelum(imago, x + i, y + j, cortex->ora,
                            granum, vis);
                    }
                    alioquin
                    {
                        _pixelum(imago, x + i, y + j, cortex->facies,
                            tonus + granum, vis);
                    }
                }
            }
            y += longa;
        }
        x += lata;
    }
    redde VERUM;
}

interior vacuum
_colores_miscere (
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

/* structor, cortex, materiae (ordine: cortex, virgae, acus
 * exteriores, acus interiores) et rivus structurae */
interior b32
_opus_parare (
                       Opus* o,
    constans GenitorPetitio* petitio,
            constans Cortex* cortex,
                        f32  vis_corticis,
               constans f32  exteriora[IV][III],
               constans f32  interiora[IV][III],
                    Piscina* piscina)
{
    Imago imago;
      f32 pondera[IV];
      f32 color[III];

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->structor = statua_structor_creare(piscina);
    si (   !o->structor
        || !_corticem_pingere(&imago, cortex,
            _cogere(vis_corticis, 0.0f, 1.0f), petitio->semen,
            piscina))
    {
        redde FALSUM;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    o->cortex  = statua_structor_materia_texturae(o->structor, &imago);
    o->virgae  = statua_structor_materia(o->structor, 78.0f, 66.0f,
        58.0f, FALSUM);
    _colores_miscere(exteriora, pondera, color);
    o->folia_exteriora = statua_structor_materia(o->structor,
        color[ZEPHYRUM], color[I], color[II], FALSUM);
    _colores_miscere(interiora, pondera, color);
    o->folia_interiora = statua_structor_materia(o->structor,
        color[ZEPHYRUM], color[I], color[II], FALSUM);
    /* VENTUS: arbor tota flectitur (omnes materiae pariter, ne
     * partes discedant); acus minus quam folia lata tremunt */
    (vacuum)statua_structor_materiam_ventilare(o->structor, o->cortex,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o->structor, o->virgae,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o->structor,
        o->folia_exteriora, 1.0f, 0.5f);
    (vacuum)statua_structor_materiam_ventilare(o->structor,
        o->folia_interiora, 1.0f, 0.5f);
    sors_seminare(&o->figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    redde VERUM;
}

/* truncus: rectus, paulum curvus; pes sub humo. Apex trunci paulum
 * infra apicem arboris (acus eum tegunt). Formam solam parat. */
interior vacuum
_truncum_parare (
                                Opus* o,
                             Truncus* t,
    constans GenitorConiferaMensurae* mensurae,
                                 f32  curvatura)
{
    f32 gyrus = _inter(&o->figura, 0.0f, 2.0f * PI_NUMERUS);

    memset(t, ZEPHYRUM, magnitudo(*t));
    t->pes      = stereometria_vector(0.0f, -0.3f, 0.0f);
    t->latus_a  = stereometria_vector((f32)cos((f64)gyrus), 0.0f,
        (f32)sin((f64)gyrus));
    t->latus_b  = stereometria_vector(-t->latus_a.z, 0.0f,
        t->latus_a.x);
    t->altitudo  = mensurae->altitudo * 0.96f + 0.3f;
    t->radius    = mensurae->radius_trunci;
    t->curva_a  = mensurae->altitudo * curvatura
        * _inter(&o->figura, -1.0f, 1.0f);
    t->curva_b  = mensurae->altitudo * curvatura * 0.5f
        * _inter(&o->figura, -1.0f, 1.0f);
}

/* tubi trunci parati */
interior vacuum
_truncum_tubos (
                Opus* o,
    constans Truncus* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < TRUNCI_PARTES; k++)
    {
        f32 p0 = (f32)k / (f32)TRUNCI_PARTES;
        f32 p1 = (f32)(k + I) / (f32)TRUNCI_PARTES;

        statua_structor_tubus(o->structor, o->cortex,
            _trunci_punctum(t, p0), _trunci_radius(t, p0),
            _trunci_punctum(t, p1), _trunci_radius(t, p1),
            TRUNCI_LATERA, p0 * t->altitudo / TEXTURA_UNITATES,
            p1 * t->altitudo / TEXTURA_UNITATES,
            k == TRUNCI_PARTES - I);
    }
}

interior vacuum
_truncum_struere (
                                Opus* o,
                             Truncus* t,
    constans GenitorConiferaMensurae* mensurae,
                                 f32  curvatura)
{
    _truncum_parare(o, t, mensurae, curvatura);
    _truncum_tubos(o, t);
}

/* pars trunci (0 .. 1) in altitudine data */
interior f32
_trunci_pars (
    constans Truncus* t,
                 f32  altum)
{
    redde _cogere((altum - t->pes.y) / t->altitudo, 0.0f, 1.0f);
}

/* directio ex azimutho et elevatione (radii) */
interior StereometriaVector
_directio (
    f32 versus,
    f32 elevatio)
{
    f32 planum = (f32)cos((f64)elevatio);

    redde stereometria_vector((f32)cos((f64)versus) * planum,
        (f32)sin((f64)elevatio), (f32)sin((f64)versus) * planum);
}

/* stipites mortui sub coma: virgae breves nudae, paulum deorsum */
interior vacuum
_stipites_struere (
                Opus* o,
    constans Truncus* t,
                 f32  coma_initium,
                 i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 altum   = coma_initium * _inter(&o->figura, 0.35f, 0.97f);
        f32 pars    = _trunci_pars(t, altum);
        f32 versus  = _inter(&o->figura, 0.0f, 2.0f * PI_NUMERUS);
        f32 longa   = _inter(&o->figura, 0.35f, 1.0f)
            + 2.0f * _trunci_radius(t, pars);
        f32 radius  = _trunci_radius(t, pars) * 0.16f;

        StereometriaVector a = _trunci_punctum(t, pars);
        StereometriaVector b = stereometria_addere(a,
            stereometria_scalare(_directio(versus,
                _inter(&o->figura, -0.45f, 0.05f)), longa));

        statua_structor_tubus(o->structor, o->virgae, a,
            radius < 0.025f ? 0.025f : radius, b, 0.012f, III, 0.0f,
            1.0f, VERUM);
    }
}

/*
 * FRONS: ramus piceae cum acubus ut lamina crassa - basis ad
 * truncum, apex foras, duo latera in medio, dorsum supra et carina
 * infra: octo triangula clausa.
 *
 * @sursum: apex tantum supra lineam rectam (ramus pendens apice
 *          verso)
 */
interior vacuum
_frondem_struere (
                  Opus* o,
                   s32  materia,
    StereometriaVector  origo,
                   f32  versus,
                   f32  elevatio,
                   f32  longitudo,
                   f32  latitudo,
                   f32  crassitudo,
                   f32  sursum)
{
    StereometriaVector foras  = _directio(versus, elevatio);
    StereometriaVector latus  = stereometria_vector(
        -(f32)sin((f64)versus), 0.0f, (f32)cos((f64)versus));
    StereometriaVector supra  = stereometria_crux(latus, foras);
    StereometriaVector apex;
    StereometriaVector medium;
    StereometriaVector sinistrum;
    StereometriaVector dextrum;
    StereometriaVector dorsum;
    StereometriaVector carina;

    si (supra.y < 0.0f)
    {
        supra = stereometria_scalare(supra, -1.0f);
    }
    apex = stereometria_addere(origo,
        stereometria_scalare(foras, longitudo));
    apex.y += sursum;
    medium = stereometria_addere(origo,
        stereometria_scalare(foras, longitudo * 0.5f));
    sinistrum = stereometria_addere(medium,
        stereometria_scalare(latus, latitudo * 0.5f));
    dextrum = stereometria_addere(medium,
        stereometria_scalare(latus, -latitudo * 0.5f));
    dorsum = stereometria_addere(stereometria_addere(origo,
        stereometria_scalare(foras, longitudo * 0.38f)),
        stereometria_scalare(supra, crassitudo));
    carina = stereometria_addere(stereometria_addere(origo,
        stereometria_scalare(foras, longitudo * 0.55f)),
        stereometria_scalare(supra, -crassitudo * 0.45f));

    statua_structor_triangulum(o->structor, materia, origo, sinistrum,
        dorsum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, sinistrum, apex,
        dorsum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, apex, dextrum,
        dorsum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, dextrum, origo,
        dorsum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, origo, carina,
        sinistrum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, sinistrum,
        carina, apex, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, apex, carina,
        dextrum, medium, NIHIL);
    statua_structor_triangulum(o->structor, materia, dextrum, carina,
        origo, medium, NIHIL);
}

/* linea comae piceae: conus angustus, imum paulum contractum */
interior f32
_linea_piceae (
    f32 t)
{
    f32 imum = t < 0.12f ? 0.78f + 0.22f * t / 0.12f : 1.0f;

    si (t >= 1.0f)
    {
        redde 0.0f;
    }
    redde imum * (f32)pow((f64)(1.0f - _cogere(t, 0.0f, 1.0f)), 0.85);
}

interior Statua*
_piceam_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
               constans f32* v = petitio->valores;
    GenitorConiferaMensurae  mensurae;
                       Opus  o;
                    Truncus  t;
                        f32  aetas     = v[PAR_AETAS];
                        f32  apertura  = v[PAR_APERTURA];
                        f32  pendens   = v[PAR_HABITUS];
                        f32  alta;
                        f32  gyrus;
                        i32  ordines;
                        i32  rami;
                        i32  k;

    genitor_picea_mensurae(petitio, &mensurae);
    si (!_opus_parare(&o, petitio, &CORTEX_PICEAE,
        v[PAR_CORTEX] * (0.55f + 0.6f * aetas), PICEAE_EXTERIORA,
        PICEAE_INTERIORA, piscina))
    {
        redde NIHIL;
    }
    _truncum_struere(&o, &t, &mensurae, 0.010f);
    _stipites_struere(&o, &t, mensurae.coma_initium,
        (i32)((1.0f - apertura) * aetas * 9.0f + 0.5f));

    alta     = mensurae.altitudo - mensurae.coma_initium;
    ordines  = (i32)(alta * v[PAR_ORDINES]
        / (0.42f + 0.30f * aetas) + 0.5f);
    ordines  = ordines < IV ? IV
        : (ordines > ORDINES_PICEAE ? ORDINES_PICEAE : ordines);
    rami     = (i32)(v[PAR_RAMI] + 0.5f);

    /* nucleus obscurus: truncum intra comam tegit */
    statua_structor_tubus(o.structor, o.folia_interiora,
        _trunci_punctum(&t, _trunci_pars(&t,
            mensurae.coma_initium + 0.04f * alta)),
        mensurae.coma_radius * 0.50f,
        stereometria_vector(_trunci_punctum(&t, 1.0f).x,
            mensurae.altitudo - 0.08f * alta,
            _trunci_punctum(&t, 1.0f).z), 0.0f, VI, 0.0f, 1.0f, VERUM);

    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < ordines; k++)
    {
        f32 pars_comae = 0.93f
            * ((f32)k + _inter(&o.figura, 0.0f, 0.4f)) / (f32)ordines;
        f32 altum   = mensurae.coma_initium + pars_comae * alta;
        f32 radius  = mensurae.coma_radius * _linea_piceae(pars_comae);
        f32 versus  = gyrus + (f32)k * 0.9f;
        /* imae pendent, summae ascendunt */
        f32 elevatio = _miscere(-6.0f - 22.0f * pendens, 38.0f,
            (f32)pow((f64)pars_comae, 0.8));
        i32 numerus  = pars_comae > 0.8f && rami > III ? rami - I
            : rami;
        i32 r;

        StereometriaVector origo = _trunci_punctum(&t,
            _trunci_pars(&t, altum));

        per (r = ZEPHYRUM; r < numerus; r++)
        {
            f32 a = versus + (f32)r * 2.0f * PI_NUMERUS / (f32)numerus
                + _inter(&o.figura, -0.25f, 0.25f);
            f32 e = (elevatio + _inter(&o.figura, -5.0f, 5.0f))
                * GRADUS_IN_RADIOS;
            f32 planum = (f32)cos((f64)e);
            f32 longa = radius / (planum < 0.5f ? 0.5f : planum)
                * _inter(&o.figura, 0.82f, 1.12f);
            f32 lata      = longa * 0.85f * v[PAR_FOLIA_DENSITAS];
            b32 exterior  = ((k + r) & I) == ZEPHYRUM;

            si (sors_f32(&o.figura) < 0.2f)
            {
                exterior = !exterior;
            }
            si (longa < 0.3f)
            {
                longa = 0.3f;
            }
            _frondem_struere(&o,
                exterior ? o.folia_exteriora : o.folia_interiora,
                origo, a, e, longa, lata < 0.3f ? 0.3f : lata,
                (0.16f * longa + 0.08f) * v[PAR_FOLIA_DENSITAS],
                longa * 0.18f * pendens * (1.0f - pars_comae));
        }
    }
    /* apex: conus acutus */
    {
        f32 basis = mensurae.coma_radius * 0.11f;

        statua_structor_tubus(o.structor, o.folia_exteriora,
            stereometria_vector(_trunci_punctum(&t, 1.0f).x,
                mensurae.altitudo - 0.10f * alta,
                _trunci_punctum(&t, 1.0f).z),
            basis < 0.14f ? 0.14f : basis,
            stereometria_vector(_trunci_punctum(&t, 1.0f).x,
                mensurae.altitudo, _trunci_punctum(&t, 1.0f).z), 0.0f,
            V, 0.0f, 1.0f, VERUM);
    }
    redde statua_structor_finire(o.structor);
}

/* angulus in [-pi, pi] */
interior f32
_angulum_involvere (
    f32 angulus)
{
    f32 gyri = (f32)floor((f64)((angulus + PI_NUMERUS)
        / (2.0f * PI_NUMERUS)));

    redde angulus - gyri * 2.0f * PI_NUMERUS;
}

/* linea comae abietis: conus rectus acutus, imum paulum contractum */
interior f32
_linea_abietis (
    f32 t)
{
    f32 imum = t < 0.10f ? 0.70f + 0.30f * t / 0.10f : 1.0f;

    si (t >= 1.0f)
    {
        redde 0.0f;
    }
    redde imum * (f32)pow((f64)(1.0f - _cogere(t, 0.0f, 1.0f)), 1.05);
}

/*
 * ABIES. Sine vento: conus rectus, ordines crebri et aequi, rami fere
 * plani. VENTUS (ad +x flat) arborem premit: truncus eo inclinatur;
 * supra altitudinem quam nix tegit rami in latere venti pereunt
 * (stipites nudi manent) et in latere tuto longiores sunt
 * ("vexillum"); infra eam TAPES ramorum longorum humi iacet; vento
 * summo apex ipse nudus et mortuus est.
 */
interior Statua*
_abietem_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
               constans f32* v = petitio->valores;
    GenitorConiferaMensurae  mensurae;
                       Opus  o;
                    Truncus  t;
                        f32  aetas     = v[PAR_AETAS];
                        f32  apertura  = v[PAR_APERTURA];
                        f32  ventus    = v[PAR_HABITUS];
                        f32  tapete    = _abietis_tapete(v);
                        f32  conus;
                        f32  alta;
                        f32  gyrus;
                        f32  nudum;
                        i32  ordines;
                        i32  rami;
                        i32  k;

    genitor_abies_mensurae(petitio, &mensurae);
    conus = _abietis_conus(v, mensurae.altitudo);
    si (!_opus_parare(&o, petitio, &CORTEX_ABIETIS,
        v[PAR_CORTEX] * (0.45f + 0.5f * aetas), ABIETIS_EXTERIORA,
        ABIETIS_INTERIORA, piscina))
    {
        redde NIHIL;
    }
    _truncum_parare(&o, &t, &mensurae, 0.008f);
    si (ventus > 0.0f)
    {
        t.latus_a     = stereometria_vector(1.0f, 0.0f, 0.0f);
        t.latus_b     = stereometria_vector(0.0f, 0.0f, 1.0f);
        t.inclinatio  = mensurae.altitudo * 0.30f * ventus;
    }
    _truncum_tubos(&o, &t);
    si (mensurae.coma_initium > 0.3f)
    {
        _stipites_struere(&o, &t, mensurae.coma_initium,
            (i32)((1.0f - apertura) * aetas * 9.0f + 0.5f));
    }

    alta     = mensurae.altitudo - mensurae.coma_initium;
    ordines  = (i32)(alta * v[PAR_ORDINES]
        / (0.36f + 0.26f * aetas) + 0.5f);
    ordines  = ordines < IV ? IV
        : (ordines > ORDINES_ABIETIS ? ORDINES_ABIETIS : ordines);
    rami     = (i32)(v[PAR_RAMI] + 0.5f);
    /* pars summa comae nuda (apex mortuus) */
    nudum    = 0.30f * _cogere((ventus - 0.35f) / 0.65f, 0.0f, 1.0f);

    /* nucleus obscurus: truncum intra comam tegit */
    statua_structor_tubus(o.structor, o.folia_interiora,
        _trunci_punctum(&t, _trunci_pars(&t,
            mensurae.coma_initium + 0.04f * alta)),
        conus * 0.45f * (1.0f - 0.7f * ventus),
        _trunci_punctum(&t, _trunci_pars(&t,
            mensurae.altitudo - (0.10f + nudum) * alta
                - 0.5f * ventus * alta)), 0.0f, VI,
        0.0f, 1.0f, VERUM);

    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < ordines; k++)
    {
        f32 pars_comae = 0.95f
            * ((f32)k + _inter(&o.figura, 0.0f, 0.25f))
            / (f32)ordines;
        f32 altum   = mensurae.coma_initium + pars_comae * alta;
        f32 radius  = conus * _linea_abietis(pars_comae);
        f32 versus  = gyrus + (f32)k * 0.9f;
        /* rami fere plani; summi paulum ascendunt */
        f32 elevatio = _miscere(-4.0f, 30.0f,
            (f32)pow((f64)pars_comae, 0.9));
        /* quantum ventus hunc ordinem tangit */
        f32 expositus = ventus
            * _cogere((altum - ABIETIS_TUTUM) / 0.8f, 0.0f, 1.0f);
        i32 numerus  = pars_comae > 0.8f && rami > IV ? rami - I
            : rami;
        i32 r;

        StereometriaVector origo = _trunci_punctum(&t,
            _trunci_pars(&t, altum));

        per (r = ZEPHYRUM; r < numerus; r++)
        {
            f32 nativus = versus
                + (f32)r * 2.0f * PI_NUMERUS / (f32)numerus
                + _inter(&o.figura, -0.15f, 0.15f);
            /* ventus ramos in latus tutum (+x) flectit */
            f32 a = _angulum_involvere(nativus)
                * (1.0f - 0.75f * expositus);
            f32 e = (elevatio + _inter(&o.figura, -4.0f, 4.0f))
                * GRADUS_IN_RADIOS;
            f32 planum = (f32)cos((f64)e);
            f32 longa = radius / (planum < 0.5f ? 0.5f : planum)
                * _inter(&o.figura, 0.88f, 1.08f)
                * (1.0f + 1.3f * expositus)
                + 0.5f * expositus;
            f32 lata      = longa * 0.80f * v[PAR_FOLIA_DENSITAS];
            b32 exterior  = ((k + r) & I) == ZEPHYRUM;

            si (sors_f32(&o.figura) < 0.15f)
            {
                exterior = !exterior;
            }
            si (pars_comae > 1.0f - nudum)
            {
                perge;
            }
            /* in latere venti stipes nudus manet, non semper */
            si (   (f32)cos((f64)nativus) < -0.3f
                && sors_f32(&o.figura) < expositus)
            {
                statua_structor_tubus(o.structor, o.virgae, origo,
                    0.022f, stereometria_addere(origo,
                        stereometria_scalare(_directio(nativus, e),
                            0.3f + 0.3f * radius)), 0.010f, III,
                    0.0f, 1.0f, VERUM);
            }
            si (longa < 0.3f)
            {
                longa = 0.3f;
            }
            _frondem_struere(&o,
                exterior ? o.folia_exteriora : o.folia_interiora,
                origo, a, e, longa, lata < 0.3f ? 0.3f : lata,
                (0.11f * longa + 0.06f) * v[PAR_FOLIA_DENSITAS],
                0.0f);
        }
    }
    /* tapes: ordines ramorum longorum sub nive, in latus tutum
     * longiores */
    si (tapete > 0.0f)
    {
        i32 strata = II + (i32)(ventus * 2.0f);
        f32 summum = mensurae.altitudo * 0.7f < ABIETIS_TUTUM
            ? mensurae.altitudo * 0.7f : ABIETIS_TUTUM;
        i32 s;

        per (s = ZEPHYRUM; s < strata; s++)
        {
            f32 pars     = (f32)s / (f32)strata;
            f32 altum    = 0.12f + (summum - 0.12f) * pars;
            i32 numerus  = rami * II;
            i32 r;

            StereometriaVector origo = _trunci_punctum(&t,
                _trunci_pars(&t, altum));

            per (r = ZEPHYRUM; r < numerus; r++)
            {
                f32 a = gyrus + (f32)s * 0.5f
                    + (f32)r * 2.0f * PI_NUMERUS / (f32)numerus
                    + _inter(&o.figura, -0.2f, 0.2f);
                f32 e = (4.0f + 12.0f * pars
                    + _inter(&o.figura, -3.0f, 3.0f))
                    * GRADUS_IN_RADIOS;
                f32 longa = tapete * (1.0f - 0.3f * pars)
                    * (1.0f + 0.35f * ventus * (f32)cos((f64)a))
                    * _inter(&o.figura, 0.85f, 1.1f);
                f32 lata = longa * 0.60f * v[PAR_FOLIA_DENSITAS];

                si (longa < 0.3f)
                {
                    longa = 0.3f;
                }
                _frondem_struere(&o,
                    ((s + r) & I) == ZEPHYRUM ? o.folia_exteriora
                        : o.folia_interiora,
                    origo, a, e, longa, lata < 0.3f ? 0.3f : lata,
                    (0.10f * longa + 0.08f) * v[PAR_FOLIA_DENSITAS],
                    0.0f);
            }
        }
    }
    /* apex: conus acutus longus; vento summo nullus (truncus nudus) */
    si (nudum <= 0.0f)
    {
        f32 basis = conus * 0.10f;

        StereometriaVector summus = _trunci_punctum(&t, 1.0f);

        statua_structor_tubus(o.structor, o.folia_exteriora,
            _trunci_punctum(&t, _trunci_pars(&t,
                mensurae.altitudo - 0.14f * alta)),
            basis < 0.12f ? 0.12f : basis,
            stereometria_vector(summus.x, mensurae.altitudo,
                summus.z), 0.0f, V, 0.0f, 1.0f, VERUM);
    }
    redde statua_structor_finire(o.structor);
}

/* linea comae pinus: iuvenis conus, vetus ovum latum summo plano */
interior f32
_linea_pinus (
    f32 t,
    f32 aetas)
{
    f32 conus;
    f32 ovum;

    si (t >= 1.0f)
    {
        redde 0.0f;
    }
    t      = _cogere(t, 0.0f, 1.0f);
    conus  = (f32)pow((f64)(1.0f - t), 0.7);
    ovum   = (f32)pow(sin((f64)(PI_NUMERUS * (0.15f + 0.85f * t))),
        0.6);
    redde _miscere(conus, ovum, _cogere(aetas * 1.3f - 0.2f, 0.0f,
        1.0f));
}

/* gleba acuum pinus: plana et lata; fortuita SEMPER trahuntur */
interior vacuum
_glebam_acuum (
                  Opus* o,
    StereometriaVector  centrum,
                   f32  mensura,
                   b32  exterior)
{
    f32 m      = mensura * _inter(&o->figura, 0.85f, 1.2f);
    i32 semen  = (i32)sors_intra(&o->figura, 1000000);

    si (sors_f32(&o->figura) < 0.2f)
    {
        exterior = !exterior;
    }
    statua_structor_gleba(o->structor,
        exterior ? o->folia_exteriora : o->folia_interiora, centrum,
        stereometria_vector(m * 1.1f, m * 0.42f, m * 1.1f), 0.45f,
        semen);
}

interior Statua*
_pinum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
               constans f32* v = petitio->valores;
    GenitorConiferaMensurae  mensurae;
                       Opus  o;
                    Truncus  t;
                        f32  aetas     = v[PAR_AETAS];
                        f32  apertura  = v[PAR_APERTURA];
                        f32  densitas  = v[PAR_FOLIA_DENSITAS];
                        f32  inaequa;
                        f32  alta;
                        f32  gyrus;
                        f32  vexillum;
                        i32  ordines;
                        i32  rami;
                        i32  k;

    genitor_pinus_mensurae(petitio, &mensurae);
    si (!_opus_parare(&o, petitio, &CORTEX_PINUS,
        v[PAR_CORTEX] * (1.5f * aetas - 0.1f), PINUS_EXTERIORA,
        PINUS_INTERIORA, piscina))
    {
        redde NIHIL;
    }
    _truncum_struere(&o, &t, &mensurae, 0.008f);
    _stipites_struere(&o, &t, mensurae.coma_initium,
        (i32)((1.0f - apertura) * aetas * 7.0f + 0.5f));

    alta      = mensurae.altitudo - mensurae.coma_initium;
    ordines   = (i32)(alta * v[PAR_ORDINES]
        / (0.9f + 0.8f * aetas) + 0.5f);
    ordines   = ordines < III ? III
        : (ordines > ORDINES_PINUS ? ORDINES_PINUS : ordines);
    rami     = (i32)(v[PAR_RAMI] + 0.5f);
    inaequa  = v[PAR_HABITUS] * (0.25f + 0.75f * aetas);
    gyrus    = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    /* pars in quam rami summi veteris longiores crescunt */
    vexillum  = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);

    per (k = ZEPHYRUM; k < ordines; k++)
    {
        f32 pars_comae = 0.90f
            * ((f32)k + _inter(&o.figura, 0.0f, 0.3f)) / (f32)ordines;
        f32 altum  = mensurae.coma_initium + pars_comae * alta;
        f32 pars   = _trunci_pars(&t, altum);
        f32 radius  = mensurae.coma_radius
            * _linea_pinus(pars_comae, aetas);
        f32 versus  = gyrus + (f32)k * 0.7f;
        i32 r;

        per (r = ZEPHYRUM; r < rami; r++)
        {
            StereometriaVector puncta[RAMI_PARTES + I];
            StereometriaVector directio;

            f32 a = versus + (f32)r * 2.0f * PI_NUMERUS / (f32)rami
                + _inter(&o.figura, -0.3f, 0.3f);
            f32 e = (_miscere(-4.0f, 30.0f, pars_comae)
                + _inter(&o.figura, -6.0f, 6.0f)) * GRADUS_IN_RADIOS;
            /* ramus versus vexillum longior, aversus brevior */
            f32 longa = radius * (1.0f
                + inaequa * (_inter(&o.figura, -0.40f, 0.35f)
                    + 0.35f * pars_comae
                        * (f32)cos((f64)(a - vexillum))));
            f32 crassus = _trunci_radius(&t, pars) * 0.36f;
            f32 gleba;
            f32 perditus = sors_f32(&o.figura);
            f32 gradus;
            i32 p;

            /* fortuita rami SEMPER trahuntur; in vetere quidam
             * rami perierunt */
            si (ordines > III && perditus < 0.28f * inaequa)
            {
                perge;
            }
            si (longa < 0.5f)
            {
                longa = 0.5f;
            }
            si (crassus < 0.035f)
            {
                crassus = 0.035f;
            }
            directio          = _directio(a, e);
            puncta[ZEPHYRUM]  = _trunci_punctum(&t, pars);
            gradus            = longa / (f32)RAMI_PARTES;
            per (p = ZEPHYRUM; p < RAMI_PARTES; p++)
            {
                f32 r0 = crassus * (1.0f - 0.7f * (f32)p
                    / (f32)RAMI_PARTES);
                f32 r1 = crassus * (1.0f - 0.7f * (f32)(p + I)
                    / (f32)RAMI_PARTES);

                puncta[p + I] = stereometria_addere(puncta[p],
                    stereometria_scalare(directio, gradus));
                statua_structor_tubus(o.structor, o.virgae, puncta[p],
                    r0, puncta[p + I], r1, RAMI_LATERA, 0.0f, 1.0f,
                    FALSUM);
                directio.y  += 0.10f;
                directio    = stereometria_normalizare(directio);
            }
            gleba = 0.30f * longa;
            gleba = gleba < 0.5f ? 0.5f : gleba;
            _glebam_acuum(&o, puncta[RAMI_PARTES], gleba, VERUM);
            _glebam_acuum(&o, stereometria_miscere(puncta[I],
                puncta[II], 0.85f), gleba * 0.9f, FALSUM);
            si (densitas > 1.2f)
            {
                _glebam_acuum(&o, stereometria_miscere(puncta[I],
                    puncta[II], 0.1f), gleba * 0.7f, FALSUM);
            }
        }
    }
    /* summa: glebae circa apicem, in vetere versus vexillum motae */
    {
        StereometriaVector apex = stereometria_vector(
            _trunci_punctum(&t, 1.0f).x, mensurae.altitudo,
            _trunci_punctum(&t, 1.0f).z);
        f32 gleba = mensurae.coma_radius * 0.30f;
        f32 motus = inaequa * mensurae.coma_radius * 0.35f;

        gleba = gleba < 0.5f ? 0.5f : gleba;
        _glebam_acuum(&o, stereometria_vector(apex.x,
            apex.y - gleba * 0.45f, apex.z), gleba * 0.8f, VERUM);
        _glebam_acuum(&o, stereometria_vector(
            apex.x + motus * (f32)cos((f64)vexillum),
            apex.y - gleba * 1.1f,
            apex.z + motus * (f32)sin((f64)vexillum)), gleba, VERUM);
        _glebam_acuum(&o, stereometria_vector(
            apex.x - 0.4f * motus * (f32)cos((f64)vexillum),
            apex.y - gleba * 1.5f,
            apex.z - 0.4f * motus * (f32)sin((f64)vexillum)),
            gleba * 0.9f, FALSUM);
    }
    redde statua_structor_finire(o.structor);
}

constans Genitor*
genitor_picea (vacuum)
{
    hic_manens constans Genitor PICEA = {
        "picea", "red spruce", PARAMETRA_PICEAE, PARAMETRA,
        _piceam_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &PICEA;
}

constans Genitor*
genitor_abies (vacuum)
{
    hic_manens constans Genitor ABIES = {
        "abies", "balsam fir", PARAMETRA_ABIETIS, PARAMETRA,
        _abietem_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &ABIES;
}

constans Genitor*
genitor_pinus (vacuum)
{
    hic_manens constans Genitor PINUS = {
        "pinus", "eastern white pine", PARAMETRA_PINUS, PARAMETRA,
        _pinum_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &PINUS;
}
