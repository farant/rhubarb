/*
 * strata.h - STRATA MACHINAE: quis modulus quem includere possit
 *
 * Plagula una (strata.stml, canon strata.canon) stratum cuiusque
 * moduli machinae ludorum declarat, ab imo: systema, nucleus,
 * supellex, ludus; extra strata: applicationes. Hoc iudicium lineas
 * #include VERAS legit et cadit ubi modulus stratum superius includit.
 *
 * REGULAE
 *   - modulus stratum suum et inferiora includere potest;
 *   - externum (<externum patet="ludus">) stratis nominatis solis
 *     patet;
 *   - in strato familiae="declarandae" familia familiam aliam solum
 *     includit si utitur= eam nominat;
 *   - modulus non declaratus, a declarato inclusus, vitium est: modulus
 *     novus locum accipere debet;
 *   - exceptio, usus, modulus declaratus cui nihil verum respondet
 *     vitium est: index solum minuitur.
 *
 *   - stratum cum conspectus="VIA" documentum pro homine habet:
 *     modulus quisque eius semel ibi stat, sub strato et familia
 *     suis, et exemplum functiones vocat quae in capite sunt.
 *
 * CONSPECTUS (Markdown): '## `stratum`', '### `familia`', et ordo
 *   | `modulus` | quid agat | `exemplum(...)` |
 * Cetera documenti libera sunt.
 *
 * MODULUS = basis plagulae: include/X.h, lib/X.h, lib/X.c, lib/X.m et
 * partes hospitum (lib/X_windows.c ... per <partes suffixa=>).
 *
 * LECTIO LEXICA, non expansio: rami #ifdef OMNES leguntur (Windows in
 * Mac et contra), etiam '#if 0'; commentaria et litterae praetereuntur.
 * Extractor aedilis (silva) ramum hospitis solum videt, et .m per clang
 * legit - ideo hic non adhibetur.
 *
 * MACHINA PURA: ingressus per UnitatesSutura (unitates_arboris.h pro
 * arbore vera; probationes plagulas in memoria dant).
 */

#ifndef STRATA_H
#define STRATA_H

/* <aedilis corpus="lib/strata.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "unitates.h"

#define STRATA_DECLARATIO "strata.stml"

/* directiva inclusionis una */
nomen structura {
    chorda titulus;       /* inter signa; obscura: textus */
       i32 linea;         /* ab I */
       b32 angulata;      /* forma <x.h> */
       b32 obscura;   /* nec "..." nec <...>: per macrum */
} StrataInclusio;

nomen enumeratio {
    STRATA_SUPERIUS = I,         /* stratum superius aut externum */
    STRATA_NON_DECLARATUS,       /* modulus inclusus sine loco */
    STRATA_USUS_NON_DECLARATUS,  /* familia aliam sine utitur= */
    STRATA_OBSCURA,          /* #include per macrum */
    STRATA_EXCEPTIO_VANA,        /* exceptio cui nihil respondet */
    STRATA_USUS_VANUS,           /* utitur= cui nihil respondet */
    STRATA_MODULUS_ABSENS,       /* declaratus sine plagula */
    STRATA_CONSPECTUS            /* documentum a declaratione aut
                                  * capite discrepat */
} StrataVitiumGenus;

nomen structura {
    StrataVitiumGenus genus;
               chorda via;       /* plagula aut declaratio ipsa */
                  i32 linea;
               chorda causa;
} StrataVitium;

nomen structura {
    chorda ex;
    chorda ad;
    chorda gradus;     /* gradus consilii qui eam tollit */
    chorda causa;
       i32 linea;      /* in declaratione */
       i32 usus;       /* quot lineae #include ei respondent */
} StrataExceptio;

nomen structura {
     Xar* vitia;           /* StrataVitium, ordine viarum */
     Xar* exceptiones;     /* StrataExceptio, OMNES: numquam tacentur */
     i32  moduli;          /* declarati, applicationibus inclusis */
     i32  plagulae;        /* lectae */
     i32  inclusiones;     /* iudicatae */
} StrataIudicium;

/* genus vitii ut verbum machinae legendum: "superius", ... */
constans character*
strata_vitii_titulus (
    StrataVitiumGenus genus);

/* directivae inclusionum textus C aut ObjC, ordine: Xar de
 * StrataInclusio. Chordae in textum ipsum spectant */
Xar*
strata_inclusiones_legere (
      chorda  textus,
     Piscina* piscina);

/* declarationem legere et arborem iudicare. NIHIL et *causa_out si
 * nihil iudicari potuit (declaratio absens aut prava, enumeratio
 * fracta, plagula illegibilis) - numquam 'sanum' tacitum */
StrataIudicium*
strata_iudicare (
    constans UnitatesSutura* sutura,
         constans character* via_declarationis,
                    Piscina* piscina,
                     chorda* causa_out);

#endif /* STRATA_H */
