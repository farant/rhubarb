/* conclave_visus.h - quomodo CONCLAVE videatur et quid gradiatur:
 * oculus ex genere quod in dato est, lux ex tempore et tempestate
 * oppidi, tabula gressus
 *
 * Omnia in axibus conclavis, unitatibus mundi: vocans directionem solis
 * in hos axes ipse vertit (axes faciei domus: x = t, z = d).
 *
 * USUS:
 *   solum = conclave_solum_struere(piscina, &c);
 *   quoque quadro:
 *     conclave_oculum_ponere(&c, x, y, z, ratio, &oculus);
 *     oculus.lux = sol in axibus conclavis;
 *     lux = conclave_lux(&c, &status);
 */
#ifndef CONCLAVE_VISUS_H
#define CONCLAVE_VISUS_H

/* <aedilis corpus="lib/conclave_visus.c"/> */

#include "latina.h"
#include "conclave.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

/* Redde: NIHIL si argumentum NIHIL aut memoria deficit. Spatium ante
 * limen (ianua ipsa) gressibile est: qui eo pervenit exit */
MundusSolum*
conclave_solum_struere (
              Piscina* piscina,
    constans Conclave* c);

/* @x, @y, @z: persona (pedes). Oculus OBLIQUUS conclave totum capit et
 * personam paulum sequitur; PRIMUS ex oculis eius spectat, gyro
 * et inclinatione quae in @oculus iam sunt */
vacuum
conclave_oculum_ponere (
    constans Conclave* c,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  ratio,
         StatuaOculus* oculus);

/* gyrus oculi OBLIQUI (gradus): iussa lusoris per eum vertuntur */
f32
conclave_gyrus (
    constans Conclave* c);

nomen structura {
    StatuaPictrixLux foris;       /* lux oppidi huius horae */
                 f32 obscuritas;  /* 0 dies .. I nox: lucernae */
                 b32 viget;       /* furnus ardet */
                 f32 tempus;      /* secundae: flamma micat */
} ConclaveStatus;

StatuaPictrixLux
conclave_lux (
          constans Conclave* c,
    constans ConclaveStatus* status);

/* an lucernae accensae sint */
b32
conclave_lucernae_ardent (
    constans ConclaveStatus* status);

/* exitus: persona in ianua stat? */
b32
conclave_in_limine (
    constans Conclave* c,
                  f32  x,
                  f32  z);

/* persona quae foras tendit prope ianuam ad medium ostium ducitur, ne
 * iuxta limen haereat. @i_x, @i_z: intentum in mundo, mutatur;
 * magnitudo manet. Redde: VERUM si mutatum */
b32
conclave_ad_ostium (
    constans Conclave* c,
                  f32  x,
                  f32  z,
                  f32* i_x,
                  f32* i_z);

/* idem, in iussa manus (manus_dextrorsum, manus_sursum) scriptum:
 * ante mundus_lusor_gradi vocanda */
vacuum
conclave_lusorem_ducere (
    constans Conclave* c,
          MundusLusor* l);

#endif /* CONCLAVE_VISUS_H */
