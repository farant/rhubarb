/* arcus.h - ARCUS: quid sagitta faciat, et modi viginti unus qui eam
 * mutent. Numeri soli, ut iactus.h
 *
 * Sagitta RECTA volat: petitur linea, non locus. Tenta bulla arcus
 * tenditur, soluta sagitta mittitur (telum.h).
 *
 * RAMI septem, in quoque ordines tres, ut in glande (IACTUS_RAMI,
 * artes.h): nodus superior est nodus + IACTUS_RAMI. Rami quattuor arcus
 * proprii sunt, tres elementa.
 *
 * LEX MODORUM: modus quisque in ipsa sagitta VIDETUR.
 *
 * USUS:
 *   IactusForma f = arcus_sagitta();
 *   arcus_componere(&f, IACTUS_VEXILLUM(ARCUS_TRANSI), &composita);
 */
#ifndef ARCUS_H
#define ARCUS_H

/* <aedilis corpus="lib/arcus.c"/> */

#include "latina.h"
#include "iactus.h"

nomen enumeratio {
    ARCUS_TRANSI = ZEPHYRUM,     /* Pierce */
    ARCUS_GEMINA,                /* Twin */
    ARCUS_TENDE,                 /* Quick draw */
    ARCUS_RESULTA,               /* Ricochet */
    ARCUS_FRIGIDA,               /* Frost */
    ARCUS_IGNEA,                 /* Fire */
    ARCUS_FULGENS,               /* Electric */
    ARCUS_TRAHE,                 /* Skewer */
    ARCUS_EXPANDE,               /* Fan */
    ARCUS_TERNA,                 /* Triple shot */
    ARCUS_FINDE,                 /* Splinter */
    ARCUS_VIA_GLACIEI,           /* Ice lane */
    ARCUS_VIA_IGNIS,             /* Fire lane */
    ARCUS_PROCELLA,              /* Live wire */
    ARCUS_FIGE,                  /* Nail */
    ARCUS_PLUVIA,                /* Arrow rain */
    ARCUS_TRABS,                 /* Ballista */
    ARCUS_QUAERE,                /* Seeker */
    ARCUS_NIVES,                 /* Blizzard */
    ARCUS_SCINTILLAE,            /* Firework */
    ARCUS_FULMEN,                /* Thunderbolt */
    ARCUS_MODI
} ArcusModus;

/* sagitta simplex, arcu pleno */
IactusForma
arcus_sagitta (vacuum);

/* titulus Anglicus ("Pierce"); extra fines: "" */
constans character*
arcus_modi_titulus (
    ArcusModus modus);

constans character*
arcus_modi_descriptio (
    ArcusModus modus);

/* ut iactus_componere */
vacuum
arcus_componere (
    constans IactusForma* forma,
                     i32  modi,
             IactusForma* exitus);

#endif /* ARCUS_H */
