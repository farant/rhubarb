/* oppidum_locatio.h - UBI ET QUO VERSUM oppidum in mundo stet
 *
 * Oppidum in axibus suis cogitatur (oppidum.h): turris in (0, 0), z
 * DEORSUM, x ad dextram, numeri integri in partibus unitatis. Mundus
 * alios axes habet: hic solus locus est ubi alteri in alteros
 * vertuntur. Generator, res, gressus gyrum nesciunt.
 *
 * DIRECTIONES XVI, ut in oppidum_situs.h: directio in quam z oppidi in
 * mundo spectat. 0: z crescens (meridies); IV: x crescens (oriens);
 * VIII: z decrescens; XII: x decrescens. x oppidi ad (cos, -sin).
 *
 * ARITHMETICA: tabula integra, nullus sinus dum currit. Producta exacta
 * sunt et SEMEL rotundantur, dimidium a nihilo, utroque signo pariter.
 *   directio 0            punctum ipsum plus turris: nihil mutatur
 *   IV, VIII, XII         exacta: unitates integrae integrae manent
 *   ceterae               mundus et retro: ad summum pars I differt
 *
 * QUAE A MUNDO PENDENT (sol, solum, ripa) in axes oppidi vertuntur
 * ANTEQUAM quidquam cogitatur; res finitae numquam vertuntur.
 *
 * USUS:
 *   OppidumLocatioTerra terra;
 *
 *   terra.locatio = oppidum_locatio(292, 1436, libra, XII);
 *   terra.altitudo = mea_altitudo_mundi;  terra.datum = &regio;
 *   o = oppidum_struere(p, &praecepta, oppidum_locatio_altitudo,
 *       &terra);
 *   locata.locatio = oppidum_locatio_matrix(&terra.locatio);
 */
#ifndef OPPIDUM_LOCATIO_H
#define OPPIDUM_LOCATIO_H

/* <aedilis corpus="lib/oppidum_locatio.c"/> */

#include "latina.h"
#include "stereometria.h"

/* partes unitatis mundi: ut OPPIDUM_UNITAS */
#define OPPIDUM_LOCATIO_UNITAS       LXIV
#define OPPIDUM_LOCATIO_DIRECTIONES  XVI

nomen structura {
    s32 x;               /* turris, unitates mundi INTEGRAE */
    s32 z;
    s32 libra;           /* altitudo mundi ubi altitudo oppidi 0 est,
                          * partes */
    s32 directio;        /* 0 .. XV */
} OppidumLocatio;

/* altitudo soli: x, z et exitus in partibus; PURA sit (ut
 * OppidumAltitudo) */
nomen s32 (*OppidumLocatioAltitudo)(
    constans vacuum* datum,
                s32  x,
                s32  z);

nomen structura {
            OppidumLocatio  locatio;
    OppidumLocatioAltitudo  altitudo;   /* in axibus MUNDI, partes */
           constans vacuum* datum;
} OppidumLocatioTerra;

/* directio quaevis ad 0 .. XV redigitur (XVI = 0, -I = XV) */
OppidumLocatio
oppidum_locatio (
    s32 x,
    s32 z,
    s32 libra,
    s32 directio);

/* punctum oppidi (partes) in mundo (partes) */
vacuum
oppidum_locatio_in_mundum (
    constans OppidumLocatio* l,
                        s32  x,
                        s32  z,
                       s32*  mundi_x,
                       s32*  mundi_z);

/* punctum mundi (partes) in oppido (partes) */
vacuum
oppidum_locatio_in_oppidum (
    constans OppidumLocatio* l,
                        s32  mundi_x,
                        s32  mundi_z,
                       s32*  x,
                       s32*  z);

/* vectores: sine loco turris, longitudo eadem */
vacuum
oppidum_locatio_vectorem_in_mundum (
    constans OppidumLocatio* l,
                        s32  x,
                        s32  z,
                       s32*  mundi_x,
                       s32*  mundi_z);

vacuum
oppidum_locatio_vectorem_in_oppidum (
    constans OppidumLocatio* l,
                        s32  mundi_x,
                        s32  mundi_z,
                       s32*  x,
                       s32*  z);

/* idem in unitatibus fluitantibus, picturis et corporibus; altitudo
 * libram accipit */
StereometriaVector
oppidum_locatio_punctum_in_mundum (
    constans OppidumLocatio* l,
         StereometriaVector  punctum);

StereometriaVector
oppidum_locatio_punctum_in_oppidum (
    constans OppidumLocatio* l,
         StereometriaVector  punctum);

/* directio sine loco: sol mundi in axes oppidi */
StereometriaVector
oppidum_locatio_solem_in_oppidum (
    constans OppidumLocatio* l,
         StereometriaVector  sol);

/* statuis oppidi (axes oppidi, unitates) */
StereometriaMatrix
oppidum_locatio_matrix (
    constans OppidumLocatio* l);

/* OppidumAltitudo cuius datum OppidumLocatioTerra est: solum mundi in
 * axibus oppidi, libra subtracta */
s32
oppidum_locatio_altitudo (
    constans vacuum* terra,
                s32  x,
                s32  z);

#endif /* OPPIDUM_LOCATIO_H */
