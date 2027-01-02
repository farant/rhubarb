/* lux_resultans.h - LUX RESULTANS in machina graphica: reticulum
 * explorantium quod StatuaPictrixLux.resultus legit, duabus viis
 *
 *   MEMORIA    numeri a lux_memoria.h semel computati, quoque quadro
 *              summati et missi (lux_resultantem_mittere)
 *   CASCADAE   omnia quoque quadro in machina, radiis per cellas
 *              (lux_resultantem_currere): cascadae radiantiae, III
 *              transitus genera (umbratores cascadae_*). Nihil
 *              praeparatur praeter cellas; quidquid movetur statim
 *              valet
 *
 * Utraque via eandem scaenam (LuxCellae) et eandem formam exitus habet,
 * ergo conferri possunt.
 *
 * USUS:
 *   r = lux_resultantem_creare(piscina, pictrix);
 *   lux_resultantis_locum_ponere(r, cellae, &reticulum);
 *   quoque quadro, INTRA quadrum, ante scaenam:
 *     lux_resultantem_mittere(r, numeri);     aut
 *     lux_resultantem_currere(r, &petitio, &colores);
 *     lux_resultantem_tradere(r, 1.0f, &lux);
 */
#ifndef LUX_RESULTANS_H
#define LUX_RESULTANS_H

/* <aedilis corpus="lib/lux_resultans.c"/> */

#include "latina.h"
#include "lux_cellae.h"
#include "lux_memoria.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_pictrix.h"

#define LUX_CASCADAE  IV

nomen structura LuxResultans LuxResultans;

/* Redde: NIHIL si argumentum NIHIL, memoria deficit aut machina negat */
LuxResultans*
lux_resultantem_creare (
    Piscina* piscina,
    Pictrix* pictrix);

vacuum
lux_resultantem_destruere (
    LuxResultans* r);

/* post pictrix_restituere: res denuo, locus nullus
 * (lux_resultantis_locum_ponere iterum vocandum). FALSUM si machina
 * negat: tum nihil lucet */
b32
lux_resultantem_restituere (
    LuxResultans* r);

/* locus novus (aut ianua mutata): cellae in machinam eunt, metae
 * creantur. Lux prior obliviscitur */
b32
lux_resultantis_locum_ponere (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum);

/* locus pixelis descriptus, antequam in machinam eat */
nomen structura {
    i32* cellae;     /* RGBA8 per cellam */
    i32* proximi;    /* RGBA8 per explorantem: quis legendus sit */
     i8* solidi;
} LuxParatum;

/* Labor longus loci novi, SINE machina: in opere (opifices.h) fiat, ne
 * quadrum haereat. Redde: NIHIL si reticulum nimium est aut memoria
 * deficit */
LuxParatum*
lux_paratum_facere (
                  Piscina* piscina,
       constans LuxCellae* cellae,
    constans LuxReticulum* reticulum);

/* ut lux_resultantis_locum_ponere. @paratum: ex iisdem @cellae et
 * @reticulum; NIHIL: hic fit */
b32
lux_resultantis_paratum_ponere (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum,
       constans LuxParatum* paratum);

/* idem locus, cellae mutatae (ianua mota): lux prior manet et in novam
 * per quadra pauca transit. Redde: FALSUM si mensurae non eaedem sunt
 * (tum lux_resultantis_locum_ponere) */
b32
lux_resultantis_cellas_mutare (
              LuxResultans* r,
        constans LuxCellae* cellae,
     constans LuxReticulum* reticulum);

/* via MEMORIAE: LUX_MEMORIAE_NUMERI f32 per explorantem */
b32
lux_resultantem_mittere (
    LuxResultans* r,
    constans f32* numeri);

/* via CASCADARUM */
b32
lux_resultantem_currere (
             LuxResultans* r,
      constans LuxPetitio* petitio,
      constans LuxColores* colores);

/* exitus in lucem scaenae */
vacuum
lux_resultantem_tradere (
    constans LuxResultans* r,
                      f32  vis,
         StatuaPictrixLux* lux);

#endif /* LUX_RESULTANS_H */
