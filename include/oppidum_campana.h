/* oppidum_campana.h - UBI CAMPANA OPPIDI PENDEAT: fornices duo in
 * campanili plano ecclesiae (oppidum_statua.h eos pingit)
 *
 * Functio PURA consilii: nullum triangulum, nullus sonus.
 *
 * USUS:
 *   si (oppidum_campanam_locare(o, ZEPHYRUM, &situs)) ...
 */
#ifndef OPPIDUM_CAMPANA_H
#define OPPIDUM_CAMPANA_H

/* <aedilis corpus="lib/oppidum_campana.c"/> */

#include "latina.h"
#include "oppidum.h"

#define OPPIDI_CAMPANAE  II     /* 0 maior, I minor */

/* unitates mundi, ab origine oppidi (non OPPIDUM_UNITATIS partes) */
nomen structura {
    f32 x;                /* medium fornicis */
    f32 y;                /* summum eius: hinc campana pendet */
    f32 z;
    f32 d_x;              /* secundum frontem, longitudo I: axis circa
                           * quem campana oscillat */
    f32 d_z;
    f32 latitudo;         /* fornicis inter pilas */
    f32 altitudo;         /* a basi ad summum */
} OppidumCampana;

/* FALSUM: ecclesia abest aut index extra OPPIDI_CAMPANAS */
b32
oppidum_campanam_locare (
    constans Oppidum* o,
                 i32  index,
      OppidumCampana* situs);

#endif /* OPPIDUM_CAMPANA_H */
