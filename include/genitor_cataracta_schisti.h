/*
 * genitor_cataracta_schisti.h - genitor "cataracta_schisti": rivus per
 * gradus schisti cadens
 *
 * Laminae CONTRA cursum leniter descendunt: labrum cuiusque gradus
 * margo fasciculi duri est, et post labrum aqua in lacuna stat.
 * Frons gradus laminas transversas frangit. Rivus in alveo inter
 * ripas altiores currit (documentum Frani, 5.1.7).
 *
 * 'inclinatio' extra II ad XXV gradus ad proximum redit. Cursus
 * directioni laminarum perpendicularis est.
 *
 * AQUA ex petra iam sculpta computatur: lacunae ad labrum implentur,
 * pellicula per frontes cadit. Superficies stat, non fluit; 'aqua' 0
 * alveum siccum dat.
 *
 * Mensurae in PEDIBUS. Origo: medium vestigii, humus y = 0.
 *
 * IN FLUMINE (genitor_cataracta_schisti_in_flumine): gradus non sorte
 * fiunt sed flumen vocantis sequuntur, et aqua vocantis est. Laminae
 * tunc quolibet cadunt, sicut in rupibus vicinis: saxum aqua limatur,
 * ut in medio rivo nusquam super aquam exstet, et ripae in solum
 * vocantis intrant. Sine flumine forma octetum pro octeto eadem manet.
 */

#ifndef GENITOR_CATARACTA_SCHISTI_H
#define GENITOR_CATARACTA_SCHISTI_H

/* <aedilis corpus="lib/genitor_cataracta_schisti.c"/> */

#include "genitor.h"

#define CATARACTAE_GRADUS_MAXIMI  VIII
#define CATARACTAE_PUNCTA_MAXIMA  XXXII
/* solum: loci secundum latus, passu uno, a -SEMILATA ad +SEMILATA */
#define CATARACTAE_SEMILATA       XIV
#define CATARACTAE_LATERA         (II * CATARACTAE_SEMILATA + I)
/* ripae petra ultra aquam */
#define CATARACTAE_RIPA           6.0f

/* flumen quod petra sequitur, in axibus STATUAE et UNITATIBUS (non
 * pedibus). w: secundum cursum; l: ad latus (-cursus_z, cursus_x) */
nomen structura {
    f32 cursus_x;       /* unitarius: quo aqua fluit */
    f32 cursus_z;
    f32 initium;        /* petra ab hoc w ad illud */
    f32 finis;
    f32 fundus;         /* y infima: sub solo huius partis */
    f32 sutura;         /* > initium: ante hoc w forma prior stat, haec
                         * sub ea latet. Formae eiusdem fluminis eadem
                         * origine et semine fiunt: tabulae congruunt */
    b32 pergit;         /* infra labrum ultimum petra ad 'finis' alveum
                         * tegit; FALSUM: forma proxima ibi incipit */
    /* puncta fluminis, w crescens */
    s32 puncta;
    f32 via[CATARACTAE_PUNCTA_MAXIMA];        /* w */
    f32 medium[CATARACTAE_PUNCTA_MAXIMA];     /* l */
    f32 dimidium[CATARACTAE_PUNCTA_MAXIMA];
    f32 aqua[CATARACTAE_PUNCTA_MAXIMA];       /* y superficiei */
    /* labra: w et y aquae super labrum; altae[gradus]: aqua infra */
    s32 gradus;
    f32 labra[CATARACTAE_GRADUS_MAXIMI];
    f32 altae[CATARACTAE_GRADUS_MAXIMI + I];
    /* solum vocantis: sectiones ab 'initium' passu uno, quaeque
     * CATARACTAE_LATERA altitudines */
             s32  sectiones;
    constans f32* solum;
} CataractaeFlumen;

constans Genitor*
genitor_cataracta_schisti (vacuum);

/* petra sola in flumine dato: ex petitione familia, fractura, folia,
 * commissurae, vestis et cella leguntur. NIHIL si argumenta prava aut
 * memoria deficit */
Statua*
genitor_cataracta_schisti_in_flumine (
      constans GenitorPetitio* petitio,
    constans CataractaeFlumen* flumen,
                      Piscina* piscina);


#endif /* GENITOR_CATARACTA_SCHISTI_H */
