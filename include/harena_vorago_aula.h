/* harena_vorago_aula.h - AULA VORAGINIS: post cameram totum hypogeum
 *
 * Cellae tres in ordine: camera iam vacua in medio, ad dextram aula
 * gigantis, ad sinistram cella cuius portam scalarum rudera obstruunt.
 *
 * GIGAS (gigas.h) foramen petit et saxa in id iacit: saxum quodque
 * corpus fit, quo devorato foramen crescit. Cum satis patet, gigas ipse
 * cadit; tum demum foramen tantum est ut rudera devoret. Neque prius:
 * crescere ultra HARENA_AULAE_LIMES non potest dum gigas stat.
 *
 * Mundus suus est; harena_vorago.h eum vocat.
 */
#ifndef HARENA_VORAGO_AULA_H
#define HARENA_VORAGO_AULA_H

/* <aedilis corpus="lib/harena_vorago_aula.c"/> */

#include "latina.h"
#include "gigas.h"
#include "gigantes.h"
#include "gigas_mores.h"
#include "harena_vorago_scaena.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define HARENA_AULAE_CELLAE       III
#define HARENA_AULAE_MURI         X
/* gigas eo maior quam in tabula "gigas.altitudo" */
#define HARENA_GIGANTIS_FACTOR    1.6f
#define HARENA_TRUCIS_FACTOR      1.25f
#define HARENA_TRUCES             II
/* foramen: quo radio gigas cadat, quo crescere desinat dum stat, quem
 * postea habeat */
#define HARENA_AULAE_GIGANTIS     4.0f
#define HARENA_AULAE_TRUCIS       3.5f
#define HARENA_AULAE_LIMES        4.2f
#define HARENA_AULAE_ULTIMUS      5.4f

nomen structura {
    HarenaVoragoScaena scaena;
     HarenaCameraGenus genus;
              Gigantes gigantes;
            GigasMores mores;          /* horum */
                   f32 fauces_gigantis; /* quo radio cadant */
                   b32 cadunt[GIGANTES_MAXIMI];
      CorporaManubrium cadentes[GIGANTES_MAXIMI];
                   b32 gigas_cadit;    /* quisquam cecidit */
                   b32 gigas_devoratus; /* omnes */
                   i32 rudera;         /* index rei */
} HarenaVoragoAula;

/* cellae: x minimum, maximum, z minimum, maximum. Media, dextra,
 * sinistra */
externus constans f32 HARENA_AULAE_FINES[HARENA_AULAE_CELLAE][IV];

/* res ponuntur; pugna nondum tangitur */
b32
harena_aula_parare (
    HarenaVoragoAula* a,
             Piscina* piscina,
   HarenaCameraGenus  genus,
                 i64  semen);

/* foramen e camera venit; pugna nova instituitur */
vacuum
harena_aula_incipere (
             HarenaVoragoAula* a,
                        Pugna* p,
          constans PugnaMores* pugnae,
          constans GigasMores* gigantis,
              constans Fauces* camerae,
                          i64  semen);

/* ante pugna_gradi: capsae */
vacuum
harena_aula_ante (
    constans HarenaVoragoAula* a,
                        Pugna* p);

/* post pugna_gradi */
vacuum
harena_aula_gradi (
       HarenaVoragoAula* a,
                  Pugna* p,
    constans PugnaMores* pugnae,
    constans GigasMores* gigantis,
                    f32  x,
                    f32  z,
        HarenaDevoratio* d);

/* rudera devorata */
b32
harena_aula_peracta (
    constans HarenaVoragoAula* a);

PugnaVoluntas
harena_aula_automaton (
    constans HarenaVoragoAula* a,
               constans Pugna* p,
                          i32  ieiunium);

#endif /* HARENA_VORAGO_AULA_H */
