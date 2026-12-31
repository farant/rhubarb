/* terrenum_graniti_locus.h - mundus probationis pro formis magnis
 * graniti (granitum-spec.md 7): vallis lata cum pratis, et circa eam
 * circus cum lacu, tholus, tholus dimidius, acus, strues
 *
 * Moles statuae sunt (genitor_circus_graniti.h et sorores), non terra:
 * hic dicitur QUAE et UBI, et solum sub quaque planum fit. Vocans
 * statuas gignit et ponit (terrenum_tesserae_opera_ponere). Functiones
 * purae sunt.
 *
 * USUS:
 *   TerrenumGranitiLocus locus;
 *   terrenum_graniti_locum_ponere(&regio, &locus);
 * 'locus' vivat dum regio vivit: regio eum monstrat.
 */
#ifndef TERRENUM_GRANITI_LOCUS_H
#define TERRENUM_GRANITI_LOCUS_H

/* <aedilis corpus="lib/terrenum_graniti_locus.c"/> */

#include "latina.h"
#include "terrenum.h"

#define TERRENUM_GRANITI_FORMAE        VII
#define TERRENUM_GRANITI_MOLES         X
#define TERRENUM_GRANITI_PARAMETRA     VIII

nomen structura {
    constans character* titulus;   /* NIHIL: finis */
                   f32  valor;     /* ut genitor: pedes aut pars */
} TerrenumGranitiValor;

/* forma semel gignenda, saepius ponenda */
nomen structura {
     constans character* genitor;   /* titulus */
                    i32  semen;
                    f32  radius;    /* pes: planus et nudus, unitates */
   TerrenumGranitiValor  valores[TERRENUM_GRANITI_PARAMETRA];
} TerrenumGranitiForma;

nomen structura {
    i32 forma;
    f32 x;
    f32 z;
    f32 gyrus;     /* radiantes, circa y */
} TerrenumGranitiMoles;

nomen structura {
    i32 semen;
    f32 aqua;      /* libra maris */
    f32 humus;     /* libra soli sub molibus */
    /* lacus circi; radius 0: nondum datus */
    f32 lacus_x;
    f32 lacus_z;
    f32 lacus_radius;
    f32 lacus_libra;
} TerrenumGranitiLocus;

/* NIHIL ultra finem */
constans TerrenumGranitiForma*
terrenum_graniti_forma (
    i32 index);

constans TerrenumGranitiMoles*
terrenum_graniti_moles (
    i32 index);

/* distantia ab ora pedis proximi: infra 0 sub mole */
f32
terrenum_graniti_a_mole (
    f32 x,
    f32 z);

/* altitudo soli (datum: TerrenumGranitiLocus) */
f32
terrenum_graniti_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z);

/*
 * terrenum_graniti_locum_ponere - regionem in locum vertere, sine
 * fine; plagae minores priores tolluntur
 *
 * Redde: FALSUM si argumentum NIHIL
 */
b32
terrenum_graniti_locum_ponere (
           TerrenumRegio* regio,
    TerrenumGranitiLocus* exitus);

#endif /* TERRENUM_GRANITI_LOCUS_H */
