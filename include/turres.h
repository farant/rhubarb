/* turres.h - TURRES: machinae sociae quae creaturas pugnae petunt
 *
 * Turris loco suo manet, hostem proximum intra portatam quaerit ad quem
 * via patet, et iacit. GENUS tabula morum est (forma iactus, mora,
 * altitudo): genus novum linea est, non codex. Res iactae missilia.h
 * sunt: SIMPLEX hostem unum ferit, DISPLODENS omnes in area.
 *
 * Turris DORMIENS nihil agit donec excitatur (turrim_excitare).
 *
 * Athletae a turribus numquam laeduntur. Status in structura est.
 *
 * USUS:
 *   TurresMores mores = turres_mores_ordinarii();
 *   turres_incipere(&t);
 *   (vacuum)turrim_addere(&t, TURRIS_DISPLODENS, FALSUM, x, y, z);
 *   post pugna_gradi:
 *     turres_gradi(&t, &mores, &pugna, &pugna_mores, PUGNA_DT);
 *     per (k = ZEPHYRUM; k < t.missilia.eventuum; k++) { ... }
 */
#ifndef TURRES_H
#define TURRES_H

/* <aedilis corpus="lib/turres.c"/> */

#include "latina.h"
#include "iactus.h"
#include "missilia.h"
#include "pugna.h"
#include "pugna_mores.h"

#define TURRES_MAXIMAE  XVI

nomen enumeratio {
    TURRIS_SIMPLEX = ZEPHYRUM,
    TURRIS_DISPLODENS,
    TURRIUM_GENERA
} TurrisGenus;

nomen structura {
    IactusForma forma;
            f32 mora;            /* secundae inter iactus */
            f32 manus;           /* altitudo oris supra locum */
} TurrisMores;

nomen structura {
    TurrisMores genera[TURRIUM_GENERA];
} TurresMores;

nomen structura {
    TurrisGenus genus;
            b32 vigil;
            f32 x;
            f32 y;
            f32 z;
            f32 ante_x;          /* quo spectat, unitas */
            f32 ante_z;
            f32 mora;            /* usque ad iactum proximum */
            f32 iecit;           /* secundae ex iactu ultimo */
            f32 vigilia;         /* secundae ex quo excitata est */
} Turris;

nomen structura {
      Turris singulae[TURRES_MAXIMAE];
         i32 numerus;
    Missilia missilia;           /* eventus et tacti gradus huius */
} Turres;

TurresMores
turres_mores_ordinarii (vacuum);

vacuum
turres_incipere (
    Turres* turres);

/* @y: ubi stat. FALSUM: plenae */
b32
turrim_addere (
         Turres* turres,
    TurrisGenus  genus,
            b32  vigil,
            f32  x,
            f32  y,
            f32  z);

/* turris dormiens proxima intra @distantiam expergiscitur. Redde:
 * index aut PUGNA_NEMO */
i32
turrim_excitare (
    Turres* turres,
       f32  x,
       f32  z,
       f32  distantia);

vacuum
turres_gradi (
                 Turres* turres,
    constans TurresMores* mores,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
                    f32  dt);

/* status in numero uno */
i32
turres_signatura (
    constans Turres* turres);

#endif /* TURRES_H */
