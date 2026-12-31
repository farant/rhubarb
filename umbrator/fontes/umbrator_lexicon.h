/* umbrator_lexicon.h - Descriptor lexicalis linguae umbratorum pro
 * materia (project-specs/umbrator-spec.md par. III)
 *
 * MANU SCRIPTUS (exemplar toml_lexicon.h). FONS VERITATIS generum
 * lexematum: enumeratio UmbratorLexGenus INFRA (lector eam emittit,
 * lexicon eam describit); probatio_umbrator_lector ordinem per
 * titulos asserit.
 *
 * MODUS UNUS: lexema functio positionis solius est (lingua similis
 * C; nihil ut in toml modo decernente genus mutat).
 *
 * VERBA RESERVATA lexemata FIXA sunt; nomina typorum (f32, f4, m4,
 * textura2, captor, vacuum) et functionum insitarum IDENTIFICATORES
 * manent - iudex (gradus III) ea per tabulas resolvit, ne tabula
 * typorum bis vivat.
 *
 * NUMERI: cursus avidus ab digito incipiens; NUMERUS_INTEGER
 * (digiti soli), NUMERUS_FLUITANS (digiti '.' digiti, exponens
 * licitus), cetera NUMERUS_PRAVUS (e.g. '1.0f', '0x1F', '1.') -
 * lexema unum, ut erratum locum totum monstret.
 *
 * APERTA: chorda sine claudente (ad finem lineae) et commentum sine
 * claudente (ad finem fontis) genera SUA habent, SUBSTANTIVA: ergo
 * in arborem cadunt et aedificator ea refert, numquam ut trivium
 * evanescunt.
 *
 * IGNOTUM: octetus (aut sequentia UTF-8 una) quem nulla regula
 * accipit; aedificator in 'malum' ponit (totalitas).
 */

#ifndef UMBRATOR_LEXICON_H
#define UMBRATOR_LEXICON_H

#include "latina.h"
#include "materia_lexicon.h"

nomen enumeratio {
    UMBRATOR_LEX_FINIS = 0,

    /* nomina et valores */
    UMBRATOR_LEX_IDENTIFICATOR,
    UMBRATOR_LEX_NUMERUS_INTEGER,
    UMBRATOR_LEX_NUMERUS_FLUITANS,
    UMBRATOR_LEX_NUMERUS_PRAVUS,
    UMBRATOR_LEX_CHORDA,
    UMBRATOR_LEX_CHORDA_APERTA,

    /* verba reservata */
    UMBRATOR_LEX_INCLUDERE,
    UMBRATOR_LEX_TRUNCUS,
    UMBRATOR_LEX_STRUCTURA,
    UMBRATOR_LEX_VERTEX,
    UMBRATOR_LEX_PIXELUM,
    UMBRATOR_LEX_SI,
    UMBRATOR_LEX_ALIOQUIN,
    UMBRATOR_LEX_PER,
    UMBRATOR_LEX_REDDE,
    UMBRATOR_LEX_EXCIDE,

    /* interpunctio */
    UMBRATOR_LEX_PARENTHESIS_APERTA,
    UMBRATOR_LEX_PARENTHESIS_CLAUSA,
    UMBRATOR_LEX_BRACCHIUM_APERTUM,
    UMBRATOR_LEX_BRACCHIUM_CLAUSUM,
    UMBRATOR_LEX_QUADRATUM_APERTUM,
    UMBRATOR_LEX_QUADRATUM_CLAUSUM,
    UMBRATOR_LEX_COMMA,
    UMBRATOR_LEX_SEMICOLON,
    UMBRATOR_LEX_COLON,
    UMBRATOR_LEX_PUNCTUM,
    UMBRATOR_LEX_INTERROGATIO,

    /* assignationes */
    UMBRATOR_LEX_ASSIGNATIO,
    UMBRATOR_LEX_PLUS_ASSIGNATIO,
    UMBRATOR_LEX_MINUS_ASSIGNATIO,
    UMBRATOR_LEX_STELLA_ASSIGNATIO,
    UMBRATOR_LEX_SOLIDUS_ASSIGNATIO,
    UMBRATOR_LEX_INCREMENTUM,
    UMBRATOR_LEX_DECREMENTUM,

    /* operatores */
    UMBRATOR_LEX_PLUS,
    UMBRATOR_LEX_MINUS,
    UMBRATOR_LEX_STELLA,
    UMBRATOR_LEX_SOLIDUS,
    UMBRATOR_LEX_NEGATIO,
    UMBRATOR_LEX_MINOR,
    UMBRATOR_LEX_MAIOR,
    UMBRATOR_LEX_MINOR_AEQUALIS,
    UMBRATOR_LEX_MAIOR_AEQUALIS,
    UMBRATOR_LEX_AEQUALIS,
    UMBRATOR_LEX_INAEQUALIS,
    UMBRATOR_LEX_ET_LOGICUM,
    UMBRATOR_LEX_VEL_LOGICUM,
    UMBRATOR_LEX_ET_BITORUM,
    UMBRATOR_LEX_VEL_BITORUM,
    UMBRATOR_LEX_MOTUS_SINISTER,
    UMBRATOR_LEX_MOTUS_DEXTER,

    /* trivia */
    UMBRATOR_LEX_SPATIUM,
    UMBRATOR_LEX_LINEA,
    UMBRATOR_LEX_COMMENTUM,

    /* quae grammatica ponere non potest */
    UMBRATOR_LEX_COMMENTUM_APERTUM,
    UMBRATOR_LEX_IGNOTUM,

    UMBRATOR_LEX_NUMERUS_GENERUM
} UmbratorLexGenus;

externus constans MateriaLexiconCoctum UMBRATOR_LEXICON;

#endif /* UMBRATOR_LEXICON_H */
