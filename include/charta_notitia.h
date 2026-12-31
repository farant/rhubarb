/*
 * charta_notitia.h - quid viator de insula noverit: reticulum
 * quadratorum, quod in plagula servari potest
 *
 * Quadratum quodque: ignotum, procul conspectum, visum, aut visum cum
 * opere hominum ibi invento (castellum, castra, antrum). Opus per
 * LOCUM suum notum est, non per indicem: si mundus postea opus addit
 * aut movet, servatum vetus nihil falsi dicit.
 *
 * MEMORIA est notitia compressa (IV quadrata per octetum) cum mundo
 * suo, in structuras servandas inserenda. LINEA: litterae a b c d pro
 * gradibus 0 .. 3, numerus ante litteram quotiens iteretur.
 *
 * PURUM: nihil de charta, de terra, de plagulis scit.
 */

#ifndef CHARTA_NOTITIA_H
#define CHARTA_NOTITIA_H
/* <aedilis corpus="lib/charta_notitia.c"/> */

#include "latina.h"
#include "chorda.h"

#define CHARTA_NOTITIAE_LATUS     136    /* quadrata per latus insulae */
#define CHARTA_NOTITIAE_QUADRATA  \
    (CHARTA_NOTITIAE_LATUS * CHARTA_NOTITIAE_LATUS)
#define CHARTA_MEMORIAE_OCTETI    (CHARTA_NOTITIAE_QUADRATA / 4)
/* linea longissima, cum fine */
#define CHARTA_MEMORIAE_LITTERAE  (CHARTA_NOTITIAE_QUADRATA + 64)

nomen enumeratio {
    CHARTA_IGNOTUM = ZEPHYRUM,
    CHARTA_CONSPECTUM,
    CHARTA_VISUM,
    CHARTA_INVENTUM
} ChartaNotitiaeGradus;

/* structura plana: transcribitur in ingressum operis */
nomen structura {
    i8 quadrata[CHARTA_NOTITIAE_QUADRATA];
} ChartaNotitia;

nomen structura {
    s32 notus;       /* ZEPHYRUM: nihil servatum, cetera nihil valent */
    s32 terrenum;    /* semen mundi */
    s32 orbis;       /* insula (stelae_orbis_clavis) */
     i8 bini[CHARTA_MEMORIAE_OCTETI];
} ChartaMemoria;

vacuum
charta_notitiam_vacare (
    ChartaNotitia* notitia);

vacuum
charta_memoriam_condere (
             ChartaMemoria* m,
    constans ChartaNotitia* notitia,
                       s32  terrenum,
                       s32  orbis);

/* FALSUM (et @notitia vacua): nihil servatum, aut mundi alterius */
b32
charta_memoriam_reddere (
    constans ChartaMemoria* m,
                       s32  terrenum,
                       s32  orbis,
             ChartaNotitia* notitia);

/* @linea: CHARTA_MEMORIAE_LITTERAE; sine notis vacua */
vacuum
charta_memoriam_scribere (
    constans ChartaMemoria* m,
                 character* linea);

/* linea vacua, laesa aut versionis alterius: @m vacuum, FALSUM */
b32
charta_memoriam_legere (
    ChartaMemoria* m,
           chorda  linea);

#endif /* CHARTA_NOTITIA_H */
