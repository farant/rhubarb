/* viae_opera.h - opera viarum ut statuae: pontes, vada, miliaria
 *
 * PONS lapideus (via plaustrorum): fornices inter pilas, lorica
 * utrimque, dorsum medium leviter elatum. PONS ligneus (callis): asseres
 * super trabes; in aqua humili palis stat, super fauces capreolis e
 * ripis. VADUM: lapides plani iuxta viam, per quos sicco pede transitur.
 * MILIARIUM: columna Romana cum numero.
 *
 * SPATIUM: z secundum viam, x trans eam, y sursum. Pontis origo caput
 * est (x0, y0, z0 transitus); vadi idem, sed y in superficie aquae;
 * miliarii pes, et numerus ad +z spectat. Locatio per forma_locanda.h:
 * viae_operis_angulus angulum dat.
 *
 * GRESSUS: statua simplex quae ambulatur (terrenum_tesserae.h: cella
 * altitudinem summam accipit): pons sub se non transitur.
 *
 * Terram non legit, nihil pingit, idem semper reddit.
 */
#ifndef VIAE_OPERA_H
#define VIAE_OPERA_H

/* <aedilis corpus="lib/viae_opera.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "muri_materia.h"
#include "piscina.h"
#include "statua.h"
#include "terrenum_viae.h"

#define VIAE_MILIARIUM_MAXIMUM  XCIX

nomen structura {
    FormaLocanda  pictura;
          Statua* gressus;
} ViaeOpus;

/* @texturae: tegulae castellorum, ut opus lapideum idem sit; NIHIL:
 * colores plani. FALSUM: transitus non pons est, brevior est quam ut
 * aedificetur, aut memoria deest */
b32
viae_pontem_struere (
                           Piscina* piscina,
    constans TerrenumViaeTransitus* transitus,
              constans MuriMateria* texturae,
                          ViaeOpus* opus);

/* FALSUM si transitus vadum non est aut memoria deest */
b32
viae_vadum_struere (
                           Piscina* piscina,
    constans TerrenumViaeTransitus* transitus,
              constans MuriMateria* texturae,
                               i32  semen,
                          ViaeOpus* opus);

/* @numerus: I .. VIAE_MILIARIUM_MAXIMUM */
b32
viae_miliarium_struere (
                 Piscina* piscina,
                     s32  numerus,
    constans MuriMateria* texturae,
                ViaeOpus* opus);

/* angulus quo z statuae in (d_x, d_z) vertitur */
f32
viae_operis_angulus (
    f32 d_x,
    f32 d_z);

/* altitudo dorsi pontis supra caput, @iter 0 .. 1; ad probandum */
f32
viae_pontis_dorsum (
    constans TerrenumViaeTransitus* transitus,
                               f32  iter);

#endif /* VIAE_OPERA_H */
