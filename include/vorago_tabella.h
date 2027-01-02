/* vorago_tabella.h - TABELLAE VORAGINIS: electio campi, pausa, finis
 *
 * Bullae magnae in tabula CCCXX x CLXXX, quae digito, mure, clavibus
 * et moderamine aeque eliguntur: nihil supervolando fit, nihil bulla
 * dextra muris. Digitus bullam premit et in EADEM solvit; claves
 * cursorem movent. Pictura alibi: hic sola loca et electio. */

#ifndef VORAGO_TABELLA_H
#define VORAGO_TABELLA_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/vorago_tabella.c"/> */

#include "latina.h"

#define VORAGO_TABELLAE_LATITUDO  320
#define VORAGO_TABELLAE_ALTITUDO  180
#define VORAGO_BULLAE_MAXIMAE     IX
#define VORAGO_BULLAE_TEXTUS      XXXII

nomen enumeratio {
    VORAGO_IUSSUM_NULLUM = ZEPHYRUM,
    VORAGO_IUSSUM_CAMPUS,        /* bulla.campus incipiatur */
    VORAGO_IUSSUM_PERGE,
    VORAGO_IUSSUM_ITERUM,
    VORAGO_IUSSUM_PROXIMUS,
    VORAGO_IUSSUM_ELECTIO,       /* tabella camporum */
    VORAGO_IUSSUM_PAUSA,
    VORAGO_IUSSUM_UMBRA,         /* videatur aut non */
    VORAGO_IUSSUM_SONUS,         /* volumen proximum */
    VORAGO_IUSSUM_REDDE,         /* exemplar aperiatur */
    VORAGO_IUSSUM_NEGA
} VoragoIussum;

nomen structura {
             s32 x;
             s32 y;
             s32 latitudo;
             s32 altitudo;
    VoragoIussum iussum;
             i32 campus;
       character textus[VORAGO_BULLAE_TEXTUS];
       character nota[VORAGO_BULLAE_TEXTUS];    /* linea altera */
} VoragoBulla;

nomen structura {
    VoragoBulla bullae[VORAGO_BULLAE_MAXIMAE];
            i32 numerus;
            i32 columnae;
            i32 cursor;      /* numerus: nullus (claves non eligunt) */
            i32 pressa;      /* index + I sub digito; ZEPHYRUM: nulla */
} VoragoTabella;

/* "M:SS.D" ex gradibus ludi */
vacuum
vorago_tempus_scribere (
          i32  gradus,
    character* textus);

/* bulla una per campum; @optima: gradus, ZEPHYRUM si numquam
 * perfectus. Cursor in @campo */
vacuum
vorago_tabellam_electionis (
                    VoragoTabella* t,
    constans character* constans* tituli,
                    constans i32* optima,
                             i32  numerus,
                             i32  campus);

/* @sequens: estne campus proximus */
vacuum
vorago_tabellam_victoriae (
    VoragoTabella* t,
              b32  sequens);

vacuum
vorago_tabellam_pausae (
    VoragoTabella* t,
              b32  umbra,
              i32  volumen);

/* tempora laesa: exemplar aperiatur? */
vacuum
vorago_tabellam_reddendi (
    VoragoTabella* t);

/* dum luditur: bulla pausae sola, sine cursore */
vacuum
vorago_tabellam_ludi (
    VoragoTabella* t);

/* -1, 0, 1; in margine manet */
vacuum
vorago_tabellam_movere (
    VoragoTabella* t,
              s32  dextrorsum,
              s32  deorsum);

/* index bullae sub puncto; numerus si nulla */
i32
vorago_tabellae_sub (
    constans VoragoTabella* t,
                       s32  x,
                       s32  y);

vacuum
vorago_tabellam_premere (
    VoragoTabella* t,
              s32  x,
              s32  y);

/* bulla electa si digitus in ea solvitur quam pressit; aliter NIHIL */
constans VoragoBulla*
vorago_tabellam_solvere (
    VoragoTabella* t,
              s32  x,
              s32  y);

/* bulla sub cursore; NIHIL si cursor nullus */
constans VoragoBulla*
vorago_tabellae_electa (
    constans VoragoTabella* t);

#endif /* VORAGO_TABELLA_H */
