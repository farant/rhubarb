/* harena_vorago.h - SOLUM VORAGINIS: foramen quod primum res mensae,
 * deinde cameram, denique hypogeum cum gigante devorat
 *
 * Loco hypogei soliti. Lusor foramen ducit (fauces.h), non personam.
 *   MENSA:     foramen parvum in mensa; nummi, pocula, potiones cadunt.
 *   TRANSITUS: foramen mensae clauditur, oculus recedit, foramen in
 *              solo ante mensam aperitur.
 *   CAMERA:    suppellex, creaturae, denique mensa ipsa.
 *   RECESSUS:  portae camerae aperiuntur, oculus iterum recedit.
 *   AULA:      cellae tres, gigas, rudera (harena_vorago_aula.h).
 *   FINIS:     rudera ceciderunt; foramen clauditur, tenebrae.
 *   SCALAE:    conclave sine portis: lusor ipse adest, ad scalas it.
 *
 * MUNDI: mensa, camera, aula suum quaeque mundum corporum habent;
 * mensae res quater maiores computantur (harena_vorago_campus.h).
 *
 * LUDUS (HARENA_CAMERA_LUDI): in mensa castellum ligneum stat, quo
 * bestiae duae ludunt (harena_ludicrum.h). Foramen in atrio nascitur et
 * intra muros manet donec atrium vacuum est; tum muri patent, oculus
 * recedit. Interea bestiae sedent et tacent.
 *
 * CREATURAE pugnae ipsius sunt: vagantur, foramen fugiunt; cum solum
 * eis deest, corpora fiunt et cadunt. Neminem oppugnant.
 *
 * ATHLETAE usque ad SCALAS absunt, vitam servant. Duo unum foramen ducunt.
 *
 * Vinci non potest. Eadem voluntates eundem statum dant.
 */
#ifndef HARENA_VORAGO_H
#define HARENA_VORAGO_H

/* <aedilis corpus="lib/harena_vorago.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "gigas_mores.h"
#include "harena_vorago_aula.h"
#include "harena_vorago_campus.h"
#include "harena_vorago_scaena.h"
#include "harena_vorago_voces.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define HARENA_VORAGO_TRANSITUS_GRADUS  108u
#define HARENA_VORAGO_FINIS_GRADUS      80u
#define HARENA_VORAGO_APERTIO_GRADUS    170u    /* ex atrio */

nomen enumeratio {
    HARENA_VORAGO_MENSA = ZEPHYRUM,
    HARENA_VORAGO_TRANSITUS,
    HARENA_VORAGO_CAMERA,
    HARENA_VORAGO_RECESSUS,
    HARENA_VORAGO_AULA,
    HARENA_VORAGO_FINIS,
    HARENA_VORAGO_SCALAE
} HarenaVoragoPhasis;

/* conclave ultimum, medio in origine */
#define HARENA_CONCLAVIS_LONGA  5.0f    /* dimidium, x */
#define HARENA_CONCLAVIS_LATA   4.0f    /* dimidium, z */
/* scalae iuxta murum posteriorem in solum descendunt: apertum */
#define HARENA_SCALARUM_LATA    1.25f   /* dimidium, x */
#define HARENA_SCALARUM_LONGA   2.5f    /* a muro */
#define HARENA_SCALARUM_GRADUS  XLIV    /* dum lusor descendit */

nomen structura {
               Piscina* piscina;         /* soli huius */
                   s32  profunditas;
                   i64  semen;           /* soli huius */
     HarenaCameraGenus  genus;
    HarenaVoragoScaena  mensa;
    HarenaVoragoScaena  camera;
      HarenaVoragoAula  aula;
     HarenaVoragoVoces  voces;           /* quid creaturae dicant */
       SermonesMemoria  memoria;         /* sola omnia superat */
                   b32  ludicra;         /* vocans ante initium ponit:
                                          * in castello ligneo */
                   b32  in_atrio;        /* foramen intra muros manet */
                   i32  apertio;         /* gradus ex atrio aperto */
    HarenaVoragoPhasis  phasis;
                   i32  gradus;          /* in phasi */
                   i32  ieiunium;        /* gradus ex re devorata */
                   i32  descendit;       /* gradus in scalis */
                   i32  descendens;      /* quis */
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

/* convivium et officina alternant, sena sola quaeque: II, IV, XIII ..
 * et VII, VIII, X ..; @ludicra: ludus, ubicumque est */
HarenaCameraGenus
harena_vorago_camerae_genus (
    s32 profunditas,
    b32 ludicra);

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

/* memoriam reddere; bis licet. Sententiae auditae retinentur */
vacuum
harena_vorago_dimittere (
    HarenaVorago* v);

/* gradus unus, pugna inclusa. @gigantis: custodum loci (lapidei aut
 * trucum); NIHIL si ordinarii */
vacuum
harena_vorago_gradi (
              HarenaVorago* v,
                     Pugna* pugna,
       constans PugnaMores* mores,
       constans GigasMores* gigantis,
    constans PugnaVoluntas* voluntates);

/* adestne lusor ipse (SCALAE)? */
b32
harena_vorago_persona (
    constans HarenaVorago* v);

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
