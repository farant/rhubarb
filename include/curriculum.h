/* curriculum.h - CURRICULUM: via clausa cursuum ut linea cum
 * latitudine. Ex punctis paucis linea levis fit, in exempla fere
 * unitatis unius secta; quaestiones (ubi sum in via, quae terra, qui
 * murus) ex indice vicino respondentur, ergo via se ipsam transire
 * potest (pons).
 *
 * Idem dux vehiculorum: quid automaton in clavo teneat.
 *
 * Fluitantia stricta, ut vehiculum.h.
 *
 * USUS:
 *   curriculum_struere(&c, puncta, numerus, piscina);
 *   curriculum_laminam_addere(&c, s, latus, longitudo, dimidium,
 *       VEHICULI_SOLUM_IMPULSUS);
 *   campus = curriculum_campus(&c);       (vehiculum_gradi)
 *   curriculum_quaerere(&c, x, y, z, &vestigium, &locus);
 */
#ifndef CURRICULUM_H
#define CURRICULUM_H

/* <aedilis corpus="lib/curriculum.c"/> */

#include "latina.h"
#include "piscina.h"
#include "vehiculum.h"

#define CURRICULI_LAMINAE XXIV

nomen enumeratio {
    CURRICULI_MURUS = ZEPHYRUM,       /* ora viae murum habet */
    CURRICULI_PRAECEPS                /* ora viae in vacuum cadit */
} CurriculiOra;

/* punctum quo via transit; cetera usque ad punctum proximum valent,
 * latitudo et transversum lente mutantur */
nomen structura {
             f32 x;
             f32 y;
             f32 z;
             f32 dimidium;            /* latitudo viae a media linea */
             f32 limbus;              /* solum molle extra viam */
             f32 transversum;         /* latus dextrum per unitatem
                                       * sursum */
    CurriculiOra sinistra;
    CurriculiOra dextra;
             b32 hiatus;              /* nulla via: transilitur */
} CurriculiPunctum;

nomen structura {
             f32 x;
             f32 y;
             f32 z;
             f32 ante_x;              /* longitudo I in plano */
             f32 ante_z;
             f32 clivus;              /* y per unitatem in plano */
             f32 curvatura;           /* dextrorsum positiva, 1/radius */
             f32 dimidium;
             f32 limbus;
             f32 transversum;
    CurriculiOra sinistra;
    CurriculiOra dextra;
             b32 hiatus;
             b32 labrum;              /* post hoc via statim cadit */
             i32 punctum;             /* ex quo ortum est */
} CurriculiExemplum;

/* pars viae cum solo proprio */
nomen structura {
              f32 s;                  /* initium in linea */
              f32 longitudo;
              f32 latus;              /* medium; dextra positiva */
              f32 dimidium;
    VehiculiSolum solum;
} CurriculiLamina;

nomen structura {
    CurriculiExemplum* exempla;
                  i32  capacitas;     /* tenetur, non liberatur */
                  i32  numerus;
                  f32  gradus;        /* inter exempla, in plano */
                  f32  longitudo;
      CurriculiLamina  laminae[CURRICULI_LAMINAE];
                  i32  laminarum;
} Curriculum;

nomen structura {
    f32 s;                            /* via in linea, 0 .. longitudo */
    f32 latus;                        /* a media linea, dextra positiva */
    f32 altitudo;                     /* viae sub puncto */
    f32 ante_x;
    f32 ante_z;
    f32 dextra_x;
    f32 dextra_z;
    f32 clivus;
    f32 transversum;
    f32 dimidium;
    f32 limbus;
    s32 index;                        /* exemplum */
} CurriculiLocus;

/* linea clausa (post ultimum primum) per puncta. @c initio vacuum
 * (memset); iterum structum memoriam suam servat. FALSUM: puncta
 * pauciora IV aut memoria */
b32
curriculum_struere (
                  Curriculum* c,
    constans CurriculiPunctum* puncta,
                          i32  numerus,
                      Piscina* piscina);

b32
curriculum_laminam_addere (
       Curriculum* c,
              f32  s,
              f32  latus,
              f32  longitudo,
              f32  dimidium,
    VehiculiSolum  solum);

/* via ante @s per @ascensus crescit ad @altitudo, deinde statim cadit;
 * post eam @hiatus unitates sine via. Inclinatio lateralis ibi nulla
 * sit */
vacuum
curriculum_salientem_ponere (
    Curriculum* c,
           f32  s,
           f32  ascensus,
           f32  altitudo,
           f32  hiatus);

/* s in circulum reducta */
f32
curriculi_circulus (
    constans Curriculum* c,
                    f32  s);

/* locus in linea ad @s et @latus */
vacuum
curriculum_ad (
    constans Curriculum* c,
                    f32  s,
                    f32  latus,
         CurriculiLocus* locus,
     StereometriaVector* punctum);

/* punctum in linea; @vestigium negativum: ubique quaeritur, aliter
 * prope eum indicem solum. Notat novum */
vacuum
curriculum_quaerere (
    constans Curriculum* c,
                    f32  x,
                    f32  y,
                    f32  z,
                    s32* vestigium,
         CurriculiLocus* locus);

/* functiones vehiculi; curriculum vivat dum campus */
VehiculiCampus
curriculum_campus (
    constans Curriculum* c);

nomen structura {
    f32 peritia;                      /* 0 .. 1: lineam et lapsus */
    f32 latus;                        /* mos proprius: -1 .. 1 viae */
    /* memoria */
    b32 labitur;
    f32 haeret;                       /* quam diu stet */
    f32 retro;                        /* tempus recedendi */
} CurriculiDux;

/* voluntas automati. @vitandum: latus quod vitat (alius ante eum),
 * @vitat: num adsit */
VehiculiVoluntas
curriculum_ducere (
          constans Curriculum* c,
           constans Vehiculum* v,
       constans VehiculiMores* mores,
                 CurriculiDux* dux,
                          b32  vitat,
                          f32  vitandum,
                          f32  dt);

#endif /* CURRICULUM_H */
