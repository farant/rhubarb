/* harena_bellum_campus.h - CAMPUS SOLI BELLI ex semine: tramites tres,
 * rupes inter eos, turres, area media, porta scalarum
 *
 * Iter lusoris: a sinistra (x minimo) ad dextram. Turba contra venit.
 *
 *   castra | tres tramites | AREA cum signo | repagulum | tres
 *   tramites | nidi et scala
 *
 * Mensurae in unitatibus mundi, medium areae in origine. Rupes partes
 * modulares sunt (PARS_MOLES, partes_forma.h): summum planum, super id
 * turris stat et lusor salire potest.
 */
#ifndef HARENA_BELLUM_CAMPUS_H
#define HARENA_BELLUM_CAMPUS_H

/* <aedilis corpus="lib/harena_bellum_campus.c"/> */

#include "latina.h"
#include "trames.h"
#include "turres.h"

#define HARENA_BELLI_LONGUM     36.0f    /* dimidium, x */
#define HARENA_BELLI_LATUM      15.0f    /* dimidium, z */
#define HARENA_BELLI_TRAMITES   III
#define HARENA_BELLI_RUPES      VIII
#define HARENA_BELLI_ORNATUS    XXXII
#define HARENA_RUPIS_LONGA      24       /* quartae */
#define HARENA_RUPIS_LATA       9        /* quartae */
#define HARENA_RUPIS_ALTA       5        /* quartae */
#define HARENA_BELLI_NIDUS      33.0f    /* x */
#define HARENA_BELLI_INITIUM    (-34.0f) /* x lusoris */
#define HARENA_BELLI_REPAGULUM  9.5f     /* x */
#define HARENA_BELLI_SCALA      34.6f    /* x */
#define HARENA_BELLI_AREA       7.5f     /* radius spatii defendendi */
#define HARENA_SIGNI_RADIUS     0.9f

nomen structura {
    f32 x;                       /* medium */
    f32 z;
    i32 varietas;
} HarenaRupes;

nomen structura {
    TurrisGenus genus;
            b32 vigil;
            f32 x;
            f32 y;
            f32 z;
} HarenaBellumTurris;

nomen structura {
    f32 x;
    f32 z;
    i32 varietas;                /* pictor formam eligit */
} HarenaBellumOrnatus;

nomen structura {
                 Trames tramites[HARENA_BELLI_TRAMITES];
            HarenaRupes rupes[HARENA_BELLI_RUPES];
     HarenaBellumTurris turres[TURRES_MAXIMAE];
                    i32 turrium;
    HarenaBellumOrnatus ornatus[HARENA_BELLI_ORNATUS];
                    i32 ornatuum;
                    f32 scala_z;
} HarenaBellumCampus;

/* idem semen et profunditas: idem campus */
vacuum
harena_bellum_campum_generare (
                   i64  semen,
                   s32  profunditas,
    HarenaBellumCampus* campus);

#endif /* HARENA_BELLUM_CAMPUS_H */
