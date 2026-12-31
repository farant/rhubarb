/* ambulator_fumaria.h - FUMARIA OPPIDI: quae domus qua hora fumet
 *
 * Officina quae ignem habet per caminum domus suae fumat dum viget
 * (munia_ignis); ceterae domus secundum focum suum (munia_focus).
 *
 * USUS:
 *   ambulator_fumaria_parare(&f, piscina, &locus, munia);
 *   quoque quadro:
 *     ambulator_fumaria_curare(&f, hora, x, z, ventus, ms);
 *     n = fumarium_vapores(&f.fumarium, vapores, capacitas);
 */
#ifndef AMBULATOR_FUMARIA_H
#define AMBULATOR_FUMARIA_H

/* <aedilis corpus="lib/ambulator_fumaria.c"/> */

#include "latina.h"
#include "fumarium.h"
#include "oppidum_locus.h"
#include "oppidum_munia.h"
#include "piscina.h"

nomen structura {
                Fumarium  fumarium;
            FumariumFons* fontes;
                     s32* loci;        /* in munia->loci; -I: domus sola */
                     i32* semina;
                     i32  numerus;     /* 0: oppidum nullum */
    constans OppidumMunia* munia;
} AmbulatorFumaria;

/* @munia: vivat; eius .viget quoque quadro legitur. NIHIL: domus solae.
 * FALSUM: camini aut memoria desunt */
b32
ambulator_fumaria_parare (
         AmbulatorFumaria* f,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia);

/* @hora: 0 .. XXIV. VERUM si fumus vivit */
b32
ambulator_fumaria_curare (
    AmbulatorFumaria* f,
                 f32  hora,
                 f32  x,
                 f32  z,
                 f32  ventus,
                 s64  ms);

#endif /* AMBULATOR_FUMARIA_H */
