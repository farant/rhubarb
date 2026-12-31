/* oppidum_cedens.h - DOMUS CEDENTES: cum domus inter oculum et personam
 * stat, tota evanescit (supra solum clivi sui), ne persona per foramen
 * in tecto spectetur. Vis cuiusque domus lente crescit et decrescit:
 * nihil uno quadro apparet aut abest
 *
 * USUS (per quadrum):
 *   oppidum_cedentes_curare(&c, &locus, &solum, oculus, corpus,
 *       altitudo, secundae);
 *   per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
 *       si (oppidum_cedentem_describere(&c, &locus, k, anguli, planum))
 *           StatuaPictrixLux.cedentes[k] = ...
 */
#ifndef OPPIDUM_CEDENS_H
#define OPPIDUM_CEDENS_H

/* <aedilis corpus="lib/oppidum_cedens.c"/> */

#include "latina.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "oppidum_locus.h"
#include "stereometria.h"

#define OPPIDUM_CEDENTES        III
#define OPPIDUM_CEDENTIS_ORTUS  0.22f   /* secundae ad evanescendum */
#define OPPIDUM_CEDENTIS_REDITUS 0.35f

/* nullata: vacua */
nomen structura {
    s32 indices[OPPIDUM_CEDENTES];   /* in aedificiis; vis 0: vacat */
    f32 vires[OPPIDUM_CEDENTES];     /* 0 .. 1 */
    f32 ceterum;                     /* 0 .. 1: quod non domus est (arcus,
                                      * murus) tegit: foramen */
    f32 motus[VI];                   /* unitates per s: oculi (xyz),
                                      * personae (xyz), lenita */
    f32 priora[VI];                  /* loci quadri prioris */
    b32 notus;                       /* priora valent */
} OppidumCedentes;

/* @oculus, @corpus in mundo. Domus cui persona insistit numquam cedit.
 * Etiam domus quae mox teget (motu oculi praedicto) iam evanescere
 * incipit: ubi in conspectum venit, iam abest */
vacuum
oppidum_cedentes_curare (
          OppidumCedentes* c,
    constans OppidumLocus* locus,
     constans MundusSolum* solum,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  altitudo,
                      f32  secundae);

/* vestigium domus in mundo, subgrundis auctum: x z angulorum quattuor
 * (circuitus positivus: x ad z), et planum imum: y = p[0] x + p[1] z
 * + p[2]. Redde: FALSUM si locus vacat */
b32
oppidum_cedentem_describere (
    constans OppidumCedentes* c,
       constans OppidumLocus* locus,
                         i32  k,
                         f32* anguli,
                         f32* planum);

#endif /* OPPIDUM_CEDENS_H */
