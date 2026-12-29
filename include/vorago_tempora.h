/* vorago_tempora.h - TEMPORA OPTIMA voraginis per campum, in ludo
 * servato (ludus_servatus.h)
 *
 *   vorago.campus   optimum (gradus ludi), victoriae, sigillum campi
 *
 * Campus mutatus tempus vetus non tenet: aliud certamen est. Sine
 * plagula (aut si scribi non potest) tempora manent dum luditur. */

#ifndef VORAGO_TEMPORA_H
#define VORAGO_TEMPORA_H

/* <aedilis corpus="lib/vorago_tempora.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "ludus_servatus.h"
#include "piscina.h"

#define VORAGO_TEMPORA_MAXIMA  XVI

nomen structura {
    LudusServatus* s;           /* NIHIL: in memoria sola */
      Constitutio* tabula;
              i32  optima[VORAGO_TEMPORA_MAXIMA];   /* index campi
                                 * infixi; ZEPHYRUM: numquam */
              i32  victoriae[VORAGO_TEMPORA_MAXIMA];
} VoragoTempora;

/* modulus "vorago" et genus eius in tabulam recentem */
b32
vorago_tempora_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa);

/* structuram nullat et ex via implet. FALSUM: plagula non adhibetur
 * (vide notitiam), tempora in memoria sola */
b32
vorago_tempora_aperire (
           VoragoTempora* t,
      constans character* via,
             Constitutio* tabula,
                 Piscina* piscina,
    LudusServatusNotitia* notitia);

/* campus @k perfectus est. Redde: estne tempus novum optimum.
 * @servatum (NIHIL licet): FALSUM si plagula scribi non potuit */
b32
vorago_tempora_addere (
    VoragoTempora* t,
              i32  k,
              i32  gradus,
              s64  tempus,
              b32* servatum);

vacuum
vorago_tempora_claudere (
    VoragoTempora* t);

#endif /* VORAGO_TEMPORA_H */
