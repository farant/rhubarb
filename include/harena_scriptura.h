/* harena_scriptura.h - QUAE SUPRA PICTURAM SCRIBUNTUR: corda, charta,
 * clavis, vita gigantis, monita, tenebrae
 *
 * In tabulam pixelorum pingit, nec fenestram nec pictricem novit: ergo
 * alius quoque ludus hypogeum intra se agere et haec monstrare potest.
 * Tabulam vocans vacat et in schirmum ponit.
 *
 * USUS (quoque quadro):
 *   s.tabula = tabula; s.piscina = piscina;
 *   s.tacet = tabella patet; s.pausa = ludus stat;
 *   harena_scriptura_tenebrae(&s, vis);
 *   harena_scriptura_vita(&s, ZEPHYRUM, vita, plena, VI);
 *   harena_scriptura_hypogeum(&s, &hypogeum, &pugna, &gigantis,
 *       &merces, &mercium);
 */
#ifndef HARENA_SCRIPTURA_H
#define HARENA_SCRIPTURA_H

/* <aedilis corpus="lib/harena_scriptura.c"/> */

#include "latina.h"
#include "gigantes.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "harena_bellum.h"
#include "harena_carrus.h"
#include "harena_circus.h"
#include "harena_furtum.h"
#include "harena_turba.h"
#include "harena_vorago.h"
#include "harena_vorago_voces.h"
#include "harena_hypogeum.h"
#include "harena_merces.h"
#include "harena_saltus.h"
#include "piscina.h"
#include "pugna.h"
#include "scaena_sermonis_tabula.h"
#include "tabula_pixelorum.h"

#define HARENA_SCRIPTURAE_LATITUDO  320u
#define HARENA_SCRIPTURAE_ALTITUDO  180u

nomen structura {
    TabulaPixelorum* tabula;
            Piscina* piscina;     /* textus; vocans reficit */
                b32  tacet;       /* alia tabula patet: monita et
                                   * charta omittuntur */
                b32 pausa;       /* monita omittuntur */
                b32 tactus;      /* bullae in vitro: monita pro digitis
                                  * (harena_tactus.h), charta sub
                                  * cordibus */
                s32 vitae_visae[GIGANTES_MAXIMI];
                                  /* gigantum: lente sequuntur. Vocans
                                   * vitas eorum initio ponit */
} HarenaScriptura;

/* linea textus cum umbra; @medium aut a sinistra */
vacuum
harena_scriptura_linea (
        HarenaScriptura* s,
                    i32  y,
                    b32  medium,
                    i32  color,
     constans character* textus);

/* textus cum umbra ubicumque */
vacuum
harena_scriptura_textum (
        HarenaScriptura* s,
                    i32  x,
                    i32  y,
                    i32  color,
     constans character* textus);

/* corda lusoris; @plena: quot plenus habeat */
vacuum
harena_scriptura_vita (
    HarenaScriptura* s,
                i32  lusor,
                s32  vita,
                s32  plena,
                i32  y);

/* solum, clavis, amuleta, glandes, charta, gigas, monita. @merces
 * NIHIL licet */
vacuum
harena_scriptura_hypogeum (
               HarenaScriptura* s,
       constans HarenaHypogeum* h,
                constans Pugna* p,
           constans GigasMores* gigantis,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium);

/* solum a latere. @adventus: gradus ex quo lusores advenerunt */
vacuum
harena_scriptura_saltus (
          HarenaScriptura* s,
    constans HarenaSaltus* saltus,
           constans Pugna* p,
                      i32  adventus);

/* solum in carro; @merces NIHIL licet */
vacuum
harena_scriptura_carrus (
               HarenaScriptura* s,
         constans HarenaCarrus* carrus,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus);

/* circus: gyrus, locus, charta, numerus ante initium; @merces NIHIL
 * licet */
vacuum
harena_scriptura_circus (
               HarenaScriptura* s,
         constans HarenaCircus* circus,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus);

i32
harena_scripturae_vis_circi (
    constans HarenaCircus* circus,
                      i32  adventus);

i32
harena_scripturae_vis_furti (
    constans HarenaFurtum* furtum,
                      i32  adventus);

/* solum voraginis; @merces NIHIL licet */
vacuum
harena_scriptura_vorago (
               HarenaScriptura* s,
         constans HarenaVorago* vorago,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus);

/* bulla sermonis (aut nubes cogitantis) supra (@x, @y), pixela
 * tabulae. Paulo extra tabulam: ad oram eius; longe: nihil */
vacuum
harena_scriptura_vocem (
       HarenaScriptura* s,
    constans HarenaVox* vox,
                   s32  x,
                   s32  y);

/* scaena belli: ceteris omissis haec sola scribuntur. @fenestella:
 * ubi effigies loquentis postea ponatur */
vacuum
harena_scriptura_scaenam (
             HarenaScriptura* s,
     constans ScaenaSermonis* scaena,
    ScaenaSermonisFenestella* fenestella);

/* solum belli; @merces NIHIL licet */
vacuum
harena_scriptura_bellum (
               HarenaScriptura* s,
         constans HarenaBellum* bellum,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus);

i32
harena_scripturae_vis_belli (
    constans HarenaBellum* bellum,
                      i32  adventus);

/* solum turbae: horologium, linea luminum, victi, chartae auctuum,
 * gigas; @merces NIHIL licet */
vacuum
harena_scriptura_turba (
               HarenaScriptura* s,
          constans HarenaTurba* turba,
                constans Pugna* p,
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mercium,
                           i32  adventus);

i32
harena_scripturae_vis_turbae (
    constans HarenaTurba* turba,
                     i32  adventus);

i32
harena_scripturae_vis_voraginis (
    constans HarenaVorago* vorago,
                      i32  adventus);

/* tenebrae soli in carro: ut harena_scripturae_vis */
i32
harena_scripturae_vis_carri (
    constans HarenaCarrus* carrus,
                      i32  adventus);

/* vita gigantis in imo */
vacuum
harena_scriptura_gigas (
        HarenaScriptura* s,
         constans Gigas* g,
         constans Pugna* p,
    constans GigasMores* mores);

/* idem pro serie: linea cuique sua */
vacuum
harena_scriptura_gigantes (
         HarenaScriptura* s,
          constans Gigas* g,
                     i32  numerus,
          constans Pugna* p,
     constans GigasMores* mores);

/* @vis: ZEPHYRUM (nihil) .. CCLV (omnia operta) */
vacuum
harena_scriptura_tenebrae (
    HarenaScriptura* s,
                i32  vis);

/* vis tenebrarum: scala descendens in eas it, ex eis venit. @saltus:
 * NIHIL nisi solum a latere nunc agitur */
i32
harena_scripturae_vis (
    constans HarenaHypogeum* h,
      constans HarenaSaltus* saltus,
                        i32  adventus);

/* textus medius in summo: sub bullis in vitro, si patent */
i32
harena_scriptura_summum (
    constans HarenaScriptura* s,
                         i32  y);

/* charta auctus in loco tabulae; oblatorum si nulla */
i32
harena_scriptura_charta (
    constans HarenaTurba* turba,
                     s32  x,
                     s32  y);

#endif /* HARENA_SCRIPTURA_H */
