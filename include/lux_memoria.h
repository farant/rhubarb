/* lux_memoria.h - LUX RESULTANS SEMEL computata (cum locus clausus
 * intratur) et quoque quadro solum SUMMATA
 *
 * Lux linearis est: quod lucerna una per parietes reddit, semel cum
 * luce ALBA computatum, deinde per colorem et vim praesentem
 * multiplicatur. Ergo flamma micans, sol tardus, caelum mutatum fere
 * gratis sunt; sola lucerna quae MOVETUR iterum computatur
 * (lux_memoriam_focum_renovare).
 *
 * RETICULUM EXPLORANTIUM: quisque per CXXVIII radios semel iactos novit
 * quas facies cellarum videat. Lux in facies directa ponitur, explorantes
 * eam colligunt; facies deinde ex explorantibus lucem alteram accipiunt
 * (repercussio), et sic iterum.
 *
 * EXITUS: XII f32 per explorantem: r g b, quisque (c, vx, vy, vz);
 * c media lux ab omni parte, v media lux per directionem; irradiantia per
 * pi inde legitur (ordo.umbrator, lux_reticulum_legere).
 *
 * FONTES: foci (unitates et casus ut focus.umbrator), sol, caelum
 * (quod radius foras egressus videt).
 *
 * USUS:
 *   m = lux_memoriam_creare(piscina, cellae, &reticulum, &petitio);
 *   quoque quadro: lux_memoriam_summare(m, colores, exitus);
 */
#ifndef LUX_MEMORIA_H
#define LUX_MEMORIA_H

/* <aedilis corpus="lib/lux_memoria.c"/> */

#include "latina.h"
#include "lux_cellae.h"
#include "piscina.h"

#define LUX_MEMORIAE_FOCI       VIII     /* quos memoria capit */
#define LUX_PETITIONIS_FOCI     XXXII    /* quos lux_resultans capit */
#define LUX_PONDUS_SOLIDI       0.02f
#define LUX_MEMORIAE_NUMERI     XII      /* f32 per explorantem */

nomen structura {
    i32 numeri[III];      /* quisque II + */
    f32 origo[III];       /* explorans primus */
    f32 spatium;
} LuxReticulum;

nomen structura {
    f32 locus[III];
    f32 radius;
} LuxFocus;

nomen structura {
    LuxFocus foci[LUX_PETITIONIS_FOCI];
         i32 focorum;
         f32 ad_solem[III];     /* longitudinis unius; nullus: sine sole */
         i32 repercussiones;    /* ZEPHYRUM: III */
} LuxPetitio;

/* color praesens cuiusque fontis */
nomen structura {
    f32 foci[LUX_PETITIONIS_FOCI][III];
    f32 sol[III];
    f32 caelum[III];
} LuxColores;

nomen structura LuxMemoria LuxMemoria;

/* reticulum quod arcam (mundus) spatio dato implet, explorantibus in
 * mediis */
vacuum
lux_reticulum_ponere (
    constans f32* minimum,
    constans f32* maximum,
             f32  spatium,
    LuxReticulum* exitus);

/* explorans in solido nihil videt: proximus validus pro eo legitur.
 * @proximi: unus per explorantem; validus se ipsum, nullo valido omnes
 * primum. Axis quisque DXII explorantes capit. Redde: quot validi sint */
i32
lux_reticulum_proximos (
       constans LuxCellae* cellae,
    constans LuxReticulum* r,
                      i32* proximi);

/* Redde: NIHIL si argumentum NIHIL, foci nimii aut memoria deficit.
 * @cellae teneantur dum memoria vivit */
LuxMemoria*
lux_memoriam_creare (
                  Piscina* piscina,
       constans LuxCellae* cellae,
    constans LuxReticulum* reticulum,
      constans LuxPetitio* petitio);

/* focus motus: lux eius iterum computatur, radiis non iactis nisi ad
 * ipsum. @repercussiones: I sat est dum movetur */
b32
lux_memoriam_focum_renovare (
           LuxMemoria* m,
                  i32  index,
    constans LuxFocus* focus,
                  i32  repercussiones);

/* sol motus aut ianua: item */
b32
lux_memoriam_solem_renovare (
      LuxMemoria* m,
    constans f32* ad_solem,
             i32  repercussiones);

/* @exitus: LUX_MEMORIAE_NUMERI * explorantes */
vacuum
lux_memoriam_summare (
    constans LuxMemoria* m,
    constans LuxColores* colores,
                    f32* exitus);

i32
lux_memoriae_explorantes (
    constans LuxMemoria* m);

i32
lux_memoriae_facies (
    constans LuxMemoria* m);

/* irradiantia per pi in loco ex exitu (probationes, facies): idem ac
 * resultus.umbrator. @proximi: lux_reticulum_proximos, ut solidi
 * pondere LUX_PONDUS_SOLIDI legantur; NIHIL: omnes pares */
vacuum
lux_reticulum_legere (
    constans LuxReticulum* r,
             constans i32* proximi,
             constans f32* numeri,
             constans f32* locus,
             constans f32* n,
                      f32* color);

#endif /* LUX_MEMORIA_H */
