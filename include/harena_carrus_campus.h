/* harena_carrus_campus.h - VIA FERRATA GENITA: cursus carri fossorii
 * ex semine et profunditate
 *
 * Carrus ipse volvitur; lusor solum salit, et quo diutius bulla tenetur
 * eo altius (HARENA_CARRUS_TENENDI_SUMMUM gradus). Via ex TRACTIBUS
 * rectis constat, inter quos lacunae sunt; in ferro SAXA iacent, supra
 * ea interdum STALACTITES pendent (saltus altus tum nocet). Lucernae
 * viam in sectiones dividunt: a proxima resurgitur. Sectiones quaedam
 * MONTES habent: ascensus et lapsus longi; una aut duae VIAM TRIPLICEM,
 * planam, quam oculus a tergo spectat (harena_semitae.h).
 *
 * CELERITAS: ferrum quodque suam petit (harena_carrus_velocitas:
 * sursum tardius, deorsum citius), carrus paulatim ad eam venit. In
 * aere celeritas non mutatur: qui e clivo salit impetum secum fert, et
 * post descensum demum tardatur.
 *
 * LEX UNA: harena_carrus_corpus_gradi et ludum et probationem movet.
 * Probatio severa est: fines ferri breviores, obstacula maiora, nulla
 * indulgentia. Ergo via probata lusori spatium relinquit, et ante
 * periculum quodque fenestra saltus latior est quam
 * HARENA_CARRUS_FENESTRA gradus.
 *
 * USUS:
 *   per varietatem ab 0: harena_carrus_campum_generare(semen, 5, v,
 *       &campus);
 *       si (harena_carrus_campum_probare(&campus, piscina)) ...
 */
#ifndef HARENA_CARRUS_CAMPUS_H
#define HARENA_CARRUS_CAMPUS_H

/* <aedilis corpus="lib/harena_carrus_campus.c"/> */

#include "harena_semitae.h"
#include "latina.h"
#include "piscina.h"

#define HARENA_CARRUS_TRACTUS     384u
#define HARENA_CARRUS_OBICES      96u
#define HARENA_CARRUS_SALTUS      96u
#define HARENA_CARRUS_STATIONES   12u
#define HARENA_CARRUS_GLANDES     144u
#define HARENA_CARRUS_SEMITAE     2u
#define HARENA_CARRUS_CORDA       5u
#define HARENA_CARRUS_FENESTRA    8u       /* gradus: 0.13 secundae */
#define HARENA_CARRUS_TENENDI_SUMMUM 46u   /* ultra: nihil additur */
#define HARENA_CARRUS_INTERVALLUM 2.5f     /* carrus alter post primum */

/* vexilla gradus */
#define HARENA_CARRUS_SALUIT      I
#define HARENA_CARRUS_DESCENDIT   II
#define HARENA_CARRUS_CECIDIT     IV
#define HARENA_CARRUS_OFFENDIT    VIII     /* corpus.obex: in quem */

nomen structura {
    f32 x_initii;
    f32 x_finis;
    f32 y_initii;
    f32 y_finis;
    b32 liber_initio;         /* lacuna ante */
    b32 liber_fine;           /* lacuna post */
} HarenaCarrusTractus;

nomen enumeratio {
    HARENA_OBEX_SAXUM = ZEPHYRUM,
    HARENA_OBEX_STALACTITES
} HarenaObexGenus;

nomen structura {
    HarenaObexGenus genus;
                f32 x;        /* medium */
                f32 y;        /* saxum: ferrum; stalactites: cuspis */
                f32 latitudo;
                f32 altitudo; /* saxi solius */
} HarenaCarrusObex;

/* saltus viae probatae: ubi, et quot gradus bulla tenenda */
nomen structura {
    f32 x;
    i32 tenendi;
} HarenaCarrusSaltus;

nomen structura {
    f32 x;
    f32 y;
    f32 z;                    /* in via triplici sola */
} HarenaCarrusLocus;

nomen structura {
    HarenaCarrusTractus tractus[HARENA_CARRUS_TRACTUS];
                    i32 tractuum;
       HarenaCarrusObex obices[HARENA_CARRUS_OBICES];
                    i32 obicum;
      HarenaCarrusLocus stationes[HARENA_CARRUS_STATIONES];
                    i32 stationum;
          HarenaSemitae semitae[HARENA_CARRUS_SEMITAE];
                    i32 semitarum;
                    f32 celeritas;      /* in plano; per secundam */
                    f32 finis_x;
                    b32 plenus;         /* tabulae exceduntur: vitium */
    /* haec probatio scribit */
     HarenaCarrusSaltus saltus[HARENA_CARRUS_SALTUS];
                    i32 saltuum;
      HarenaCarrusLocus glandes[HARENA_CARRUS_GLANDES];
                    i32 glandium;
      HarenaCarrusLocus corda[HARENA_CARRUS_CORDA];   /* ubi esse
                                                       * possint */
                    i32 cordium;
                    i32 fenestra;       /* angustissima, gradus */
} HarenaCarrusCampus;

nomen structura {
    f32 x;
    f32 y;                    /* rotae in ferro */
    f32 vy;
    f32 velocitas;            /* dextrorsum, per secundam */
    b32 in_ferro;
    b32 saltus_prior;
    b32 levat;                /* bulla adhuc tenta, sursum */
    i32 petitio;              /* saltus paulo ante terram petitus */
    i32 mora;                 /* paulo post finem ferri adhuc licet */
    i32 tenti;                /* gradus a saltu: automaton */
    f32 libra;                /* ferri ultimi */
    f32 clivi_vy;             /* motus eius sursum: volatus eum fert */
    i32 tractus;              /* indices: numquam retro */
    i32 obex_primus;
    i32 obex;                 /* offensus */
} HarenaCarrusCorpus;

/* @varietas: via alia ex semine eodem */
vacuum
harena_carrus_campum_generare (
                   i64  semen,
                   s32  profunditas,
                   i32  varietas,
    HarenaCarrusCampus* campus);

/* viam quaerit, ab initio et ab omni lucerna, pro carro utroque; saltus
 * et glandes (in arcu saltuum) et loca cordium scribit: in summo saltu
 * altissimo, et in via divisa quae gravissima est post impedimenta.
 *  @piscina: vocans vacat */
b32
harena_carrus_campum_probare (
    HarenaCarrusCampus* campus,
               Piscina* piscina);

/* altitudo ferri. @margo: fines liberi tanto breviores. @tractus:
 * index unde quaeritur, promovetur. FALSUM: ferrum deest */
b32
harena_carrus_libra (
    constans HarenaCarrusCampus* campus,
                            f32  x,
                            f32  margo,
                            i32* tractus,
                            f32* y);

/* via triplex ad @x, aut NIHIL */
constans HarenaSemitae*
harena_carrus_semitae (
    constans HarenaCarrusCampus* campus,
                            f32  x);

/* celeritas quam ferrum ad @x petit; @tractus ut in
 * harena_carrus_libra */
f32
harena_carrus_velocitas (
    constans HarenaCarrusCampus* campus,
                            f32  x,
                            i32* tractus);

/* carrus in ferro ad @x. FALSUM: ferrum ibi deest */
b32
harena_carrus_corpus_ponere (
    constans HarenaCarrusCampus* campus,
                            f32  x,
             HarenaCarrusCorpus* corpus);

/* gradus unus (PUGNA_DT). @severum: probationi. @impetus: I solitus,
 * minus: tardius volvitur. Redde: vexilla */
i32
harena_carrus_corpus_gradi (
    constans HarenaCarrusCampus* campus,
             HarenaCarrusCorpus* corpus,
                            b32  saltus,
                            b32  severum,
                            f32  impetus);

/* via probata: tenendane bulla nunc sit. In via triplici: vide
 * harena_semitarum_automaton */
b32
harena_carrus_corporis_automaton (
    constans HarenaCarrusCampus* campus,
    constans HarenaCarrusCorpus* corpus);

#endif /* HARENA_CARRUS_CAMPUS_H */
