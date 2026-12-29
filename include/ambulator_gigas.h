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
 * (AMBULATOR_GIGANTIS_VISUS); persona procul, aut lapsa, desistit,
 * ibidem considit et vitam recuperat. Victus cadaver relinquit et diu
 * abest (mora).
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

nomen structura {
    f32 pars;        /* 0 .. 1: quota pars locorum aptorum */
    f32 mora;        /* minuta donec victus redit */
} AmbulatorGigantesMores;

nomen structura {
    Gigas gigas;
     Nidi nidi;
      s32 cella_x;       /* nidus eius qui adest */
      s32 cella_z;
      b32 victus;        /* cadaver: nidus iam vastatus */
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

/* planus, siccus, apertus, rupibus vicinis, sine castello */
b32
ambulator_gigantis_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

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
