/* harena_circus.h - SOLUM CIRCI: solum hypogei quod in vehiculis
 * certatur, gyris tribus contra ceteras personas
 *
 * Vehiculum ipsum in vehiculum.h, via in curriculum.h et
 * harena_circus_campus.h; hic certamen: initium, gyri, ordo, aemuli,
 * glandes, limaces, casus. Ut in harena_carrus.h pugna_gradi non
 * vocatur: Pugna vitas fert, et pictura ac soni ex ea legunt.
 *
 * NEMO PERDIT: quisquis metam attingit, descendit; locus melior plures
 * glandes dat. CASUS tempus solum adimit: post lacunam reditur. LIMAX
 * in via vehiculum contorquet, nisi impulsus durat: tum ipse perit.
 *
 * CLAVUS ex PugnaVoluntas (acta eadem manent): x directio, z negativa
 * (sursum) aut saltus pedale, z positiva aut ictus frenum, fuga
 * salticulus et lapsus.
 */
#ifndef HARENA_CIRCUS_H
#define HARENA_CIRCUS_H

/* <aedilis corpus="lib/harena_circus.c"/> */

#include "latina.h"
#include "harena_circus_campus.h"
#include "piscina.h"
#include "pugna.h"
#include "vehiculum.h"

#define HARENA_CIRCI_CURRUS      VI
#define HARENA_CIRCI_GYRI        III
#define HARENA_CIRCI_PRAELUDIUM  CCX      /* gradus ante initium */
#define HARENA_CIRCI_NUMERUS     CL       /* ex quibus III II I */
#define HARENA_CIRCI_FINIS       CC       /* post metam */

/* quid vehiculo hoc gradu praeter VEHICULUM_* acciderit */
#define HARENA_CIRCUS_CECIDIT    0x01u
#define HARENA_CIRCUS_REDIIT     0x02u
#define HARENA_CIRCUS_GLANS      0x04u
#define HARENA_CIRCUS_TORTUS     0x08u    /* limax eum contorsit */
#define HARENA_CIRCUS_LIMACEM    0x10u    /* ipse limacem stravit */
#define HARENA_CIRCUS_CONCURSUS  0x20u
#define HARENA_CIRCUS_GYRUS      0x40u
#define HARENA_CIRCUS_META       0x80u

nomen structura {
        Vehiculum corpus;
    VehiculiMores mores;               /* aemuli sui; lusoris communes */
     CurriculiDux dux;
              f32 s;                   /* in linea */
              f32 progressus;          /* a linea initii; ante eam
                                        * negativus */
              i32 gyrus;               /* ab I */
              i32 ordo;                /* 0 primus */
              i32 quies;               /* gradus ante reditum */
              i32 meta;                /* gradus quo pervenit; 0:
                                        * nondum */
              i32 eventus;             /* VEHICULUM_* hoc gradu */
              i32 res;                 /* HARENA_CIRCUS_* hoc gradu */
              i32 pedale_tentum;       /* gradus, ante initium */
} HarenaCircusCurrus;

nomen structura {
    HarenaCircusCampus campus;
    HarenaCircusCurrus currus[HARENA_CIRCI_CURRUS];
                                       /* lusores primi */
                   s32 profunditas;
                   i32 lusores;
                   i32 passus;         /* ab initio soli */
                   i32 captae[HARENA_CIRCI_GLANDES];
                                       /* 0: adest */
                   i32 strati[HARENA_CIRCI_LIMACES];
                                       /* gradus ante reditum */
                   i32 pervenerunt;
                   i32 capti;          /* hoc gradu, in peculium */
                   i32 summa;
                   i32 finis;          /* gradus post metam lusorum */
} HarenaCircus;

/* suntne ex solis a latere quaedam circi? quodque @per_circos-um
 * eorum quae @per_carros reliquit; I omnia, ZEPHYRUM nullum. Secundum
 * est primum (cum III, II, II: 8, 20, 32), ne solum II umquam sit */
b32
harena_circus_solum_est (
    s32 per_sola,
    s32 per_carros,
    s32 per_circos,
    s32 profunditas);

/* @circus initio vacuus (memset); viae memoria ex @piscina iterum
 * adhibetur. FALSUM: memoria deest */
b32
harena_circus_incipere (
             HarenaCircus* circus,
                    Pugna* pugna,
     constans PugnaMores* mores,
  constans VehiculiMores* vehiculi,
                      i64  semen,
                      s32  profunditas,
                  Piscina* piscina);

vacuum
harena_circus_gradi (
               HarenaCircus* circus,
                      Pugna* pugna,
    constans VehiculiMores* vehiculi,
    constans PugnaVoluntas* voluntates);

b32
harena_circus_peractum (
    constans HarenaCircus* circus);

/* @adest FALSUM: currus eius aemulus fit */
vacuum
harena_circus_socium_ponere (
           HarenaCircus* circus,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

/* glandes praemii: @ordo 0 primus */
i32
harena_circi_praemium (
    i32 ordo);

/* dux qui curriculum perficit, per clavum lusoris */
PugnaVoluntas
harena_circus_automaton (
    constans HarenaCircus* circus,
                      i32  athleta);

#endif /* HARENA_CIRCUS_H */
