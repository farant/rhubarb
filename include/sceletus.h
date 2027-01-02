/* sceletus.h - SCELETUS COMMUNIS: ossa figurarum bipedum, nomina,
 * directiones quietis, fines articulorum
 *
 * UNUM SCELETON omnibus: heroibus, incolis, scansori, personis emptis.
 * Ossa per TITULUM nodi inveniuntur (ordo nodorum nihil valet); tituli
 * domus latini sunt ("tibia_sin"), emptorum anglici ("shin_l").
 *
 * QUIES: figura stat, frons +z, sursum +y, sinistra +x. Bracchia et
 * crura pendent (-y) aut paulum patent; genua et digiti pedum ANTE
 * spectant, cubiti RETRO.
 *
 * MENSURAE (gradus) ex LOCIS articulorum sumuntur, non ex rotationibus
 * nodorum: quomodo figura os suum gyret nihil refert, quo genu spectet
 * refert. Mensura quae in positura nihil certi dicit (genu rectum
 * nusquam spectat) VALET FALSUM habet.
 *
 * VARIATIONES: os quod deest (genu statuae sine tibia) mensuras suas
 * non habet, cetera manent. Aves et digitigradi: SCELETUS_GENU_RETRO.
 *
 * USUS:
 *   si (sceletus_legere(&s, statua, tituli, piscina))
 *   {
 *       statua_positura(statua, cyclus, tempus, matrices);
 *       sceletus_habitum_metiri(&s, matrices, &habitus);
 *       ... habitus.mensurae[I][SCELETUS_GENU_POLUS] ...
 *   }
 */
#ifndef SCELETUS_H
#define SCELETUS_H

/* <aedilis corpus="lib/sceletus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

/* os sinistrum + I = os dextrum */
nomen enumeratio {
    SCELETUS_PELVIS = ZEPHYRUM,   /* radix figurae */
    SCELETUS_CORPUS,
    SCELETUS_CAPUT,
    SCELETUS_BRACCHIUM,
    SCELETUS_BRACCHIUM_DEXTRUM,
    SCELETUS_ANTEBRACCHIUM,
    SCELETUS_ANTEBRACCHIUM_DEXTRUM,
    SCELETUS_MANUS,
    SCELETUS_MANUS_DEXTRA,
    SCELETUS_CRUS,                /* femur; sine tibia crus totum */
    SCELETUS_CRUS_DEXTRUM,
    SCELETUS_TIBIA,
    SCELETUS_TIBIA_DEXTRA,
    SCELETUS_PES,
    SCELETUS_PES_DEXTER,
    SCELETUS_CAUDA,
    SCELETI_OSSA
} SceletusOs;

/* gradus. Quae lateris sunt in utroque latere idem significant: foras
 * positivum est */
nomen enumeratio {
    SCELETUS_CUBITUS_FLEXIO = ZEPHYRUM,  /* 0 rectus */
    SCELETUS_CUBITUS_POLUS,      /* quo cubitus spectet: 0 retro
                                  * (bracchio pendente), + foras,
                                  * 180 ANTE: impossibile */
    SCELETUS_COXA_FLEXIO,        /* + ante */
    SCELETUS_COXA_ABDUCTIO,      /* + foras */
    SCELETUS_GENU_FLEXIO,
    SCELETUS_GENU_POLUS,         /* 0 ante, + foras, 180 RETRO */
    SCELETUS_PES_GYRUS,          /* digiti: 0 ante, + foras */
    SCELETUS_PES_INCLINATIO,     /* 0 ad perpendiculum tibiae, + digiti
                                  * deorsum */
    SCELETUS_CAPUT_GYRUS,        /* contra corpus; lateris unius */
    SCELETUS_CAPUT_NUTUS,        /* + deorsum */
    SCELETUS_TRUNCUS_FLEXIO,     /* contra pelvim, quoquo */
    SCELETI_MENSURAE
} SceletusMensura;

nomen structura {
    constans character* titulus;    /* anglice, ad monstrandum */
                   f32  minimum;
                   f32  maximum;
                   b32  lateris;    /* FALSUM: solum in latere primo */
} SceletusFines;

#define SCELETUS_LATERA       II
#define SCELETUS_SOLEAE       XXXII  /* puncta plantae maxima */
#define SCELETUS_FASCIAE      XVI
#define SCELETUS_CUNEI        XVI

#define SCELETUS_GENU_RETRO   I      /* avis: 'genu' talus est */

/* corpus aut caput ut tonna: per altitudinem et circuitum radius
 * superficiei, in spatio quietis ab origine ossis */
nomen structura {
                   b32 adest;
                   f32 imum;
                   f32 summum;
    StereometriaVector medium;       /* axis; y neglegitur */
                   f32 radii[SCELETUS_FASCIAE][SCELETUS_CUNEI];
} SceletusTonna;

nomen structura {
             constans Statua* statua;
                      chorda* tituli;
                         s32  nodi[SCELETI_OSSA];   /* -1: deest */
                         i32  formae;     /* SCELETUS_GENU_RETRO */
                         f32  altitudo;   /* quietis */
          StereometriaMatrix* quies;      /* nodorum */
    /* axes canonici in spatio ossis: frons (+z), sursum (+y) */
          StereometriaVector frontes[SCELETI_OSSA];
          StereometriaVector sursa[SCELETI_OSSA];
    /* puncta extrema plantae in spatio ossis plantae */
                         s32 plantae[SCELETUS_LATERA];
          StereometriaVector soleae[SCELETUS_LATERA][SCELETUS_SOLEAE];
                         i32 solearum[SCELETUS_LATERA];
                         b32 pes_aversus[SCELETUS_LATERA];  /* forma
                                      * pedis retro spectat */
               SceletusTonna corpus;
               SceletusTonna caput;
    /* pondus nodi: area superficiei et medium eius, in spatio nodi */
                         f32* pondera;
          StereometriaVector* media;
} Sceletus;

nomen structura {
    StereometriaVector loci[SCELETI_OSSA];
                   f32 mensurae[SCELETUS_LATERA][SCELETI_MENSURAE];
                   b32 valet[SCELETUS_LATERA][SCELETI_MENSURAE];
                   f32 imum[SCELETUS_LATERA];     /* planta supra y 0 */
    StereometriaVector gravitas;                  /* medium ponderis */
} SceletusHabitus;

/* titulus domus ("tibia_sin"); NIHIL extra fines */
constans character*
sceletus_os_titulus (
    i32 os);

/* anglice, ad monstrandum: "left shin" */
constans character*
sceletus_os_anglice (
    i32 os);

/* os cui nomen hoc est, latine aut anglice; -1: nullum */
s32
sceletus_os_ex_titulo (
    chorda titulus);

constans SceletusFines*
sceletus_fines (
    i32 mensura);

/* @tituli: nodorum, ordine nodorum (StatuaFructus.tituli). Statua cum
 * titulis manere debet dum sceletus vivit. FALSUM: figura haec
 * bipes non est (corpus aut crura desunt) aut memoria deficit */
b32
sceletus_legere (
           Sceletus* s,
    constans Statua* statua,
             chorda* tituli,
            Piscina* piscina);

/* ut sceletus_legere sine tonnis corporis et capitis, quae pretium fere
 * totum sunt (radii CCLVI per omnia triangula, bis). sceletus_intra
 * tum nihil intus invenit. Dum luditur haec vocetur */
b32
sceletus_ossa_legere (
           Sceletus* s,
    constans Statua* statua,
             chorda* tituli,
            Piscina* piscina);

/* @matrices: statua->nodorum, ut statua_positura dat */
vacuum
sceletus_habitum_metiri (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                SceletusHabitus* habitus);

/* punctum @k plantae lateris @latus in spatio figurae */
StereometriaVector
sceletus_soleam_locare (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                            i32  latus,
                            i32  k);

/* quam alte punctum @p intra corpus (@os SCELETUS_CORPUS) aut caput
 * (SCELETUS_CAPUT) sit; negativum aut nullum: extra */
f32
sceletus_intra (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
                            i32  os,
             StereometriaVector  p);

/* nodum @nodus cum omnibus liberis movet: @m in spatio in quo matrices
 * sunt */
vacuum
sceletus_partem_movere (
        constans Statua* statua,
     StereometriaMatrix* matrices,
                    s32  nodus,
     StereometriaMatrix  m);

/* paria articulorum quae linea iungantur, ad pingendum */
#define SCELETUS_IUNCTURAE  XIV

/* nodi paris @index; @latus: 0 medium, I sinistrum, II dextrum.
 * FALSUM: par in figura deest */
b32
sceletus_iuncturam_dare (
    constans Sceletus* s,
                  i32  index,
                  s32* ab,
                  s32* ad,
                  i32* latus);

#endif /* SCELETUS_H */
