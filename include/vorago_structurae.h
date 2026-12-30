/* vorago_structurae.h - formae VORAGINIS ex partibus (compages.h):
 * arbor cum coma, et quidquid una capsa non est. Vocans per
 * vorago_formae.h petit; hic una tabula est, nomen et structor.
 *
 * Mensurae ad magnitudinem I verae sunt (metra); origo medium imi. Quod
 * in altero stat in campo y suum habet: altitudines infra dicuntur.
 *
 *   malus    arbor pomifera, 3.1 alta
 */

#ifndef VORAGO_STRUCTURAE_H
#define VORAGO_STRUCTURAE_H

/* <aedilis corpus="lib/vorago_structurae.c"/> */

#include "latina.h"
#include "piscina.h"
#include "vorago_formae.h"

/* FALSUM si nomen ignotum aut memoria deficit */
b32
vorago_structuram_struere (
    constans character* titulus,
           VoragoForma* forma,
               Piscina* piscina);

/* NIHIL post ultimum */
constans character*
vorago_structurae_titulus (
    i32 k);

#endif /* VORAGO_STRUCTURAE_H */
