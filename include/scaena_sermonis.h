/* scaena_sermonis.h - SCAENA SERMONIS: ludus stat, aliquis intrat et in
 * tabula magna loquitur, lusor premit et pergit
 *
 * Status tantum: quis nunc loquatur, quot litterae iam appareant, quam
 * obscurum sit quod circa est. Pictura: scaena_sermonis_tabula.h.
 * Imaginem loquentis vocans ponit ('quis' numerus eius est).
 *
 * PHASES: INTRAT (vocans loquentem adducit, tum
 * scaena_sermonis_incitare), LOQUITUR, EXIT, NULLA. Premens: linea
 * tota apparet; iterum: linea proxima. Omittens: finis statim. Bullae ab
 * initio tentae nihil faciunt.
 *
 * Nullos monstratores tenet: copiari potest. Eadem voluntates eundem
 * cursum dant.
 *
 * USUS:
 *   scaena_sermonis_incipere(&s);
 *   scaena_sermonis_addere(&s, quis, "Fox", "I'm here!", "");
 *   quoque gradu:
 *     scaena_sermonis_gradi(&s, pergit, omittit);
 *     si (scaena_sermonis_agitur(&s)) { mundus stat; }
 */
#ifndef SCAENA_SERMONIS_H
#define SCAENA_SERMONIS_H

/* <aedilis corpus="lib/scaena_sermonis.c"/> */

#include "latina.h"

#define SCAENAE_SERMONIS_PARTES     VI
#define SCAENAE_SERMONIS_LITTERAE   CC
#define SCAENAE_SERMONIS_TITULUS    XXXII
#define SCAENAE_SERMONIS_APERITUR   X     /* gradus */

nomen enumeratio {
    SCAENA_SERMONIS_NULLA = ZEPHYRUM,
    SCAENA_SERMONIS_INTRAT,
    SCAENA_SERMONIS_LOQUITUR,
    SCAENA_SERMONIS_EXIT
} ScaenaSermonisPhasis;

nomen structura {
          i32 quis;                                 /* vocantis */
    character titulus[SCAENAE_SERMONIS_TITULUS];
    character textus[SCAENAE_SERMONIS_LITTERAE];
    character additum[SCAENAE_SERMONIS_LITTERAE];   /* sub textu, cum is
                                                     * totus dictus
                                                     * est */
} ScaenaSermonisPars;

nomen structura {
    ScaenaSermonisPhasis phasis;
                     i32 gradus;      /* phasis */
                     i32 partium;
                     i32 currens;
                     i32 dicti;       /* gradus partis currentis */
                     i32 litterae;    /* textus iam apparentes */
                     b32 prior_pergit;
                     b32 prior_omittit;
      ScaenaSermonisPars partes[SCAENAE_SERMONIS_PARTES];
} ScaenaSermonis;

/* vacua, INTRAT */
vacuum
scaena_sermonis_incipere (
    ScaenaSermonis* s);

/* longiora praeciduntur; @additum "" licet. FALSUM: plena */
b32
scaena_sermonis_addere (
        ScaenaSermonis* s,
                   i32  quis,
    constans character* titulus,
    constans character* textus,
    constans character* additum);

/* qui intrabat adest: INTRAT in LOQUITUR vertitur */
vacuum
scaena_sermonis_incitare (
    ScaenaSermonis* s);

/* @pergit, @omittit: bullae TENTAE. Premens in INTRAT quoque ad
 * sermonem transit */
vacuum
scaena_sermonis_gradi (
    ScaenaSermonis* s,
               b32  pergit,
               b32  omittit);

vacuum
scaena_sermonis_omittere (
    ScaenaSermonis* s);

b32
scaena_sermonis_agitur (
    constans ScaenaSermonis* s);

/* pars quae nunc in tabula stat; NIHIL: tabula clausa */
constans ScaenaSermonisPars*
scaena_sermonis_pars (
    constans ScaenaSermonis* s);

/* linea currens tota apparet */
b32
scaena_sermonis_finita (
    constans ScaenaSermonis* s);

/* litterae nunc accedunt: os movetur */
b32
scaena_sermonis_loquitur (
    constans ScaenaSermonis* s);

/* quantum tabula aperta sit, 0 .. 1; eadem tenebrarum vis */
f32
scaena_sermonis_apertio (
    constans ScaenaSermonis* s);

/* pro ludo sine homine: premere cum linea satis lecta est */
b32
scaena_sermonis_automaton (
    constans ScaenaSermonis* s);

i32
scaena_sermonis_signatura (
    constans ScaenaSermonis* s);

#endif /* SCAENA_SERMONIS_H */
