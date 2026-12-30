/* imagines_schirmi_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * imago_schirmi.
 */

#ifndef IMAGINES_SCHIRMI_UMBRATORES_H
#define IMAGINES_SCHIRMI_UMBRATORES_H

#include "latina.h"

/* ---- imago_schirmi ---- */

/* sedes propria (b3) */
nomen structura {
    f32 angulus[IV];
    f32 dexter[IV];
    f32 deorsum[IV];
    f32 color[IV];
} UmbratorImagoschirmiPropria;

#define UMBRATOR_IMAGO_SCHIRMI_VERTEX "vertices"
#define UMBRATOR_IMAGO_SCHIRMI_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_IMAGO_SCHIRMI_TRUNCI 8
#define UMBRATOR_IMAGO_SCHIRMI_TEXTURAE 1
#define UMBRATOR_IMAGO_SCHIRMI_CAPTORES 1
externus constans character* constans UMBRATOR_IMAGO_SCHIRMI_HLSL;
externus constans character* constans UMBRATOR_IMAGO_SCHIRMI_METAL;

#endif
