/* harena_sonus.h - SONI harenae: ex eventibus pugnae
 *
 * Soni omnes generati sunt (sonus_brevis.h); plagula
 * soni/harena_<titulus>.wav, si in bibliotheca rerum adest, praevalet.
 */
#ifndef HARENA_SONUS_H
#define HARENA_SONUS_H

/* <aedilis corpus="lib/harena_sonus.c"/> */

#include "latina.h"
#include "cantus_virgae.h"
#include "bibliotheca_rerum.h"
#include "gigas.h"
#include "gigas_sonus.h"
#include "piscina.h"
#include "pugna.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "sonus_musicus.h"
#include "sonus_perpetuus.h"

#define HARENA_SONUS_ILLISUS_VARIAE  III
#define HARENA_SONUS_SCALAE          XVI
#define HARENA_SONUS_ALIAE           II     /* formae praeter primam */

#define HARENA_SONI  XXIV              /* index: genus eventus, plus
                                      * ictus tertius */

/* quae pugna ipsa non nuntiat */
nomen enumeratio {
    HARENA_SONUS_NUMMUS = ZEPHYRUM,
    HARENA_SONUS_EMPTIO,
    HARENA_SONUS_NEGAT,              /* emi non potuit */
    HARENA_SONUS_SANAT,              /* assecla ducem */
    HARENA_SONUS_VORAT,              /* foramen rem parvam */
    HARENA_SONUS_VORAT_MAGNUM,
    HARENA_SONUS_ASPERGO,            /* aliquis in aquam cecidit */
    HARENA_SONUS_IACTUS,
    HARENA_SONUS_RUMPITUR,           /* glans iacta */
    HARENA_SONUS_RESILIT,
    HARENA_SONUS_GERMINAT,
    HARENA_SONUS_RIGET,              /* frigus */
    HARENA_SONUS_FRANGITUR,
    HARENA_SONUS_SOLVITUR,
    HARENA_SONUS_GLACIES,
    HARENA_SONUS_ACCENDITUR,         /* ignis */
    HARENA_SONUS_EXSTINGUITUR,
    HARENA_SONUS_VAPOR,
    HARENA_SONUS_FLAGRAT,
    HARENA_SONUS_FULMEN,
    HARENA_SONUS_STRIDOR,            /* valva aperitur */
    HARENA_SONUS_VALVA,              /* valva percussa */
    HARENA_SONUS_IUNCTURA,           /* rota iuncturam ferri transit */
    HARENA_SONUS_ARCUS,              /* sagitta mittitur */
    HARENA_SONUS_FIGITUR,            /* hostis muro affixus */
    HARENA_SONI_RERUM
} HarenaSonusRei;

nomen structura {
        SonusAmbiens* ambiens;      /* proprius aut ludi alius */
        SonusAmbiens  proprius;
         SonusBrevis  breves[HARENA_SONI];
         SonusBrevis  rerum[HARENA_SONI_RERUM];
    /* telorum: formae ceterae eiusdem soni, et quando iteretur */
         SonusBrevis formae[HARENA_SONI_RERUM][HARENA_SONUS_ALIAE];
                 i32 vicis[HARENA_SONI_RERUM];
                 s64 licet[HARENA_SONI_RERUM];
      SonusConcursus telorum;
          GigasSonus gigantis;
    BibliothecaRerum bibliotheca;
                 f32 aqua;           /* 0 .. 1: rivus in fundo */
      SonusPerpetuus rotae;          /* in ferro volvuntur */
                 f32 rotarum_vis[PUGNA_ATHLETAE];
                 f32 rotarum_x[PUGNA_ATHLETAE];
                 i32 volatus[PUGNA_ATHLETAE];     /* gradus in aere */
         /* carrus in ferrum recidit: formae tres, una eligitur */
         SonusBrevis illisus[HARENA_SONUS_ILLISUS_VARIAE];
                 i32 illisus_electus;
         SonusBrevis scala[HARENA_SONUS_SCALAE];
        SonusMusicus musica;
        CantusVirgae cantus;
} HarenaSonus;

/* @res: radix bibliothecae aut NIHIL. @volumen 0 .. 1. Structura suo
 * loco maneat. FALSUM: tacet */
b32
harena_sonum_aperire (
            HarenaSonus* s,
                Piscina* piscina,
     constans character* res,
                    f32  volumen);

/* soni soli, in exitu ludi alius iam aperto: is ipse eum curat et
 * claudit. FALSUM: tacet */
b32
harena_sonum_in_alieno (
     HarenaSonus* s,
    SonusAmbiens* alienus);

/* post gradum quemque: eventus eius sonant */
vacuum
harena_sonum_gradui (
       HarenaSonus* s,
    constans Pugna* pugna);

vacuum
harena_sonum_rei (
       HarenaSonus* s,
    HarenaSonusRei  res);

/* notae catenae ascendentes: @gradus a ZEPHYRUM; ultra summam octava
 * summa iteratur */
vacuum
harena_sonum_scalae (
    HarenaSonus* s,
            i32  gradus);

/* idem ex eventibus gigantis, ubi is adest */
vacuum
harena_sonum_gigantis (
       HarenaSonus* s,
    constans Gigas* gigas);

/* quantum aqua currens in fundo audiatur, 0 .. 1; lenitur */
vacuum
harena_sonum_aquae (
    HarenaSonus* s,
            f32  pars);

/* carrus @lusor-is hoc gradu: medium eius ad @x; @vis 0 .. 1 quam
 * celeriter rotae in ferro volvantur (0: in aere, stat, abest).
 * Volvuntur, iuncturas ferri transeunt, in ferrum recidunt */
vacuum
harena_sonum_rotarum (
    HarenaSonus* s,
            i32  lusor,
            f32  x,
            f32  vis);

/* quoque gradu dum locus cantum admittit: lusor virga cantat
 * (cantus_virgae.h). Qui dicere desinit, tacet */
vacuum
harena_sonum_cantus (
    HarenaSonus* s,
            b32  sonat,
            f32  dextrorsum,
            f32  sursum);

/* I .. III: quo sono carrus in ferrum recidat, ex moribus
 * (HarenaMores.carri_illisus); alius in proximum finem coercetur */
vacuum
harena_sonum_illisus_eligere (
    HarenaSonus* s,
            s32  forma);

/* quoque gradu: carmen loci (harena_musica.h), NIHIL: nullum;
 * @transitus: ms quibus prius evanescit */
vacuum
harena_sonum_musicae (
           HarenaSonus* s,
    constans character* titulus,
                   s64  transitus);

/* 0 .. 1, ex moribus (HarenaMores.musica) */
vacuum
harena_sonum_musicae_lucrum (
    HarenaSonus* s,
            f32  lucrum);

/* quoque quadro POST curam exitus alieni: musica et rotae. Exitus
 * proprius: harena_sonum_curare et haec facit */
vacuum
harena_sonum_fovere (
    HarenaSonus* s,
            s64  ms);

/* locus relinquitur, exitus alienus manet: musica statim desinit */
vacuum
harena_sonum_sistere (
    HarenaSonus* s);

/* quoque quadro */
vacuum
harena_sonum_curare (
    HarenaSonus* s,
            s64  ms);

vacuum
harena_sonum_claudere (
    HarenaSonus* s);

#endif /* HARENA_SONUS_H */
