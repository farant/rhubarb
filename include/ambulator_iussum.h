/*
 * ambulator_iussum.h - IUSSA portus rogationum ambulatoris: linea
 * textus in iussum vertitur, et visus praesens in optiones initii
 *
 * Portus rogationum (tools/ambulator.c, -rogationes) ordinarie LEGIT
 * tantum. Cum -rogationes II ambulator IUSSA quoque accipit, quae
 * ludum currentem mutant. Haec bibliotheca lineam solam iudicat:
 * verbum agnoscit, numeros legit, limites servat. NIHIL ipsa mutat;
 * ambulator iussum perficit per eosdem positores quibus optiones
 * initii utuntur.
 *
 * VERBA:
 *   i X Z          persona ad locum X Z it (unitates mundi)
 *   specta G [I]   oculus: gyrus G graduum [0, 360), inclinatio I
 *                  graduum (omissa: manet)
 *   hora H         hora diei [0, 24), fracta licet (11.5)
 *   tempus-anni N  0 ver, I aestas, II autumnus, III hiems
 *   aura N [S]     -1: aura ex semine redit; 0 .. IV: genus coactum,
 *                  ad quod aura LENTE tendit; S = 1: statim plena
 *   nubes N        -1: ex aura; 0 .. C: centesimae coactae
 *   persona G      persona proxima (I) aut prior (-1), ut claves ] [
 *
 * VISUS (ambulator_visus_scribere): status ludi praesens ut optiones
 * initii, quibus ambulator alter in eodem loco, eadem hora et aura
 * incipit. Rogatio 'mandatum' eas dat.
 */

#ifndef AMBULATOR_IUSSUM_H
#define AMBULATOR_IUSSUM_H

/* <aedilis corpus="lib/ambulator_iussum.c"/> */

#include "latina.h"

/* locus maximus: idem ac -initium-x et -initium-z */
#define AMBULATOR_IUSSUM_LOCUS_MAXIMUS       100000.0f
/* inclinatio oculi liberi (mundus_latus.h) */
#define AMBULATOR_IUSSUM_INCLINATIO_MINIMA   (-80.0f)
#define AMBULATOR_IUSSUM_INCLINATIO_MAXIMA   60.0f

nomen enumeratio {
    AMBULATOR_IUSSUM_NULLUM = ZEPHYRUM,   /* linea iussum non est */
    AMBULATOR_IUSSUM_IRE,
    AMBULATOR_IUSSUM_SPECTARE,
    AMBULATOR_IUSSUM_HORA,
    AMBULATOR_IUSSUM_TEMPUS_ANNI,
    AMBULATOR_IUSSUM_AURA,
    AMBULATOR_IUSSUM_NUBES,
    AMBULATOR_IUSSUM_PERSONA,
    AMBULATOR_IUSSUM_CLAVIS        /* codex litterae pressae */
} AmbulatorIussumGenus;

nomen structura {
                   s32  genus;        /* AmbulatorIussumGenus */
                   f32  numeri[II];
                   s32  numerorum;    /* quot numeri dati */
    constans character* error;        /* NIHIL: iussum valet */
} AmbulatorIussum;

/*
 * ambulator_iussum_legere - lineam (NUL terminatam) iudicare
 *
 * Reddit: VERUM si verbum primum lineae verbum iussi est; iussum
 * tunc aut valet (error NIHIL) aut causam recusationis fert (numeri
 * desunt, superflui, non numeri, extra limites). FALSUM si linea
 * iussum non est (genus NULLUM): rogatio legens aut verbum ignotum.
 */
b32
ambulator_iussum_legere (
    constans character* linea,
       AmbulatorIussum* iussum);

/* status ludi quem ambulator alter repetere potest */
nomen structura {
    s64 semen;         /* -terrenum */
    s32 orbis;         /* -orbis; 0: sine insula, non scribitur */
    f32 x;
    f32 z;
    f32 gyrus;         /* gradus */
    f32 inclinatio;    /* gradus */
    b32 horologium;    /* FALSUM: hora non scribitur */
    f32 hora;          /* [0, 24) */
    s32 tempus_anni;
    b32 aura_valet;    /* FALSUM: aura et nubes non scribuntur */
    s32 aura;          /* genus praesens */
    f32 nubes;         /* copia praesens, [0, 1] */
} AmbulatorVisus;

/*
 * ambulator_visus_scribere - visum ut optiones initii scribere
 * ("-terrenum 7 -initium-x 750 ..."), NUL terminatum, sine linea
 * nova. Locus ad unitatem, anguli ad gradum, hora ad minutam, nubes
 * ad centesimam rotundantur.
 *
 * Reddit: longitudinem scriptam; ZEPHYRUM si argumenta NIHIL aut
 * capacitas non sufficit (meta tunc vacua)
 */
s32
ambulator_visus_scribere (
    constans AmbulatorVisus* visus,
                  character* meta,
                        s32  capacitas);

#endif /* AMBULATOR_IUSSUM_H */
