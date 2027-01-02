/* lucerna_lusoris.h - LUCERNA QUAM PERSONA GERIT: nocte vere lucet
 *
 * Persona quae lucernam habet lineam UNAM habet in LUCERNAE
 * (lucerna_lusoris.c): articuli qui eam ferre possunt, color, radius.
 * Locus lucis medium est eorum quae in articulo ipsa lucent (materia
 * emissiva); articulus contractus (baculum in tergo aut in manu)
 * praeteritur. Lux umbras non iacit: lucerna quoque quadro movetur, et
 * facies umbrarum VI quoque quadro constarent.
 *
 * USUS, quoque quadro:
 *   figura aptata:  lucernam_lusoris_locare(&q, persona, &l);
 *   post ceteras lucernas:
 *       (vacuum)lucernam_lusoris_accendere(&q, nox, secundae, &lux);
 */
#ifndef LUCERNA_LUSORIS_H
#define LUCERNA_LUSORIS_H

/* <aedilis corpus="lib/lucerna_lusoris.c"/> */

#include "latina.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"

nomen structura LucernaForma LucernaForma;

/* vacuata valet: nulla */
nomen structura {
    constans LucernaForma* forma;    /* NIHIL: persona nullam gerit */
                      f32  locus[III];          /* flamma in mundo */
} LucernaLusoris;

/* @persona: PersonaLudi.titulus, NIHIL licet. @l: figura ut pingitur.
 * FALSUM: lucerna non videtur */
b32
lucernam_lusoris_locare (
           LucernaLusoris* q,
       constans character* persona,
    constans StatuaLocata* l);

/* focum unum addit. @nox: 0 dies .. 1 nox plena. FALSUM: @lux intacta
 * (dies, nulla lucerna, foci pleni) */
b32
lucernam_lusoris_accendere (
    constans LucernaLusoris* q,
                        f32  nox,
                        f64  secundae,
           StatuaPictrixLux* lux);

#endif /* LUCERNA_LUSORIS_H */
