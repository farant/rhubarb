/* viatores.h - VIATORES in viis insulae: quis, unde quo, et ubi quaque
 * hora
 *
 * Locus viatoris ex TEMPORE SOLO sequitur: nihil procedit, nihil
 * servatur. Qui diem dormiendo transit, viatores tanto longius invenit.
 *
 * LEGES:
 *   - Inter fines ponderis (oppida, portum, fodinas, pascua) eunt, eo
 *     frequentius quo graviores et propiores sunt; finis ponderis 0
 *     neminem mittit. Semitas vitant.
 *   - Die ambulant, nocte iuxta viam quiescunt; in fine morantur,
 *     deinde redeunt.
 *   - Circuitus toti in ANNUM ludi cadunt: anno exeunte nemo salit.
 *   - Iter longius quam dimidio anno ambulari potest in stationes
 *     dividitur: viator partem eius unam it et redit.
 *
 * Nihil pingitur, solum ignotum est: status dicit viam et quot unitates
 * a capite eius (terrenum_viae.h locum inde dat).
 *
 * USUS:
 *   v = viatores_creare(piscina, viae, longitudines, pondera, n, semen,
 *       XL);
 *   v->viatores[k].celeritas = 2.0f;
 *   viatores_iter(v, k, tempus, secundae_diei, dies_anni, &iter);
 *   viatores_locus(v, k, iter.progressus, &locus);
 */
#ifndef VIATORES_H
#define VIATORES_H

/* <aedilis corpus="lib/viatores.c"/> */

#include "latina.h"
#include "orbis_viae.h"
#include "piscina.h"

#define VIATORES_MAXIMI      LXIV
#define VIATORES_VIARUM      XLVIII    /* viae in itinere uno */
#define VIATORES_ORTUS       6.0f      /* hora qua ambulare incipiunt */
#define VIATORES_OCCASUS     20.0f
#define VIATORES_DIES_ANNI   XII       /* si vocans annum nescit */
#define VIATORES_MORA        2.0f      /* horae minimae in fine */

enumeratio {
    VIATOR_AMBULAT = 0,
    VIATOR_PERNOCTAT,     /* nox: iuxta viam */
    VIATOR_MORATUR        /* in fine itineris */
};

nomen structura {
    s32 origo;            /* index finis (OrbisBivium.locus) */
    s32 meta;
    s32 viae[VIATORES_VIARUM];
    b32 retro[VIATORES_VIARUM];    /* via a fine ad caput currit */
    s32 viarum;
    f32 longitudo;
    f32 celeritas;        /* unitates in secunda; vocans mutare licet */
    f32 phasis;           /* 0 .. 1 circuitus */
    f32 pars;             /* 0 .. 1: ubi statio itineris longi sit */
    f32 mane;             /* horae: tanto serius ceteris incipit */
    i32 semen;            /* vocanti: vestes, onus */
    f32 morae[II];        /* horae ambulandi minimae in origine, meta */
    s32 hospitii_finis;   /* -I: phasis valet; aliter vide infra */
    f32 hospitii_pars;
} Viator;

nomen structura {
                Viator* viatores;
                   s32  viatorum;
    constans OrbisViae* orbis;
          constans f32* longitudines;
} Viatores;

nomen structura {
    f32 progressus;       /* unitates ab origine */
    s32 directio;         /* I ad metam; -I ad originem */
    i32 status;           /* VIATOR_* */
    /* VIATOR_MORATUR: horae verae, noctibus numeratis */
    f32 mora;             /* ex quo advenit */
    f32 mora_tota;        /* donec abeat */
    f32 unitates;         /* ambulatae in hora */
} ViatorIter;

nomen structura {
    s32 via;
    f32 iter;             /* unitates a capite viae */
    s32 directio;         /* I: qui ab origine it, a capite viae it */
} ViatorLocus;

/*
 * viatores_creare
 *
 * @longitudines: unitates viae cuiusque; vivant, sicut @orbis, quamdiu
 *                viatores
 * @pondera: finis cuiusque dati (ORBIS: OrbisBivium.locus)
 *
 * Redde: NIHIL si argumentum aut memoria deest. Si nulli fines ponderis
 *        iunguntur, viatorum 0
 */
Viatores*
viatores_creare (
               Piscina* piscina,
    constans OrbisViae* orbis,
          constans f32* longitudines,
          constans s32* pondera,
                   s32  finium,
                   i32  semen,
                   s32  numerus);

/* HOSPITIUM: in @finis (0 origo, I meta) saltem @horae ambulandi sit,
 * et medium morae ibi in partem @pars (0 .. 1) anni cadat; statio
 * itineris longi eum finem contineat. Sic plures per annum aequaliter
 * disponuntur. FALSUM: argumentum pravum */
b32
viatores_hospitium_dare (
    Viatores* v,
         s32  index,
         s32  finis,
         f32  horae,
         f32  pars);

/*
 * viatores_iter
 *
 * @tempus: horae ludi a principio anni; ultra annum redit
 * @secundae_diei: quam cito dies currat; quo tardius, eo longius uno
 *                 die ambulatur
 *
 * FALSUM: index aut tempus pravum
 */
b32
viatores_iter (
    constans Viatores* v,
                  s32  index,
                  f32  tempus,
                  f32  secundae_diei,
                  s32  dies_anni,
           ViatorIter* iter);

/* @progressus ultra itineris fines cogitur */
b32
viatores_locus (
    constans Viatores* v,
                  s32  index,
                  f32  progressus,
          ViatorLocus* locus);

#endif /* VIATORES_H */
