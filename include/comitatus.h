/* comitatus.h - COMITATUS: bestiolae quae athletas sequuntur et pro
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
 *   comitatus_incipere(&c);           solum novum quoque
 *   post pugna_gradi:
 *   comitatus_gradi(&c, &mores, numerus, &pugna, &pugna_mores,
 *       PUGNA_DT);
 */
#ifndef COMITATUS_H
#define COMITATUS_H

/* <aedilis corpus="lib/comitatus.c"/> */

#include "latina.h"
#include "pugna.h"
#include "pugna_mores.h"

#define COMITATUS_MAXIMUS 12

nomen structura {
    s32 damnum;
    f32 mora;                    /* secundae inter ictus */
    f32 celeritas;
    f32 conspectus;              /* hostem intra hanc a duce petit */
    f32 impulsus;
} ComitatusMores;

nomen enumeratio {
    COMES_SEQUITUR = ZEPHYRUM,
    COMES_INSILIT,               /* arcu ad hostem */
    COMES_REDIT                  /* arcu ad ducem */
} ComitisActus;

nomen structura {
             b32 adest;
             f32 x;
             f32 y;
             f32 z;
             f32 ante_x;
             f32 ante_z;
    ComitisActus actus;
             f32 tempus;         /* in actu */
             f32 mora;           /* usque ad ictum proximum */
             f32 haeret;         /* secundae sine progressu */
             i32 meta;           /* creatura aut PUGNA_NEMO */
             f32 ab_x;           /* arcus initium */
             f32 ab_y;
             f32 ab_z;
             b32 currit;         /* pictori: pedes moventur */
} Comes;

nomen structura {
    Comes comites[COMITATUS_MAXIMUS];
      i32 numerus;
} Comitatus;

ComitatusMores
comitatus_mores_ordinarii (vacuum);

vacuum
comitatus_incipere (
    Comitatus* comitatus);

/* @numerus: quot adsint; novae iuxta ducem apparent. Redde: quot hoc
 * gradu hostem percusserint */
i32
comitatus_gradi (
                  Comitatus* comitatus,
    constans ComitatusMores* mores,
                        i32  numerus,
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
                        f32  dt);

#endif /* COMITATUS_H */
