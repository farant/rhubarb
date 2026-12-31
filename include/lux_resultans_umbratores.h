/* lux_resultans_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * facies radii summa reticulum.
 */

#ifndef LUX_RESULTANS_UMBRATORES_H
#define LUX_RESULTANS_UMBRATORES_H

#include "latina.h"

/* ---- facies ---- */

/* sedes propria (b3) */
nomen structura {
    f32 cellae_origo[IV];
    f32 cellae_numeri[IV];
    f32 intima_origo[IV];
    f32 intima_numeri[IV];
    f32 origo[IV];
    f32 numeri[IV];
    f32 intervallum[IV];
    f32 superior_origo[IV];
    f32 superior_numeri[IV];
    f32 meta[IV];
    f32 ad_solem[IV];
    f32 sol[IV];
    f32 caelum[IV];
    f32 focus_a[IV];
    f32 focus_b[IV];
    f32 focus_c[IV];
    f32 focus_d[IV];
    f32 focus_e[IV];
    f32 focus_f[IV];
    f32 focus_g[IV];
    f32 focus_h[IV];
    f32 lux_a[IV];
    f32 lux_b[IV];
    f32 lux_c[IV];
    f32 lux_d[IV];
    f32 lux_e[IV];
    f32 lux_f[IV];
    f32 lux_g[IV];
    f32 lux_h[IV];
} UmbratorCascadaeCascada;

#define UMBRATOR_FACIES_VERTEX "vertices"
#define UMBRATOR_FACIES_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_FACIES_TRUNCI 8
#define UMBRATOR_FACIES_TEXTURAE 3
#define UMBRATOR_FACIES_CAPTORES 2
externus constans character* constans UMBRATOR_FACIES_HLSL;
externus constans character* constans UMBRATOR_FACIES_METAL;

/* ---- radii ---- */

/* sedes propria (b3): UmbratorCascadaeCascada (supra) */

#define UMBRATOR_RADII_VERTEX "vertices"
#define UMBRATOR_RADII_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_RADII_TRUNCI 8
#define UMBRATOR_RADII_TEXTURAE 7
#define UMBRATOR_RADII_CAPTORES 4
externus constans character* constans UMBRATOR_RADII_HLSL;
externus constans character* constans UMBRATOR_RADII_METAL;

/* ---- summa ---- */

/* sedes propria (b3): UmbratorCascadaeCascada (supra) */

#define UMBRATOR_SUMMA_VERTEX "vertices"
#define UMBRATOR_SUMMA_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SUMMA_TRUNCI 8
#define UMBRATOR_SUMMA_TEXTURAE 3
#define UMBRATOR_SUMMA_CAPTORES 0
externus constans character* constans UMBRATOR_SUMMA_HLSL;
externus constans character* constans UMBRATOR_SUMMA_METAL;

/* ---- reticulum ---- */

/* sedes propria (b3) */
nomen structura {
    f32 meta[IV];
} UmbratorReticulumReticulum;

#define UMBRATOR_RETICULUM_VERTEX "vertices"
#define UMBRATOR_RETICULUM_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_RETICULUM_TRUNCI 8
#define UMBRATOR_RETICULUM_TEXTURAE 0
#define UMBRATOR_RETICULUM_CAPTORES 0
externus constans character* constans UMBRATOR_RETICULUM_HLSL;
externus constans character* constans UMBRATOR_RETICULUM_METAL;

#endif
