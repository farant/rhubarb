/* heros_partes.h - PARTES quibus heroes componuntur, per titulum
 *
 * Figura quaeque (vulpes, procyon, fungus, cunicula ...) partes suas
 * hic exponit: caput, truncus, vestis, bracchia, crura, cauda,
 * instrumenta. Animal novum partes undelibet sumit; pictor cum parte
 * sua venit. Omnes in corpore communi scriptae sunt (heros_corpus.h
 * eas ad animal trahit).
 *
 * TITULUS PARTIS locum quoque dicit: in figura una pars una cuiusque
 * tituli est ("procyon.cauda" in loco "vulpes.cauda").
 */
#ifndef HEROS_PARTES_H
#define HEROS_PARTES_H

/* <aedilis corpus="lib/heros_partes.c"/> */

#include "latina.h"
#include "incola_fabrica.h"
#include "stereometria.h"

nomen vacuum (*HerosParsStruens)(
    IncolaFabrica* f);

nomen structura {
     constans character* titulus;
       HerosParsStruens  struere;
                    f32  latus_vestis;  /* heros_motus.h; 0: nihil */
                    s32  articulus;     /* cardo mutandus; -1 */
     StereometriaVector  cardo;
} HerosPars;

nomen structura {
    constans character* titulus;        /* "vulpes" */
          IncolaPictor  pictor;
    constans HerosPars* partes;
                   i32  partium;
} HerosGenus;

/* NIHIL extra fines */
constans HerosGenus*
heros_genus (
    i32 index);

/* @nomina: "vulpes.cauda", non NUL-terminata. Redde: NIHIL si ignota;
 * @genus aut NIHIL */
constans HerosPars*
heros_partem_invenire (
    constans character*  nomina,
                   i32   longitudo,
   constans HerosGenus** genus);

#endif /* HEROS_PARTES_H */
