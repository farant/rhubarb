/*
 * moderamen_instrumentum.h - pars pura instrumenti bin/moderamen
 *
 * Quod instrumentum (tools/moderamen.c) sine moderamine probari
 * potest: linea quam imprimit, et plagula inscripta ante scripturam
 * purgata (project-specs/moderamen-spec.md, unitas 6).
 *
 * LINEA una pro notitia anuli, sine fine lineae:
 *
 *   [  1332] sedes 0 CONEXA xbox 'Xbox One'
 *   [  1469] sedes 0 A+TD              S ...  D ...  T   0  66
 *   [ 16495] sedes 0 SEIUNCTA
 *
 * Tempus est notitiae tempus minus initium. In MUTATA: bullae
 * pressae nominibus, '+' iunctae, ordine bullarum ('-' si nulla),
 * ad XVII signa suppletae; deinde baculus sinister (S x y), dexter
 * (D x y), numeri sex signorum, et trahentes (T sinister dexter).
 * Nomina: A B X Y (positiones Xbox: infera dextra sinistra
 * supera), US UD (umeri), TS TD
 * (trahentes), SEL INI, BS BD (baculi pressi), Csu Cde Csi Cdx
 * (crux), DOM; bulla k ultra notas "Ek".
 *
 * In CONEXA: familia verbo plagulae (ignota xbox playstation
 * nintendo alia) et titulus inter apostrophos, signis regiminis
 * (infra 0x20 et 0x7F) in '?' versis; titulus vacuus aut identitas
 * NIHIL nihil addit. Lectio CONEXAE non imprimitur.
 */

#ifndef MODERAMEN_INSTRUMENTUM_H
#define MODERAMEN_INSTRUMENTUM_H

/* <aedilis corpus="lib/moderamen_instrumentum.c"/> */

#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "moderamen.h"
#include "moderamen_introitus.h"

/* linea longissima cum NUL: nulla linea valida eam excedit */
#define MODERAMEN_LINEA_MAXIMA  CCLVI

/*
 * moderamen_instrumentum_linea - notitiam in lineam scribere
 *
 * identitas: occupantis sedis, pro CONEXA sola (NIHIL licet).
 * linea: MODERAMEN_LINEA_MAXIMA octeti; semper NUL finita.
 *
 * Redde: longitudo lineae; 0 (linea vacua) si notitia aut linea
 * NIHIL est aut genus ignotum
 */
i32
moderamen_instrumentum_linea (
      constans ModeramenNotitia* notitia,
    constans ModeramenIdentitas* identitas,
                            s64  initium_ms,
                      character* linea);

/*
 * moderamen_instrumentum_signa_substituere - signa stabilia celare
 *
 * In capto quoque quod signum habet, signum numero parvo
 * substituitur: I signo quod primum apparet, II secundo ... ;
 * signum idem numerum eundem semper accipit. Capta sine signo non
 * tanguntur. Numerus serialis ita in plagulam numquam it.
 *
 * capta: Xar de ModeramenCaptum. piscina: pro tabula temporaria.
 */
vacuum
moderamen_instrumentum_signa_substituere (
        Xar* capta,
    Piscina* piscina);

/*
 * moderamen_instrumentum_tempora_reducere - tempora a nihilo
 *
 * Tempus capti primi ab omnibus demitur: primum fit 0, intervalla
 * manent.
 */
vacuum
moderamen_instrumentum_tempora_reducere (
    Xar* capta);

#endif /* MODERAMEN_INSTRUMENTUM_H */
