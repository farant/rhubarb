/* heros_unicornis.h - unicornis regina: cornu tortum, corona, cincinni
 * et trica colorum caelestis arcus, toga stellata, manicae acutae
 * intus virgatae, pallium longum cum syrmate
 *
 * Partes solae (heros_partes.h); figura ipsa ex heroes/unicorn.stml
 * fit. "pallium" demi potest: toga sub eo integra est. Trica duplex
 * est: "trica" trans umerum sinistrum ante pectus cadit, "trica_tergi"
 * per tergum; figura unam earum sumat.
 *
 * Trica ossa caudae gerit (figura caudam non ostendit): in motibus ut
 * cauda trahitur.
 *
 * USUS:
 *   heros_partem_invenire("unicornis.pallium", XVII, &genus);
 */
#ifndef HEROS_UNICORNIS_H
#define HEROS_UNICORNIS_H

/* <aedilis corpus="lib/heros_unicornis.c"/> */

#include "latina.h"
#include "heros_partes.h"
#include "stereometria.h"

/* dimidia latitudo togae ad manus demissas */
#define HEROIS_UNICORNIS_VESTIS  0.47f

/* ordines tabulae syrmatis: primus in cervice haeret, ab ORDINE_SOLI
 * humi iacet */
#define HEROIS_SYRMATIS_ORDINES  13
#define HEROIS_SYRMATIS_SOLUM    9

/* punctum medii pallii (crassitudine neglecta) in corpore communi:
 * @ordo fractus 0 .. ORDINES - I, @latus -1 (dextra) .. 1 */
StereometriaVector
heros_unicornis_syrma (
    f32 ordo,
    f32 latus);

/* idem, syrma sublato: pallium a cervice recta pendet, longitudo
 * eadem */
StereometriaVector
heros_unicornis_syrma_pendens (
    f32 ordo,
    f32 latus);

#define HEROIS_TOGAE_ORDINES   9
#define HEROIS_TOGAE_COLUMNAE  9

/* punctum extimum togae: @plaga 0 ante, 1 sinistra, 2 tergo, 3 dextra;
 * columnae angulo crescente */
StereometriaVector
heros_unicornis_toga (
    i32 plaga,
    i32 ordo,
    i32 columna);

constans HerosGenus*
heros_unicornis_genus (vacuum);

#endif /* HEROS_UNICORNIS_H */
