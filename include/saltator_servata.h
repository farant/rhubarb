/* saltator_servata.h - LUDI SERVATI saltatoris: nummi, statio, casus,
 * victoriae per campum, in strato progressus tabulae communis
 *
 *   saltator.iter    campus unus: statio, gradus, mortes, victoriae
 *   saltator.captum  nummus unus campi
 *
 * Res per ID agnoscuntur, ut in editione: nummus captus captus manet
 * dum id eius manet; res remota ignoratur sed non deletur, et cum
 * redit iterum valet; res nova aut renominata intacta est. Statio
 * remota: ab initio campi.
 *
 * Campus nomen plagulae suae est (sine via et fine): campi duo eiusdem
 * nominis progressum communicant.
 *
 * Quando servetur, ludus dicit: ad stationem, in victoria, ante
 * editionem, in exitu. Locus et celeritas lusoris non servantur.
 */
#ifndef SALTATOR_SERVATA_H
#define SALTATOR_SERVATA_H

/* <aedilis corpus="lib/saltator_servata.c"/> */

#include "latina.h"
#include "chorda.h"
#include "constitutio.h"
#include "ludus_exemplaria.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "saltator_ludus.h"

#define SALTATOR_LOCULI            III
#define SALTATOR_SERVATUM_TITULUS  LXIV

nomen structura {
    LudusServatus* s;
      Constitutio* tabula;
        character  campus[SALTATOR_SERVATUM_TITULUS];
              b32  iterum;      /* ab initio coeptum, nondum scriptum */
} SaltatorServata;

/* genera in tabula, modulo "saltator" iam instituto */
b32
saltator_servata_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa);

LudusServatusNotitia
saltator_servata_inspicere (
    constans character* via,
               Piscina* piscina);

/* ante aperturam: exemplar servati sani (ludus_exemplaria.h) */
LudusExemplarConditio
saltator_servata_exemplar_condere (
    constans character* via);

/* FALSUM: vide notitiam */
/* laeso loculo: exemplar novissimum quod totum legitur, deinde reditus
 * ad id cum homo voluit (ludus_exemplaria.h) */
LudusExemplarInventio
saltator_servata_exemplar_quaerere (
    constans character* via,
               Piscina* piscina,
         LudusExemplar* exemplar);

LudusRestitutio
saltator_servata_restituere (
        constans character* via,
    constans LudusExemplar* exemplar,
                   Piscina* piscina,
                    chorda* laesa);

b32
saltator_servata_aperire (
          SaltatorServata* servata,
       constans character* via,
       constans character* via_campi,
              Constitutio* tabula,
                  Piscina* piscina,
     LudusServatusNotitia* notitia);

/* progressum campi in ludum recens inceptum ponere. Campus iam
 * perfectus ab initio incipitur. Redde: estne campus idem */
LudusServatusCampus
saltator_servata_legere (
    SaltatorServata* servata,
      SaltatorLudus* ludus,
             chorda  textus_campi);

/* FALSUM: nihil scriptum, prius servatum manet. @editus: campus hoc
 * cursu mutatus est (nota in servato manet) */
b32
saltator_servata_scribere (
             SaltatorServata* servata,
      constans SaltatorLudus* ludus,
                      chorda  textus_campi,
                         b32  editus,
                         s64  tempus,
            ConstitutioCausa* causa);

/* post editionem: quod redditum est (editione revocata) ut servatum
 * erat */
vacuum
saltator_servata_recolere (
    SaltatorServata* servata,
      SaltatorLudus* ludus);

/* lusor ab initio coepit: scriptio proxima nummos et stationem vacat */
vacuum
saltator_servata_iterare (
    SaltatorServata* servata);

vacuum
saltator_servata_claudere (
    SaltatorServata* servata);

#endif /* SALTATOR_SERVATA_H */
