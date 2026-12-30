/* <aedilis corpus="lib/aliger_statua.c"/> */
/* aliger_statua.h - machina volans (aliger.h) statua picta: alae
 * quatiuntur, fila eas sequuntur, pedalia et rotae volvuntur, cauda et
 * ansae iussis parent
 *
 * Partes per TITULOS nodorum cognoscuntur (wing_*, rig_*, rear_wheel,
 * pedal, ...); quae deest quiescit. Prora statuae +z spectat, latus
 * sinistrum +x est, solum y = 0.
 *
 * SEDES: ubi vector sedeat, pedes et manus teneat, in spatio statuae
 * (sessor_positura.h eas legit).
 *
 * USUS:
 *   p = aliger_statuam_creare(piscina, statua, tituli);
 *   gradu quoque:  aliger_statuam_gradui(p, &aliger, dt);
 *   quadro quoque: aliger_statuam_locare(p, &aliger, y, &locata);
 */

#ifndef ALIGER_STATUA_H
#define ALIGER_STATUA_H

#include "latina.h"
#include "aliger.h"
#include "chorda.h"
#include "piscina.h"
#include "sessor_positura.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen structura AligerStatua AligerStatua;

/* NIHIL si statua deest, nodos nimios habet, aut memoria deficit */
AligerStatua*
aliger_statuam_creare (
             Piscina* piscina,
     constans Statua* statua,
     constans chorda* tituli);

vacuum
aliger_statuam_gradui (
       AligerStatua* p,
    constans Aliger* a,
                f32  secundae);

/* @y: altitudo picta rotarum (AligerLusor.libra). Matrices in @p
 * manent usque ad vocationem proximam */
vacuum
aliger_statuam_locare (
       AligerStatua* p,
    constans Aliger* a,
                f32  y,
       StatuaLocata* locata);

/* post locare; @sedes in mundo */
vacuum
aliger_statuae_sedes (
    constans AligerStatua* p,
              SessorSedes* sedes);

#endif /* ALIGER_STATUA_H */
