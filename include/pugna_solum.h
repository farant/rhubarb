/*
 * pugna_solum.h - PugnaTerra (pugna.h) ex tabula gressus mundi
 * (mundus_solum.h): certamen in collibus, ad aquas, inter arbores
 *
 * USUS:
 *   PugnaSolum s;
 *   pugna_solum_incipere(&s);
 *   pugna_in_terra_incipere(&pugna, &mores, &s.terra, I, semen);
 *   ... ante quemque gradum: s.solum = tabula praesens;
 *
 * REGULAE: qui in solo stat clivum sequitur, nec marginem rupis nec
 * parietem nec aquam transit (ut persona ambulans). Qui in aere est
 * super cellas humiliores volat. Creaturae vadum intrant solum si
 * humilius est quam PUGNA_SOLUM_VADUM. Sine tabula, aut extra eam,
 * nemo movetur.
 *
 * NE MOVEATUR: terra.contextus in structuram ipsam monstrat.
 */

#ifndef PUGNA_SOLUM_H
#define PUGNA_SOLUM_H

/* <aedilis corpus="lib/pugna_solum.c"/> */

#include "latina.h"
#include "mundus_solum.h"
#include "pugna.h"

#define PUGNA_SOLUM_VADUM   0.3f

/* vestigium athletae: latius quam corpus pugnae, idem quod personae
 * ambulantis, ne ambulans postea haereat */
#define PUGNA_SOLUM_ATHLETA 0.5f

nomen structura {
              PugnaTerra  terra;
    constans MundusSolum* solum;     /* vocans scribit; NIHIL: nullum */
} PugnaSolum;

vacuum
pugna_solum_incipere (
    PugnaSolum* s);

/* potestne creatura radii dati in (x, z) stare? *y (aut NIHIL): solum */
b32
pugna_solum_aptum (
    constans PugnaSolum* s,
                    f32  x,
                    f32  z,
                    f32  radius,
                    f32* y);

#endif /* PUGNA_SOLUM_H */
