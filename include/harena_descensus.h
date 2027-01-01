/* harena_descensus.h - DESCENSUS UNUS IN HYPOGEUM: sola generata et
 * sola a latere in ordine, casus et resurrectio, exitus sursum
 *
 * Nec fenestram nec picturam novit. Ludus proprius (tools/harena.c) aut
 * ludus alius (ambulator: spelunca in rupe) eum agit: semen et locum
 * dat, lusores cum vita sua mittit, viaticum in fine recipit.
 *
 * USUS:
 *   harena_descensus_creare(&d, piscina);
 *   d.exitus_licet = VERUM;          (scala prima foras ducit)
 *   harena_descensus_incipere(&d, &pugna, &mores,
 *       harena_descensus_semen(semen, x, z), I);
 *   quoque gradu:
 *     eventus = harena_descensus_gradi(&d, &pugna, &mores, voluntates,
 *         dimidium);
 *     LOCUS_NOVUS: pictura ab initio; FORAS: harena_hypogeum_viaticum
 *     (&d.hypogeum, &pugna, &v) et lusores redeunt.
 */
#ifndef HARENA_DESCENSUS_H
#define HARENA_DESCENSUS_H

/* <aedilis corpus="lib/harena_descensus.c"/> */

#include "latina.h"
#include "gigas_mores.h"
#include "harena_bellum.h"
#include "harena_carrus.h"
#include "harena_circus.h"
#include "harena_dolia.h"
#include "harena_elementa.h"
#include "harena_fauces.h"
#include "harena_furtum.h"
#include "harena_hypogeum.h"
#include "harena_iactus.h"
#include "harena_machinae.h"
#include "harena_merces.h"
#include "harena_ordo.h"
#include "harena_saltus.h"
#include "harena_turba.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "pugna.h"
#include "vehiculum.h"
#include "pugna_ictus.h"

#define HARENA_DESCENSUS_CASUS   45u    /* gradus post casum: tum demum
                                         * ictus novus resuscitat */

/* quae vocans tenet et inter gradus mutare potest */
nomen structura {
           constans PugnaMores* pugnae;
        constans HypogeumMores* incolarum;
           constans GigasMores* gigantis;     /* NIHIL: gigas abest */
           constans GigasMores* truces;       /* NIHIL: lapideus
                                               * semper */
    constans HarenaMercesMores* mercium;      /* NIHIL: nec glandes nec
                                               * mercator */
    constans HarenaIactusMores* iactus;       /* NIHIL: nemo iacit */
  constans HarenaElementaMores* elementa;     /* NIHIL: nulla */
    constans HarenaFaucesMores* fauces;      /* NIHIL: nemo foramen fit */
        constans VehiculiMores* vehiculorum;  /* NIHIL: nullus circus */
                           s32  saltus_per;   /* HarenaMores */
                           s32  carrus_per;
                           s32  vorago_per;
                           s32  bellum_per;
                           s32  circus_per;
                           s32  furtum_per;
                           s32  ludicrum_per;
                           s32  asseclae;     /* quot lusor habeat: sine
                                               * eis furtum abest */
                           s32 turba_per;
                           s32 turba_puncta; /* minimum */
                           s32 puncta;       /* lusoris primi impensa */
                           s32 machinae;     /* harena.machinae */
} HarenaDescensusMores;

nomen enumeratio {
    HARENA_DESCENSUS_PERGIT = ZEPHYRUM,
    HARENA_DESCENSUS_LOCUS_NOVUS,         /* pugna et locus alia sunt */
    HARENA_DESCENSUS_FORAS,               /* lusores exierunt */
    HARENA_DESCENSUS_FRACTUS
} HarenaDescensusEventus;

nomen structura {
    HarenaHypogeum hypogeum;
      HarenaMerces merces;         /* per cursum totum */
      HarenaIactus iactus;         /* 'voluntates' vocans ante gradum
                                     * quemque ponit */
    HarenaElementa  elementa;
        PugnaIctus  ictus;          /* 'modi' lusorum vocans ponit */
      HarenaFauces* fauces;        /* 'petunt' ut iactus.voluntates;
                                    * quotiens: merces.peculium.res */
      HarenaSaltus* saltus;
           Piscina* piscina;
       HarenaDolia* dolia;         /* corpora doliorum, soli cuiusque */
    HarenaMachinae* machinae;      /* valvae et lucernae */
               b32  in_saltu;       /* nunc; hypogeum exspectat */
      HarenaCarrus* carrus;
               b32  in_carro;       /* item; numquam ambo */
      HarenaVorago* vorago;
               b32  in_voragine;    /* item */
      HarenaBellum* bellum;
               b32  in_bello;       /* item; oculus obliquus ut in
                                     * hypogeo, potentiae lusoris manent */
      HarenaCircus* circus;
               b32  in_circo;       /* item; oculus post vehiculum */
        HarenaOrdoSolorum  ordo;           /* quae sola iam fuerint */
       HarenaTurba* turba;
               b32  in_turba;       /* item, ut in_bello */
      HarenaFurtum* furtum;
               b32  in_furto;       /* item; oculus obliquus, lusor ipse
                                     * assecla sua est */
               b32 socius_exspectat;   /* in furto unus ludit */
               i64 semen;
               i32 adventus;       /* gradus in loco novo */
               i32 post_casum;        /* gradus post casum */
               b32 exitus_licet;   /* vocans ponit */
               b32 exitus_petitur; /* vocans ante gradum ponit; gradu
                                     * consumitur */
               b32 ad_exitum;      /* lusor ad scalam sursum stat et eam
                                     * spectat: monendus */
               i32 persona;        /* lusoris primi: vocans ponit;
                                     * commilito alia est */
               i32 personarum;     /* ex quot eligatur; 0: commilito
                                     * nullus venit */
} HarenaDescensus;

/* VERUM: athleta I commilito est (bellum altum), non lusor */
b32
harena_descensus_commilito_adest (
    constans HarenaDescensus* d);

/* persona athletae @k: commilitonis, aut @solita quam vocans tenet */
i32
harena_descensus_persona (
    constans HarenaDescensus* d,
                         i32  k,
                         i32  solita);

/* semen loci: in mundo uno quisque locus hypogeum suum habet */
i64
harena_descensus_semen (
    i64 semen,
    s32 x,
    s32 z);

/* @piscina: campis a latere struendis. FALSUM: memoria deest */
b32
harena_descensus_creare (
    HarenaDescensus* d,
            Piscina* piscina);

/* solum primum, lusores integri, peculium vacuum. Qui rediens suum
 * habeat: vocans d->merces postea reponit */
b32
harena_descensus_incipere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              i64  semen,
                              i32  athletarum);

/* solum quodlibet, lusores ut in viatico; refectio in scala datur */
b32
harena_descensus_ex_viatico (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              i64  semen,
          constans HarenaViaticum* viaticum);

/* solum @profunditas a latere pro hypogeo. FALSUM: campus nullus
 * probatus est, hypogeum pergit */
b32
harena_descensus_in_saltum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem in carro fossorio (harena_carrus.h) */
b32
harena_descensus_in_carrum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem foramine quod mensam et cameram devorat (harena_vorago.h) */
b32
harena_descensus_in_voraginem (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem in castello ligneo, quo bestiae ludunt */
b32
harena_descensus_in_ludicrum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem in circo vehiculorum (harena_circus.h) */
b32
harena_descensus_in_circum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem ubi lusor rapulum est (harena_furtum.h). FALSUM: duo ludunt */
b32
harena_descensus_in_furtum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* quale solum sit cum ex superiore descenditur (harena_ordo.h), quasi
 * lusor idem a primo venisset */
HarenaDescensusLocus
harena_descensus_locus (
    constans HarenaDescensusMores* mores,
                              i64  semen,
                              i32  athletarum,
                              s32  profunditas);

/* idem in campo belli (harena_bellum.h) */
b32
harena_descensus_in_bellum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* idem cum commilitone et decem ducibus; postulat mores.gigantis */
b32
harena_descensus_in_bellum_altum (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* commilito advenit et loquitur: mundus stat, cetera non scribuntur */
b32
harena_descensus_scaena_agitur (
    constans HarenaDescensus* d);

/* idem in campo turbae (harena_turba.h) */
b32
harena_descensus_in_turbam (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              s32  profunditas);

/* oculus lateralis aut suus: directiones schirmi axes mundi sunt, nemo
 * iacit */
b32
harena_descensus_oculo_alio (
    constans HarenaDescensus* d);

/* hypogeum solitum non luditur? */
b32
harena_descensus_extra_hypogeum (
    constans HarenaDescensus* d);

/* gradus unus, pugna inclusa. @dimidium: dimidia latitudo mundi visa;
 * solum soli a latere */
HarenaDescensusEventus
harena_descensus_gradi (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
           constans PugnaVoluntas* voluntates,
                              f32  dimidium);

vacuum
harena_descensus_socium_ponere (
                  HarenaDescensus* d,
                            Pugna* pugna,
    constans HarenaDescensusMores* mores,
                              b32  adest);

PugnaVoluntas
harena_descensus_automaton (
    constans HarenaDescensus* d,
              constans Pugna* pugna,
                         i32  athleta);

/* solum quod nunc luditur */
s32
harena_descensus_profunditas (
    constans HarenaDescensus* d);

/* corda plena, additis inclusis */
s32
harena_descensus_vita (
         constans HarenaDescensus* d,
    constans HarenaDescensusMores* mores);

#endif /* HARENA_DESCENSUS_H */
