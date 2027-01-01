/* ambulator_deversoria.h - ubi VIATORES in oppido quiescant, et qua via
 * a fine viae insulae eo perveniant
 *
 * Loca sunt iuxta aream, puteum, tabernam: libera a muris, rebus,
 * stationibus vicanorum, et extra vias quas ambulant. Cuique viatori
 * locus proprius. Via per rete oppidi (oppidum_rete.h) ducitur.
 *
 * Ex consilio oppidi solo computatur: nihil pingitur, nihil servatur.
 *
 * USUS:
 *   ambulator_deversoria_parare(&d, piscina, locus, munia, 296.0f,
 *       1272.0f, XVI);
 *   ambulator_deversorii_locus(&d.loca[k], iter, &situs);
 */
#ifndef AMBULATOR_DEVERSORIA_H
#define AMBULATOR_DEVERSORIA_H

/* <aedilis corpus="lib/ambulator_deversoria.c"/> */

#include "latina.h"
#include "oppidum_locus.h"
#include "oppidum_munia.h"
#include "piscina.h"

#define DEVERSORIA_MAXIMA    XXIV
#define DEVERSORIA_PORTAE    12.0f     /* rete a fine viae */

enumeratio {
    DEVERSORIUM_AREA = 0,
    DEVERSORIUM_TABERNA,
    DEVERSORIUM_PUTEUS,
    DEVERSORIORUM_GENERA
};

/* latus: quantum a media via ad dextram eatur */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 latus;
    f32 iter;            /* unitates a capite */
} DeversoriiPunctum;

nomen structura {
                  s32  genus;          /* DEVERSORIUM_* */
                  s32  punctorum;
    DeversoriiPunctum* puncta;         /* ultimum: locus ipse */
                  f32  longitudo;
                  f32  d_x;            /* quo quiescens spectet */
                  f32  d_z;
} Deversorium;

nomen structura {
            s32 numerus;
    Deversorium loca[DEVERSORIA_MAXIMA];
} AmbulatorDeversoria;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 latus;
} DeversoriiSitus;

/*
 * ambulator_deversoria_parare
 *
 * @munia: NIHIL licet: tum taberna nulla
 * @x, @z: finis viae insulae, mundi
 * @numerus: quot petantur; pauciora licet
 *
 * Redde: FALSUM si argumentum aut memoria deest, aut rete oppidi a fine
 *        viae longius quam DEVERSORIA_PORTAE incipit; loca tum nulla
 */
b32
ambulator_deversoria_parare (
      AmbulatorDeversoria* d,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
                      f32  x,
                      f32  z,
                      s32  numerus);

/* @iter: unitates a capite, ultra fines cogitur. Situs in media via */
vacuum
ambulator_deversorii_locus (
    constans Deversorium* d,
                     f32  iter,
         DeversoriiSitus* situs);

#endif /* AMBULATOR_DEVERSORIA_H */
