/* auris_relatio.h - RELATIO AURIS: analysis in textum, JSON, collatio
 * (spec project-specs/auris-spec.md IV.3, IV.5; planum
 * project-specs/auris-plan.md T4, T8).
 *
 * RELATIO (textus): ordine fixo, uno aspectu legibilis -
 *   caput     fons, duratio, frequentia, canales
 *   summarium linea una per gregem: gradus, sonoritas, involucrum,
 *             bandae, forma, altitudo, stereo (absens in mono)
 *   vitia     linea per vitium, aut "vitia: nulla"
 *   initia    tempora (prima XVI, deinde numerus)
 *   partialia tabula (Hz, dBFS, ratio)
 *   tempus    tabula CRASSA: series ad XL ordines summum aggregata
 *             (sonus brevis: ordo per tabulam), columnae gradus,
 *             centrum, planities, banda dominans, altitudo, initium
 * Numeri finiti semper (fundus -120 ut "-120"); banda AURIS_ABSENS ut
 * "absens". Subtilia in JSON, non in textu (spec VIII).
 *
 * JSON: omnia, resolutione tabulae plena - claves "fons", "summarium",
 * "vitia", "initia", "partialia", "tabulae" (una per tabulam).
 *
 * COLLATIO (A contra B): per gregem valor utriusque, differentia, et
 * VERBA ex limitibus fixis (tabula UNA in auris_relatio.c, quam arcus
 * gradus IV substituet): acutior/obscurior, impetus acrior/mollior,
 * longior/brevior, fortior/lenior, strepentior/purior, altior/
 * humilior N cents, vitia nova aut sublata. Forma diversa (canales,
 * frequentia, duratio) linea propria nominatur, greges tamen
 * conferuntur. A contra A = "nullae differentiae" (limites supra
 * rotundationem).
 *
 * USUS:
 *   ChordaAedificator* t = chorda_aedificator_creare(piscina, M);
 *   auris_relationem_scribere(a, chorda_ex_literis("radius 7", p), t);
 */
/* <aedilis corpus="lib/auris_relatio.c"/> */
#ifndef AURIS_RELATIO_H
#define AURIS_RELATIO_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "auris.h"

/* ordines tabulae temporis in relatione, summum */
#define AURIS_RELATIO_ORDINES_MAXIMI XL

vacuum
auris_relationem_scribere (
     constans AurisAnalysis* analysis,
                     chorda  fons,
          ChordaAedificator* exitus);

/* FALSUM: memoria deest */
b32
auris_json_scribere (
     constans AurisAnalysis* analysis,
                     chorda  fons,
          ChordaAedificator* exitus,
                    Piscina* piscina);

vacuum
auris_conferre (
     constans AurisAnalysis* a,
                     chorda  fons_a,
     constans AurisAnalysis* b,
                     chorda  fons_b,
          ChordaAedificator* exitus);

#endif /* AURIS_RELATIO_H */
