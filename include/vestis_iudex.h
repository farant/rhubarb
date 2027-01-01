/* vestis_iudex.h - VESTIS: crusne per pannum exstet
 *
 * Cutis extra pannum est cum pannus inter os et cutem transit. Hoc
 * ipsum quaeritur: a puncto ossis proximo ad quemque verticem membri.
 * Si os ipsum pannum transit, genu aut crus totum exstat.
 *
 * Omnia in spatio uno: @sedes eo ducunt (statua -> mundus).
 *
 * USUS:
 *   vestis_rete_parare(&r, 2000, piscina);
 *   quoque quadro:
 *     r.triangulorum = ZEPHYRUM;
 *     vestis_rete_addere(&r, velum.statua, ZEPHYRUM, &velum.locatio);
 *     vestis_iudicare(&sceletus, matrices, &locatio, &r, vitia);
 */
#ifndef VESTIS_IUDEX_H
#define VESTIS_IUDEX_H

/* <aedilis corpus="lib/vestis_iudex.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sceletus.h"
#include "statua.h"
#include "stereometria.h"

nomen structura {
    StereometriaVector* puncta;         /* III per triangulum */
                   i32  triangulorum;
                   i32  capacitas;      /* triangula */
} VestisRete;

/* femur, tibia; utrumque latus */
#define VESTIS_MEMBRA  IV

nomen structura {
                   i32 os;              /* SceletusOs */
                   b32 transit;         /* os ipsum per pannum */
                   f32 altum;           /* cutis extra pannum; 0: nihil.
                                         * unitates @sedis */
    StereometriaVector locus;
} VestisVitium;

b32
vestis_rete_parare (
    VestisRete* r,
           i32  triangula,
       Piscina* piscina);

/* superficies @nodi, per @sedem. FALSUM: rete plenum */
b32
vestis_rete_addere (
                    VestisRete* r,
               constans Statua* statua,
                           i32  nodus,
   constans StereometriaMatrix* sedes);

vacuum
vestis_iudicare (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
    constans StereometriaMatrix* sedes,
            constans VestisRete* rete,
                   VestisVitium* vitia);

#endif /* VESTIS_IUDEX_H */
