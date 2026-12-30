/*
 * genitor_index.h - index ordinum eligendorum (projecta, mundi
 * probationis): titulus et lineae, una electa; vocans implet, movet
 * et electum legit. Pingitur per mandata, more genitor_tabella.
 */

#ifndef GENITOR_INDEX_H
#define GENITOR_INDEX_H

/* <aedilis corpus="lib/genitor_index.c"/> */

#include "latina.h"
#include "mandatum.h"

/* plures quam genitores registri (GENITORES_MAXIMI) cum reditu */
#define GENITOR_INDEX_ORDINES   CXXVIII
/* tot ordines simul visi sufficiunt: index longior volvitur, non
 * minuitur */
#define GENITOR_INDEX_COMMODI   XXIV
#define GENITOR_INDEX_COLUMNAE  XL

nomen structura {
    character titulus[GENITOR_INDEX_COLUMNAE + I];
    character ordines[GENITOR_INDEX_ORDINES][GENITOR_INDEX_COLUMNAE
        + I];
          i32 numerus;
          s32 electus;   /* -I: nullus (nota sola) */
          b32 apertus;
    /* ordines simul visi (0: omnes); plures circa electum volvuntur.
     * genitor_index_aptare ponit */
          i32 fenestra;
    /* tot ordines ULTIMI (reditus) semper videntur */
          i32 fixi;
    /* linea auxilii sub ordinibus */
    character auxilium[GENITOR_INDEX_COLUMNAE + I];
} GenitorIndex;

/* ordines tollere, titulum ponere (longior praeciditur); electus 0;
 * auxilium "A choose   B back"; apertus aut clausus manet */
vacuum
genitor_index_vacare (
          GenitorIndex* x,
    constans character* titulus);

/* ordinem addere (longior praeciditur). Redde: index eius, aut -I si
 * plenus aut argumenta NIHIL */
s32
genitor_index_addere (
          GenitorIndex* x,
    constans character* textus);

/* textum longum in ordines frangere (ad spatia; verbum longius
 * quam linea praeciditur). Redde: ordines additi */
i32
genitor_index_textum_addere (
          GenitorIndex* x,
    constans character* textus);

/* electum movere (circumit); clausus, vacuus aut sine electo (-I):
 * nihil */
vacuum
genitor_index_movere (
    GenitorIndex* x,
             s32  gradus);

/* mensura picta in pixelis, scala data (minus I: I) */
vacuum
genitor_index_mensura (
    constans GenitorIndex* x,
                      i32  scala,
                      s32* latitudo,
                      s32* altitudo);

/* scala quam maxima (I .. IV) ut index cum margine intret */
i32
genitor_index_scala (
    constans GenitorIndex* x,
                      s32  altitudo_picturae,
                      s32  margo);

/* scalam (non supra @scala_summa) et fenestram ad altitudinem picturae
 * aptare: index brevis totus videtur, longus volvitur. Redde: scala */
i32
genitor_index_aptare (
    GenitorIndex* x,
             s32  altitudo_picturae,
             s32  margo,
             i32  scala_summa);

/* ordo primus partis volubilis qui nunc videtur */
i32
genitor_index_primus (
    constans GenitorIndex* x);

/* indicem apertum in angulo (x, y) pingere; clausus: nihil */
vacuum
genitor_index_pingere (
    constans GenitorIndex* x,
                  Mandata* md,
                      s32  angulus_x,
                      s32  angulus_y,
                      i32  scala);

#endif /* GENITOR_INDEX_H */
