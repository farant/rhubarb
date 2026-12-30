/*
 * orbis_insulae_loca.h - ubi FORMAE MAGNAE in insula stant: schisti
 * (pinnae, iuga obliqua, cataractae) et graniti (tholi, tholi dimidii,
 * acus, strues)
 *
 * Naturam sequitur. In SCHISTO:
 *   PINNAE     in dorsis eminentibus, ubi molle ablatum est et strata
 *              dura stant; secundum strata currunt
 *   IUGUM      in lateribus lenioribus montis, item secundum strata
 *   CATARACTA  ubi flumen per schistum maxime cadit; secundum cursum
 *              aquae spectat
 *
 * In GRANITO:
 *   ACUS       in crista ipsa, ubi gelu iuncturas densas findit;
 *              secundum iugum
 *   DIMIDIUS   tholus supra vallem fluminis: planum sectum ad vallem
 *              spectat, ut glacies aut flumen latus abstulit
 *   THOLUS     cacumina cetera: petra tota, iuncturae rarae
 *   STRUES     in collibus graniti VETERIS (fundi) planitiei: ibi petra
 *              diu sub terra rosa est, deinde nudata
 *
 * Loci soli: formae ipsae genitorum sunt (genitor_pinnae_schisti.h,
 * genitor_tholus_graniti.h et sorores). Locus quisque totus in saxo suo
 * iacet et, cataractis exceptis, in sicco. Mensurae in UNITATIBUS
 * (unitas II pedes fere).
 *
 * Exemplum:
 *   OrbisInsulaLocus loca[ORBIS_INSULAE_LOCA_MAXIMA];
 *   s32 n = orbis_insulae_loca_schisti(insula, aqua, loca,
 *       ORBIS_INSULAE_LOCA_MAXIMA);
 */

#ifndef ORBIS_INSULAE_LOCA_H
#define ORBIS_INSULAE_LOCA_H

/* <aedilis corpus="lib/orbis_insulae_loca.c"/> */

#include "latina.h"
#include "orbis.h"
#include "orbis_insula.h"

#define ORBIS_INSULAE_LOCA_MAXIMA  CLX

enumeratio {
    ORBIS_LOCUS_CATARACTA = 0,
    ORBIS_LOCUS_PINNAE,
    ORBIS_LOCUS_IUGUM,
    ORBIS_LOCUS_ACUS,
    ORBIS_LOCUS_DIMIDIUS,
    ORBIS_LOCUS_THOLUS,
    ORBIS_LOCUS_STRUES,
    ORBIS_LOCORUM_GENERA
};

nomen structura {
    i32 genus;       /* ORBIS_LOCUS_* */
    f32 x;           /* medium, unitates mundi */
    f32 z;
    /* vector unitarius: pinnis et iugo secundum strata, cataractae
     * quo aqua fluit, tholo dimidio quo planum spectat, acubus
     * secundum iugum, tholo et strui ex semine */
    f32 cursus_x;
    f32 cursus_z;
    f32 longitudo;   /* secundum cursum */
    f32 latitudo;    /* trans cursum; cataractae ZEPHYRUM (vide area) */
    /* cataracta: casus aquae. Pinnae et iuga: supra solum medium.
     * Granitum: supra 'imum', ergo quod solum sub pede differt
     * iam includit */
    f32 altitudo;
    f32 imum;        /* solum infimum sub pede; aqua infra */
    s32 area;        /* cataractae: cellae collectae, ex quibus
                      * latitudo aquae; ceteris ZEPHYRUM */
    i32 semen;       /* genitori dandum */
} OrbisInsulaLocus;

/*
 * orbis_insulae_loca_schisti - loca omnia insulae
 *
 * @aqua:    orbis_aquam_computare eiusdem insulae, fenestra eadem
 *
 * Cataractae primae scribuntur (fluminis insulae ipsius, si qua est;
 * deinde optima quaeque), tum pinnae et iuga ordine cellarum.
 * Redde: numerus scriptorum; ZEPHYRUM si argumentum deest aut
 * fenestrae diversae sunt
 */
s32
orbis_insulae_loca_schisti (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas);

/*
 * orbis_insulae_loca_graniti - loca graniti, ut supra. Ordo: acus,
 * tholi dimidii, tholi, strues. Formae magnae inter se distant ut mons
 * ipse inter eas videatur
 */
s32
orbis_insulae_loca_graniti (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas);

/* titulus generis ("pinnae"...); NIHIL si ignotum */
constans character*
orbis_loci_titulus (
    i32 genus);

#endif /* ORBIS_INSULAE_LOCA_H */
