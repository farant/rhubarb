/* <aedilis corpus="lib/ambulator_pugna.c"/> */
/* ambulator_pugna.h - LIMACES ET CERTAMEN in mundo ambulatoris
 *
 * Certamen idem est ac in harena (pugna.h: numeri, catena ictuum,
 * impressio, limax quae in duas partitur), sed in solo vero
 * (pugna_solum.h) et cum limacibus quae per nidos in terra habitant
 * (nidi.h). Hic nihil pingitur nec sonat.
 *
 * CORPUS PERSONAE duos dominos habet. Dum persona libera est mundus
 * eam movet, ut semper (currit, salit, scandit, natat). Dum ferit,
 * vitat, imprimit, laeditur aut iacet, pugna eam movet et corpus per
 * mundus_corpus_ferre sequitur; deinde dimittitur.
 *
 * BULLAE: ictus per ambulator_pugna_ferire petitur. Saltus et ictus
 * aeris ex ipso corpore leguntur (salire_vult, icere_vult) antequam
 * mundus eos videt: saltus catenam abrumpit; ictus aeris FUGA brevis
 * et tuta fit cum limax personam videt et prope est, aliter longus
 * manet ut semper.
 *
 * SINE CORDIBUS persona paulum iacet, limaces eam obliviscuntur,
 * deinde ibidem cum cordibus plenis surgit. Extra certamen corda
 * lente redeunt; somnus ad focum omnia statim reddit.
 *
 * GIGAS RARUS (ambulator_gigas.h) eodem certamine pugnat, si quadrum
 * mores eius dat.
 *
 * TEMPUS: gradus fixi PUGNA_DT; residuum inter quadra manet et
 * pictura inter 'prior' et 'pugna' per 'pars' interpolat.
 */

#ifndef AMBULATOR_PUGNA_H
#define AMBULATOR_PUGNA_H

#include "latina.h"
#include "ambulator_asseclae.h"
#include "ambulator_gigas.h"
#include "ambulator_praeda.h"
#include "mundus_lusor.h"
#include "nidi.h"
#include "pugna.h"
#include "pugna_solum.h"
#include "sors.h"

/* limaces simul ex nidis; partitae locum in serie pugnae habent */
#define AMBULATOR_PUGNAE_LIMACES  XII
#define AMBULATOR_PUGNAE_NIDI     XII

/* nidus cuius limaces nunc adsunt */
nomen structura {
    b32 adest;
    s32 cella_x;
    s32 cella_z;
    f32 x;
    f32 z;
} AmbulatorNidusVivus;

/* post gradum quemque: eventus pugnae ornandi */
nomen vacuum (*AmbulatorPugnaeGradus) (
            vacuum* contextus,
    constans Pugna* pugna);

/* in gradu ipso, post creaturas et gigantem, ante comites et praedam:
 * hic missilia volant, et quos vincunt eodem gradu nummos spargunt */
nomen vacuum (*AmbulatorPugnaeMissilia) (
                 vacuum* contextus,
                  Pugna* pugna,
    constans PugnaMores* mores);

nomen structura {
                    Pugna pugna;
                    Pugna prior;          /* ante gradum ultimum */
                      f32 pars;           /* 0 .. 1 inter eos */
               PugnaSolum solum;
                     Nidi nidi;
        AmbulatorAsseclae asseclae;
          AmbulatorPraeda praeda;
           AmbulatorGigas gigas;      /* aut nullus */
      AmbulatorNidusVivus vivi[AMBULATOR_PUGNAE_NIDI];
                     Sors sors;
                      f32 residuum;
                      f32 nidorum_mora;
                      b32 quaesitum;      /* nidi iam semel quaesiti:
                                           * novi solum procul */
                      b32 fert;           /* pugna corpus tenet */
                      b32 licuit;         /* gradu ultimo */
                      b32 ictus;          /* petitiones pendentes */
                      b32 saltus;
                      b32 fuga;
                      f32 quies;          /* secundae sine certamine */
                      f32 sanatio;
                      f32 conspicua;      /* secundae: corda pinguntur */
  AmbulatorPugnaeMissilia missilia;       /* NIHIL licet */
    AmbulatorPugnaeGradus post_gradum;    /* NIHIL licet */
                  vacuum* contextus;
} AmbulatorPugna;

/* quae vocans quoque quadro dat */
nomen structura {
        constans PugnaMores* mores;
       constans MundusSolum* solum;       /* tabula gressus */
             NidiLocusAptus  aptus;       /* ubi nidus esse possit */
                     vacuum* contextus;
                        b32  licet;       /* persona pugnare potest */
                        f32  secundae;
                             /* gigas rarus; mores NIHIL: nullus */
              constans GigasMores* gigantis;
  constans AmbulatorGigantesMores* gigantes;
                   NidiLocusAptus  gigantis_aptus;
                             /* NIHIL: comites nulli */
                constans Peculium* peculium;
                              f32  celeritas;   /* cursus personae */
                             /* NIHIL: nemo nummos spargit */
    constans AmbulatorPraedaMores* praeda;
} AmbulatorPugnaeQuadrum;

/* @a non movendum: pugna in solum eius spectat */
vacuum
ambulator_pugna_incipere (
          AmbulatorPugna* a,
     constans PugnaMores* mores,
                     i64  semen);

/* ictus; in aere impressio */
vacuum
ambulator_pugna_ferire (
    AmbulatorPugna* a);

/* limax aut gigas personam nunc petit? */
b32
ambulator_pugna_pugnatur (
    constans AmbulatorPugna* a);

/* limaces vivae, gigante non numerato */
i32
ambulator_pugna_limaces (
    constans AmbulatorPugna* a);

/* quoque quadro, ANTE mundus_gradi. Redde: limaces aut certamen
 * adsunt (quadrum denuo pingendum) */
b32
ambulator_pugna_curare (
                      AmbulatorPugna* a,
                         MundusLusor* lusor,
     constans AmbulatorPugnaeQuadrum* q);

/* corda omnia statim plena et paulum conspicua (nox ad focum acta).
 * Qui iacet ipse surgit: nihil */
vacuum
ambulator_pugna_corda_implere (
          AmbulatorPugna* a,
     constans PugnaMores* mores);

/* limaces omnes tollere, corpus dimittere (persona alio lata est) */
vacuum
ambulator_pugna_purgare (
    AmbulatorPugna* a,
       MundusLusor* lusor);

#endif /* AMBULATOR_PUGNA_H */
