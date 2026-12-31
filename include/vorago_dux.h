/* vorago_dux.h - DUX: foramen sine homine ducit, ad probandum campum
 * perfici posse et ad ludum spectandum
 *
 * Rem proximam quae foramen intrat petit; si nulla intrat, minimam. Si
 * res diu non cadit, circa eam movetur, deinde aliam petit. Statum
 * ludi solum legit et voluntatem reddit, ut homo.
 */

#ifndef VORAGO_DUX_H
#define VORAGO_DUX_H

/* <aedilis corpus="lib/vorago_dux.c"/> */

#include "latina.h"
#include "vorago_ludus.h"

nomen structura {
    i32 meta;       /* index rei + I; ZEPHYRUM: nulla */
    i32 morae;      /* gradus in meta hac consumpti */
    i32 pendens;      /* gradus ex quo meta in ore pendet */
    i32 vitata;     /* index + I: modo relicta */
} VoragoDux;

/* structura nullata: initium */
VoragoVoluntas
vorago_dux_voluntas (
               VoragoDux* dux,
    constans VoragoLudus* ludus);

#endif /* VORAGO_DUX_H */
