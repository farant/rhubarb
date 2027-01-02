/* heros.h - HEROES: figurae lusorum, a nobis structae
 *
 * Ossa eadem ac incolarum (incola.h: tituli, ordo, sedes), et insuper
 * GENUA: tibia ex cardine genus pendet, pes ex tibia. Os quodque a
 * cardine suo secundum -y iacet, +z frons est, quies recta. Ergo motus
 * unus, et scansor unus, omnibus convenit.
 *
 * Sarcina, baculum, pilleus partes sunt quae DEMI possunt: post
 * posituram quamlibet (cycli, scansoris, sessoris) celantur.
 *
 * USUS:
 *   statua = heros_vulpes(piscina);
 *   heros_motus_addere(statua, piscina);              (heros_motus.h)
 *   statua_positura(statua, cyclus, tempus, matrices);
 *   heros_partes_celare(matrices, HEROS_PARS_SARCINA);
 */
#ifndef HEROS_H
#define HEROS_H

/* <aedilis corpus="lib/heros.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

/* usque ad HEROIS_PES_DEXTER idem ordo ac IncolaeArticulus */
nomen enumeratio {
    HEROIS_RADIX = ZEPHYRUM,
    HEROIS_CORPUS,
    HEROIS_CAPUT,
    HEROIS_PILLEUS,
    HEROIS_OCULUS_SINISTER,
    HEROIS_OCULUS_DEXTER,
    HEROIS_AURIS_SINISTRA,
    HEROIS_AURIS_DEXTRA,
    HEROIS_BRACCHIUM_SINISTRUM,
    HEROIS_ANTEBRACCHIUM_SINISTRUM,
    HEROIS_BRACCHIUM_DEXTRUM,
    HEROIS_ANTEBRACCHIUM_DEXTRUM,
    HEROIS_CRUS_SINISTRUM,      /* femur, cardo in coxa */
    HEROIS_CRUS_DEXTRUM,
    HEROIS_CAUDA,
    HEROIS_MANUS_SINISTRA,      /* cardo in carpo */
    HEROIS_MANUS_DEXTRA,
    HEROIS_STOLA_ANTERIOR,      /* vacua */
    HEROIS_STOLA_POSTERIOR,     /* vacua */
    HEROIS_MANDIBULA,           /* vacua */
    HEROIS_SACCUS,              /* ex sarcina pendet */
    HEROIS_PES_SINISTER,        /* cardo in talo */
    HEROIS_PES_DEXTER,
    HEROIS_TIBIA_SINISTRA,      /* cardo in genu */
    HEROIS_TIBIA_DEXTRA,
    HEROIS_CAUDA_APEX,
    HEROIS_SARCINA,
    HEROIS_BACULUM,             /* in manu dextra */
    HEROIS_BACULUM_SARCINAE,    /* idem, sarcinae alligatum */
    HEROIS_LACINIA_SINISTRA,    /* tunicae infra cingulum */
    HEROIS_LACINIA_DEXTRA,
    HEROIS_FOCALE,              /* cuspides pendentes */
    HEROIS_PATINA,              /* aerea, ex unco sarcinae a tergo */
    HEROIS_PERSPICILLA,
    HEROIS_PETASI_APEX,         /* cuspis petasi, nutat */
    HEROIS_SCINTILLA,           /* cuspis virgae: scala 0, nisi cum
                                 * magus ferit; lux hic nasci potest */
    HEROIS_PERA,                /* ad coxam sinistram pendet */
    HEROIS_CAUDA_CUSPIS,        /* caudae longae pars tertia */
    HEROIS_FAVILLA,             /* bestiola in umero sinistro */
    HEROIS_FLAMMA,              /* ex favilla ardet; scala = vis */
    HEROIS_RUTABULUM,           /* instrumentum manus sinistrae */
    HEROIS_CUCULLUS,            /* deiectus, a tergo; sursum tractus in
                                 * HEROIS_PILLEO est */
    HEROIS_PALLIUM,             /* pallium longum, in umeris pendet */
    HEROIS_SINUS_SINISTER,      /* manicae amplae pars pendens */
    HEROIS_SINUS_DEXTER,
    HEROIS_ARTICULI
} HeroisArticulus;

/* partes demendae */
#define HEROS_PARS_PILLEUS  I
#define HEROS_PARS_SARCINA  II     /* cum sacco et baculo alligato */
#define HEROS_PARS_BACULUM  IV     /* et in manu et in sarcina; cum
                                    * rutabulo */
#define HEROS_PARS_PERSPICILLA  VIII
#define HEROS_PARS_PERA     XVI    /* lorum eius in corpore manet */
#define HEROS_PARS_FAVILLA  XXXII  /* cum flamma */

/* a manu ad cuspidem virgae magicae */
#define HEROIS_VIRGAE_LONGITUDO  0.62f

/* quo rutabulum e manu stante spectet: x, y, z */
#define HEROIS_RUTABULI_DIRECTIO  -0.42f, -0.72f, 0.62f

/* loca figurae stantis in unitatibus fabricae (pedes in y 0, latus
 * sinistrum +x) et scala quae ea in Statuam ducit */
nomen structura {
                   f32 scala;
    StereometriaVector coxa;
    StereometriaVector genu;
    StereometriaVector talus;
    StereometriaVector umerus;
    StereometriaVector cubitus;
    StereometriaVector carpus;
                   f32 pugnus;    /* a carpo ad medium pugni */
} HerosMensurae;

vacuum
heros_mensurae (
    HerosMensurae* m);

/* NIHIL extra fines */
constans character*
heros_articuli_titulus (
    i32 articulus);

s32
heros_articuli_parens (
    i32 articulus);

/* cardo in figura stante, unitates fabricae */
StereometriaVector
heros_articuli_locus (
    i32 articulus);

/* VERUM si @statua ossa huius capitis habet */
b32
heros_figura_est (
    constans Statua* statua);

/* superficiem habet? (nodus sine ea rete vacuum habere potest) */
b32
heros_nodus_pingitur (
    constans Statua* statua,
                i32  nodus);

/* @partes: HEROS_PARS_*; matrices earum in punctum contrahuntur */
vacuum
heros_partes_celare (
    StereometriaMatrix* matrices,
                   i32  partes);

/* figura cucullum utrumque habet: deiectum (HEROIS_CUCULLUS) et eum qui
 * caput tegit (HEROIS_PILLEUS). Ordo nodorum: HeroisArticulus */
b32
heros_cucullum_habet (
    constans Statua* statua);

/* quies talis figurae: cucullus sursum tam parvus ut non videatur. Qui
 * de cucullis nihil scit, deiectum solum pingit */
vacuum
heros_cucullum_deicere (
    Statua* statua);

/* matrices figurae quae heros_cucullum_habet. @sursum: deiectus et
 * aures celantur, alter plenus fit; aliter ut sunt manent */
vacuum
heros_cucullum_ponere (
    StereometriaMatrix* matrices,
                   b32  sursum);

/* ossa caudae non caudam ferunt sed TRICAM: pinguntur et supra umeros
 * nascuntur. Indices nodorum statuae */
b32
heros_tricam_gerit (
    constans Statua* statua,
                i32  cauda,
                i32  cuspis,
                i32  bracchium);

#endif /* HEROS_H */
