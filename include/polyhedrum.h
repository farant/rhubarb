/*
 * polyhedrum.h - solidum convexum ex planis: facies eius
 *
 * Solidum est intersectio semispatiorum
 *
 *     normalis . x  <=  distantia
 *
 * (normalis unitaria, extra versa). polyhedrum_facies cuique plano
 * polygonum eius reddit - partem plani intra omnia cetera - aut
 * nihil si planum solidum non tangit. Saxa ex cellulis iuncturarum
 * (granitum_iuncturae.h) sic secantur.
 *
 * Purum: numeri soli, nulla memoria.
 */

#ifndef POLYHEDRUM_H
#define POLYHEDRUM_H

/* <aedilis corpus="lib/polyhedrum.c"/> */

#include "latina.h"
#include "stereometria.h"

#define POLYHEDRUM_PLANA_MAXIMA    XXXII
#define POLYHEDRUM_ANGULI_MAXIMI   XXIV

nomen structura {
    StereometriaVector normalis;   /* unitaria, extra versa */
                   f32 distantia;
} PolyhedrumPlanum;

nomen structura {
                   i32 planum;      /* index plani sui */
                   i32 angulorum;   /* III aut plures */
    StereometriaVector anguli[POLYHEDRUM_ANGULI_MAXIMI];
} PolyhedrumFacies;

/*
 * polyhedrum_facies - facies solidi
 *
 * @ambitus: latus dimidium quadrati initialis in quoque plano;
 *           maius esse debet quam solidum totum
 * @facies: non minus quam @planorum locos habet
 *
 * Anguli cuiusque faciei in orbem eunt, sinistrorsum ab extra
 * spectanti. Facies area minima (planum quod solidum in puncto aut
 * linea tangit) omittitur.
 *
 * Redde: numerus facierum scriptarum; 0 si argumenta prava (NIHIL,
 * plana nulla aut plus quam POLYHEDRUM_PLANA_MAXIMA) aut solidum
 * vacuum
 */
i32
polyhedrum_facies (
    constans PolyhedrumPlanum* plana,
                          i32  planorum,
                          f32  ambitus,
             PolyhedrumFacies* facies);

/* centrum faciei: medium angulorum */
StereometriaVector
polyhedrum_faciei_centrum (
    constans PolyhedrumFacies* facies);

/* duo vectores unitarii in plano, inter se et normali recti;
 * prima x secunda = normalis */
vacuum
polyhedrum_basis (
    StereometriaVector  normalis,
    StereometriaVector* prima,
    StereometriaVector* secunda);

#endif /* POLYHEDRUM_H */
