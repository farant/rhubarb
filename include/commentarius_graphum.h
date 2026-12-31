/* commentarius_graphum.h - graphum parvum in schirmo: quadra novissima
 * ut columnae, tarda rubra, cum causa ultimi
 *
 * In tabulam superpositam ludi pingit (tabula_pixelorum.h), postquam
 * ludus suam pinxit. Nihil allocat. Lineae: XVI et XXXIII ms.
 */
/* <aedilis corpus="lib/commentarius_graphum.c"/> */
#ifndef COMMENTARIUS_GRAPHUM_H
#define COMMENTARIUS_GRAPHUM_H

#include "latina.h"
#include "tabula_pixelorum.h"
#include "commentarius.h"

#define COMMENTARII_GRAPHI_LATITUDO  184
#define COMMENTARII_GRAPHI_ALTITUDO  58

/* angulus dexter superior tabulae. Nihil si c NIHIL aut tabula
 * angustior est */
vacuum
commentarius_graphum_pingere (
    constans Commentarius* c,
          TabulaPixelorum* tabula);

#endif /* COMMENTARIUS_GRAPHUM_H */
