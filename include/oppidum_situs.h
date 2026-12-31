/* oppidum_situs.h - UBI OPPIDA STENT: loca in insula generata quaerere et
 * aestimare, antequam quidquam aedificatur
 *
 * Oppidum in clivo cogitatur: turris in puncto summo, domus deorsum
 * versus DIRECTIONEM, vallis ad imum. Pro quoque loco et directione
 * tota area legitur (OPPIDUM_SITUS_LATITUDO x LONGITUDO) et VIRTUTES
 * singulae numerantur, 0 .. M: homo igitur videre potest cur locus
 * placeat. Pretium summa earum ponderata est (OppidumSitusMores).
 *
 *   CLIVUS    descensus medius: neque campus neque rupes
 *   AEQUUM    quam prope planum inclinatum solum sit: parum fodiendum
 *   TURRIS    tuber aut sella post turrim: locus defendi potest
 *   DORSUM    latera utrimque cadunt
 *   RUPES     praeceps sub domibus imis
 *   TOFUS     pars areae in tofo
 *   AQUA      flumen aut lacus prope, neque longe infra
 *   VIA       via carraria leniter ad imum oppidum ducit
 *   VICTUS    agri plani circa, mare aut lacus piscosus
 *
 * Quod fieri non potest non aestimatur sed REICITUR: aqua in area,
 * opus alienum (castellum, castra, antrum, formae petrae), clivus extra
 * fines, via nulla.
 *
 * Terra per functionem legitur, in partibus OPPIDUM_SITUS_UNITATIS
 * integris; omnia deinde numeris integris fiunt. Terra eadem, loca
 * eadem in omni machina. Nec castella nec oppidum.h noscit: vocans dat
 * quae loca teneantur, et accipit punctum turris et directionem.
 *
 * VIA hic ex tabula lata iudicatur. Num oppidum ipsum stet et ambulari
 * possit, generator eius dicit (oppidum_iudicium.h): locus nondum
 * probatus est dum is non iudicavit.
 *
 * USUS:
 *   mores = oppidum_situs_mores_ordinarii();
 *   terra.orbis    = orbis;                  (orbis_terrenum.h)
 *   terra.altitudo = mea_altitudo;  terra.datum = &regio;
 *   n = oppidum_situs_quaerere(piscina, &terra, &mores, tenentur, quot,
 *       loca, XII);
 *   loca[0] optimus est
 */
#ifndef OPPIDUM_SITUS_H
#define OPPIDUM_SITUS_H

/* <aedilis corpus="lib/oppidum_situs.c"/> */

#include "latina.h"
#include "orbis_terrenum.h"
#include "piscina.h"

/* partes unitatis mundi in altitudinibus */
#define OPPIDUM_SITUS_UNITAS      LXIV
#define OPPIDUM_SITUS_DIRECTIONES XVI
/* area quam oppidum tegit, unitates mundi: a turri deorsum */
#define OPPIDUM_SITUS_LATITUDO    112
#define OPPIDUM_SITUS_LONGITUDO   96
/* cellae collectae a quibus aqua fluens flumen est (ut orbis_mundus),
 * non rivulus */
#define OPPIDUM_SITUS_FLUMEN     D

enumeratio {
    OPPIDUM_VIRTUS_CLIVUS = 0,
    OPPIDUM_VIRTUS_AEQUUM,
    OPPIDUM_VIRTUS_TURRIS,
    OPPIDUM_VIRTUS_DORSUM,
    OPPIDUM_VIRTUS_RUPES,
    OPPIDUM_VIRTUS_TOFUS,
    OPPIDUM_VIRTUS_AQUA,
    OPPIDUM_VIRTUS_VIA,
    OPPIDUM_VIRTUS_VICTUS,
    OPPIDUM_VIRTUTES
};

/* altitudo soli in puncto (unitates mundi), in partibus
 * OPPIDUM_SITUS_UNITATIS; PURA sit */
nomen s32 (*OppidumSitusAltitudo)(
    constans vacuum* datum,
                s32  x,
                s32  z);

nomen structura {
    constans OrbisTerrenum* orbis;     /* insula ex saxis non necessaria:
                                        * sine ea tofus nullus est */
       OppidumSitusAltitudo  altitudo;
            constans vacuum* datum;
} OppidumSitusTerra;

/* locus iam tentus: circulus, unitates mundi */
nomen structura {
    s32 x;
    s32 z;
    s32 radius;
} OppidumSitusTentus;

nomen structura {
    s32 pondera[OPPIDUM_VIRTUTES];
    s32 clivus_minimus;     /* millesimae: descensus per viam planam */
    s32 clivus_maximus;
    s32 spatium;            /* inter loca reddita, unitates */
    s32 aqua_longissima;    /* unitates: ultra hoc AQUA nulla */
} OppidumSitusMores;

nomen structura {
    s32 x;                  /* turris, unitates mundi */
    s32 z;
    s32 directio;           /* 0 .. XV: quo oppidum descendit; 0 z
                             * crescens (meridies), IV x crescens */
    s32 pretium;            /* 0 .. M */
    s32 virtutes[OPPIDUM_VIRTUTES];
    s32 altitudo;           /* soli ad turrim, partes */
    s32 descensus;           /* a turri ad imum areae, partes */
    s32 rupes;              /* praeceps sub areae imo, partes; 0 nullum */
    s32 fossio;             /* solum a plano inclinato distans, media,
                             * partes */
    s32 aqua;               /* distantia aquae dulcis, unitates; -I
                             * nulla prope */
    b32 mare;               /* mare prope */
} OppidumSitus;

OppidumSitusMores
oppidum_situs_mores_ordinarii (
    vacuum);

/* vector directionis, partes ex 1024; FALSUM extra fines */
b32
oppidum_situs_directio (
    s32  directio,
    s32* d_x,
    s32* d_z);

/*
 * oppidum_situs_quaerere - loca optima insulae, optimus primus
 *
 * @tenentur: circuli quos area tangere non debet; NIHIL si nulli
 * @loca:     exitus, 'capacitas' capiat
 *
 * Redde: numerus locorum; ZEPHYRUM si argumentum deest, memoria
 *        deficit aut locus nullus idoneus est
 */
s32
oppidum_situs_quaerere (
                         Piscina* piscina,
      constans OppidumSitusTerra* terra,
      constans OppidumSitusMores* mores,
     constans OppidumSitusTentus* tenentur,
                             s32  tentorum,
                    OppidumSitus* loca,
                             s32  capacitas);

/* titulus virtutis ("clivus"...); NIHIL si ignota */
constans character*
oppidum_situs_virtutis_titulus (
    s32 virtus);

#endif /* OPPIDUM_SITUS_H */
