/* harena_sedes.h - cuius lusoris sit moderamen quodque: primus clavibus
 * et moderaminibus ceteris ludit, secundus uno quod INITIO accessit
 *
 * Moderamen quo primus ludit "prima" est: INITIUM eius ludum sistit.
 * Moderamen aliud INITIO premit et secundus accedit. Qui uno moderamine
 * solus ludit numquam se ipsum secundum facit.
 *
 * PURUM: notitias solas accipit, nihil aperit.
 */
#ifndef HARENA_SEDES_H
#define HARENA_SEDES_H

/* <aedilis corpus="lib/harena_sedes.c"/> */

#include "latina.h"
#include "moderamen.h"

#define HARENA_SEDES_NULLA  (-1)

nomen enumeratio {
    HARENA_NOTITIA_PRIMI = ZEPHYRUM,
    HARENA_NOTITIA_SECUNDI,
    HARENA_NOTITIA_ACCEDIT,      /* secundus hoc moderamine incipit */
    HARENA_NOTITIA_ABEST         /* moderamen secundi seiunctum est */
} HarenaNotitiaFructus;

nomen structura {
    s32 prima;                   /* NULLA: nullo adhuc lusit */
    s32 secunda;
    b32 exspectat;               /* secundus sine moderamine est */
    b32 claviatura;              /* primus clavibus ludit: vocans */
    i32 bullae[MODERAMEN_SEDES_MAXIMAE];
} HarenaSedes;

vacuum
harena_sedes_initiare (
    HarenaSedes* s);

/* @licet: secundus novus accedere potest (exspectans semper redit) */
HarenaNotitiaFructus
harena_sedes_accipere (
                  HarenaSedes* s,
    constans ModeramenNotitia* notitia,
                          b32  licet);

/* secundus abit: moderamen eius ad primum redit */
vacuum
harena_sedes_dimittere (
    HarenaSedes* s);

#endif /* HARENA_SEDES_H */
