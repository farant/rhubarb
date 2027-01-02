/* <aedilis corpus="lib/pictura_constitutio.c"/> */
/* pictura_constitutio.h - PICTURA SIMPLEX in tabula communi:
 * "pictura.tuber", pro machinis debilibus ("potato")
 *
 * Sola pictura simplicior fit: mundus, regulae, creaturae eaedem.
 * Ordinarie FALSUM: pictura plena. Qualitas ipsa hic uno loco stat, ut
 * ambulator et harena eandem monstrent.
 *
 * MEDIA: "pictura.media", inter plenam et simplicem, pro telephonis:
 * acies visus abest et scala 0.75 est, cetera plena (Franus,
 * 2026-12-31). Sub "pictura.tuber" nihil valet.
 *
 * LUMEN CONCLAVIUM ET HYPOGEORUM quoque hic eligitur
 * (conclave_lumen.h, harena_lumen.h); hypogea sub tubere vetus servant:
 * "pictura.lumen" et una scala "pictura.claritas". Ordinarie anguli
 * obscuriores et calidi (Franus, 2026-12-30).
 *
 * ACUMEN: "pictura.acumen", pars lateris qua scaena sub novo lumine
 * antri pingitur ubi schirma densissimum est; scripturae plenae manent
 * (Franus, 2026-12-31: 0.85 gradus primus).
 *
 * NOX: "pictura.nox", oppidum et ignes noctu: 0 nihil, 1 fulgent, 2
 * illuminant et umbras iaciunt, 3 lux a parietibus redit (ordinarie).
 * Pictura simplex numquam ultra 1.
 *
 * USUS:
 *   mores = pictura_mores_ordinarii();
 *   pictura_constitutio_instituere(tabula, &mores, &causa);
 *   cum mutatur: q = pictura_tuberis_qualitas();
 *       statua_pictrix_qualitatem_ponere(sp, tuber ? &q : NIHIL);
 */

#ifndef PICTURA_CONSTITUTIO_H
#define PICTURA_CONSTITUTIO_H

#include "latina.h"
#include "constitutio.h"
#include "statua_pictrix.h"

#define PICTURA_TUBERIS_VALOR    "pictura.tuber"
#define PICTURA_MEDIAE_VALOR     "pictura.media"
#define PICTURA_LUMINIS_VALOR    "pictura.lumen"
#define PICTURA_CLARITATIS_VALOR "pictura.claritas"
#define PICTURA_CLARITATIS_GRADUS 0.25f
#define PICTURA_ACUMINIS_VALOR   "pictura.acumen"
#define PICTURA_NOCTIS_VALOR     "pictura.nox"
#define PICTURA_ANTRI_VALOR      "pictura.antrum"
#define PICTURA_NOCTIS_SUMMA     III
/* pixela picturae a quibus schirma densissimum habetur: ultra
 * 2560x1440, intra 2880x1864 */
#define PICTURA_DENSA_PIXELA     4000000u
/* terra infinita: tesserae pictae et herbosae in quamque partem */
#define PICTURA_TUBERIS_RADIUS   III
/* moles rupium simul in opere: quaeque memoriam suam tenet */
#define PICTURA_TUBERIS_MOLES    I
#define PICTURA_TUBERIS_GRAMEN   I

nomen structura {
    b32 tuber;
    b32 media;       /* si non tuber */
    b32 lumen;       /* conclavia, hypogea: umbrae et lux reflexa */
    f32 claritas;    /* 0 obscura et calida .. I clara */
    f32 acumen;      /* lumen antri in schirmate densissimo: scala
                      * picturae, 0.5 .. I */
    s32 nox;         /* lucernae foris: 0 .. PICTURA_NOCTIS_SUMMA */
    b32 antrum;      /* telephonum (-antrum-plenum): antra plena, aut
                      * simplicia */
} PicturaMores;

PicturaMores
pictura_mores_ordinarii (vacuum);

StatuaPictrixQualitas
pictura_tuberis_qualitas (vacuum);

StatuaPictrixQualitas
pictura_media_qualitas (vacuum);

/* media telephoni (optio ludi, numquam in computatris: illic media eadem
 * manet, Franus 2027-01-01): item, sed tabula umbrarum 2048 et res
 * minimae absunt. Ludus tesseras quoque ut in simplici minuit: triangula
 * dimidia, memoria minor */
StatuaPictrixQualitas
pictura_media_levis_qualitas (vacuum);

/* quae sub his moribus valet: simplex, media aut plena */
StatuaPictrixQualitas
pictura_qualitas_morum (
    constans PicturaMores* mores);

/* bulla "Picture": simplex, media, plena, iterum simplex */
vacuum
pictura_gradum_proximum (
    b32* tuber,
    b32* media);

/* gradus lucernarum foris qui sub hac qualitate valet */
s32
pictura_noctis_gradus (
    constans PicturaMores* mores,
                      b32  tuber);

/* scala picturae sub novo lumine: acumen si schirma densissimum est,
 * aliter I */
f32
pictura_acuminis_scala (
    constans PicturaMores* mores,
                      i32  latitudo,
                      i32  altitudo);

/* gradus proximus clavis: I, 0.85, 0.75, iterum I */
f32
pictura_acumen_proximum (
    f32 acumen);

/* modulum "pictura" instituere et @mores ligare. @mores ordinarii
 * sint; vivant dum tabula */
b32
pictura_constitutio_instituere (
         Constitutio* tabula,
        PicturaMores* mores,
    ConstitutioCausa* causa);

#endif /* PICTURA_CONSTITUTIO_H */
