/*
 * ignis.h - IGNIS: res quae accensae ardent et deinde explodunt
 *
 * Quaeque res corpus mundi est (dolium, granata). Accensa per gradus
 * numeratos ardet, deinde vim effundit (corpora_vis.h) et tollitur.
 * Vis aliam rem attingens eam accendit, mora brevi: catena per gradus
 * serpit, numquam tota gradu uno.
 *
 * ORDO CERTUS: gradu uno res ordine indicum explodunt. Quod vis hoc
 * gradu accendit gradu proximo demum numerari incipit; ergo nihil se
 * ipsum vocat, quamvis longa catena sit.
 *
 * DAMNUM modulus nescit: seriem tactorum tradit, ludus per regulas
 * suas laedit.
 *
 * USUS:
 *   mores = ignis_mores_ordinarii();
 *   ignis_ponere(&ignes[k], corpus);
 *   ignis_accendere(&ignes[k], mores.mora);
 *   quoque gradu, post corpora_gradi:
 *     n = ignes_gradi(ignes, numerus, mundus, &mores, metae, metarum,
 *         tacti, TACTI, explosiones);
 *     per (k = ZEPHYRUM; k < n; k++)
 *       tacti[explosiones[k].primus ...] : explosiones[k].tactorum
 */

#ifndef IGNIS_H
#define IGNIS_H

/* <aedilis corpus="lib/ignis.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_vis.h"
#include "stereometria.h"

nomen structura {
    i32 mora;                /* gradus ab accensu ludi */
    i32 mora_catenae;        /* ab accensu per vim, >= I */
    f32 limen;               /* pars vis minima quae accendit */
    f32 radius;              /* cetera: corpora_vis.h */
    f32 impulsus;
    f32 margo;
    f32 sursum;
    f32 celeritas_maxima;
} IgnisMores;

nomen enumeratio {
    IGNIS_STAT = ZEPHYRUM,
    IGNIS_ARDET,
    IGNIS_ABEST              /* explosit aut corpus sublatum est */
} IgnisStatus;

nomen structura {
      CorporaManubrium corpus;
           IgnisStatus status;
                   i32 mora;        /* gradus residui dum ardet */
                   i32 mora_tota;   /* cum accensum est: picturae */
} Ignis;

nomen structura {
                   i32 ignis;       /* index */
    StereometriaVector locus;
                   i32 primus;      /* in serie tactorum */
                   i32 tactorum;    /* quot scripti */
                   i32 omissi;      /* capacitas defuit: pulsi sunt,
                                       non scripti */
} IgnisExplosio;

/* mora II secundarum, catena X graduum, radius 3.5, impulsus 700 */
IgnisMores
ignis_mores_ordinarii (vacuum);

vacuum
ignis_ponere (
               Ignis* ignis,
    CorporaManubrium  corpus);

/* Quod iam ardet citius explodit, numquam tardius. @mora ZEPHYRUM:
 * gradu proximo. FALSUM si abest */
b32
ignis_accendere (
    Ignis* ignis,
      i32  mora);

/* 0 (modo accensum) .. 1 (explodit); 0 si non ardet: picturae */
f32
ignis_pars (
    constans Ignis* ignis);

/*
 * ignes_gradi - gradus unus omnium, inter gradus mundi
 *
 * @metae: corpora_vis.h
 * @tacti: series communis omnium explosionum, @capacitate summa
 * @explosiones: tot quot @numerus
 *
 * Redde: quot hoc gradu exploserint
 */
i32
ignes_gradi (
                  Ignis* ignes,
                    i32  numerus,
          CorporaMundus* mundus,
    constans IgnisMores* mores,
   constans CorporaMeta* metae,
                    i32  metarum,
       CorporaVisTactus* tacti,
                    i32  capacitas,
          IgnisExplosio* explosiones);

#endif /* IGNIS_H */
