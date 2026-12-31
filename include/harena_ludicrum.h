/* harena_ludicrum.h - LUDICRUM: castellum e tignis ligneis in mensa,
 * quo bestiae duae bellum ludunt
 *
 * Foramen in ATRIO castelli incipit, ubi figurae in basibus stant:
 * locus verus videtur. Atrio vacuo murus totus patet, tum mensa et qui
 * ludunt.
 *
 * TIGNA soluta sunt, non murus: alia in aliis iacent (corpora.h) et
 * cadunt cum foramen eis solum subtrahit. Turres et muri inter se non
 * tangunt, ne una ruina omnia excitet.
 *
 * Unitates mensae (harena_vorago_campus.h), medio mensae in origine.
 * Geometria sola.
 */
#ifndef HARENA_LUDICRUM_H
#define HARENA_LUDICRUM_H

/* <aedilis corpus="lib/harena_ludicrum.c"/> */

#include "latina.h"
#include "harena_vorago_campus.h"

/* atrium: intra muros, ante arcem */
#define HARENA_ATRII_LONGA      4.4f       /* dimidium, x */
#define HARENA_ATRII_POSTICUM   (-0.75f)   /* z */
#define HARENA_ATRII_ANTICUM    2.82f

/* ubi foramen nascitur */
#define HARENA_ATRII_FORAMEN_Z  1.1f

/* figurae personarum diversae */
#define HARENA_HEROES           V

/* redde: quot */
i32
harena_ludicrum_instruere (
    HarenaRes* res,
          i64  semen);

b32
harena_ludicri_in_atrio (
    f32 x,
    f32 z);

/* pars castelli? */
b32
harena_ludicri_tignum (
    HarenaResGenus genus);

/* pars voluminis quae foramen alit */
f32
harena_ludicri_alimentum (
    HarenaResGenus genus);

#endif /* HARENA_LUDICRUM_H */
