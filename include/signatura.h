/* signatura.h - SIGNATURA cursus: status ludi in numeros paucos
 * friatus, ut duo cursus conferantur
 *
 * Status in PARTES dividitur (persona, hora, creaturae ...), quarum
 * quaeque titulum suum et friationem suam habet: ubi cursus differunt,
 * pars dicit QUID differat. SUMMA omnia quadra clausa complectitur,
 * etiam ea quorum linea scripta non est.
 *
 * Eadem octeta eandem signaturam dant. Structurae integrae ergo tantum
 * friantur si octetos vacantes et indices (memoriae) non habent.
 *
 * PURUM: ludum nescit, plagulas non tangit.
 *
 * USUS:
 *   hic_manens constans character* constans PARTES[] = { "a", "b" };
 *   signatura_incipere(&s, PARTES, II);
 *   quoque quadro:
 *     signatura_quadrum_incipere(&s);
 *     signatura_addere(&s, ZEPHYRUM, &locus, magnitudo(locus));
 *     signatura_quadrum_claudere(&s);
 *   signatura_scribere(&s, linea, magnitudo(linea));
 */
#ifndef SIGNATURA_H
#define SIGNATURA_H

/* <aedilis corpus="lib/signatura.c"/> */

#include "latina.h"

#define SIGNATURAE_PARTES   VIII
#define SIGNATURAE_TITULUS  XXIV     /* litterae tituli, sine fine */
/* linea longissima, cum fine */
#define SIGNATURAE_LINEA    DXII

nomen structura {
    constans character* tituli[SIGNATURAE_PARTES];
                   i32  friationes[SIGNATURAE_PARTES];
                   i32  partium;
                   i32  quadra;      /* clausa */
                   i32  summa;
} Signatura;

/* @tituli: vivant quamdiu signatura; partes ultra SIGNATURAE_PARTES
 * omittuntur */
vacuum
signatura_incipere (
                       Signatura* s,
    constans character* constans* tituli,
                             i32  partium);

/* partes purgantur, summa manet */
vacuum
signatura_quadrum_incipere (
    Signatura* s);

/* @pars ignota aut @datum NIHIL: nihil fit */
vacuum
signatura_addere (
           Signatura* s,
                 i32  pars,
     constans vacuum* datum,
                 i32  octeti);

/* partes in summam feruntur; ipsae legi adhuc possunt */
vacuum
signatura_quadrum_claudere (
    Signatura* s);

/* "quadrum 60 persona 1A2B3C4D ... summa 5E6F7A8B", sine fine lineae.
 * FALSUM (et @linea vacua): capacitas non sufficit */
b32
signatura_scribere (
    constans Signatura* s,
             character* linea,
                   i32  capacitas);

#endif /* SIGNATURA_H */
