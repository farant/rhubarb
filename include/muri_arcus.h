/*
 * muri_arcus.h - ARCUS muri: cunei, et forma vera cuiusque lapidis
 *
 * Murus cellulis aequis constat (muri.h). Ubi arcus aperitur, aut
 * finis muri rectus petitur, lapides vicini non iam cellulae totae
 * sunt: ad anulum secantur, latera aperturae recta fiunt, et residua
 * minima vicino aut cuneo dantur. Haec bibliotheca dicit quae sit
 * forma: PARTES convexae in facie muri (s secundum viam, y sursum),
 * per crassitudinem strati ductae. Eadem forma et pictura et corpus
 * solidum lapidis est: quod cadit idem est quod stabat.
 *
 * Partes omnium lapidum murum sine rima et sine duplici tegunt
 * (probationes/probatio_muri_arcus.c).
 *
 * Sinus e_x mathematica.h: quae cellula secetur idem in omni
 * machina.
 */

#ifndef MURI_ARCUS_H
#define MURI_ARCUS_H

/* <aedilis corpus="lib/muri_arcus.c"/> */

#include "latina.h"
#include "muri.h"
#include "piscina.h"

#define MURI_PARS_VERTICES   VIII
#define MURI_PARTES_MAXIMAE  XXIV

/* quid trans latus partis iaceat */
enumeratio {
    MURI_LATUS_INTERNUM = 0,    /* pars altera eiusdem lapidis */
    MURI_LATUS_IMUM,
    MURI_LATUS_SUMMUM,
    MURI_LATUS_PRIUS,           /* versus initium viae */
    MURI_LATUS_POSTERIUS,
    MURI_LATUS_ANULI,           /* cellula: cuneus 'cuneus'; cuneus:
                                 * murus super anulum */
    MURI_LATUS_APERTURAE,       /* intrados: semper patet */
    MURI_LATUS_HUMI             /* ad clivum sectum: sub humo */
};

/* polygonum convexum, contra horologium (s dextrorsum, y sursum).
 * Latus i a vertice i ad i + I */
nomen structura {
    s32 vertices;
    f64 s[MURI_PARS_VERTICES];      /* in via TOTA */
    f64 y[MURI_PARS_VERTICES];
     i8 latera[MURI_PARS_VERTICES];
    s32 cuneus;         /* index in Murus.cunei quem attingit; -I */
    b32 residuum;       /* cunei: caementum additum, non cuneus ipse */
} MuriPars;

/* quot cuneos omnes arcus consilii habeant; -I si arcus pravus */
s32
muri_arcus_cuneos_numerare (
    constans MuriConsilium* consilium);

/*
 * muri_arcus_ponere - a muri_struere vocatur: arcus locare, cellulas
 * apertas tollere, sectiones et fulcra computare
 *
 * Redde: FALSUM si memoria deficit aut arcus stare non potest: cursus
 *        nullus, apertura cellula angustior, nimis prope angulum;
 *        aut anguli pravi (muri_anguli.h)
 */
b32
muri_arcus_ponere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta);

/*
 * muri_lapidis_partes - forma lapidis in cellula, sive ordinis sive
 * cunei. Status non spectatur.
 *
 * Redde: quot partes scriptae sint, non plus quam maximum (0:
 *        cellula aperta aut residuum cuneo datum)
 */
s32
muri_lapidis_partes (
    constans Murus* m,
               s32  cellula,
          MuriPars* partes,
               s32  maximum);

/* cellula cuius lapis punctum (s in via tota, y) strati tenet, aut -I:
 * apertura, supra aut extra murum. Status non spectatur */
s32
muri_dominus (
    constans Murus* m,
               f64  s,
               f64  y,
               s32  stratum);

/* polygonum per q intro contractum (iuncturae). FALSUM si nihil restat
 */
b32
muri_partem_contrahere (
    constans MuriPars* pars,
                  f64  q,
             MuriPars* exitus);

/* area partis */
f64
muri_partis_area (
    constans MuriPars* pars);

#endif /* MURI_ARCUS_H */
