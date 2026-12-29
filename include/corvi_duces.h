/* corvi_duces.h - CORVI DUCES: pauci a grege evolant, super personam
 * transeunt et ad locum suum praeeunt
 *
 * Oculus ordinarius deorsum spectat: grex alte gyrans saepe supra
 * marginem picturae latet. Duces ergo HUMILES volant: a tergo
 * personae (a loco aversi) veniunt, super caput eius transeunt, ante
 * eam paulo tardius volant, ad locum recta eunt, ibi finiunt.
 *
 * SIMULATIO PURA et DETERMINATA ut corvi.h. Terram nescit: vocans
 * quoque gradu altitudinem soli sub quaque ave dicit.
 *
 * USUS:
 *   corvi_duces_evocare(&d, semen, x, z, solum, &meta);
 *   quoque gradu, dum d.numerus: corvi_duces_gradi(...);
 */
#ifndef CORVI_DUCES_H
#define CORVI_DUCES_H

/* <aedilis corpus="lib/corvi_duces.c"/> */

#include "latina.h"
#include "corvi.h"

#define CORVI_DUCES  III

nomen structura {
        Corvus aves[CORVI_DUCES];
           i32 numerus;         /* ZEPHYRUM: nulli volant */
    CorviLocus meta;
           f32 aetas;           /* secundae ab evocatione */
           b32 praeterierunt;   /* personam iam transierunt */
} CorviDuces;

/* Incipiunt a tergo personae, a meta aversi. Persona iam ad metam:
 * nulli evocantur */
vacuum
corvi_duces_evocare (
                CorviDuces* d,
                       i64  semen,
                       f32  persona_x,
                       f32  persona_z,
                       f32  solum,
       constans CorviLocus* meta);

/* @sola: y soli sub quaque ave (et paulo ante eam). @persona_y:
 * solum personae. @oculus: quem vitant et a quo ultra personam
 * transeunt; NIHIL: nullus. VERUM: adhuc volant */
b32
corvi_duces_gradi (
             CorviDuces* d,
    constans CorviMores* mores,
                    f32  dt,
           constans f32* sola,
                    f32  persona_x,
                    f32  persona_y,
                    f32  persona_z,
    constans CorviLocus* oculus);

#endif /* CORVI_DUCES_H */
