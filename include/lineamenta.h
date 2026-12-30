/* lineamenta.h - lineamenta glypharum (acervus textus, stratum III)
 *
 * Glypha fontis (fusura.h) in SEMITAM vertitur: motus, rectae, curvae
 * quadraticae (TrueType) et cubicae (CFF). Semita de fonte nihil
 * scit: atramentum.h eam pingit, scriptor PDF eandem scribet, et
 * quivis alius semitas proprias addere potest.
 *
 * UNITATES: LINEAMENTA_UNITAS (LXIV) partes unitatis fontis, y SURSUM.
 * Integra tantum: idem fons eandem semitam in omni machina dat.
 *
 * FINES PROBATI: glypha mala, compositio nimis profunda, programma CFF
 * infinitum reddunt FALSUM et semitam vacuam.
 *
 * MEMORIA: series crescunt in piscina data et inter glyphas manent
 * (lineamenta_vacare numeros solos vacat): post glyphas primas nulla
 * allocatio.
 *
 * NONDUM: gvar (fons variabilis forma ordinaria), CFF2, COLR,
 * instructiones TrueType (consulto: formae sine adaptatione ad
 * pixela), endchar cum IV operandis (accentus veteres Type 1).
 */

#ifndef LINEAMENTA_H
#define LINEAMENTA_H

/* <aedilis corpus="lib/lineamenta.c"/> */

#include "latina.h"
#include "piscina.h"
#include "fusura.h"

#define LINEAMENTA_UNITAS  LXIV

nomen enumeratio {
    LINEAMENTA_MOTUS = ZEPHYRUM,   /* punctum I: contorno novus */
    LINEAMENTA_RECTA,              /* punctum I */
    LINEAMENTA_QUADRATICA,         /* puncta II: moderator, finis */
    LINEAMENTA_CUBICA              /* puncta III */
} LineamentaIussum;

nomen structura {
    s32 x;
    s32 y;
} LineamentaPunctum;

nomen structura {
              Piscina* piscina;
                   i8* iussa;               /* LineamentaIussum */
                  i32  iussa_numerus;
                  i32  iussa_capacitas;
    LineamentaPunctum* puncta;
                  i32  puncta_numerus;
                  i32  puncta_capacitas;
    /* puncta cruda TrueType, ante semitam (compositiones ea per
     * numerum nominant) */
    LineamentaPunctum* cruda;
                   i8* cruda_vexilla;
                  i32  cruda_numerus;
                  i32  cruda_capacitas;
} Lineamenta;

vacuum
lineamenta_initiare (
    Lineamenta* l,
       Piscina* piscina);

vacuum
lineamenta_vacare (
    Lineamenta* l);

/* Semitam addere (unitates ut supra) */
vacuum
lineamenta_movere (
    Lineamenta* l,
           s32  x,
           s32  y);

vacuum
lineamenta_rectam (
    Lineamenta* l,
           s32  x,
           s32  y);

vacuum
lineamenta_quadraticam (
    Lineamenta* l,
           s32  mx,
           s32  my,
           s32  x,
           s32  y);

vacuum
lineamenta_cubicam (
    Lineamenta* l,
           s32  ax,
           s32  ay,
           s32  bx,
           s32  by,
           s32  x,
           s32  y);

/* Semita glyphae (prior vacatur). VERUM cum semita vacua: spatium.
 * FALSUM: glypha extra fontem aut mala. */
b32
lineamenta_glyphae (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha);

#endif /* LINEAMENTA_H */
