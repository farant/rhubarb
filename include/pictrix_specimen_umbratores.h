/* pictrix_specimen_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * specimen.
 */

#ifndef PICTRIX_SPECIMEN_UMBRATORES_H
#define PICTRIX_SPECIMEN_UMBRATORES_H

#include "latina.h"

/* ---- specimen ---- */

/* sedes quadrum (b0) */
nomen structura {
    f32 lux[IV];
} UmbratorSpecimenQuadrum;

/* sedes propria (b3) */
nomen structura {
    f32 proiectio[XVI];
    f32 visio[XVI];
    f32 color[IV];
    f32 varia[IV];
} UmbratorSpecimenPropria;

#define UMBRATOR_SPECIMEN_VERTEX "vertices"
#define UMBRATOR_SPECIMEN_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SPECIMEN_TRUNCI 9
#define UMBRATOR_SPECIMEN_TEXTURAE 1
#define UMBRATOR_SPECIMEN_CAPTORES 1
externus constans character* constans UMBRATOR_SPECIMEN_HLSL;
externus constans character* constans UMBRATOR_SPECIMEN_METAL;

#endif
