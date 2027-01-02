/* scidularium_imago.h - FACIES SCIDULARUM ut pixela: frons, tergum,
 * loculus vacuus, titulus tegumenti
 *
 * Frons: pictura III:IV sine ulla mutatione, circum eam margo chartae
 * angustus, infra taenia cum verbo; scidula tota II:III. Pictura ipsa
 * numquam scribitur super: verbum ludus addit, ergo pictura alia in
 * locum eius poni potest.
 *
 * Pixela RGBA, linea summa prima. ALPHA non perspicuitas est sed
 * LAMINA: 0 ubi aurum est, CCLV ubi charta (scidularium_folium). In
 * titulo et in indice solo alpha perspicuitas est.
 *
 * Computatio sola: nec fenestra nec machina.
 */

#ifndef SCIDULARIUM_IMAGO_H
#define SCIDULARIUM_IMAGO_H

/* <aedilis corpus="lib/scidularium_imago.c"/> */

#include "latina.h"
#include "fusura.h"
#include "glyphotheca.h"
#include "imago_typus.h"
#include "piscina.h"
#include "scidularium_index.h"

/* litterae unius libri; Anglica semper ex fonte Latino */
nomen structura {
         Fusura lingua;
         Fusura anglica;
    Glyphotheca glyphae;
} ScidulariumTypi;

/* FALSUM: fons legi non potest */
b32
scidularii_typos_aperire (
        ScidulariumTypi* typi,
     constans character* via_linguae,
     constans character* via_anglicae,
                Piscina* piscina);

vacuum
scidularii_typos_claudere (
    ScidulariumTypi* typi);

/* Pictura ad fenestram scidulae @latitudo latae secta et minuta, umbra
 * ad loculum: quod diutissime durat, ante componendum (etiam in
 * operario: scidularium_opera.h). Integrae quoque componi possunt, et
 * exitus idem est. pixela NIHIL: memoria deest */
Imago
scidulae_picturam_aptare (
    constans Imago* pictura,
               i32  latitudo,
           Piscina* piscina);

Imago
scidulae_umbram_aptare (
    constans Imago* umbra,
               i32  latitudo,
           Piscina* piscina);

/* @pictura NIHIL: charta colorata pro pictura. Omnia ad @latitudinem
 * mensurantur (altitudo = III/II). FALSUM: memoria deest */
b32
scidulae_frontem_componere (
              ScidulariumTypi* typi,
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
               constans Imago* pictura,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina);

/* sensus Anglicus, forma lexici, dictum auditum */
b32
scidulae_tergum_componere (
              ScidulariumTypi* typi,
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina);

/* loculus sine scidula; @umbra (imago albo et nigro, NIHIL licet)
 * pallide impressa */
b32
scidulae_vacuam_componere (
    constans ScidulariumIndex* index,
               constans Imago* umbra,
                          i32  latitudo,
                           i8* pixela,
                      Piscina* officina);

/* litterae albae, alpha perspicuitas; mediae */
b32
scidularii_titulum_componere (
       ScidulariumTypi* typi,
    constans character* textus,
                   i32  latitudo,
                   i32  altitudo,
                    i8* pixela,
               Piscina* officina);

/* Littera prima quam fons non habet; 0: omnes adsunt. Notae dicti
 * (dictum.h) non numerantur */
s32
scidularii_runa_deest (
        constans Fusura* fons,
     constans character* textus);

#endif /* SCIDULARIUM_IMAGO_H */
