/*
 * genitor_lapis.h - lapis: moles saxea cum materia genita
 * (genitor.h, textura_genita.h)
 *
 * Moles recta (latitudo x altitudo x crassitudo), pes paulum sub
 * humo, materia lapidis ex textura_genita: color, relevum et tabula
 * physica. FORMA adhuc simplex est - genitor materiam monstrat in
 * magnitudine vera (saxum parvum, murus, rupes alta); forma saxi
 * gradus proximus est (project-specs/materiae-spec.md, gradus IV).
 *
 * Textura in superficie secundum locum mundi iacet: tegula una
 * 'tegula' unitates lata, ergo moles maior plures tegulas capit, non
 * tegulam extentam.
 *
 * Tempus anni adhuc neglegitur.
 */

#ifndef GENITOR_LAPIS_H
#define GENITOR_LAPIS_H

/* <aedilis corpus="lib/genitor_lapis.c"/> */

#include "genitor.h"

constans Genitor*
genitor_lapis (vacuum);

#endif /* GENITOR_LAPIS_H */
