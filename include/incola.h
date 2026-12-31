/* incola.h - INCOLAE: figurae oppidorum ex praescripto factae
 *
 * Praescriptum brevis est: corporis mensurae, colores, vestes. Vestes
 * corpori ADHAERENT (loca earum ex corporis lineamento computantur),
 * ergo cum statura et ambitu mutantur. Figurae eiusdem generis
 * articulos eosdem ordine eodem habent: motus unus omnibus convenit.
 *
 * Genera duo: meles, corvus.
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
    INCOLAE_MANUS_SINISTRA,    /* res gestae hic pendent */
    INCOLAE_MANUS_DEXTRA,
    INCOLAE_STOLA_ANTERIOR,    /* dimidiae stolae: cum cruribus movendae */
    INCOLAE_STOLA_POSTERIOR,
    INCOLAE_MANDIBULA,
    INCOLAE_SACCUS,            /* pera ad latus; bucina a tergo;
                                * taenia mensoria a collo */
    INCOLAE_PES_SINISTER,      /* cardo in talo */
    INCOLAE_PES_DEXTER,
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
    INCOLAE_STOLAE,
    INCOLAE_SAGI_CAMPUS,
    INCOLAE_SAGI_VIRGAE,
    INCOLAE_LINTEI,
    INCOLAE_LACERNAE,
    INCOLAE_TRITURAE,          /* lacerna ubi trita est */
    INCOLAE_PERSPICILLORUM,
    INCOLAE_AMICULI,
    INCOLAE_OCULORUM,          /* corvi */
    INCOLAE_AERIS,             /* bucinae */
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
#define INCOLAE_VESTIS_STOLA          2048u    /* ad talos */
#define INCOLAE_VESTIS_SAGUM          4096u    /* apertum, supra alias */
#define INCOLAE_VESTIS_LINTEUM        8192u    /* alte cinctum */
#define INCOLAE_VESTIS_MITRA          16384u   /* rugata, auribus foris */
#define INCOLAE_VESTIS_CALCEI         32768u   /* ligulis stricti */
#define INCOLAE_VESTIS_SUDARIUM       65536u   /* circum collum */
#define INCOLAE_VESTIS_LACERNA        131072u  /* longa, aperta */
#define INCOLAE_VESTIS_PERA           262144u  /* loro transverso */
#define INCOLAE_VESTIS_BRACAE_AMPLAE  524288u  /* infra collectae */
#define INCOLAE_VESTIS_FASCIOLAE      1048576u /* manicas tenent */
#define INCOLAE_VESTIS_RETINACULA     2097152u /* in tergo decussata */
#define INCOLAE_VESTIS_PERSPICILLA    4194304u /* vitro claro */
#define INCOLAE_VESTIS_UMBRACULUM     8388608u /* vertice nudo */
#define INCOLAE_VESTIS_AMPLA          16777216u  /* stola plicata */
#define INCOLAE_VESTIS_FIBULA         33554432u  /* sub collo */
#define INCOLAE_VESTIS_AMICULUM       67108864u  /* super bracchia */
#define INCOLAE_VESTIS_CALAUTICA      134217728u /* cum velo */
#define INCOLAE_VESTIS_CUCUPHA        268435456u /* lanea, laxa */
#define INCOLAE_VESTIS_BRACAE_BREVES  536870912u /* ad genua, sartae */
#define INCOLAE_VESTIS_SACCUS         1073741824u /* mollis, diaria */
#define INCOLAE_VESTIS_LAXA           2147483648u /* sagum nimis amplum */

/* ORNATUS: vestium numerus alter (primus XXXII plenus est) */
#define INCOLAE_ORNATUS_PETASUS    I        /* durus, rotundus */
#define INCOLAE_ORNATUS_PAENULA    II       /* clausa, ad talos, retro
                                             * fissa */
#define INCOLAE_ORNATUS_CUCULLIO   IV       /* super umeros */
#define INCOLAE_ORNATUS_INVOLUCRUM VIII     /* collum alte involutum */
#define INCOLAE_ORNATUS_CINGULUM   XVI      /* cum marsupiis */
#define INCOLAE_ORNATUS_FLAGELLUM  XXXII    /* in cingulo convolutum */
#define INCOLAE_ORNATUS_BUCINA     LXIV
#define INCOLAE_ORNATUS_SINUS      CXXVIII  /* manus in sinibus */
#define INCOLAE_ORNATUS_TUNICULA   256u     /* sagum brevissimum, eadem
                                             * tela qua stola */
#define INCOLAE_ORNATUS_MITELLA    512u     /* nodo a tergo, floribus */
#define INCOLAE_ORNATUS_ZONA       1024u    /* loco baltei, pendens */
#define INCOLAE_ORNATUS_MENSORIA   2048u    /* taenia circa collum */
#define INCOLAE_ORNATUS_MONILE     4096u    /* bacae et bulla */

/* a summo bucinae ad pugnum */
#define INCOLAE_BUCINAE_PREHENSIO  0.16f

/* genus corporis: articuli iidem, partes aliae */
#define INCOLAE_GENUS_MELES   ZEPHYRUM
#define INCOLAE_GENUS_CORVUS  I

/* res in manu */
#define INCOLAE_RES_NULLA     ZEPHYRUM
#define INCOLAE_RES_CORBIS    I
#define INCOLAE_RES_CAROTAE   II
#define INCOLAE_RES_UMBELLA   III    /* clausa, ad terram */
#define INCOLAE_RES_DIARIUM   IV     /* plicatum, ostentandum */

/* textura camisiae */
#define INCOLAE_CAMISIA_VIRGATA   ZEPHYRUM  /* tessellata */
#define INCOLAE_CAMISIA_SIMPLEX   I
#define INCOLAE_CAMISIA_LINEATA   II
#define INCOLAE_CAMISIA_FASCIATA  III       /* lanea, ad coxam */
#define INCOLAE_CAMISIA_NULLA     IV
#define INCOLAE_CAMISIA_STRIATA   V         /* manicis simplicibus,
                                            * ad manum longis */

/* mensurae: I = ordinaria */
nomen structura {
    i32 genus;       /* INCOLAE_GENUS_* */
    f32 statura;
    f32 ambitus;
    f32 caput;
    f32 rostrum;
    f32 fascia;      /* linea clara frontis */
    f32 facies;      /* latitudo capitis et rostri */
    f32 aures;
    f32 nutus;       /* gradus: caput deorsum */
    f32 cauda;       /* corvi: longitudo ventilabri */
    i32 laeva;       /* INCOLAE_RES_* */
    i32 dextra;
    i32 semen;       /* grani pilorum */
    i32 vestes;      /* INCOLAE_VESTIS_* */
    i32 ornatus;     /* INCOLAE_ORNATUS_* */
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

/* femina cum corbe et carotis */
vacuum
incola_olitrix (
    IncolaePraescriptum* p);

/* corvus: sine vestibus, aut lacerna et pera vestitus */
vacuum
incola_corvus (
    IncolaePraescriptum* p,
                    b32  vestitus);

/* corvus scriba: umbraculum, perspicilla, retinacula, bracae amplae */
vacuum
incola_scriba (
    IncolaePraescriptum* p);

/* corvus puer diaria vendens: cucupha, sagum laxum, bracae breves */
vacuum
incola_diarius (
    IncolaePraescriptum* p);

/* corvus raedarius: petasus, paenula cum cucullione, flagellum, bucina */
vacuum
incola_raedarius (
    IncolaePraescriptum* p);

/* corvus vidua: calautica cum velo, amiculum, stola ampla, umbella */
vacuum
incola_vidua (
    IncolaePraescriptum* p);

/* corvus sarcinatrix: mitella, tunicula, zona, taenia mensoria */
vacuum
incola_sarcinatrix (
    IncolaePraescriptum* p);

/* meles pistor: cucupha et linteum cana, manicae collectae */
vacuum
incola_pistor (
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

/* mensurae ad motum computandum, in unitatibus Statuae */
nomen structura {
    f32 scala;     /* unitas corporis ordinarii in Statua */
    f32 crus;      /* a coxa ad talum */
    /* in unitatibus corporis, a pedibus, statura quieta */
    StereometriaVector os;             /* summum rostri */
    StereometriaVector bucinae_origo;  /* a tergo */
    StereometriaVector bucinae_axis;
} IncolaeMensurae;

vacuum
incola_mensurae (
    constans IncolaePraescriptum* p,
                 IncolaeMensurae* m);

/* titulus articuli; NIHIL extra fines */
constans character*
incola_articuli_titulus (
    i32 articulus);

#endif /* INCOLA_H */
