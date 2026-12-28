/* genitor_culmus.c - ammophila et typha: vide genitor_culmus.h */
#include "genitor_culmus.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* parametra utriusque generis eodem ordine */
enumeratio {
    PAR_ALTITUDO = 0,
    PAR_FOLIA,
    PAR_ARCUS,
    PAR_LATITUDO,
    PAR_DIFFUSIO,
    PAR_SPICAE,
    PAR_VENTUS,
    PARAMETRA
};

hic_manens constans GenitorParametrum
PARAMETRA_AMMOPHILAE[PARAMETRA] = {
    { "altitudo", "height scale", 0.6f, 1.6f, 1.0f, 0.05f },
    { "folia", "blades", 12.0f, 90.0f, 52.0f, 2.0f },
    { "arcus", "arch (upright 0 .. drooping 1)", 0.0f, 1.0f, 0.55f,
        0.05f },
    { "latitudo", "blade width scale", 0.5f, 2.0f, 1.0f, 0.05f },
    { "diffusio", "tuft spread scale", 0.4f, 3.0f, 1.0f, 0.1f },
    { "spicae", "seed heads", 0.0f, 1.0f, 0.4f, 0.05f },
    { "ventus", "wind lean (0 .. 1)", 0.0f, 1.0f, 0.3f, 0.05f }
};

hic_manens constans GenitorParametrum
PARAMETRA_TYPHAE[PARAMETRA] = {
    { "altitudo", "height scale", 0.6f, 1.4f, 1.0f, 0.05f },
    { "folia", "blades", 8.0f, 72.0f, 34.0f, 2.0f },
    { "arcus", "arch (upright 0 .. drooping 1)", 0.0f, 1.0f, 0.25f,
        0.05f },
    { "latitudo", "blade width scale", 0.5f, 2.0f, 1.0f, 0.05f },
    { "diffusio", "stand spread scale", 0.4f, 3.0f, 1.0f, 0.1f },
    { "spicae", "cattails", 0.0f, 1.0f, 0.5f, 0.05f },
    { "ventus", "wind lean (0 .. 1)", 0.0f, 1.0f, 0.1f, 0.05f }
};

#define FOLII_PARTES       IV
#define PI_NUMERUS         3.14159265f
#define GRADUS_IN_RADIOS   0.01745329252f
#define RIVUS_STRUCTURAE   CI

/* colores per tempora: ver, aestas, autumnus, hiems */
nomen structura {
    f32 altitudo;          /* longitudo folii medii */
    f32 latitudo;          /* latitudo folii ad basim */
    f32 diffusio;          /* radius soli unde folia exeunt */
    f32 elevatio;          /* gradus folii exeuntis */
    f32 lapsus;             /* gradus quos arcus plenus deflectit */
    f32 pes;               /* quantum radix infra humum est */
    i32 spicae;            /* numerus spicarum summus */
    b32 clava;             /* spica clava typhae est */
    f32 clara[IV][III];
    f32 obscura[IV][III];
    f32 spica[IV][III];
} Species;

hic_manens constans Species AMMOPHILA = {
    1.30f, 0.050f, 0.16f, 78.0f, 140.0f, 0.04f, VIII, FALSUM,
    { { 176.0f, 200.0f, 122.0f }, { 170.0f, 188.0f, 126.0f },
      { 212.0f, 192.0f, 126.0f }, { 224.0f, 208.0f, 160.0f } },
    { { 138.0f, 168.0f, 98.0f },  { 134.0f, 158.0f, 106.0f },
      { 184.0f, 162.0f, 104.0f }, { 200.0f, 182.0f, 138.0f } },
    { { 226.0f, 212.0f, 158.0f }, { 236.0f, 220.0f, 164.0f },
      { 230.0f, 206.0f, 148.0f }, { 216.0f, 200.0f, 156.0f } }
};

hic_manens constans Species TYPHA = {
    2.3f, 0.075f, 0.42f, 86.0f, 60.0f, 0.35f, VII, VERUM,
    { { 126.0f, 164.0f, 82.0f },  { 92.0f, 136.0f, 70.0f },
      { 172.0f, 150.0f, 82.0f },  { 186.0f, 166.0f, 118.0f } },
    { { 92.0f, 130.0f, 66.0f },   { 66.0f, 106.0f, 58.0f },
      { 138.0f, 116.0f, 64.0f },  { 156.0f, 136.0f, 96.0f } },
    { { 136.0f, 104.0f, 70.0f },  { 104.0f, 64.0f, 38.0f },
      { 92.0f, 56.0f, 34.0f },    { 150.0f, 122.0f, 90.0f } }
};

nomen structura {
     StatuaStructor* structor;
               Sors  figura;
                s32  clara;
                s32  obscura;
                s32  spica;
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
        constans f32* pondera,
                 f32  tremula)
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
        1.0f, tremula);
    redde materia;
}

interior StereometriaVector
_directio (
    f32 versus,
    f32 elevatio)
{
    f32 planum = (f32)cos((f64)elevatio);

    redde stereometria_vector(planum * (f32)cos((f64)versus),
        (f32)sin((f64)elevatio), planum * (f32)sin((f64)versus));
}

/* ventus directionem ad +x trahit, longitudine servata */
interior StereometriaVector
_vento_flectere (
    StereometriaVector directio,
                   f32 vis)
{
    f32 longa;

    directio.x += vis;
    longa = (f32)sqrt((f64)(directio.x * directio.x
        + directio.y * directio.y + directio.z * directio.z));
    si (longa < 0.0001f)
    {
        redde stereometria_vector(0.0f, 1.0f, 0.0f);
    }
    redde stereometria_scalare(directio, 1.0f / longa);
}

/* folium unum: lamina in arcu, apex acutus. Pars ima elevatione data
 * exit, quaeque sequens magis cadit */
interior vacuum
_folium_struere (
                  Opus* o,
                   s32  materia,
    StereometriaVector  origo,
                   f32  versus,
                   f32  elevatio,
                   f32  lapsus,
                   f32  longitudo,
                   f32  latitudo,
                   f32  ventus)
{
    StereometriaVector transversum = stereometria_vector(
        -(f32)sin((f64)versus), 0.0f, (f32)cos((f64)versus));
    StereometriaVector punctum = origo;
                   i32 k;

    per (k = ZEPHYRUM; k < FOLII_PARTES; k++)
    {
        f32 p0 = (f32)k / (f32)FOLII_PARTES;
        f32 p1 = (f32)(k + I) / (f32)FOLII_PARTES;
        f32 l0 = latitudo * 0.5f * (1.0f - p0 * p0);
        f32 l1 = latitudo * 0.5f * (1.0f - p1 * p1);

        StereometriaVector gressus = stereometria_scalare(
            _vento_flectere(_directio(versus, elevatio - lapsus * p0),
                ventus * p1), longitudo / (f32)FOLII_PARTES);
        StereometriaVector sequens = stereometria_addere(punctum,
            gressus);
        StereometriaVector intus = stereometria_addere(punctum,
            stereometria_vector(gressus.x * 0.5f,
                gressus.y * 0.5f - 1.0f, gressus.z * 0.5f));
        StereometriaVector a = stereometria_addere(punctum,
            stereometria_scalare(transversum, l0));
        StereometriaVector b = stereometria_addere(punctum,
            stereometria_scalare(transversum, -l0));

        si (k + I == FOLII_PARTES)
        {
            statua_structor_triangulum(o->structor, materia, a, b,
                sequens, intus, NIHIL);
        }
        alioquin
        {
            StereometriaVector c = stereometria_addere(sequens,
                stereometria_scalare(transversum, l1));
            StereometriaVector d = stereometria_addere(sequens,
                stereometria_scalare(transversum, -l1));

            statua_structor_triangulum(o->structor, materia, a, b, c,
                intus, NIHIL);
            statua_structor_triangulum(o->structor, materia, b, d, c,
                intus, NIHIL);
        }
        punctum = sequens;
    }
}

/* culmus cum spica: virga recta, vento inclinata; clava typhae
 * cylindrus est cum virga tenui supra */
interior vacuum
_spicam_struere (
                Opus* o,
    constans Species* species,
  StereometriaVector  origo,
                 f32  versus,
                 f32  longitudo,
                 f32  ventus)
{
    StereometriaVector d = _vento_flectere(
        _directio(versus, 84.0f * GRADUS_IN_RADIOS), ventus * 0.5f);
    f32 crassa = species->clava ? 0.022f : 0.008f;

    StereometriaVector collum = stereometria_addere(origo,
        stereometria_scalare(d, longitudo
            * (species->clava ? 0.80f : 0.74f)));
    StereometriaVector caput = stereometria_addere(origo,
        stereometria_scalare(d, longitudo
            * (species->clava ? 0.93f : 0.82f)));
    StereometriaVector apex = stereometria_addere(origo,
        stereometria_scalare(d, longitudo));

    statua_structor_tubus(o->structor, o->obscura, origo, crassa,
        collum, crassa * 0.8f, III, 0.0f, 1.0f, FALSUM);
    si (species->clava)
    {
        statua_structor_tubus(o->structor, o->spica, collum, 0.055f,
            caput, 0.055f, VI, 0.0f, 1.0f, VERUM);
        statua_structor_tubus(o->structor, o->spica, collum, 0.055f,
            stereometria_addere(collum,
                stereometria_scalare(d, -0.03f)), 0.0f, VI, 0.0f,
            1.0f, FALSUM);
        statua_structor_tubus(o->structor, o->obscura, caput, 0.012f,
            apex, 0.0f, III, 0.0f, 1.0f, FALSUM);
    }
    alioquin
    {
        /* fusus tenuis: ad medium crescit, deinde acuitur */
        statua_structor_tubus(o->structor, o->spica, collum, 0.008f,
            caput, 0.018f, IV, 0.0f, 0.5f, FALSUM);
        statua_structor_tubus(o->structor, o->spica, caput, 0.018f,
            apex, 0.0f, IV, 0.5f, 1.0f, FALSUM);
    }
}

interior Statua*
_herbam_gignere (
           constans Species* species,
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    constans f32* v = petitio->valores;
            Opus  o;
             f32  pondera[IV];
             f32  diffusio = species->diffusio * v[PAR_DIFFUSIO];
             f32  lapsus    = species->lapsus * v[PAR_ARCUS]
                 * GRADUS_IN_RADIOS;
             i32 folia    = (i32)(v[PAR_FOLIA] + 0.5f);
             i32 spicae   = (i32)((f32)species->spicae
                 * v[PAR_SPICAE] + 0.5f);
             i32 k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.structor = statua_structor_creare(piscina);
    si (!o.structor)
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    o.clara    = _materiam_temporis(o.structor, species->clara,
        pondera, 0.4f);
    o.obscura  = _materiam_temporis(o.structor, species->obscura,
        pondera, 0.4f);
    o.spica    = _materiam_temporis(o.structor, species->spica,
        pondera, 0.0f);
    sors_seminare(&o.figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);

    per (k = ZEPHYRUM; k < folia; k++)
    {
        /* gyrus aureus: folia circa radicem aequaliter spargit */
        f32 versus = (f32)k * 2.39996f
            + _inter(&o.figura, -0.4f, 0.4f);
        f32 pars    = (f32)sqrt((f64)(((f32)k + 0.5f) / (f32)folia));
        f32 radius  = diffusio * pars;
        f32 longa  = species->altitudo * v[PAR_ALTITUDO]
            * _inter(&o.figura, 0.70f, 1.05f);
        /* folia extrema magis patent */
        f32 elevatio = (species->elevatio - 22.0f * pars
            * _inter(&o.figura, 0.3f, 1.0f)) * GRADUS_IN_RADIOS;
        /* fortuita singula per sententiam: ordo argumentorum in C
         * liber est, et herba in alia machina alia fieret */
        f32 lata   = species->latitudo * v[PAR_LATITUDO]
            * _inter(&o.figura, 0.8f, 1.2f);
        f32 flexus = lapsus * _inter(&o.figura, 0.6f, 1.2f);

        _folium_struere(&o, (k & I) ? o.obscura : o.clara,
            stereometria_vector(radius * (f32)cos((f64)versus),
                -species->pes, radius * (f32)sin((f64)versus)),
            versus, elevatio, flexus, longa, lata, v[PAR_VENTUS]);
    }
    per (k = ZEPHYRUM; k < spicae; k++)
    {
        f32 versus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
        f32 radius = diffusio * _inter(&o.figura, 0.0f, 0.7f);

        _spicam_struere(&o, species,
            stereometria_vector(radius * (f32)cos((f64)versus),
                -species->pes, radius * (f32)sin((f64)versus)),
            versus, species->altitudo * v[PAR_ALTITUDO]
                * _inter(&o.figura, 0.92f, 1.10f), v[PAR_VENTUS]);
    }
    redde statua_structor_finire(o.structor);
}

interior Statua*
_ammophilam_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _herbam_gignere(&AMMOPHILA, petitio, piscina);
}

interior Statua*
_typham_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _herbam_gignere(&TYPHA, petitio, piscina);
}

constans Genitor*
genitor_ammophila (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "ammophila", "dune grass (American beachgrass)",
        PARAMETRA_AMMOPHILAE, PARAMETRA, _ammophilam_gignere, NIHIL,
        NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_typha (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "typha", "cattail reeds", PARAMETRA_TYPHAE, PARAMETRA,
        _typham_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}
