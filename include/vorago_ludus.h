/* vorago_ludus.h - STATUS VORAGINIS: foramen in prato res devorat
 *
 * Lusor foramen ducit. Res in id cadunt (fauces.h);
 * area foraminis cum volumine devorato crescit, ergo maiora deinde
 * capit. Vinci non potest: ludus finitur cum nihil restat.
 *
 * Gradus LX per secundam. Eadem voluntates eundem statum dant, in omni
 * machina (vorago_ludus_sigillum); nihil hic de pictura aut clavibus.
 *
 * IACTUS (si campus eum habet): res ultima devorata e foramine redit,
 * quo foramen it, et alias deicit; si res alta prope hanc viam est, ad
 * eam.
 * Deinde iterum devoranda est, sed foramen iterum non auget. Numquam
 * necesse est: campus solo ductu perficitur (vorago_mensurae.h).
 *
 * MURI (vorago_murus.h): lapides stantes corpora FIXA sunt et nihil
 * constant. Foramen fundamentum tollit; lapides qui iam non
 * sustinentur ab imo solvuntur, non plures quam VORAGO_LAXATI per
 * gradum: tunc corpora mobilia sunt ut res ceterae.
 *
 * NIHIL EVADIT: foramen in campo manet, sed si res extra campum
 * voluta est, finis cum ea recedit; ergo quidque attingi potest.
 *
 * NIHIL IN ORE HAERET: si res quae per foramen capi potest quattuor
 * secunda super eo pendet (plures se invicem tenent, aut res in ora
 * vehitur), foramen lente dilatatur donec cadat, deinde ad radium suum
 * redit.
 *
 * USUS:
 *   vorago_ludus_creare(&ludus, &campus, NIHIL, piscina);
 *   quoque gradu: vorago_ludus_gradi(&ludus, &voluntas, NIHIL);
 */

#ifndef VORAGO_LUDUS_H
#define VORAGO_LUDUS_H

/* <aedilis corpus="lib/vorago_ludus.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "opifices.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_campus.h"
#include "vorago_grex.h"
#include "vorago_mores.h"

#define VORAGO_GRADUS_PER_SECUNDAM  LX
#define VORAGO_LAXATI               XXIV
#define VORAGO_DT                   (1.0f / 60.0f)

/* -1 .. 1: x dextrorsum, z ad spectatorem */
nomen structura {
    f32 x;
    f32 z;
    b32 iacit;    /* quod ultimum devoratum est, quo foramen it, sursum;
                   * nihil agit si campus iactum non habet */
} VoragoVoluntas;

nomen structura {
              VoragoMores  mores;
    constans VoragoCampus* campus;
            CorporaMundus* mundus;
         CorporaManubrium  corpora[VORAGO_RES_MAXIMAE];
              FaucesCibus  cibi[VORAGO_RES_MAXIMAE];   /* ordo rerum */
                      i32  reliquae;
                       i8  stantes[VORAGO_RES_MAXIMAE];   /* lapis in
                                 * muro, nondum solutus */
                    Murus* muri[VORAGO_MURI_MAXIMI];
                      i32  labentes;    /* lapides qui iam solvi
                                 * debent */
                      i32  ordo[VORAGO_RES_MAXIMAE];   /* res quo
                                 * ordine devoratae sint; eiecta exit */
                      i32 ordinis;
                   Fauces fauces;
                      i32 haerentes[VORAGO_RES_MAXIMAE];
                      f32 hiatus;         /* metra radio addita */
    /* iactus */
                      i32 ultima;         /* res + I; ZEPHYRUM: nulla */
                      i32 iactus_morae;   /* gradus usque ad proximum */
                      f32 iactus_x;       /* quo foramen ultimum iit */
                      f32 iactus_z;
               VoragoGrex grex;
    /* oculus: quo spectet, quam longe */
                      f32  oculus_x;
                      f32  oculus_z;
                      f32  oculus_distantia;
                      i32  gradus;
                      i32  gradus_ludi;    /* a primo motu ad finem */
                      b32  vicit;
                   vacuum* initium;        /* mundus quietus */
         CorporaManubrium  initiales[VORAGO_RES_MAXIMAE];
           memoriae_index  initii_octeti;
} VoragoLudus;

/* @mores: NIHIL = campi. Res ponuntur et quiescere sinuntur;
 * @campus et @piscina vivant dum ludus. FALSUM si memoria deficit aut
 * solidum recusatur */
b32
vorago_ludus_creare (
              VoragoLudus* ludus,
    constans VoragoCampus* campus,
     constans VoragoMores* mores,
                  Piscina* piscina);

/* ab initio */
vacuum
vorago_ludus_incipere (
    VoragoLudus* ludus);

/* Redde: quot res hoc gradu devoratae sint. @opifices: NIHIL = in hoc
 * filo */
i32
vorago_ludus_gradi (
                VoragoLudus* ludus,
    constans VoragoVoluntas* voluntas,
                   Opifices* opifices);

/* ubi nunc sit rei medium, circa quod per foramen cadit */
StereometriaVector
vorago_ludus_rei_locus (
    constans VoragoLudus* ludus,
                     i32  res);

i32
vorago_ludus_sigillum (
    constans VoragoLudus* ludus);

#endif /* VORAGO_LUDUS_H */
