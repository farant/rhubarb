/*
 * granitum_campus.h - campus mineralium graniti in tribus dimensionibus
 * (project-specs/granitum-plan.md D3, gradus III pars altera;
 * granitum-spec.md sectio 2 et 14.2)
 *
 * Functio pura: (valores familiae, semen petrae, locus in petra) ->
 * color, altitudo, asperitas, apertura. Eadem strata ac tegula plana
 * (granitum_superficies.h) - mineralia, crystalli magni, tonus latus -
 * sed in SPATIO et SINE repetitione: saxum ex petra sectum granum
 * loci sui fert, et saxum vicinum id continuat.
 *
 * LOCUS in partibus pollicis: GRANITUM_CAMPUS_POLLEX (CCLVI) = pollex
 * unus; tres numeri signati. Omnis ratio post parationem integra est
 * (fixus.h): locus idem numeros eosdem in omni machina dat.
 *
 * MENSURA VERA: paratio latitudinem texelli accipit (quantum petrae
 * texellum unum tegit). Granum minus duobus texellis pingi non
 * potest: tum grana duorum texellorum fiunt et discrimen colorum
 * minuitur quantum grana vera minora sunt.
 */

#ifndef GRANITUM_CAMPUS_H
#define GRANITUM_CAMPUS_H

/* <aedilis corpus="lib/granitum_campus.c"/> */

#include "latina.h"
#include "granitum.h"

#define GRANITUM_CAMPUS_POLLEX     CCLVI

/* strata: eadem signa ac granitum_superficies.h */
#define GRANITUM_CAMPUS_MINERALIA  I
#define GRANITUM_CAMPUS_CRYSTALLI  II
#define GRANITUM_CAMPUS_TONUS      IV
#define GRANITUM_CAMPUS_OMNIA      VII

/* ordines crystallorum magnorum (cellula crystallum unum capit) */
#define GRANITUM_CAMPUS_ORDINES    III

nomen structura {
    s32 colores[GRANITUM_MINERALIA_COLORATA][III];
    s32 medius[III];
    s32 asperitas_media;
    s32 limen_obscurum;
    s32 limen_micae;
    s32 limen_quarzi;
    s32 limen_orthoclasii;
    i32 genus;
    s32 granum;             /* latus cellulae grani, partes pollicis */
    s32 granum_magnum;
    s32 granum_minus;
    s32 mixtura;
    s32 discrimen;          /* [0, FIXUS_UNUM] */
    s32 crystallus;         /* latus cellulae crystalli */
    s32 probabilitas;
    s32 ordo;
    b32 orae;
    s32 directio[III];      /* directio communis crystallorum */
    s32 tonus;              /* latus cellulae toni lati */
    s32 pixelum;            /* latitudo texelli, partes pollicis */
    i32 strata;
    i32 semen;
    f32 eminentia;          /* altitudo plena relevi, pollices */
} GranitumCampus;

nomen structura {
    s32 color[III];   /* sRGB, [0, FIXUS_UNUM] */
    s32 altitudo;     /* [0, FIXUS_UNUM] */
    s32 asperitas;    /* 0 speculum, FIXUS_UNUM hebes */
    s32 apertura;     /* FIXUS_UNUM apertum */
} GranitumCampusValor;

/*
 * granitum_campus_parare - campum ex valoribus familiae parare
 *
 * @valores: GRANITUM_PARAMETRA numeri (extra fines coguntur)
 * @semen: semen PETRAE (non rei): idem semen, eadem petra
 * @texellum: pollices petrae per texellum (cogitur in 0.01 .. 24)
 * @strata: GRANITUM_CAMPUS_* coniuncta
 *
 * Redde: FALSUM si valores aut campus NIHIL
 */
b32
granitum_campus_parare (
      constans f32* valores,
               i32  semen,
               f32  texellum,
               i32  strata,
    GranitumCampus* campus);

/*
 * granitum_campus_legere - campum in loco legere
 *
 * @locus: tres numeri, partes pollicis (GRANITUM_CAMPUS_POLLEX)
 *
 * Campus aut locus aut valor NIHIL: nihil fit.
 */
vacuum
granitum_campus_legere (
    constans GranitumCampus* campus,
               constans s32* locus,
        GranitumCampusValor* valor);

/* pollices in partes pollicis (rotundatum; cogitur ne exundet) */
s32
granitum_campus_partes (
    f32 pollices);

#endif /* GRANITUM_CAMPUS_H */
