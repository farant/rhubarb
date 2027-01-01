/* heros_scaenae.h - SCAENAE: res omnes quas heros in ludis agit
 *
 * Una lege omnes: cycli cuncti statuae, deinde clivus, scalae, saltus,
 * unda, sella, arcus. Vestis laxa vere simulatur. Nihil pingitur: qui
 * pingit (tools/heros_theatrum.c) locationem ab hoc accipit, qui
 * iudicat vitia.
 *
 * Vitia: motus_iudex.h, vestis_iudex.h, et metae quas manus aut pes
 * non attingit (ansae sellae, arcus, solum clivi).
 */
#ifndef HEROS_SCAENAE_H
#define HEROS_SCAENAE_H

/* <aedilis corpus="lib/heros_scaenae.c"/> */

#include "latina.h"
#include "harena_iactus.h"
#include "harena_iactus_pictura.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include "pannus_statua.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"

nomen enumeratio {
    HEROS_SCAENA_CYCLUS = ZEPHYRUM,
    HEROS_SCAENA_CLIVUS,
    HEROS_SCAENA_SCALAE,
    HEROS_SCAENA_SALTUS,
    HEROS_SCAENA_UNDA,
    HEROS_SCAENA_SELLA,
    HEROS_SCAENA_ARCUS
} HerosScaenaGenus;

#define HEROS_CLIVUS        0.42f    /* altum per longum */
#define HEROS_GRADUS_ALTUM  0.18f
#define HEROS_GRADUS_LONGUM 0.42f
#define HEROS_SCAENAE_VITIA  XVI
#define HEROS_SCAENAE_MAXIMAE  LXIV

nomen structura {
          character titulus[XXXII];      /* "walk": et nomen plagulae */
                i32 genus;
                s32 cyclus;
                i32 natura;              /* MOTUS_* */
                f32 duratio;
                f32 celeritas;           /* mundi, prorsum */
                b32 murus;
} HerosScaena;

nomen structura {
             character genus[XVI];       /* "clothes", "limit" ... */
             character pars[XXXII];      /* "shin": sine latere */
             character sententia[CXXVIII];
                   f32 tempus;
                   f32 modus;            /* centesimae altitudinis aut
                                          * gradus */
    StereometriaVector locus;            /* mundi, quo tempore fit */
} HerosScaenaeVitium;

nomen structura HerosScaenae HerosScaenae;

/* NIHIL: figura sine ossibus heroum, aut memoria deest. @statua et
 * @tituli vivant dum scaenae */
HerosScaenae*
heros_scaenas_creare (
     Statua* statua,
     chorda* tituli,
    Piscina* piscina);

i32
heros_scaenarum_numerus (
    constans HerosScaenae* s);

constans HerosScaena*
heros_scaena (
    constans HerosScaenae* s,
                      i32  index);

/* unitates mundi per altitudinem figurae */
f32
heros_scaenarum_altitudo (
    constans HerosScaenae* s);

/* FALSUM: memoria deest */
b32
heros_scaenam_incipere (
    HerosScaenae* s,
             i32  index);

/* Gradus unus, 1/60 s. @locata: figura in mundo; @velum: pannus, aut
 * statua NIHIL. Valent usque ad gradum proximum.
 * Redde: FALSUM cum scaena finita est */
b32
heros_scaenam_gradi (
    HerosScaenae* s,
    StatuaLocata* locata,
    StatuaLocata* velum);

/* gradus quem heros_scaenam_gradi modo egit; negativus: praeparatio */
s32
heros_scaenae_gradus (
    constans HerosScaenae* s);

/* post finem: vitia, gravissima genera singula. Redde: numerus */
i32
heros_scaenam_iudicare (
          HerosScaenae* s,
    HerosScaenaeVitium* vitia,
                   i32  capacitas);

/* memoria scaenae ultimae; piscina vocantis manet */
vacuum
heros_scaenas_claudere (
    HerosScaenae* s);

/* arcus et sagitta quos ludus pingit; NIHIL extra scaenam arcus */
HarenaIactusPictura*
heros_scaenae_arcus (
      constans HerosScaenae*  s,
      constans HarenaIactus** iactus);

/* altitudo soli in @z; VERUM si scaena solum proprium habet */
b32
heros_scaenae_solum (
    constans HerosScaena* scaena,
                     f32  z,
                     b32  gradatim,
                     f32* y);

#endif /* HEROS_SCAENAE_H */
