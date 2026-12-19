/* ferramenta.h - quae bin/ferramenta AGIT: instrumenta parva scriptorum
 * domus in binario uno, verbo primo electa.
 *
 *   bin/ferramenta json legere <via>       (json_instrumentum.h)
 *   bin/ferramenta horologium nunc         (horologium_instrumentum.h)
 *   bin/ferramenta infigere < plagula      (infixum_instrumentum.h)
 *   bin/ferramenta sigillum plagula...     (sigillum_instrumentum.h)
 *   bin/ferramenta status -via plagula...  (status_instrumentum.h)
 *
 * CUR: scripta testae instrumenta externa vocabant (jq, perl, bc) quae
 * non in omni machina adsunt. Quodque per instrumentum domus supplere
 * licet, sed binarium, scriptum structurae et actionem aedificationis
 * pro quoque multiplicare non oportet.
 *
 * FERRAMENTUM NOVUM ADDERE: bibliotheca pura cum probatione sua,
 * deinde functio parva et linea una tabulae in lib/ferramenta.c.
 * Bibliothecae LEVES solae (hoc binarium mature et celeriter struitur:
 * nec silva nec sqlite nec fenestra graphica).
 *
 * tools/ferramenta.c solum mundum externum tractat: argumenta,
 * introitum ordinarium, horologium, exitum. Omnia hic probantur.
 *
 * Reditus (status processus): FERRAMENTA_BENE; FERRAMENTA_NON =
 * negatum aut defectus; FERRAMENTA_USUS = male vocatum. */
#ifndef FERRAMENTA_H
#define FERRAMENTA_H

/* <aedilis corpus="lib/ferramenta.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "sigillum_instrumentum.h"
#include "status_instrumentum.h"

#define FERRAMENTA_BENE  ZEPHYRUM
#define FERRAMENTA_NON   I
#define FERRAMENTA_USUS  II

/* introitum ordinarium TOTUM legit; FALSUM si nimis magnus est.
 * Vocatur solum a ferramento quod introitum poscit. */
nomen b32 (*FerramentaIntroitus)(chorda* introitus, Piscina* piscina);

nomen structura {
                        integer numerus;
                                 /* argumenta post nomen programmatis */
    constans character* constans* verba;
            FerramentaIntroitus introitum_legere;
                                 /* plagulas per partes legit */
                 SigillumFluxus fluxus;
                   StatusLector statum_legere;
                                 /* microsecundae ab aliquo initio */
                            s64 tempus_nunc;
} FerramentaVocatio;

nomen structura {
    chorda exitus;      /* ad exitum ordinarium, octetim */
    chorda nuntius;     /* ad exitum errorum, octetim */
} FerramentaResponsum;

s32
ferramenta_exsequi (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina);

#endif /* FERRAMENTA_H */
