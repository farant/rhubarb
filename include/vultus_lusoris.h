/* vultus_lusoris.h - persona ludi eum aspicit qui loquitur
 *
 * Caput (oculi, pilleus, aures cum eo) ad metam leniter vertitur et
 * leniter redit; cervix fines suos tenet (artus.h). Quod a tergo est
 * non aspicitur: cum corpus avertitur, caput quoque redit. Sola
 * pictura: matrices exscribuntur, ludus nihil sentit.
 *
 * USUS, quoque quadro, post pedes, ante pannum:
 *   (vacuum)vultus_lusoris_aptare(v, tituli, nunc, &caput_loquentis,
 *       &l);                         (meta NIHIL: nemo loquitur)
 *   statua figurae mutata: vultus_lusoris_exuere(v);
 */
#ifndef VULTUS_LUSORIS_H
#define VULTUS_LUSORIS_H

/* <aedilis corpus="lib/vultus_lusoris.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen structura VultusLusoris VultusLusoris;

/* NIHIL si memoria deficit; tum cetera nihil faciunt */
VultusLusoris*
vultus_lusoris_creare (
    Piscina* piscina);

vacuum
vultus_lusoris_destruere (
    VultusLusoris* v);

/* @meta: in mundo, oculi loquentis; NIHIL: nemo, aut corpus aliud agit.
 * @tituli: nodorum figurae; NIHIL: ordo HeroisArticulus. @ms: tempus
 * ludi. @l: matrices eius per nostras substituuntur, validas ad
 * vocationem proximam. FALSUM: caput quiescit, @l intacta */
b32
vultus_lusoris_aptare (
                   VultusLusoris* v,
                          chorda* tituli,
                             s64  ms,
     constans StereometriaVector* meta,
                    StatuaLocata* l);

/* statua figurae mortua est aut mutata, etsi locum eundem tenet */
vacuum
vultus_lusoris_exuere (
    VultusLusoris* v);

#endif /* VULTUS_LUSORIS_H */
