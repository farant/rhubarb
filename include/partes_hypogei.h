/* partes_hypogei.h - PARTES LOCI SUBTERRANEI: muri, sola, suggestus,
 * pontes, ripae et res, ex codice structae
 *
 * Duo themata (caverna, cella) genera eadem mensuris eisdem habent:
 * locus thema mutat uno argumento, nihil aliud movetur. Mensurae et
 * genera in partes_forma.h.
 *
 * CAPSAE quibus res obstant hic simplices dantur, sine ulla asperitate
 * picturae: quod in saxo eminet numquam lusorem sistit. Aqua,
 * ripa, fungi, rudera capsam non habent.
 *
 * Determinatum: petitio eadem statuam eandem dat.
 *
 * USUS:
 *   PartisForma f = partes_hypogei_forma(PARS_MURUS);
 *   f.longitudo   = XXIV;          quartae: VI unitates
 *   statua        = partes_hypogei_struere(piscina, PARTES_CAVERNA, &f);
 *   numerus       = partes_hypogei_capsas(&f, capsae, IV);
 */
#ifndef PARTES_HYPOGEI_H
#define PARTES_HYPOGEI_H

/* <aedilis corpus="lib/partes_hypogei.c"/> */

#include "latina.h"
#include "partes_forma.h"
#include "piscina.h"
#include "statua.h"

#define PARTES_CAPSAE_MAXIMAE  II

/* capsa partis non versae, circa originem eius */
nomen structura {
    f32 x;                    /* medium */
    f32 z;
    f32 dimidium_x;
    f32 dimidium_z;
    f32 imum;
    f32 summum;
} PartisCapsa;

/* mensurae ordinariae generis, varietas 0 */
PartisForma
partes_hypogei_forma (
    PartisGenus genus);

/* mensurae intra fines? */
b32
partes_hypogei_valet (
    constans PartisForma* forma);

/* NIHIL si forma non valet aut memoria deest */
Statua*
partes_hypogei_struere (
                 Piscina* piscina,
             PartesThema  thema,
    constans PartisForma* forma);

/* Redde: quot capsae scriptae (ad @maximum) */
i32
partes_hypogei_capsas (
    constans PartisForma* forma,
             PartisCapsa* capsae,
                     i32  maximum);

/* "murus" ...; extra fines NIHIL */
constans character*
partes_hypogei_titulus (
    PartisGenus genus);

#endif /* PARTES_HYPOGEI_H */
