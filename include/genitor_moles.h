/*
 * genitor_moles.h - moles recta pro genitoribus qui materiam in
 * forma simplici monstrant (genitor_lapis.h, genitor_granitum.h)
 *
 * Moles latitudo x altitudo x crassitudo circa originem, pes
 * GENITOR_MOLES_SUB_HUMO sub humo, quinque facies (fundus deest).
 * Coordinatae texturae ex LOCO MUNDI: in latere u secundum x + z et
 * v deorsum secundum altitudinem, in summo u secundum x et v
 * secundum z; tegula una 'tegula' unitates lata.
 */

#ifndef GENITOR_MOLES_H
#define GENITOR_MOLES_H

/* <aedilis corpus="lib/genitor_moles.c"/> */

#include "latina.h"
#include "statua_structor.h"

#define GENITOR_MOLES_SUB_HUMO  0.5f

/* decem triangula materiae datae addit. Structor NIHIL aut tegula
 * non positiva: nihil fit */
vacuum
genitor_moles_addere (
    StatuaStructor* s,
               s32  materia,
               f32  latitudo,
               f32  altitudo,
               f32  crassitudo,
               f32  tegula);

#endif /* GENITOR_MOLES_H */
