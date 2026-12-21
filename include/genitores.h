/*
 * genitores.h - index genitorum omnium (genitor.h)
 *
 * Instrumenta et visus genitores hinc sumunt; genitor novus hic
 * additur.
 */

#ifndef GENITORES_H
#define GENITORES_H

/* <aedilis corpus="lib/genitores.c"/> */

#include "genitor.h"

i32
genitores_numerus (vacuum);

/* NIHIL si index extra fines */
constans Genitor*
genitores_index (
    i32 index);

/* NIHIL si titulus ignotus aut NIHIL */
constans Genitor*
genitores_invenire (
    constans character* titulus);

#endif /* GENITORES_H */
