/* oppidum_apparatus.h - oppidum ut LOCUS regularum (apparatus.h), et
 * res eius cotidianae */
#ifndef OPPIDUM_APPARATUS_H
#define OPPIDUM_APPARATUS_H

/* <aedilis corpus="lib/oppidum_apparatus.c"/> */

#include "latina.h"
#include "apparatus.h"
#include "oppidum.h"
#include "oppidum_rete.h"
#include "piscina.h"

/* semilatitudo viae quae ubique libera manet: duo praetereunt */
#define OPPIDUM_VIA_LIBERA   LXXVII

/*
 * oppidum_locum_describere
 *
 * @rete: viae sine rebus (oppidum_rete_nudum_struere)
 * @exitus: 'o' legit, vivat quamdiu id. paries IV * k + II: facies
 *         inferior aedificii k, IV * k: superior; domus: index aedificii
 *
 * Redde: FALSUM si argumentum NIHIL aut memoria deficit
 */
b32
oppidum_locum_describere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
          ApparatusLocus* exitus);

/* locum describere, regulas currere, puteum addere. @locus: aut NIHIL */
ApparatusPositiones*
oppidum_apparatum_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
          ApparatusLocus* locus);

#endif /* OPPIDUM_APPARATUS_H */
