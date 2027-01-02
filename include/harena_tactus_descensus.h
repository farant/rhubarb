/* harena_tactus_descensus.h - quas bullas tactiles (harena_tactus.h)
 * descensus nunc poscat: locus, rapulum, casus, scala
 *
 * Harena ipsa et ambulator, qui idem hypogeum intra se agit
 * (ambulator_hypogeum.h), eandem regulam legunt. Pausa et tabellae
 * vocantis sunt.
 */
#ifndef HARENA_TACTUS_DESCENSUS_H
#define HARENA_TACTUS_DESCENSUS_H

/* <aedilis corpus="lib/harena_tactus_descensus.c"/> */

#include "latina.h"
#include "harena_descensus.h"
#include "harena_furtum.h"
#include "harena_tactus.h"
#include "pugna.h"

/* rapulum: bullae quod nunc faciunt dicunt */
HarenaTactusModus
harena_tactus_furti (
    constans HarenaFurtum* f,
           constans Pugna* p);

HarenaTactusModus
harena_tactus_descensus (
    constans HarenaDescensus* d,
              constans Pugna* p);

#endif /* HARENA_TACTUS_DESCENSUS_H */
