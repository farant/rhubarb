/* partes_ornatus.h - ornatus sine corpore, idem in omni themate:
 * crystalli lucentes, ossa vetera, filices, fungi, amphorae, nymphaeae
 *
 * Omnia medium in origine, radius sub I unitate: per ea ambulatur.
 */
#ifndef PARTES_ORNATUS_H
#define PARTES_ORNATUS_H

/* <aedilis corpus="lib/partes_ornatus.c"/> */

#include "latina.h"
#include "partes_faber.h"

/* @varietas: par caerulea, impar rosea */
vacuum
partes_crystallos (
    PartesFaber* f,
            i32  varietas);

/* costae e solo eminentes, calvaria, ossa sparsa */
vacuum
partes_ossa (
    PartesFaber* f);

/* folia arcuata, gemmae parvae lucentes */
vacuum
partes_filices (
    PartesFaber* f);

/* fungi non lucentes, in rimis lapidum */
vacuum
partes_fungos_pallidos (
    PartesFaber* f);

/* una stat, altera iacet */
vacuum
partes_amphoras (
    PartesFaber* f);

/* folia et flos in PARTES_AQUAE_LIBRA natantia; @varietas: par
 * albus, impar roseus */
vacuum
partes_nymphaeas (
    PartesFaber* f,
            i32  varietas);

#endif /* PARTES_ORNATUS_H */
