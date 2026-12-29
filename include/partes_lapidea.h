/* partes_lapidea.h - opus quadratum quo cella et cisterna struuntur:
 * ordines lapidum, corpora tecta, pavimenta, ara
 */
#ifndef PARTES_LAPIDEA_H
#define PARTES_LAPIDEA_H

/* <aedilis corpus="lib/partes_lapidea.c"/> */

#include "latina.h"
#include "partes_faber.h"

/* ordines lapidum ab @imum ad @summum, dimidium unitatis quisque
 * alti; @corona: color summi; @longa: crassitudo circa @z */
vacuum
partes_ordines (
    PartesFaber* f,
    PartesColor  color,
    PartesColor  corona,
            f32  longitudo,
            f32  imum,
            f32  summum,
            f32  z,
            f32  longa);

/* corpus @l x @b cuius latera ordinibus tecta sunt; @nucleus in
 * rimis videtur */
vacuum
partes_corpus (
    PartesFaber* f,
    PartesColor  color,
    PartesColor  nucleus,
            f32  l,
            f32  b,
            f32  imum,
            f32  summum);

/* lapides circiter I x I, ad mensuram aptati, summis in @y; @cavum:
 * quantum singuli subsidant */
vacuum
partes_pavimentum (
    PartesFaber* f,
    PartesColor  color,
            f32  l,
            f32  b,
            f32  y,
            f32  cavum);

/* altare in gradu, cum cruce, linteo, candelis */
vacuum
partes_aram_lapideam (
    PartesFaber* f,
    PartesColor  lapis,
    PartesColor  corona);

#endif /* PARTES_LAPIDEA_H */
