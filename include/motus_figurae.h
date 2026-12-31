/* motus_figurae.h - figurae domi factae cum omnibus motibus suis, ad
 * iudicandum et inspiciendum
 *
 * FIGURA NOVA quae cyclos suos habet hic ordinem accipit: tunc
 * probatio_motus_figurae eam sine opere alio iudicat, et
 * bin/motus_inspector eam per titulum monstrat.
 *
 * USUS:
 *   per (k = 0; (titulus = motus_figurae_titulus(k)) != NIHIL; k++)
 *       si (motus_figuram_struere(k, &figura, piscina)) ...
 */
#ifndef MOTUS_FIGURAE_H
#define MOTUS_FIGURAE_H

/* <aedilis corpus="lib/motus_figurae.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua.h"

nomen structura {
    Statua* statua;
    chorda* tituli;     /* nodorum */
} MotusFigura;

/* NIHIL ultra ultimam */
constans character*
motus_figurae_titulus (
    i32 index);

/* FALSUM: extra fines aut memoria deest */
b32
motus_figuram_struere (
            i32  index,
    MotusFigura* figura,
        Piscina* piscina);

#endif /* MOTUS_FIGURAE_H */
