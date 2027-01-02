/* artes_tabella.h - TABELLA ARTIUM: arbor, series servatae, liber
 * concursuum in tabula pixelorum CCCXX x CLXXX
 *
 * Status parvus et pictura; claves vocans legit et in actus vertit
 * (ArtesActio), ergo clavibus et moderamine et in quolibet ludo idem
 * est. Una tabella lusorem unum curat.
 *
 * PAGINAE: arbores glandis, arcus, ictuum (nodus emitur aut redditur),
 * servatae (revocare, servare, titulum mutare), liber.
 *
 * USUS:
 *   artes_tabella_aperire(&t, lusor);
 *   mutata = artes_tabella_agere(&t, &artes, ARTES_ACTIO_ELIGERE);
 *   artes_tabella_pingere(&t, &artes, tabula, piscina);
 */
#ifndef ARTES_TABELLA_H
#define ARTES_TABELLA_H

/* <aedilis corpus="lib/artes_tabella.c"/> */

#include "latina.h"
#include "artes.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

/* gradus quibus bulla teneri debet ut artes omnes reddantur */
#define ARTES_REDDENDI_MORA  45

nomen enumeratio {
    ARTES_PAGINA_ARBOR = ZEPHYRUM,
    ARTES_PAGINA_ARCUS,
    ARTES_PAGINA_ICTUS,
    ARTES_PAGINA_SERVATAE,
    ARTES_PAGINA_LIBER,
    ARTES_PAGINAE
} ArtesPagina;

nomen enumeratio {
    ARTES_ACTIO_SURSUM = ZEPHYRUM,
    ARTES_ACTIO_DEORSUM,
    ARTES_ACTIO_SINISTRORSUM,
    ARTES_ACTIO_DEXTRORSUM,
    ARTES_ACTIO_ELIGERE,           /* emere, reddere; revocare */
    ARTES_ACTIO_ALTERA,            /* omnia reddere; servare */
    ARTES_ACTIO_PAGINA,            /* proxima */
    ARTES_ACTIO_PAGINA_PRIOR,
    ARTES_ACTIO_PAGINA_I           /* haec et sequentes: ipsa pagina */
} ArtesActio;

nomen structura {
            i32 lusor;
    ArtesPagina pagina;
            i32 nodus;             /* electus */
            i32 sedes;             /* servatarum electa */
    ArtesExitus exitus;            /* electionis ultimae */
            b32 recusat;           /* exitus dicendus est */
            b32 servavit;          /* item */
            i32 reddenda;          /* gradus ex ARTES_REDDENDI_MORA iam
                                    * tenti; vocans numerat */
                                   /* monita quae claves nominant aliter
                                    * dicere (sub digitis); NIHIL
                                    * licet */
    constans character* (*vertere)(constans character* textus);
} ArtesTabella;

vacuum
artes_tabella_aperire (
    ArtesTabella* t,
             i32  lusor);

/* arbor paginae patentis, numerus quem artes.h 'lusor' vocat;
 * ARTES_ARBORES: pagina arbor non est */
i32
artes_tabella_arbor (
    constans ArtesTabella* t);

/* VERUM si @artes mutatae sunt */
b32
artes_tabella_agere (
    ArtesTabella* t,
           Artes* artes,
      ArtesActio  actio);

/* digitus in pixelo tabulae: titulum paginae aut artem ELIGIT, nihil
 * emit. VERUM si quid ibi est */
b32
artes_tabella_tangere (
    ArtesTabella* t,
             s32  x,
             s32  y);

/* fundum non delet: vocans antea obscurat */
vacuum
artes_tabella_pingere (
    constans ArtesTabella* t,
           constans Artes* artes,
          TabulaPixelorum* tabula,
                  Piscina* piscina);

#endif /* ARTES_TABELLA_H */
