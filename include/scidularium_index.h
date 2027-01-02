/* scidularium_index.h - INDEX SCIDULARUM linguae unius: plagula
 * scidulae/LINGUA.stml
 *
 *   <scidularium lingua="latina" titulus="Lingua Latina"
 *                fons="linguae/latina/latina.ttf" folia="6"
 *                picturae="latina/latin-"
 *                corium="0.20 0.05 0.04" charta="0.93 0.89 0.80">
 *     <pagina thema="cibi">
 *       <scidula id="malum" scriptura="malum" forma="malum, mali n."
 *                sensus="apple" status="inventa" lamina="verum">
 *         <pictura via="latina/latin-apple-1.png"/>
 *         <dictum scriptura="..." sensus="..." quis="..."/>
 *       </scidula>
 *
 * Pagina quaeque IV loculos habet, ordine; paginae ordine folia
 * implent.
 * Liber linguae cuiusque EUNDEM ordinem thematum habet.
 *
 * status:  inventa   scidula in loculo est
 *          visa      res visa est, scidula deest: imago pallida
 *                    (umbra="communis/umbra-ovis.png")
 *          ignota    loculus vacuus
 * picturae: initium viarum. Picturae ex sensu quaeruntur: sensus
 *          "bread" -> latina/latin-bread-1.png, -2 ... Quae adest
 *          apparet, etiam si status scidulam nondum inventam dicit
 * fons_plenus: fons totus in bibliotheca rerum (extra arborem)
 * pictura: plures eiusdem verbi unum loculum habent, prima ante
 * id:      verbum SINE lineolis longarum; scriptura lineolas habet
 * lectio:  Iaponice, sonus verbi (in tergo)
 *
 * Viae picturarum in assets__communia/scidulae (bibliotheca_rerum.h).
 * Quod ignotum est recusatur, causa Anglice.
 */

#ifndef SCIDULARIUM_INDEX_H
#define SCIDULARIUM_INDEX_H

/* <aedilis corpus="lib/scidularium_index.c"/> */

#include "latina.h"
#include "piscina.h"
#include "stml_stricte.h"

#define SCIDULARII_PAGINAE   XXXII
#define SCIDULARII_LOCULI    IV
#define SCIDULARII_PICTURAE  VI       /* eiusdem verbi */
#define SCIDULARII_TEXTUS    CXCII
#define SCIDULARII_VIA       XCVI

nomen enumeratio {
    SCIDULA_IGNOTA = ZEPHYRUM,
    SCIDULA_VISA,
    SCIDULA_INVENTA
} ScidulaStatus;

nomen structura {
        character id[XXXII];
        character scriptura[LXIV];      /* notis dicti (dictum.h) */
        character forma[XCVI];
        character lectio[LXIV];
        character sensus[LXIV];
        character dictum[SCIDULARII_TEXTUS];
        character dicti_sensus[SCIDULARII_TEXTUS];
        character dicti_quis[LXIV];
        character umbra[SCIDULARII_VIA];
        character picturae[SCIDULARII_PICTURAE][SCIDULARII_VIA];
              i32 picturarum;
    ScidulaStatus status;
              b32 lamina;               /* ora et verbum aurea */
} Scidula;

nomen structura {
    character lingua[XXXII];
    character titulus[LXIV];
    character fons[SCIDULARII_VIA];
    character fons_plenus[SCIDULARII_VIA];  /* in bibliotheca rerum;
                                             * "" aut absens: fons */
    character picturae[SCIDULARII_VIA];     /* initium viarum: "" aut
                                             * "latina/latin-" */
          f32 corium[III];              /* lux linearis */
          f32 charta[III];              /* sRGB, 0 .. 1 */
      Scidula loculi[SCIDULARII_PAGINAE][SCIDULARII_LOCULI];
    character themata[SCIDULARII_PAGINAE][XXXII];
          i32 paginarum;                /* scriptae */
          i32 foliorum;
    character causa[STML_STRICTE_CAUSA];
} ScidulariumIndex;

/* FALSUM: index->causa dicit cur */
b32
scidularium_indicem_legere (
      ScidulariumIndex* index,
    constans character* via,
               Piscina* piscina);

/* idem ex textu (probationes) */
b32
scidularium_indicem_ex_textu (
    ScidulariumIndex* index,
              chorda  textus,
             Piscina* piscina);

/* scidula in loco (pagina * IV + loculus); NIHIL extra paginas
 * scriptas */
constans Scidula*
scidularium_scidula (
    constans ScidulariumIndex* index,
                          i32  locus);

/* via picturae  (I ..) scidulae ex sensu Anglico:
 * picturae + "bread" + "-1.png". @via: SCIDULARII_VIA octeti. Vocans
 * quaerit an adsit. FALSUM: index initium non dat aut scidula sensum */
b32
scidularium_viam_picturae (
    constans ScidulariumIndex* index,
             constans Scidula* scidula,
                          i32  numerus,
                    character* via);

#endif /* SCIDULARIUM_INDEX_H */
