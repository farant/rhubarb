/* saltator_acta.h - ACTA: cursus lusoris inscriptus et iterandus
 *
 * Textus: linea una per tempus quo voluntas eadem manet -
 *   GRADUS CENTESIMAE [saltus] [deorsum]
 *   90 100
 *   14 100 saltus
 *   30 0
 * GRADUS quot, CENTESIMAE directio (-100 .. 100). '#' commentum.
 * Voluntas inscripta eadem ad bitum redit, ergo ludus quoque.
 */
#ifndef SALTATOR_ACTA_H
#define SALTATOR_ACTA_H

/* <aedilis corpus="lib/saltator_acta.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "saltator_lusor.h"

#define SALTATOR_ACTA_MAXIMA  16384u

nomen structura {
    i32 gradus;
    s32 centesimae;
    b32 saltus;
    b32 deorsum;
} SaltatorActum;

nomen structura {
    SaltatorActum* acta;
              i32  numerus;
              i32  capacitas;
              i32  gradus;       /* summa */
              i32  lecta;        /* interna: ubi lector sit */
              i32  peracta;
} SaltatorActa;

b32
saltator_acta_creare (
    SaltatorActa* acta,
         Piscina* piscina);

/* gradum unum addere. FALSUM si plena */
b32
saltator_acta_addere (
                 SaltatorActa* acta,
    constans SaltatorVoluntas* voluntas);

/* voluntas gradus proximi; FALSUM (et quies) post finem */
b32
saltator_acta_proxima (
        SaltatorActa* acta,
    SaltatorVoluntas* voluntas);

/* @linea_prava: linea prima quae legi nequit, si FALSUM */
b32
saltator_acta_legere (
    SaltatorActa* acta,
          chorda  textus,
             i32* linea_prava);

chorda
saltator_acta_scribere (
    constans SaltatorActa* acta,
                  Piscina* piscina);

/* directio ad centesimas, qualis in actis servatur */
f32
saltator_acta_directio (
    f32 x);

#endif /* SALTATOR_ACTA_H */
