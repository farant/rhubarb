/* oppidum_supellex_statua.h - formae rerum minorum (oppidum_supellex.h):
 * simplices, coloribus planis */
#ifndef OPPIDUM_SUPELLEX_STATUA_H
#define OPPIDUM_SUPELLEX_STATUA_H

/* <aedilis corpus="lib/oppidum_supellex_statua.c"/> */

#include "latina.h"
#include "oppidum_supellex.h"
#include "statua_structor.h"

/* materiae structoris ab hoc additae; -I si deficit, aliter index
 * primae */
s32
oppidum_supellectilis_colores (
    StatuaStructor* s);

/*
 * oppidum_rem_pingere - res una in axibus oppidi, unitatibus mundi
 *
 * @materia: ab oppidum_supellectilis_colores
 * @gressus: aut NIHIL; res in solo stantes capsa obstant
 */
vacuum
oppidum_rem_pingere (
         StatuaStructor* pictura,
                    s32  materia,
         StatuaStructor* gressus,
    constans OppidumRes* e);

#endif /* OPPIDUM_SUPELLEX_STATUA_H */
