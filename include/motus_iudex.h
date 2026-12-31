/* motus_iudex.h - IUDEX MOTUS: quid in motu fractum sit
 *
 * Septem genera vitiorum, omnia ex actis (motus_acta.h):
 *   FINIS       mensura sceleti extra fines suos: genu retro, pes
 *               aversus, cubitus ante, caput nimis versum
 *   OS          os longitudinem mutat: membrum divulsum
 *   LAPSUS      pes stans per solum labitur
 *   INFRA       pes infra solum
 *   PERFORAT    manus aut antebracchium intra corpus aut caput
 *   SALTUS      pars uno quadro longe rapitur et statim sistit
 *   HIATUS      circulus non clauditur: finis ab initio distat
 *
 * Quadra vicina eiusdem vitii VITIUM UNUM faciunt, cum summo suo.
 * Fines "fractum", non "pulchrum" separant: motum bonum homo iudicat.
 *
 * DEBITA: vitia nota figurarum veterum in tabula manent (figura,
 * motus, genus, quid, valor) et solum minui possunt; vide
 * probationes/probatio_motus_figurae.c.
 */
#ifndef MOTUS_IUDEX_H
#define MOTUS_IUDEX_H

/* <aedilis corpus="lib/motus_iudex.c"/> */

#include "latina.h"
#include "motus_acta.h"

nomen enumeratio {
    MOTUS_VITIUM_FINIS = ZEPHYRUM,
    MOTUS_VITIUM_OS,
    MOTUS_VITIUM_LAPSUS,
    MOTUS_VITIUM_INFRA,
    MOTUS_VITIUM_PERFORAT,
    MOTUS_VITIUM_SALTUS,
    MOTUS_VITIUM_HIATUS,
    MOTUS_VITIORUM_GENERA
} MotusVitiumGenus;

nomen structura {
    i32 genus;
    i32 quid;        /* FINIS: SceletusMensura; ceteris SceletusOs */
    i32 latus;       /* solum in FINIS */
    i32 in_quo;      /* PERFORAT: SCELETUS_CORPUS aut _CAPUT */
    i32 ab;          /* quadra */
    i32 ad;
    i32 pessimum;    /* quadrum summi */
    f32 valor;       /* gradus; aut centesimae altitudinis figurae */
    f32 finis;       /* quod licebat, eadem unitate */
} MotusVitium;

/* Redde: numerus vitiorum in @vitia scriptorum (ad @capacitatem) */
i32
motus_iudicare (
    constans MotusActa* acta,
           MotusVitium* vitia,
                   i32  capacitas);

/* titulus brevis generis, ad tabulas: "limit", "slide" ... */
constans character*
motus_vitii_genus (
    i32 genus);

/* quid laboret, anglice: "left knee direction", "right foot". Redde:
 * @alveus */
constans character*
motus_vitii_quid (
    constans MotusVitium* v,
               character* alveus,
                     i32  mensura);

/* sententia una anglica sine linea nova. Redde: @alveus */
constans character*
motus_vitium_describere (
      constans MotusActa* acta,
    constans MotusVitium* v,
               character* alveus,
                     i32  mensura);

#endif /* MOTUS_IUDEX_H */
