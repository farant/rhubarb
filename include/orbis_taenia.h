/*
 * orbis_taenia.h - TAENIAE: superficies aquae fluminum ut reticulum
 *
 * Quisque cursus (orbis_flumen.h) fit taenia triangulorum: duo
 * vertices per punctum, ripa ad ripam, ad libram fluminis. Lapsus
 * taenia praeceps est. Numeri puri: pictor (statua_pictrix, membra
 * fluminum_*) copias ex his facit.
 *
 * Finis rivi qui intra flumen maius iacet OMITTITUR: aqua translucida
 * bis picta obscurior esset. Ubi aqua plana (lacus) eandem libram
 * habet, umbrator taeniae per pixelum cedit (flumen.umbrator).
 *
 * Vertex VII f32: x y z mundi; trans cursum (-1 .. 1 in alveo, paulo
 * ultra in margine); via secundum cursum in unitatibus; dimidium;
 * ruina 0 .. 1.
 */

#ifndef ORBIS_TAENIA_H
#define ORBIS_TAENIA_H

/* <aedilis corpus="lib/orbis_taenia.c"/> */

#include "latina.h"
#include "piscina.h"
#include "orbis_flumen.h"

#define ORBIS_TAENIAE_VERTEX  VII     /* f32 per verticem */
/* taenia ultra ripam sub solum exit, ne rima inter aquam et solum
 * per triangula laxiora pateat */
#define ORBIS_TAENIAE_MARGO   0.9f

nomen structura {
    f32* vertices;      /* verticum * ORBIS_TAENIAE_VERTEX */
    i32  verticum;
    i32* indices;
    i32  indicum;
} OrbisTaeniae;

/* NIHIL si argumentum aut memoria deest */
OrbisTaeniae*
orbis_taenias_facere (
                  Piscina* piscina,
    constans OrbisFlumina* flumina);

/* LAPSUS unus: ubi aqua praeceps cadit */
nomen structura {
    f32 x;              /* medium pedis, unitates mundi */
    f32 y;              /* superficies aquae ad pedem */
    f32 z;
    f32 fluxus_x;       /* quo aqua fluit, longitudinis I */
    f32 fluxus_z;
    f32 latitudo;
    f32 altitudo;       /* labrum supra pedem */
    f32 proiectum;      /* a labro ad pedem in plano */
} OrbisLapsus;

/* numerus lapsuum; ex eis primi  in  scribuntur
 * (NIHIL et 0: numerantur soli) */
i32
orbis_lapsus_legere (
    constans OrbisFlumina* flumina,
              OrbisLapsus* lapsus,
                      i32  capacitas);

#endif /* ORBIS_TAENIA_H */
