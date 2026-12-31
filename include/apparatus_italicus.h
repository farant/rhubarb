/* apparatus_italicus.h - STILUS primus (apparatus.h): oppidum Umbriae.
 * Formae simplices, coloribus planis */
#ifndef APPARATUS_ITALICUS_H
#define APPARATUS_ITALICUS_H

/* <aedilis corpus="lib/apparatus_italicus.c"/> */

#include "latina.h"
#include "apparatus.h"
#include "statua_structor.h"

nomen structura {
    s32 materia;         /* prima in structore picturae */
} ApparatusItalicus;

/*
 * apparatus_italicum_instituere - colores structori addere, stilum
 * parare
 *
 * @datum: vivat quamdiu stilus
 *
 * Structor gressus materiam 0 iam habeat. Redde: FALSUM si deficit
 */
b32
apparatus_italicum_instituere (
       StatuaStructor* pictura,
    ApparatusItalicus* datum,
      ApparatusStilus* stilus);

#endif /* APPARATUS_ITALICUS_H */
