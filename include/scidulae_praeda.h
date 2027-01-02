/* scidulae_praeda.h - SCIDULAE EX HOSTIBUS: quando hostis victus
 * scidulam verbi relinquat et quomodo ea ad lusorem veniat
 *
 * Motus idem ac glandium (praeda.h): scidula exsilit, in solo iacet, ad
 * lusorem propinquum volat. Sed rara est, ergo NUMQUAM PERIT: post
 * moram undique volat, et si diutius abest, data est.
 *
 * QUAE scidula sit hic nescitur: vocans eam eligit cum capta est, ex
 * eis quae lusori desunt. Ergo nulla bis venit; et cum nihil iam deest
 * (@desunt) nihil cadit.
 *
 * USUS:
 *   scidulae_praedam_incipere(&s, semen);
 *   post gradum pugnae:
 *       scidulae_praedam_gradui(&s, &mores, pugna, gigas, desunt, dt);
 *   capti = scidulae_praedam_tradere(&s);
 */
#ifndef SCIDULAE_PRAEDA_H
#define SCIDULAE_PRAEDA_H

/* <aedilis corpus="lib/scidulae_praeda.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "praeda.h"
#include "pugna.h"
#include "sors.h"

/* partes 0 .. 1 */
nomen structura {
    f32 hostis;         /* hostis solitus victus */
    f32 gigantis;       /* gigas aut dux */
    f32 mora;           /* secundae, deinde undique ad lusorem volat */
} ScidulaePraedaMores;

nomen structura {
    Praeda praeda;
    Praeda prior;       /* ante gradum ultimum */
      Sors sors;
       b32 gigas;       /* eius sors iam iacta */
       s32 tradendae;   /* captae, nondum traditae */
} ScidulaePraeda;

ScidulaePraedaMores
scidulae_praedae_mores_ordinarii (vacuum);

/* modulum "scidulae" instituere et @mores (ordinarios) ligare */
b32
scidulae_praedae_constitutio_instituere (
            Constitutio* tabula,
    ScidulaePraedaMores* mores,
       ConstitutioCausa* causa);

vacuum
scidulae_praedam_incipere (
    ScidulaePraeda* s,
               i64  semen);

/* post pugna_gradi. @gigas: III numeri, ubi gigas victus iaceat, quamdiu
 * victus est; aliter NIHIL. @cadunt: FALSUM: nihil novi cadit (ludi a
 * latere). @desunt: quot scidulae lusori desint */
vacuum
scidulae_praedam_gradui (
                 ScidulaePraeda* s,
    constans ScidulaePraedaMores* mores,
                 constans Pugna* pugna,
                   constans f32* gigas,
                            b32  cadunt,
                            i32  desunt,
                            f32  dt);

/* locus mutatur: quae iacent aut volant datae sunt */
vacuum
scidulae_praedam_colligere (
    ScidulaePraeda* s);

/* Redde: quot captae sint ex quo ultimum rogatum est */
s32
scidulae_praedam_tradere (
    ScidulaePraeda* s);

#endif /* SCIDULAE_PRAEDA_H */
