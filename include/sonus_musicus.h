/* sonus_musicus.h - SONUS MUSICUS: carmen (carmen.h) sub ludo sonat,
 * iterans, per exitum quem sonus_ambiens iam tenet
 *
 * Exitus UNUS per processum est (auditus.h) et a sono ambiente tenetur;
 * cantor concentum suum poscit. Hic concentus exitu mutuato utitur:
 * voces musicae in sedibus ALIENIS mixturae communis sonant
 * (SONUS_AMBIENS_ALIENAE), rectorem suum habent, effectus ludi numquam
 * surripiunt.
 *
 * Nihil praecomputatur: carmen a cantore vivum legitur, ludus non
 * exspectat. Liber (carmina.stml infixus) semel ad carmen primum
 * petitum legitur.
 *
 * VOCANS quoque gradu dicit QUOD carmen velit (idem iterum: nihil fit);
 * mutatio prius evanescit. Lucrum per gregem musicae, ergo dum sonat
 * mutari potest.
 *
 * INTERMISSUM: carmen quod aliud (aut silentium) proxime interrupit, si
 * deinde repetitur, ab initio mensurae ubi cadere coepit pergit et
 * lente redit; cetera ab initio suo incipiunt. Pugna brevis carmen
 * loci non delet.
 *
 * AULA communis est: carmen suam ponit, tacens loco reddit.
 *
 * USUS:
 *   sonus_musicus_parare(&m, &s, piscina, NIHIL);
 *   quoque gradu:  sonus_musicus_petere(&m, in_fodina ? "fodina"
 *                      : NIHIL);
 *   quoque quadro: sonus_musicus_curare(&m, ms);     post
 *                  sonus_ambiens_curare
 *   sonus_musicus_sistere(&m);         locus relictus: statim
 */
/* <aedilis corpus="lib/sonus_musicus.c"/> */
#ifndef SONUS_MUSICUS_H
#define SONUS_MUSICUS_H

#include "latina.h"
#include "cantor.h"
#include "carmen.h"
#include "concentus.h"
#include "piscina.h"
#include "sonus_ambiens.h"

#define SONUS_MUSICUS_EVANESCENTIA  DCCC   /* ms ante mutationem */
#define SONUS_MUSICUS_REDITUS       MCC    /* ms: intermissum crescit */

/* campi legi possunt; soli per functiones mutantur. Loco maneat */
nomen structura {
          SonusAmbiens* ambiens;
               Piscina* piscina;
       ConcentusExitus  fundus;      /* exitus verus */
             Concentus* concentus;
                Cantor* cantor;
               Carmina  liber;
                   b32  lectus;      /* liber semel temptatus */
                   b32  legitur;     /* liber valet */
       constans Carmen* petitum;
       constans Carmen* nunc;        /* sonat; NIHIL: silentium */
    constans character* titulus;     /* petitus ultimus */
                   f32  lucrum;      /* 0 .. 1, a vocante */
                   f32  missum;      /* gregi iussum */
                   s64  tempus;      /* ms, horologium proprium */
                   s64  cadit;       /* ms evanescentiae restantia */
                   s64  evanescentia;  /* ms, a vocante */
       constans Carmen* intermissum;
                   s64  intermissi_pulsus;
                   s64  cadens;      /* pulsus ubi cadere coepit */
                   s64  incipiendus; /* pulsus petiti */
} SonusMusicus;

/* Exitum apertum non poscit. @fundus: exitus alius (probationes); NIHIL:
 * auditus per sonum ambientem. FALSUM: memoria deest, tacebit */
b32
sonus_musicus_parare (
                SonusMusicus* m,
                SonusAmbiens* s,
                     Piscina* piscina,
    constans ConcentusExitus* fundus);

/* @titulus: litterae staticae; NIHIL aut ignotus: silentium */
vacuum
sonus_musicus_petere (
          SonusMusicus* m,
    constans character* titulus);

/* 0 .. 1; volumen formae superadditur */
vacuum
sonus_musicus_lucrum_ponere (
    SonusMusicus* m,
             f32  lucrum);

/* mutationes sequentes: carmen prius per @ms evanescit; ZEPHYRUM aut
 * minus: SONUS_MUSICUS_EVANESCENTIA */
vacuum
sonus_musicus_evanescentiam_ponere (
    SonusMusicus* m,
             s64  ms);

vacuum
sonus_musicus_curare (
    SonusMusicus* m,
             s64  ms);

/* statim, sine evanescentia longa: post hoc curare non oportet */
vacuum
sonus_musicus_sistere (
    SonusMusicus* m);

#endif /* SONUS_MUSICUS_H */
