/* ambulator_artes.h - ARBOR ARTIUM SUB CAELO: eadem tabella ac in
 * hypogeis, supra mundum stantem picta
 *
 * Dum patet, mundus stat et claves notitiaeque huc solum veniunt.
 * Linea experientiae et nuntius gradus novi tabellam non poscunt.
 *
 * USUS:
 *   ambulator_artes_creare(&a, piscina);
 *   ambulator_artes_aperire(&a, NIHIL, &notitia);
 *   dum a.arbor.patet: ambulator_artes_clavis, _notitia; quadro quoque
 *       si (ambulator_artes_agere(&a, &artes, ms)) servandae sunt
 *   post gradum pugnae quemque: experientia_victos_numerare(pugna,
 *       a.victi); quadro quoque: ambulator_artes_victos_curare
 *   post scaenam: ambulator_artes_pingere(&a, &artes, pictrix);
 */
#ifndef AMBULATOR_ARTES_H
#define AMBULATOR_ARTES_H

/* <aedilis corpus="lib/ambulator_artes.c"/> */

#include "latina.h"
#include "artes.h"
#include "eventus.h"
#include "experientia.h"
#include "harena_arbor.h"
#include "horologium_ludi.h"
#include "ligamina.h"
#include "moderamen.h"
#include "pictrix.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

nomen structura {
             Piscina* piscina;
     TabulaPixelorum* scriptura;
            Ligamina  ligamina;
         HarenaArbor  arbor;
    ExperientiaVisus  experientia;
                 i32  victi[EXPERIENTIAE_FONTES];
         GradusAequi  aequi;
                 b32  mutatae;
} AmbulatorArtes;

b32
ambulator_artes_creare (
    AmbulatorArtes* a,
           Piscina* piscina);

/* @eventus aut @notitia: quod eam aperuit (alterum NIHIL): clavis adhuc
 * tenta eam non statim claudit */
vacuum
ambulator_artes_aperire (
               AmbulatorArtes* a,
             constans Eventus* eventus,
    constans ModeramenNotitia* notitia);

vacuum
ambulator_artes_clavis (
      AmbulatorArtes* a,
    constans Eventus* eventus);

vacuum
ambulator_artes_notitia (
               AmbulatorArtes* a,
    constans ModeramenNotitia* notitia);

/* tempus @ms. VERUM semel, cum clauditur et @artes mutatae sunt */
b32
ambulator_artes_agere (
    AmbulatorArtes* a,
             Artes* artes,
               s64  ms);

/* lucrum collectum (@a.victi) dare et lineam promovere. VERUM: @artes
 * servandae sunt */
b32
ambulator_artes_victos_curare (
               AmbulatorArtes* a,
                        Artes* artes,
    constans ExperientiaMores* mores,
                          f32  dt);

/* tabella aut linea, si quid est; inter pictrix_quadrum_incipere et
 * praesentare, post scaenam */
vacuum
ambulator_artes_pingere (
    AmbulatorArtes* a,
    constans Artes* artes,
           Pictrix* pictrix);

#endif /* AMBULATOR_ARTES_H */
