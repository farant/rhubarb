/*
 * unda_lusor.h - persona ducta (mundus_lusor.h) in UNDA TERRAE vehitur
 *
 * Terra sub pedibus surgit et personam fert, cursu bis celerior. Nihil
 * ei obstat: per rupem recta sursum, super lacum, super murum it. Unda
 * semper movetur: intentum eam VERTIT, non sistit. Desinere aut desilire
 * vocans petit.
 *
 * VIA: longitudo itineris in superficie metitur, ergo rupes tantum
 * temporis poscit quanta alta est. Superficies LEVATA est: ante rupem
 * terra in clivum surgit (UNDA_CLIVUS), ne persona in muro haereat. Ubi
 * superficies recedit (crepido, dorsum collis) unda in aerem fertur,
 * per arcum cadit et iterum terram tangens pergit.
 *
 * ONUS: bulla saltus tenta undam onerat, dimissa eam ERUMPERE facit:
 * celeritas ultra ordinariam crescit et paulatim redit. Bulla breviter
 * tacta: saltus parvus, unda pergit. In aere dimissa: terram tangens
 * erumpit. Quo celerior unda, eo altius de crepidine volat; quae paulo
 * ante crepidinem (aut paulo post) erumpit altissime (LABRUM). Clivus
 * proclivis celeritatem auget; in clivum proclivem descendens casus in
 * celeritatem vertitur.
 *
 * GYRI: in aere intentum in latus personam vertit (via minus flectitur);
 * dimissum gyrum complet. Qui gyris integris terram tangit erumpit, qui
 * in medio gyro partem celeritatis additae perdit.
 *
 * SECTIO: versura acris in solo terram secat (gleba foras exilit); qui ex
 * ea exit, aut in alteram partem se vertit, impellitur.
 *
 * OCULUS: ubi saxum post personam lineam eius secaret, oculus supra
 * tollitur (oculi_elatio) potius quam ad personam trahitur.
 *
 * SAXA angusta (latitudine infra IV unitates) unda tegit usque ad
 * mores.tegit: in agro saxorum aequa manet. Rupes et colles tota
 * altitudine manent.
 *
 * TRUNCI arborum (cellae SOLIDAE super fundum) non scanduntur: unda
 * inter eos labitur, nec umquam sistitur.
 *
 * SOLUM: tabula gressus personae; extra eam 'procul' (generator)
 * respondet, ergo terra quae nondum structa est undam non moratur. Unda
 * non finitur donec tabula sub ea adest et locus liber est.
 *
 * CORPUS per mundus_corpus_ferre fertur; finita unda dimittitur et
 * celeritatem servat. Hic nihil pingitur nec sonat: signa gradus
 * (incepit, volat, descendit, finita) vocans legit.
 *
 * USUS, gradu quoque ANTE mundus_lusor_gradi:
 *   bulla: si (!unda_lusor_vehitur(&u)) unda_lusor_incipere(&u, &l);
 *          alioquin unda_lusor_desinere(&u);
 *   desilire: unda_lusor_salire(&u)
 *   onus: l.corpus.salire_vult incipit, manet dum saltus_manus aut
 *         saltus_clavis tenetur
 *   unda_lusor_curare(&u, &l, dt);
 *   pictura: u.x u.y u.z (locus undae in superficie), u.inclinatio
 */

#ifndef UNDA_LUSOR_H
#define UNDA_LUSOR_H

/* <aedilis corpus="lib/unda_lusor.c"/> */

#include "latina.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"

/* ascensus per unitatem quo terra ante rupem surgit, et quam procul a
 * rupe surgere incipiat */
#define UNDA_CLIVUS   5.0f
#define UNDA_CLIVI_SPATIUM 1.0f

/* superficies ubi tabula gressus deest; *aqua: aquae superficies est.
 * FALSUM: nihil notum (altitudo prior manet) */
nomen b32 (*UndaSolumProcul) (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua);

nomen structura {
    b32 activa;              /* persona hanc artem habet */
    f32 celeritas;           /* unitates per s in superficie */
    f32 acceleratio;
    f32 versura;             /* gradus per s */
    f32 altitudo;            /* pedes supra terram */
    f32 tegit;               /* res angusta (saxum) hac altitudine sub
                              * unda evanescit; altior tanto minus alta
                              * est. Infra altitudinem maneat */
    f32 saltus;              /* desiliens: celeritas sursum */
    f32 agger;               /* 0..1: quantum onus plenum in rupe
                              * celeritatem sursum vertat; 0: rupes
                              * superatur, via pergit */
    f32 volatus;             /* de crepidine: celeritas sursum summa,
                              * unda celeritate ordinaria vecta */
    f32 onerandi_tempus;     /* secundae usque ad onus plenum */
    f32 impetus;             /* onus plenum: celeritas addita */
    f32 summa;               /* celeritas quam nihil superat */
    f32 oculi_recessus;      /* distantia oculi multiplicatur */
    f32 oculi_sequela;       /* quam cito oculus post undam vertatur
                              * (0: numquam) */
} UndaLusorMores;

nomen structura {
     UndaLusorMores  mores;
    UndaSolumProcul  procul;        /* NIHIL: tabula sola */
             vacuum* procul_ctx;
                b32  vehitur;
                b32  desilit;       /* unda iam relicta, persona adhuc
                                    * surgit et hinc fertur */
                b32 volat;         /* superficiem non tangit */
                b32 in_aqua;
                f32 x;             /* locus in superficie levata */
                f32 y;
                f32 z;
                f32 facies;        /* gradus, ut MundusCorpus */
                f32 celeritas;
                f32 libra;         /* y lenita: hinc corpus fertur */
                f32 ascensus;      /* quantum continue ascenderit */
                f32 versio;        /* versura gradus ultimi: -1 .. 1 */
                f32 vy;            /* sursum; in aere ipsa cadit */
                f32 planum;        /* celeritas plana in aere */
                f32 inclinatio;    /* gradus: 0 planum, 90 recta sursum;
                                    * lenita */
                f32 via;           /* unitates ab initio */
                f32 tempus;        /* secundae ab initio */
                b32 onerat;        /* bulla tenetur */
                f32 onus;          /* 0 .. 1 */
                f32 oneris_tempus;
                f32 onus_servatum; /* in aere dimissum: terram exspectat */
                f32 labrum;        /* secundae: crepido adhuc iuvat */
                f32 agger;         /* onus emissum: rupes sursum iacit */
                f32 aggeris_tempus; /* secundae quibus adhuc valet */
                f32 murus;         /* quantum praerupte ascenderit */
                f32 a_muro;        /* unitates viae ex eo */
                f32 aeris_tempus;  /* secundae ex quo volat */
                f32 gyrus;         /* gradus personae super facies */
                f32 sectio;        /* -1 .. 1: quantum secuit; signum: latus */
                f32 gyri_vis;      /* gradus per s; signum: latus */
                f32 festinatio;    /* 0 .. 1: quantum ultra ordinariam,
                                    * lenita */
                f32 recessus;      /* oculi, 0 .. 1, lenitus */
                f32 oculi_elatio;  /* gradus supra inclinationem suam */
                f32 oculi_quies;   /* secundae ex quo manus oculum
                                    * vertit */
                b32 finienda;      /* petitiones pendentes */
                b32 salienda;
    /* signa gradus ultimi */
                b32 incepit;
                b32 emissa;        /* superficiem reliquit */
                b32 descendit;
                b32 erumpit;
                i32 gyri;          /* descendit: gyri integri, munde */
                b32 titubat;       /* descendit in medio gyro */
                b32 labro;         /* a crepidine adiuta est */
                b32 finita;
                b32 desiluit;      /* finita saltu */
} UndaLusor;

UndaLusorMores
unda_lusor_mores_ordinarii (
    vacuum);

/* @mores: NIHIL = ordinarii */
vacuum
unda_lusor_initiare (
                  UndaLusor* u,
    constans UndaLusorMores* mores);

/* Redde: FALSUM si ars deest, persona non posita est, ab alio fertur
 * aut in crepidinem ascendit */
b32
unda_lusor_incipere (
      UndaLusor* u,
    MundusLusor* l);

/* gradu proximo ubi licet; non vehitur: nihil */
vacuum
unda_lusor_desinere (
    UndaLusor* u);

/* desilire: unda finitur, persona alte et longe salit. Saltus in
 * corpore petitus (salire_vult) idem facit */
vacuum
unda_lusor_salire (
    UndaLusor* u);

/* statim, sine signis: persona alio lata est */
vacuum
unda_lusor_purgare (
      UndaLusor* u,
    MundusLusor* l);

b32
unda_lusor_vehitur (
    constans UndaLusor* u);

/* gradu quoque, etiam cum non vehitur (oculus redit). Tempus ad
 * MUNDUS_LUSOR_GRADUS_OCULI coactum. Redde: aliquid movetur */
b32
unda_lusor_curare (
      UndaLusor* u,
    MundusLusor* l,
            f32  secundae);

/* superficies levata in (x, z). FALSUM: nihil notum */
b32
unda_lusor_superficies (
      constans UndaLusor* u,
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32* y,
                     b32* aqua);

/* clivus (gradus) eius in quo persona STAT: in colle ut terra, in rupe
 * multo minor (scopulus e muro eminet), ne iuxta parietem pendeat */
f32
unda_lusor_clivus_standi (
    f32 inclinatio);

/* quo multiplicanda sit distantia oculi nunc */
f32
unda_lusor_recessus (
    constans UndaLusor* u);

/* quantum frondes ante oculum cedant (StatuaPictrixLux.frondes), 0 ..
 * 1: oculus undae per comas arborum fertur. Cum recessu oculi lente
 * venit et abit */
f32
unda_lusor_frondes (
    constans UndaLusor* u);

#endif /* UNDA_LUSOR_H */
