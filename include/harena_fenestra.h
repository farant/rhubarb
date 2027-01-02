/* harena_fenestra.h - INITUS harenae: actiones eius et eventus in
 * proscaenio (exemplum: saltator_fenestra.h)
 */
#ifndef HARENA_FENESTRA_H
#define HARENA_FENESTRA_H

/* <aedilis corpus="lib/harena_fenestra.c"/> */

#include "latina.h"
#include "personae_ludi.h"
#include "harena_sedes.h"
#include "ligamina.h"
#include "moderamen_tactile.h"
#include "piscina.h"
#include "proscaenium.h"

/* limites quadri: quod ultra est omittitur (tools/harena.c id
 * nuntiat). Mensum 2026-12-29: plurimae 4229 partes, 2022 locatae */
#define HARENA_FENESTRA_PICTIONES  16384u
#define HARENA_FENESTRA_LOCATAE    8192u

nomen enumeratio {
    HARENA_ACTIO_DEXTRORSUM = ZEPHYRUM,
    HARENA_ACTIO_SINISTRORSUM,
    HARENA_ACTIO_SURSUM,
    HARENA_ACTIO_DEORSUM,
    HARENA_ACTIO_ICTUS,
    HARENA_ACTIO_SALTUS,
    HARENA_ACTIO_FUGA,
    HARENA_ACTIO_IACTUS,
    HARENA_ACTIO_PAUSA,
    HARENA_ACTIO_ITERUM,
    HARENA_ACTIO_PERSONA,        /* alia persona */
    HARENA_ACTIO_TABELLA,        /* numeri mutandi */
    HARENA_ACTIO_ORDINARIUS,     /* in tabella: numerus ad ordinarium */
    HARENA_ACTIO_EXI,
    HARENA_ACTIO_ARBOR,          /* artes glandis */
    HARENA_ACTIO_FAUCES,         /* lusor foramen fit */
    HARENA_ACTIO_TELUM,          /* glans, arcus: proximum */
    HARENA_ACTIO_TELUM_PRIUS,
    HARENA_ACTIO_PERSONA_PRIOR,
    HARENA_ACTIO_PAGINA,         /* in tabella artium: proxima */
    HARENA_ACTIO_PAGINA_PRIOR,
    HARENA_ACTIO_ALTERA,         /* ibidem: servare, omnia reddere */
    HARENA_ACTIO_PERSONA_I,      /* haec et sex sequentes: 1 .. 7 */
    HARENA_ACTIO_PERSONA_ULTIMA = HARENA_ACTIO_PERSONA_I
        + (integer)PERSONAE_LUDI - I,
    HARENA_ACTIO_LUMEN = HARENA_ACTIO_PERSONA_ULTIMA + I,
    HARENA_ACTIO_CLARITAS,       /* lucis: gradus proximus */
    HARENA_ACTIO_ACUMEN,         /* picturae: gradus proximus */
    HARENA_ACTIO_ABITUS,         /* in pausa: ad indicem personarum */
    HARENA_ACTIONES
} HarenaActio;

nomen structura {
    Proscaenium pro;
       Ligamina ligamina;
       Ligamina secunda;         /* lusoris secundi; solum moderamen */
    HarenaSedes sedes;
            b32 socius_licet;    /* vocans: secundus accedere potest */
            b32 accessit;        /* ab ultima lectione */
            b32 abest;           /* moderamen eius modo seiunctum */
            b32 focus_amissus;   /* ab ultima lectione */
            b32 initus;          /* FALSUM: claves negleguntur */
            f32 mus_dextrorsum;  /* -1 .. 1 a medio fenestrae */
            f32 mus_sursum;
            b32 mus_tentus;      /* bulla sinistra */
            b32 mus_ictus;       /* pressa ab ultima lectione */
            b32 mus_motus;       /* item: motus aut pressus */
    ModeramenTactile tactile;    /* digiti in vitro: lusor primus */
            b32 tactus;          /* bullae videntur: digitus ultimus
                                  * tetigit, non clavis aut moderamen */
} HarenaFenestra;

/* ut saltator_fenestra_aperire */
b32
harena_fenestra_aperire (
        HarenaFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus,
                   i32  charta);     /* PictrixOptiones.charta */

/* tabula ligaminum sola: ludus alius fenestram suam habet */
b32
harena_ligamina_initiare (
    Ligamina* l);

/* eventus haurire. FALSUM si fenestra clauditur. Digitus mus non est:
 * @f.tactile eum accipit, cuius bullas vocans ponit (harena_tactus.h) */
b32
harena_fenestra_curare (
    HarenaFenestra* f);

/* lusor secundus abit; moderamen eius iterum primi est */
vacuum
harena_fenestra_socium_dimittere (
    HarenaFenestra* f);

/* baculus dexter, ut supra; claves nihil dant */
vacuum
harena_fenestra_intentum (
    constans HarenaFenestra* f,
                        i32  lusor,
                        f32* dextrorsum,
                        f32* sursum);

/* in SCHIRMO: @dextrorsum et @sursum, -1 .. 1. @lusor: 0 aut I */
vacuum
harena_fenestra_directio (
    constans HarenaFenestra* f,
                        i32  lusor,
                        f32* dextrorsum,
                        f32* sursum);

#endif /* HARENA_FENESTRA_H */
