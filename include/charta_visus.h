/*
 * charta_visus.h - charta insulae in schirmo: patet, trahitur,
 * propius et longius spectatur
 *
 * Quae charta_viva pinxit hic in machinam feruntur (paucae tesserae
 * per quadrum) et super scaenam finitam ponuntur. Charta tota ex
 * strato 0 est; propius spectanti stratum propius petitur et super
 * prius lente apparet. Quod nondum pictum est papyrus vacua manet.
 *
 * MANUS: baculus aut W A S D et sagittae movent, mus trahit; trahentia
 * (LT, RT), crux sursum et deorsum, + et -, rotula magnitudinem mutant;
 * DIGITUS unus trahit, duo magnitudinem mutant et simul trahunt;
 * A aut spatium ad viatorem redit; B, Esc, M, bulla "view" claudunt.
 *
 * MUNDUS interim stare debet (vocans curat).
 *
 * USUS:
 *   charta_visum_ligare(&v, piscina, pictrix, fons_litterarum);
 *   charta_visum_aperire(&v);
 *   eventu et notitia quaque: charta_visus_eventum, charta_visus_notitia
 *   quoque quadro: charta_visum_agere(&v, viva, ms);
 *   post scaenam: charta_visum_pingere(&v, viva, latitudo, altitudo);
 *   charta_visum_solvere(&v);                   ANTE pictricem
 */

#ifndef CHARTA_VISUS_H
#define CHARTA_VISUS_H
/* <aedilis corpus="lib/charta_visus.c"/> */

#include "latina.h"
#include "charta_viva.h"
#include "eventus.h"
#include "imagines_schirmi.h"
#include "ligamina.h"
#include "moderamen.h"
#include "pictrix.h"
#include "piscina.h"
#include "tituli_schirmi.h"

#define CHARTA_VISUS_PLAGAE     XVI    /* directiones signi viatoris */
#define CHARTA_VISUS_SUBTILITATES III  /* D, CCLVI, CXXVIII pixela */
#define CHARTA_VISUS_MONITA     IV
#define CHARTA_VISUS_DIGITI     II

nomen structura {
    PictrixTextura textura[CHARTA_VISUS_SUBTILITATES];
               b32 parata;
               i32 aetas;
               f32 apparitio;      /* 0 .. 1 */
} ChartaVisusTessera;

nomen structura {
    b32 tentus;
    s32 indicator;
    f32 x;
    f32 y;
} ChartaVisusDigitus;

nomen structura {
                 b32  ligatus;
                 b32  patet;
                 f32  apertio;         /* 0 clausa .. 1 tota */
             Piscina* quadri;
             Pictrix* pictrix;
     ImaginesSchirmi  imagines;
       TituliSchirmi  tituli;
      TitulusSchirmi  monita[CHARTA_VISUS_MONITA];
            Ligamina  ligamina;
  ChartaVisusTessera* tesserae[II];
      PictrixTextura  viator[CHARTA_VISUS_PLAGAE];
                 b32  viatoris[CHARTA_VISUS_PLAGAE];
    /* visus: medium in partibus lateris, scala I = charta tota */
                 f32 medium_x;
                 f32 medium_y;
                 f32 scala;
                 f32 petita;
                 f32 ancora_x;        /* pixela: quod ibi est manet */
                 f32 ancora_y;
                 b32 propinqua;       /* stratum propius petitur */
                 f32 propinquitas;    /* 0 .. 1 */
    /* mus */
                 b32 trahitur;
                 s32 mus_x;
                 s32 mus_y;
                 b32 per_moderamen;
  ChartaVisusDigitus digiti[CHARTA_VISUS_DIGITI];
                 b32 per_digitum;
    /* viator */
                 b32 notus;
                 f32 viator_x;        /* mundi */
                 f32 viator_z;
                 f32 gyrus;
                 b32 ad_viatorem;     /* medium lente eo it */
                 i32 latitudo;
                 i32 altitudo;
                 s64 tempus;
} ChartaVisus;

/* FALSUM: machina aut fons litterarum negat; charta non patebit.
 * @pictrix NIHIL: moderatio sola, nihil pingitur (probationes) */
b32
charta_visum_ligare (
           ChartaVisus* v,
               Piscina* piscina,
               Pictrix* pictrix,
    constans character* fons);

/* bis vocari licet */
vacuum
charta_visum_solvere (
    ChartaVisus* v);

/* post pictrix_restituere: visus idem manet, tesserae denuo mittuntur.
 * FALSUM: charta non iam patebit */
b32
charta_visum_restituere (
    ChartaVisus* v);

b32
charta_visum_aperire (
    ChartaVisus* v);

vacuum
charta_visum_claudere (
    ChartaVisus* v);

vacuum
charta_visus_eventum (
         ChartaVisus* v,
    constans Eventus* e);

vacuum
charta_visus_notitia (
                   ChartaVisus* v,
     constans ModeramenNotitia* notitia);

/* ubi viator stet et quo spectet (gradus; 0: septentriones) */
vacuum
charta_visum_viatoris_ponere (
    ChartaVisus* v,
            f32  x,
            f32  z,
            f32  gyrus);

/* moderatio et tesserae petitae. Redde: VERUM si quadrum pingendum */
b32
charta_visum_agere (
    ChartaVisus* v,
     ChartaViva* viva,
            s64  ms);

/* in metam totam. @viva NIHIL licet: papyrus vacua */
vacuum
charta_visum_pingere (
            ChartaVisus* v,
    constans ChartaViva* viva,
                    i32  latitudo,
                    i32  altitudo);

#endif /* CHARTA_VISUS_H */
