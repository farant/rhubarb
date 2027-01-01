/* motus_charta.h - CHARTA INSPECTIONIS: motus figurae in pagina HTML
 * una, sine re externa
 *
 * Homo motum ab omni latere simul videt, lente aut gradatim; ossa,
 * tactus pedum, medium ponderis, vitia iudicis in linea temporis.
 * Pagina ipsa exemplar est (tools/motus_charta.html) in quo locus
 * datorum notatur; hic data sola fiunt.
 *
 * USUS:
 *   motus_chartam_incipere(&c, &sceletus, "fox", piscina);
 *   motus_chartae_addere(&c, &acta, vitia, numerus);   quoque motu
 *   octeti = motus_chartam_finire(&c, exemplar);
 */
#ifndef MOTUS_CHARTA_H
#define MOTUS_CHARTA_H

/* <aedilis corpus="lib/motus_charta.c"/> */

#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include "piscina.h"

/* ubi in exemplari data ponuntur */
#define MOTUS_CHARTAE_LOCUS  "/*DATA*/"

nomen structura {
              Piscina* piscina;
    constans Sceletus* sceletus;
    ChordaAedificator* a;
                  s32* index;     /* nodi in charta; -1: omissus */
                  i32  nodorum;   /* in charta */
                  i32  motuum;
                  b32  fracta;    /* memoria defuit */
} MotusCharta;

b32
motus_chartam_incipere (
            MotusCharta* c,
      constans Sceletus* sceletus,
     constans character* titulus,
                Piscina* piscina);

vacuum
motus_chartae_addere (
             MotusCharta* c,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum);

/* motus unus sine charta, ut JSON: pagina eum pro priore ponit */
chorda
motus_chartae_motus (
       constans Sceletus* sceletus,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum,
                 Piscina* piscina);

/* Vacua: memoria defuit aut exemplar locum datorum non habet */
chorda
motus_chartam_finire (
    MotusCharta* c,
         chorda  exemplar);

#endif /* MOTUS_CHARTA_H */
