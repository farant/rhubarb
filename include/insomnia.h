/* insomnia.h - INSOMNIA: systema rogatur ne programma sopiat dum ludus
 * agitur. macOS programma fenestrae occultae aut tectae post secundas
 * paucas tardat (App Nap: horologia coniuncta): mensurae occultae
 * falsae fiunt. Ceteri nihil agunt (lib/insomnia_posix.c) - variantes
 * aedilis (macos posix windows).
 *
 * Ludus proscaenium_vigilare vocat, non hoc: ibi regula est QUANDO.
 * Saepe vocari licet: gradus idem nihil mutat. Vigilia una est per
 * programma; cum processu cadit, etiam post ruinam */

#ifndef INSOMNIA_H
#define INSOMNIA_H

#include "latina.h"

enumeratio {
    INSOMNIA_NULLA = 0,
    INSOMNIA_LUDUS,          /* programma ne tardetur */
    INSOMNIA_SPECTACULUM     /* etiam schirmus accensus manet: moderamen
                              * a systemate pro usu non numeratur */
};

/* @causa: quid systema monstret (ASCII). Redde: insomnia tenetur */
b32
insomnia_ponere (
    constans character* causa,
                   i32  gradus);

#endif /* INSOMNIA_H */
