/* arborum_comae.h - COMAE ARBORUM ut corpora mollia: quid volans in
 * frondibus tangat
 *
 * Forma comae ex statua arboris ipsa mensuratur: per altitudinem
 * tabulata, in quoque radius intra quem plerique vertices iacent
 * (ramus unus exstans non numeratur). Coma ergo corpus circa axem est;
 * nihil de speciebus novit. Mensura semel fit et sub statua servatur.
 *
 *   arborum_comae_initiare(&c);
 *   quoque quadro: arborum_comae_colligere(&c, locatae, n, x, z);
 *   si (arborum_comae_tangere(&c, x, y, z, corpus, &normalis, &altum))
 */

#ifndef ARBORUM_COMAE_H
#define ARBORUM_COMAE_H

/* <aedilis corpus="lib/arborum_comae.c"/> */

#include "latina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define ARBORUM_COMAE_TABULATA  XVI
#define ARBORUM_COMAE_FORMAE    CLXXX
#define ARBORUM_COMAE_PROXIMAE  CXXVIII
#define ARBORUM_COMAE_SPATIUM   16.0f   /* unitates circa volantem */

nomen structura {
    constans Statua* statua;
                f32  ima;
                f32  summa;
                /* 0: in tabulato truncus solus aut nihil */
                f32  radii[ARBORUM_COMAE_TABULATA];
                f32  latissima;
} ArborumComaForma;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 scala;
    i32 forma;
} ArborumComaLocata;

nomen structura {
     ArborumComaForma formae[ARBORUM_COMAE_FORMAE];
                  i32 formarum;
                  i32 proxima_forma;  /* plenis: vetustissima cedit */
    ArborumComaLocata locatae[ARBORUM_COMAE_PROXIMAE];
                  i32 locatarum;
} ArborumComae;

vacuum
arborum_comae_initiare (
    ArborumComae* c);

/* @matrices: statua_positura (nodi -> statua). FALSUM: sine
 * verticibus, aut coma nulla, aut frutex humilis */
b32
arborum_comam_metiri (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
               ArborumComaForma* forma);

/* arbores prope (x, z) ex serie; priores obliviscitur */
vacuum
arborum_comae_colligere (
             ArborumComae* c,
    constans StatuaLocata* locatae,
                      i32  numerus,
                      f32  x,
                      f32  z);

/* @corpus: radius tangentis. *normalis: ex coma foras; *altum:
 * quantum intus sit. Ex pluribus altissima */
b32
arborum_comae_tangere (
    constans ArborumComae* c,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  corpus,
       StereometriaVector* normalis,
                      f32* altum);

#endif /* ARBORUM_COMAE_H */
