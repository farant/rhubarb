/* otium_lusoris.h - persona ludi diu stans aliquid suum agit
 *
 * Statua otia sua ipsa fert: cycli quorum titulus "otium_" incipit
 * (heros_mores.h). Post moram unum leniter incipit, semel currit, in
 * quietem redit; deinde mora altera, et numquam idem bis deinceps.
 * Titulus "otium_iussu_..." sponte numquam venit, iussu tantum.
 * Cum @vacat FALSUM fit, statim desinit: a positura quae tunc
 * pingebatur ad novam brevissime miscetur, nihil salit. Sola pictura:
 * matrices exscribuntur, ludus nihil sentit.
 *
 * USUS, quoque quadro, ante pedes:
 *   (vacuum)otium_lusoris_aptare(o, nunc, stat_et_nihil_agit, &l);
 *   statua figurae mutata: otium_lusoris_exuere(o);
 */
#ifndef OTIUM_LUSORIS_H
#define OTIUM_LUSORIS_H

/* <aedilis corpus="lib/otium_lusoris.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua_pictura.h"

/* secundae */
#define OTIUM_MORA_PRIMA     10.0f
#define OTIUM_MORA_MINIMA    10.0f
#define OTIUM_MORA_MAXIMA    15.0f
#define OTIUM_INCIPIENDI     0.45f
#define OTIUM_DESINENDI      0.22f

nomen structura OtiumLusoris OtiumLusoris;

/* NIHIL si memoria deficit; tum cetera nihil faciunt */
OtiumLusoris*
otium_lusoris_creare (
    Piscina* piscina);

vacuum
otium_lusoris_destruere (
    OtiumLusoris* o);

/* @ms: tempus ludi. @vacat: corpus stat neque quidquam agit.
 * @l: matrices eius per nostras substituuntur, validas ad vocationem
 * proximam. FALSUM: @l intacta */
b32
otium_lusoris_aptare (
    OtiumLusoris* o,
             s64  ms,
             b32  vacat,
    StatuaLocata* l);

/* otium nominatum ("prospicit") iussu statim incipit, etiam dum aliud
 * agitur; ut cetera desinit cum persona non iam vacat. FALSUM: figura
 * id non habet */
b32
otium_lusoris_iubere (
          OtiumLusoris* o,
    constans character* titulus);

/* cyclus qui nunc agitur; -1: nullus */
s32
otium_lusoris_cyclus (
    constans OtiumLusoris* o);

/* secundae a principio otii quod nunc agitur */
f32
otium_lusoris_tempus (
    constans OtiumLusoris* o);

/* statua figurae mortua est aut mutata, etsi locum eundem tenet */
vacuum
otium_lusoris_exuere (
    OtiumLusoris* o);

#endif /* OTIUM_LUSORIS_H */
