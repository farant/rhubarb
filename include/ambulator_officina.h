/* ambulator_officina.h - OFFICINA GENITORUM IN LUDO AMBULATORIS:
 * tabella parametrorum, index projectorum, mundi probationis ex
 * plagulis, electa servata
 *
 * Plagula ludi: genitores (genitor_scaena.h, genitor_tabella.h) ad
 * latus ambulatoris (ambulator.h) iungit. Claves et bullas ipsa capit
 * dum tabella aut index apertus est. Horologium, acta, machinam et
 * terram infinitam non novit: hospes ea per vocata dat.
 *
 * ORDO: initiare; terram_dare (si terra infinita adest); parare (si
 * mundus probationis statim petitur). Quoque quadro curare; eventa
 * per moderari et clavis; pingere ut pictor superior lateris. Exitu
 * claudere, machina iam destructa. */

/* <aedilis corpus="lib/ambulator_officina.c"/> */

#ifndef AMBULATOR_OFFICINA_H
#define AMBULATOR_OFFICINA_H

#include "latina.h"
#include "ambulator.h"
#include "eventus.h"
#include "genitor.h"
#include "genitor_electa.h"
#include "genitores.h"
#include "genitor_index.h"
#include "genitor_scaena.h"
#include "genitor_scaena_plagula.h"
#include "genitor_tabella.h"
#include "moderamen.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "statua.h"

#define AMBULATOR_OFFICINA_MUNDI    XVI
#define AMBULATOR_OFFICINA_ELECTA   XVI
#define AMBULATOR_OFFICINA_VIA      CLX
/* trahens ultra hoc tentus habetur */
#define AMBULATOR_OFFICINA_TRAHENS  C

/* quae officina ab hospite petit; omnia necessaria */
nomen structura {
                vacuum* contextus;
    constans Genitores* genitores;       /* ludi; vivant dum officina */
    s64   (*nunc)(vacuum* contextus);    /* tempus ludi, ms */
    vacuum (*notare)(vacuum* contextus, constans character* nuntius);
    /* res statuae in machina solvere, dum statua adhuc vivit */
    vacuum (*dimittere)(vacuum* contextus, constans Statua* statua);
    /* personam in terra infinita ad locum ponere */
    vacuum (*redire)(vacuum* contextus, f32 x, f32 z);
} AmbulatorOfficinaHospes;

/* mundus probationis primus, ex optionibus */
nomen structura {
    constans character* genitor;
    constans character* mundus;    /* NIHIL: dispositio ordinaria */
                   s64  semen;
                   s64  tempus;    /* anni: 0 ver .. 3 hiems */
                   b32  resumere;  /* status ultimus relegitur */
} AmbulatorOfficinaPraecepta;

/* campi lecti a vocante (scaena, plagula), scripti a bibliotheca
 * sola */
nomen structura {
                 Piscina* piscina;
               Ambulator* ambulator;
 AmbulatorOfficinaHospes  hospes;
                     b32  terra_adest;    /* terra infinita */
                     f32  terrae_initium; /* locus reditus primus */
    /* mundus probationis: NIHIL = nullus */
           GenitorScaena* scaena;
                 Piscina* scaenae_piscina;
          GenitorTabella  tabella;
            GenitorIndex  index;
                     i32  indicis_gradus;    /* 0 projecta, I
                                              * projectum */
                     i32 indicis_projectum; /* in registro */
               character mundi_viae[AMBULATOR_OFFICINA_MUNDI]
                              [AMBULATOR_OFFICINA_VIA];
               character mundi_tituli[AMBULATOR_OFFICINA_MUNDI]
                              [XLVIII];
                     i32 mundorum;
    /* electa projecti in indice; nota in angulo; clavis electi
     * ultimo servati aut aperti */
  GenitorElectaIntroitus electa[AMBULATOR_OFFICINA_ELECTA];
                     i32 electorum;
            GenitorIndex nota;
                     s64 notae_ms;
               character electum_recens[GENITOR_ELECTA_CLAVIS];
    /* ubi status scribitur (Claudius eum legit); vocans post initiare
     * mutare potest */
      constans character* status_via;
    GenitorScaenaPlagula  plagula;
                     b32  plagula_valet;
               character  plagulae_via[AMBULATOR_OFFICINA_VIA];
                  Statua* locus_vacuus;
                     f32  reditus_x;      /* in solo generato */
                     f32  reditus_z;
                     b32  reditus_valet;
                     i32  scaenarum;      /* structae adhuc: mutatur
                                           * cum quaque scaena */
                     i32  scaenae_versio; /* tabellae, structa */
             MundusSolum  scaenae_solum;  /* locum tenet dum scaenae
                                           * mutantur */
                     i32 bullae_priores;  /* moderaminis */
                     s32 tabellae_gradus; /* crux tenta: -I 0 I */
                     s64 tabellae_ms;     /* mutatio ultima */
                     b32 tabellae_iterat; /* repetitio coepit */
                     b32 tabellae_dispersio; /* trahens sinister
                                               * tentus: crux
                                               * dispersionem mutat */
} AmbulatorOfficina;

/* officinam vacuam facere: omnia clausa, mundus nullus */
vacuum
ambulator_officina_initiare (
                    AmbulatorOfficina* o,
                              Piscina* piscina,
                            Ambulator* ambulator,
     constans AmbulatorOfficinaHospes* hospes);

/* terra infinita adest: ex mundo probationis eo reditur, ad locum
 * unde ventum est, aut ad (initium, initium) */
vacuum
ambulator_officina_terram_dare (
    AmbulatorOfficina* o,
                  f32  initium);

/* mundum probationis primum aperire. FALSUM: genitor ignotus, plagula
 * recusata, aut memoria (causa scripta) */
b32
ambulator_officina_parare (
                      AmbulatorOfficina* o,
    constans AmbulatorOfficinaPraecepta* p);

/* tabellam, indicem et notam pingere. Forma pictoris superioris
 * (mundus_latus.h): ctx est AmbulatorOfficina */
vacuum
ambulator_officina_pingere (
    vacuum* ctx,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo);

/* bullae moderaminis. VERUM: consumptae, persona stat */
b32
ambulator_officina_moderari (
            AmbulatorOfficina* o,
    constans ModeramenNotitia* notitia);

/* claves: Tab aperit et claudit. VERUM: consumpta */
b32
ambulator_officina_clavis (
    AmbulatorOfficina* o,
     constans Eventus* e);

/* quoque quadro: crux tenta iterat, petitio mutata mundum restruit.
 * VERUM si quid pingendum */
b32
ambulator_officina_curare (
    AmbulatorOfficina* o);

/* exitus: mundum delere, machina iam destructa (dimittere non
 * vocatur) */
vacuum
ambulator_officina_claudere (
    AmbulatorOfficina* o);

#endif /* AMBULATOR_OFFICINA_H */
