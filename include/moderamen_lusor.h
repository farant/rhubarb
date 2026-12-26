/*
 * moderamen_lusor.h - moderamina OMNIA ut lusor unus
 *
 * Ludus lusoris unius nescit in qua sede moderamen sit: locus secundus
 * XInput saepe umbra est, conexa et semper tacens. Ergo omnes sedes
 * audiuntur et intentum longissimum valet.
 *
 * PURUM: notitiae ex anulo (moderamen_anulus_haurire), QUAEQUE, ne
 * ictus intra quadrum unum pereat. Zona mortua hic adhibetur.
 */

#ifndef MODERAMEN_LUSOR_H
#define MODERAMEN_LUSOR_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/moderamen_lusor.c"/> */

#include "latina.h"
#include "moderamen.h"
#include "moderamen_intentum.h"

/* memset ZEPHYRUM = nullum conexum */
nomen structura {
                i32 conexa;         /* moderamina conexa */
    ModeramenStatus status[MODERAMEN_SEDES_MAXIMAE];  /* interna */
} ModeramenLusor;

/* Notitiam crudam accipere. Redde: vexilla MODERAMEN_ACTIO_* quae
 * notitia premit; ZEPHYRUM in conexione (bulla iam tunc tenta ictus
 * non est) et in seiunctione */
i32
moderamen_lusor_accipere (
               ModeramenLusor* lusor,
    constans ModeramenNotitia* notitia);

/* Intentum longissimum sedium omnium */
ModeramenIntentum
moderamen_lusor_intentum (
    constans ModeramenLusor* lusor);

/* Baculus dexter: ut moderamen_lusor_intentum, moderamen cuius
 * baculus dexter fortissime inclinatur */
ModeramenIntentum
moderamen_lusor_intentum_dexter (
    constans ModeramenLusor* lusor);

/* VERUM si ulla sedes bullam (ModeramenBulla) nunc tenet; bulla
 * extra fines: FALSUM */
b32
moderamen_lusor_tenet (
    constans ModeramenLusor* lusor,
                        i32  bulla);

#endif /* MODERAMEN_LUSOR_H */
