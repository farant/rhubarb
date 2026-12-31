/* commentarius_pagina.h - pagina temporum commentarii (HTML), in partes
 * divisa. Fons: tools/commentarius_pagina.html; locus plagulae
 * inserendae linea est COMMENTARII_PAGINAE_LOCUS.
 */
/* <aedilis corpus="lib/commentarius_pagina.c"/> */
#ifndef COMMENTARIUS_PAGINA_H
#define COMMENTARIUS_PAGINA_H

#include "latina.h"

#define COMMENTARII_PAGINAE_LOCUS "@@DATA@@\n"

/* partes ordine; ultima NIHIL */
externus constans character* constans COMMENTARII_PAGINA[];

#endif /* COMMENTARIUS_PAGINA_H */
