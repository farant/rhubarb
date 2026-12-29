/* harena_apparatus.h - OMNIA QUAE HARENAM PINGUNT: statuas ex
 * bibliotheca rerum legit et picturas inde struit
 *
 * Et harena ipsa et ludus alius qui hypogeum intra se agit
 * (ambulator_hypogeum.h) hinc incipit. Statua quae deest forma
 * simplici pingitur; acta quid desit dicunt.
 *
 * USUS:
 *   bibliotheca_rerum_aperire(&b, res, ...);
 *   si (!harena_apparatum_struere(&a, piscina, &b, sp,
 *       HARENA_LOCUS_HYPOGEUM)) ...
 */
#ifndef HARENA_APPARATUS_H
#define HARENA_APPARATUS_H

/* <aedilis corpus="lib/harena_apparatus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "harena_descensus_pictura.h"
#include "harena_gigas_pictura.h"
#include "harena_pictura.h"
#include "piscina.h"
#include "statua_pictrix.h"

/* directorium figurarum ex textu structarum (limax, spora) */
#define HARENA_FIGURAE  "plastica/figurae"

nomen enumeratio {
    HARENA_LOCUS_CONCLAVE = ZEPHYRUM,
    HARENA_LOCUS_GIGANTIS,
    HARENA_LOCUS_HYPOGEUM
} HarenaLocusGenus;

nomen structura {
             HarenaPictura* pictura;
        HarenaGigasPictura* gigantis;    /* NIHIL in conclavi */
    HarenaDescensusPictura  descensus;   /* in hypogeo solo */
} HarenaApparatus;

/* FALSUM: figurae desunt aut memoria */
b32
harena_apparatum_struere (
              HarenaApparatus* a,
                      Piscina* piscina,
    constans BibliothecaRerum* bibliotheca,
                StatuaPictrix* sp,
             HarenaLocusGenus  locus);

#endif /* HARENA_APPARATUS_H */
