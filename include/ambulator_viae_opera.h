/* ambulator_viae_opera.h - pontes, vada, miliaria in ludo ambulatoris
 *
 * viae_opera.h formas struit; hic omnes insulae semel struuntur, et
 * quae prope ambulantem sunt operibus tesserarum traduntur (ut castra,
 * stelae): pictura et gressus.
 *
 * MILIARIA iuxta vias plaustrorum stant, ubi via a porta oppidi primi
 * AMBULATOR_MILIARIUM unitates aut multiplices eius distat, via
 * brevissima numerata: numerus lapidis ergo semper verus est.
 *
 * USUS (post ambulator_vias_regioni_dare):
 *   ambulator_viae_opera_parare(&o, piscina, &viae, &regio, texturae);
 *   si (ambulator_viae_opera_curare(&o, x, z)) opera denuo danda;
 */
#ifndef AMBULATOR_VIAE_OPERA_H
#define AMBULATOR_VIAE_OPERA_H

/* <aedilis corpus="lib/ambulator_viae_opera.c"/> */

#include "latina.h"
#include "ambulator_viae.h"
#include "muri_materia.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "terrenum.h"
#include "viae_opera.h"

#define AMBULATOR_VIAE_OPERUM_MAXIMA    CXXVIII
#define AMBULATOR_VIAE_OPERA_PROPE      XII
#define AMBULATOR_VIAE_APERTURAE        XXXII
#define AMBULATOR_MILIARIUM             480.0f

nomen structura {
          ViaeOpus  opus;
     StatuaSphaera* sphaerae;
StereometriaMatrix  locatio;
               f32  x;             /* medium */
               f32  z;
} AmbulatorViaeOpus;

nomen structura {
    AmbulatorViaeOpus opera[AMBULATOR_VIAE_OPERUM_MAXIMA];
                  i32 operum;
                  i32 pontium;
                  i32 vadorum;
                  i32 miliariorum;
    /* ubi rupes vestitae pontibus cedunt: omnes insulae, semper eaedem,
     * ne tesserae denuo struantur */
      TerrenumApertura aperturae[AMBULATOR_VIAE_APERTURAE];
                   i32 aperturarum;
    /* quae nunc prope sunt; paralleli */
         StatuaLocata  picturae[AMBULATOR_VIAE_OPERA_PROPE];
      constans Statua* gressus[AMBULATOR_VIAE_OPERA_PROPE];
                  i32  indices[AMBULATOR_VIAE_OPERA_PROPE];
                  i32  numerus;
} AmbulatorViaeOpera;

/* @regio: vias iam habeat (pedes lapidum in solo formato). FALSUM:
 * argumentum aut memoria deest; numerus tum 0 */
b32
ambulator_viae_opera_parare (
      AmbulatorViaeOpera* o,
                 Piscina* piscina,
  constans AmbulatorViae* viae,
  constans TerrenumRegio* regio,
    constans MuriMateria* texturae);

/* VERUM: alia ac prius prope (x, z) sunt */
b32
ambulator_viae_opera_curare (
    AmbulatorViaeOpera* o,
                   f32  x,
                   f32  z);

#endif /* AMBULATOR_VIAE_OPERA_H */
