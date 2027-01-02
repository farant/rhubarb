/* moderamen_tactile.h - MODERAMEN IN VITRO: baculus et bullae sub digitis
 *
 * Digiti in schirmo ut moderamen verum loquuntur: lectio eadem, notitiae
 * eaedem (moderamen.h), ergo ligamina et actiones ludi non mutantur et
 * moderamen verum iuxta valet. Ludus tabulam bullarum dat; baculus
 * sinister natat ubicumque digitus partem sinistram tangit
 * (baculus_digiti.h).
 *
 * BULLA INTENDENS: bulla quae et petit et mittit. Ictus brevis bullam
 * solam premit. Tracta (aut diu tenta) bulla tenetur, et tractus
 * baculus dexter est. Soluta: bulla statim liberatur, baculus paulum
 * manet (MODERAMEN_TACTILE_INTENTIO_MS), ne directio cum bulla pereat.
 *
 * ZONA MORTUA semel adhibetur: baculus digiti suam habet, ergo lectio
 * hic ita scribitur ut moderamen_lusor zona sua dempta vim veram legat.
 *
 * SEDES: ultima (MODERAMEN_TACTILE_SEDES); moderamina vera a prima
 * incipiunt. Ludus notitias lusori primo directe dat.
 *
 * PURUM: nec fenestram nec picturam tangit; pictura eius
 * moderamen_tactile_pictura.h est.
 *
 * USUS:
 *   moderamen_tactile_initiare(&m);
 *   moderamen_tactile_bullas_ponere(&m, BULLAE, BULLARUM, latentes);
 *   eventu quoque, et semel per quadrum post eventus:
 *       (vacuum)moderamen_tactile_eventum_accipere(&m, &e, lat, alt);
 *       dum (moderamen_tactile_haurire(&m, tempus, &notitia))
 *           ligamina_notitiam_accipere(&l, &notitia);
 */

#ifndef MODERAMEN_TACTILE_H
#define MODERAMEN_TACTILE_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/moderamen_tactile.c"/> */

#include "latina.h"
#include "baculus_digiti.h"
#include "eventus.h"
#include "moderamen.h"

#define MODERAMEN_TACTILE_BULLAE        XVI
#define MODERAMEN_TACTILE_SEDES         (MODERAMEN_SEDES_MAXIMAE - I)
#define MODERAMEN_TACTILE_INTENTIO_MS   120
#define MODERAMEN_TACTILE_LIBER         (-1)

/* in @latentes: baculus nisi sub digito non pingitur */
#define MODERAMEN_TACTILE_BACULUS_LATET ((i32)I << XXXI)

/* unde x numeretur; y a summo (> 0) aut ab imo (< 0) */
nomen enumeratio {
    TACTILE_ANCORA_DEXTRA = ZEPHYRUM,   /* x < 0: a margine dextro */
    TACTILE_ANCORA_MEDIA,               /* x a medio */
    TACTILE_ANCORA_SINISTRA
} ModeramenTactileAncora;

/* mensurae in punctis fenestrae */
nomen structura {
    constans character*  titulus;       /* Anglice, lusor legit */
                   i32   bulla;         /* ModeramenBulla */
                   b32   intendit;
ModeramenTactileAncora   ancora;
                   f32   x;
                   f32   y;
                   f32   radius;        /* altitudo dimidia */
                   f32   latus;         /* latitudo dimidia ultra radium:
                                         * 0 circulus, aliter pilula */
                   i32   color;         /* RGBA fundi */
} ModeramenTactileBulla;

nomen structura {
    constans ModeramenTactileBulla* bullae;    /* vocatoris, manet */
                               i32  numerus;
                               i32  latentes;  /* bitus k: bulla k
                                                * abest */
                               s32  tenentes[MODERAMEN_TACTILE_BULLAE];
                               i32  pulsus;    /* bullae ictu brevi
                                                * pressae */
                     BaculusDigiti  sinister;
                     BaculusDigiti  dexter;
                     BaculusDigiti  otiosus;    /* extra bullas: ictum
                                                 * solum notat */
                               b32  vetus;      /* sinister ante tabulam
                                                 * hanc positus */
                               b32  digito;     /* homo digito novissime
                                                 * usus est, non
                                                 * moderamine vero */
                               b32  nova;       /* tabula digito mutata:
                                                 * lectio semel datur */
                               b32  ictus;      /* nondum lectus */
                               f32  ictus_x;
                               f32  ictus_y;
                               i32  intendens; /* index bullae */
                               b32  intenta;   /* dexter tractus */
                               s64  intentio_finis;
                               f32  intentio_x;
                               f32  intentio_y;
                               b32  conexum;
                   ModeramenLectio  lectio;    /* ultima data */
                               s64  tempus;
} ModeramenTactile;

vacuum
moderamen_tactile_initiare (
    ModeramenTactile* m);

/* Tabula alia: bullae tentae liberantur, baculus sinister manet. Eadem
 * tabula: solum latentes mutantur */
vacuum
moderamen_tactile_bullas_ponere (
                         ModeramenTactile* m,
           constans ModeramenTactileBulla* bullae,
                                      i32  numerus,
                                      i32  latentes);

/* moderamen verum locutum est: tabula quae nunc mutatur lectionem vacuam
 * non dat, ne bulla in eo tenta denuo pressa videatur */
vacuum
moderamen_tactile_cedere (
    ModeramenTactile* m);

/* medium bullae in fenestra huius mensurae */
vacuum
moderamen_tactile_locus (
    constans ModeramenTactileBulla* bulla,
                               i32  latitudo,
                               i32  altitudo,
                               f32* x,
                               f32* y);

/* VERUM si eventus digiti est (et mus ludi non esse debet) */
b32
moderamen_tactile_eventum_accipere (
    ModeramenTactile* m,
    constans Eventus* eventus,
                 i32  latitudo,
                 i32  altitudo);

/* Estne eventus hic digiti qui bullam tangit: depressus super bullam
 * quae adest, aut motus et solutus qui bullam iam tenet? Nihil
 * mutat */
b32
moderamen_tactile_tangit (
    constans ModeramenTactile* m,
             constans Eventus* eventus,
                          i32  latitudo,
                          i32  altitudo);

/* notitiam proximam, si quid mutatum est */
b32
moderamen_tactile_haurire (
     ModeramenTactile* m,
                  s64  tempus,
    ModeramenNotitia* notitia);

/* Ictus brevis extra bullas (rem in tabella tangere): VERUM semel, loco
 * in punctis fenestrae. Digitus ante tabulam bullarum hanc depressus
 * ictum non facit: nemo tangit quod nondum vidit */
b32
moderamen_tactile_ictum (
    ModeramenTactile* m,
                 f32* x,
                 f32* y);

/* Digitus extra bullas et extra baculum trahitur (indicem volvere):
 * VERUM quamdiu tenetur, ubi tetigit et ubi nunc est, in punctis
 * fenestrae. Qui trahit ictum numquam facit */
b32
moderamen_tactile_tractum (
    constans ModeramenTactile* m,
                          f32* ab_x,
                          f32* ab_y,
                          f32* x,
                          f32* y);

/* digiti omnes obliti (focus amissus) */
vacuum
moderamen_tactile_liberare (
    ModeramenTactile* m);

/* estne bulla haec (index tabulae) nunc pressa? */
b32
moderamen_tactile_pressa (
    constans ModeramenTactile* m,
                          i32  index);

#endif /* MODERAMEN_TACTILE_H */
