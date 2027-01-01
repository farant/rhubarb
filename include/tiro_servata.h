/* tiro_servata.h - TIRO: quid ludus de progressu meminerit
 *
 * Pons inter progressum ludi et plagulam servati (ludus_servatus.h).
 * Campus novus: linea in TiroProgressus, linea in tabula VALORES,
 * linea in legere, linea in scribere (lib/tiro_servata.c). */

#ifndef TIRO_SERVATA_H
#define TIRO_SERVATA_H

/* <aedilis corpus="lib/tiro_servata.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "ludus_servatus.h"
#include "piscina.h"

nomen structura {
    i32 gyrus;      /* quo pergendum est */
    i32 optimus;    /* gyrus summus perfectus */
    i32 lumina;     /* omnia umquam capta */
} TiroProgressus;

nomen structura {
          Piscina* piscina;    /* propria */
      Constitutio* tabula;
    LudusServatus* s;          /* NIHIL: nihil servatur */
} TiroServata;

/* pro loculi_ludi.h */
externus constans LudusServatusForma TIRO_SERVATI_FORMA;

TiroProgressus
tiro_progressus_novus (
    vacuum);

/* plagulam aperire aut creare et @progressum legere. FALSUM: ludus sine
 * servato pergere potest, status causam dicit */
b32
tiro_servata_aperire (
            TiroServata* servata,
     constans character* via,
         TiroProgressus* progressus,
    LudusServatusStatus* status);

/* VERUM quoque si nihil apertum est. @tempus: ms ab epocha */
b32
tiro_servata_scribere (
                TiroServata* servata,
    constans TiroProgressus* progressus,
                        s64  tempus);

/* tutum si non aperta */
vacuum
tiro_servata_claudere (
    TiroServata* servata);

#endif /* TIRO_SERVATA_H */
