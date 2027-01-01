/* statua_pictrix_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * planus umbrosus purgator lucidus antrum apertus simplex herbosus herba_focorum caelum nebula aqua flumen vapor scintilla acies tonus.
 */

#ifndef STATUA_PICTRIX_UMBRATORES_H
#define STATUA_PICTRIX_UMBRATORES_H

#include "latina.h"

/* ---- planus ---- */

/* sedes quadrum (b0) */
nomen structura {
    f32 proiectio[XVI];
    f32 lux[IV];
    f32 sol[IV];
    f32 caelum[IV];
    f32 humus[IV];
    f32 sursum[IV];
    f32 umbrae_matrix[XVI];
    f32 umbrae_modus[IV];
    f32 ventus[IV];
    f32 venti_unda[IV];
    f32 mundi_x[IV];
    f32 mundi_z[IV];
    f32 foramen[IV];
    f32 herbae[IV];
    f32 tabula[IV];
    f32 nubium_umbra[IV];
    f32 nubium_vis[IV];
    f32 foramen_latum[IV];
    f32 foraminis_lati_ora[IV];
    f32 horizontis_caligo[IV];
    f32 puteus[IV];
    f32 velum[IV];
    f32 cedens_a_i[IV];
    f32 cedens_a_ii[IV];
    f32 cedens_a_planum[IV];
    f32 cedens_b_i[IV];
    f32 cedens_b_ii[IV];
    f32 cedens_b_planum[IV];
    f32 cedens_c_i[IV];
    f32 cedens_c_ii[IV];
    f32 cedens_c_planum[IV];
    f32 frondes[IV];
    f32 foci_modus[IV];
    f32 foci[32][IV];
    f32 foci_lux[32][IV];
    f32 mundi_y[IV];
    f32 resultus_origo[IV];
    f32 resultus_numeri[IV];
    f32 foci_reticulum[IV];
    f32 foci_cellae[256][IV];
} UmbratorCommunisQuadrum;

/* sedes propria (b3) */
nomen structura {
    f32 color[IV];
    f32 varia[IV];
    f32 involutio[IV];
    f32 tabulae[IV];
    f32 tempestas[IV];
} UmbratorCommunisPropria;

#define UMBRATOR_PLANUS_VERTEX "vertices"
#define UMBRATOR_PLANUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_PLANUS_TRUNCI 9
#define UMBRATOR_PLANUS_TEXTURAE 1
#define UMBRATOR_PLANUS_CAPTORES 1
externus constans character* constans UMBRATOR_PLANUS_HLSL;
externus constans character* constans UMBRATOR_PLANUS_METAL;

/* ---- umbrosus ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_UMBROSUS_VERTEX "vertices"
#define UMBRATOR_UMBROSUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_UMBROSUS_TRUNCI 9
#define UMBRATOR_UMBROSUS_TEXTURAE 1
#define UMBRATOR_UMBROSUS_CAPTORES 1
externus constans character* constans UMBRATOR_UMBROSUS_HLSL;
externus constans character* constans UMBRATOR_UMBROSUS_METAL;

/* ---- purgator ---- */

#define UMBRATOR_PURGATOR_VERTEX "vertices"
#define UMBRATOR_PURGATOR_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_PURGATOR_TRUNCI 0
#define UMBRATOR_PURGATOR_TEXTURAE 0
#define UMBRATOR_PURGATOR_CAPTORES 0
externus constans character* constans UMBRATOR_PURGATOR_HLSL;
externus constans character* constans UMBRATOR_PURGATOR_METAL;

/* ---- lucidus ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_LUCIDUS_VERTEX "vertices"
#define UMBRATOR_LUCIDUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_LUCIDUS_TRUNCI 9
#define UMBRATOR_LUCIDUS_TEXTURAE 63
#define UMBRATOR_LUCIDUS_CAPTORES 7
externus constans character* constans UMBRATOR_LUCIDUS_HLSL;
externus constans character* constans UMBRATOR_LUCIDUS_METAL;

/* ---- antrum ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_ANTRUM_VERTEX "vertices"
#define UMBRATOR_ANTRUM_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_ANTRUM_TRUNCI 9
#define UMBRATOR_ANTRUM_TEXTURAE 63
#define UMBRATOR_ANTRUM_CAPTORES 7
externus constans character* constans UMBRATOR_ANTRUM_HLSL;
externus constans character* constans UMBRATOR_ANTRUM_METAL;

/* ---- apertus ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_APERTUS_VERTEX "vertices"
#define UMBRATOR_APERTUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_APERTUS_TRUNCI 9
#define UMBRATOR_APERTUS_TEXTURAE 63
#define UMBRATOR_APERTUS_CAPTORES 7
externus constans character* constans UMBRATOR_APERTUS_HLSL;
externus constans character* constans UMBRATOR_APERTUS_METAL;

/* ---- simplex ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_SIMPLEX_VERTEX "vertices"
#define UMBRATOR_SIMPLEX_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SIMPLEX_TRUNCI 9
#define UMBRATOR_SIMPLEX_TEXTURAE 35
#define UMBRATOR_SIMPLEX_CAPTORES 7
externus constans character* constans UMBRATOR_SIMPLEX_HLSL;
externus constans character* constans UMBRATOR_SIMPLEX_METAL;

/* ---- herbosus ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_HERBOSUS_VERTEX "vertices"
#define UMBRATOR_HERBOSUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_HERBOSUS_TRUNCI 9
#define UMBRATOR_HERBOSUS_TEXTURAE 3
#define UMBRATOR_HERBOSUS_CAPTORES 1
externus constans character* constans UMBRATOR_HERBOSUS_HLSL;
externus constans character* constans UMBRATOR_HERBOSUS_METAL;

/* ---- herba_focorum ---- */

/* sedes quadrum (b0): UmbratorCommunisQuadrum (supra) */

/* sedes propria (b3): UmbratorCommunisPropria (supra) */

#define UMBRATOR_HERBA_FOCORUM_VERTEX "vertices"
#define UMBRATOR_HERBA_FOCORUM_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_HERBA_FOCORUM_TRUNCI 9
#define UMBRATOR_HERBA_FOCORUM_TEXTURAE 51
#define UMBRATOR_HERBA_FOCORUM_CAPTORES 3
externus constans character* constans UMBRATOR_HERBA_FOCORUM_HLSL;
externus constans character* constans UMBRATOR_HERBA_FOCORUM_METAL;

/* ---- caelum ---- */

/* sedes propria (b3) */
nomen structura {
    f32 dexter[IV];
    f32 sursum[IV];
    f32 ante[IV];
    f32 sol[IV];
    f32 lux_solis[IV];
    f32 zenith[IV];
    f32 horizon[IV];
    f32 nox[IV];
    f32 gyrus_x[IV];
    f32 gyrus_y[IV];
    f32 gyrus_z[IV];
    f32 nubes[IV];
    f32 nubium_locus[IV];
    f32 lux_nubium[IV];
    f32 lux_caeli[IV];
} UmbratorCaelumCaelum;

#define UMBRATOR_CAELUM_VERTEX "vertices"
#define UMBRATOR_CAELUM_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_CAELUM_TRUNCI 8
#define UMBRATOR_CAELUM_TEXTURAE 0
#define UMBRATOR_CAELUM_CAPTORES 0
externus constans character* constans UMBRATOR_CAELUM_HLSL;
externus constans character* constans UMBRATOR_CAELUM_METAL;

/* ---- nebula ---- */

/* sedes propria (b3) */
nomen structura {
    f32 dexter[IV];
    f32 sursum[IV];
    f32 ante[IV];
    f32 oculus[IV];
    f32 color[IV];
    f32 varia[IV];
} UmbratorNebulaNebula;

#define UMBRATOR_NEBULA_VERTEX "vertices"
#define UMBRATOR_NEBULA_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_NEBULA_TRUNCI 8
#define UMBRATOR_NEBULA_TEXTURAE 1
#define UMBRATOR_NEBULA_CAPTORES 1
externus constans character* constans UMBRATOR_NEBULA_HLSL;
externus constans character* constans UMBRATOR_NEBULA_METAL;

/* ---- aqua ---- */

/* sedes propria (b3) */
nomen structura {
    f32 dexter[IV];
    f32 sursum[IV];
    f32 ante[IV];
    f32 oculus[IV];
    f32 sol[IV];
    f32 discus[IV];
    f32 lumen[IV];
    f32 caelum[IV];
    f32 zenith[IV];
    f32 horizon[IV];
    f32 vadum[IV];
    f32 altum[IV];
    f32 tabula[IV];
    f32 mundi_proiectio[XVI];
} UmbratorUndaeAqua;

#define UMBRATOR_AQUA_VERTEX "vertices"
#define UMBRATOR_AQUA_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_AQUA_TRUNCI 8
#define UMBRATOR_AQUA_TEXTURAE 3
#define UMBRATOR_AQUA_CAPTORES 1
externus constans character* constans UMBRATOR_AQUA_HLSL;
externus constans character* constans UMBRATOR_AQUA_METAL;

/* ---- flumen ---- */

/* sedes propria (b3): UmbratorUndaeAqua (supra) */

#define UMBRATOR_FLUMEN_VERTEX "vertices"
#define UMBRATOR_FLUMEN_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_FLUMEN_TRUNCI 8
#define UMBRATOR_FLUMEN_TEXTURAE 3
#define UMBRATOR_FLUMEN_CAPTORES 1
externus constans character* constans UMBRATOR_FLUMEN_HLSL;
externus constans character* constans UMBRATOR_FLUMEN_METAL;

/* ---- vapor ---- */

/* sedes propria (b3): UmbratorUndaeAqua (supra) */

#define UMBRATOR_VAPOR_VERTEX "vertices"
#define UMBRATOR_VAPOR_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_VAPOR_TRUNCI 8
#define UMBRATOR_VAPOR_TEXTURAE 1
#define UMBRATOR_VAPOR_CAPTORES 1
externus constans character* constans UMBRATOR_VAPOR_HLSL;
externus constans character* constans UMBRATOR_VAPOR_METAL;

/* ---- scintilla ---- */

/* sedes propria (b3): UmbratorUndaeAqua (supra) */

#define UMBRATOR_SCINTILLA_VERTEX "vertices"
#define UMBRATOR_SCINTILLA_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_SCINTILLA_TRUNCI 8
#define UMBRATOR_SCINTILLA_TEXTURAE 1
#define UMBRATOR_SCINTILLA_CAPTORES 1
externus constans character* constans UMBRATOR_SCINTILLA_HLSL;
externus constans character* constans UMBRATOR_SCINTILLA_METAL;

/* ---- acies ---- */

/* sedes propria (b3) */
nomen structura {
    f32 focus[IV];
    f32 fascia[IV];
    f32 visus[IV];
} UmbratorAciesAcies;

#define UMBRATOR_ACIES_VERTEX "vertices"
#define UMBRATOR_ACIES_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_ACIES_TRUNCI 8
#define UMBRATOR_ACIES_TEXTURAE 3
#define UMBRATOR_ACIES_CAPTORES 3
externus constans character* constans UMBRATOR_ACIES_HLSL;
externus constans character* constans UMBRATOR_ACIES_METAL;

/* ---- tonus ---- */

/* sedes propria (b3) */
nomen structura {
    f32 expositio[IV];
} UmbratorTonusTonus;

#define UMBRATOR_TONUS_VERTEX "vertices"
#define UMBRATOR_TONUS_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_TONUS_TRUNCI 8
#define UMBRATOR_TONUS_TEXTURAE 1
#define UMBRATOR_TONUS_CAPTORES 1
externus constans character* constans UMBRATOR_TONUS_HLSL;
externus constans character* constans UMBRATOR_TONUS_METAL;

#endif
