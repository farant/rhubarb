/* pannus_lusoris.h - persona ludi vestem laxam gerit (heros_pannus.h)
 *
 * Glutinum inter figuram iam locatam et pictricem: figura quae mutatur
 * vestem novam accipit, figura sine laciniis manet ut est. Sola
 * pictura: matrices datae non mutantur, ludus nihil sentit.
 *
 * USUS, quoque quadro, cum figura iam in posituram ultimam locata est
 * (unda, sella, elastra: omnia ante):
 *   (vacuum)pannus_lusoris_vestire(p, sp, tituli, nunc, &l, &velum)
 *       et velum quoque in indicem addendum si VERUM
 *   statuae priores mortuae: pannus_lusoris_exuere(p, sp);
 */
#ifndef PANNUS_LUSORIS_H
#define PANNUS_LUSORIS_H

/* <aedilis corpus="lib/pannus_lusoris.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

nomen structura PannusLusoris PannusLusoris;

/* NIHIL si memoria deficit; tum cetera nihil faciunt */
PannusLusoris*
pannus_lusoris_creare (
    Piscina* piscina);

/* piscinam panni destruit; ante piscinam vocantis */
vacuum
pannus_lusoris_destruere (
    PannusLusoris* p,
    StatuaPictrix* sp);

/* @tituli: nodorum figurae; NIHIL: ordo HeroisArticulus. @ms: tempus
 * ludi. @l: matrices eius per nostras substituuntur (laciniae rigidae
 * celatae), validas ad vocationem proximam. FALSUM: figura veste laxa
 * caret aut machina negat; @l tum intacta */
b32
pannus_lusoris_vestire (
       PannusLusoris* p,
       StatuaPictrix* sp,
    constans  chorda* tituli,
                 s64  ms,
        StatuaLocata* l,
        StatuaLocata* velum);

/* ante pannus_lusoris_vestire: figura solum non tangit, syrma pendet
 * (vide heros_pannus_sine_solo) */
vacuum
pannus_lusoris_suspendere (
    PannusLusoris* p,
              b32  suspensa);

/* statua figurae mortua est aut mutata, etsi locum eundem tenet */
vacuum
pannus_lusoris_exuere (
    PannusLusoris* p,
    StatuaPictrix* sp);

#endif /* PANNUS_LUSORIS_H */
