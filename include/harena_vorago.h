/* harena_vorago.h - SOLUM VORAGINIS: foramen quod primum res mensae,
 * deinde cameram totam devorat
 *
 * Loco hypogei soliti. Lusor foramen ducit (fauces.h), non personam.
 *   MENSA:     foramen parvum in mensa; nummi, pocula, potiones cadunt.
 *   TRANSITUS: foramen mensae clauditur, oculus recedit, foramen in
 *              solo ante mensam aperitur.
 *   CAMERA:    suppellex, creaturae, denique mensa ipsa.
 *   FINIS:     nihil restat; foramen clauditur.
 *
 * MUNDI DUO: mensa et camera suum quaeque mundum corporum habent;
 * mensae res quater maiores computantur (harena_vorago_campus.h).
 *
 * CREATURAE pugnae ipsius sunt: vagantur, foramen fugiunt; cum solum
 * eis deest, corpora fiunt et cadunt. Neminem oppugnant.
 *
 * ATHLETAE interea absunt, vitam servant. Duo unum foramen ducunt.
 *
 * Vinci non potest. Eadem voluntates eundem statum dant.
 */
#ifndef HARENA_VORAGO_H
#define HARENA_VORAGO_H

/* <aedilis corpus="lib/harena_vorago.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "harena_vorago_campus.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define HARENA_VORAGO_TRANSITUS_GRADUS  108u
#define HARENA_VORAGO_FINIS_GRADUS      80u

nomen enumeratio {
    HARENA_VORAGO_MENSA = ZEPHYRUM,
    HARENA_VORAGO_TRANSITUS,
    HARENA_VORAGO_CAMERA,
    HARENA_VORAGO_FINIS
} HarenaVoragoPhasis;

/* mundus unus cum foramine suo */
nomen structura {
       CorporaMundus* mundus;
              Fauces  fauces;
          HarenaRes  res[HARENA_VORAGO_RES];
    CorporaManubrium  corpora[HARENA_VORAGO_RES]; /* creaturae: post
                                                   * casum demum */
         FaucesCibus  cibi[HARENA_VORAGO_RES];
                 b32  devorata[HARENA_VORAGO_RES];
                 i32  numerus;
                 i32  reliquae;
} HarenaVoragoScaena;

nomen structura {
               Piscina* piscina;         /* soli huius */
                   s32  profunditas;
    HarenaVoragoScaena  mensa;
    HarenaVoragoScaena  camera;
    HarenaVoragoPhasis  phasis;
                   i32  gradus;          /* in phasi */
                   i32  ieiunium;        /* gradus ex re devorata */
                   i32  creaturae[HARENA_VORAGO_RES]; /* res camerae ->
                                          * index creaturae */
                   i32  devorati;        /* hoc gradu */
                   i32  nummi;           /* hoc gradu */
                   f32  maxima;          /* latitudo rei hoc gradu
                                          * devoratae, unitates mundi */
} HarenaVorago;

/* suntne sola quaedam voragines? primum: IV, inde quodque @per_sola;
 * ubi profunditas per III dividitur numquam. ZEPHYRUM: nullum */
b32
harena_vorago_solum_est (
    s32 per_sola,
    s32 profunditas);

/* solum novum; athletae vitam et res servant. Prior status huius
 * structurae dimittitur (nullata primum esse debet). FALSUM: memoria
 * deest aut res locum non inveniunt; tum @pugna intacta est */
b32
harena_vorago_incipere (
           HarenaVorago* v,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas);

/* memoriam reddere; bis licet */
vacuum
harena_vorago_dimittere (
    HarenaVorago* v);

/* gradus unus, pugna inclusa */
vacuum
harena_vorago_gradi (
              HarenaVorago* v,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates);

b32
harena_vorago_peractum (
    constans HarenaVorago* v);

vacuum
harena_vorago_socium_ponere (
           HarenaVorago* v,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

/* solus primus ducit; idem status eandem voluntatem dat */
PugnaVoluntas
harena_vorago_automaton (
    constans HarenaVorago* v,
           constans Pugna* pugna,
                      i32  athleta);

/* foramen quod nunc videtur, unitatibus mundi. FALSUM: clausum */
b32
harena_vorago_foramen (
    constans HarenaVorago* v,
       StereometriaVector* locus,
                      f32* radius);

/* ubi res in mundo sit; FALSUM: iam non videtur (devorata et e mundo
 * sublata), aut creatura quae adhuc ipsa stat */
b32
harena_vorago_rei_situs (
          constans HarenaVorago* v,
    constans HarenaVoragoScaena* scaena,
                            i32  res,
                   CorporaSitus* situs);

/* status in numero uno, pugna exclusa */
i32
harena_vorago_signatura (
    constans HarenaVorago* v);

#endif /* HARENA_VORAGO_H */
