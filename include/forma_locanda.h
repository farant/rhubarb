/* forma_locanda.h - FORMA LOCANDA: statua cum positura sua parata, ut
 * in indicem scaenae (statua_locatae.h) loco et gyro dato ponatur
 *
 * Bis nascitur: ex codice (statua_structor.h: origo iam in imo) aut ex
 * plagula aliena (forma_locanda_vestire: ad altitudinem petitam
 * redacta, imum in humo). Loci duo ejusdem formae posituram unam
 * habent: quae diverse moveantur matrices proprias accipiant.
 *
 * USUS:
 *   FormaLocanda f;
 *   (vacuum)forma_locanda_finire(piscina, structor, &f);
 *   quoque quadro: forma_locanda_addere(index, &f, x, y, z, angulus);
 */
#ifndef FORMA_LOCANDA_H
#define FORMA_LOCANDA_H

/* <aedilis corpus="lib/forma_locanda.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_structor.h"
#include "stereometria.h"

nomen structura {
                 Statua* statua;
     StereometriaMatrix* matrices;
                    f32  scala;        /* 0: ut structa est */
                    f32  pes;          /* imum statuae */
} FormaLocanda;

/* statua ut est, in quiete. FALSUM: statua aut memoria deest */
b32
forma_locanda_facere (
         Piscina* piscina,
          Statua* statua,
    FormaLocanda* forma);

/* structorem finire et formam ex eo facere */
b32
forma_locanda_finire (
           Piscina* piscina,
    StatuaStructor* structor,
      FormaLocanda* forma);

/* statua cuiuslibet mensurae ad @altitudinem in imo posita. FALSUM:
 * statua sine corpore aut memoria deest */
b32
forma_locanda_vestire (
         Piscina* piscina,
          Statua* statua,
             f32  altitudo,
    FormaLocanda* forma);

/* @angulus circa y: frons +z ad (sin, cos) spectat */
StereometriaMatrix
forma_locanda_locatio (
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus);

vacuum
forma_locanda_addere (
            StatuaLocatae* index,
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus);

#endif /* FORMA_LOCANDA_H */
