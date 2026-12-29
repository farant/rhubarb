/* ambulator_defectus.h - ACTA DEFECTUUM: quid ambulator pingere non
 * potuit, quando, ubi, quot
 *
 * Limes pleno (tabula statuarum, index pictionum ...)
 * quod ultra est tacite omittitur. Haec acta id in plagulam scribunt
 * quae post ludum manet, ut postea inquiri possit cur aliquid non
 * appareat.
 *
 * EVENTUS: quodque genus defectus eventum suum habet. Linea scribitur
 * cum incipit (INITIUM), cum omissa duplicantur (CRESCIT), quoque
 * minuto dum manet (MANET), et cum AMBULATOR_DEFECTUS_QUIES ms nihil
 * omissum est (FINIS). Eventus novus eiusdem generis intra
 * AMBULATOR_DEFECTUS_SILENTIUM ms ab initio scripto tacetur et
 * numeratur: linea proxima dicit quot taciti fuerint. Cursus unus
 * AMBULATOR_DEFECTUS_LINEAE lineas non excedit.
 *
 * SUMPTUS: sine defectu comparationes paucae per quadrum; plagula
 * solum aperitur cum linea scribitur.
 *
 * USUS:
 *   ambulator_defectus_initiare(&d, "x.acta");
 *   quoque quadro:
 *     ambulator_defectus_quadrum(&d, nunc);
 *     si (ambulator_defectum_videre(&d, AMBULATOR_DEFECTUS_STATUAE,
 *             petitae, maximum, omissae))
 *         ambulator_defectum_scribere(&d, AMBULATOR_DEFECTUS_STATUAE,
 *             "locus 1.0 2.0 3.0 | semen 7");
 */

#ifndef AMBULATOR_DEFECTUS_H
#define AMBULATOR_DEFECTUS_H

/* <aedilis corpus="lib/ambulator_defectus.c"/> */

#include "latina.h"

#define AMBULATOR_DEFECTUS_QUIES       2000     /* ms */
#define AMBULATOR_DEFECTUS_SILENTIUM   10000
#define AMBULATOR_DEFECTUS_MORA        60000
#define AMBULATOR_DEFECTUS_LINEAE      2000
/* plagula maior initio cursus in "<via>.prior" movetur */
#define AMBULATOR_DEFECTUS_OCTETI      (II * MXXIV * MXXIV)
#define AMBULATOR_DEFECTUS_VIA         M
#define AMBULATOR_DEFECTUS_ADDITUM     1500     /* octeti summi */

nomen enumeratio {
    AMBULATOR_DEFECTUS_PERSONA = ZEPHYRUM, /* persona non picta */
    AMBULATOR_DEFECTUS_STATUAE,       /* tabula statuarum pictricis */
    AMBULATOR_DEFECTUS_PICTIONES,     /* partes per quadrum */
    AMBULATOR_DEFECTUS_INDEX,         /* index scaenae plenus */
    AMBULATOR_DEFECTUS_ARBORES,       /* arbores per quadrum */
    AMBULATOR_DEFECTUS_SAXA,          /* saxa per quadrum */
    AMBULATOR_DEFECTUS_ARBORES_TESSERAE,  /* arbores tesserae unius */
    AMBULATOR_DEFECTUS_SAXA_TESSERAE,     /* saxa tesserae unius */
    AMBULATOR_DEFECTUS_LONGINQUA,     /* tesserae longinquae fractae */
    AMBULATOR_DEFECTUS_OPERA,         /* partes castellorum */
    AMBULATOR_DEFECTUS_VAPORES,
    AMBULATOR_DEFECTUS_SCAENA,        /* scaena tota recusata */
    AMBULATOR_DEFECTUS_MACHINA,       /* errores machinae graphicae */
    AMBULATOR_DEFECTUS_GENERA
} AmbulatorDefectusGenus;

nomen structura {
    b32 activus;
    b32 scriptus;       /* eventus praesens lineam INITIUM habet */
    s64 initium;        /* ms: eventus praesentis */
    s64 ultimum;        /* ms: quando novissime omissum */
    s64 initium_scriptum;  /* ms: lineae INITIUM ultimae; -1 nulla */
    s64 linea;          /* ms: lineae ultimae cuiuslibet */
    i32 petita;
    i32 maximum;
    i32 omissa;         /* nunc */
    i32 omissa_summa;   /* plurima eventus praesentis */
    i32 omissa_scripta; /* in linea ultima */
    i32 taciti;         /* eventus non scripti a linea ultima */
    i32 summa_prior;    /* ambulator_defectus_summam_videre */
    i32 modus;          /* linea debita */
} AmbulatorDefectusStatus;

nomen structura {
                  character via[AMBULATOR_DEFECTUS_VIA];
                        b32 valet;
                        s64 nunc;
                        i32 linearum;
                        i32 lineae_fractae;  /* scribi non potuerunt */
    AmbulatorDefectusStatus genera[AMBULATOR_DEFECTUS_GENERA];
} AmbulatorDefectus;

/* @via: NIHIL aut vacua: nihil scribitur. Directorium iam adsit.
 * Redde: VERUM si acta scribentur */
b32
ambulator_defectus_initiare (
     AmbulatorDefectus* d,
    constans character* via);

/* initio quadri: @nunc ms ab initio cursus */
vacuum
ambulator_defectus_quadrum (
    AmbulatorDefectus* d,
                  s64  nunc);

/*
 * ambulator_defectum_videre - status generis hoc quadro
 *
 * QUOQUE quadro vocanda, etiam cum @omissa ZEPHYRUM est (sic finis
 * videtur).
 *
 * Redde: VERUM si linea debetur: vocans locum et cetera colligat et
 * ambulator_defectum_scribere vocet
 */
b32
ambulator_defectum_videre (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
                       i32  petita,
                       i32  maximum,
                       i32  omissa);

/* idem, ubi numerus AB INITIO CURSUS crescit (saxa_omissa,
 * pictrix_errores): omissa hoc quadro est quod summae accessit.
 * Petita = maximum + accessio */
b32
ambulator_defectus_summam_videre (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
                       i32  maximum,
                       i32  summa);

/* lineam debitam scribere. @additum: locus, semen, persona ...
 * (NIHIL licet; lineae in eo in spatia vertuntur). FALSUM si nulla
 * debetur aut scribi non potest */
b32
ambulator_defectum_scribere (
         AmbulatorDefectus* d,
    AmbulatorDefectusGenus  genus,
        constans character* additum);

/* linea libera cum die et hora: initium cursus, persona mutata */
b32
ambulator_defectus_notare (
     AmbulatorDefectus* d,
    constans character* verbum,
    constans character* additum);

constans character*
ambulator_defectus_titulus (
    AmbulatorDefectusGenus genus);

#endif /* AMBULATOR_DEFECTUS_H */
