/* pampinus.h - PAMPINUS: vitis cum foliis et floribus in rete areolarum
 *
 * Caules per limites areolarum currunt (areolae.h), res una in quaque
 * areola stat: flos, racemus, folium aut petalum lapsum. Nihil ergo
 * aliud tegit, quaecumque forma impletur.
 *
 * Hic SOLAE LINEAE fiunt, ordine quo ducendae sunt; quo atramento aut
 * scalpro ducantur, pictor eligit (pampinus_charta.h in charta;
 * lapis_faciem_caelare in saxo).
 *
 * MODUS secundum Lingdong Huang, 'Non-overlapping floral patterns' (MIT
 * Media Lab), ex descriptione auctoris hic de novo scriptus: caulis ex
 * angulo in angulum pergit qua minime flectitur; ubi via deest, ramus
 * novus ex caule priore exit. Finis caulis florem accipit, areola gravis
 * semper flos fit. Cetera areola folium accipit a limite unde longissime
 * patet; cui caulis nullus vicinus est, petalum lapsum.
 *
 * TUTUM: res quaeque intra areolam suam et extra caules metitur, radiis
 * ex medio suo missis.
 *
 * EADEM BITA UBIQUE: mathematica.h, sors.h.
 */
#ifndef PAMPINUS_H
#define PAMPINUS_H

/* <aedilis corpus="lib/pampinus.c"/> */

#include "latina.h"
#include "areolae.h"
#include "piscina.h"

nomen enumeratio {
    PAMPINUS_CAULIS = ZEPHYRUM,
    PAMPINUS_PEDICULUS,      /* a caule ad folium aut florem */
    PAMPINUS_FOLIUM,         /* clausum */
    PAMPINUS_NERVUS,         /* in folio */
    PAMPINUS_PETALUM,        /* clausum */
    PAMPINUS_COR,            /* clausum: medium floris */
    PAMPINUS_ACINUS,         /* clausum: racemi */
    PAMPINUS_LAPSUM          /* clausum: petalum solum */
} PampinusGenus;

nomen structura {
    PampinusGenus  genus;
              b32  clausa;    /* finis ad initium redit */
              f64  prima;     /* crassitudo in initio ... */
              f64  ultima;    /* ... et in fine */
              f64* puncta;    /* x, y alterna */
              i32  numerus;
              s32  areola;    /* cuius res sit; caulis: AREOLAE_EXTRA */
} PampinusLinea;

nomen structura {
    PampinusLinea* lineae;
              i32  numerus;
              i32  caules;
              i32  flores;
              i32  racemi;
              i32  folia;
              i32  lapsa;
} Pampinus;

nomen structura {
    i64 semen;
    f64 crassitudo;          /* caulis primi, pars spatii medii */
    f64 intervallum;         /* inter res et caules, pars spatii */
    f64 flexus_maximus;      /* radiani: ultra hoc caulis finitur */
    f64 inclinatio;          /* radiani: quo caules libenter
                              * flectantur; signum per caulem variat */
    i32 petala;              /* floris */
} PampinusMores;

PampinusMores
pampinus_mores_ordinarii (
    i64 semen);

/* NIHIL si memoria deest */
Pampinus*
pampinus_facere (
                  Piscina* piscina,
         constans Areolae* rete,
   constans PampinusMores* mores);

#endif /* PAMPINUS_H */
