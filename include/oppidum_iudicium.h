/* oppidum_iudicium.h - IUDICIUM consilii (oppidum.h): stetne quaeque
 * domus in solo, pateatne quaeque via, attingaturne quaeque ianua
 *
 * Nihil fingit et nihil corrigit: numeri vitiorum, qui ZEPHYRUM esse
 * debent. Ambulatio in craticula quartarum unitatis fit, corpore
 * radii dimidii, ascensu per passum ut in ambulatore (0.75 et
 * insuper 1.5 per unitatem), a via carraria incipiens.
 */
#ifndef OPPIDUM_IUDICIUM_H
#define OPPIDUM_IUDICIUM_H

/* <aedilis corpus="lib/oppidum_iudicium.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "piscina.h"

nomen structura {
    s32 domus;
    s32 pendentes;       /* pes supra solum alicubi */
    s32 sepultae;        /* solum supra cornicem, aut limen sub solo */
    s32 secantes;        /* paria aedificiorum inter se tecta */
    s32 depressae;       /* cornix infra viam superiorem cum tabulato */
    s32 viae_clausae;    /* puncta media viarum et scalarum non
                          * attacta */
    s32 clausa_x;        /* prima earum */
    s32 clausa_z;
    s32 inattingibiles;  /* domus sine ianua ad quam veniatur */
    s32 portae_clausae;
    s32 viae_obrutae;    /* solum supra pavimentum */
    s32 arcus_humiles;   /* minus IV unitatibus et dimidia liberi */
} OppidumIudicium;

/* Redde: FALSUM si argumentum NIHIL aut memoria deficit */
b32
oppidum_iudicare (
             Piscina* piscina,
    constans Oppidum* o,
     OppidumIudicium* exitus);

/* summa vitiorum omnium */
s32
oppidum_iudicii_vitia (
    constans OppidumIudicium* i);

#endif /* OPPIDUM_IUDICIUM_H */
