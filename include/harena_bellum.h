/* harena_bellum.h - SOLUM BELLI: campus quem flumen hostium transit;
 * turres sociae eos petunt, lusor ab uno fine ad alterum it
 *
 * Loco hypogei soliti. Omnes hostes necare nemo potest: semper novi
 * veniunt. Lusor:
 *   I.   per tramites ad AREAM mediam it (harena_bellum_campus.h);
 *   II.  SIGNUM ibi per triginta secundas defendit (propositum.h): dum
 *        defenditur, hostes ad id currunt;
 *   III. repagulum cadit, ad SCALAM in fine altero it.
 * Turris dormiens expergiscitur cum lusor adit.
 *
 * Instrumenta ludum nesciunt: trames.h, caterva.h, turres.h,
 * propositum.h. Hic: quomodo coeant.
 *
 * POTENTIAE lusoris (glandes, elementa, comites) modulos suos habent
 * qui HarenaHypogeum legunt: 'facies' eis solum sine cubiculis est.
 *
 * Casus: vocans resurgere iubet; certamen signi peractum manet. Eadem
 * voluntates eundem statum dant.
 */
#ifndef HARENA_BELLUM_H
#define HARENA_BELLUM_H

/* <aedilis corpus="lib/harena_bellum.c"/> */

#include "latina.h"
#include "caterva.h"
#include "collisio.h"
#include "harena_bellum_campus.h"
#include "harena_hypogeum.h"
#include "propositum.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "turres.h"

#define HARENA_BELLI_CAPSAE   XXXII
#define HARENA_BELLI_FINIS    XXX      /* gradus in scala */
#define HARENA_BELLI_SECUNDAE 30.0f    /* signum defendendum */

nomen structura {
                   s32 profunditas;
    HarenaBellumCampus campus;
               Caterva caterva;
          CatervaMores catervae;       /* ex profunditate */
                Turres turres;
           TurresMores turrium;
            Propositum signum;
                   b32 patet;          /* repagulum cecidit */
                   f32 patet_tempus;
                   b32 excitata;       /* turris hoc gradu */
                   f32 lusor_x;        /* primus: sono */
                   f32 lusor_z;
                   i32 finis;          /* gradus in scala; 0: nondum */
                   f32 levatio;        /* secundae: socius levatur */
                   s32 nummi;          /* hic capti: vocans numerat et
                                        * coercet (flumen sine fine) */
         CollisioCapsa capsae[HARENA_BELLI_CAPSAE];
                   i32 capsarum;
                   i32 repaguli_capsa;
            PugnaTerra terra;
        HarenaHypogeum facies;
} HarenaBellum;

/* ex solis solitis: primum VII, inde quodque @per_sola; ubi profunditas
 * per III dividitur (gigas) numquam. ZEPHYRUM: nullum */
b32
harena_bellum_solum_est (
    s32 per_sola,
    s32 profunditas);

/* solum novum; athletae vitam servant */
vacuum
harena_bellum_incipere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas);

/* gradus unus, pugna inclusa; missilia lusoris vocantis sunt */
vacuum
harena_bellum_gradi (
              HarenaBellum* b,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates);

b32
harena_bellum_peractum (
    constans HarenaBellum* b);

/* post PUGNA_PERDITA: in castris, aut in area si signum peractum est */
vacuum
harena_bellum_resurgere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores);

vacuum
harena_bellum_socium_ponere (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

PugnaVoluntas
harena_bellum_automaton (
    constans HarenaBellum* b,
           constans Pugna* pugna,
                      i32  athleta);

/* status in numero uno, pugna exclusa */
i32
harena_bellum_signatura (
    constans HarenaBellum* b);

#endif /* HARENA_BELLUM_H */
