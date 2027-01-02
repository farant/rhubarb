/*
 * orbis_insula.h - INSULA ex ordine saxorum facta: iugum unum, mons
 * ignifer unus, et saxa ubi natura ea poneret.
 *
 * ORDO (ab antiquissimo): FUNDUS granitum vetus; SCHISTUS lutum olim
 * super fundum, monte surgente pressum, in lateribus iugi, stratis
 * secundum iugum; GRANITUM novum, quod per utrumque ascendit, medium
 * iugum; TOFUS cinis montis igniferi, super omnia iacens, valles
 * implens, deinde a rivis incisus.
 *
 * Semen formam mutat (iugum, flexum, ramum, latus montis igniferi,
 * litora), ordinem non mutat: mons ignifer semper in planitie
 * meridiana calida stat, et flumen maius a granito per schistum et
 * tofum in mare currit.
 *
 * Mare, flumina, lacus ex orbis.h: insula CAMPUM dat, ex quo
 * orbis_aquam_computare aquam ducit. Omnia in puncto fixo.
 *
 * Exemplum:
 *   OrbisMundus  m = orbis_mundus(VII);
 *   OrbisInsula* i;
 *
 *   m.formula.insulae_latus = DXII;
 *   i = orbis_insulam_creare(piscina, &m, 576);
 *   m.campus = &i->campus;
 *   a = orbis_aquam_computare(piscina, &m, i->campus.x0,
 *       i->campus.z0, i->campus.latus);
 */

#ifndef ORBIS_INSULA_H
#define ORBIS_INSULA_H

/* <aedilis corpus="lib/orbis_insula.c"/> */

#include "latina.h"
#include "piscina.h"
#include "fixus.h"
#include "orbis.h"

/* minuta: partes cellae in locis formae */
#define ORBIS_INSULAE_MINUTA     CCLVI
/* infra hoc flumina iugum a monte ignifero non satis separant */
#define ORBIS_INSULAE_LATUS_MINIMUM  CCLVI
#define ORBIS_INSULAE_NODI       XI

/* granum: supra hoc granitum novum, supra illud schistus */
#define ORBIS_GRANI_GRANITUM     (FIXUS_UNUM / II)
#define ORBIS_GRANI_SCHISTUS     (FIXUS_UNUM / XX)

/* unitates: longius a fine confinium non crescit */
#define ORBIS_CONFINII_SUMMUM    CCCXX

enumeratio {
    ORBIS_SAXUM_FUNDUS = 0,      /* granitum vetus planitiei */
    ORBIS_SAXUM_SCHISTUS,
    ORBIS_SAXUM_GRANITUM,
    ORBIS_SAXUM_TOFUS,
    ORBIS_SAXORUM_NUMERUS
};

/* punctum in minutis (cella = ORBIS_INSULAE_MINUTA), centrum insulae
 * 0 0; septentrio z minus */
nomen structura {
    s32 x;
    s32 z;
} OrbisInsulaPunctum;

nomen structura {
    OrbisInsulaPunctum iugum[ORBIS_INSULAE_NODI];
    OrbisInsulaPunctum ramus[II];
                   b32 ramus_est;    /* semen quodque alterum */
    OrbisInsulaPunctum ignifer;      /* medius crater */
    OrbisInsulaPunctum flumen[VI];   /* a iugo ad mare */
                   s32 radius;       /* insulae, minuta */
                   s32 crater;       /* radius lacus, minuta */
} OrbisInsulaForma;

nomen structura {
    OrbisInsulaForma  forma;
         OrbisCampus  campus;
                 s32* altitudo;      /* campus.altitudo */
                 s32* summum;        /* campus.summum */
                 s32* granum;        /* 0 extra iugum .. FIXUS_UNUM */
                 s32* tofus;         /* crassitudo, unitates fixae */
                 s32* tectum;        /* solum ante incisiones tofi */
                 s32* fauces;        /* altitudo faucium vicinarum */
                 s32* confinium_schisti; /* distantia signata, */
                 s32* confinium_tofi;    /* unitates fixae */
                 s32* costa;         /* ab axe iugi, cellae fixae:
                                      * strata schisti eam sequuntur */
                  i8* saxum;         /* ORBIS_SAXUM_* */
                 i32  semen;         /* contactus undantis */
} OrbisInsula;

/* forma sola ex semine et formula.insulae_latus */
OrbisInsulaForma
orbis_insulae_forma (
    constans OrbisMundus* mundus);

/* insula fenestrae latus x latus circa centrum; mundus->campus
 * ignoratur. Redde: NIHIL si memoria deest, insula minor quam
 * ORBIS_INSULAE_LATUS_MINIMUM, aut fenestra minor quam insula */
OrbisInsula*
orbis_insulam_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  latus);

/* idem per filas (opifices.h): @operarii 0 = sine filis, negativum =
 * quot nuclei minus unus. Insula ad bitum eadem est quotquot operarii
 * sunt; omnes finiti sunt cum haec redit */
OrbisInsula*
orbis_insulam_ab_operariis_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  latus,
                     s32  operarii);

/* saxum in puncto mundi (unitates, non cellae): fines inter centra
 * cellarum leniter currunt. Extra fenestram FUNDUS */
s32
orbis_insulae_saxum_in (
    constans OrbisInsula* insula,
                     f32  x,
                     f32  z);

/* DISTANTIA SIGNATA a contactu saxi in unitatibus: > 0 intus, coacta
 * ad ORBIS_CONFINII_SUMMUM. Schistus negativus ubicumque tofus est */
f32
orbis_insulae_schistus_in (
    constans OrbisInsula* insula,
                     f32  x,
                     f32  z);

f32
orbis_insulae_tofus_in (
    constans OrbisInsula* insula,
                     f32  x,
                     f32  z);

/* PARIETES FAUCIUM: tabula lata clivos arduos non fert (vallis_clivus
 * inter cellas), ergo hic latera faucium in tofo in rupem
 * colliguntur. 'solum' est orbis_aquae_solum_in in eodem puncto; redde
 * numquam inferius, ut aqua in imo maneat */
f32
orbis_insulae_solum_in (
    constans OrbisInsula* insula,
                     f32  x,
                     f32  z,
                     f32  solum);

/* CURSUS STRATORUM schisti: vector unitarius horizontalis secundum
 * iugum. Redde FALSUM extra fenestram aut ubi nullus cursus est */
b32
orbis_insulae_cursus_in (
    constans OrbisInsula* insula,
                     f32  x,
                     f32  z,
                     f32* cursus_x,
                     f32* cursus_z);

/* titulus saxi ("schistus"...); NIHIL si ignotum */
constans character*
orbis_saxi_titulus (
    s32 saxum);

#endif /* ORBIS_INSULA_H */
