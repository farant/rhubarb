/* asseclae.h - ASSECLAE: bestiolae quae athletas sequuntur et pro
 * eis pugnant
 *
 * Quaeque ducem habet (athletae alternis), post eum in agmine
 * ambulat, hostem vigilem propinquum petit: accedit, insilit, ferit,
 * resilit. Ipsae tangi non possunt et neminem obstant. Creaturas
 * dormientes et sporas mites non tangunt.
 *
 * OBSTACULA. Ut creaturae in capsis sistuntur et in hiatum non cadunt.
 * Quae a duce relicta est arcu ad eum salit: numquam amittitur.
 *
 * USUS:
 *   asseclae_incipere(&c);           solum novum quoque
 *   post pugna_gradi:
 *   asseclae_gradi(&c, &mores, numerus, &pugna, &pugna_mores,
 *       PUGNA_DT);
 */
#ifndef ASSECLAE_H
#define ASSECLAE_H

/* <aedilis corpus="lib/asseclae.c"/> */

#include "latina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define ASSECLAE_MAXIMUS 12

nomen structura {
    s32 damnum;
    f32 mora;                    /* secundae inter ictus */
    f32 celeritas;
    f32 conspectus;              /* hostem intra hanc a duce petit */
    f32 impulsus;
} AsseclaeMores;

nomen enumeratio {
    ASSECLA_SEQUITUR = ZEPHYRUM,
    ASSECLA_INSILIT,               /* arcu ad hostem */
    ASSECLA_REDIT                  /* arcu ad ducem */
} AsseclaeActus;

nomen structura {
             b32 adest;
             f32 x;
             f32 y;
             f32 z;
             f32 ante_x;
             f32 ante_z;
    AsseclaeActus actus;
             f32 tempus;         /* in actu */
             f32 mora;           /* usque ad ictum proximum */
             f32 haeret;         /* secundae sine progressu */
             i32 meta;           /* creatura aut PUGNA_NEMO */
             f32 ab_x;           /* arcus initium */
             f32 ab_y;
             f32 ab_z;
             b32 currit;         /* pictori: pedes moventur */
} Assecla;

nomen structura {
    Assecla comites[ASSECLAE_MAXIMUS];
      i32 numerus;
} Asseclae;

AsseclaeMores
asseclae_mores_ordinarii (vacuum);

vacuum
asseclae_incipere (
    Asseclae* asseclae);

/* @numerus: quot adsint; novae iuxta ducem apparent. Redde: quot hoc
 * gradu hostem percusserint */
i32
asseclae_gradi (
                  Asseclae* asseclae,
    constans AsseclaeMores* mores,
                        i32  numerus,
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
                        f32  dt);

#endif /* ASSECLAE_H */
