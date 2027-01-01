/* circuli_undae.h - CIRCULI UNDAE: dum persona in unda terrae vehitur
 * (unda_lusor.h) circuli ante eam in terra apparent, pauci simul, et
 * capti puncta dant
 *
 * VIA: UMBRA, id est unda altera quam nemo videt, ex loco personae
 * eisdem legibus ante eam currit, et ubi illa iit circuli stant. Ergo
 * linea semper talis est quam terra et celeritas vere permittunt.
 * Umbra ad quamque partem viae directiones varias temptat et optimam
 * eligit: aqua, arbores, locus ignotus et quod vocans negat (domus)
 * vitantur, crepidines amantur. Nulla licet: nulli circuli.
 *
 * SPATIUM ET VERSURA: persona plene versa gyrum facit cuius radius est
 * celeritas / versura (18 / 2.6 = 7 unitates; 30: XII). Umbra triplo
 * latius vertitur, et circuli tam procul inter se stant ut persona quae
 * post circulum 0.6 s recta pergit (celeriter vecta 0.3 s) proximum
 * tamen capiat.
 *
 * AUREI: ubi crepido in via est, umbra eam iterum adit onere pleno et
 * paulo ante eam emisso; tres circuli in arcu illo stant, tam alte ut
 * unda sine onere eos non attingat.
 *
 * CATENA: circulus captus tempus replet et catenam auget; catena
 * multiplicatorem auget et tempus paulatim minuit. Circulus omissus
 * nihil finit, solum tempus exactum aut unda finita: tum SERIES
 * finitur et puncta cum optimis conferuntur. mores.catenae FALSUM: nec
 * tempus nec multiplicator, series est vectura tota.
 *
 * Nihil hic pingitur nec sonat: signa gradus vocans legit.
 *
 * USUS, gradu quoque POST unda_lusor_curare:
 *   circuli_undae_curare(&c, &nota, &u, &l, dt);
 *   si (c.nota_mutata) servare
 */

#ifndef CIRCULI_UNDAE_H
#define CIRCULI_UNDAE_H

/* <aedilis corpus="lib/circuli_undae.c"/> */

#include "latina.h"
#include "circuli_nota.h"
#include "mundus_lusor.h"
#include "unda_lusor.h"

#define CIRCULI_MAXIMI        XXIV
#define CIRCULI_ARCUS_GRADUS  CL

nomen enumeratio {
    CIRCULUS_CAERULEUS = ZEPHYRUM,
    CIRCULUS_AUREUS,
    CIRCULORUM_GENERA
} CirculusGenus;

nomen enumeratio {
    CIRCULUS_VACAT = ZEPHYRUM,
    CIRCULUS_EXSTAT,
    CIRCULUS_CAPTUS,
    CIRCULUS_OMISSUS
} CirculusStatus;

nomen structura {
    CirculusStatus status;
     CirculusGenus genus;
               f32 x;          /* medium */
               f32 y;
               f32 z;
               f32 directio[III];   /* unitas: qua transitur */
               f32 radius;
               f32 aetas;      /* secundae ex quo status est */
               i32 ordo;       /* minor prius capitur */
} CirculusUndae;

nomen structura {
    b32 activi;
    b32 catenae;           /* tempus et multiplicator */
    f32 spatium;           /* unitates viae inter circulos */
    f32 tempus;            /* secundae inter circulos, initio */
    f32 tempus_minimum;
    f32 tempus_decrementum; /* per circulum catenae */
    s32 multiplicator_maximus;
    s32 multiplicatoris_gradus;  /* circuli per gradum */
    s32 puncta;            /* circuli caerulei */
    s32 puncta_aurei;
} CirculiUndaeMores;

/* an via per (x, y, z) duci possit: y superficies undae, @in_aere:
 * volat. Aquam et arbores circuli ipsi vident */
nomen b32 (*CirculiLicet) (
    vacuum* ctx,
       f32  x,
       f32  y,
       f32  z,
       b32  in_aere);

/* unda quam nemo videt */
nomen structura {
      UndaLusor u;
    MundusLusor l;
} UmbraUndae;

nomen enumeratio {
    CIRCULI_UMBRA_NULLA = ZEPHYRUM,
    CIRCULI_UMBRA_QUAERIT,     /* directiones temptat */
    CIRCULI_UMBRA_SALIT,       /* arcum oneris pleni metitur */
    CIRCULI_UMBRA_PROBAT,      /* via recta sub arcu */
    CIRCULI_UMBRA_PROCEDIT,
    CIRCULI_UMBRA_EXSPECTAT    /* nulla directio licuit: iterum */
} CirculiUmbraStatus;

nomen structura {
    CirculiUndaeMores  mores;
         CirculiLicet  licet;         /* NIHIL: omnia */
               vacuum* licet_ctx;
        CirculusUndae  circuli[CIRCULI_MAXIMI];
                  i32  ordo;          /* proximi ponendi */
    /* via */
    CirculiUmbraStatus umbrae_status;
            UmbraUndae umbra;          /* hucusque circuli positi */
            UmbraUndae temptata;
                   i32 temptatae_gradus;
                   i32 candidata;
                   b32 inventa;
                   f32 optima;         /* pretium */
                   f32 directio;       /* gradus */
                   s32 labri_gradus;   /* -I: nulla crepido */
                   f32 summa;          /* altitudo summa sine onere */
                   s32 temptatum_labrum;
                   f32 temptata_summa;
                   i32 restant;        /* gradus segmenti */
                   f32 ab_ultimo;      /* unitates viae */
                   i32 ab_aureo;       /* circuli ex ultimo aureo */
                   f32 flexus;         /* directio cupita */
                   i32 segmenta;
                   f32 mora;           /* secundae ante umbram novam */
                   f32 arcus[CIRCULI_ARCUS_GRADUS][III];
                   i32 arcus_numerus;
                   f32 arcus_labrum;
                   f32 arcus_spatium;  /* planum, ab initio ad casum */
                   i32 aurei[III];     /* indices in arcu */
                   i32 aureorum;
                   f32 temptatus_locus[III];
    /* saltus ultimus aureorum, sicut umbra eum fecit */
                 i32 saltus;         /* quot adhuc positi */
                 f32 emissionis_locus[III];
    /* series */
                 b32 vehitur;
                 b32 locus_notus;
                 f32 locus[III];     /* corporis medium gradu priore */
                 i32 catena;
                 s32 puncta;
                 f32 tempus;         /* restat */
                 f32 tempus_summum;
                 s32 meta;           /* puncta optima cum series
                                      * inciperet */
                 b32 superata;       /* series haec metam vicit */
                 s32 finita_puncta;  /* seriei ultimae */
                 f32 finita_aetas;   /* secundae ex eo; initio magna */
    /* signa gradus ultimi */
                 s32 captus;         /* index, -I: nullus */
                 b32 superavit;      /* nunc ipsum metam vicit */
                 b32 finita;         /* series finita, puncta habuit */
                 b32 nota_mutata;    /* servanda */
} CirculiUndae;

CirculiUndaeMores
circuli_undae_mores_ordinarii (
    vacuum);

/* @mores: NIHIL = ordinarii */
vacuum
circuli_undae_initiare (
                    CirculiUndae* c,
      constans CirculiUndaeMores* mores,
                    CirculiLicet  licet,
                          vacuum* ctx);

/* @nota: optima personae; serie meliore finita mutatur. Redde: aliquid
 * videtur aut movetur */
b32
circuli_undae_curare (
             CirculiUndae* c,
              CirculiNota* nota,
       constans UndaLusor* u,
     constans MundusLusor* l,
                      f32  secundae);

/* series statim finitur (ludus clauditur, persona alio transit). Redde:
 * @nota mutata */
b32
circuli_undae_finire (
    CirculiUndae* c,
     CirculiNota* nota);

/* statim, sine signis et sine nota: persona alio lata est */
vacuum
circuli_undae_purgare (
    CirculiUndae* c);

/* quo puncta circuli proximi multiplicentur */
s32
circuli_undae_multiplicator (
    constans CirculiUndae* c);

/* index circuli qui proxime capiendus est, -I: nullus */
s32
circuli_undae_proximus (
    constans CirculiUndae* c);

/* circuli qui adhuc stant */
i32
circuli_undae_stantes (
    constans CirculiUndae* c);

#endif /* CIRCULI_UNDAE_H */
