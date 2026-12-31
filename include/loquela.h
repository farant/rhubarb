/* loquela.h - persona loquitur: dictum in bulla super caput eius
 *
 * Quod ludus tenet dum colloquium patet: linea praesens (dictum.h),
 * quot litterae iam apparuerint, et ubi in schirmo bulla stet. Pictura
 * in TabulaPixelorum MAGNITUDINIS IPSIUS SCHIRMI cadit, ita littera
 * acutissima est quacumque scaena subiecta (etsi illa pixela magna
 * habet).
 *
 * Linea semel componitur; iterum componitur cum verbum invenitur aut
 * schirmus mutatur (loquela_dicere iterum voca: litterae iam dictae
 * manent si textus idem est).
 *
 * USUS:
 *   loquela_initiare(&l, fons_octeti, piscina);
 *   loquela_dicere(&l, textus, verba, verborum, latitudo, altitudo);
 *   quoque quadro:
 *     loquela_gradui(&l, ms);
 *     si (loquela_mutata(&l, caput_x, caput_y))
 *         tabula_pixelorum_vacare(tabula, ZEPHYRUM);
 *         loquela_pingere(&l, tabula, caput_x, caput_y);
 *         si (loquela_area(&l, &x, &y, &latitudo, &altitudo))
 *             lamina_renovare(&lamina, tabula, x, y, latitudo,
 *                 altitudo, piscina);
 *         alioquin lamina_vacare(&lamina);
 *     lamina_pingere(&lamina);
 */

#ifndef LOQUELA_H
#define LOQUELA_H

/* <aedilis corpus="lib/loquela.c"/> */

#include "latina.h"
#include "bulla.h"
#include "chorda.h"
#include "dictum.h"
#include "fusura.h"
#include "glyphotheca.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

#define LOQUELAE_RUNAE_PER_SECUNDAM  XXVIII

nomen structura {
        Piscina* piscina;           /* lineae praesentis */
        Piscina* officina;          /* bullae */
    Glyphotheca  glyphae;
         Fusura  fons;
         Dictum  dictum;
         chorda  textus;
          Bulla  bulla;             /* ut ultimo picta est */
            s32  dictum_x;          /* angulus dicti in schirmo */
            s32  dictum_y;
    /* vocans ponit post initiare; ante loquela_dicere mutet */
 constans KanaScita* kana;          /* soni super kana; NIHIL nulli */
                b32  soni_lectionis;
                i32  altitudo;          /* schirmi lineae compositae */
                i64  tempus;            /* ms ex quo linea incepit */
                b32  patet;
            /* pictura ultima, ad loquela_mutata */
            b32 picta;
            i32 picti;             /* octeti tum dicti */
} Loquela;

/* FALSUM: fons legi non potest aut memoria deest. @fons: octeti
 * plagulae, vivant dum loquela */
b32
loquela_initiare (
    Loquela* l,
     chorda  fons,
    Piscina* piscina);

vacuum
loquela_destruere (
    Loquela* l);

/* FALSUM: textus male notatus (loquela clauditur). Textus idem
 * iterum datus litteras iam dictas tenet. @textus vivat dum patet */
b32
loquela_dicere (
                  Loquela* l,
                   chorda  textus,
    constans DictumVerbum* verba,
                      i32  verborum,
                      i32  latitudo,
                      i32  altitudo);

vacuum
loquela_claudere (
    Loquela* l);

vacuum
loquela_gradui (
    Loquela* l,
        i32  ms);

/* tota linea iam dicta? */
b32
loquela_finita (
    constans Loquela* l);

/* lineam totam statim ostendere */
vacuum
loquela_complere (
    Loquela* l);

/* (os_x, os_y): summum capitis loquentis in schirmo; bulla supra stat
 * et intra schirmum manet */
vacuum
loquela_pingere (
            Loquela* l,
    TabulaPixelorum* tabula,
                s32  os_x,
                s32  os_y);

/* Differretne pictura nova ab ultima? Tabulam eandem servans vocans
 * vacare et pingere tum solum debet: bulla magna aliquot ms poscit.
 * VERUM semel post claudere quoque (bulla delenda) */
b32
loquela_mutata (
    constans Loquela* l,
                 s32  os_x,
                 s32  os_y);

/* Rectangulum schirmi quod loquela_pingere ultimo tetigit, cauda
 * inclusa; partem extra schirmum habere potest. FALSUM: nihil pictum
 * est */
b32
loquela_area (
    constans Loquela* l,
                 s32* x,
                 s32* y,
                 i32* latitudo,
                 i32* altitudo);

/* verbum notatum in puncto schirmi (mus); NIHIL si nullum. Valet post
 * loquela_pingere */
constans DictumLocus*
loquela_locus (
    constans Loquela* l,
                 s32  x,
                 s32  y);

#endif /* LOQUELA_H */
