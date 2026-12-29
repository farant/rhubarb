/* harena_merces_scriptura.h - TEXTUS MERCIUM: nummi, fugae paratae,
 * merx apud quam lusor stat, quid emptum aut negatum sit */
#ifndef HARENA_MERCES_SCRIPTURA_H
#define HARENA_MERCES_SCRIPTURA_H

/* <aedilis corpus="lib/harena_merces_scriptura.c"/> */

#include "latina.h"
#include "harena_merces.h"
#include "piscina.h"
#include "pugna.h"
#include "tabula_pixelorum.h"

/* @plenus: et merx et nuntii (non dum tabella aut pausa patet) */
vacuum
harena_merces_scribere (
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mores,
                constans Pugna* pugna,
               TabulaPixelorum* tabula,
                       Piscina* piscina,
                           b32  plenus);

/* res emptae linea una, si quae sunt (pausa) */
vacuum
harena_merces_res_scribere (
    constans HarenaMerces* merces,
          TabulaPixelorum* tabula,
                  Piscina* piscina,
                      i32  y);

#endif /* HARENA_MERCES_SCRIPTURA_H */
