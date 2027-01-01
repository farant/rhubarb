#ifndef STAMEN_H
#define STAMEN_H

/*
 * stamen.h - STRATUM PLATFORMAE FILORUM: filum exsecutionis, sera
 * (exclusio mutua), signum (expergefactio), numerus nucleorum.
 * (project-specs/opifices-spec.md, sectio IV)
 *
 * REGULA DOMUS (Franus, 2026-12-22): fila SOLUM per opifices.h.
 * Haec bibliotheca fere a nemine recta via adhibetur; usus alibi
 * rationem Frano ante datam postulat.
 *
 * Implementationes: lib/stamen_posix.c (pthread: macOS et Linux),
 * lib/stamen_windows.c (Win32). iOS et Android nondum.
 *
 * Res huius bibliothecae ex malloc veniunt, non ex piscina: vita
 * earum vita ordinis operum est, et piscina dominum unum habet.
 * Nulla atomica, nulla lectio sine sera: quidquid inter fila
 * communicatur sub sera legitur et scribitur.
 */

#include "latina.h"

nomen structura Stamen       Stamen;        /* filum exsecutionis */
nomen structura StamenSera   StamenSera;    /* exclusio mutua */
nomen structura StamenSignum StamenSignum;  /* expergefactio */

nomen vacuum (*StamenFunctio) (
    vacuum* ctx);

/*
 * stamen_incipere - filum novum incipere quod f(ctx) currit
 *
 * Redde: NIHIL si f NIHIL, memoria deficit aut systema recusat.
 * Quodque filum inceptum SEMEL iungendum est (stamen_iungere).
 */
Stamen*
stamen_incipere (
    StamenFunctio  f,
           vacuum* ctx);

/*
 * stamen_summittere - filum infra cetera fila programmatis ponere
 * (VERUM) aut ad gradum ordinarium reddere (FALSUM). A quovis filo.
 *
 * Windows: gradus unus infra (THREAD_PRIORITY_BELOW_NORMAL). POSIX:
 * nihil; macOS filum tale iam infra principale currit (mensuratum).
 *
 * Redde: VERUM si systema paruit. NIHIL: FALSUM
 */
b32
stamen_summittere (
     Stamen* s,
        b32  summissum);

/* estne filum VOCANS nunc summissum? */
b32
stamen_summissum (
    vacuum);

/* finem fili exspectare et rem eius solvere. NIHIL: nihil fit */
vacuum
stamen_iungere (
    Stamen* s);

/* nota fili VOCANTIS: alia cuique filo vivo, eadem quotiens idem
 * filum quaerit. Solum ad comparandum. */
memoriae_index
stamen_currens (
    vacuum);

/* NIHIL si memoria deficit */
StamenSera*
stamen_sera_creare (
    vacuum);

/* sera aperta esse debet. NIHIL: nihil fit */
vacuum
stamen_sera_destruere (
    StamenSera* s);

/* non recursiva: filum quod seram tenet eam iterum non claudat */
vacuum
stamen_sera_claudere (
    StamenSera* s);

vacuum
stamen_sera_aperire (
    StamenSera* s);

StamenSignum*
stamen_signum_creare (
    vacuum);

/* nemo exspectare debet. NIHIL: nihil fit */
vacuum
stamen_signum_destruere (
    StamenSignum* s);

/*
 * stamen_signum_exspectare - sera CLAUSA intrat, dum exspectat aperta
 * est, clausa redit
 *
 * @ms: tempus summum; 0 aut minus = sine fine
 *
 * Redde: FALSUM si tempus exiit. VERUM etiam SINE excitatione redire
 * potest (expergefactio spuria): vocans condicionem suam sub sera
 * iterum inspiciat, in ansa.
 */
b32
stamen_signum_exspectare (
    StamenSignum* s,
      StamenSera* sera,
             s64  ms);

/* unum exspectantem excitare (si quis est) */
vacuum
stamen_signum_excitare (
    StamenSignum* s);

/* omnes exspectantes excitare */
vacuum
stamen_signum_omnes (
    StamenSignum* s);

/* nuclei machinae; saltem I */
i32
stamen_nuclei (
    vacuum);

#endif /* STAMEN_H */
