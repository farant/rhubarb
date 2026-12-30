/* incola.h - INCOLAE: figurae oppidorum ex praescripto factae
 *
 * Praescriptum brevis est: corporis mensurae, colores, vestes. Vestes
 * corpori ADHAERENT (loca earum ex corporis lineamento computantur),
 * ergo cum statura et ambitu mutantur. Figurae eiusdem generis
 * articulos eosdem ordine eodem habent: motus unus omnibus convenit.
 *
 * Adhuc genus unum: meles, vestibus variis.
 *
 * USUS:
 *   incola_ordinarius(&p);
 *   p.ambitus = 1.1f;
 *   statua = incola_struere(&p, piscina);
 */
#ifndef INCOLA_H
#define INCOLA_H

/* <aedilis corpus="lib/incola.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"

nomen enumeratio {
    INCOLAE_RADIX = ZEPHYRUM,
    INCOLAE_CORPUS,
    INCOLAE_CAPUT,
    INCOLAE_PILLEUS,
    INCOLAE_OCULUS_SINISTER,
    INCOLAE_OCULUS_DEXTER,
    INCOLAE_AURIS_SINISTRA,
    INCOLAE_AURIS_DEXTRA,
    INCOLAE_BRACCHIUM_SINISTRUM,
    INCOLAE_ANTEBRACCHIUM_SINISTRUM,
    INCOLAE_BRACCHIUM_DEXTRUM,
    INCOLAE_ANTEBRACCHIUM_DEXTRUM,
    INCOLAE_CRUS_SINISTRUM,
    INCOLAE_CRUS_DEXTRUM,
    INCOLAE_CAUDA,
    INCOLAE_ARTICULI
} IncolaeArticulus;

/* colores telarum et pilorum; quisque sRGB medius, umbrae inde fiunt */
nomen enumeratio {
    INCOLAE_PILUS_OBSCURUS = ZEPHYRUM,
    INCOLAE_PILUS_CLARUS,
    INCOLAE_CAMISIAE_CAMPUS,
    INCOLAE_CAMISIAE_VIRGAE,
    INCOLAE_PRAECINCTORII,
    INCOLAE_CORII,
    INCOLAE_PILLEI,
    INCOLAE_VITTAE,
    INCOLAE_FOCALIS,
    INCOLAE_OCREARUM,
    INCOLAE_BRACARUM,
    INCOLAE_COLOBII,
    INCOLAE_COLORES
} IncolaeColor;

#define INCOLAE_VESTIS_PILLEUS        I      /* mollis, coactilis */
#define INCOLAE_VESTIS_PRAECINCTORIUM II
#define INCOLAE_VESTIS_MARSUPIA       IV
#define INCOLAE_VESTIS_FOCALE         VIII
#define INCOLAE_VESTIS_STRAMINEUS     XVI    /* petasus latus */
#define INCOLAE_VESTIS_BRACAE         XXXII  /* cum pectorali */
#define INCOLAE_VESTIS_OCREAE         LXIV   /* gummeae */
#define INCOLAE_VESTIS_SUBUCULA       CXXVIII  /* tunica bracaeque */
#define INCOLAE_VESTIS_PILEOLUS       CCLVI    /* cum umbraculo */
#define INCOLAE_VESTIS_FEMORALIA      DXII     /* sine pectorali */
#define INCOLAE_VESTIS_COLOBIUM       MXXIV    /* sine manicis */

/* textura camisiae */
#define INCOLAE_CAMISIA_VIRGATA   ZEPHYRUM  /* tessellata */
#define INCOLAE_CAMISIA_SIMPLEX   I
#define INCOLAE_CAMISIA_LINEATA   II

/* mensurae: I = ordinaria */
nomen structura {
    f32 statura;
    f32 ambitus;
    f32 caput;
    f32 rostrum;
    f32 fascia;      /* linea clara frontis */
    i32 semen;       /* grani pilorum */
    i32 vestes;      /* INCOLAE_VESTIS_* */
    i32 camisia;     /* INCOLAE_CAMISIA_* */
     i8 colores[INCOLAE_COLORES][III];
} IncolaePraescriptum;

/* meles mercator */
vacuum
incola_ordinarius (
    IncolaePraescriptum* p);

/* idem corpus, vestes agricolae */
vacuum
incola_agricola (
    IncolaePraescriptum* p);

/* corpus nudum in subucula cana, capite nudo */
vacuum
incola_subuculatus (
    IncolaePraescriptum* p);

#define INCOLAE_OPPIDANI  X

/* decem meles varii, exempla praescripti. Redde: titulus artis, NIHIL
 * extra fines */
constans character*
incola_oppidanus (
    IncolaePraescriptum* p,
                    i32  index);

/* Statua finita, frons +z, pedes in y 0; nodi ordine
 * IncolaeArticulus. Redde: NIHIL si memoria deest */
Statua*
incola_struere (
    constans IncolaePraescriptum* p,
                         Piscina* piscina);

/* titulus articuli; NIHIL extra fines */
constans character*
incola_articuli_titulus (
    i32 articulus);

#endif /* INCOLA_H */
