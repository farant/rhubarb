/* pictrix.h - machina graphica in fenestra: gradus I consilii
 * project-specs/pictura-gpu-spec.md
 *
 * Pictrix machinam graphicam systematis fenestrae iungit: quadrum
 * incipit (colore purgat), tabulam pixelorum II dimensionum super
 * picturam ponit, praesentat. Quadrum relegi potest (probationes).
 *
 * Corpora, variantes aedilis:
 *   - Windows (lib/pictrix_windows.c): Direct3D XI.
 *   - ceteri (lib/pictrix_posix.c): creare NIHIL reddit - vocans
 *     pictore vetere (fenestra_praesentare_pixela) pergit.
 *
 * COLORES hic octeti schirmi sunt, non lux linearis: tabula ut est
 * transit, octetus pro octeto. Pictura lucis (gradus IV) in metam
 * propriam pinget et huc versa veniet.
 *
 * Ex uno filo tantum, eodem quo fenestra creata est.
 */
#ifndef PICTRIX_H
#define PICTRIX_H

#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "tabula_pixelorum.h"

nomen structura Pictrix Pictrix;

nomen structura {
    b32 mollis;      /* machina programmata (sine charta graphica):
                      * probationes ubique eadem pixela legunt */
    b32 vigil;       /* stratum vigilis systematis petitur; si deest,
                      * pictrix sine eo creatur (pictrix_vigilat) */
    b32 sine_mora;   /* praesentare schirmum non expectat */
} PictrixOptiones;

/* Creare pictricem in fenestra. optiones NIHIL = omnia FALSUM.
 *
 * Reddit: pictricem, aut NIHIL si machina aut suggestus deest */
Pictrix*
pictrix_creare (
                     Piscina* piscina,
                    Fenestra* fenestra,
    constans PictrixOptiones* optiones);

/* Omnia solvere.
 *
 * Reddit: numerum rerum machinae adhuc vivarum - ZEPHYRUM si nihil
 * effluxit */
i32
pictrix_destruere (
    Pictrix* pictrix);

/* VERUM si stratum vigilis systematis adest et auscultat */
b32
pictrix_vigilat (
    constans Pictrix* pictrix);

/* Monita et errores quos vigil hactenus collegit (ZEPHYRUM sine
 * vigile) */
i32
pictrix_monita (
    Pictrix* pictrix);

/* Textus moniti (index a ZEPHYRO) in metam, NUL terminatus.
 *
 * Reddit: longitudinem scriptam, ZEPHYRUM si nullum */
i32
pictrix_monitum_legere (
      Pictrix* pictrix,
          i32  index,
    character* meta,
          i32  capacitas);

/* Quadrum incipere: meta ad aream fenestrae aptatur et colore
 * (RGBA, ut tabula_pixelorum.h) purgatur.
 *
 * Reddit: FALSUM si fenestra aream non habet (minuta) aut machina
 * amissa est - quadrum tunc omittendum */
b32
pictrix_quadrum_incipere (
    Pictrix* pictrix,
        i32  color);

/* Tabulam super quadrum pingere, ab angulo sinistro superiore,
 * multiplo integro aucta ut fenestra_praesentare_pixela
 * (windows_metam_computare). miscere: alpha tabulae picturam
 * subiectam ostendit; aliter tabula opaca. */
b32
pictrix_tabulam_pingere (
                     Pictrix* pictrix,
    constans TabulaPixelorum* tabula,
                         b32  miscere);

/* Quadrum in schirmum mittere */
b32
pictrix_praesentare (
    Pictrix* pictrix);

/* Magnitudo metae in pixelis veris (post quadrum_incipere) */
vacuum
pictrix_magnitudo (
    constans Pictrix* pictrix,
                 i32* latitudo,
                 i32* altitudo);

/* Quadrum currens relegere (ANTE praesentare): pixela RGBA, linea
 * summa prima.
 *
 * Reddit: FALSUM si capacitas (in pixelis) non sufficit */
b32
pictrix_quadrum_legere (
    Pictrix* pictrix,
        i32* pixela,
        i32  capacitas,
        i32* latitudo,
        i32* altitudo);

#endif /* PICTRIX_H */
