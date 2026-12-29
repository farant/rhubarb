/* telum.h - TELUM: quid lusor manu teneat (glans aut arcus), et quando
 * bulla tenta aut soluta iactum det
 *
 * Numeri et regulae solae: nec pugna, nec fenestra, nec bullae. Idem in
 * hypogeo (harena_iactus.h) et ubi oculus dirigit.
 *
 * GLANS: dum bulla tenetur iacitur, quamdiu copia et mora sinunt.
 * ARCUS: tenta tendit, soluta mittit. Ictus brevis sagittam debilem dat,
 * arcus plenus celerem, longam, duplo damno. Arcus copiam non habet.
 *
 * USUS, gradu quoque:
 *   forma = telum_forma(manus.telum, modi)      (aut forma sua)
 *   si (telum_manum_gradi(&manus, &mores, &forma, tenet, dt, &emissa))
 *       missilia_dirigere(&m, &emissa, lusor, x, y, z, dx, dy, dz);
 *   manus.tensio: 0 .. 1, pictori
 */
#ifndef TELUM_H
#define TELUM_H

/* <aedilis corpus="lib/telum.c"/> */

#include "latina.h"
#include "arcus.h"
#include "iactus.h"

nomen enumeratio {
    TELUM_GLANS = ZEPHYRUM,
    TELUM_ARCUS,
    TELA
} Telum;

nomen structura {
    s32 copia;                   /* glandes in manu, summa */
    f32 refectio;                /* secundae per glandem */
    f32 mora;                    /* inter glandes, bulla tenta */
    f32 tensio;                  /* secundae ad arcum plenum */
} TelumMores;

nomen structura {
          Telum telum;
            s32 glandes;
            f32 refectio;        /* 0 .. 1 glandis proximae */
            f32 mora;            /* usque ad iactum proximum */
            f32 tensio;          /* 0 .. 1 */
            b32 tendit;          /* bulla tenta est */
            i32 series;          /* sagittae adhuc mittendae */
    IactusForma emissa;          /* seriei */
} TelumManus;

TelumMores
telum_mores_ordinarii (vacuum);

/* Anglice: "Acorn", "Bow" */
constans character*
telum_titulus (
    Telum telum);

/* forma simplex cum modis suis (vexilla IactusModus aut ArcusModus) */
IactusForma
telum_forma (
    Telum telum,
      i32 modi);

/* tituli et descriptiones modorum teli cuiuslibet */
constans character*
telum_modi_titulus (
    Telum telum,
      i32 modus);

constans character*
telum_modi_descriptio (
    Telum telum,
      i32 modus);

/* manus plena, nihil tenditur; telum manet */
vacuum
telum_manum_implere (
             TelumManus* manus,
    constans TelumMores* mores);

/* quod tenditur sine iactu remittitur */
vacuum
telum_manum_laxare (
    TelumManus* manus);

/* telum aliud; idem: nihil fit */
vacuum
telum_mutare (
    TelumManus* manus,
         Telum  telum);

/* gradus unus. VERUM: nunc iaciendum est, forma in @emissa */
b32
telum_manum_gradi (
              TelumManus* manus,
     constans TelumMores* mores,
    constans IactusForma* forma,
                     b32  tenet,
                     f32  dt,
             IactusForma* emissa);

/* sagitta quam arcus nunc, @tensio 0 .. 1, mitteret */
IactusForma
telum_tensa (
    constans IactusForma* forma,
                     f32  tensio);

#endif /* TELUM_H */
