/* vorago_soni.h - QUI SONI in voragine orti sint, et quales sint
 *
 * Bibliotheca PURA: instrumentum soni nescit, ludum legit tantum. Post
 * gradum quemque dicit quid sonet (genus, quanto lucro, unde); exempla
 * ipsa ex numeris fiunt (sonitus.h), nulla plagula legitur. Exitus:
 * vorago_sonus.h.
 *
 * FINES: idem genus non saepius quam mora sua (tabula in corpore), et
 * non plura quam VORAGO_SONI_GRADUS per gradum: acervus cadens non fit
 * strepitus.
 *
 * USUS:
 *   vorago_aurem_parare(&auris, &ludus);
 *   post gradum:
 *     n = vorago_soni_ludi(&auris, &ludus, iussa);
 */

#ifndef VORAGO_SONI_H
#define VORAGO_SONI_H

/* <aedilis corpus="lib/vorago_soni.c"/> */

#include "latina.h"
#include "piscina.h"
#include "vorago_caverna.h"
#include "vorago_ludus.h"

#define VORAGO_SONI_GRADUS  VI      /* summum per gradum */
#define VORAGO_SONI_VARIAE  VIII    /* formae unius generis */

/* quantum omnia sonent: 0 tacet .. III plene */
#define VORAGO_SONI_VOLUMINA    IV
#define VORAGO_SONI_ORDINARIUM  II

nomen enumeratio {
    VORAGO_SONUS_ORA = ZEPHYRUM,    /* res parva oram pulsat */
    VORAGO_SONUS_ORA_MAGNA,
    VORAGO_SONUS_ICTUS,             /* res rem aut solum pulsat */
    VORAGO_SONUS_CADIT,             /* infra solum labi incipit */
    VORAGO_SONUS_VORAT_PARVA,
    VORAGO_SONUS_VORAT_MEDIA,
    VORAGO_SONUS_VORAT_MAGNA,
    VORAGO_SONUS_VORAT_INGENS,
    VORAGO_SONUS_CRESCIT,           /* varia: nota scalae */
    VORAGO_SONUS_IACTUS,
    VORAGO_SONUS_VICTORIA,
    VORAGO_SONI
} VoragoSonusGenus;

nomen structura {
    VoragoSonusGenus genus;
                 i32 varia;
                 f32 lucrum;        /* 0 .. 1 */
                 f32 positio;       /* -1 sinistra .. 1 dextra */
} VoragoSonusIussum;

/* quae iam audita sint */
nomen structura {
    i32 morae[VORAGO_SONI];
    b32 cadunt[VORAGO_RES_MAXIMAE];
    i32 ordinis;
    f32 radius;                     /* cum nota ultima sonuit */
    i32 notae;
    i32 electa;                     /* varia proxima */
    b32 vicit;
} VoragoAuris;

/* ab initio campi */
vacuum
vorago_aurem_parare (
              VoragoAuris* auris,
     constans VoragoLudus* ludus);

/* Redde: quot iussa scripta sint */
i32
vorago_soni_ludi (
             VoragoAuris* auris,
    constans VoragoLudus* ludus,
       VoragoSonusIussum  iussa[VORAGO_SONI_GRADUS]);

/* idem in acervo: ictus soli */
i32
vorago_soni_cavernae (
               VoragoAuris* auris,
    constans VoragoCaverna* caverna,
         VoragoSonusIussum  iussa[VORAGO_SONI_GRADUS]);

/* lucrum voluminis, 0 .. 1 */
f32
vorago_soni_lucrum (
    i32 volumen);

/* formae quot genus habeat */
i32
vorago_soni_variae (
    VoragoSonusGenus genus);

constans character*
vorago_soni_titulus (
    VoragoSonusGenus genus);

/* exempla mono, SONUS_FREQUENTIA. NIHIL si memoria deficit */
constans f32*
vorago_soni_exempla (
    VoragoSonusGenus  genus,
                 i32  varia,
             Piscina* piscina,
                 i32* longitudo);

#endif /* VORAGO_SONI_H */
