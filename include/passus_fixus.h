/*
 * passus_fixus.h - PASSUS FIXUS: tempus ludi quod quadra numerant, non
 * horologium
 *
 * Quadrum quodque tempus ludi eodem numero millisecundorum promovet,
 * quantumcumque temporis veri interim fluxit. Cursus iterum actus
 * ergo eadem quadra dat, et pictura quadri N cum pictura quadri N
 * cursus alterius comparari potest.
 *
 * Bibliotheca NUMEROS tantum tenet: horologium verum non legit, nihil
 * pingit, plagulas non tangit. Vocans quoque quadro
 * semel promovet, tempus ludi hinc solum legit, et rogat num
 * quadrum capiendum aut cursus finitus sit.
 *
 * QUADRA AB I NUMERANTUR: ante promotionem primam quadrum est 0 et
 * tempus PASSUS_FIXUS_INITIUM; post eam quadrum I est.
 *
 * USUS:
 *   passus_fixus_initiare(&p, PASSUS_FIXUS_ORDINARIUS);
 *   passus_fixus_capturas_legere(&p, "30,60,120");
 *   passus_fixus_finem_ponere(&p, CXX);
 *   quoque quadro:
 *     ms = passus_fixus_promovere(&p);
 *     gradus ludi per ms; pictio
 *     si (passus_fixus_capiendum(&p)) quadrum scribere
 *   Ludus cum fenestra: horologium_ludi.h haec ipse facit.
 */

#ifndef PASSUS_FIXUS_H
#define PASSUS_FIXUS_H

/* <aedilis corpus="lib/passus_fixus.c"/> */

#include "latina.h"

/* tempus ludi ante quadrum primum (ms). Non 0: nonnulli 0 pro 'nondum'
 * habent */
#define PASSUS_FIXUS_INITIUM           ((s64)M)
#define PASSUS_FIXUS_ORDINARIUS        XVI   /* ms per quadrum */
/* mundus gradum longiorem C ms truncat (mundus_gradi): passus longior
 * tempus ludi a mundo separaret */
#define PASSUS_FIXUS_MAXIMUS           C
#define PASSUS_FIXUS_QUADRUM_MAXIMUM   1000000
#define PASSUS_FIXUS_CAPTURAE_MAXIMAE  LXIV

/* campi legendi solum; structura nullata: passus fixus non agit */
nomen structura {
    b32 activus;
    s64 passus;         /* ms per quadrum */
    s64 nunc;           /* tempus ludi, ms */
    i32 quadrum;        /* praesens, ab I; 0: nondum */
    i32 finis;          /* quadrum ultimum; 0: non datum */
    i32 capturae[PASSUS_FIXUS_CAPTURAE_MAXIMAE];    /* crescentes */
    i32 capturarum;
} PassusFixus;

/* parare. FALSUM (et nihil agit) si passus extra I ..
 * PASSUS_FIXUS_MAXIMUS */
b32
passus_fixus_initiare (
    PassusFixus* p,
            s64  passus);

/* quadra capienda: numeri decimales virgulis divisi, stricte
 * crescentes, ut "30,60,120"; sine spatiis. FALSUM: textus pravus aut
 * nimis multa, et index prior manet */
b32
passus_fixus_capturas_legere (
           PassusFixus* p,
    constans character* textus);

/* quadrum ultimum ponere. FALSUM si extra I ..
 * PASSUS_FIXUS_QUADRUM_MAXIMUM, aut ante capturam ultimam (captura
 * numquam fieret) */
b32
passus_fixus_finem_ponere (
    PassusFixus* p,
            s64  quadrum);

/* quadrum proximum incipit. Redde: ms promota */
s64
passus_fixus_promovere (
    PassusFixus* p);

/* quadrum praesens capiendum est? */
b32
passus_fixus_capiendum (
    constans PassusFixus* p);

/* cursus finitus: quadrum ultimum iam actum est. Sine fine dato
 * captura ultima finis est; sine utroque numquam */
b32
passus_fixus_finitum (
    constans PassusFixus* p);

/* via capturae quadri praesentis: BASIS_NNNNNN.png. FALSUM si
 * @capacitas non sufficit (via tunc vacua) */
b32
passus_fixus_viam_scribere (
    constans PassusFixus* p,
      constans character* basis,
               character* via,
          memoriae_index  capacitas);

#endif /* PASSUS_FIXUS_H */
