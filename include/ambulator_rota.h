/* ambulator_rota.h - ROTA IUSSUUM SUB CAELO: crux sinistra aut Tab eam
 * aperit; dum patet, mundus stat et omnia huc veniunt
 *
 * Coniungit rotam (rota_iussuum.h), claves, murem, moderamen, tabulam.
 * Quae iussa sint et quid faciant vocans scit.
 *
 * Tenta: baculus uter magis inclinatur, sagittae aut WASD, mus; soluta
 * iussum fit. Post tactum brevem rota manet: A aut Reditus confirmat,
 * B aut Esc aut eadem bulla claudit. Numeri 1 .. 8 statim iubent.
 *
 * USUS:
 *   ambulator_rotam_creare(&a, piscina);
 *   rota_vacare(&a.rota); rota_addere(&a.rota, ...);
 *   ambulator_rotam_aperire(&a, per_moderamen);
 *   dum rota_patet(&a.rota): ambulator_rotam_clavis, _notitia
 *   quoque quadro: actio = ambulator_rotam_agere(&a, ms);
 *   post scaenam: ambulator_rotam_pingere(&a, pictrix);
 */
#ifndef AMBULATOR_ROTA_H
#define AMBULATOR_ROTA_H

/* <aedilis corpus="lib/ambulator_rota.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "pictrix.h"
#include "piscina.h"
#include "rota_iussuum.h"
#include "tabula_pixelorum.h"

nomen structura {
             Piscina* piscina;
     TabulaPixelorum* tabula;
         RotaIussuum  rota;
                 b32  per_moderamen;   /* unde aperta est */
                 b32  sagittae[IV];    /* sursum, dextra, deorsum,
                                        * sinistra */
                 b32 per_digitum;     /* vocans post aperire ponit:
                                       * auxilium digitis loquitur */
                 b32 mus_visus;
                 s32 mus_x;
                 s32 mus_y;
                 i32 bullae;          /* lectionis prioris */
                 s32 actio;           /* electa, nondum reddita */
} AmbulatorRota;

b32
ambulator_rotam_creare (
    AmbulatorRota* a,
          Piscina* piscina);

/* FALSUM: sine iussis aut sine tabula. @per_moderamen: bulla crucis
 * nunc tenetur; aliter Tab */
b32
ambulator_rotam_aperire (
    AmbulatorRota* a,
              b32  per_moderamen);

/* digitus rotam tetigit, loco in pixelis tabulae rotae (CCCXX x CLXXX;
 * pictrix_tabulae_locus dicit ubi iaceat): iussum statim fit; in medio
 * aut extra orbem rota clauditur */
vacuum
ambulator_rotam_tangere (
    AmbulatorRota* a,
              s32  x,
              s32  y);

vacuum
ambulator_rotam_clavis (
       AmbulatorRota* a,
    constans Eventus* eventus);

vacuum
ambulator_rotam_notitia (
                AmbulatorRota* a,
    constans ModeramenNotitia* notitia);

/* Redde: actio electa, semel; ROTA_NULLA: nulla. Post rotam clausam
 * quoque vocanda: monitum evanescit */
s32
ambulator_rotam_agere (
    AmbulatorRota* a,
              s64  ms);

/* VERUM: rota aut monitum videtur (quadrum pingendum) */
b32
ambulator_rota_videtur (
    constans AmbulatorRota* a);

vacuum
ambulator_rotam_pingere (
    AmbulatorRota* a,
          Pictrix* pictrix);

#endif /* AMBULATOR_ROTA_H */
