/*
 * moderamen_frons.h - moderamen solum ludo qui IN FRONTE est
 *
 * Systema statum moderaminis omnibus programmatis dat (Windows
 * semper): ludus post aliam fenestram manus lusoris sequeretur. Et
 * baculus immotus notitiam novam non mittit, ergo tacere solum non
 * sufficit: persona currens curreret.
 *
 * Porta inter anulum et ludum:
 *   - frons amissa: cuique moderamini conexo notitia una, omnia soluta;
 *   - post alias: motus tacent, conexio et seiunctio transeunt (lectio
 *     vacua);
 *   - frons recepta: lectio praesens cuiusque redditur, ut baculus
 *     statim valeat; bulla tunc iam tenta ictus NON est, donec
 *     solvitur.
 *
 * PURUM: vocator dicit utrum in fronte sit (fenestra_habet_focus).
 * Notitiae fictae (moderamen_fictum.h) per portam non transeunt.
 *
 * USUS, loco moderamen_anulus_haurire:
 *   dum (moderamen_frons_haurire(&frons, &moderamen.anulus,
 *       fenestra_habet_focus(fenestra), &notitia))
 *       ligamina_notitiam_accipere(&l, &notitia);
 */

#ifndef MODERAMEN_FRONS_H
#define MODERAMEN_FRONS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/moderamen_frons.c"/> */

#include "latina.h"
#include "moderamen.h"

/* memset ZEPHYRUM = nondum in fronte */
nomen structura {
    b32 in_fronte;                      /* interna omnia */
    i32 nuntiandae;                     /* bitus sedium quibus mutatio
                                         * frontis nondum nuntiata */
    i32 tentae[MODERAMEN_SEDES_MAXIMAE];    /* bullae neglectae donec
                                         * solvuntur */
} ModeramenFrons;

/* notitiam proximam haurire. FALSUM si nihil restat */
b32
moderamen_frons_haurire (
      ModeramenFrons* frons,
     ModeramenAnulus* anulus,
                 b32  in_fronte,
    ModeramenNotitia* exitus);

#endif /* MODERAMEN_FRONS_H */
