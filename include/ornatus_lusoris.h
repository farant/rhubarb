/* ornatus_lusoris.h - persona ludi ornatum mutat: cucullum tollit et
 * deicit
 *
 * Habet qui figuram cum cucullo utroque gerit (heros_cucullum_habet).
 * Mutatio motus est (otium "iussu_cucullum_tollit", "..._deicit", medio
 * tempore cucullus alter pro altero): si persona stat. Ambulans aut
 * sine motu statim mutat. Sola pictura: matrices exscribuntur.
 *
 * USUS:
 *   ornatus_lusoris_ponere(&o, servatum);         (initio, sine motu)
 *   si (ornatus_lusoris_habet(statua)) ...        (iussum in rota)
 *   ornatus_lusoris_mutare(&o, otium, statua, vacat);
 *   quoque quadro, post otium, ante pedes:
 *     (vacuum)ornatus_lusoris_aptare(&o, otium, &l);
 *   servandum: o.sursum
 */
#ifndef ORNATUS_LUSORIS_H
#define ORNATUS_LUSORIS_H

/* <aedilis corpus="lib/ornatus_lusoris.c"/> */

#include "latina.h"
#include "heros.h"
#include "otium_lusoris.h"
#include "statua_pictura.h"

nomen structura {
                   b32 sursum;       /* quod lusor elegit */
                   b32 pictus;       /* quod nunc pingitur */
                   s32 cyclus;       /* motus qui mutat; cum hi
                                      * differunt */
    StereometriaMatrix matrices[HEROIS_ARTICULI];
} OrnatusLusoris;

b32
ornatus_lusoris_habet (
    constans Statua* statua);

/* statim, sine motu */
vacuum
ornatus_lusoris_ponere (
    OrnatusLusoris* o,
               b32  sursum);

/* @vacat: corpus stat neque quidquam agit. FALSUM: nihil mutatum;
 * figura ornatum non habet, aut mutatio prior adhuc agitur */
b32
ornatus_lusoris_mutare (
     OrnatusLusoris* o,
       OtiumLusoris* otium,
    constans Statua* statua,
                b32  vacat);

/* @l: matrices eius per nostras substituuntur, validas ad vocationem
 * proximam. FALSUM: @l intacta */
b32
ornatus_lusoris_aptare (
           OrnatusLusoris* o,
    constans OtiumLusoris* otium,
             StatuaLocata* l);

#endif /* ORNATUS_LUSORIS_H */
