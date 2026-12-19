/* pictrix_probatio_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * basis excisor instantiae ordinis.
 */

#ifndef PICTRIX_PROBATIO_UMBRATORES_H
#define PICTRIX_PROBATIO_UMBRATORES_H

#include "latina.h"

/* ---- basis ---- */

/* sedes quadrum (b0) */
nomen structura {
    f32 lux[IV];
} UmbratorBasisQuadrum;

/* sedes propria (b3) */
nomen structura {
    f32 tinctura[IV];
    f32 motus[IV];
} UmbratorBasisPropria;

#define UMBRATOR_BASIS_VERTEX "vertices"
#define UMBRATOR_BASIS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_BASIS_TRUNCI 9
#define UMBRATOR_BASIS_TEXTURAE 1
#define UMBRATOR_BASIS_CAPTORES 1
externus constans character* constans UMBRATOR_BASIS_HLSL;
externus constans character* constans UMBRATOR_BASIS_METAL;

/* ---- excisor ---- */

#define UMBRATOR_EXCISOR_VERTEX "vertices"
#define UMBRATOR_EXCISOR_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_EXCISOR_TRUNCI 0
#define UMBRATOR_EXCISOR_TEXTURAE 0
#define UMBRATOR_EXCISOR_CAPTORES 0
externus constans character* constans UMBRATOR_EXCISOR_HLSL;
externus constans character* constans UMBRATOR_EXCISOR_METAL;

/* ---- instantiae ---- */

#define UMBRATOR_INSTANTIAE_VERTEX "vertices"
#define UMBRATOR_INSTANTIAE_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_INSTANTIAE_TRUNCI 0
#define UMBRATOR_INSTANTIAE_TEXTURAE 0
#define UMBRATOR_INSTANTIAE_CAPTORES 0
externus constans character* constans UMBRATOR_INSTANTIAE_HLSL;
externus constans character* constans UMBRATOR_INSTANTIAE_METAL;

/* ---- ordinis ---- */

/* sedes propria (b3) */
nomen structura {
    f32 color[IV];
    f32 modus[IV];
} UmbratorOrdinisPropria;

#define UMBRATOR_ORDINIS_VERTEX "vertices"
#define UMBRATOR_ORDINIS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_ORDINIS_TRUNCI 8
#define UMBRATOR_ORDINIS_TEXTURAE 1
#define UMBRATOR_ORDINIS_CAPTORES 1
externus constans character* constans UMBRATOR_ORDINIS_HLSL;
externus constans character* constans UMBRATOR_ORDINIS_METAL;

#endif
