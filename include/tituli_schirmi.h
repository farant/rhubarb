/* tituli_schirmi.h - TITULI: lineae breves super scaenam, crisp in
 * magnitudine schirmi
 *
 * Linea quaeque semel in texturam albam pingitur et deinde quoque
 * quadro ubivis, quolibet colore, ponitur (imagines_schirmi.h). Iterum
 * pingitur solum cum textus aut mensura mutatur.
 *
 * Pro monitis, sonis litterarum, nominibus. Sermo longus, lectiones,
 * glossae: loquela.h.
 *
 * USUS:
 *   tituli_schirmi_initiare(&ts, piscina, quadri, via_fontis);
 *   tituli_schirmi_ligare(&ts, &imagines);
 *   quoque quadro: si (titulum_schirmi_parare(&ts, &t, "ka", pixela))
 *       titulum_schirmi_pingere(&ts, &t, x, y, 1.0f, color);
 *   ante pictricem clausam: titulum_schirmi_solvere(&ts, &t);
 */

#ifndef TITULI_SCHIRMI_H
#define TITULI_SCHIRMI_H

/* <aedilis corpus="lib/tituli_schirmi.c"/> */

#include "latina.h"
#include "fusura.h"
#include "glyphotheca.h"
#include "imagines_schirmi.h"
#include "piscina.h"

nomen structura {
             Piscina* quadri;          /* a vocante vacatur */
              Fusura  fons;
         Glyphotheca  glyphae;
     ImaginesSchirmi* imagines;
} TituliSchirmi;

/* memset ZEPHYRUM: nondum pictus */
nomen structura {
         PictrixTextura  textura;
                    i32  latitudo;
                    i32  altitudo;
                    i32  pixela;       /* quibus pictus */
     constans character* textus;       /* a vocante, dum titulus vivit */
} TitulusSchirmi;

/* FALSUM: fons legi non potest */
b32
tituli_schirmi_initiare (
          TituliSchirmi* ts,
                Piscina* piscina,
                Piscina* quadri,
     constans character* via);

vacuum
tituli_schirmi_ligare (
      TituliSchirmi* ts,
    ImaginesSchirmi* imagines);

vacuum
tituli_schirmi_destruere (
    TituliSchirmi* ts);

b32
titulum_schirmi_parare (
         TituliSchirmi* ts,
        TitulusSchirmi* t,
    constans character* textus,
                   i32  pixela);

vacuum
titulum_schirmi_solvere (
     TituliSchirmi* ts,
    TitulusSchirmi* t);

/* post pictrix_restituere: textura iam irrita est. Parare denuo
 * pingit */
vacuum
titulum_schirmi_oblivisci (
    TitulusSchirmi* t);

/* medius in (x, y), cum umbra. @color: r g b a */
vacuum
titulum_schirmi_pingere (
              TituliSchirmi* ts,
    constans TitulusSchirmi* t,
                        f32  x,
                        f32  y,
                        f32  scala,
               constans f32* color);

/* fundus obscurus sub titulo, ut super pallida legatur */
vacuum
titulum_schirmi_taenia (
              TituliSchirmi* ts,
    constans TitulusSchirmi* t,
                        f32  x,
                        f32  y,
                        f32  scala,
                        f32  vis);

#endif /* TITULI_SCHIRMI_H */
