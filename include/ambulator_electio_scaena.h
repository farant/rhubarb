/* ambulator_electio_scaena.h - SCAENA INITII: persona electa ad focum
 * in silva, asseclae eius circa eam
 *
 * Scaena parva sua est, a mundo ambulatoris separata: idem index
 * statuarum et eadem pictrix adhibentur dum mundus stat. Figura quaeque
 * cum primum spectatur ex plagula legitur, deinde manet.
 *
 * USUS:
 *   s = ambulator_electio_scaena_creare(piscina, &bibliotheca);
 *   quoque quadro, inter pictrix_quadrum_incipere et praesentare:
 *   ambulator_electio_scaenam_pingere(s, sp, index, &q);
 */
#ifndef AMBULATOR_ELECTIO_SCAENA_H
#define AMBULATOR_ELECTIO_SCAENA_H

/* <aedilis corpus="lib/ambulator_electio_scaena.c"/> */

#include "latina.h"
#include "arboretum.h"
#include "asseclae_pictura.h"
#include "bibliotheca_rerum.h"
#include "peculium.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura AmbulatorElectioScaena AmbulatorElectioScaena;

/* quid hoc quadro pingatur */
nomen structura {
                   i32  persona;       /* PERSONAE_LUDI: nemo */
     constans Peculium* peculium;      /* asseclae; NIHIL: nullae */
       AsseclaePictura* asseclae;      /* NIHIL: non pinguntur */
    constans Arboretum* arboretum;     /* NIHIL: sine silva */
                   i32  tempus_anni;
                   f32  mundi;         /* secundae crescentes */
                   i32  latitudo;
                   i32  altitudo;
} AmbulatorElectioQuadrum;

/* NIHIL: memoria deest */
AmbulatorElectioScaena*
ambulator_electio_scaena_creare (
                      Piscina* piscina,
    constans BibliothecaRerum* bibliotheca);

b32
ambulator_electio_scaenam_pingere (
              AmbulatorElectioScaena* s,
                       StatuaPictrix* sp,
                       StatuaLocatae* index,
    constans AmbulatorElectioQuadrum* q);

#endif /* AMBULATOR_ELECTIO_SCAENA_H */
