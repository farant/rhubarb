/* harena_turba.h - SOLUM TURBAE: campus latus, hostes debiles undique
 * confluunt, lusor per quinque minutas durat
 *
 * Loco hypogei soliti. Quoque semiminuto plures veniunt; interdum
 * ROBUSTUS, in fine GIGAS. Victus quisque LUMEN relinquit: lumina lineam
 * implent, linea plena tres auctus offert (turba_auctus.h), quorum unus
 * eligitur dum omnia stant. Auctus cum solo pereunt. Gigante victo scala
 * patet.
 *
 * Creaturae verae pugnae sunt (pugna.h): glans, arcus, ictus, elementa
 * eas tangunt ut ubique. Longe relictae ex altera parte redeunt: nemo
 * turbam cursu solo exuit.
 *
 * ORDO GRADUS vocantis:
 *   si (t->eligit) { harena_turba_eligere(...); nihil aliud agitur }
 *   alioquin { harena_turba_gradi(...); iactus, ictus, elementa;
 *              harena_turba_post(...) }
 * Modi electi: t->aucta.modi, quoque gradu modis lusoris addendi.
 *
 * Eadem voluntates eundem statum dant.
 */
#ifndef HARENA_TURBA_H
#define HARENA_TURBA_H

/* <aedilis corpus="lib/harena_turba.c"/> */

#include "latina.h"
#include "collisio.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "harena_hypogeum.h"
#include "iactus.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "sors.h"
#include "turba_auctus.h"

#define HARENA_TURBAE_LATUS      30.0f    /* dimidium campi */
#define HARENA_TURBAE_SECUNDAE   300.0f   /* usque ad gigantem */
#define HARENA_TURBAE_GRADUS     X        /* incrementa per solum */
#define HARENA_TURBAE_RUPES      XII
#define HARENA_TURBAE_CAPSAE     XXXII
#define HARENA_TURBAE_LUMINA     CXCII
#define HARENA_TURBAE_FRAGORES   XXIV
#define HARENA_TURBAE_ORNATUS    XC
#define HARENA_TURBAE_FINIS      XXX      /* gradus in scala */
#define HARENA_RUPIS_TURBAE_LATUS 2.5f
#define HARENA_RUPIS_TURBAE_ALTUM 1.25f

nomen enumeratio {
    HARENA_TURBA_DURAT = ZEPHYRUM,
    HARENA_TURBA_GIGAS,
    HARENA_TURBA_SCALA
} HarenaTurbaPhasis;

/* series densa: [0, luminum) */
nomen structura {
    f32 x;
    f32 z;
    f32 prior_x;                 /* pictori */
    f32 prior_z;
    i32 valor;
    f32 trahitur;                /* secundae ex quo volat; 0: iacet */
} HarenaLumenTurbae;

/* displosio: victi (Chain reaction) aut lineae plenae (Shockwave) */
nomen structura {
    f32 x;
    f32 z;
    f32 radius;
    f32 mora;                    /* secundae antequam feriat */
    s32 damnum;
} HarenaFragor;

nomen structura {
    f32 x;
    f32 z;
    i32 varietas;
} HarenaTurbaRes;

nomen structura {
                  s32 profunditas;
    HarenaTurbaPhasis phasis;
                  f32 tempus;           /* secundae, dum DURAT */
                  f32 secundae;         /* quot durandum sit */
                 Sors sors;
                  f32 emissio;          /* creaturae debitae */
                  f32 robusti_mora;
                  i32 victi;
                  i32 numeratae[PUGNA_CREATURAE];   /* id iam victae */
    HarenaLumenTurbae lumina[HARENA_TURBAE_LUMINA];
                  i32 luminum;
                  i32 lucis;            /* in linea */
                  i32 opus;             /* linea plena */
                  i32 impletiones;
                  b32 eligit;           /* omnia stant */
          TurbaAuctus oblati[TURBA_AUCTUS_OBLATI];
                  i32 oblatorum;
                  i32 electus;
                  i32 eligendi_gradus;
                  i32 tacta;            /* charta digito tacta + I */
                  b32 tenetur;          /* saltus iam pressus: tacet */
                  b32 baculus;          /* directio adhuc tenta */
           TurbaAucta aucta;
         HarenaFragor fragores[HARENA_TURBAE_FRAGORES];
                  i32 fragorum;
                Gigas gigas;
           GigasMores gigantis;
                  b32 cum_gigante;      /* mores dati sunt */
                  f32 patet_tempus;
                  f32 scala_x;
                  f32 scala_z;
                  i32 finis;            /* gradus in scala; 0: nondum */
                  f32 levatio;
                  i32 lapsus;          /* quotiens omnes ceciderint:
                                        * turba clementior fit */
                  s32 nummi;            /* vocans numerat */
                                        /* eventus gradus huius: */
                  i32 captae;
                  b32 impleta;
                  b32 electum;
                  b32 gigas_venit;
                  b32 gigas_victus;
         HarenaFragor displosi[HARENA_TURBAE_FRAGORES];
                  i32 displosorum;
       HarenaTurbaRes rupes[HARENA_TURBAE_RUPES];
                  i32 rupium;
       HarenaTurbaRes ornatus[HARENA_TURBAE_ORNATUS];
        CollisioCapsa capsae[HARENA_TURBAE_CAPSAE];
                  i32 capsarum;
           PugnaTerra terra;
       HarenaHypogeum facies;           /* potentiis lusoris */
} HarenaTurba;

/* primum VIII, inde quodque @per_sola, ubi @puncta impensa @minimum
 * attingunt. Alia sola propria vincit: omnis profunditas iam alicuius
 * est. Ubi per III dividitur (gigas) numquam. @per_sola ZEPHYRUM:
 * nullum */
b32
harena_turba_solum_est (
    s32 per_sola,
    s32 minimum,
    s32 puncta,
    s32 profunditas);

/* solum novum; athletae vitam servant. @gigantis NIHIL: sine gigante */
vacuum
harena_turba_incipere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
   constans GigasMores* gigantis,
                   i64  semen,
                   s32  profunditas);

/* quot simul vivere debeant nunc */
i32
harena_turba_copia (
    constans HarenaTurba* t,
                     i32  athletarum);

/* unde lumina ad lusorem volent */
f32
harena_turba_trahit (
    constans HarenaTurba* t);

/* pugna inclusa; missilia lusoris vocantis sunt */
vacuum
harena_turba_gradi (
             HarenaTurba* t,
                   Pugna* pugna,
     constans PugnaMores* mores,
  constans PugnaVoluntas* voluntates);

/* post damna omnia gradus: victi numerantur, lumina cadunt et
 * colliguntur. @habiti: modi primi lusoris per genus (turba_auctus.h),
 * @telum in manu eius */
vacuum
harena_turba_post (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
          constans i32* habiti,
                   i32  telum);

/* gradus dum t->eligit: sinistrorsum et dextrorsum in schirmo movet,
 * saltus (A) solus eligit; quilibet lusor. Pugna stat */
vacuum
harena_turba_eligere (
              HarenaTurba* t,
                    Pugna* pugna,
      constans PugnaMores* mores,
   constans PugnaVoluntas* voluntates);

/* chartam @index statim sumit gradu proximo; extra oblatas nihil */
vacuum
harena_turba_tangere (
    HarenaTurba* t,
            i32  index);

/* chartae iam satis diu stant ut lusor eas viderit: ictus valet */
b32
harena_turba_tangenda (
    constans HarenaTurba* t);

b32
harena_turba_peractum (
    constans HarenaTurba* t);

/* post PUGNA_PERDITA: ubi ceciderunt surgunt, turba repellitur, linea
 * quinquies impletur (vis nova statim eligitur), postea dimidiatur;
 * tempus pergit. Turba mitior fit, et gigas debilior: lusor infirmus ad
 * finem venire potest */
vacuum
harena_turba_resurgere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores);

vacuum
harena_turba_socium_ponere (
           HarenaTurba* t,
                 Pugna* pugna,
   constans PugnaMores* mores,
                   b32  adest);

PugnaVoluntas
harena_turba_automaton (
    constans HarenaTurba* t,
          constans Pugna* pugna,
                     i32  athleta);

/* status in numero uno, pugna exclusa */
i32
harena_turba_signatura (
    constans HarenaTurba* t);

#endif /* HARENA_TURBA_H */
