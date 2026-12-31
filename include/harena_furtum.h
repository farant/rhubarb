/* harena_furtum.h - FURTUM: lusor ipse RAPULUM est (assecla,
 * asseclae.h) et tres res a monstris furatur
 *
 * CORVUS in angulo suo tapetum habet, tribus locis picturas trium
 * rerum. Rapulum quamque invenit, per solum trahit, in tapeto
 * relinquit.
 * Omnibus redditis corvus armarium pellit: transitus patet.
 *
 * CUSTODES domi laborant, deinde circumeunt. Rapulum VACUUM spectant
 * tantum; cum re visum petunt. Tactum rem amittit, custos eam domum
 * refert. Nemo cadit, nihil perditur: denuo temptatur.
 *
 * LATEBRAE: inter rapa horti quietum rapulum rapum est; sub mensa
 * nemo videt. Qui rem trahit non latet. In angulum corvi nemo intrat.
 *
 * PIPITUS custodes ad locum suum vocat, et a rebus suis abducit.
 *
 * MACHINAE (aspersorium, cacabus, capsa musica): ictu accenduntur,
 * custos proximus vacuus venire debet et eam sistere.
 *
 * CANTUS: fuga tenta rapulum stans cantat (cantus_virgae.h; virga
 * altitudinem ducit). Custodes omnes praeter portantem cantu capti
 * lente adveniunt, nec vident nec tangunt; post cantum paulisper
 * somniant.
 *
 * Campus ex mappa litterarum (harena_furti_campus.h). Pugna ipsa non
 * agitur: hic motus omnium fit, sola + - * / et radice.
 *
 * USUS:
 *   harena_furtum_incipere(&f, &pugna, &mores, semen, I);
 *   quoque gradu: harena_furtum_gradi(&f, &pugna, &voluntas);
 *       ictus: rem capere aut relinquere; saltus: pipire; fuga
 *       tenta: cantare
 *   finis: pugna.exitus == PUGNA_VICTA
 *
 * In descensu: harena_furtum_in_descensum_incipere, donec
 * harena_furtum_peractum (harena_descensus.h).
 */
#ifndef HARENA_FURTUM_H
#define HARENA_FURTUM_H

/* <aedilis corpus="lib/harena_furtum.c"/> */

#include "latina.h"
#include "asseclae.h"
#include "harena_furti_campus.h"
#include "harena_vorago_voces.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "sors.h"

#define FURTI_CUSTODES   IV
#define FURTI_VOCES      VI
#define FURTI_MACHINAE   II
#define FURTI_SISTENDI   CL           /* gradus dum custos sistit */
#define FURTI_SOMNII     CCXL         /* gradus post cantum */
#define FURTI_FINIS      XC           /* gradus post transitum */
#define FURTI_PRAEMIUM   X            /* glandes cuique rei */
#define FURTI_VISUS          3.5f        /* custodis, unitates */
#define FURTI_VISUS_ANGULUS  0.35f       /* cosinus anguli dimidii */
#define FURTI_VOX_CORVI  FURTI_CUSTODES    /* HarenaVox.loquens */

nomen enumeratio {
    FURTI_COCLEARE = ZEPHYRUM,
    FURTI_LUCERNA,
    FURTI_CASEUS,
    FURTI_PILLEUS,
    FURTI_TIBIALE,
    FURTI_OLLA,
    FURTI_RERUM_GENERA
} FurtiGenus;

nomen enumeratio {
    FURTI_RES_DOMI = ZEPHYRUM,
    FURTI_RES_HUMI,
    FURTI_RES_TRAHITUR,
    FURTI_RES_PORTATUR,          /* a custode, domum */
    FURTI_RES_REDDITA            /* in tapeto: iam corvi est */
} FurtiResStatus;

nomen structura {
        FurtiGenus genus;
    FurtiResStatus status;
               f32 x;
               f32 z;
               f32 domus_x;
               f32 domus_z;
               f32 locus_x;      /* in tapeto */
               f32 locus_z;
               i32 gradus;       /* in statu */
} FurtiRes;

nomen enumeratio {
    FURTI_ASPERSORIUM = ZEPHYRUM,
    FURTI_CACABUS,
    FURTI_MUSICA,
    FURTI_MACHINARUM_GENERA
} FurtiMachinaGenus;

nomen structura {
    FurtiMachinaGenus genus;
                  b32 agit;      /* accensa: donec custos sistat */
                  f32 x;
                  f32 z;
                  i32 gradus;    /* in statu */
                  i32 quiescit;  /* gradus ante usum novum */
                  i32 usus;      /* quotiens accensa */
} FurtiMachina;

nomen enumeratio {
    CUSTOS_LABORAT = ZEPHYRUM,   /* domi, rem suam spectat */
    CUSTOS_IT,
    CUSTOS_MORATUR,              /* in itinere, circumspicit */
    CUSTOS_ADVOCATUR,            /* ad machinam accensam it */
    CUSTOS_SISTIT,
    CUSTOS_QUAERIT,              /* "?": ad sonum aut locum it */
    CUSTOS_EXCLAMAT,             /* "!": ante cursum */
    CUSTOS_PETIT,
    CUSTOS_PORTAT,
    CUSTOS_AUSCULTAT,            /* cantu captus */
    CUSTOS_STUPET                /* rem abesse videt */
} CustodisOpus;

nomen structura {
             b32 adest;
             i32 creatura;       /* index in pugna */
             s32 res;            /* sua; -I: circumitor */
    CustodisOpus opus;
             i32 gradus;         /* in opere */
             i32 mora;           /* quot gradus opus duret */
             i32 iter;           /* index loci proximi */
             f32 cura;           /* 0 .. 1: quantum suspicetur */
             b32 videt;          /* rapulum, hoc gradu */
             i32 caecus;         /* gradus ex quo non vidit */
             s32 onus;           /* res quam portat aut petit; -I */
             i32 machina;        /* dum advocatur et sistit */
             b32 queritur;       /* rem suam abesse iam scit */
             i32 silet;          /* gradus ante vocem levem */
             f32 meta_x;
             f32 meta_z;
        FurtiVia via;
} FurtiCustos;

nomen enumeratio {
    FURTUM_AGITUR = ZEPHYRUM,
    FURTUM_AD_ARMARIUM,          /* corvus it */
    FURTUM_PELLIT,
    FURTUM_PATET
} FurtiPhasis;

nomen structura {
    b32 adit;
    f32 x;
    f32 z;
    f32 ante_x;
    f32 ante_z;
    b32 it;
    b32 loquitur;
    i32 gestus;                  /* gradus laetitiae residui */
} FurtiCorvus;

/* quid hoc gradu acciderit */
nomen structura {
    s32 capta;                   /* index rei aut -I */
    s32 relicta;
    s32 reddita;
    s32 domum;                   /* custos rem reposuit */
    s32 accensa;                 /* index machinae aut -I */
    s32 sistitur;
    b32 pipiit;
    b32 negatum;
    b32 tactum;
    b32 latuit;                  /* modo celatum */
    i32 dubitant;                /* vexilla custodum: "?" novum */
    i32 exclamant;               /* "!" novum */
    b32 pellitur;                /* armarium moveri coepit */
    b32 patuit;
} FurtiEventus;

nomen structura {
      FurtiCampus campus;
             Sors sors;
              i32 circuitus;     /* ab I */
     AsseclaForma forma;         /* rapuli et raporum: sola facies;
                                  * vocans post initium ponit */
              s32 profunditas;   /* solum hypogei; ZEPHYRUM: ludus
                                  * suus */
              i32 finis;         /* gradus post exitum */
      FurtiPhasis phasis;
              i32 gradus;        /* in phasi */
              i32 passus;        /* ab initio */
         FurtiRes res[FURTI_RES];
     FurtiMachina machinae[FURTI_MACHINAE];
      FurtiCustos custodes[FURTI_CUSTODES];
      FurtiCorvus corvus;
              f32 armarium;      /* 0 clausum .. 1 patet */
              s32 tenet;         /* res quae trahitur; -I */
              f32 vx;
              f32 vz;
              b32 it;            /* rapulum movetur */
              f32 passus_iter;   /* secundae gressus: pictori */
              i32 quietum;       /* gradus sine motu */
              b32 latet;
              b32 sub_mensa;
              i32 iacet;         /* gradus donec surgat */
              i32 tutum;
              i32 pipitus_mora;
              b32 prior_ictus;
              b32 prior_saltus;
              b32 prior_fuga;
              b32 cantat;        /* hoc gradu */
              f32 cantus_x;      /* virga: dextrorsum, sursum */
              f32 cantus_y;
              i32 cantus_gradus; /* cantus huius */
              i32 cantus_summa;  /* gradus omnes cantati */
              i32 tacta;         /* quotiens captum */
              i32 silentium;     /* corvi, gradus */
              i32 vox_prior;
        HarenaVox voces[FURTI_VOCES];
     FurtiEventus eventus;
         FurtiVia automati;
              i32 automati_mora;
} HarenaFurtum;

/* @circuitus ab I: ab II custos quartus circumit */
vacuum
harena_furtum_incipere (
           HarenaFurtum* f,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    i32  circuitus);

vacuum
harena_furtum_gradi (
              HarenaFurtum* f,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntas);

/* solumne furti sit: unum ex @per_sola a primo suo */
b32
harena_furti_solum_est (
    s32 per_sola,
    s32 profunditas);

/* solum hypogei: vita et potentiae lusoris manent */
vacuum
harena_furtum_in_descensum_incipere (
           HarenaFurtum* f,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas,
           AsseclaForma  forma);

b32
harena_furtum_peractum (
    constans HarenaFurtum* f);

i32
harena_furti_redditae (
    constans HarenaFurtum* f);

/* index rei quam ictus nunc caperet; -I */
s32
harena_furti_proxima (
    constans HarenaFurtum* f,
           constans Pugna* pugna);

/* index machinae quam ictus nunc accenderet; -I, etiam si res
 * propior est */
s32
harena_furti_machina_proxima (
    constans HarenaFurtum* f,
           constans Pugna* pugna);

constans character*
harena_furti_machinae_titulus (
    FurtiMachinaGenus genus);

/* Anglice, ut lusori monstretur: "ladle" */
constans character*
harena_furti_titulus (
    FurtiGenus genus);

PugnaVoluntas
harena_furtum_automaton (
      HarenaFurtum* f,
    constans Pugna* pugna);

i32
harena_furti_signatura (
    constans HarenaFurtum* f,
           constans Pugna* pugna);

#endif /* HARENA_FURTUM_H */
