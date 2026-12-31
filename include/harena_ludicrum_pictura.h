/* harena_ludicrum_pictura.h - PICTURA LUDICRI: tigna picta, figurae in
 * basibus, tabula ludi (harena_ludicrum.h)
 *
 * Tigna ut lapis picta sunt, solum imum nudum: e propinquo murus
 * videtur, cadentia ligna sunt. Formae in partes_faber finguntur;
 * statuam vocans ipse finit.
 */
#ifndef HARENA_LUDICRUM_PICTURA_H
#define HARENA_LUDICRUM_PICTURA_H

/* <aedilis corpus="lib/harena_ludicrum_pictura.c"/> */

#include "latina.h"
#include "harena_vorago_campus.h"
#include "partes_faber.h"

/* basis figurae: hic persona ludi stat */
#define HARENA_BASIS_ALTA   0.1f

/* FALSUM: res ludicra non est */
b32
harena_ludicrum_fingere (
       PartesFaber* f,
    HarenaResGenus  genus,
               i32  varietas);

/* gramen pictum, viae, fossa: super mensam, unitates mundi. Medium
 * mensae in x, z origine */
vacuum
harena_ludicri_tabulam_pingere (
    PartesFaber* f,
            f32  y);

#endif /* HARENA_LUDICRUM_PICTURA_H */
