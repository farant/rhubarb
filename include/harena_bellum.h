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
 * BELLUM ALTUM (harena_bellum_altum_facere): pro
 * signo DUCES vincendi sunt, gigantes et truces minores qui singuli aut
 * bini per tramites veniunt. Decimo victo repagulum cadit. Cum lusore
 * uno COMMILITO pugnat (commilito.h), athleta I: persona alia, artes ex
 * semine. Cursus perditur cum ambo iacent. Primo adventu SCAENA agitur:
 * commilito accurrit et loquitur, campus interim stat.
 *
 * Instrumenta ludum nesciunt: trames.h, caterva.h, turres.h,
 * propositum.h, commilito.h. Hic: quomodo coeant.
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
#include "commilito.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "harena_bellum_campus.h"
#include "harena_hypogeum.h"
#include "propositum.h"
#include "pugna.h"
#include "pugna_mores.h"
#include "scaena_sermonis.h"
#include "sors.h"
#include "turres.h"

#define HARENA_BELLI_CAPSAE   XXXII
#define HARENA_BELLI_FINIS    XXX      /* gradus in scala */
#define HARENA_BELLI_SECUNDAE 30.0f    /* signum defendendum */
#define HARENA_BELLI_DUCES    II       /* simul in campo */
#define HARENA_BELLI_VINCENDI X        /* duces, ut repagulum cadat */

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
                   b32 altum;          /* duces, non signum */
                 Gigas duces[HARENA_BELLI_DUCES];
                   i32 ducum_tramites[HARENA_BELLI_DUCES];
                   f32 ducum_tecti[HARENA_BELLI_DUCES];   /* secundae:
                                    * extra schirmum nihil patitur */
                   f32 ducum_spatia[HARENA_BELLI_DUCES];  /* a lusore
                                        * primo */
                   f32 cadavera[HARENA_BELLI_DUCES];  /* secundae */
            GigasMores ducum_mores[II];               /* per GigasGenus */
                   b32 truces_licent;
                  Sors sors;
                   f32 ducis_mora;     /* usque ad proximum */
                   i32 missi;
                   i32 victi;
                   i32 victus;         /* hoc gradu: locus ducis + I */
             Commilito commilito;
                   b32 commilitonem_habet;  /* etiam si socius locum
                                             * eius tenet */
        ScaenaSermonis scaena;              /* adventus eius */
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


/* post harena_bellum_incipere: duces pro signo. @truces NIHIL: gigantes
 * lapidei soli */
vacuum
harena_bellum_altum_facere (
           HarenaBellum* b,
    constans GigasMores* lapidei,
    constans GigasMores* truces);

/* commilito athleta I fit, nisi iam duo sunt; persona non @vetita. Tum
 * scaena incipit */
vacuum
harena_bellum_commilitonem_vocare (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  personarum,
                    i32  vetita);

/* quid commilito hoc gradu velit; ictus ducum vitat */
vacuum
harena_bellum_commilito_velle (
      HarenaBellum* b,
    constans Pugna* pugna,
     PugnaVoluntas* voluntas,
    IactusVoluntas* iactus);

/* VERUM si corpus @altitudo altum in (@x, @z) a lusoribus videri
 * nequit: extra schirmum (16:9 aut paulo latiorem) cum margine, ubicumque
 * lusor (aut duo) stat. Dux novus tali loco intrat */
b32
harena_bellum_extra_visum (
    constans HarenaBellum* b,
           constans Pugna* pugna,
                      f32  x,
                      f32  z,
                      f32  altitudo);

/* scaena agitur: pro harena_bellum_gradi. Lusor stat, commilito
 * accurrit, hostes absunt a gradu (locus et vita manent). @pergit,
 * @omittit: bullae tentae */
vacuum
harena_bellum_scaenam_gradi (
           HarenaBellum* b,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  pergit,
                    b32  omittit);

b32
harena_bellum_scaena_agitur (
    constans HarenaBellum* b);

constans GigasMores*
harena_bellum_ducis_mores (
    constans HarenaBellum* b,
                      i32  index);

/* tam prope lusorem primum ut sonet et vita eius monstretur */
b32
harena_bellum_dux_auditur (
    constans HarenaBellum* b,
                      i32  index);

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

/* post PUGNA_PERDITA: in castris, aut in area si signum peractum est;
 * duces qui stabant abeunt, victi numerantur */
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
