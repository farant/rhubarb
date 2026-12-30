/* harena_machinae.h - MACHINAE SOLI: res in articulis pendentes
 *
 * VALVAE in ostiis communibus: binae, circa cardinem versae. Nemini
 * obstant: qui transit eas pellit, ictus eas iactat, vis dolii avellit.
 * Sponte se claudunt. Valva ictu iactata creaturam post se ferit.
 *
 * LUCERNAE a columnis pendent. Transeuntes eas movent; ictus primus
 * iactat, secundus (aut ictus catenae ultimus, glans, vis dolii)
 * catenam rumpit: lucerna eo volat quo percussa est, in solo frangitur,
 * circa se laedit, dolia accendit, ignem relinquit.
 *
 * PEGMATA iuxta pulpita altiora: qui in tabulam ascendit post moram
 * brevem tollitur (SULCUS, impulsor); vacua redit. Primus qui eo venit
 * cor in pulpito invenit. Creaturae quoque feruntur.
 *
 * MOLAE in mediis pontibus: trabs circa stipitem lente vertitur (CARDO,
 * impulsor), et quos tangit loco pellit; transiliri potest. Ictus eam
 * iactat: citata creaturas ferit, deinde ad velocitatem suam redit.
 * Nemine prope stat.
 *
 * Corpora in mundo doliorum (harena_dolia.h) habitant: muros eosdem
 * habent, et dolia valvaeque se pellunt. Athletae et creaturae ibi
 * capsulae DUCTAE sunt, solae quae prope machinam stant; a machinis non
 * moventur. Viae et collisiones ludi valvas et lucernas nesciunt;
 * pegmata et stipites molarum capsae soli sunt.
 *
 * Clausae et quietae nihil constant: mundus dormit.
 *
 * USUS, gradu quoque:
 *   harena_machinae_ante(machinae, partes, &h, &pugna);
 *   harena_hypogeum_gradi(...); glandes ...
 *   harena_machinae_post(machinae, partes, &h, &pugna, &mores,
 *       &incolarum, priores, missilia, leges);
 *   per (k = ZEPHYRUM; k < machinae->eventuum; k++) { ... }
 * Solum novum ipsae animadvertunt.
 */
#ifndef HARENA_MACHINAE_H
#define HARENA_MACHINAE_H

/* <aedilis corpus="lib/harena_machinae.c"/> */

#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
#include "harena_hypogeum.h"
#include "missilia.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_elementa.h"

#define HARENA_MACHINAE_VALVAE    28
#define HARENA_MACHINAE_LUCERNAE  XVI
#define HARENA_MACHINAE_PEGMATA   VI
#define HARENA_MACHINAE_MOLAE     VI
#define HARENA_MACHINAE_DUCTA     18   /* athletae et creaturae prope */
#define HARENA_MACHINAE_EVENTUS   XXIV

/* mensurae: pictura easdem legit */
#define HARENA_VALVAE_LATITUDO    1.36f
#define HARENA_VALVAE_ALTITUDO    1.35f
#define HARENA_VALVAE_CRASSITUDO  0.1f
#define HARENA_LUCERNAE_CATENA    0.8f   /* ab unco ad medium */
#define HARENA_LUCERNAE_UNCUS     2.1f   /* altitudo */
#define HARENA_LUCERNAE_BRACHIUM  1.0f   /* a medio columnae */
#define HARENA_LUCERNAE_DIMIDIUM  0.2f
#define HARENA_PEGMATIS_LATUS     1.5f
#define HARENA_PEGMATIS_SUMMUM    1.5f   /* pulpiti altioris */
#define HARENA_MOLAE_STIPES       0.5f   /* latus */
#define HARENA_MOLAE_ALTITUDO     1.05f  /* stipitis */
#define HARENA_MOLAE_TRABS        1.75f  /* dimidia longitudo */
#define HARENA_MOLAE_TRABIS_Y     0.5f   /* medium */
#define HARENA_MOLAE_CRASSITUDO   0.24f

nomen enumeratio {
    HARENA_MACHINA_ABEST = ZEPHYRUM,
    HARENA_MACHINA_PENDET,               /* in articulo suo */
    HARENA_MACHINA_SOLUTA                /* avulsa, cadit aut iacet */
} HarenaMachinaeStatus;

nomen structura {
         HarenaMachinaeStatus status;
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          f32 cardo_x;
                          f32 cardo_z;
                          f32 ad_x;      /* a cardine, cum clausa est */
                          f32 ad_z;
                          s32 a;         /* cubicula utrimque */
                          s32 b;
                          b32 clausa;
                          i32 iactata;   /* gradus quibus adhuc ferit */
                 CorporaSitus prior;     /* gradu priore: pictori */
                 CorporaSitus situs;     /* medium */
} HarenaValva;

nomen structura {
         HarenaMachinaeStatus status;
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          f32 uncus_x;
                          f32 uncus_z;
                          f32 ad_x;      /* a columna ad uncum: I, -I */
                          s32 cubiculum;
                          b32 quieta;
                          i32 ictuum;
                          i32 mora;      /* gradus ex quo cadit */
                 CorporaSitus prior;
                 CorporaSitus situs;
} HarenaLucerna;

nomen structura {
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          i32 capsa;     /* in h->capsae */
                          s32 cubiculum;
                          f32 x;
                          f32 z;
                          f32 donum_x;   /* medium pulpiti */
                          f32 donum_z;
                          b32 ascendit;  /* quo impellatur */
                          b32 movetur;
                          b32 donatum;
                          i32 mora;      /* gradus: insessa aut vacua */
                          f32 prior;     /* altitudo tabulae */
                          f32 altitudo;
} HarenaPegma;

nomen structura {
             CorporaManubrium corpus;
    CorporaArticulusManubrium articulus;
                          s32 cubiculum;
                          f32 x;
                          f32 z;
                          f32 signum;    /* quo vertatur */
                          i32 mora;      /* gradus ad ictum alterum */
                 CorporaSitus prior;
                 CorporaSitus situs;
} HarenaMola;

nomen enumeratio {
    HARENA_MACHINAE_VALVA_APERITUR = ZEPHYRUM,
    HARENA_MACHINAE_VALVA_ICITUR,
    HARENA_MACHINAE_VALVA_FERIT,         /* creaturam */
    HARENA_MACHINAE_VALVA_AVELLITUR,
    HARENA_MACHINAE_LUCERNA_ICITUR,
    HARENA_MACHINAE_LUCERNA_SOLVITUR,
    HARENA_MACHINAE_LUCERNA_FRANGITUR,
    HARENA_MACHINAE_PEGMA_MOVETUR,
    HARENA_MACHINAE_PEGMA_SISTIT,
    HARENA_MACHINAE_MOLA_ICITUR,
    HARENA_MACHINAE_MOLA_FERIT           /* creaturam */
} HarenaMachinaeEventusGenus;

nomen structura {
    HarenaMachinaeEventusGenus genus;
                           f32 x;
                           f32 y;
                           f32 z;
} HarenaMachinaeEventus;

nomen structura {
    CorporaManubrium corpus;
                 i32 persona;            /* I + athleta, aut
                                          * PUGNA_ATHLETAE + id; 0:
                                          * vacuum */
} HarenaMachinaeDuctum;

/* REGIMEN MOLAE alienum (harena_scriptum.h): quoque gradu quo athleta
 * prope est, mola quaque velocitatem petitam (radiantes per secundam)
 * dicit. FALSUM: mola ut solet agit */
nomen structura HarenaMachinae HarenaMachinae;
nomen b32 (*HarenaMolaeRegimen)(
                    vacuum* contextus,
    constans HarenaMachinae* m,
                       i32  mola,
            constans Pugna* pugna,
                       f32* velocitas);

structura HarenaMachinae {
              HarenaValva  valvae[HARENA_MACHINAE_VALVAE];
                      i32  valvarum;
            HarenaLucerna  lucernae[HARENA_MACHINAE_LUCERNAE];
                      i32  lucernarum;
              HarenaPegma  pegmata[HARENA_MACHINAE_PEGMATA];
                      i32  pegmatum;
               HarenaMola  molae[HARENA_MACHINAE_MOLAE];
                      i32  molarum;
     HarenaMachinaeDuctum  ducta[HARENA_MACHINAE_DUCTA];
    HarenaMachinaeEventus  eventus[HARENA_MACHINAE_EVENTUS];
                      i32  eventuum;      /* gradus huius */
                      i32  structa;       /* harena_dolia_structa */
                      s32  partes;        /* quibus structae sunt */
       HarenaMolaeRegimen  regimen;       /* NIHIL: nullum */
                   vacuum* regimen_contextus;
};

/* NIHIL si memoria deficit */
HarenaMachinae*
harena_machinae_creare (
    Piscina* piscina);

/* solo mutato manet; NIHIL tollit */
vacuum
harena_machinae_regimen_ponere (
        HarenaMachinae* m,
    HarenaMolaeRegimen  regimen,
                vacuum* contextus);

/* ante harena_hypogeum_gradi. @partes: centesimae ostiorum quae valvas
 * habeant, et pulpitorum pontiumque quae pegma aut molam; 0: nulla
 * machina. Qui in pegmate stant hic feruntur */
vacuum
harena_machinae_ante (
             HarenaMachinae* m,
                        s32  partes,
             HarenaHypogeum* h,
                      Pugna* pugna);

/* post glandes, ante elementa. @priores: athletae ante gradum.
 * @missilia, @elementa: NIHIL licet */
vacuum
harena_machinae_post (
             HarenaMachinae* m,
                        s32  partes,
             HarenaHypogeum* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans HypogeumMores* incolarum,
      constans PugnaAthleta* priores,
          constans Missilia* missilia,
              PugnaElementa* elementa);

/* FALSUM: solum mutatum est, status vetus: nihil pingendum */
b32
harena_machinae_praesentes (
    constans HarenaMachinae* m,
    constans HarenaHypogeum* h);

#endif /* HARENA_MACHINAE_H */
