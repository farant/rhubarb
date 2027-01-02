/* sermo_mercatoris.h - mercator in ludo loquitur: quid quando dicat,
 * et bulla super caput eius
 *
 * Quid dicat ex eis pendet quae lusor agit: accedentem salutat, apud
 * mercem pretium VERUM dicit, pauperi consilium dat, vendito gratias
 * agit; otioso interdum aliquid narrat. Textus ex sarcina linguae
 * leguntur (linguae/iaponica/mercator.tsv, ordine SermoLinea).
 * Glossam solum habent verba et litterae quae lusor didicit
 * (eruditio.h, index unus ludi): ludus indicem quoque gradu dat.
 *
 * Bulla ipsa: sermo_bulla.h. Mercator in hypogeo idem loquitur
 * (SermoStatus.in_hypogeo): de loco suo narrat, non de caelo.
 *
 * USUS:
 *   sermo_mercatoris_incipere(&s, "linguae/iaponica", piscina);
 *   sermo_machinam_ligare(&s, pictrix);        (sine ea: nihil pingit)
 *   quoque gradu: sermo_eruditionem_ponere(&s, &eruditio);
 *       sermo_mercatoris_gradui(&s, &status, ms);
 *   post scaenam: sermo_mercatoris_pingere(&s, &oculus, x, y,
 *       latitudo, altitudo, NIHIL);
 *   sermo_mercatoris_claudere(&s);             (ante pictricem)
 */

#ifndef SERMO_MERCATORIS_H
#define SERMO_MERCATORIS_H

/* <aedilis corpus="lib/sermo_mercatoris.c"/> */

#include "latina.h"
#include "dicta_tabula.h"
#include "eruditio.h"
#include "kana.h"
#include "peculium.h"
#include "pictrix.h"
#include "piscina.h"
#include "sermo_bulla.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen enumeratio {
    SERMO_AVE = ZEPHYRUM,
    SERMO_PRETIUM,
    SERMO_CALCEI,
    SERMO_PAUPER,
    SERMO_CORVI,
    SERMO_PLUVIA,
    SERMO_GRATIAS,
    SERMO_FORAMEN,                   /* in hypogeo */
    SERMO_TENEBRAE,
    SERMO_GIGAS,
    SERMO_LINEAE,
    SERMO_NULLA = SERMO_LINEAE
} SermoLinea;

/* quod mercator de lusore videt */
nomen structura {
                   i64 locus;        /* quis mercator; 0: nullus */
    StereometriaVector caput;        /* punctum super pilleum */
                   f32 distantia;    /* lusoris a mercatore */
                   b32 ad_mercem;    /* lusor apud mercem stat */
           PeculiumRes merx;         /* si ad_mercem */
                   s32 pretium;
                   s32 nummi;
                   i32 venditae;     /* huius mercatoris */
                   b32 pluit;
                   b32 in_hypogeo;
} SermoStatus;

nomen structura {
                b32 valet;
        DictaTabula dicta;
           Eruditio eruditio;       /* ut ultimo data est */
          KanaScita kana;
         SermoBulla bulla;
    /* sermo */
         SermoLinea linea;          /* NULLA: tacet */
        SermoStatus status;         /* ultimus */
                i64 tempus;         /* ms ex quo linea finita est, aut
                                      * ex quo tacet */
                b32 salutatum;
                i32 consilia;       /* quot iam narrata */
                s32 pretium;        /* quod linea dicit */
 StereometriaVector caput;          /* ultimum notum */
} SermoMercatoris;

/* FALSUM: sarcina legi non potest aut manca est; mercator tacet */
b32
sermo_mercatoris_incipere (
       SermoMercatoris* s,
    constans character* sarcina,
               Piscina* piscina);

/* FALSUM: umbrator non vertitur */
b32
sermo_machinam_ligare (
    SermoMercatoris* s,
            Pictrix* pictrix);

/* post pictrix_restituere: linea quae dicitur manet */
b32
sermo_machinam_restituere (
    SermoMercatoris* s);

vacuum
sermo_mercatoris_claudere (
    SermoMercatoris* s);

/* quid lusor didicerit; idem index iterum datus nihil mutat. Linea
 * quae nunc dicitur statim explicatur */
vacuum
sermo_eruditionem_ponere (
      SermoMercatoris* s,
    constans Eruditio* eruditio);

vacuum
sermo_mercatoris_gradui (
          SermoMercatoris* s,
     constans SermoStatus* status,
                      i32  ms);

/* rectangulum scaenae in schirmo; meta postea fenestra est.
 * @areae: ut in sermo_bullam_pingere */
vacuum
sermo_mercatoris_pingere (
          SermoMercatoris* s,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae);

#endif /* SERMO_MERCATORIS_H */
