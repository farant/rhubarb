/* lamina_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * lamina.
 */

#ifndef LAMINA_UMBRATORES_H
#define LAMINA_UMBRATORES_H

#include "latina.h"

/* ---- lamina ---- */

#define UMBRATOR_LAMINA_VERTEX "vertices"
#define UMBRATOR_LAMINA_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_LAMINA_TRUNCI 0
#define UMBRATOR_LAMINA_TEXTURAE 1
#define UMBRATOR_LAMINA_CAPTORES 1
externus constans character* constans UMBRATOR_LAMINA_HLSL;
externus constans character* constans UMBRATOR_LAMINA_METAL;

#endif
