/* possessiones.h - POSSESSIONES: quidquid lusor secum fert, in omni
 * parte ludi idem
 *
 * Mundus ambulatoris possessor est; hypogeum ad introitum exemplar
 * accipit et ad exitum reddit. Structura plana sine indicibus:
 * assignatione transcribitur.
 *
 * SERVATUR in plagula sua (ludus_servatus.h): campus quisque valor
 * tabulae propriae est, ergo campus postea additus plagulas veteres
 * non frangit. Plagula laesa aut ab alio ludo tenta non tangitur:
 * NIHIL redditur et ludus sine servando currit.
 *
 * PARS NOVA: membrum in Possessiones, valor in
 * VALORES, linea in _legere et in possessiones_servare.
 *
 * USUS:
 *   s = possessiones_aperire(via, piscina, &p, &status);
 *   cum quid mutatum sit: possessiones_servare(s, &p, tempus);
 *   possessiones_claudere(s);
 */
#ifndef POSSESSIONES_H
#define POSSESSIONES_H

/* <aedilis corpus="lib/possessiones.c"/> */

#include "artes.h"
#include "latina.h"
#include "ludus_servatus.h"
#include "peculium.h"
#include "piscina.h"

nomen structura {
    Peculium peculium;
       Artes artes;
} Possessiones;

nomen structura PossessionesServatae PossessionesServatae;   /* opacum */

/* nihil habetur praeter puncta artium prima */
vacuum
possessiones_incipere (
    Possessiones* p);

/* plagulam aperire, aut creare, et in @p legere. NIHIL: @p vacuum est
 * et @status causam dicit */
PossessionesServatae*
possessiones_aperire (
    constans character* via,
               Piscina* piscina,
          Possessiones* p,
   LudusServatusStatus* status);

/* plagula @vetus in @nova, si @nova nondum est et @vetus legi potest;
 * @vetus manet. VERUM: translata est */
b32
possessiones_transferre (
    constans character* vetus,
    constans character* nova,
               Piscina* piscina,
                   s64  tempus);

/* scribitur solum quod mutatum est; nihil mutatum: statim redit.
 * @s NIHIL: VERUM. FALSUM: servatum prius manet, iterum temptari
 * licet */
b32
possessiones_servare (
     PossessionesServatae* s,
    constans Possessiones* p,
                      s64  tempus);

/* NIHIL tolerat; non servat */
vacuum
possessiones_claudere (
    PossessionesServatae* s);

#endif /* POSSESSIONES_H */
