/* tiro_ludus.h - TIRO: regulae ludi exemplaris
 *
 * Persona in area plana lumina colligit antequam tempus exit; gyrus
 * quisque plura lumina, minus temporis per lumen dat.
 *
 * HAEC PLAGULA PRIMA MUTATUR cum ludus novus ex tirone fit. Regulae
 * nec fenestram nec statuas nec claves noverunt: solum ubi persona
 * stet. Ergo gyrus totus in probatione sine fenestra luditur
 * (probatio_tiro_ludus.c). Tempus in GRADIBUS numeratur, non in ms.
 *
 * USUS:
 *   tiro_ludus_incipere(&l, semen, gyrus);
 *   gradu quoque: capta = tiro_ludus_gradi(&l, x, z);
 *                 si (l.status != TIRO_LUDIT) ... gyrus finitus
 */

#ifndef TIRO_LUDUS_H
#define TIRO_LUDUS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/tiro_ludus.c"/> */

#include "latina.h"

#define TIRO_GRADUS_PER_SECUNDAM  C
#define TIRO_LUMINA               XVI
#define TIRO_AREA                 24.0f   /* a medio ad marginem */
#define TIRO_ARCAE                VI
#define TIRO_GYRUS_MAXIMUS        999u

/* arcae in area: et pinguntur et obstant */
nomen structura {
    f32 x;
    f32 z;
    f32 latus;
    f32 altitudo;
} TiroArca;

nomen structura {
    f32 x;
    f32 z;
    b32 captum;
} TiroLumen;

nomen enumeratio {
    TIRO_LUDIT = ZEPHYRUM,
    TIRO_PERFECIT,          /* omnia lumina capta */
    TIRO_SERUS              /* tempus exiit */
} TiroStatus;

nomen structura {
           i32 gyrus;       /* ab I */
     TiroLumen lumina[TIRO_LUMINA];
           i32 luminum;
           i32 capta;
           i32 restat;      /* gradus */
    TiroStatus status;
} TiroLudus;

externus constans TiroArca TIRO_ARCARUM[TIRO_ARCAE];

/* idem semen, idem gyrus: eadem loca */
vacuum
tiro_ludus_incipere (
    TiroLudus* l,
          i32  semen,
          i32  gyrus);

/* gradus unus, persona in (@x, @z). Redde: quot lumina hoc gradu
 * capta */
i32
tiro_ludus_gradi (
    TiroLudus* l,
          f32  x,
          f32  z);

/* secundae integrae quae restant, sursum rotundatae */
i32
tiro_ludus_secundae (
    constans TiroLudus* l);

#endif /* TIRO_LUDUS_H */
