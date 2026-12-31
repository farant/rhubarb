/* harena_vorago_scaena.h - SCAENA VORAGINIS: mundus corporum unus cum
 * foramine et rebus suis (mensa, camera, aula)
 *
 * USUS:
 *   scaena.res, scaena.numerus implentur (harena_vorago_campus.h);
 *   harena_scaena_incipere (&s, piscina);
 *   harena_scaena_murum_addere (&s, ...);     quot opus est
 *   harena_scaena_componere (&s);             res ponuntur, quiescunt
 *   fauces_incipere (&s.fauces, ...);
 *   gradu quoque: harena_scaena_agere (&s, indices)
 *
 * Creaturae (LIMAX, SPORA) corpus non habent donec cadunt.
 */
#ifndef HARENA_VORAGO_SCAENA_H
#define HARENA_VORAGO_SCAENA_H

/* <aedilis corpus="lib/harena_vorago_scaena.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "harena_vorago_campus.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"

nomen structura {
       CorporaMundus* mundus;
              Fauces  fauces;
           HarenaRes  res[HARENA_VORAGO_RES];
    CorporaManubrium  corpora[HARENA_VORAGO_RES]; /* creaturae: post
                                                   * casum demum */
         FaucesCibus cibi[HARENA_VORAGO_RES];
                 b32 devorata[HARENA_VORAGO_RES];
                 i32 creaturae[HARENA_VORAGO_RES]; /* index in pugna */
                 i32 numerus;
                 i32 reliquae;
} HarenaVoragoScaena;

/* quae hoc gradu devorata sint */
nomen structura {
    i32 numerus;
    i32 nummi;
    f32 maxima;                   /* latitudo maximae */
    i32 indices[HARENA_VORAGO_RES];
} HarenaDevoratio;

/* mundus vacuus, solum in 0 */
b32
harena_scaena_incipere (
    HarenaVoragoScaena* s,
               Piscina* piscina);

/* murus altus non visus, intra quem n . p >= d est; (n_x, n_z) unitas */
b32
harena_scaena_planum_addere (
    HarenaVoragoScaena* s,
                   f32  n_x,
                   f32  n_z,
                   f32  d);

/* capsa fixa alta non visa */
b32
harena_scaena_murum_addere (
    HarenaVoragoScaena* s,
                   f32  minimum_x,
                   f32  maximum_x,
                   f32  minimum_z,
                   f32  maximum_z);

/* corpus rei @k in loco eius */
b32
harena_scaena_rem_ponere (
    HarenaVoragoScaena* s,
                   i32  k);

/* res omnes, donec quiescunt */
b32
harena_scaena_componere (
    HarenaVoragoScaena* s);

vacuum
harena_scaena_agere (
    HarenaVoragoScaena* s,
       HarenaDevoratio* d);

/* CREATURAE PUGNAE. Omnes scaenae in pugnam addere: vagantur, neminem
 * oppugnant */
vacuum
harena_scaena_creaturas_addere (
    HarenaVoragoScaena* s,
                 Pugna* p,
   constans PugnaMores* mores);

/* post pugna_gradi et harena_scaena_agere: fugiunt, cadunt, abeunt.
 * Fines: ubi fugere liceat, circum quamque ex @cellae (n: quot; IV
 * numeri: x minimum, maximum, z minimum, maximum) */
vacuum
harena_scaena_creaturas_curare (
       HarenaVoragoScaena* s,
                    Pugna* p,
             constans f32  cellae[][IV],
                      i32  n);

/* capsae pugnae ex rebus stantibus, ultra eas quae iam adsunt */
vacuum
harena_scaena_capsas_ponere (
    constans HarenaVoragoScaena* s,
                          Pugna* p);

/* locus rei adhuc petendae. FALSUM: devorata est aut iam cadit */
b32
harena_scaena_petenda (
    constans HarenaVoragoScaena* s,
                 constans Pugna* p,
                            i32  k,
             StereometriaVector* locus);

/* LUSOR MACHINALIS: proxima res quae foramen intrare possit;
 * @vices proximae praetereuntur; @in_atrio: solum in atrio castelli
 * (harena_ludicrum.h). FALSUM: nulla */
b32
harena_scaena_proximam_quaerere (
    constans HarenaVoragoScaena* s,
                 constans Pugna* p,
                            i32  vices,
                            b32  in_atrio,
             StereometriaVector* locus);

/* foramen ad (x, z) ducere; @ieiunium gradus sine cibo: tum circuit */
PugnaVoluntas
harena_scaena_petere (
    constans HarenaVoragoScaena* s,
                            f32  x,
                            f32  z,
                            i32  ieiunium);

/* PUGNA NOVA in qua nemo pugnat: athletae vitam et res servant et
 * absunt (harena_athletam_celare) */
vacuum
harena_scaena_pugnam_parare (
                  Pugna* p,
    constans PugnaMores* mores,
                    f32  latitudo,
                    f32  profunditas,
                    i64  semen);

vacuum
harena_athletam_celare (
    PugnaAthleta* a);

i32
harena_scaena_miscere (
                            i32  summa,
    constans HarenaVoragoScaena* s);

#endif /* HARENA_VORAGO_SCAENA_H */
