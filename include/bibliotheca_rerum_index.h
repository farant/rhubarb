/* bibliotheca_rerum_index.h - INDEX RERUM: quid in bibliotheca rerum
 * esse debeat, unde venerit, quo iure
 *
 * Index (bibliotheca_rerum.stml, canon bibliotheca_rerum.canon) in git
 * est; res ipsae numquam. Quaeque res: titulus, genus, collectio, via,
 * mensura, sigillum SHA-256, fons, auctor, licentia, redistributio,
 * derivatio. Quod nescitur "ignota" dicitur, numquam coniicitur.
 *
 * IUDICIUM directorium verum contra indicem ponit: res quae ABEST, quae
 * MUTATA est (mensura aut sigillum), plagula NON INSCRIPTA. Solum
 * collectiones in indice nominatae ambulantur: quod in radice extra eas
 * iacet non iudicatur. Nihil scribitur.
 *
 * USUS:
 *   index = index_rerum_legere(textus, piscina, &causa);
 *   vitia = index_rerum_iudicare(index, b.radix, piscina, &causa);
 *   xar_numerus(vitia) == ZEPHYRUM: omnia sana
 */
#ifndef BIBLIOTHECA_RERUM_INDEX_H
#define BIBLIOTHECA_RERUM_INDEX_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"

nomen structura {
    chorda titulus;
    chorda genus;          /* persona, res, locus, sonus, volumen */
    chorda collectio;
    chorda via;            /* intra collectionem, '/' divisa */
       s64 mensura;
    chorda sigillum;       /* SHA-256, hex minusculis */
    chorda fons;
    chorda auctor;
    chorda licentia;
    chorda redistributio;  /* licet, vetatur, ignota */
    chorda derivatio;
       b32 exemplar;       /* VERUM: res primaria, ex nulla alia hic
                            * inscripta refici potest */
} ResInscripta;

nomen structura {
    Xar* collectiones;     /* chorda */
    Xar* res;              /* ResInscripta */
} IndexRerum;

nomen enumeratio {
    RES_ABEST = 0,
    RES_MUTATA,
    RES_NON_INSCRIPTA
} ResVitiumGenus;

nomen structura {
    ResVitiumGenus genus;
            chorda via;     /* collectio/via */
            chorda causa;
} ResVitium;

/* NIHIL cum *causa si STML illegibile, attributum abest, sigillum aut
 * mensura prava, collectio ignota, via exiens ("..", absoluta), aut res
 * bis inscripta est */
IndexRerum*
index_rerum_legere (
      chorda  textus,
     Piscina* piscina,
      chorda* causa);

/* vitia (Xar de ResVitium; vacuum = omnia sana), ordine indicis, deinde
 * non inscripta. NIHIL cum *causa si radix directorium non est */
Xar*
index_rerum_iudicare (
    constans IndexRerum* index,
     constans character* radix,
                Piscina* piscina,
                 chorda* causa);

/* "ABEST", "MUTATA", "NON INSCRIPTA" */
constans character*
res_vitii_titulus (
    ResVitiumGenus genus);

#endif /* BIBLIOTHECA_RERUM_INDEX_H */
