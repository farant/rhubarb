/* <aedilis corpus="lib/ambulator_silva.c"/> */
/* ambulator_silva.h - SPECIES ARBORUM ambulatoris: tabula ludi quam
 * terrenum et arboretum legunt (arboretum.h: quomodo species nova
 * addatur - linea una in fine tabulae)
 *
 * USUS:
 *   TerrenumRegio r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
 *   arboretum_initiare(&a, AMBULATOR_SPECIES, AMBULATOR_SPECIERUM);
 */

#ifndef AMBULATOR_SILVA_H
#define AMBULATOR_SILVA_H

#include "latina.h"
#include "arboretum.h"
#include "terrenum.h"

/* numeri specierum quas codex ambulatoris nominat: ordo tabulae.
 * Species nova hic nominari non debet */
enumeratio {
    AMBULATOR_ARBOR_PINUS = 0,    /* pinus strobus */
    AMBULATOR_ARBOR_BETULA,       /* betula alba */
    AMBULATOR_ARBOR_ACER,         /* acer saccharum */
    AMBULATOR_ARBOR_PICEA,        /* picea rubens */
    AMBULATOR_ARBOR_LUTEA         /* betula lutea */
};

externus constans ArboretumSpecies AMBULATOR_SPECIES[];
externus constans i32 AMBULATOR_SPECIERUM;

/* terrenum_regio cum speciebus ambulatoris */
TerrenumRegio
ambulator_regio (
    i32 semen,
    i32 plaga);

#endif /* AMBULATOR_SILVA_H */
