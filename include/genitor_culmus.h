/*
 * genitor_culmus.h - herbae altae ex culmis et foliis longis:
 * ammophila litoris et typha paludis (genitor.h). Duo genitores,
 * machinatio et parametra communia.
 *
 * AMMOPHILA ("ammophila"; Ammophila breviligulata): caespes harenae.
 * Folia multa angusta ex radice una arcu longo cadunt; spicae
 * pallidae paucae supra eminent. Altitudo circa dimidium personae.
 *
 * TYPHA ("typha"; Typha latifolia): folia lata recta, paulum flexa,
 * altiora quam persona; quaedam culmi clavam fuscam cylindratam
 * ferunt, cum virga tenui supra. In aqua stat: pes paulum infra
 * humum it.
 *
 * VENTUS (0 .. 1) folia ad +x flectit: qui herbam ponit eam gyrat.
 *
 * TEMPORA: figura eadem per annum, colores soli mutantur (ver viride
 * clarum, autumnus fulvus, hiems stramentum siccum).
 *
 * Mensurae: unitates mundi (persona II alta); pes in origine.
 */

#ifndef GENITOR_CULMUS_H
#define GENITOR_CULMUS_H

/* <aedilis corpus="lib/genitor_culmus.c"/> */

#include "genitor.h"

constans Genitor*
genitor_ammophila (vacuum);

constans Genitor*
genitor_typha (vacuum);

#endif /* GENITOR_CULMUS_H */
