/*
 * scaena_titulus.h - quid titulus prospectus esse possit
 *
 * Regula una et parva, a scaenis (scaena.h, scaena_repositorium.h) et
 * ab ostiis mundi (mundus_ostia.h) communiter adhibita: ostium
 * prospectum NOMINAT, sed nec scaenam nec repositorium eius novit.
 *
 * USUS:
 *   si (!scaena_titulus_validus(titulus)) recusare
 */

#ifndef SCAENA_TITULUS_H
#define SCAENA_TITULUS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/scaena_titulus.c"/> */

#include "latina.h"
#include "chorda.h"

#define SCAENA_TITULUS_MAXIMUS     LXIV

/* exitus reservatus: ex scaena in mundum */
#define SCAENA_EXITUS_MUNDUS       "mundus"

/* I .. LXIV litterae ex a-z, 0-9, '-' et '_', non "mundus" */
b32
scaena_titulus_validus (
    chorda titulus);

#endif /* SCAENA_TITULUS_H */
