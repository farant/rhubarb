/* oppidum_facies.h - FENESTRAE facierum domus ut data: et statua et
 * regulae rerum (apparatus.h) easdem legunt. Ianua: oppidum_rete.h */
#ifndef OPPIDUM_FACIES_H
#define OPPIDUM_FACIES_H

/* <aedilis corpus="lib/oppidum_facies.c"/> */

#include "latina.h"
#include "oppidum.h"

#define OPPIDUM_FENESTRAE_MAXIMAE    LXIV
#define OPPIDUM_FENESTRAE_LATITUDO   LIV     /* 0.85 */

nomen structura {
    s32 pars;            /* 0 .. FIXUS_UNUM ab angulo sinistro */
    s32 x;
    s32 z;
    s32 imum;
    s32 altitudo;
    b32 valvae;
} OppidumFenestra;

/*
 * oppidum_fenestras_legere - domus (OPPIDUM_DOMUS) facies una
 *
 * @superior: facies ad viam superiorem
 * @fenestrae: OPPIDUM_FENESTRAE_MAXIMAE capit
 *
 * Fenestrae sub arcu et in parte occupata (Oppidum.occupata) absunt.
 *
 * Redde: numerus
 */
s32
oppidum_fenestras_legere (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
               OppidumFenestra* fenestrae);

#endif /* OPPIDUM_FACIES_H */
