/* umbrator_registrum.h - Registrum generum linguae umbratorum: caput
 * generatum et enumerationes locorum manu scriptae
 *
 * UmbratorGenus, UMBRATOR_GENUS_NUMERUS_GENERUM, UMBRATOR_REGISTRUM
 * et UMBRATOR_DIAGNOSTICA ex umbrator_registrum_coctum.h veniunt
 * (GENERATUM ex umbrator/grammatica/umbrator.registrum.stml per
 * ./materia/coquere.sh). Hic: enumerationes locorum per genus (ordo =
 * ordo declarationis; probatio_umbrator_registrum quamque per titulos
 * asserit).
 *
 * Genera quae formam locorum communem habent enumerationem communem
 * habent (commentarium socios nominat).
 */

#ifndef UMBRATOR_REGISTRUM_H
#define UMBRATOR_REGISTRUM_H

#include "latina.h"
#include "umbrator_registrum_coctum.h"

nomen enumeratio {
    UMBRATOR_DOCUMENTUM_LIBERI = 0, UMBRATOR_DOCUMENTUM_CAUDA
} UmbratorDocumentumLocus;

nomen enumeratio {
    UMBRATOR_INCLUSIO_TOK_INCLUDERE = 0, UMBRATOR_INCLUSIO_TOK_VIA
} UmbratorInclusioLocus;

nomen enumeratio {
    UMBRATOR_TRUNCUS_TOK_TRUNCUS = 0, UMBRATOR_TRUNCUS_TOK_TITULUS,
    UMBRATOR_TRUNCUS_TOK_COLON, UMBRATOR_TRUNCUS_TOK_SEDES,
    UMBRATOR_TRUNCUS_TOK_APERTURA, UMBRATOR_TRUNCUS_MEMBRA,
    UMBRATOR_TRUNCUS_TOK_CLAUSURA
} UmbratorTruncusLocus;

nomen enumeratio {
    UMBRATOR_STRUCTURA_TOK_STRUCTURA = 0,
        UMBRATOR_STRUCTURA_TOK_TITULUS,
    UMBRATOR_STRUCTURA_TOK_APERTURA, UMBRATOR_STRUCTURA_MEMBRA,
    UMBRATOR_STRUCTURA_TOK_CLAUSURA
} UmbratorStructuraLocus;

nomen enumeratio {
    UMBRATOR_MEMBRUM_TOK_TYPUS = 0, UMBRATOR_MEMBRUM_TOK_TITULUS,
    UMBRATOR_MEMBRUM_SERIES, UMBRATOR_MEMBRUM_SENSUS,
    UMBRATOR_MEMBRUM_TOK_FINIS
} UmbratorMembrumLocus;

nomen enumeratio {
    UMBRATOR_SERIES_TOK_APERTURA = 0, UMBRATOR_SERIES_TOK_NUMERUS,
    UMBRATOR_SERIES_TOK_CLAUSURA
} UmbratorSeriesLocus;

nomen enumeratio {
    UMBRATOR_SENSUS_TOK_COLON = 0, UMBRATOR_SENSUS_TOK_TITULUS
} UmbratorSensusLocus;

nomen enumeratio {
    UMBRATOR_RES_TOK_TYPUS = 0, UMBRATOR_RES_TOK_TITULUS,
    UMBRATOR_RES_TOK_COLON, UMBRATOR_RES_TOK_INDEX,
    UMBRATOR_RES_TOK_FINIS
} UmbratorResLocus;

nomen enumeratio {
    UMBRATOR_FUNCTIO_TOK_GRADUS = 0, UMBRATOR_FUNCTIO_TOK_TYPUS,
    UMBRATOR_FUNCTIO_TOK_TITULUS, UMBRATOR_FUNCTIO_PARAMETRA,
    UMBRATOR_FUNCTIO_CORPUS
} UmbratorFunctioLocus;

/* parametra, clausus, argumenta */
nomen enumeratio {
    UMBRATOR_INCLUSA_TOK_APERTURA = 0, UMBRATOR_INCLUSA_LIBERI,
    UMBRATOR_INCLUSA_TOK_CLAUSURA
} UmbratorInclusaLocus;

nomen enumeratio {
    UMBRATOR_PARAMETRUM_TOK_TYPUS = 0, UMBRATOR_PARAMETRUM_TOK_TITULUS,
    UMBRATOR_PARAMETRUM_SENSUS
} UmbratorParametrumLocus;

/* comma, titulus, numerus */
nomen enumeratio { UMBRATOR_LEXEMA_TOK = 0 } UmbratorLexemaLocus;

nomen enumeratio {
    UMBRATOR_DECLARATIO_TOK_TYPUS = 0, UMBRATOR_DECLARATIO_TOK_TITULUS,
    UMBRATOR_DECLARATIO_INITIUM, UMBRATOR_DECLARATIO_TOK_FINIS
} UmbratorDeclaratioLocus;

nomen enumeratio {
    UMBRATOR_INITIUM_TOK_SIGNUM = 0, UMBRATOR_INITIUM_VALOR
} UmbratorInitiumLocus;

nomen enumeratio {
    UMBRATOR_SENTENTIA_EXPRESSIO = 0, UMBRATOR_SENTENTIA_TOK_FINIS
} UmbratorSententiaLocus;

nomen enumeratio {
    UMBRATOR_SI_TOK_SI = 0, UMBRATOR_SI_TOK_APERTURA,
    UMBRATOR_SI_CONDITIO, UMBRATOR_SI_TOK_CLAUSURA, UMBRATOR_SI_CORPUS,
    UMBRATOR_SI_ALIOQUIN
} UmbratorSiLocus;

nomen enumeratio {
    UMBRATOR_ALIOQUIN_TOK_ALIOQUIN = 0, UMBRATOR_ALIOQUIN_CORPUS
} UmbratorAlioquinLocus;

nomen enumeratio {
    UMBRATOR_PER_TOK_PER = 0, UMBRATOR_PER_TOK_APERTURA,
    UMBRATOR_PER_INITIUM, UMBRATOR_PER_TOK_FINIS_PRIMUS,
    UMBRATOR_PER_CONDITIO, UMBRATOR_PER_TOK_FINIS_ALTER,
    UMBRATOR_PER_GRADUS, UMBRATOR_PER_TOK_CLAUSURA, UMBRATOR_PER_CORPUS
} UmbratorPerLocus;

nomen enumeratio {
    UMBRATOR_REDDE_TOK_REDDE = 0, UMBRATOR_REDDE_VALOR,
    UMBRATOR_REDDE_TOK_FINIS
} UmbratorReddeLocus;

nomen enumeratio {
    UMBRATOR_EXCIDE_TOK_EXCIDE = 0, UMBRATOR_EXCIDE_TOK_FINIS
} UmbratorExcideLocus;

/* assignatio et binarium */
nomen enumeratio {
    UMBRATOR_BINARIUM_SINISTER = 0, UMBRATOR_BINARIUM_TOK_OPERATOR,
    UMBRATOR_BINARIUM_DEXTER
} UmbratorBinariumLocus;

nomen enumeratio {
    UMBRATOR_TERNARIUM_CONDITIO = 0,
        UMBRATOR_TERNARIUM_TOK_INTERROGATIO,
    UMBRATOR_TERNARIUM_VERUM, UMBRATOR_TERNARIUM_TOK_COLON,
    UMBRATOR_TERNARIUM_FALSUM
} UmbratorTernariumLocus;

nomen enumeratio {
    UMBRATOR_UNARIUM_TOK_OPERATOR = 0, UMBRATOR_UNARIUM_OPERANDUS
} UmbratorUnariumLocus;

nomen enumeratio {
    UMBRATOR_POSTFIXUM_OPERANDUS = 0, UMBRATOR_POSTFIXUM_TOK_OPERATOR
} UmbratorPostfixumLocus;

nomen enumeratio {
    UMBRATOR_VOCATIO_FUNCTIO = 0, UMBRATOR_VOCATIO_ARGUMENTA
} UmbratorVocatioLocus;

nomen enumeratio {
    UMBRATOR_ACCESSUS_OPERANDUS = 0, UMBRATOR_ACCESSUS_TOK_PUNCTUM,
    UMBRATOR_ACCESSUS_TOK_TITULUS
} UmbratorAccessusLocus;

nomen enumeratio {
    UMBRATOR_INDICATIO_OPERANDUS = 0, UMBRATOR_INDICATIO_TOK_APERTURA,
    UMBRATOR_INDICATIO_INDEX, UMBRATOR_INDICATIO_TOK_CLAUSURA
} UmbratorIndicatioLocus;

nomen enumeratio {
    UMBRATOR_GREX_TOK_APERTURA = 0, UMBRATOR_GREX_EXPRESSIO,
    UMBRATOR_GREX_TOK_CLAUSURA
} UmbratorGrexLocus;

nomen enumeratio { UMBRATOR_MALUM_TOKENS = 0 } UmbratorMalumLocus;

#endif /* UMBRATOR_REGISTRUM_H */
