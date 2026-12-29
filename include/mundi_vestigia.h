/*
 * mundi_vestigia.h - VESTIGIA mundi generati: friationes quibus duae
 * machinae mundum suum comparant
 *
 * Idem semen eundem mundum in Mac, Linux, Windows dare debet. Hic
 * partes mundi (terra, situs castellorum, castella, arbores ...)
 * gignuntur et numeri earum in friationes colliguntur, una per
 * CLAVEM. Clavis dicit et partem et quid friatum sit: numeri
 * INTEGRI (quid, ubi, quot) seorsum a FLUITANTIBUS, ut appareat utrum
 * res alia nata sit an eadem ultimo bito differat.
 *
 *   castella/anulus/3/muri      integri: loci, ordines, cellulae
 *   castella/anulus/3/consilium fluitantes: anguli et radii
 *
 * Friatio FNV-1a LXIV bitorum est super bita numerorum, ordine
 * octetorum fixo: machina ordinem suum non ostendit.
 *
 * USUS (instrumentum tools/mundi_vestigia.c, porta
 * probationes/probatio_mundi_vestigia.c):
 *   interior vacuum _audire(vacuum* d, constans MundiVestigium* v);
 *   auditor.vestigium = _audire;
 *   (vacuum)mundi_vestigia_computare("terra", &auditor);
 */

#ifndef MUNDI_VESTIGIA_H
#define MUNDI_VESTIGIA_H

/* <aedilis corpus="lib/mundi_vestigia.c"/> */

#include "latina.h"

#define MUNDI_VESTIGII_CLAVIS  LXIV

nomen structura {
    character clavis[MUNDI_VESTIGII_CLAVIS];
          i64 friatio;
          i32 numerus;      /* quot numeri friati */
} MundiVestigium;

/* @valor (aut NIHIL): quisque numerus friatus, bita eius in LXIV
 * extensa; index a 0 in quaque clave. Pro comparatione ubi friationes
 * differunt */
nomen structura {
    vacuum (*vestigium)(
                        vacuum* datum,
       constans MundiVestigium* vestigium);
    vacuum (*valor)(
                    vacuum* datum,
        constans character* clavis,
                       i32  index,
                       i64  bita);
    vacuum* datum;
} MundiVestigiorumAuditor;

/* titulus sectionis (0 ..); NIHIL extra fines */
constans character*
mundi_vestigiorum_sectio (
    i32 index);

/*
 * mundi_vestigia_computare - sectionem gignere et friare
 *
 * @sectio: titulus sectionis; NIHIL = omnes
 *
 * Redde: FALSUM si auditor NIHIL aut sine 'vestigium', sectio
 *        ignota, aut pars mundi gigni non potuit
 */
b32
mundi_vestigia_computare (
                  constans character* sectio,
    constans MundiVestigiorumAuditor* auditor);

#endif /* MUNDI_VESTIGIA_H */
