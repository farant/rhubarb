/* sermones.h - THESAURUS SENTENTIARUM: quid quis quando dicat, ne eadem
 * mox iterum audiantur
 *
 * Tabula sententiarum vocantis est (Sermo[]); hic solum eligitur. Quis,
 * causa, res: numeri vocantis, hic nihil significant. Memoria inter
 * partidas et sola servatur: sententia audita per SERMONES_RECENTES
 * alias tacet; numquam auditae praeferuntur, propriae (@quando, @res)
 * communibus, rarae raro veniunt.
 *
 * USUS:
 *   memset(&petitum, 0, magnitudo(petitum)); petitum.quis = ...
 *   k = sermones_eligere(tabula, numerus, &memoria, &petitum, &sors);
 *   si (k != SERMONES_NULLUS) { sermones_audire(&memoria, k); ... }
 */
#ifndef SERMONES_H
#define SERMONES_H

/* <aedilis corpus="lib/sermones.c"/> */

#include "latina.h"
#include "sors.h"

#define SERMONES_MAXIMI     1024u
#define SERMONES_NULLUS     SERMONES_MAXIMI
#define SERMONES_RECENTES   120u
#define SERMONES_PARTES     III
#define SERMONES_RES_NULLA  0xFFFFu
/* in @quando: raro auditur */
#define SERMONES_RARUM      0x80000000u

nomen structura {
                    i32 quis;       /* signa: qui dicere possint */
                    i32 respondet;  /* signa; ZEPHYRUM: nemo */
                    i32 causa;
                    i32 quando;     /* signa quae omnia adesse debent */
                    i32 res;        /* aut SERMONES_RES_NULLA */
     constans character* partes[SERMONES_PARTES]; /* alternis; NIHIL */
} Sermo;

/* nullata incipit */
nomen structura {
    i32 numerus;                    /* omnium auditarum */
    i32 audita[SERMONES_MAXIMI];    /* quota; ZEPHYRUM: numquam */
} SermonesMemoria;

nomen structura {
    i32 quis;                       /* signum loquentis */
    i32 socii;                      /* signa eorum qui respondeant */
    i32 causa;
    i32 adsunt;                     /* signa quae nunc valent */
    i32 res;                        /* aut SERMONES_RES_NULLA */
} SermonesPetitum;

/* index in @tabula, aut SERMONES_NULLUS: nihil novi dicendum est */
i32
sermones_eligere (
              constans Sermo* tabula,
                         i32  numerus,
    constans SermonesMemoria* memoria,
    constans SermonesPetitum* petitum,
                        Sors* sors);

/* vere dicta est */
vacuum
sermones_audire (
    SermonesMemoria* memoria,
                i32  index);

#endif /* SERMONES_H */
