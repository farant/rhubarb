/* saltator_lusor.h - LUSOR saltatoris: ex voluntate motum facit
 *
 * Functio pura gradus fixi: neque claves neque horologium novit.
 * Capsas collisio.h iudicat; hic solum celeritas et tempora saltus
 * sunt.
 *
 * SALTUS: vis per altitudinem et tempus ad summum datur. Clavis ante
 * summum liberata ascensum incidit (saltus brevis). MORA MARGINIS:
 * paulo post marginem adhuc salire licet; MORA SALTUS: clavis paulo
 * ante solum pressa in tactu valet. Ad summum gravitas minuitur dum
 * clavis tenetur. IN AERE saltus tot licent quot mores dant
 * (saltus_aeris): clavis denuo pressa.
 *
 * VENIA (mores): caput angulum vix tangens circa eum labitur; pes
 * marginem vix non attingens in eum tollitur; clavis paulo ante solum
 * pressa saltum in aere non consumit. Qui a VECTORE salit motum eius
 * secum fert, et celeritas maior in aere lente tantum minuitur.
 */
#ifndef SALTATOR_LUSOR_H
#define SALTATOR_LUSOR_H

/* <aedilis corpus="lib/saltator_lusor.c"/> */

#include "latina.h"
#include "collisio.h"
#include "saltator_mores.h"

#define SALTATOR_LUSORIS_LATITUDO  0.8f
#define SALTATOR_LUSORIS_ALTITUDO  1.6f

nomen structura {
    f32 x;                  /* -1 .. 1 */
    b32 deorsum;            /* tenta */
    b32 saltus;             /* clavis tenta; ictus hic ex mutatione
                             * agnoscitur */
} SaltatorVoluntas;

nomen structura {
    CollisioCorpus corpus;
               f32 vx;
               f32 vy;
               f32 margo;       /* secundae in quibus salire licet */
               f32 petitus;     /* secundae in quibus petitio valet */
               f32 facies;      /* 1 dextrorsum, -1 sinistrorsum */
               b32 in_solo;
               b32 ascendit;    /* saltus nondum incisus */
               b32 saltus_prior;    /* clavis gradu priore */
               i32 saltus_usi;      /* in aere, ex quo solum reliquit */
               f32 vectoris_vx;     /* soli mobilis; vocans ponit */
               f32 vectoris_vy;
               f32 despicit;        /* secundae: deorsum tenta, stans */
               f32 fuga;            /* secundae fugae residuae */
               f32 fugae_vx;        /* cum signo */
} SaltatorLusor;

/* lusorem quietum ponere: @x medium, @pes imum. Clavis saltus pro
 * tenta habetur: qui eam ante tenebat non statim salit */
vacuum
saltator_lusor_ponere (
    SaltatorLusor* lusor,
              f32  x,
              f32  pes);

/* FUGA: per @tempus secundas recta it, in aere sine gravitate, deinde
 * celeritate cursus pergit. Saltus et paries eam abrumpunt. @x: quo
 * tendit; 0: quo spectat. An liceat vocans iudicat */
vacuum
saltator_lusor_fugere (
    SaltatorLusor* lusor,
              f32  x,
              f32  celeritas,
              f32  tempus);

/* gradus unus @dt secundarum. Vectores iam moti esse debent
 * (collisio_capsam_movere). Redde: VERUM si hoc gradu saluit */
b32
saltator_lusor_gradi (
                SaltatorLusor* lusor,
       constans SaltatorMores* mores,
    constans SaltatorVoluntas* voluntas,
       constans CollisioCapsa* capsae,
                          i32  numerus,
                          f32  dt);

f32
saltator_lusor_x (
    constans SaltatorLusor* lusor);

f32
saltator_lusor_pes (
    constans SaltatorLusor* lusor);

#endif /* SALTATOR_LUSOR_H */
