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
    s32 terrae_clivus;    /* terra a litore ad interiora lente surgit:
                           * unitates ubi terra plenissima est */
    s32 asperitas;        /* solum inaequale inter cellas vicinas
                           * (unitates, +-): sine ea aqua in clivis
                           * levibus lineis rectis currit */
    s32 fluminis_limen;   /* cellae per hanc fluentes: flumen */
    s32 lacus_profundum;  /* lacus minus profundus (unitates) non
                           * numeratur: humus uda manet */
    s32 lacus_cellae;     /* lacus paucioribus cellis non numeratur */
    s32 lacus_summum;     /* aqua stans numquam profundior (unitates):
                           * pelvis profundior per FAUCES incisas
                           * exhauritur */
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

/*
 * AQUA (gradus II): aqua in craticula lata deorsum fluit.
 *
 * Fenestra cellarum (x0, z0, latus x latus) computatur. Exitus sunt
 * mare et margo fenestrae. Quaeque pelvis ad punctum effusionis suum
 * impletur: ita LACUS quisque libram suam habet, et ex omni cella via
 * ad exitum est. Pelvis profundior quam 'lacus_summum' non tota
 * impletur: via effusionis eius INCIDITUR (fauces), ut lacus in imo
 * solo maneat et vallis reliqua sicca sit. Ordine [z * latus + x].
 *
 * MARGO: flumen quod fenestram intrat aream supra marginem non
 * numerat; fenestra ergo latior quam pars quae adhibetur sumenda est
 * (bin/orbis -margo mensurat quantum intersit).
 */
#define ORBIS_FLUXUS_NULLUS  VIII     /* exitus: mare aut margo */
#define ORBIS_MARE           (-I)     /* in 'lacus' */

nomen structura {
    s32  x0;          /* cella prima fenestrae */
    s32  z0;
    s32  latus;       /* cellae per latus */
    s32* altitudo;    /* solum: orbis_altitudo, sed ubi fauces incisae
                       * sunt inferius */
    s32* aqua;        /* libra impleta: >= altitudo; supra eam ubi aqua
                       * stat; mare 0 */
     i8* fluxus;      /* 0 .. VII: ad quem vicinum fluit
                       * (orbis_fluxus_vicinus); ORBIS_FLUXUS_NULLUS */
    s32* area;        /* cellae quae per hanc fluunt, ipsa numerata */
    s32* lacus;       /* 0 nullus; > 0 numerus lacus; ORBIS_MARE */
    s32  lacuum;      /* lacus numerati (numeri I .. lacuum) */
} OrbisAqua;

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

/* aquam fenestrae computare; NIHIL si memoria deest aut latus < III */
OrbisAqua*
orbis_aquam_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x0,
                     s32  z0,
                     s32  latus);

/* gressus fluxus 'f' (0 .. VII) in x et z; FALSUM si f exitus est */
b32
orbis_fluxus_vicinus (
    s32  f,
    s32* gressus_x,
    s32* gressus_z);

#endif /* ORBIS_H */
