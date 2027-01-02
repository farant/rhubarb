/* manus_lusoris.h - persona ludi manum ad rem in mundo tendit
 *
 * Manus ad ansam ianuae (aut rem quamlibet) leniter it et leniter
 * redit; cubitus sequitur, ossa longitudinem suam servant (artus.h).
 * Quod longius est quam bracchium: manus in via ad id est. Sola
 * pictura: matrices exscribuntur, ludus nihil sentit.
 *
 * USUS, quoque quadro, post pedes, ante pannum:
 *   (vacuum)manus_lusoris_aptare(m, tituli, nunc, 0, &ansa, &l);
 *                                    (meta NIHIL: nihil petitur)
 *   statua figurae mutata: manus_lusoris_exuere(m);
 */
#ifndef MANUS_LUSORIS_H
#define MANUS_LUSORIS_H

/* <aedilis corpus="lib/manus_lusoris.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen structura ManusLusoris ManusLusoris;

/* NIHIL si memoria deficit; tum cetera nihil faciunt */
ManusLusoris*
manus_lusoris_creare (
    Piscina* piscina);

vacuum
manus_lusoris_destruere (
    ManusLusoris* m);

/* @latus: 0 sinistra, I dextra; dum manus foris est latus prius manet.
 * @meta: in mundo, quod palma tangat; NIHIL: nihil. Cetera ut in
 * vultus_lusoris.h. FALSUM: manus quiescit, @l intacta */
b32
manus_lusoris_aptare (
                   ManusLusoris* m,
                         chorda* tituli,
                            s64  ms,
                            i32  latus,
    constans StereometriaVector* meta,
                   StatuaLocata* l);

/* statua figurae mortua est aut mutata, etsi locum eundem tenet */
vacuum
manus_lusoris_exuere (
    ManusLusoris* m);

#endif /* MANUS_LUSORIS_H */
