/* soni_ludi.h - SONI LUDI: effectus breves ex tabula et musica, cum
 * duobus voluminibus quae inter ludendum mutantur
 *
 * Ludus tabulam sonorum dat et indicem sonat; exitus, stratum tacitum
 * quod sonus_ambiens poscit, musica et ordo claudendi hic sunt. Ludus
 * cum fundo sonoro (ventus, mare) sonus_ambiens ipse adhibeat.
 *
 * Exitus UNUS per processum est (auditus.h). Sine exitu omnia tacent
 * et ludus pergit: nulla functio hic ludum sistit.
 *
 * PLAGULA pro sono: @via (SonusAmbiensVia) si data est titulum
 * quaerit; aliter sonitus tabulae generatur.
 *
 * USUS:
 *   hic constans SonusLudi SONI[] = {
 *       { "nummus", 0.8f, { ... SonitusParametra ... } } };
 *   soni_ludi_aperire(&s, "tiro", SONI, n, NIHIL, NIHIL, piscina);
 *   soni_ludi_lucra_ponere(&s, 1.0f, 0.5f);
 *   soni_ludi_carmen(&s, "campus");         idem iterum: nihil
 *   soni_ludi_sonare(&s, SONUS_NUMMI, 1.0f, 0.0f);
 *   quoque quadro: soni_ludi_curare(&s, ms);
 *   soni_ludi_claudere(&s);
 */

#ifndef SONI_LUDI_H
#define SONI_LUDI_H

/* <aedilis corpus="lib/soni_ludi.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sonitus.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "sonus_musicus.h"

#define SONI_LUDI_MAXIMI  LXIV

nomen structura {
    constans character* titulus;      /* plagulae, si @via datur */
                   f32  lucrum;       /* 0 .. 1 */
      SonitusParametra  parametra;
} SonusLudi;

/* Loco maneat dum aperta */
nomen structura {
          SonusAmbiens  ambiens;
          SonusMusicus  musicus;
           SonusBrevis  breves[SONI_LUDI_MAXIMI];
    constans SonusLudi* tabula;
                   i32  numerus;
                   f32  lucrum;        /* effectuum */
                   b32  apertus;
                   b32  musica;        /* musicus paratus */
                   i32  sonati;        /* census */
} SoniLudi;

/* FALSUM: tacet; ceteras functiones vocare tamen licet */
b32
soni_ludi_aperire (
               SoniLudi* s,
     constans character* ludus,
     constans SonusLudi* tabula,
                    i32  numerus,
        SonusAmbiensVia  via,
                 vacuum* contextus,
                Piscina* piscina);

/* 0 .. 1 utrumque, statim */
vacuum
soni_ludi_lucra_ponere (
    SoniLudi* s,
         f32  effectus,
         f32  musica);

/* @positio -1 sinistra .. 1 dextra */
vacuum
soni_ludi_sonare (
    SoniLudi* s,
         i32  index,
         f32  lucrum,
         f32  positio);

/* carmen ex carmina.stml; NIHIL: silentium. Litterae staticae */
vacuum
soni_ludi_carmen (
              SoniLudi* s,
    constans character* titulus);

/* quoque quadro */
vacuum
soni_ludi_curare (
    SoniLudi* s,
         s64  ms);

vacuum
soni_ludi_claudere (
    SoniLudi* s);

#endif /* SONI_LUDI_H */
