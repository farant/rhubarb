/* pictrix_ordo_umbratores.h - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * monstrator.
 */

#ifndef PICTRIX_ORDO_UMBRATORES_H
#define PICTRIX_ORDO_UMBRATORES_H

#include "latina.h"

/* ---- monstrator ---- */

/* sedes propria (b3) */
nomen structura {
    f32 modus[IV];
} UmbratorMonstratorMonstrator;

#define UMBRATOR_MONSTRATOR_VERTEX "vertices"
#define UMBRATOR_MONSTRATOR_PIXELUM "pixela"
/* larvae: bitus k = sedes k, textura indicis k, captor indicis k */
#define UMBRATOR_MONSTRATOR_TRUNCI 8
#define UMBRATOR_MONSTRATOR_TEXTURAE 1
#define UMBRATOR_MONSTRATOR_CAPTORES 1
externus constans character* constans UMBRATOR_MONSTRATOR_HLSL;
externus constans character* constans UMBRATOR_MONSTRATOR_METAL;

#endif
