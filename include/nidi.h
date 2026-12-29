/*
 * nidi.h - NIDI: ubi hostes mundi domi sint (limaces primae)
 *
 * SEDES EX SEMINE: mundus in cellas quadratas dividitur (mores.latus);
 * cella quaeque nidum habet aut non, loco et numero ex semine et
 * cella sola. Vocans iudicat an locus aptus sit (NidiLocusAptus).
 * Semen idem, nidi eidem eisdem locis, quocumque ordine rogentur.
 *
 * NIDUS VASTATUS (omnes hostes eius victi) per mores.mora secundas
 * absens est, deinde redit. Vocans curet ne coram persona redeat:
 * nidi_quaerere propiores quam 'propior' omittit.
 *
 * Bibliotheca hostes ipsos nescit: nec movet nec numerat. Purum est;
 * memoriam non poscit.
 */

#ifndef NIDI_H
#define NIDI_H

/* <aedilis corpus="lib/nidi.c"/> */

#include "latina.h"

/* nidi vastati quorum meminit; pleno, vetustissimus redit */
#define NIDI_VASTATI  LXIV

nomen structura {
    f32 latus;       /* cellae, unitates */
    f32 pars;        /* 0 .. 1: quota pars cellarum nidum temptet */
    i32 minima;      /* hostes in nido */
    i32 maxima;
    f32 mora;        /* secundae donec vastatus redit */
} NidiMores;

nomen structura {
    s32 cella_x;     /* clavis nidi */
    s32 cella_z;
    f32 x;
    f32 z;
    i32 numerus;     /* hostes */
    f32 distantia;   /* a puncto rogato */
} Nidus;

nomen structura {
    s32 cella_x;
    s32 cella_z;
    f32 restat;      /* secundae; 0: locus vacuus */
} NidusVastatus;

nomen structura {
        NidiMores mores;
              i64 semen;
    NidusVastatus vastati[NIDI_VASTATI];
} Nidi;

/* VERUM si nidus in (x, z) esse potest */
nomen b32 (*NidiLocusAptus) (
    vacuum* contextus,
       f32  x,
       f32  z);

/* mores limacum */
NidiMores
nidi_mores_limacum (vacuum);

/* @mores: NIHIL = limacum. Valores extra fines coguntur */
vacuum
nidi_incipere (
                  Nidi* n,
                   i64  semen,
    constans NidiMores* mores);

/* tempus vastatorum promovere */
vacuum
nidi_gradi (
    Nidi* n,
     f32  dt);

/*
 * nidi_quaerere - nidi non vastati in anulo circa (x, z), proximus
 * primus
 *
 * @propior, @ulterior: distantiae; 0 et R = discus totus
 * @aptus: NIHIL = ubique
 *
 * Redde: numerus scriptorum; si plures sunt quam 'capacitas',
 * proximi manent
 */
i32
nidi_quaerere (
    constans Nidi* n,
              f32  x,
              f32  z,
              f32  propior,
              f32  ulterior,
   NidiLocusAptus  aptus,
           vacuum* contextus,
            Nidus* exitus,
              i32  capacitas);

/* nidus cellae vastatus est; iterum vocatus moram renovat */
vacuum
nidi_vastare (
    Nidi* n,
     s32  cella_x,
     s32  cella_z);

b32
nidi_vastatus (
    constans Nidi* n,
              s32  cella_x,
              s32  cella_z);

#endif /* NIDI_H */
