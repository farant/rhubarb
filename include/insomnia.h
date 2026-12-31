/* insomnia.h - INSOMNIA: systema rogatur ne programma sopiat dum ludus
 * agitur. macOS programma fenestrae occultae aut tectae post secundas
 * paucas tardat (App Nap: horologia coniuncta); insomnia hoc vetat
 * (lib/insomnia_macos.m). Ceteri: nihil agit (lib/insomnia_posix.c) -
 * variantes aedilis (macos posix).
 *
 * USUS: dum luditur insomnia_ponere("ludus", VERUM); in quiete et in
 * fine insomnia_ponere(NIHIL, FALSUM). Saepe vocari licet: status idem
 * nihil mutat. Vigilia una est per programma */

#ifndef INSOMNIA_H
#define INSOMNIA_H

#include "latina.h"

/* @causa: quid systema monstret (ASCII); Redde: insomnia nunc tenetur */
b32
insomnia_ponere (
    constans character* causa,
                   b32  tenenda);

#endif /* INSOMNIA_H */
