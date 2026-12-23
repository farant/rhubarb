/*
 * genitor_acer.h - acer saccharum: genitor arboris (genitor.h)
 *
 * Truncus unus rectus, cortice cinereo: iuveni levi, veteri in
 * laminas longas erectas fisso quarum ora una se attollit. Rami
 * OPPOSITI (bini ex eodem nodo, par quodque quarta parte gyri a
 * priore versum) sursum arcuantur et semel FURCANTUR; longitudo
 * cuiusque ad LINEAM COMAE secatur: coma densa, ovalis in iuvene,
 * rotunda et lata ("gumdrop") in vetere.
 *
 * AETAS (0 .. 1) numerus unus est quem terra petit: altitudinem,
 * crassitudinem, corticem et comam regit. APERTURA (0 .. 1): 0 arbor
 * silvae (truncus altus nudus, coma angusta), 1 arbor campi (truncus
 * brevis, coma lata rotunda). Cetera parametra his addunt.
 *
 * TEMPORA: ver folia parva flavo-viridia; aestas plena, viridia
 * obscura; autumnus aurea, aurantia aut rubra (parametrum
 * color_autumni; glebae exteriores rubriores), pars lapsa; hiems
 * nuda. Truncus et rami per annum IDEM sunt.
 *
 * Mensurae: unitates mundi (persona II alta); pes in origine. Scala
 * ad betulam relata (Franus XII-XXII): acer eiusdem aetatis circa
 * 1.3 - 1.5 altior, non scala vera.
 */

#ifndef GENITOR_ACER_H
#define GENITOR_ACER_H

/* <aedilis corpus="lib/genitor_acer.c"/> */

#include "genitor.h"

/* quod aetas, apertura et scalae dant */
nomen structura {
    f32 altitudo;        /* apex comae */
    f32 radius_trunci;   /* ad pedem, sine radicibus */
    f32 coma_initium;    /* altitudo ramorum imorum */
    f32 coma_radius;     /* radius comae latissimae */
} GenitorAcerMensurae;

constans Genitor*
genitor_acer (vacuum);

/*
 * genitor_acer_mensurae - mensuras arboris ex petitione computare
 * (truncus solidus in tabula gressus, spatium inter arbores)
 *
 * Valores petitionis intra fines esse debent (genitor_valorem_ponere
 * eos cogit). Argumentum NIHIL: nihil fit.
 */
vacuum
genitor_acer_mensurae (
    constans GenitorPetitio* petitio,
        GenitorAcerMensurae* mensurae);

#endif /* GENITOR_ACER_H */
