/*
 * umbratores_conditi.h - umbratores IAM VERSI in disco condantur
 *
 * Compilator umbratorum sex secundas in quoque initio ludi consumit.
 * Hic codex versus sub CLAVE sua conditur et proximo initio legitur.
 *
 * CLAVIS est quicquid codicem mutare potest: interfacies (Direct3D),
 * compilator ipse, optiones, introitus, scopus, FONS TOTUS. Clavis
 * tota in plagula servatur et octetus pro octeto confertur: summa
 * brevis titulum plagulae solum dat, ergo codex vetus aut alienus
 * numquam redditur.
 *
 * NIHIL HIC ERROR EST: plagula quae deest, truncata, corrupta aut
 * illegibilis est respondet FALSUM, et vocator vertit ut sine
 * thesauro. Scriptio per plagulam temporariam et filum_movere fit:
 * duo ludi simul incipientes plagulam dimidiam numquam vident.
 *
 * PURUM: nihil de machina graphica scit.
 *
 * USUS:
 *   si (!umbratores_conditi_legere("build/umbratores", partes, n,
 *       piscina, &codex))
 *   {
 *       codicem vertere;
 *       umbratores_conditi_scribere("build/umbratores", pid,
 *           partes, n, codex);
 *   }
 */

#ifndef UMBRATORES_CONDITI_H
#define UMBRATORES_CONDITI_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/umbratores_conditi.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

/* Codicem quaerere. @sedes NIHIL: thesaurus clausus, FALSUM.
 * @partes: clavis per partes (ordo valet); fines partium quoque ad
 * clavem pertinent. *codex in @piscina iacet */
b32
umbratores_conditi_legere (
    constans character* sedes,
       constans chorda* partes,
                   i32  numerus,
               Piscina* piscina,
                chorda* codex);

/* Codicem condere; @sedes creatur si deest. @signum: numerus
 * processus, ne duo processus plagulam temporariam eandem scribant.
 * FALSUM si condi non potest (sedes lectioni sola): neglegendum */
b32
umbratores_conditi_scribere (
    constans character* sedes,
                   i32  signum,
       constans chorda* partes,
                   i32  numerus,
                chorda  codex);

#endif /* UMBRATORES_CONDITI_H */
