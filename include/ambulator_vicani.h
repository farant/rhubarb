/* ambulator_vicani.h - VICANI in oppido: rete oppidi (oppidum_rete.h) in
 * mundum translatum et vita incolarum (incola_vita.h) super id
 *
 * Semen oppidi homines quoque dat. Nihil servatur: intrante persona
 * dies vicanorum denuo incipit.
 *
 * USUS:
 *   ambulator_vicanos_parare(&v, piscina, &locus, munia, semen, XX);
 *   quoque quadro: ambulator_vicanos_gradui(&v, x, y, z, secundae);
 *   post gradum personae: ambulator_vicanis_cedere(&v, solum, corpus);
 *   ambulator_vicanos_locare(&v, oculus, index);
 */
#ifndef AMBULATOR_VICANI_H
#define AMBULATOR_VICANI_H

/* <aedilis corpus="lib/ambulator_vicani.c"/> */

#include "latina.h"
#include "incola_vita.h"
#include "incola_vita_pictura.h"
#include "mundus.h"
#include "opifices.h"
#include "oppidum_locus.h"
#include "oppidum_munia.h"
#include "oppidum_rete.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stereometria.h"

nomen structura {
              IncolaVita* vita;       /* NIHIL: nulli vicani */
       IncolaVitaPictura* pictura;
         OpificisTessera  tessera;    /* statuae struuntur */
                 Piscina* piscina;    /* statuarum; NIHIL nondum */
                     b32  defecit;
} AmbulatorVicani;

/* rete oppidi in unitates mundi vertere. @munia: puteus et pistrinum
 * in quibus laborent; NIHIL licet. FALSUM: memoria deficit */
b32
ambulator_vicorum_rete (
                  Piscina* piscina,
    constans OppidumLocus* locus,
     constans OppidumRete* oppidi,
    constans OppidumMunia* munia,
                 VitaRete* rete);

/* propius persona nemini venit; minus quam spatium quod vicani ipsi
 * servant, ne umquam ab eis pellatur */
#define AMBULATOR_VICANI_SPATIUM 0.62f

/* PERSONA vicanum non transit: post gradum suum extra eum ponitur, ergo
 * circa eum labitur. Ubi solum id vetat manet ubi est. VERUM: mota est */
b32
ambulator_vicanis_cedere (
    constans AmbulatorVicani* v,
        constans MundusSolum* solum,
                MundusCorpus* corpus);

/* @munia: loca quorum partes in stationibus stare possunt, aut NIHIL.
 * FALSUM: rete aut memoria deest; vicani nulli */
b32
ambulator_vicanos_parare (
          AmbulatorVicani* v,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
                      i32  semen,
                      s32  numerus);

/* statuas vicanorum struere cum persona oppido propinquat, ut partes
 * eius (ambulator_oppidum.h): infra INCIPIT opus mittitur, infra
 * PARATUM exspectatur. Semel: manent deinde. @opifices NIHIL: hic.
 * @distantia: ab oppido. Quoque quadro */
vacuum
ambulator_vicanos_curare (
    AmbulatorVicani* v,
           Opifices* opifices,
                f32  distantia);

/* opus abicere, statuas reddere (pictrix eas iam dimisit). @opifices
 * NIHIL: iam destructi, opus cum eis periit */
vacuum
ambulator_vicanos_finire (
    AmbulatorVicani* v,
           Opifices* opifices);

/* (x, y, z): pedes personae. VERUM: aliquis satis prope est ut pictura
 * mutetur */
b32
ambulator_vicanos_gradui (
    AmbulatorVicani* v,
                f32  x,
                f32  y,
                f32  z,
                f32  secundae);

vacuum
ambulator_vicanos_locare (
       AmbulatorVicani* v,
    StereometriaVector  oculus,
         StatuaLocatae* index);

#endif /* AMBULATOR_VICANI_H */
