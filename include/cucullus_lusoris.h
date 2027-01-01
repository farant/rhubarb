/* cucullus_lusoris.h - persona ludi cucullum tollit et deicit: pictura
 * ornatus (ornatus_lusoris.h), qui voluntatem tenet et servat
 *
 * Habet qui figuram cum cucullo utroque gerit (heros_cucullum_habet).
 * Cum @sursum mutatur et persona stat, motus agitur (otium
 * "iussu_cucullum_tollit", "..._deicit") et medio tempore cucullus
 * alter pro altero fit. Ambulans, aut motu interrupto, statim mutat.
 * Sola pictura: matrices exscribuntur, ludus nihil sentit.
 *
 * USUS, quoque quadro, post otium, ante pedes:
 *   (vacuum)cucullus_lusoris_aptare(&c, otium, sursum, cum_motu, &l);
 */
#ifndef CUCULLUS_LUSORIS_H
#define CUCULLUS_LUSORIS_H

/* <aedilis corpus="lib/cucullus_lusoris.c"/> */

#include "latina.h"
#include "heros.h"
#include "otium_lusoris.h"
#include "statua_pictura.h"

/* vacuata valet: cucullus deiectus */
nomen structura {
                   b32 petitus;      /* quo tendit */
                   b32 pictus;       /* quod nunc pingitur: sursum */
                   s32 cyclus;       /* motus qui mutat; cum hi
                                      * differunt */
    StereometriaMatrix matrices[HEROIS_ARTICULI];
} CucullusLusoris;

/* @sursum: quod lusor elegit. @cum_motu: modo elegit, et corpus stat
 * neque quidquam agit; aliter (servatum lectum, ambulat) statim.
 * @l: matrices eius per nostras substituuntur, validas ad vocationem
 * proximam. FALSUM: @l intacta */
b32
cucullus_lusoris_aptare (
    CucullusLusoris* c,
       OtiumLusoris* otium,
                b32  sursum,
                b32  cum_motu,
       StatuaLocata* l);

#endif /* CUCULLUS_LUSORIS_H */
