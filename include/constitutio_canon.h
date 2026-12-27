/* constitutio_canon.h - textus constitutio.canon infixus.
 * Corpus lib/constitutio_canon.c GENERATUM est per
 * tools/constitutio_canon_infigere.sh - numquam manu.
 *
 * USUS:
 *   textus = constitutio_canon_textus(piscina);
 */
#ifndef CONSTITUTIO_CANON_H
#define CONSTITUTIO_CANON_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"

/* copia textus canonis in piscina */
chorda
constitutio_canon_textus (
    Piscina* piscina);

#endif /* CONSTITUTIO_CANON_H */
