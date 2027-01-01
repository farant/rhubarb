/* scaena_sermonis_tabula.h - PICTURA SCAENAE SERMONIS in tabula
 * pixelorum: tenebrae circa, capsa magna in imo, titulus, textus
 *
 * Capsa sinistra locus imaginis est, qui supra capsam eminet: hic fundus
 * eius tantum pingitur, ipsam vocans postea in
 * ScaenaSermonisFenestella ponit (HarenaPictura: figura viva).
 *
 * USUS:
 *   scaena_sermonis_pingere(&s, tabula, piscina, "J  next", &f);
 *   tabulam in schirmum; deinde, si f.latitudo > 0, figuram in f
 */
#ifndef SCAENA_SERMONIS_TABULA_H
#define SCAENA_SERMONIS_TABULA_H

/* <aedilis corpus="lib/scaena_sermonis_tabula.c"/> */

#include "latina.h"
#include "piscina.h"
#include "scaena_sermonis.h"
#include "tabula_pixelorum.h"

/* pixela tabulae */
nomen structura {
    i32 x;
    i32 y;
    i32 latitudo;       /* ZEPHYRUM: nulla imago nunc */
    i32 altitudo;
} ScaenaSermonisFenestella;

/* @color: fundi imaginis, 0x00RRGGBB. @monitum: quae premenda sint */
vacuum
scaena_sermonis_pingere (
      constans ScaenaSermonis* s,
              TabulaPixelorum* tabula,
                      Piscina* piscina,
                          i32  color,
           constans character* monitum,
     ScaenaSermonisFenestella* fenestella);

/* finis lineae primae @textus cum @latitudo litterarum quaeque capiat,
 * verbis integris; @proxima: initium sequentis */
i32
scaena_sermonis_lineam_rumpere (
    constans character* textus,
                   i32  latitudo,
                   i32* proxima);

#endif /* SCAENA_SERMONIS_TABULA_H */
