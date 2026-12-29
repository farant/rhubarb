/* harena_elementa.h - ELEMENTA in hypogeo: leges elementorum, fontes
 * loci (dolia frigida, glandes iactae)
 *
 * DOLIA FRIGIDA. Cum elementa.dolia accensum est, dolium omne frigus
 * fundit: ipsa explosio leviter ferit (ex elementa.dolii_damnum),
 * qui tanguntur onus frigoris accipiunt, in solo glacies manet. Codex
 * doliorum nihil scit: eventus PUGNA_EVENTUS_EXPLODIT legitur.
 *
 * IACTUS. Glans quae elementa portat (IACTUS_ONUS_*) tactis onus dat et
 * ubi rumpitur maculam ponit. Vestigia (IACTUS_VESTIGIUM_*) sub se
 * volans relinquit; fulmen aut volans aut cadens proximum quaerit
 * (IACTUS_FULMEN_*).
 *
 * Alii fontes (bestiolae, gigas, cubicula) statum 'leges' per
 * pugna_elementa_tangere et pugna_elementa_maculam_ponere vocant, ante
 * harena_elementa_gradi.
 */
#ifndef HARENA_ELEMENTA_H
#define HARENA_ELEMENTA_H

/* <aedilis corpus="lib/harena_elementa.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "constitutio_mores.h"
#include "harena_hypogeum.h"
#include "hypogeum.h"
#include "missilia.h"
#include "pugna.h"
#include "pugna_elementa.h"
#include "pugna_mores.h"

nomen structura {
    b32 dolia;                   /* frigida */
    s32 dolii_damnum;
} HarenaElementaMores;

nomen structura {
    PugnaElementa leges;
              b32 dolia;         /* pictori: gradu ultimo frigida */
              i32 passus;
} HarenaElementa;

HarenaElementaMores
harena_elementa_mores_ordinarii (vacuum);

/* possessor "elementa" */
b32
harena_elementa_mores_instituere (
            Constitutio* tabula,
    HarenaElementaMores* mores,
       ConstitutioCausa* causa);

/* locus novus */
vacuum
harena_elementa_incipere (
    HarenaElementa* elementa);

/* numeri incolarum quibus locus agendus sit; @mores NIHIL: idem */
HypogeumMores
harena_elementa_incolae (
    constans HarenaElementaMores* mores,
          constans HypogeumMores* incolarum);

/* post damna omnia gradus. @missilia: gradus huius, NIHIL licet.
 * @h NIHIL: extra hypogeum, ubi nullus murus frigus arcet.
 * Eventus ad gradum proximum manent */
vacuum
harena_elementa_gradi (
                  HarenaElementa* elementa,
    constans HarenaElementaMores* mores,
         constans HarenaHypogeum* h,
               constans Missilia* missilia,
                           Pugna* pugna,
             constans PugnaMores* pugnae,
                             f32  dt);

#endif /* HARENA_ELEMENTA_H */
