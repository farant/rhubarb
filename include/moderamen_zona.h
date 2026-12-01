/*
 * moderamen_zona.h - zona mortua baculorum
 *
 * Functio PURA a lectione ad lectionem; fons eam numquam adhibet
 * (project-specs/moderamen-spec.md, decretum 16). Vocans zonam
 * cuiusque sedis ipse tenet: nihil hic servatur.
 *
 * Radialis, per baculum, numeris integris solis (idem in omni
 * machina). Sit r longitudo baculi (x, y), sursum rotundata:
 *   - r <= zona: exitus (0, 0) EXACTE;
 *   - aliter directio servatur et longitudo ita mutatur ut margo
 *     zonae 0 fiat et AXIS_MAXIMUS maneat AXIS_MAXIMUS: ascensus
 *     continuus, sine saltu ad marginem;
 *   - r > AXIS_MAXIMUS (diagonales moderaminum verorum ultra
 *     circulum eunt): longitudo ad AXIS_MAXIMUS cogitur.
 * Exitus numquam extra circulum radii AXIS_MAXIMUS est, et numquam
 * longior quam introitus. Zona 0 intra circulum nihil mutat.
 */

#ifndef MODERAMEN_ZONA_H
#define MODERAMEN_ZONA_H

/* <aedilis corpus="lib/moderamen_zona.c"/> */

#include "latina.h"
#include "moderamen.h"

#define MODERAMEN_ZONA_ORDINARIA  4096

/*
 * moderamen_zona_applicare - ambos baculos lectionis corrigere
 *
 * @zona: 0 .. AXIS_MAXIMUS - I; maior ad AXIS_MAXIMUS - I cogitur
 *
 * Redde: lectio correcta; bullae et trahentes non mutantur. Lectio
 * NIHIL: lectio vacua
 */
ModeramenLectio
moderamen_zona_applicare (
    constans ModeramenLectio* lectio,
                         i32  zona);

/* baculus unus: (x, y) -> (*ex_x, *ex_y); exitus NIHIL praeteritur */
vacuum
moderamen_zona_baculus (
    s16  x,
    s16  y,
    i32  zona,
    s16* ex_x,
    s16* ex_y);

#endif /* MODERAMEN_ZONA_H */
