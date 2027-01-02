/* ludus_exemplaria_index.h - INDEX EXEMPLARIUM: quae plagulae iuxta
 * servatum iaceant, sub nomine "VIA.GENUS-N"
 *
 * Nomen EXACTE legitur: "VIA.tuta-7" exemplar est, "VIA.tuta-7.sera"
 * aut "VIA.tuta-7x" non est. Ergo quod ex hoc indice deletur, aliud
 * esse non potest.
 *
 * USUS:
 *   x = ludus_exemplaria_enumerare(via, "tuta", piscina);
 *   e = (LudusExemplarIntroitus*)xar_obtinere(x, k);
 */
#ifndef LUDUS_EXEMPLARIA_INDEX_H
#define LUDUS_EXEMPLARIA_INDEX_H

/* <aedilis corpus="lib/ludus_exemplaria_index.c"/> */

#include "latina.h"
#include "piscina.h"
#include "xar.h"

nomen structura {
    character* via;
          s64  numerus;
} LudusExemplarIntroitus;

/* Xar LudusExemplarIntroitus, numero MAXIMO primo. Directorium quod
 * abest: vacuum. NIHIL: memoria deest */
Xar*
ludus_exemplaria_enumerare (
    constans character* via,
    constans character* genus,
               Piscina* piscina);

/* servatum @via iam in @nova motum est: exemplaria eius ("tuta",
 * "ante") sequuntur, ne servato postea ibidem creato attribuantur.
 * Quod moveri non potest manet */
vacuum
ludus_exemplaria_sequi (
    constans character* via,
    constans character* nova,
               Piscina* piscina);

#endif /* LUDUS_EXEMPLARIA_INDEX_H */
