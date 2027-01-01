/* harena_reditus.h - REDITUS: cursus hypogei ab initio soli sui iterum
 *
 * Telephonum ludum quandocumque finire potest. Cum solum novum incipit,
 * status capitur: semen, solum et quale sit, vita, amuleta, peculium,
 * ordo solorum. Ex eo solum IDEM iterum incipit. Quae in solo ipso facta
 * sint non servantur: nemo solum idem bis metit. Lusor primus solus
 * servatur; secundus moderamine suo redit.
 *
 * USUS:
 *   LOCUS_NOVUS: harena_reditus_capere(&r, &d, &pugna, persona);
 *                harena_reditus_scribere(&r, textus);
 *   initio:      si (harena_reditus_legere(&r, textus))
 *                    harena_reditus_agere(&r, &d, &pugna, &mores);
 */
#ifndef HARENA_REDITUS_H
#define HARENA_REDITUS_H

/* <aedilis corpus="lib/harena_reditus.c"/> */

#include "latina.h"
#include "harena_descensus.h"
#include "harena_ordo.h"
#include "peculium.h"
#include "pugna.h"

#define HARENA_REDITUS_TEXTUS  M      /* octeti, fine incluso */

nomen structura {
                     i32 semen;
                     i32 persona;
                     s32 profunditas;
    HarenaDescensusLocus locus;
                     s32 vita;        /* ante refectionem scalae */
                     s32 vita_addita;
                     s32 amuleta;
       HarenaOrdoSolorum ordo;        /* hoc solo iam notato */
                Peculium peculium;
} HarenaReditus;

/* statim cum solum incepit, ante gradum primum */
vacuum
harena_reditus_capere (
             HarenaReditus* r,
    constans HarenaDescensus* d,
              constans Pugna* pugna,
                         i32  persona);

/* @d iam creatus est. FALSUM: solum strui non potest */
b32
harena_reditus_agere (
         constans HarenaReditus* r,
                HarenaDescensus* d,
                          Pugna* pugna,
  constans HarenaDescensusMores* mores);

vacuum
harena_reditus_scribere (
    constans HarenaReditus* r,
                 character* textus);

/* FALSUM: textus alienus, truncatus aut mutatus; @r tunc nihil valet */
b32
harena_reditus_legere (
         HarenaReditus* r,
    constans character* textus);

#endif /* HARENA_REDITUS_H */
