/* <aedilis corpus="lib/stml_stricte.c"/> */
/*
 * stml_stricte.h - plagulam STML STRICTE legere
 *
 * Quod ignotum est RECUSATUR, numquam neglegitur: attributum ignotum,
 * numerus extra fines. Causa Anglice scribitur ("line N: <elementum>
 * ...") in alveum STML_STRICTE_CAUSA characterum, ut is qui plagulam
 * scripsit eam legat. Dialectum ipsum (quae elementa, qui fines)
 * lector cuiusque tenet; canon idem extra programma iudicat.
 *
 * USUS:
 *   hic constans character* constans LICITA[] = { "vis", NIHIL };
 *   character causa[STML_STRICTE_CAUSA];
 *   si (   !stml_stricte_attributa_licita(causa, nodus, LICITA)
 *       || !stml_stricte_numerus(causa, nodus, "vis", 0.5f, 0.0f,
 *              1.0f, &vis))
 *       redde FALSUM;      causa homini ostenditur
 */
#ifndef STML_STRICTE_H
#define STML_STRICTE_H

#include "latina.h"
#include "stml.h"

#define STML_STRICTE_CAUSA  CC

/* causam scribere. Redde semper FALSUM:
 * 'redde stml_stricte_recusare(...)'. @nodus, @res: NIHIL licet */
b32
stml_stricte_recusare (
             character* causa,
    constans StmlNodus* nodus,
    constans character* quid,
    constans character* res);

/* nodus elementum tituli dati est? */
b32
stml_stricte_elementum_est (
    constans StmlNodus* nodus,
    constans character* titulus);

/* omnia attributa nodi in indice @licita (NIHIL finito) sunt? Aliter
 * causa et FALSUM */
b32
stml_stricte_attributa_licita (
                       character* causa,
              constans StmlNodus* nodus,
    constans character* constans* licita);

/* numerus attributi intra [minimum, maximum]; absens: @absens et
 * VERUM. Non numerus aut extra fines: causa et FALSUM */
b32
stml_stricte_numerus (
             character* causa,
    constans StmlNodus* nodus,
    constans character* titulus,
                   f32  absens,
                   f32  minimum,
                   f32  maximum,
                   f32* exitus);

/* textus attributi in alveum (truncatus). FALSUM si absens aut
 * vacuum (alveus vacuus) */
b32
stml_stricte_textus (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas);

/* idem, sed quod alveum excedit quoque FALSUM est: ubi textus
 * truncatus rem aliam nominaret (ID) */
b32
stml_stricte_textus_integer (
    constans StmlNodus* nodus,
    constans character* titulus,
             character* alveus,
                   i32  capacitas);

#endif /* STML_STRICTE_H */
