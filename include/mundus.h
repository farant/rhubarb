/*
 * mundus.h - mundus: corpora in solo, gradu temporis promota
 *
 * Status mundi parvi (project-specs/mundus-spec.md IV.4): locus unus
 * (tabula gressus, mundus_solum.h) et corpora. Corpus locum in solo,
 * faciem et INTENTUM habet: directionem in quam ambulare vult, aut
 * nullam. mundus_gradi omnia corpora spatio temporis promovet.
 *
 * Mundus nescit QUIS intentum ponat: latus ex clavibus (persona
 * lusoris), postea ratio vagandi (bestiae). Nec pixela nec claves nec
 * horologium novit - numeris solis probatur.
 *
 * REGULAE GRADUS
 *   - dt cogitur ad [0, MUNDUS_GRADUS_MAXIMUS]: mora longa corpus non
 *     transfert.
 *   - Intentum normalizatur: obliquum non celerius quam rectum.
 *   - Motus in particulas MUNDUS_PASSUS dividitur; particula tota
 *     temptatur, deinde secundum x solum, deinde secundum z solum
 *     (corpus secundum parietem labitur).
 *   - Facies ad intentum vertitur via breviore, MUNDUS_VERSURA gradus
 *     per secundam, etiam dum corpus obstructum est.
 *   - Corpora inter se non obstant (gradus hic).
 *
 * CURSUS (impetus, 'currere_vult'): corpus celerius it et aliter
 * regitur.
 *   - Directio motus est FACIES, non intentum; intentum faciem
 *     tantum vertit, MUNDUS_VERSURA_CURSUS gradus per secundam
 *     (arcus lati). Sine intento corpus recta pergit.
 *   - Celeritas a MUNDUS_CELERITAS ad MUNDUS_CELERITAS_CURSUS
 *     crescit (MUNDUS_CURSUS_ACCELERATIO per secundam).
 *   - Particula quae tota ire non potuit (labitur aut sistit)
 *     celeritatem ad MUNDUS_CELERITAS reducit: obstaculum impetum
 *     frangit.
 *   - Cursu dimisso celeritas decrescit (MUNDUS_CURSUS_RETARDATIO);
 *     dum supra MUNDUS_CELERITAS manet corpus adhuc secundum faciem
 *     it; deinde ambulat (si intendit) aut stat.
 *
 * AQUA (solum cum fundis: aqua natabilis; sine fundis aqua murus):
 *   - VADUM: cella gressibilis sub superficie. Corpus in fundo
 *     ambulat; ubi aqua MUNDUS_VADI_LIMEN supra pedes est, celeritate
 *     MUNDUS_CELERITAS_VADI; cursus ibi valet, sed summa eius
 *     MUNDUS_CELERITAS_CURSUS_VADI est.
 *   - NATATIO: centrum in cella AQUA, corpus non in aere. Pedes
 *     MUNDUS_NATANDI_PROFUNDUM sub superficie (aut in fundo); celeritas
 *     MUNDUS_CELERITAS_NATANDI secundum intentum, sine cursu; status
 *     NATAT aut FLUITAT. Locus natanti patet secundum
 *     mundus_solum_natandi (litus humile exitus est; ripa alta et
 *     solida obstant).
 *   - Saltus ex superficie MUNDUS_SALTUS_AQUAE (altitudo 1.2); corpus
 *     in aquam et super eam salire potest, et in ea sine statu
 *     DESCENDIT descendit.
 *
 * ICTUS ('icere_vult', semel consumitur): impetus brevis.
 *   - Corpus MUNDUS_ICTUS_TEMPUS secundas secundum FACIEM fertur,
 *     celeritate MUNDUS_ICTUS_CELERITAS (12.5 unitates), in solo aut in
 *     aere; intentum eum non flectit. In aere gravitas quiescit
 *     (corpus planum fertur) et celeritas sursum nulla fit; post
 *     ictum corpus cadit. Saltum aeris nec consumit nec reddit.
 *   - COPIA: corpus MUNDUS_ICTUS_COPIA ictus paratos habet
 *     ('ictus_copia', numerus fractus); ictus unum consumit. Sine
 *     ictu integro parato petitio perit. Copia reficitur, unus ictus
 *     per MUNDUS_ICTUS_REFECTIO secundas, postquam MUNDUS_ICTUS_MORA
 *     ab ictu ultimo incepto transiit ('ictus_quies' secundas ab eo
 *     numerat). OTIUM: post MUNDUS_ICTUS_OTIUM secundas sine ictu
 *     novo refectio celerior fit (unus per
 *     MUNDUS_ICTUS_REFECTIO_OTII): qui ictus continuat tarde
 *     reficitur, qui paulum quiescit cito plenus est.
 *   - Obstaculum (paries, arbor, ripa) ictum finit ubi corpus gradu
 *     minus quam dimidium itineris sui fecit; qui obstaculum
 *     stringit et labitur pergit. Aqua alta quoque ictum finit
 *     (natans icere non potest). Bulla tenta aut dimissa nihil
 *     mutat: ictus semper totus est. Ictus novus ante finem
 *     prioris non incipit; saltus petitus post ictum fit.
 *   - Status ICIT dum ictus currit.
 *
 * SALTUS ('salire_vult', semel consumitur):
 *   - In solo: corpus statim surgit, MUNDUS_SALTUS_CELERITAS sursum;
 *     gravitas MUNDUS_GRAVITAS (altitudo saltus 2.4, tempus 0.73 s).
 *     Curva exacta est quovis gradu temporis.
 *   - ALTITUDO ex bulla tenta: dum 'saltum_dimisit' VERUM est et
 *     corpus surgit, celeritas sursum ad MUNDUS_SALTUS_BREVIS
 *     praeciditur. Ictus brevis saltum parvum dat, bulla tenta plenum.
 *   - AUCTUS (corpus.auctus, vocans ponit): saltus altior, saltus in
 *     aere plures, cursus celerior, ictus plures. Omnia 0: mos solitus.
 *   - In aere: saltus ALTER semel licet (MUNDUS_SALTUS_AERIS); solum
 *     tactum eum reddit. Status VOLVIT MUNDUS_VOLUTIO secundas manet
 *     (etiam cadens), ut volutio tota pingatur.
 *   - In aere corpus ut in solo regitur (intentum aut cursus), sed
 *     locus patere debet (mundus_solum_patet): solum humilius non
 *     obstat, solum altius quam pedes plus gradu obstat, aqua
 *     obstat; SOLIDUM (saxum, truncus) obstat nisi summum eius sub
 *     pedibus est - saxum humile transilitur, et corpus in summo eius
 *     descendere, stare et inde ambulare aut salire potest. Corpus
 *     quod iam in loco non patenti est (iuxta parietem cadens)
 *     tamen exire potest.
 *   - Corpus descendit ubi pedes solum sub centro attingunt.
 *   - MARGO: particula quae in solo ire non potest sed in aere patet
 *     et humilior est fit: corpus de margine CADIT (non iam sistit).
 *
 * SCANSIO (murus scandibilis: mundus_solum_murus):
 *   - PREHENSIO: corpus ('scandere_potest') in aere quod NON
 *     surgit, bulla saltus TENTA
 *     ('saltum_dimisit' FALSUM), versus murum intendens, murum
 *     prehendit ('scandit' VERUM). Saltus plenus qui crepidinem
 *     superat in ea descendit; qui non superat in prehensionem
 *     transit. Facies ad murum vertitur; saltus aeris redditur.
 *     Status PREHENDIT MUNDUS_PREHENSIO secundas (sine motu).
 *   - Dum scandit: intentum VERSUS murum = sursum, A muro = deorsum
 *     (MUNDUS_SCANSIO_CELERITAS, status SCANDIT; 'celeritas_y'
 *     celeritatem scandendi fert); secundum murum = repit
 *     (MUNDUS_SCANSIO_LATERIS, status REPIT_DEXTRA aut
 *     REPIT_SINISTRA, dextra corporis muro obversi); pars maior
 *     vincit. Sine intento PENDET. Pedes non supra summum muri minus
 *     MUNDUS_MANUS ascendunt (manus in margine).
 *   - 'prosilire_vult' (semel consumitur): corpus MUNDUS_PROSILITIO
 *     unitates sursum fertur MUNDUS_PROSILITIO_TEMPUS secundis
 *     (status PROSILIT).
 *   - EMERSIO: corpus in limite summo quod sursum tendit (aut
 *     prosilit) in crepidinem ascendit si ibi stare potest: status
 *     EMERGIT MUNDUS_EMERSIO secundas (primum sursum, deinde
 *     intro), deinde in solo stat. Sine loco standi pendet.
 *   - Bulla dimissa ('saltum_dimisit' VERUM): corpus murum dimittit
 *     et cadit. Pedes solum sub corpore attingentes: stat.
 *   - Repens ultra finem muri non it: ad finem sistit et pendet.
 *     Murus sub manibus amissus: cadit.
 *   - Dum scandit ictus non incipit (copia reficitur) et saltus
 *     petitus perit.
 */


#ifndef MUNDUS_H
#define MUNDUS_H

/* <aedilis corpus="lib/mundus.c"/> */

#include "latina.h"
#include "mundus_solum.h"

#define MUNDUS_CELERITAS         4.0f    /* unitates per secundam */
#define MUNDUS_VERSURA           720.0f  /* gradus per secundam */
#define MUNDUS_CELERITAS_CURSUS  9.0f    /* unitates per secundam */
#define MUNDUS_VERSURA_CURSUS    200.0f  /* gradus per secundam */
#define MUNDUS_CURSUS_ACCELERATIO 16.0f  /* unitates per s per s */
#define MUNDUS_CURSUS_RETARDATIO   20.0f
/* supra hanc celeritatem corpus CURRIT (cyclus currendi) */
#define MUNDUS_CURSUS_LIMEN      5.0f

/* quid corpus gradu ultimo egit: cyclum picturae eligit */
#define MUNDUS_STATUS_QUIES      ZEPHYRUM
#define MUNDUS_STATUS_AMBULAT    I
#define MUNDUS_STATUS_CURRIT     II
#define MUNDUS_STATUS_SALIT      III    /* surgit (saltus primus) */
#define MUNDUS_STATUS_CADIT      IV
#define MUNDUS_STATUS_DESCENDIT  V      /* solum modo tetigit */
#define MUNDUS_STATUS_VOLVIT     VI     /* surgit (saltus aeris) */
#define MUNDUS_STATUS_NATAT      VII    /* in aqua alta movetur */
#define MUNDUS_STATUS_FLUITAT    VIII   /* in aqua alta quiescit */
#define MUNDUS_STATUS_ICIT       IX     /* ictus currit */
#define MUNDUS_STATUS_PREHENDIT  X      /* murum modo prehendit */
#define MUNDUS_STATUS_PENDET     XI     /* in muro quiescit */
#define MUNDUS_STATUS_SCANDIT    XII    /* sursum aut deorsum */
#define MUNDUS_STATUS_REPIT_SINISTRA XIII
#define MUNDUS_STATUS_REPIT_DEXTRA   XIV
#define MUNDUS_STATUS_PROSILIT   XV     /* in muro sursum prosilit */
#define MUNDUS_STATUS_EMERGIT    XVI    /* in crepidinem ascendit */

#define MUNDUS_SCANSIO_CELERITAS 2.0f   /* unitates per secundam */
#define MUNDUS_SCANSIO_LATERIS   1.5f
#define MUNDUS_MANUS             1.7f   /* manus supra pedes */
#define MUNDUS_PREHENSIO         0.3f   /* secundae */
#define MUNDUS_PROSILITIO        1.5f   /* unitates sursum */
#define MUNDUS_PROSILITIO_TEMPUS 0.35f  /* secundae */
#define MUNDUS_EMERSIO           1.0f   /* secundae */

/* ICTUS (impetus brevis secundum faciem) */
#define MUNDUS_ICTUS_COPIA       V       /* ictus parati, summum */
#define MUNDUS_ICTUS_TEMPUS      0.4f    /* secundae ictus unius */
#define MUNDUS_ICTUS_CELERITAS   31.25f  /* unitates per secundam:
                                          * ictus 12.5 unitatum */
#define MUNDUS_ICTUS_REFECTIO    1.0f /* secundae per ictum
                                          * refectum */
#define MUNDUS_ICTUS_MORA        0.5f    /* secundae ab ictu incepto
                                          * ante refectionem */
/* otium: tot secundae sine ictu novo, et refectio celerior fit */
#define MUNDUS_ICTUS_OTIUM       2.0f
#define MUNDUS_ICTUS_REFECTIO_OTII 0.3333f /* secundae per ictum */

/* AQUA (tabula cum fundis, mundus_solum.h) */
/* pedes natantis tot unitates sub superficie (aut in fundo, si is
 * altior) */
#define MUNDUS_NATANDI_PROFUNDUM 1.3f
#define MUNDUS_CELERITAS_NATANDI 3.5f
#define MUNDUS_CELERITAS_VADI    3.0f   /* in vado ambulans */
#define MUNDUS_CELERITAS_CURSUS_VADI 6.5f /* in vado currens (summa) */
#define MUNDUS_VERSURA_NATANDI   360.0f
/* aqua tot unitates supra pedes: corpus VADAT (tardius) */
#define MUNDUS_VADI_LIMEN        0.3f
#define MUNDUS_SALTUS_AQUAE      9.2376f /* saltus ex superficie: 1.2 */

#define MUNDUS_GRAVITAS          35.5556f /* unitates per s per s */
#define MUNDUS_SALTUS_CELERITAS  13.0639f /* sursum, initio saltus */
#define MUNDUS_SALTUS_AERIS      I        /* saltus in aere liciti */
/* bulla saltus dimissa dum corpus surgit: celeritas sursum ad hanc
 * praeciditur (saltus brevis: circa 0.6 ultra locum dimissionis) */
#define MUNDUS_SALTUS_BREVIS     6.5f
#define MUNDUS_DESCENSUS         0.3f     /* secundae status
                                           * DESCENDIT */
#define MUNDUS_VOLUTIO           0.5f     /* secundae status VOLVIT
                                           * (nisi solum prius) */
/* casus brevior (secundae) nec cyclum cadendi nec descensum movet:
 * gradus parvus de margine ambulationem non turbat */
#define MUNDUS_CASUS_BREVIS      0.12f
#define MUNDUS_TRANSITUS         0.12f   /* secundae: positura cycli
                                          * prioris in novam transit
                                          * cum corpus incipit aut
                                          * sistit */
#define MUNDUS_GRADUS_MAXIMUS    0.1f    /* secundae per gradum */
#define MUNDUS_PASSUS            0.125f  /* unitates: motus in
                                          * particulas dividitur */
#define MUNDUS_CORPORIS_RADIUS   0.5f
#define MUNDUS_CORPORIS_ALTITUDO 2.0f

nomen structura {
    f32 cursus;         /* pars celeritatis currendi: 1 duplicat */
    f32 saltus;         /* pars altitudinis saltus: 1 duplicat */
    i32 saltus_aeris;   /* ultra MUNDUS_SALTUS_AERIS */
    i32 ictus;          /* ultra MUNDUS_ICTUS_COPIA */
} MundusAuctus;

nomen structura {
    f32 x;              /* locus in solo */
    f32 z;
    f32 y;              /* altitudo pedum: soli sub corpore, nisi in
                         * aere */
    f32 facies;         /* gradus in [0, 360); 0 = +z, crescit
                         * versus +x */
    f32 radius;
    b32 intendit;       /* VERUM: ambulare vult */
    f32 intentum_x;     /* directio in mundo; longitudo neglegitur
                         * (nulla = non ambulat) */
    f32 intentum_z;
    b32 currere_vult;   /* cursus (impetus) petitur */
    b32 salire_vult;    /* saltus petitur; gradu proximo consumitur */
    b32 saltum_dimisit; /* bulla saltus NON tenetur: saltus brevis.
                         * FALSUM (ordinarium) = saltus plenus */
    b32 icere_vult;     /* ictus petitur; gradu proximo consumitur */
    f32 ictus_copia;    /* ictus parati, [0, mundus_ictuum_summa];
                         * pars fracta = refectio currens */
    f32 ictus_restat;   /* secundae ictus currentis quae restant */
    f32 ictus_quies;    /* secundae ab ictu ultimo incepto (ad
                         * MUNDUS_ICTUS_OTIUM tantum crescit) */
    b32 in_aere;        /* pedes solum non tangunt */
    f32 celeritas_y;    /* sursum positiva; 0 in solo */
    f32 tempus_aeris;   /* secundae in aere continuae; 0 in solo */
    s32 saltus_aeris;   /* saltus in aere iam facti */
    f32 descensus_restat; /* secundae status DESCENDIT quae restant */
    f32 tempus_status;  /* secundae in statu praesenti (tempus cycli
                         * saltus, casus, descensus) */
    f32 celeritas;      /* unitates per secundam gradu ultimo; 0 dum
                         * stat */
    s32 status;         /* MUNDUS_STATUS_* gradu ultimo */
    s32 status_prior;   /* status relictus mutatione ultima (cyclus a
                         * quo transitus miscet) */
    b32 movetur;        /* gradu ultimo locum mutavit */
    f32 tempus_motus;   /* secundae motus continui (tempus cycli
                         * ambulandi aut currendi; inter eos non
                         * purgatur); 0 dum quiescit */
    f32 tempus_quietis; /* secundae quietis continuae (tempus cycli
                         * quietis); 0 dum movetur */
    f32 transitus_restat; /* secundae transitus quae restant:
                           * MUNDUS_TRANSITUS gradu quo 'status'
                           * mutatur, deinde decrescit; 0 = nullus */
    f32 tempus_prius;   /* tempus cycli PRIORIS (quietis si nunc
                         * movetur, motus si nunc stat) quo mutatio
                         * facta est; pictor ab eo miscet */
    b32 scandere_potest; /* corpus muros prehendere potest (vocans
                          * ponit; ponere id non mutat) */
    b32 prosilire_vult; /* in muro sursum prosilire; gradu proximo
                         * consumitur */
    b32 scandit;        /* murum tenet: SCANSIO supra */
    f32 muri_x;         /* normalis muri tenti (a muro ad corpus) */
    f32 muri_z;
    f32 muri_summum;    /* altitudo summi muri tenti */
    f32 prehensio_restat; /* secundae status PREHENDIT quae restant */
    f32 prosilitio_restat; /* secundae prosilitionis quae restant */
    f32 emersio_restat; /* secundae emersionis quae restant; 0:
                         * non emergit */
    f32 emersio_ab[III]; /* locus (x, y, z) ubi emersio incepit */
    f32 emersio_ad[III]; /* locus in crepidine ubi finit */
    b32 fertur;         /* ab extra fertur (mundus_corpus_ferre):
                         * mundus_gradi corpus non movet */
    s32 forma;          /* index vocantis (quae statua); mundus eum
                         * non legit */
    MundusAuctus auctus; /* vocans ponit; ponere id non mutat */
    b32 spectat;        /* vocans ponit: corpus 'spectandum' spectat et
                         * secundum INTENTUM, non faciem, it (a latere,
                         * retro); FALSUM (ordinarium): quo it */
    f32 spectandum;     /* facies petita (gradus) */
} MundusCorpus;

nomen structura {
    constans MundusSolum* solum;
            MundusCorpus* corpora;
                     i32  corporum;
} Mundus;

/* ictus quos corpus paratos habere potest */
i32
mundus_ictuum_summa (
    constans MundusCorpus* c);

/* auctus novi: ictus additi pleni veniunt, ablati abeunt */
vacuum
mundus_corpus_augere (
             MundusCorpus* c,
    constans MundusAuctus* auctus);

/*
 * mundus_corpus_ferre - corpus AB EXTRA ferre (tormentum: volatus per
 * arcum). Locus, facies et STATUS scribuntur ut dati (status cyclum
 * eligit: ICIT ascendens, CADIT descendens); corpus in aere est,
 * celeritas sursum nulla; saltus et
 * ictus petiti et currentes purgantur. Dum fertur mundus_gradi
 * corpus NON movet (nec solum nec gravitas). 'dt' tempus status
 * promovet.
 *
 * mundus_corpus_dimittere - ferre desinere: corpus ubi est in aere
 * manet et gradu proximo more solito cadit, descendit aut natat.
 */
vacuum
mundus_corpus_ferre (
    MundusCorpus* c,
             f32  x,
             f32  y,
             f32  z,
             f32  facies,
             s32  status,
             f32  dt);

vacuum
mundus_corpus_dimittere (
    MundusCorpus* c);

/*
 * mundus_corpus_ponere - corpus in loco gressibili ponere
 *
 * x, z et y corporis scribuntur; saltus (in_aere, celeritas_y,
 * tempus_aeris, saltus_aeris, descensus_restat, tempus_status,
 * salire_vult), ictus (icere_vult, ictus_restat, ictus_quies;
 * ictus_copia PLENA fit), motus, celeritas, status,
 * status_prior, tempus_motus, tempus_quietis, transitus_restat et
 * tempus_prius purgantur; scansio tota (scandit, prosilire_vult et
 * tempora eius) purgatur;
 * fertur FALSUM fit; radius, facies, intentum et forma non
 * tanguntur.
 *
 * Redde: FALSUM si argumenta NIHIL aut corpus ibi stare non potest
 * (corpus tunc non mutatur)
 */
b32
mundus_corpus_ponere (
    constans Mundus* m,
       MundusCorpus* c,
                f32  x,
                f32  z);

/*
 * mundus_gradi - mundum dt secundis promovere
 *
 * dt negativum aut non numerus: 0 (facies et locus manent; movetur
 * FALSUM fit). Mundus sine solo: nihil. Corpus quod gradu non
 * movetur (non intendit aut impeditur) tempus_quietis dt auget;
 * quod movetur id purgat. Gradu quo 'status' mutatur (quies,
 * ambulatio, cursus)
 * transitus_restat MUNDUS_TRANSITUS fit et tempus_prius tempus cycli
 * relicti accipit; gradibus aliis transitus_restat dt decrescit, non
 * infra 0.
 */
vacuum
mundus_gradi (
    Mundus* m,
       f32  dt);

#endif /* MUNDUS_H */
