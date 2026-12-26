/*
 * orbis.h - STRATA LATA mundi generati (project-specs/orbis-spec.md)
 *
 * ADUMBRATIO gradus I: elevatio (quantum terra hic tollitur) ex iugis
 * montium, et altitudo lata ex ea. Strata cetera (aqua, humus, plaga)
 * gradibus sequentibus accedunt.
 *
 * CELLA LATA: quadratum ORBIS_CELLA unitatum mundi. Coordinatae
 * cellae duo numeri signati; mundus sine fine est. Functiones puncti
 * PURAE sunt (semen et cella dant numerum) et in PUNCTO FIXO (fixus.h)
 * computantur: eadem cella eundem numerum in omni machina dat.
 *
 * IUGA: mundus in REGIONES (ORBIS formula.regio cellarum) dividitur.
 * Quaeque regio NODUM unum habet; nodus MONTANUS est ubi larva lata
 * (strepitus lentus) limen superat. Nodi montani vicini iugo
 * iunguntur. Elevatio prope iugum summa est et cum distantia cadit.
 *
 * Exemplum:
 *   OrbisMundus o = orbis_mundus(VII);
 *   s32 h = orbis_altitudo(&o, 40, -12);     (unitates * FIXUS_UNUM)
 *   f32 unitates = (f32)h / (f32)FIXUS_UNUM;
 */

#ifndef ORBIS_H
#define ORBIS_H

/* <aedilis corpus="lib/orbis.c"/> */

#include "latina.h"
#include "piscina.h"
#include "fixus.h"

/* latus cellae latae in unitatibus mundi */
#define ORBIS_CELLA          XVI
/* latus tegulae in cellis */
#define ORBIS_TEGULA_LATUS   CXXVIII

/* numeri formae mundi; orbis_mundus ordinarios ponit, mutari possunt
 * antequam functiones puncti vocantur */
nomen structura {
    s32 regio;            /* latus regionis iugorum, cellae */
    s32 iugi_latitudo;    /* a crista ad pedem montis, cellae */
    s32 montium_limen;    /* larva supra hoc: nodus montanus
                           * (0 .. FIXUS_UNUM; maius = rariores) */
    s32 montis_altitudo;  /* crista summa supra planum, unitates */
    s32 collium_altitudo; /* colles plani, unitates (supra et infra) */
    s32 continens;        /* latus strepitus terrae et maris, cellae */
    s32 maris_limen;      /* strepitus infra hoc: mare
                           * (0 .. FIXUS_UNUM; maius = plus maris) */
    s32 maris_profundum;  /* fundus maris alti infra aquam, unitates */
    s32 plani_altitudo;   /* terra longe a mari supra aquam, unitates */
} OrbisFormula;

nomen structura {
             s64 semen;
    OrbisFormula formula;
} OrbisMundus;

/* tegula: ORBIS_TEGULA_LATUS x ORBIS_TEGULA_LATUS cellae, ordine
 * [z * latus + x]; cella prima est (x * latus, z * latus) */
nomen structura {
    s32  x;           /* numerus tegulae */
    s32  z;
    s32* elevatio;    /* 0 .. FIXUS_UNUM */
    s32* altitudo;    /* unitates * FIXUS_UNUM; mare infra 0 */
} OrbisTegula;

/* mundus cum numeris ordinariis */
OrbisMundus
orbis_mundus (
    s64 semen);

/* ELEVATIO cellae: 0 (planum) .. FIXUS_UNUM (crista summa) */
s32
orbis_elevatio (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* TERRA: 0 (mare altum) .. FIXUS_UNUM (longe a mari); litus ubi
 * formula.maris_limen transitur */
s32
orbis_terra (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* ALTITUDO LATA cellae in unitatibus * FIXUS_UNUM; aqua maris in 0 */
s32
orbis_altitudo (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z);

/* tegulam creare et implere; NIHIL si memoria deest. Valores iidem
 * sunt ac functionum puncti */
OrbisTegula*
orbis_tegulam_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x,
                     s32  z);

#endif /* ORBIS_H */
