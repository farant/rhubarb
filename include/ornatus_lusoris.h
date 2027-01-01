/* ornatus_lusoris.h - ORNATUS: mutatio una, sola specie, quam persona
 * habere potest (cucullus sublatus aut demissus)
 *
 * Persona quae ornatum habet lineam UNAM habet in ORNATUS
 * (ornatus_lusoris.c): verba rotae, icon, mora. Sine linea bulla nihil
 * agit et rota nihil ostendit. Quid videatur pictura personae decernit:
 * 'pars' legit, 0 figura ut facta est, 1 altera, inter eas leniter
 * currens dum mutatur. Ludus nihil sentit.
 *
 * USUS:
 *   ornatus_ponere(&o, ornatus_forma("arctic-fox"), servatum != 0);
 *   bulla: si (ornatus_mutare(&o)) servandum est o.alter;
 *   quoque quadro: ornatus_gradui(&o, ms);
 *   pictura: o.pars; gestus incipit dum ornatus_mutatur(&o)
 */
#ifndef ORNATUS_LUSORIS_H
#define ORNATUS_LUSORIS_H

/* <aedilis corpus="lib/ornatus_lusoris.c"/> */

#include "latina.h"

nomen structura {
    constans character* persona;     /* PersonaLudi.titulus */
    /* quid bulla FACIAT, ex figura ut facta est et ex altera; litterae
     * non plus VIII (rota_iussuum.h) */
    constans character* iussa[II];
    constans character* constans* icon;
                    s32 mora;        /* mutationis, ms */
} OrnatusForma;

nomen structura {
    constans OrnatusForma* forma;    /* NIHIL: persona nullum habet */
                      b32  alter;    /* quo tendit; hoc servatur */
                      f32  pars;     /* 0 .. 1 */
} OrnatusLusoris;

/* NIHIL: persona haec ornatum non habet */
constans OrnatusForma*
ornatus_forma (
    constans character* persona);

/* statim, sine mutatione visa: persona intrat. @alter manet etiam si
 * @forma NIHIL est, sed tum 'pars' 0 */
vacuum
ornatus_ponere (
           OrnatusLusoris* o,
    constans OrnatusForma* forma,
                      b32  alter);

/* FALSUM: nullus. Dum mutatur licet: unde est, redit */
b32
ornatus_mutare (
    OrnatusLusoris* o);

b32
ornatus_mutatur (
    constans OrnatusLusoris* o);

/* Redde: VERUM si pars mota est */
b32
ornatus_gradui (
    OrnatusLusoris* o,
               s64  ms);

/* verbum rotae; NIHIL: nullus */
constans character*
ornatus_iussum (
    constans OrnatusLusoris* o);

#endif /* ORNATUS_LUSORIS_H */
