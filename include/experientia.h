/* experientia.h - EXPERIENTIA ET GRADUS PERSONAE: quidquid vincitur
 * aliquid docet, gradus quisque punctum artium dat
 *
 * GRADUS non servatur sed ex punctis partis legitur (artes.merita + I):
 * ergo punctum bis dari non potest, et servata vetera gradum habent qui
 * punctis suis respondet. Praeter eum numerus unus est, artes.
 * experientia: quantum iam in gradum PROXIMUM collectum sit. Numeri
 * tabulae si mutantur, nemo gradum amittit.
 *
 * TABULA UNA (MORES in experientia.c; modulus "artes", in ludo ipso
 * mutatur): quid fons quisque det, et quantum gradus poscant. A gradu n
 * ad n + I: primus + (n - I) * crescit.
 *
 * ALIAE PARTES LUDI duas solum vocationes egent:
 *   dare:     experientia_dare(&visus, &artes, &mores,
 *                 EXPERIENTIA_LIMAX, III);        tres limaces
 *   rogare:   experientia_gradus(&artes)          I ..
 * Quod nullus fons est (cursus peractus, res inventa):
 * experientia_addere cum numero ipso. Utraque VERUM reddit si gradus
 * crevit: vocans tunc statim servat; cetera cum visus.restat finitur.
 *
 * FONTEM ADDERE: valor in ExperientiaFons et linea una MORUM.
 *
 * USUS (gradu quoque):
 *   (vacuum)artes_initium_ponere(&artes, mores.initium);
 *   experientia_victos_numerare(&pugna, victi);
 *   si (experientia_curare(&visus, &artes, &mores, victi, dt))
 *       servandae sunt
 */
#ifndef EXPERIENTIA_H
#define EXPERIENTIA_H

/* <aedilis corpus="lib/experientia.c"/> */

#include "latina.h"
#include "artes.h"
#include "constitutio.h"
#include "pugna.h"

#define EXPERIENTIAE_TEXTUS  LXXX
#define EXPERIENTIAE_NUNTIUS 5.0f    /* secundae: gradus novus */

nomen enumeratio {
    EXPERIENTIA_LIMAX = ZEPHYRUM,
    EXPERIENTIA_SPORA,
    EXPERIENTIA_GIGAS,
    EXPERIENTIA_TRUX,
    EXPERIENTIA_TURBA,           /* quinque e turba (harena_turba.h) */
    EXPERIENTIAE_FONTES
} ExperientiaFons;

nomen structura {
    s32 initium;                 /* puncta gradus primi */
    s32 fontes[EXPERIENTIAE_FONTES];
    s32 primus;                  /* a gradu I ad II */
    s32 crescit;                 /* quanto quisque gradus plus poscat */
} ExperientiaMores;

/* linea et nuntius, dum monstrantur. Vacuum initium est */
nomen structura {
    f32 restat;                  /* secundae: linea */
    f32 nuntius;                 /* secundae: gradus novus */
    f32 plenitudo;               /* gradus et pars eius ut pingitur:
                                  * veram lente sequitur */
    s32 additum;                 /* dum linea patet */
    s32 puncta;                  /* dum nuntius patet */
} ExperientiaVisus;

ExperientiaMores
experientia_mores_ordinarii (vacuum);

/* modulum "artes" instituere et @mores (ordinarios) ligare */
b32
experientia_mores_instituere (
         Constitutio* tabula,
    ExperientiaMores* mores,
    ConstitutioCausa* causa);

/* gradus personae, ab I */
s32
experientia_gradus (
    constans Artes* artes);

/* quantum gradus ille poscat ut proximus fiat */
s32
experientia_poscit (
    constans ExperientiaMores* mores,
                          s32  gradus);

/* 0 .. 1: pars gradus proximi iam collecta */
f32
experientia_pars (
               constans Artes* artes,
    constans ExperientiaMores* mores);

/* @numerus experientiae ipsius. VERUM: gradus crevit. Arboribus totis
 * iam emptis nihil additur */
b32
experientia_addere (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          s32  numerus);

/* @quot res eiusdem fontis */
b32
experientia_dare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
              ExperientiaFons  fons,
                          i32  quot);

/* quae hoc gradu pugnae ceciderunt ad @victi adduntur; semel per
 * gradum, post damna omnia. Domini (alienae) hic non sunt */
vacuum
experientia_victos_numerare (
    constans Pugna* pugna,
               i32  victi[EXPERIENTIAE_FONTES]);

/* pro @victi dare, eos vacare, lineam promovere. VERUM: servandum est
 * (gradus crevit, aut linea modo evanuit) */
b32
experientia_curare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          i32  victi[EXPERIENTIAE_FONTES],
                          f32  dt);

/* "Level 5: 1 new skill point!"; @textus EXPERIENTIAE_TEXTUS capit */
vacuum
experientia_textus (
    constans ExperientiaVisus* visus,
               constans Artes* artes,
                    character* textus);

#endif /* EXPERIENTIA_H */
