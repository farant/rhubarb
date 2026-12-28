/*
 * orbis_flumen.h - FLUMINA mundi generati: cursus leves ex aqua lata
 *                  (project-specs/orbis-spec.md, gradus IV e)
 *
 * orbis_aquam_computare dicit quo quaeque cella fluat et quot cellae
 * per eam. Hic cellae fluminum (formula.fluminis_limen) in CURSUS
 * colliguntur: lineas leves cum latitudine et libra aquae.
 *
 * CURSUS a capite (fonte aut exitu lacus) deorsum ad mare, lacum aut
 * flumen maius currit. In confluente cursus maioris areae pergit,
 * minor in puncto EODEM desinit: rete nusquam interrumpitur.
 *
 * LIBRA deorsum numquam surgit et numquam supra solum latum stat.
 * Aqua leniter tantum descendit (formula.fluminis_clivus); ubi solum
 * citius cadit, altitudo reliqua in LAPSUS breves colligitur (aqua
 * desiliens). In lacu, in mari et in pelvi parva impleta libra
 * eorum valet.
 *
 * Omnia in numeris integris: eadem fenestra eadem puncta in omni
 * machina dat.
 *
 * Exemplum:
 *   OrbisFlumina* f = orbis_flumina_computare(p, &mundus, aqua);
 *   per (k = 0; k < f->cursuum; k++)
 *       cursus f->cursus[k]: puncta f->puncta[primum ..
 *       primum + numerus - I], a fonte deorsum
 */

#ifndef ORBIS_FLUMEN_H
#define ORBIS_FLUMEN_H

/* <aedilis corpus="lib/orbis_flumen.c"/> */

#include "latina.h"
#include "piscina.h"
#include "orbis.h"

/* unitas mundi in coordinatis punctorum (x, z) */
#define ORBIS_FLUMINIS_UNITAS  1024

enumeratio {
    ORBIS_FINIS_CAPUT = 0,    /* fons: supra nullum flumen */
    ORBIS_FINIS_LACUS,
    ORBIS_FINIS_MARE,
    ORBIS_FINIS_FLUMEN,       /* in flumen maius influit */
    ORBIS_FINIS_MARGO         /* fenestra hic desinit */
};

nomen structura {
    s32 x;          /* unitates mundi * ORBIS_FLUMINIS_UNITAS */
    s32 z;
    s32 libra;      /* superficies aquae, unitates * FIXUS_UNUM */
    s32 latitudo;   /* a ripa ad ripam, unitates * FIXUS_UNUM */
    s32 lapsus;     /* > 0: ab hoc puncto ad proximum aqua tantum
                     * desilit (unitates * FIXUS_UNUM) */
} OrbisFluminisPunctum;

nomen structura {
    s32 primum;     /* index puncti primi (superioris) */
    s32 numerus;    /* puncta, >= II */
    s32 origo;      /* ORBIS_FINIS_CAPUT aut ORBIS_FINIS_LACUS */
    s32 finis;      /* ORBIS_FINIS_LACUS .. ORBIS_FINIS_MARGO */
    s32 in_cursum;  /* finis FLUMEN: cursus in quem; aliter -I */
} OrbisCursus;

nomen structura {
    OrbisFluminisPunctum* puncta;
                     s32  punctorum;
             OrbisCursus* cursus;     /* recipiens ante influentem */
                     s32  cursuum;
                     s32  lapsuum;
} OrbisFlumina;

/* flumina fenestrae 'aqua'; NIHIL si argumentum aut memoria deest.
 * Sine fluminibus: cursuum 0 */
OrbisFlumina*
orbis_flumina_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
      constans OrbisAqua* aqua);

#endif /* ORBIS_FLUMEN_H */
