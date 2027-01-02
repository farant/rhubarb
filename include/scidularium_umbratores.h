/* scidularium_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * scidularii_folium scidularii_corpus scidularii_foci.
 */

#ifndef SCIDULARIUM_UMBRATORES_H
#define SCIDULARIUM_UMBRATORES_H

#include "latina.h"

/* ---- scidularii_folium ---- */

/* sedes quadrum (b0) */
nomen structura {
    f32 proiectio[XVI];
    f32 umbrae[XVI];
    f32 oculus[IV];
    f32 lux[IV];
    f32 umbrae_modus[IV];
    f32 fenestra[IV];
} UmbratorScidulariumluxQuadrum;

/* sedes propria (b3) */
nomen structura {
    f32 curva[66][IV];
    f32 mundus[XVI];
    f32 locus[IV];
    f32 forma[IV];
    f32 mensurae[IV];
    f32 color[IV];
} UmbratorScidulariumfoliumPropria;

#define UMBRATOR_SCIDULARII_FOLIUM_VERTEX "vertices"
#define UMBRATOR_SCIDULARII_FOLIUM_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SCIDULARII_FOLIUM_TRUNCI 9
#define UMBRATOR_SCIDULARII_FOLIUM_TEXTURAE 7
#define UMBRATOR_SCIDULARII_FOLIUM_CAPTORES 3
externus constans character* constans UMBRATOR_SCIDULARII_FOLIUM_HLSL;
externus constans character* constans UMBRATOR_SCIDULARII_FOLIUM_METAL;

/* ---- scidularii_corpus ---- */

/* sedes quadrum (b0): UmbratorScidulariumluxQuadrum (supra) */

/* sedes propria (b3) */
nomen structura {
    f32 mundus[XVI];
    f32 color[IV];
    f32 varia[IV];
    f32 typus[IV];
    f32 titulus[IV];
    f32 modus[IV];
} UmbratorScidulariumcorpusPropria;

#define UMBRATOR_SCIDULARII_CORPUS_VERTEX "vertices"
#define UMBRATOR_SCIDULARII_CORPUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SCIDULARII_CORPUS_TRUNCI 9
#define UMBRATOR_SCIDULARII_CORPUS_TEXTURAE 31
#define UMBRATOR_SCIDULARII_CORPUS_CAPTORES 3
externus constans character* constans UMBRATOR_SCIDULARII_CORPUS_HLSL;
externus constans character* constans UMBRATOR_SCIDULARII_CORPUS_METAL;

/* ---- scidularii_foci ---- */

/* sedes propria (b3) */
nomen structura {
    f32 modus[IV];
} UmbratorScidulariumfociPropria;

#define UMBRATOR_SCIDULARII_FOCI_VERTEX "vertices"
#define UMBRATOR_SCIDULARII_FOCI_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SCIDULARII_FOCI_TRUNCI 8
#define UMBRATOR_SCIDULARII_FOCI_TEXTURAE 3
#define UMBRATOR_SCIDULARII_FOCI_CAPTORES 1
externus constans character* constans UMBRATOR_SCIDULARII_FOCI_HLSL;
externus constans character* constans UMBRATOR_SCIDULARII_FOCI_METAL;

#endif
