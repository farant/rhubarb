/* bibliotheca_rerum.h - BIBLIOTHECA RERUM: ubi plagula rei (statua,
 * sonus, volumen) sit, quae in git non est
 *
 * Res extra repositorium iacent, in directorio uno quod omnes arbores
 * operis (worktrees) communicant:
 *
 *   RADIX/assets__communia/...    res quibus ludus quivis uti potest
 *   RADIX/assets__<ludus>/...     res ludi unius
 *
 * RADIX ELIGITUR SEMEL, prima quae DATA est:
 *   1. optio initii (e.g. -res VIA)
 *   2. variabilis ambitus RHUBARB_ASSETS
 *   3. vicina: ../rhubarb-assets iuxta arborem, si existit
 * Radix data (1, 2) quae non existit NON tacite in proximam labitur:
 * 'adest' FALSUM manet, et vocans hoc nuntiat.
 *
 * PLAGULA deinde quaeritur in RADIX/collectio/via, postremo in via
 * VETERI quam vocans dat (hodie build/...): arbor sine bibliotheca
 * sicut antea currit.
 *
 * Bibliotheca haec nullum ludum novit: collectiones et viae a vocante
 * veniunt. Ambitum non legit (vocans lectiones_ambitus vocat), nihil
 * allocat, nihil scribit. Index rerum: bibliotheca_rerum_index.h.
 *
 * USUS:
 *   bibliotheca_rerum_aperire(&b, optio_res, ambitus, NIHIL);
 *   si (bibliotheca_rerum_invenire(&b, BIBLIOTHECA_RERUM_COMMUNIA,
 *       "sonus/ventus.wav", NIHIL, via, magnitudo(via)))
 *       plagulam 'via' aperire
 */
#ifndef BIBLIOTHECA_RERUM_H
#define BIBLIOTHECA_RERUM_H

#include "latina.h"

#define BIBLIOTHECA_RERUM_AMBITUS   "RHUBARB_ASSETS"
#define BIBLIOTHECA_RERUM_VICINA    "../rhubarb-assets"
#define BIBLIOTHECA_RERUM_COMMUNIA  "assets__communia"
#define BIBLIOTHECA_RERUM_VIA_MAXIMA  1024

nomen enumeratio {
    BIBLIOTHECA_RERUM_NULLA = 0,   /* nulla radix data, vicina abest */
    BIBLIOTHECA_RERUM_OPTIO,
    BIBLIOTHECA_RERUM_EX_AMBITU,
    BIBLIOTHECA_RERUM_IUXTA
} BibliothecaRerumOrigo;

nomen structura {
                character radix[BIBLIOTHECA_RERUM_VIA_MAXIMA];
    BibliothecaRerumOrigo origo;
                      b32 adest;   /* radix directorium est */
} BibliothecaRerum;

/* radicem eligere. 'optio' et 'ambitus': NIHIL aut "" = non data;
 * 'vicina' NIHIL = BIBLIOTHECA_RERUM_VICINA. Redde: adest */
b32
bibliotheca_rerum_aperire (
      BibliothecaRerum* bibliotheca,
    constans character* optio,
    constans character* ambitus,
    constans character* vicina);

/* viam plagulae in 'exitus' ponere: RADIX/collectio/via si existit,
 * aliter 'vetus' (via integra, aut NIHIL) si existit. FALSUM: neutra;
 * tum 'exitus' viam ubi res esse debuit fert (ad nuntium), aut "" si
 * nec radix nec vetus data est aut via non capitur */
b32
bibliotheca_rerum_invenire (
    constans BibliothecaRerum* bibliotheca,
           constans character* collectio,
           constans character* via,
           constans character* vetus,
                    character* exitus,
                          i32  mensura);

/* "optio", "ambitus", "vicina", "nulla" */
constans character*
bibliotheca_rerum_originis_titulus (
    BibliothecaRerumOrigo origo);

#endif /* BIBLIOTHECA_RERUM_H */
