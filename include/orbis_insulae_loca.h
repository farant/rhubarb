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
 *   CIRCUS     sinus sub crista, ubi vallis oritur: murus arduus a
 *              tergo, lacus parvus in fundo, limen ad vallem apertum.
 *              Umbrosi (ad septentriones, z minus) praeferuntur
 *
 * CIRCI terram ipsam mutant: solum latum sub eis cavandum est, ne per
 * fundum formae emineat. Ordo ergo:
 *   aqua   = orbis_aquam_computare(...)
 *   n      = orbis_insulae_loca_circorum(insula, aqua, loca, cap)
 *   orbis_insulae_circos_fodere(insula, loca, n)
 *   aqua   = orbis_aquam_computare(...) iterum: lacus iam in sinu stat
 *   n      = orbis_insulae_loca_graniti(insula, aqua, loca, n, cap)
 * Sine circis n = ZEPHYRUM et aqua prima manet.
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
    ORBIS_LOCUS_CIRCUS,
    ORBIS_LOCORUM_GENERA
};

nomen structura {
    i32 genus;       /* ORBIS_LOCUS_* */
    f32 x;           /* medium, unitates mundi */
    f32 z;
    /* vector unitarius: pinnis et iugo secundum strata, cataractae
     * quo aqua fluit, tholo dimidio quo planum spectat, acubus
     * secundum iugum, circo ad apertum, tholo et strui ex semine */
    f32 cursus_x;
    f32 cursus_z;
    f32 longitudo;   /* secundum cursum */
    f32 latitudo;    /* trans cursum; cataractae ZEPHYRUM (vide area) */
    /* cataracta: casus aquae. Pinnae et iuga: supra solum medium.
     * Granitum: supra 'imum', ergo quod solum sub pede differt
     * iam includit; circus: crista supra lacum */
    f32 altitudo;
    f32 imum;        /* solum infimum sub pede; circi lacus */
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
 * orbis_insulae_loca_circorum - ubi sinus montis iacere possint,
 * optimus primus, pauci (IV summum). Terra nondum mutatur
 */
s32
orbis_insulae_loca_circorum (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas);

/*
 * orbis_insulae_circos_fodere - terram insulae sub circis cavat: fundus
 * infra lacum, limen ad libram lacus, exitus in apertum. Aqua POSTEA
 * iterum computanda est. Genera cetera in 'loca' neglegit
 *
 * Lacus tum ad 'imum' stat, nisi pelvis superior per sinum exhauritur
 * (fauces, orbis.h): rarissime. Ibi circus SICCUS est, sicut multi in
 * montibus veris: genitori lacus nullus petendus
 */
vacuum
orbis_insulae_circos_fodere (
                  OrbisInsula* insula,
    constans OrbisInsulaLocus* loca,
                          s32  numerus);

/*
 * orbis_insulae_loca_graniti - loca graniti, ut supra. Ordo: acus,
 * tholi dimidii, tholi, strues. Formae magnae inter se distant ut mons
 * ipse inter eas videatur
 *
 * @posita:  tot loca in 'loca' iam scripta sunt (circi): manent, et
 *           nova ab eis quoque distant
 *
 * Redde: numerus omnium, positis numeratis
 */
s32
orbis_insulae_loca_graniti (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  posita,
                     s32  capacitas);

/* titulus generis ("pinnae"...); NIHIL si ignotum */
constans character*
orbis_loci_titulus (
    i32 genus);

#endif /* ORBIS_INSULAE_LOCA_H */
