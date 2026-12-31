/* ambulator_sermones.h - vicani ludi loquuntur: vita incolarum
 * (incola_vita.h) sermoni vicanorum (sermo_vicanorum.h) traditur
 *
 * Meles Iaponice, corvi Latine. Colloquia eadem sunt quae gestus
 * monstrant (VITA_LOQUITUR). Sarcina absens: gens eius tacet.
 *
 * USUS:
 *   ambulator_sermones_parare(&a, vita, semen, argv[0], pictrix,
 *       piscina);
 *   tempora = ambulator_sermonum_tempora(hora, pluvia, serenum, hiems);
 *   quoque quadro: ambulator_sermones_gradui(&a, vita, x, y, z,
 *       &eruditio, tempora, mercator_loquitur, ms);
 *   post scaenam: ambulator_sermones_pingere(&a, &oculus, x, y,
 *       latitudo, altitudo, &areae);
 *   ambulator_sermones_claudere(&a);           (ante pictricem)
 */

#ifndef AMBULATOR_SERMONES_H
#define AMBULATOR_SERMONES_H

/* <aedilis corpus="lib/ambulator_sermones.c"/> */

#include "latina.h"
#include "eruditio.h"
#include "incola_vita.h"
#include "pictrix.h"
#include "piscina.h"
#include "sermo_bulla.h"
#include "sermo_vicanorum.h"
#include "statua_pictura.h"

nomen structura {
               b32  valet;
    SermoVicanorum  sermo;
      SermoVicanus  vicani[INCOLA_VITA_MAXIMI];
               f32  capita[INCOLA_VITA_MAXIMI];   /* supra pedes */
               i32  numerus;
} AmbulatorSermones;

/* @semen: idem quo @vita creata est (artes inde sciuntur). @pictrix:
 * NIHIL licet (probationes). FALSUM: gens nulla loquitur */
b32
ambulator_sermones_parare (
      AmbulatorSermones* a,
    constans IncolaVita* vita,
                    i32  semen,
     constans character* programma,
                Pictrix* pictrix,
                Piscina* piscina);

/* SERMO_TEMPUS_* iuncta. @hora: 0 .. 24; infra 0: horologium nullum,
 * dies habetur */
i32
ambulator_sermonum_tempora (
    f32 hora,
    b32 pluvia,
    b32 serenum,
    b32 hiems);

/* (x, y, z): pedes personae. @vita NIHIL: persona procul ab oppido est,
 * omnes tacent. VERUM: bulla patet, pictura mutatur */
b32
ambulator_sermones_gradui (
      AmbulatorSermones* a,
    constans IncolaVita* vita,
                    f32  x,
                    f32  y,
                    f32  z,
      constans Eruditio* eruditio,
                    i32  tempora,
                    b32  alius,
                    i32  ms);

vacuum
ambulator_sermones_pingere (
        AmbulatorSermones* a,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae);

vacuum
ambulator_sermones_claudere (
    AmbulatorSermones* a);

#endif /* AMBULATOR_SERMONES_H */
