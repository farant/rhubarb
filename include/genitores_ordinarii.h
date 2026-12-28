/*
 * genitores_ordinarii.h - genitores domus: arbores, saxa, rupes
 *
 * Seorsum a genitores.h ut solus qui eos vult eos liget. Genitor domus
 * novus in tabula corporis additur.
 *
 * USUS:
 *   genitores_initiare(&index);
 *   genitores_ordinarios_addere(&index);
 *   betula = genitores_invenire(&index, "betula");
 */

#ifndef GENITORES_ORDINARII_H
#define GENITORES_ORDINARII_H

/* <aedilis corpus="lib/genitores_ordinarii.c"/> */

#include "genitores.h"

/* genitores domus omnes in @index addere. FALSUM si quis non cepit
 * (titulus iam adest aut index plenus) */
b32
genitores_ordinarios_addere (
    Genitores* index);

#endif /* GENITORES_ORDINARII_H */
