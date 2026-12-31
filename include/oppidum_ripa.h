/* oppidum_ripa.h - SCALAE AD RIPAM: a via carraria extra portam
 * inferiorem per rupem ad aquam
 *
 * Iter a consilio oppidi facto quaeritur (Dijkstra, numeri integri):
 * craticula unitatum II; cellae solum ALTISSIMUM sub latitudine tota,
 * iter ei aut summum IV unitates supra: terra numquam inciditur, quod
 * infra vacat muro fulcitur. Pretium: longitudo, fulcra, flexus. In
 * rupe ardua iter ergo secundum clivum serpit.
 *
 * Exitus TAENIA est ut ceterae scalae (OPPIDUM_SCALAE): eadem via
 * pictoribus et reti patet.
 */
#ifndef OPPIDUM_RIPA_H
#define OPPIDUM_RIPA_H

/* <aedilis corpus="lib/oppidum_ripa.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_substructio.h"
#include "piscina.h"
#include "statua_structor.h"

/* nulla aqua: altitudo tam infima */
#define OPPIDUM_RIPA_SICCA   (-1000000)

nomen structura {
              b32 adest;
    OppidumTaenia via;
              /* pes murorum sub margine a et b */
              s32 imum_a[OPPIDUM_TAENIAE_PUNCTA];
              s32 imum_b[OPPIDUM_TAENIAE_PUNCTA];
              s32 longitudo;       /* plana */
} OppidumRipa;

/*
 * oppidum_viam_ripae_ducere
 *
 * @aqua, @datum: superficies aquae in axibus et partibus oppidi, ut
 *         OppidumAltitudo; OPPIDUM_RIPA_SICCA ubi nulla est
 * @murus: iter eum vitat; NIHIL licet
 *
 * Redde: NIHIL si argumentum NIHIL aut memoria deficit. Aqua longinqua
 *        aut rupes sine itinere: adest FALSUM
 */
OppidumRipa*
oppidum_viam_ripae_ducere (
                        Piscina* piscina,
               constans Oppidum* o,
    constans OppidumSubstructio* murus,
                OppidumAltitudo  aqua,
                constans vacuum* datum);

/* gradus, muri sustinentes et plutei; unitates mundi, axes oppidi.
 * @ambulanda: superficies plana sine gradibus; plutei obstant */
vacuum
oppidum_ripam_pingere (
          StatuaStructor* s,
                     s32  materia_viae,
                     s32  materia_muri,
    constans OppidumRipa* r,
                     b32  ambulanda);

#endif /* OPPIDUM_RIPA_H */
