/* constitutio_tabella.h - TABELLA numerorum: valores tabulae communis
 * in ipso ludo eligere et mutare
 *
 * Omnes valores numerici et veritates modulorum datorum in serie una
 * stant; vocans electionem movet, valorem per gradum declaratum mutat,
 * ordinarium restituit. Mutatio per stratum MANUS fit, ergo fines
 * iudicantur, acta eam ferunt, structurae ligatae proximo
 * constitutio_ligata_scribere accipiunt.
 *
 * USUS:
 *   constitutio_tabella_initiare(&t, tabula, "pugna", piscina);
 *   clavis deorsum: constitutio_tabella_movere(&t, I);
 *   clavis dextra:  constitutio_tabella_mutare(&t, I, tempus, piscina);
 *   constitutio_tabella_pingere(&t, pixela, VIII, XX, piscina);
 */
#ifndef CONSTITUTIO_TABELLA_H
#define CONSTITUTIO_TABELLA_H

/* <aedilis corpus="lib/constitutio_tabella.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

#define CONSTITUTIO_TABELLA_MAXIMA  CCLVI

/* INSCRIPTIO valoris pro lusore: verba Anglica pro nomine et (veritas)
 * pro valoribus. NIHIL: ut in tabula communi */
nomen structura {
    constans character* titulus;       /* "pictura.tuber" */
    constans character* inscriptio;    /* "Picture" */
    constans character* negatum;       /* "full" */
    constans character* affirmatum;    /* "potato" */
} ConstitutioTabellaInscriptio;

/* prima: linea summa visa. mutata: "pugna.vita = 6" mutationis ultimae */
nomen structura {
                             Constitutio* tabula;
    constans ConstitutioTabellaInscriptio* inscriptiones;
                                      i32  inscriptionum;
                                      i32  ansae[CONSTITUTIO_TABELLA_MAXIMA];
                                      i32  numerus;
                                      i32  electa;
                                      i32  prima;
                                character  mutata[C];
} ConstitutioTabella;

/* valores modulorum @possessores (tituli spatiis divisi), ordine
 * declarationis. FALSUM si nulli */
b32
constitutio_tabella_initiare (
     ConstitutioTabella* t,
            Constitutio* tabula,
     constans character* possessores);

/* verba lusoris quibus valores nominati pinguntur; series vivat
 * quamdiu tabella. Nomina et acta tabulae communis non mutantur */
vacuum
constitutio_tabella_inscribere (
                       ConstitutioTabella* t,
    constans ConstitutioTabellaInscriptio* inscriptiones,
                                      i32  numerus);

/* electionem per @gradus movere; in finibus sistit */
vacuum
constitutio_tabella_movere (
    ConstitutioTabella* t,
                   s32  gradus);

/* ad valorem primum partis sequentis (aut prioris) saltare: partes per
 * nomen usque ad punctum alterum dividuntur ("pugna.limax") */
vacuum
constitutio_tabella_saltare (
    ConstitutioTabella* t,
                   s32  directio);

/* valorem electum per @gradus gradus declaratos mutare (veritas
 * vertitur), finibus coactum. FALSUM: in fine est aut recusatur */
b32
constitutio_tabella_mutare (
    ConstitutioTabella* t,
                   s32  gradus,
                   s64  tempus,
               Piscina* piscina);

/* editionem electi tollere */
b32
constitutio_tabella_ordinare (
    ConstitutioTabella* t,
                   s64  tempus,
               Piscina* piscina);

/* lineas @linearum circa electam, et descriptionem eius, pingere;
 * descriptio longa inter verba in lineas dividitur */
vacuum
constitutio_tabella_pingere (
    ConstitutioTabella* t,
       TabulaPixelorum* pixela,
                   i32  y,
                   i32  linearum,
               Piscina* piscina);

#endif /* CONSTITUTIO_TABELLA_H */
