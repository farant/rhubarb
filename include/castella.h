/*
 * castella.h - castellum dirutum: ubi stat, quae forma humi, qui muri
 * (project-specs/castella-spec.md V; aedificia-spec.md strata 3 et 4)
 *
 * SITUS quinque genera, quodque cum forma humi sua:
 *
 *   ANULUS         collis; margo eius ductus, in cursus rectos
 *                  redactus, turris in quoque angulo, porta inter
 *                  duas turres minores a latere leni
 *   PROMUNTURIUM   lingua rupibus tribus lateribus; murus gravis et
 *                  fossa trans cervicem; saepe murus tenuis in
 *                  margine et turris sola
 *   RUPES          tuber saxi cum pluteo uno; turris sola in summo,
 *                  pluteus muro cinctus
 *   LITUS          planum iuxta aquam; castrum fere quadratum
 *   SPECULA        tumulus parvus; turris una alta rotunda
 *   PROBA          murus rectus cum turri una (ad probandum)
 *
 * castella_struere solum facit, consilia murorum, et quemque murum
 * per muri_struere; ruinam NON agit (muri_incipere et
 * muri_aetatem_agere vocantis sunt). Area (aedificia intra muros)
 * sequetur.
 *
 * Consilium et humus numeris fluitantibus (f64) computantur. Fons:
 * exemplaria/castella/fabrica/muri.js (makeGround, trace, dress,
 * makePlans, build).
 */

#ifndef CASTELLA_H
#define CASTELLA_H

/* <aedilis corpus="lib/castella.c"/> */

#include "latina.h"
#include "muri.h"
#include "piscina.h"

#define CASTELLA_OPERA_MAXIMA  VIII

enumeratio {
    CASTELLA_QUODLIBET = -1,    /* e_x semine eligitur */
    CASTELLA_ANULUS = 0,
    CASTELLA_PROMUNTURIUM,
    CASTELLA_RUPES,
    CASTELLA_LITUS,
    CASTELLA_SPECULA,
    CASTELLA_PROBA
};

/* forma humi situs; campi post genus a castella_solum_parare */
nomen structura {
    s32 genus;
    f64 amplitudo;
    i32 rivus_humi;
    i32 rivus_collis;
    f64 phasis_a;
    f64 phasis_b;
    f64 facilis;        /* angulus accessus lenissimi */
    f64 cosinus;        /* axium (u secundum facilem, v trans) */
    f64 sinus;
    f64 ovalis_b;
    f64 ovalis_c;
    f64 summum;         /* altitudo culminis */
    b32 aqua_adest;
    f64 aqua;
    f64 apex;           /* promunturium: longitudo linguae */
    f64 pluteus;        /* rupes: altitudo plutei */
    f64 radius_tuberis;
    f64 radius_plutei;
    f64 dimidium_a;     /* litus: dimidia latera castri */
    f64 dimidium_b;
} CastellaSolum;

nomen structura {
              s32 genus;       /* CASTELLA_*; QUODLIBET e_x semine */
              i32 semen;
              f64 amplitudo;   /* magnitudo situs (officina: XXXIV) */
    MuriPraecepta muri;        /* semen et facilis hic neglecta */
} CastellaPraecepta;

nomen structura {
    constans character* titulus;        /* "ring", "keep", ... ut in
                                         * officina */
         MuriConsilium  consilium;
         MuriPraecepta  praecepta;      /* huius muri propria */
                 Murus* murus;
} CastellaOpus;

nomen structura {
              s32 genus;
    CastellaSolum solum;
              s32 opera_numerus;
     CastellaOpus opera[CASTELLA_OPERA_MAXIMA];
              b32 porta;
              f64 porta_x;
              f64 porta_z;
} Castellum;

/* praecepta officinae ordinaria: genus QUODLIBET, amplitudo XXXIV */
CastellaPraecepta
castella_praecepta_ordinaria (
    vacuum);

/* genus quod praecepta dant (QUODLIBET e_x semine solutum) */
s32
castella_genus (
    constans CastellaPraecepta* praecepta);

/* nomen generis ut in officina ("ring", "spur", "crag", "shore",
 * "watch", "tower"); NIHIL si ignotum */
constans character*
castella_genus_titulus (
    s32 genus);

/* formam humi parare */
vacuum
castella_solum_parare (
                 CastellaSolum* solum,
    constans CastellaPraecepta* praecepta,
                           s32  genus);

/* altitudo humi situs; datum est CastellaSolum* (forma MuriAltitudo) */
f64
castella_altitudo (
    vacuum* solum,
       f64  x,
       f64  z);

/*
 * castella_struere - castellum totum: solum, consilia, muri
 * (aetas -I).
 *
 * Redde: NIHIL si argumentum NIHIL, genus ignotum, aut murus strui
 *        non potest
 */
Castellum*
castella_struere (
                       Piscina* piscina,
    constans CastellaPraecepta* praecepta);

#endif /* CASTELLA_H */
