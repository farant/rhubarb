/* ambulator_dies.h - DIES PERSONAE: hora, tempus anni et dies in eo,
 * quae cum persona servantur; et quam cito dies currant
 *
 * Quaeque persona diem suum habet (possessiones.tempus). Servatum
 * vetus diem nescit: vocans diem initii ipse dat.
 *
 * Hora ad minutam DEORSUM redigitur: qui paulo ante horam quinta
 * ludum relinquit, eam rediens transit, et dies numeratur.
 *
 * USUS:
 *   ambulator_diem_scribere(&p.tempus, hora, tempus_anni, dies);
 *   si (ambulator_diem_legere(&p.tempus, &dies)) dies.hora ...
 */
#ifndef AMBULATOR_DIES_H
#define AMBULATOR_DIES_H

/* <aedilis corpus="lib/ambulator_dies.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "possessiones.h"

/* in tabula communi, modulus "dies"; optiones -dies et -tempus-dies
 * eos vincunt */
nomen structura {
    s32 secundae;      /* diei totius, cum homo ludit; ZEPHYRUM:
                        * horologium stat */
    s32 tempori;       /* dies per tempus anni; ZEPHYRUM: solo iussu
                        * mutatur */
} AmbulatorDiesMores;

nomen structura {
    f32 hora;          /* [0, XXIV) */
    i32 tempus_anni;   /* 0 ver .. III hiems */
    i32 dies_acti;     /* in eo tempore */
} AmbulatorDies;

AmbulatorDiesMores
ambulator_dies_mores_ordinarii (vacuum);

/* modulum "dies" instituere et @mores (ordinarios) ligare */
b32
ambulator_dies_constitutio_instituere (
           Constitutio* tabula,
    AmbulatorDiesMores* mores,
      ConstitutioCausa* causa);

vacuum
ambulator_diem_scribere (
        PossessionesTempus* tempus,
    constans AmbulatorDies* dies);

/* FALSUM: nihil servatum est, @dies non tangitur */
b32
ambulator_diem_legere (
    constans PossessionesTempus* tempus,
                  AmbulatorDies* dies);

#endif /* AMBULATOR_DIES_H */
