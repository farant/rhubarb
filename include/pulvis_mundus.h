/* <aedilis corpus="lib/pulvis_mundus.c"/> */
/* pulvis_mundus.h - corpus mundi (mundus.h) ut pulvis id legit
 *
 * Separatum, ne ludus qui corpora sua habet mundum in binario ferat:
 * is PulvisCorpus ipse implet.
 *
 * USUS:
 *   pulvis_corpus_mundi(&lusor.corpus, &corpus);
 *   pulvis_curare(&p, &corpus, genus, 0.0f, ventus, ms);
 */

#ifndef PULVIS_MUNDUS_H
#define PULVIS_MUNDUS_H

#include "latina.h"
#include "mundus.h"
#include "pulvis.h"

vacuum
pulvis_corpus_mundi (
    constans MundusCorpus* q,
             PulvisCorpus* corpus);

#endif /* PULVIS_MUNDUS_H */
