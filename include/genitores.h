/*
 * genitores.h - index genitorum quos ludus unus habet (genitor.h)
 *
 * LUDUS indicem suum tenet et implet; hic nihil commune latet.
 *
 * USUS:
 *   Genitores index;
 *   genitores_initiare(&index);
 *   genitores_ordinarios_addere(&index);     (genitores_ordinarii.h)
 *   genitores_addere(&index, genitor_meus());
 *
 * Qui titulum genitoris ex plagula legunt (genitor_electum,
 * genitor_electa, genitor_scaena_plagula) indicem accipiunt: titulus
 * in eo absens ignotus est. Ordo additionis ordo indicis est.
 *
 * Hic modulus genitorem nullum nominat: ludus qui ordinarios non addit
 * eos non ligat. Impletus index ex filis pluribus legi potest.
 */

#ifndef GENITORES_H
#define GENITORES_H

/* <aedilis corpus="lib/genitores.c"/> */

#include "genitor.h"

#define GENITORES_MAXIMI  LXIV

/* campi legendi solum */
nomen structura {
    constans Genitor* genitores[GENITORES_MAXIMI];
                 i32  numerus;
    /* petitiones additionis, etiam recusatae */
                 i32  petiti;
} Genitores;

vacuum
genitores_initiare (
    Genitores* index);

/* Redde: FALSUM (nihil additum) si genitor aut titulus NIHIL est,
 * titulus iam adest, aut index plenus */
b32
genitores_addere (
           Genitores* index,
    constans Genitor* genitor);

/* CLAMOR: VERUM si omnes petiti recepti sunt. Aliter  numeros
 * dicit (quot petiti, quot recepti, quot loca), ne genitor taceat dum
 * ex indice ludi abest */
#define GENITORES_CAUSA  CXXVIII

b32
genitores_omnes (
    constans Genitores* index,
             character  causa[GENITORES_CAUSA]);

i32
genitores_numerus (
    constans Genitores* index);

/* NIHIL si locus extra fines */
constans Genitor*
genitores_obtinere (
    constans Genitores* index,
                   i32  locus);

/* NIHIL si titulus ignotus aut NIHIL */
constans Genitor*
genitores_invenire (
    constans Genitores* index,
    constans character* titulus);

#endif /* GENITORES_H */
