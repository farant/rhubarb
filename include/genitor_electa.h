/*
 * genitor_electa.h - electa genitorum in disco: plagulae
 * (genitor_electum.h) sub RADIX/TITULUS_GENITORIS/electa/CLAVIS.stml
 *
 * Genitores FAMILIAE (genitor.h) electa communia habent, sub titulo
 * familiae: electum a genitore fratre scriptum parametra familiae
 * dat, propria huius genitoris initialia manent.
 *
 * CLAVIS est nomen fili sine ".stml": litterae minusculae, numeri,
 * '_' et '-' solum. Ea electum in plagulis mundorum nominat
 * (genitor_scaena_plagula.h: attributum 'electum'); titulus intus
 * visui servit et mutari potest sine nexibus fractis.
 *
 * In repositorio radix "genitores" est.
 */
#ifndef GENITOR_ELECTA_H
#define GENITOR_ELECTA_H

/* <aedilis corpus="lib/genitor_electa.c"/> */

#include "latina.h"
#include "genitor.h"
#include "genitor_electum.h"
#include "genitores.h"

#define GENITOR_ELECTA_CLAVIS  XLVIII
#define GENITOR_ELECTA_RADIX   "genitores"

nomen structura {
    character clavis[GENITOR_ELECTA_CLAVIS];
    character titulus[GENITOR_ELECTUM_TITULUS];
          b32 valet;   /* FALSUM: plagula recusata (titulus vacuus) */
} GenitorElectaIntroitus;

/* clavis licita? (non vacua, signa licita sola, brevior quam
 * GENITOR_ELECTA_CLAVIS) */
b32
genitor_electa_clavis_licita (
    constans character* clavis);

/*
 * genitor_electa_enumerare - electa genitoris, ordine clavis
 *
 * Redde: numerus scriptorum (non plus quam @capacitas); fila cum
 * clave illicita praetereuntur
 */
i32
genitor_electa_enumerare (
         constans Genitores* genitores,
         constans character* radix,
           constans Genitor* g,
     GenitorElectaIntroitus* introitus,
                        i32  capacitas);

/* electum clavis datae legere. @causa: GENITOR_LECTIO_CAUSA aut NIHIL.
 * FALSUM si clavis illicita, filum deest, plagula recusatur, aut
 * plagula ALIUS genitoris est */
b32
genitor_electa_legere (
    constans Genitores* genitores,
    constans character* radix,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e,
             character* causa);

/*
 * genitor_electa_servare - electum novum scribere sub clave libera
 * prima "electum_NNN" (NNN a 001)
 *
 * Titulus vacuus: "favourite N" fit (in @e quoque). Directoria
 * creantur si desunt. Nihil umquam superscribitur.
 *
 * @clavis: exitus, GENITOR_ELECTA_CLAVIS characteres, aut NIHIL
 *
 * Redde: FALSUM si scribi non potest aut claves omnes occupatae
 */
b32
genitor_electa_servare (
    constans character* radix,
        GenitorElectum* e,
             character* clavis);

/* quaesitor pro genitor_scaena_plagula_legere: @ctx radix est
 * (constans character*; NIHIL: GENITOR_ELECTA_RADIX) */
b32
genitor_electa_quaerere (
                vacuum* ctx,
    constans Genitores* genitores,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e);

#endif /* GENITOR_ELECTA_H */
