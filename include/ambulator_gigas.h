/* <aedilis corpus="lib/ambulator_gigas.c"/> */
/* ambulator_gigas.h - GIGAS RARUS in mundo ambulatoris: ubi iaceat,
 * quando surgat, quando desistat
 *
 * Certamen ipsum gigas.h est. Hic solum quod mundus addit:
 *
 * SEDES ex semine mundi (nidi.h): locus planus et apertus sub rupibus,
 * procul a castellis. Unus gigas simul. Pars locorum mos est
 * (AmbulatorGigantesMores.pars): 0 nullus, 1 quam plurimi.
 *
 * Ut acervus saxorum muscosus iacet donec persona prope venit
 * (AMBULATOR_GIGANTIS_VISUS, cum mole crescens); persona procul, aut lapsa, desistit,
 * ibidem considit et vitam recuperat. Victus cadaver relinquit et diu
 * abest (mora).
 *
 * MOLES mos est (magnitudo; II: bis tantus quantus in conclavi suo):
 * gigas_mores_augere. OCULUS dum gigas vigilat leniter recedit, deinde
 * redit; ictus eius graves terram et oculum quatiunt.
 *
 * Ab ambulator_pugna.h ducitur; per se nihil pingit nec sonat.
 */

#ifndef AMBULATOR_GIGAS_H
#define AMBULATOR_GIGAS_H

#include "latina.h"
#include "constitutio.h"
#include "gigas.h"
#include "nidi.h"
#include "pugna_solum.h"
#include "terrenum.h"

#define AMBULATOR_GIGANTIS_VISUS   12.0f
#define AMBULATOR_GIGANTIS_FINIS   40.0f
/* oculus: secundae tota via recedendi, redeundi */
#define AMBULATOR_RECESSUS_MORA    1.8f
#define AMBULATOR_REDITUS_MORA     2.6f

nomen structura {
    f32 pars;        /* 0 .. 1: quota pars locorum aptorum */
    f32 mora;        /* minuta donec victus redit */
    f32 moles;       /* altitudo eius per altitudinem in conclavi */
    f32 recessus;    /* distantia oculi, dum vigilat, multiplicatur */
    f32 suspectus;   /* gradus: tum oculus tantum sursum spectat */
    f32 quassatio;   /* 0: terra oculum non quatit */
} AmbulatorGigantesMores;

nomen structura {
      Gigas gigas;
       Nidi nidi;
        s32 cella_x;       /* nidus eius qui adest */
        s32 cella_z;
        b32 victus;        /* cadaver: nidus iam vastatus */
 GigasMores mores;        /* secundum molem aucti */
        f32 via;           /* oculi recedentis: 0 .. I */
        f32 tremor;        /* unitates */
} AmbulatorGigas;

/* quae vocans ad quaerendum dat */
nomen structura {
                constans PugnaMores* pugnae;
                constans GigasMores* gigantis;
    constans AmbulatorGigantesMores* gigantes;
                constans PugnaSolum* solum;
                     NidiLocusAptus  aptus;
                             vacuum* contextus;
                                f32  propior;    /* anulus nascendi */
                                f32  ulterior;
                                f32  relictus;   /* ultra: tollitur */
} AmbulatorGigantisLocus;

AmbulatorGigantesMores
ambulator_gigantes_mores_ordinarii (vacuum);

/* modulum "gigantes" instituere et @mores (ordinarios) ligare */
b32
ambulator_gigantes_constitutio_instituere (
               Constitutio* tabula,
    AmbulatorGigantesMores* mores,
          ConstitutioCausa* causa);

/* latus cellae nidorum gigantum: una sedes per cellam */
#define AMBULATOR_GIGANTIS_CELLA  64.0f

/* quot directiones rupem prope habeant, si locus gigantem fert (planus,
 * siccus, apertus, sine castello); ZEPHYRUM: non fert */
i32
ambulator_gigantis_locum_aestimare (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* locus gigantem fert, et cella eius licet (terrenum_sedes_licet) */
b32
ambulator_gigantis_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* quoque quadro ante omnia: mores huius mundi in g->mores. Hi et ad
 * locum quaerendum et ad gradum et ad picturam tradendi sunt */
vacuum
ambulator_gigantis_mores_ponere (
                     AmbulatorGigas* g,
                constans GigasMores* gigantis,
    constans AmbulatorGigantesMores* gigantes);

/* @basis spatium gigantis ordinarii: maiori pro parte dimidia maius */
f32
ambulator_gigantis_spatium (
    constans AmbulatorGigas* g,
                        f32  basis);

/* oculum quoque quadro promovere. VERUM dum movetur */
b32
ambulator_gigantis_oculum_gradui (
    AmbulatorGigas* g,
               f32  secundae);

/* 0 .. I, initio et fine lenis: quantum oculus recesserit */
f32
ambulator_gigantis_recessus (
    constans AmbulatorGigas* g);

vacuum
ambulator_gigas_incipere (
    AmbulatorGigas* g,
               i64  semen);

/* interdum (semel per secundam): remotum tollere, proximum ponere.
 * Persona est athleta ZEPHYRUM */
vacuum
ambulator_gigas_quaerere (
                       AmbulatorGigas* g,
                                Pugna* pugna,
      constans AmbulatorGigantisLocus* locus);

/* post pugna_gradi eiusdem gradus */
vacuum
ambulator_gigas_gradui (
          AmbulatorGigas* g,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
     constans GigasMores* mores,
                     f32  dt);

/* tempus nidorum vastatorum */
vacuum
ambulator_gigas_tempus (
    AmbulatorGigas* g,
               f32  secundae);

/* vigilat, nec moritur: persona in certamine est */
b32
ambulator_gigas_vigilat (
    constans AmbulatorGigas* g);

/* movetur: quadrum denuo pingendum */
b32
ambulator_gigas_agitur (
    constans AmbulatorGigas* g);

vacuum
ambulator_gigas_purgare (
    AmbulatorGigas* g,
             Pugna* pugna);

#endif /* AMBULATOR_GIGAS_H */
