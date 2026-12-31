/* umbrator_registrum_coctum.h - GENERATUM, NE MANU EDITES
 *
 * Registrum generum COCTUM grammaticae 'umbrator'. Fons:
 * umbrator/grammatica/umbrator.registrum.stml (materia/coquere.sh).
 * Genera XXXIV, loci CIX.
 */

#ifndef UMBRATOR_REGISTRUM_COCTUM_H
#define UMBRATOR_REGISTRUM_COCTUM_H

#include "latina.h"
#include "materia_registrum.h"

nomen enumeratio {
    /* Radix: declarationes summae (inclusio, truncus, structura,
     * res, functio, malum) ordine octetorum + lexema FINIS (trivia
     * caudalia fert) */
    UMBRATOR_GENUS_DOCUMENTUM = 0,
    /* includere et via plagulae inter signa citationis */
    UMBRATOR_GENUS_INCLUSIO,
    /* truncus Titulus : sedes { membra }: truncus parametrorum et
     * sedes eius (quadrum, transitus, materia, propria) */
    UMBRATOR_GENUS_TRUNCUS,
    /* structura Titulus { membra } */
    UMBRATOR_GENUS_STRUCTURA,
    /* typus titulus [series] [: sensus] ; intra truncum aut
     * structuram */
    UMBRATOR_GENUS_MEMBRUM,
    /* [ numerus ]: membrum trunci seriem esse */
    UMBRATOR_GENUS_SERIES,
    /* : titulus - sensus a machina datus (positio, index_verticis) */
    UMBRATOR_GENUS_SENSUS,
    /* typus titulus : index ; - textura aut captor cum indice loci */
    UMBRATOR_GENUS_RES,
    /* [vertex | pixelum] typus titulus (parametra) { corpus } */
    UMBRATOR_GENUS_FUNCTIO,
    /* ( parametrum, parametrum ) */
    UMBRATOR_GENUS_PARAMETRA,
    /* typus titulus [: sensus] */
    UMBRATOR_GENUS_PARAMETRUM,
    /* ',' inter parametra aut argumenta */
    UMBRATOR_GENUS_COMMA,
    /* { sententiae } */
    UMBRATOR_GENUS_CLAUSUS,
    /* typus titulus [= valor] ; intra clausum */
    UMBRATOR_GENUS_DECLARATIO,
    /* = valor in declaratione */
    UMBRATOR_GENUS_INITIUM,
    /* expressio ; (assignatio aut vocatio; iudex cetera recusat) */
    UMBRATOR_GENUS_SENTENTIA,
    /* si (conditio) { } [alioquin ...] */
    UMBRATOR_GENUS_SI,
    /* alioquin { } aut alioquin si ... */
    UMBRATOR_GENUS_ALIOQUIN,
    /* per (initium; conditio; gradus) { } */
    UMBRATOR_GENUS_PER,
    /* redde [valor] ; */
    UMBRATOR_GENUS_REDDE,
    /* excide ; - pixelum abicitur */
    UMBRATOR_GENUS_EXCIDE,
    /* sinister (= += -= *= /=) dexter; a dextra associat */
    UMBRATOR_GENUS_ASSIGNATIO,
    /* conditio ? verum : falsum; a dextra associat */
    UMBRATOR_GENUS_TERNARIUM,
    /* sinister operator dexter; a sinistra associat; praecedentia C */
    UMBRATOR_GENUS_BINARIUM,
    /* - aut ! ante operandum */
    UMBRATOR_GENUS_UNARIUM,
    /* operandus ++ aut operandus -- */
    UMBRATOR_GENUS_POSTFIXUM,
    /* functio (argumenta): vocatio, functio insita aut constructor */
    UMBRATOR_GENUS_VOCATIO,
    /* ( expressio, expressio ) */
    UMBRATOR_GENUS_ARGUMENTA,
    /* operandus . titulus: membrum, sedes trunci aut permutatio
     * (.xyz) */
    UMBRATOR_GENUS_ACCESSUS,
    /* operandus [ index ]: elementum seriei trunci */
    UMBRATOR_GENUS_INDICATIO,
    /* ( expressio ) */
    UMBRATOR_GENUS_GREX,
    /* Identificator ut expressio */
    UMBRATOR_GENUS_TITULUS,
    /* Numerus integer aut fluitans: genus lexematis dicit */
    UMBRATOR_GENUS_NUMERUS,
    /* Totalitas: lexemata quae grammatica ponere non potuit - octeti
     * manent, sanitas negatur */
    UMBRATOR_GENUS_MALUM,

    UMBRATOR_GENUS_NUMERUS_GENERUM
} UmbratorGenus;

externus constans MateriaRegistrumCoctum UMBRATOR_REGISTRUM;

externus constans MateriaDiagnosticaCocta UMBRATOR_DIAGNOSTICA;

#endif /* UMBRATOR_REGISTRUM_COCTUM_H */
