/* imago_profilum.h - profila coloris agnoscere et Display P3 in sRGB
 * vertere (imago_photographica pars III)
 *
 * AGNITIO, NON MACHINA ICC GENERALIS (spec IV, D8): caput (spatium
 * "RGB ", PCS "XYZ ") et primariae rXYZ/gXYZ/bXYZ (s15Fixed16, ad D50
 * adaptatae) cum sRGB et Display P3 intra +-0.002 comparantur. NON
 * wtpt: profilum sRGB macOS punctum album D65 dicit (0.9505, 1,
 * 1.0891), Display P3 D50 - mensuratum 2026-12-02. Descriptio profili
 * non creditur. Profilum P3 iPhone (DXXXVI octeti) primarias et curvas
 * 'para' typi III fert (mensuratum ex missione Safari).
 *
 * FONTES: JPEG APP2 "ICC_PROFILE\0" frusta ordine sequentiae
 * reconstructa (lacuna, iteratio aut numerus discors -> MALUM); PNG
 * iCCP per flatura_zlib_inflare_in inflatum (I MiB ad summum), sRGB ->
 * SRGB, cICP primariae I -> SRGB, XII -> DISPLAY_P3, aliae -> IGNOTUM;
 * cICP translatione non XIII (curva sRGB; PQ, HLG...) aut matrice non 0
 * -> IGNOTUM. Ordo PNG: cICP ante iCCP ante sRGB. APP2 non ICC (MPF)
 * praetereuntur. Index segmentorum absens -> NULLUM.
 *
 * CONVERSIO (D8, recepta I): curva P3 (eadem ac sRGB) in lumen lineare
 * per tabulam CCLVI introituum (0..65535), matrix P3 D65 -> sRGB D65 in
 * integris x 2^14, coercitio [0, 65535], codificatio per tabulam IV M
 * XCVI introituum (lineare >> IV). Tabulae ex generatore Pythonis
 * (tools/imago_profilum_tabulae.sh) in plagula GENERATUM: hic numeri
 * integri soli (decodificatores D3). Post deminutionem facta (pixela
 * pauciora); ordo pars receptae (D9).
 *
 * Profilum malum NON recusatio: exemplar intactum fit et recordum id
 * dicit (spec V.4).
 *
 * USUS:
 *   ImagoProfilum pr = imago_profilum_ex_datis(datum, mensura, &r, p);
 *   si (pr == IMAGO_PROFILUM_DISPLAY_P3) imago_p3_ad_srgb(&parva);
 */
#ifndef IMAGO_PROFILUM_H
#define IMAGO_PROFILUM_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_forma.h"

/* <aedilis corpus="lib/imago_profilum.c"/> */

nomen enumeratio {
    IMAGO_PROFILUM_NULLUM = 0,   /* nullum profilum (sRGB supponitur) */
    IMAGO_PROFILUM_SRGB,
    IMAGO_PROFILUM_DISPLAY_P3,
    IMAGO_PROFILUM_IGNOTUM,      /* profilum aliud: intactum */
    IMAGO_PROFILUM_MALUM         /* malformatum: intactum, notatum */
} ImagoProfilum;

#define IMAGO_PROFILUM_ICCP_MAXIMUM (MXXIV * MXXIV)

/* profilum ICC iam collectum agnoscere */
ImagoProfilum
imago_profilum_agnoscere (
    constans i8* profilum,
            i32  mensura);

/* ex continente per indicem segmentorum (relatio->segmenta impleta);
 * piscina pro frustis APP2 coniunctis et iCCP inflato */
ImagoProfilum
imago_profilum_ex_datis (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                  Piscina* piscina);

/* Display P3 -> sRGB in loco; alpha intacta */
vacuum
imago_p3_ad_srgb (
    Imago* imago);

/* titulus brevis: "sRGB", "Display P3", "nullum", "ignotum",
 * "malum" */
constans character*
imago_profilum_titulus (
    ImagoProfilum profilum);

#endif /* IMAGO_PROFILUM_H */
