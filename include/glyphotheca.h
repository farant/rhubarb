/* glyphotheca.h - glyphae pictae servatae (acervus textus, stratum V)
 *
 * Glypha quaeque semel pingitur, deinde ex memoria datur. Clavis: fons,
 * glypha, magnitudo, quarta pars pixeli ubi calamus stat. Memoria finem
 * certum habet; cum plena est, TOTA vacatur et iterum impletur (quadrum
 * unum pretium solvit, nulla ratio usus tenenda est).
 *
 * FONS: indicator structurae Fusura ipse est clavis. Fons mutatus aut
 * ad locum eundem relectus glyphothecam vacatam poscit.
 */

#ifndef GLYPHOTHECA_H
#define GLYPHOTHECA_H

/* <aedilis corpus="lib/glyphotheca.c"/> */

#include "latina.h"
#include "piscina.h"
#include "fusura.h"
#include "lineamenta.h"
#include "atramentum.h"

/* gradus calami intra pixelum */
#define GLYPHOTHECAE_FRACTIONES  IV

nomen structura {
    constans Fusura* fons;       /* NIHIL: locus vacuus */
                i32  glypha;
                i32  mensura;
                i32  fractio;
         Atramentum  picta;
} GlyphothecaLocus;

nomen structura {
             Piscina* tecturae;
             Piscina* officina;     /* post glypham quamque vacatur */
          Lineamenta  semita;
    GlyphothecaLocus* loci;
                 i32  locorum;      /* potentia II */
                 i32  plena;
                 i32  octeti;
                 i32  octeti_maximi;
    /* ratio usus, ad probationes et instrumenta */
                 i32  pictae;
                 i32  vacationes;
} Glyphotheca;

/* loci: potentia II (e.g. MMXLVIII); octeti: tecturae omnes simul.
 * FALSUM: memoria deest aut loci non potentia II */
b32
glyphotheca_initiare (
    Glyphotheca* g,
        Piscina* piscina,
            i32  locorum,
            i32  octeti_maximi);

vacuum
glyphotheca_vacare (
    Glyphotheca* g);

vacuum
glyphotheca_destruere (
    Glyphotheca* g);

/* Glypha picta. calamus in LXIV partibus pixeli: *x pixelum integrum
 * accipit. Reddit NIHIL si glypha mala aut nimis magna. VALET usque ad
 * petitionem proximam. */
constans Atramentum*
glyphotheca_petere (
        Glyphotheca* g,
    constans Fusura* f,
                i32  glypha,
                i32  mensura,
                s32  calamus,
                s32* x);

#endif /* GLYPHOTHECA_H */
