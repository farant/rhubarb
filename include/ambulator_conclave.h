/* ambulator_conclave.h - CONCLAVIA INTRA LUDUM AMBULATORIS: persona per
 * ianuam in mundum parvum suum intrat, ibi ambulat, eodem limine exit
 *
 * Ianua nihil de genere conclavis scit: oculus, lux et res in dato sunt
 * (conclave.h). Conclave paratur dum persona appropinquat; ad ianuam
 * nihil struendum restat. Dum intus est vocans mundum exteriorem non
 * pingit; tempus et tempestas pergunt.
 *
 * USUS:
 *   a = ambulator_conclave_creare(piscina, sp);
 *   prope ianuam: ambulator_conclave_parare(a, clavis, &petitio, &tex);
 *   ad ianuam:     ambulator_conclave_intrare(a, &forma);
 *   claves:        ambulator_conclave_clavis(a, &e);
 *   quoque quadro: si (!ambulator_conclave_agere(a, ms)) foras;
 *                  ambulator_conclave_pingere(a, pictrix, index, &lux);
 */
#ifndef AMBULATOR_CONCLAVE_H
#define AMBULATOR_CONCLAVE_H

/* <aedilis corpus="lib/ambulator_conclave.c"/> */

#include "latina.h"
#include "conclave.h"
#include "conclave_lumen.h"
#include "conclave_statua.h"
#include "conclave_visus.h"
#include "eventus.h"
#include "moderamen.h"
#include "opifices.h"
#include "mundus_forma.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "stereometria.h"

nomen structura AmbulatorConclave AmbulatorConclave;

AmbulatorConclave*
ambulator_conclave_creare (
          Piscina* piscina,
    StatuaPictrix* sp,
          Pictrix* pictrix,
         Opifices* opifices);

/* quomodo conclave illuminetur (conclave_lumen.h); quoque quadro mutari
 * potest, etiam intus. @via: CONCLAVE_LUMEN_*; NULLUM (initio): lux
 * vetus sine umbris lucernarum */
vacuum
ambulator_conclave_lumen_ponere (
    AmbulatorConclave* a,
                  s32  via,
                  f32  claritas);

/* machina graphica periit: ansae luminis deponuntur */
vacuum
ambulator_conclave_oblivisci (
    AmbulatorConclave* a);

/* @clavis: domus quaelibet (>= 0). Parata: nihil fit. Opus in quadra
 * dividitur: quoque quadro iterum vocanda donec
 * ambulator_conclave_paratum == @clavis. Conclave prius solvitur.
 * @texturae: imagines vivant quamdiu ludus.
 * Redde: FALSUM si conclave fieri non potest; ianua tunc clausa est */
b32
ambulator_conclave_parare (
           AmbulatorConclave* a,
                         s32  clavis,
    constans ConclavePetitio* petitio,
   constans ConclaveTexturae* texturae);

/* clavis domus paratae; -I: nulla */
s32
ambulator_conclave_paratum (
    constans AmbulatorConclave* a);

/* persona ad introitum ponitur. @forma: figura personae */
b32
ambulator_conclave_intrare (
       AmbulatorConclave* a,
    constans MundusForma* forma);

vacuum
ambulator_conclave_clavis (
    AmbulatorConclave* a,
     constans Eventus* e);

vacuum
ambulator_conclave_notitia (
            AmbulatorConclave* a,
    constans ModeramenNotitia* notitia);

/* sine lusore: persona ad ianuam it post @secundas (probationes); 0:
 * nihil */
vacuum
ambulator_conclave_automaton_ponere (
    AmbulatorConclave* a,
                  f32  secundae);

/* tempus @ms promovere. FALSUM: persona limen transit */
b32
ambulator_conclave_agere (
    AmbulatorConclave* a,
                  s64  ms);

/* @ad_lucem: directio ad solem aut lunam, in axibus CONCLAVIS */
b32
ambulator_conclave_pingere (
          AmbulatorConclave* a,
                    Pictrix* pictrix,
              StatuaLocatae* index,
    constans ConclaveStatus* status,
         StereometriaVector  ad_lucem);

constans StatuaPictrixNumeri*
ambulator_conclave_numeri (
    constans AmbulatorConclave* a);

/* locus personae intus (axes conclavis) */
StereometriaVector
ambulator_conclave_locus (
    constans AmbulatorConclave* a);

/* gyrus oculi intus (gradus), in axibus conclavis */
f32
ambulator_conclave_gyrus (
    constans AmbulatorConclave* a);

/* locus paulo extra limen, quo qui it exit */
vacuum
ambulator_conclave_ianua (
    constans AmbulatorConclave* a,
                           f32* x,
                           f32* z);

#endif /* AMBULATOR_CONCLAVE_H */
