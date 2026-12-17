/*
 * quadratum.h - quadratum coloratum quod moderamen movet: ludus
 * minimus (project-specs/fenestra-windows-spec.md V.3)
 *
 * Status, motus et pictura PURA: sine fenestra, sine horologio, sine
 * moderamine. Programma tools/quadratum.c ea coniungit.
 *
 * MOTUS: baculus sinister, crux, sagittae aut W A S D. Moderamina
 * omnia audiuntur et intentum longissimum valet (locus secundus
 * XInput saepe umbra est, quae semper tacet). COLOR: bulla A aut
 * spatium.
 */

#ifndef QUADRATUM_H
#define QUADRATUM_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/quadratum.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "moderamen_intentum.h"
#include "tabula_pixelorum.h"

#define QUADRATUM_COLORES  VI

/* Campi legendi solum */
nomen structura {
                  f32 x;              /* medium, pixela tabulae */
                  f32 y;              /* deorsum positivum */
                  f32 latus;
                  f32 latitudo;       /* areae */
                  f32 altitudo;
                  i32 color;          /* index 0 .. COLORES - I */
                  b32 exeundum;       /* Escape, aut bulla indicis */
                  i32 conexa;         /* moderamina conexa */
    /* interna */
      ModeramenStatus sedes[MODERAMEN_SEDES_MAXIMAE];
                  b32 tentae[IV];     /* dextra sinistra sursum
                                       * deorsum */
} Quadratum;

/* Quadratum in medio areae (pixela tabulae) */
vacuum
quadratum_initiare (
    Quadratum* q,
          i32  latitudo,
          i32  altitudo);

/* Area mutata: locus intra eam cogitur, latus sequitur */
vacuum
quadratum_aream_ponere (
    Quadratum* q,
          i32  latitudo,
          i32  altitudo);

/* Notitia QUAEQUE anuli, cruda: zona mortua hic adhibetur */
vacuum
quadratum_notitiam_accipere (
                    Quadratum* q,
    constans ModeramenNotitia* notitia);

/* Claves; DEFOCUS omnes solvit (liberatio alibi periret) */
vacuum
quadratum_eventum_accipere (
           Quadratum* q,
    constans Eventus* eventus);

/* Tempus transire. Vi plena area tota altitudinis secundis I et
 * dimidia transitur; saltus longus (programma haesit) ad C ms
 * cogitur */
vacuum
quadratum_promovere (
    Quadratum* q,
          f32  secundae);

vacuum
quadratum_pingere (
    constans Quadratum* q,
       TabulaPixelorum* tabula);

/* Color RGBA quadrati nunc */
i32
quadratum_color (
    constans Quadratum* q);

#endif /* QUADRATUM_H */
