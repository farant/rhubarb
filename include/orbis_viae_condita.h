/* orbis_viae_condita.h - rete viarum computatum ut octeti, ut ludus
 * idem bis non computet.
 *
 * SIGNUM: SHA-1 omnium quae orbis_vias_computare legit (tabulae terrae
 * totae, mores, fines) et versionis computationis. Rete conditum valet
 * solum si signum idem est: terra vel tantulum mutata rete novum poscit.
 * QUI COMPUTATIONEM in orbis_viae.c MUTAT, ut exitus alius fiat,
 * ORBIS_VIARUM_VERSIO augeat (signum illam videre non potest).
 *
 *   orbis_viarum_signum(&terra, &mores, fines, n, signum);
 *   v = orbis_vias_ex_octetis(piscina, plagula, signum);
 *   si (!v) { v = orbis_vias_computare(...);
 *             plagula = orbis_vias_in_octetos(piscina, v, signum); }
 */
#ifndef ORBIS_VIAE_CONDITA_H
#define ORBIS_VIAE_CONDITA_H

/* <aedilis corpus="lib/orbis_viae_condita.c"/> */

#include "latina.h"
#include "chorda.h"
#include "friatio.h"
#include "orbis_viae.h"
#include "piscina.h"

#define ORBIS_VIARUM_VERSIO  1

/* FALSUM: argumentum pravum */
b32
orbis_viarum_signum (
    constans OrbisViarumTerra* terra,
    constans OrbisViarumMores* mores,
    constans OrbisViarumFinis* fines,
                          s32  finium,
                           i8  signum[SHA1_DIGEST_MENSURA]);

/* mensura 0: argumentum pravum aut memoria deest */
chorda
orbis_vias_in_octetos (
               Piscina* piscina,
    constans OrbisViae* viae,
           constans i8* signum);

/* NIHIL: signum aliud, plagula fracta aut truncata, memoria deest.
 * Omnis index intra tabulas suas esse probatur */
OrbisViae*
orbis_vias_ex_octetis (
        Piscina* piscina,
         chorda  octeti,
    constans i8* signum);

#endif /* ORBIS_VIAE_CONDITA_H */
