/* typarium.h - TYPARIUM: ex pictura linearum (atramentum in charta)
 * fit forma qua aurum corio imprimitur
 *
 * Gradus:
 *   I.   charta ab atramento separatur (limes ex ipsa pictura)
 *   II.  grana chartae et maculae solae in caelo delentur; aves et
 *        lineae manent; foramina minuta in atramento implentur
 *   III. margo vacuus secatur
 *   IV.  CAMPUS DISTANTIAE: pixelum quodque dicit quam longe ab ora
 *        lineae absit. Inde machina oram acutam in omni magnitudine et
 *        pressuram corii invenit (scidularium_corpus.umbrator)
 *
 * Exitus imago RGBA duo typaria habet:
 *   rubrum   SOLIDUM: atramentum omne aurum est
 *   viride   LINEARE: areae latae (mons, nubes) solam oram habent, et
 *            grana earum ut scintillae auri manent
 *   CXXVIII est ora; I pixelum distantiae = 127 / TYPARII_RADIUS
 *
 * Computatio sola: nec plagula nec machina.
 */

#ifndef TYPARIUM_H
#define TYPARIUM_H

/* <aedilis corpus="lib/typarium.c"/> */

#include "latina.h"
#include "imago_typus.h"
#include "piscina.h"

#define TYPARII_RADIUS      4.0f    /* pixela exitus */
#define TYPARII_ALTITUDO    1536    /* ordinaria */
#define TYPARII_LINEA       4.5f    /* latitudo orae in LINEARI */

nomen structura {
    i32 altitudo;       /* exitus; ZEPHYRUM: TYPARII_ALTITUDO */
    f32 linea;          /* pixela exitus; 0: TYPARII_LINEA */
    f32 grana;          /* vis purgationis: 0 nulla, I ordinaria */
    f32 atramentum;     /* -0.5 .. 0.5; 0 ordinarium; plus: etiam quod
                         * pallidius est atramentum habetur */
} TypariumOptiones;

nomen structura {
                  Imago imago;
                    i32 secta_latitudo;     /* fontis, post sectionem */
                    i32 secta_altitudo;
                    i32 maculae;            /* deletae */
                    i32 foramina;           /* impleta */
                    i32 areae;              /* in LINEARI cavatae */
                    f32 auri_pars;          /* SOLIDI, 0 .. 1 */
    constans character* causa;              /* Anglice, si FALSUM */
} Typarium;

/* FALSUM: nec charta nec atramentum discernitur, aut memoria deest */
b32
typarium_facere (
               constans Imago* fons,
    constans TypariumOptiones* optiones,
                      Piscina* piscina,
                     Typarium* exitus);

/* litterae: alpha (tectura 0 .. CCLV) imaginis in campum distantiae,
 * latere DIMIDIO. Canales ambo idem */
b32
typarium_ex_tectura (
    constans Imago* fons,
           Piscina* piscina,
             Imago* exitus);

#endif /* TYPARIUM_H */
