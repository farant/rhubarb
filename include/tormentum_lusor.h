/*
 * tormentum_lusor.h - tormentum (tormentum.h) personae ductae
 * (mundus_lusor.h) iunctum
 *
 * Dum tormentum agit persona stat: intentum METAM movet, oculus altus
 * super medium iactus stat, bulla saltus metam confirmat, bulla ictus
 * desinit. Volans persona per arcum fertur.
 *
 * USUS, gradu quoque (ordo servandus):
 *   mundus_lusor_oculum_curare(l, dt);
 *   tormentum_lusor_curare(i, l, dt);     dt > 0 solum
 *   l->statur = i->tormentum.status != TORMENTUM_QUIES;
 *   mundus_lusor_gradi(l, dt);
 */

#ifndef TORMENTUM_LUSOR_H
#define TORMENTUM_LUSOR_H

/* <aedilis corpus="lib/tormentum_lusor.c"/> */

#include "latina.h"
#include "mundus_lusor.h"
#include "statua_pictura.h"
#include "tormentum.h"

/* solum procul: altitudo in (x, z) et licetne ibi descendere */
nomen b32 (*TormentumLusorSolum) (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y);

nomen structura {
    f32 celeritas;           /* metae (unitates per s) */
    /* oculus altus: distantia = basis + pars mensurae iactus */
    f32 inclinatio;          /* gradus deorsum */
    f32 distantia;
    f32 distantia_per_iter;
    /* altitudo arcus: pars quae mensuram dat, et pars ad quam scopus
     * oculi tollitur */
    f32 altitudinis_pars;
    f32 scopi_pars;
} TormentumLusorMores;

nomen structura {
              Tormentum  tormentum;
    TormentumLusorMores  mores;
    TormentumLusorSolum  solum_procul;   /* NIHIL = tabula gressus */
                 vacuum* solum_procul_ctx;
} TormentumLusor;

TormentumLusorMores
tormentum_lusor_mores_ordinarii (
    vacuum);

/* @mores: NIHIL = ordinarii */
vacuum
tormentum_lusor_initiare (
                  TormentumLusor* i,
    constans TormentumLusorMores* mores);

/* tempus ad MUNDUS_LUSOR_GRADUS_OCULI coactum */
vacuum
tormentum_lusor_curare (
    TormentumLusor* i,
       MundusLusor* l,
               f32  secundae);

/* oculus quadri: dum dirigit aut numerat altus, aliter post
 * personam. Redde: FALSUM si poni non potest */
b32
tormentum_lusor_oculum_ponere (
    constans TormentumLusor* i,
       constans MundusLusor* l,
               StatuaOculus* oculus);

/* saltum petere, aut metam confirmare */
vacuum
tormentum_lusor_salire (
    TormentumLusor* i,
       MundusLusor* l);

/* ictum petere, aut tormentum desinere */
vacuum
tormentum_lusor_icere (
    TormentumLusor* i,
       MundusLusor* l);

/* Redde: FALSUM si oculus non liber est, persona non in solo stat aut
 * ambulat, aut tormentum non paratum */
b32
tormentum_lusor_incipere (
    TormentumLusor* i,
       MundusLusor* l);

/* punctum in solo circa quod mundus spectatur: persona, aut medium
 * iactus dum agit */
vacuum
tormentum_lusor_focus (
    constans TormentumLusor* i,
       constans MundusLusor* l,
                        f32* x,
                        f32* z);

/* dirigit, numerat, volat aut reficitur? */
b32
tormentum_lusor_agit (
    constans TormentumLusor* i);

#endif /* TORMENTUM_LUSOR_H */
