/* vorago_campus.h - CAMPUS VORAGINIS ut data ex plagula STML: quae res
 * ubi stent, quam celeriter foramen crescat, unde spectetur
 *
 *   <campus titulus="The meadow" aspectus="pratum" radius="21">
 *     <foramen x="0" z="0" radius="0.5" incrementum="0.5"/>
 *     <oculus distantia="9" recessus="5.5" inclinatio="54"
 *             angulus="38"/>
 *     <copia id="acervus">
 *       <res forma="palus" x="-0.5"/>
 *       <res forma="palus" x="0.5" gradus="90"/>
 *     </copia>
 *     <pone copia="acervus" x="4" z="-2" gradus="30"/>
 *     <res forma="saxum_3" mensura="0.6" x="2" z="1"/>
 *     <res forma="palus" x="0" z="5" numerus="8" passus_x="1.2"/>
 *     <murus x="0" z="-4" radius="3" ordines="10"/>
 *   </campus>
 *
 * LOCUS rei: x dextrorsum, z ad spectatorem, y PES supra solum
 * (absens: 0). Quod in altero stat, y suum habet; ante ludum omnia
 * considunt.
 *
 * VERSIO circa axem verticalem: 'gradus', aut exacte 'versio_y' et
 * 'versio_w' (quaternio).
 *
 * ORDO: 'numerus' rerum, quaeque 'passus_*' a priore. COPIA: res quae
 * simul ponuntur ('pone'), etiam saepius; copia copiam non habet.
 *
 * MURUS: turris (cum 'radius') aut murus rectus (cum 'x_finis',
 * 'z_finis'), vorago_murus.h. Lapis quisque res est, post res ceteras
 * quae ante eum in plagula sunt.
 *
 * ID nihil est: res numero suo, ordine plagulae, noscuntur.
 *
 * Forma: vorago.canon. Lector strictus est; causa Anglice, cum linea.
 * Numeri plagulae et campus idem bita eadem in omni machina dant.
 */

#ifndef VORAGO_CAMPUS_H
#define VORAGO_CAMPUS_H

/* <aedilis corpus="lib/vorago_campus.c"/> */

#include "latina.h"
#include "chorda.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "stereometria.h"
#include "vorago_formae.h"
#include "vorago_mores.h"
#include "vorago_murus.h"

#define VORAGO_FORMAE_MAXIMAE  LXIV     /* diversae in campo uno */
#define VORAGO_RES_MAXIMAE     2048u
#define VORAGO_MURI_MAXIMI     XVI
#define VORAGO_RADIUS_MAXIMUS  60.0f
#define VORAGO_CAUSA_MAXIMA    CC       /* STML_STRICTE_CAUSA */
#define VORAGO_TITULUS_MAXIMUS  LXIV

/* quale solum et quid circa campum: picturae solius */
nomen enumeratio {
    VORAGO_ASPECTUS_PRATUM = ZEPHYRUM,
    VORAGO_ASPECTUS_POMARIUM,
    VORAGO_ASPECTUS_OVILE,
    VORAGO_ASPECTUS_FORUM,
    VORAGO_ASPECTUS_LAPICIDINA,
    VORAGO_ASPECTUS_TURRIS,
    VORAGO_ASPECTUS_CASTRUM,
    VORAGO_ASPECTUS_NUMERUS
} VoragoAspectus;

nomen structura {
                      i32 forma;
                      f32 mensura;
                      f32 x;
                      f32 y;
                      f32 z;
    StereometriaQuaternio versio;    /* circa axem verticalem */
                      i32 murus;     /* index + I; ZEPHYRUM: res
                                      * soluta */
                      i32 cellula;   /* in muro */
} VoragoRes;

nomen structura {
         character titulus[VORAGO_TITULUS_MAXIMUS];  /* Anglice */
    VoragoAspectus aspectus;
               f32 radius;           /* res et foramen intra hunc circa
                                      * originem */
               f32 foramen_x;        /* initium */
               f32 foramen_z;
       VoragoMores mores;            /* ordinarii, plagula mutati */
       VoragoForma formae[VORAGO_FORMAE_MAXIMAE];
               i32 formarum;
         VoragoRes res[VORAGO_RES_MAXIMAE];
               i32 numerus;
       VoragoMurus muri[VORAGO_MURI_MAXIMI];
               i32 murorum;
         character causa[VORAGO_CAUSA_MAXIMA];
} VoragoCampus;

/* titulus solus (quem homo legit), nulla forma structa. FALSUM si
 * plagula legi nequit */
b32
vorago_campus_inscriptio (
       chorda  textus,
    character  titulus[VORAGO_TITULUS_MAXIMUS],
      Piscina* piscina);

/* FALSUM si plagula recusatur aut memoria deficit: tunc causa plena,
 * cetera non adhibenda */
b32
vorago_campus_legere (
          chorda  textus,
    VoragoCampus* campus,
         Piscina* piscina);

/* pars solida rei, magnitudine sua, origine in medio imi. @pars infra
 * campus->formae[...].partium; @convexum vivat dum forma */
CorporaConvexumExitus
vorago_rei_pars (
    constans VoragoCampus* campus,
                      i32  res,
                      i32  pars,
          CorporaConvexum* convexum,
             CorporaForma* forma);

/* radius foraminis per quod res recta cadere possit */
f32
vorago_rei_latitudo (
    constans VoragoCampus* campus,
                      i32  res);

/* idem circa medium formae, quomodocumque res iacet; rei simplicis:
 * latitudo */
f32
vorago_rei_ambitus (
    constans VoragoCampus* campus,
                      i32  res);

#endif /* VORAGO_CAMPUS_H */
