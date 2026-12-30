/*
 * strues.h - STRUES: strata petrae iacentia, dura et mollia, et vultus
 * quem rupes ex eis accipit (documentum Frani "Tuff asset generation",
 * sectio 3; idem arenario lapidi serviet)
 *
 * Quodque stratum altitudinem et duritiem suam ubique tenet (1.3):
 * strues ergo MUNDI est, non rei. Eadem strues omnibus rupibus unius
 * regionis datur; semen rei nihil in ea mutat.
 *
 * FRONS strati quam longe foras (a crista summa) stet: petra dura fere
 * recta stat, mollis in clivum recedit; ubi stratum durum super molle
 * iacet, molle sub eo cavatur (5.2.1) et durum prominet.
 *
 * Strata ab imo numerantur (0 = pes). Mensurae in unitatibus vocantis.
 */

#ifndef STRUES_H
#define STRUES_H

/* <aedilis corpus="lib/strues.c"/> */

#include "latina.h"

#define STRUES_STRATA_MAXIMA  VI

/* infra hanc duritiem stratum MOLLE est: iuncturae in eo moriuntur
 * (3.3.3) */
#define STRUES_DURITIES_DURI  0.45f

nomen structura {
    f32 imum;
    f32 summum;
    f32 durities;   /* 3.1.3, ad pedem strati, [0, 1] */
    f32 mutatio;    /* 3.1.4, a pede ad summum strati */
    f32 frons;      /* foras, ad summum strati */
    f32 cavum;      /* 5.2.1, quantum sub superiore recedit */
} StruesStratum;

nomen structura {
    StruesStratum strata[STRUES_STRATA_MAXIMA];
              i32 numerus;
} Strues;

/*
 * strues_alternare - strata dura et mollia alterna, durum summum
 *
 * @numerus: I murus unus, II pileus super molle, III .. VI gradus
 * @pars_mollis: pars altitudinis quam mollia tenent
 * @cavum: quam alte molle sub duro cavetur, cum differentia
 *     duritiei plena est
 *
 * Crassitudines paulum inaequales, ex indice strati solo. Frontes
 * quoque computantur.
 *
 * Redde: FALSUM si strues NIHIL, altitudo non positiva aut numerus
 * extra I .. STRUES_STRATA_MAXIMA
 */
b32
strues_alternare (
    Strues* strues,
       f32  altitudo,
       i32  numerus,
       f32  pars_mollis,
       f32  durities,
       f32  durities_mollis,
       f32  mutatio,
       f32  cavum);

/* index strati ad altitudinem y (infra pedem 0, supra summum
 * ultimum); -I si strues NIHIL aut vacua */
s32
strues_stratum (
    constans Strues* strues,
                f32  y);

/* durities strati ad altitudinem y (in stratum coactam), [0, 1];
 * argumenta prava: 0 */
f32
strues_durities (
    constans Strues* strues,
                s32  index,
                f32  y);

/* declivitas petrae: quantum foras per unitatem descensus */
f32
strues_declivitas (
    f32 durities);

/* quam longe foras a crista frons strati ad altitudinem y (in stratum
 * coactam) stet; argumenta prava: 0 */
f32
strues_frons (
    constans Strues* strues,
                s32  index,
                f32  y);

#endif /* STRUES_H */
