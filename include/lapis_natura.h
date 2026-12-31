/* lapis_natura.h - NATURA CIRCA LAPIDES SCRIPTOS: herbae, saxa cum
 * musco, arbores autumni incipientis, lux vespertina
 *
 * Formae semel struuntur et saepe locantur; ubi stent vocans dicit.
 * Nihil de ludo scit.
 */

#ifndef LAPIS_NATURA_H
#define LAPIS_NATURA_H

/* <aedilis corpus="lib/lapis_natura.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

#define NATURAE_HERBARUM   III
#define NATURAE_ARBORUM    IV        /* piceae II, aceres II */

nomen structura {
    FormaLocanda herbae[NATURAE_HERBARUM];
    FormaLocanda arbores[NATURAE_ARBORUM];
    FormaLocanda saxa[II];             /* saxum, muscus super id */
} LapisNatura;

/* fors in [0, 1); @status a vocante */
f32
natura_fors (
    i32* status);

f32
natura_inter (
     i32* status,
     f32  minimum,
     f32  maximum);

b32
lapis_naturam_struere (
    LapisNatura* n,
        Piscina* piscina);

/* gleba coloris unius, magnitudinis unitatis */
b32
natura_glebam_struere (
         Piscina* piscina,
             f32  rubrum,
             f32  viride,
             f32  caeruleum,
             f32  planities,
             i32  semen,
             b32  lucens,
             b32  sine_umbra,
    FormaLocanda* forma);

/* cum scala sua: herbae, saxa, particulae */
vacuum
natura_locare (
            StatuaLocatae* index,
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus,
                      f32  scala);

/* saxum @scalae cum musco suo */
vacuum
natura_saxum_locare (
    constans LapisNatura* n,
           StatuaLocatae* index,
                     f32  x,
                     f32  z,
                     f32  angulus,
                     f32  scala);

/* sol vespertinus humilis, silva caligine tepida */
StatuaPictrixLux
natura_lux (
    f32 mundi);

#endif /* LAPIS_NATURA_H */
