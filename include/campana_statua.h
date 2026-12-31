/* campana_statua.h - CAMPANA VISA: aes tornatum sub iugo ligneo, cum
 * malleo, quod circa iugum oscillat
 *
 * USUS:
 *   campana_statuam_struere(&c, piscina, 0.9f, 1.35f);
 *   campana_statuam_locare(&c, x, y, z, d_x, d_z, oscillatio, index);
 */
#ifndef CAMPANA_STATUA_H
#define CAMPANA_STATUA_H

/* <aedilis corpus="lib/campana_statua.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictura.h"

nomen structura {
      FormaLocanda  aes;          /* cum iugo: oscillat */
     StatuaSphaera* aeris_sphaerae;
      FormaLocanda  malleus;      /* tardius sequitur */
     StatuaSphaera* mallei_sphaerae;
} CampanaStatua;

/* @diametrum: oris, unitates mundi; @latitudo: fornicis quem iugum
 * implet. FALSUM: memoria deest */
b32
campana_statuam_struere (
    CampanaStatua* c,
          Piscina* piscina,
              f32  diametrum,
              f32  latitudo);

/* (@x, @y, @z): medium iugi; (@d_x, @d_z): secundum iugum, longitudo I;
 * @oscillatio: radiani circa iugum */
vacuum
campana_statuam_locare (
    constans CampanaStatua* c,
                       f32  x,
                       f32  y,
                       f32  z,
                       f32  d_x,
                       f32  d_z,
                       f32  oscillatio,
             StatuaLocatae* index);

#endif /* CAMPANA_STATUA_H */
