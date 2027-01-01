/* circuli_undae_constitutio.c - vide circuli_undae_constitutio.h */

#include "circuli_undae_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

hic_manens constans ConstitutioMos MORES[] = {
    { "circuli.activi", CONSTITUTIO_VERITAS,
      offsetof(CirculiUndaeMores, activi),
      NIHIL, NIHIL, NIHIL,
      "Surfing rings: show rings to ride through while earth surfing" },
    { "circuli.catenae", CONSTITUTIO_VERITAS,
      offsetof(CirculiUndaeMores, catenae),
      NIHIL, NIHIL, NIHIL,
      "Surfing rings: combos with a timer and a multiplier; off = a "
      "plain score for the whole ride" },
    { "circuli.spatium", CONSTITUTIO_FRACTUS,
      offsetof(CirculiUndaeMores, spatium),
      "12", "40", "1",
      "Surfing rings: distance from one ring to the next; further apart "
      "is easier" },
    { "circuli.tempus", CONSTITUTIO_FRACTUS,
      offsetof(CirculiUndaeMores, tempus),
      "1", "15", "0.25",
      "Surfing rings: seconds to reach the next ring when a combo "
      "starts" },
    { "circuli.tempus_minimum", CONSTITUTIO_FRACTUS,
      offsetof(CirculiUndaeMores, tempus_minimum),
      "0.5", "15", "0.1",
      "Surfing rings: the shortest that time gets in a long combo" },
    { "circuli.tempus_decrementum", CONSTITUTIO_FRACTUS,
      offsetof(CirculiUndaeMores, tempus_decrementum),
      "0", "1", "0.01",
      "Surfing rings: seconds each ring of a combo takes off that "
      "time" }
};

b32
circuli_undae_constitutio_instituere (
          Constitutio* tabula,
    CirculiUndaeMores* mores,
     ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "circuli", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
