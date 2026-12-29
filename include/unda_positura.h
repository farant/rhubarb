/* <aedilis corpus="lib/unda_positura.c"/> */
/* unda_positura.h - HABITUS personae quae unda terrae vehitur: in latus
 * versa, genibus flexis, brachiis extentis, ut qui tabula undas secat
 *
 * Nullus cyclus exemplaris requiritur. Artus ex titulis nodorum
 * inveniuntur (arm_l, thigh_l, torso ..., vide lib), et quisque in
 * directionem suam in spatio STATUAE vertitur, quicumque axes ossis
 * sunt: ergo idem habitus omnibus personis convenit. Quadrupes crura
 * diducit, alae pro brachiis sunt. Statua sine titulis notis: corpus
 * totum tantum vertitur et inclinatur.
 *
 * Habitus super posituram datam (cyclum quietis) ponitur, PONDERE leniter
 * crescente et decrescente. In versura corpus intro inclinatur, in clivo
 * arduo genua flectit; proiecta persona brachia tollit et crura iactat,
 * terram tangens genibus ictum excipit.
 *
 * USUS:
 *   p = unda_positura_creare(piscina);
 *   persona nova: unda_posituram_personae(p, statua, tituli);
 *   gradu quoque post unda_lusor_curare:
 *     unda_posituram_gradui(p, &u, dt);
 *   quadro quoque: unda_posituram_locare(p, &u, &locata);
 */

#ifndef UNDA_POSITURA_H
#define UNDA_POSITURA_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "unda_lusor.h"

/* statua plurium nodorum: corpus totum tantum */
#define UNDA_POSITURAE_NODI  CCLVI

nomen structura UndaPositura UndaPositura;

/* NIHIL si memoria deficit */
UndaPositura*
unda_positura_creare (
    Piscina* piscina);

/* @tituli: nomina nodorum (StatuaFructus.tituli); NIHIL licet. Non
 * servantur; @statua vivat dum locatur. Redde: quot artus inventi */
i32
unda_posituram_personae (
              UndaPositura* p,
           constans Statua* statua,
           constans chorda* tituli);

/* Redde: habitus adhuc mutatur aut tenetur (quadrum pingendum) */
b32
unda_posituram_gradui (
          UndaPositura* p,
    constans UndaLusor* u,
                   f32  secundae);

/* @locata: persona iam locata; matrices eius per matrices huius moduli
 * substituuntur (valent ad proximam vocationem). Pondus nullum: nihil */
vacuum
unda_posituram_locare (
          UndaPositura* p,
    constans UndaLusor* u,
          StatuaLocata* locata);

/* 0 = positura data, 1 = habitus plenus */
f32
unda_positurae_pondus (
    constans UndaPositura* p);

#endif /* UNDA_POSITURA_H */
