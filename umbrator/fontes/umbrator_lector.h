/* umbrator_lector.h - Lector linguae umbratorum: functio positionis
 * (project-specs/umbrator-spec.md par. III; exemplar toml_lector.h)
 *
 * OMNIS OCTETUS IN LEXEMATE (totalitas): spatia, commenta, lineae
 * novae lexemata sunt; quod nulla regula accipit IGNOTUM fit
 * (sequentia UTF-8 una, aut octetus unus si invalida). Concatenatio
 * omnium lexematum = fons (porta lectoris id asserit).
 *
 * REGULAE:
 *   spatia          ' ' et tabulae, cursus unus = SPATIUM
 *   linea nova      '\n' aut CRLF = LINEA (lexema unum); CR solus
 *                   IGNOTUM
 *   commentum       ab aperiente ad claudentem primum (non
 *                   nidificatur) = COMMENTUM; sine claudente ad finem
 *                   fontis = COMMENTUM_APERTUM
 *   nomen           [A-Za-z_][A-Za-z0-9_]*: verbum reservatum si
 *                   EXACTE congruit, aliter IDENTIFICATOR
 *   numerus         cursus avidus [A-Za-z0-9_.] a digito incipiens;
 *                   post 'e' aut 'E' quod digitos et puncta sola
 *                   sequitur signum '+' aut '-' cursum continuat.
 *                   Digiti soli: NUMERUS_INTEGER. Digiti '.' digiti,
 *                   exponens (e, signum licitum, digiti) licitus, aut
 *                   digiti cum exponente: NUMERUS_FLUITANS. Cetera
 *                   NUMERUS_PRAVUS.
 *   chorda          '"' ad '"' proximum in eadem linea = CHORDA
 *                   (nulla effugia); sine claudente ante lineam novam
 *                   aut finem = CHORDA_APERTA
 *   operatores      longissimus congruens ('<<' ante '<=' ante '<')
 *
 * Signum ante numerum lexema suum est ('-1' = MINUS, NUMERUS):
 * aedificator id ut operatorem unarium ponit.
 */

#ifndef UMBRATOR_LECTOR_H
#define UMBRATOR_LECTOR_H

#include "latina.h"
#include "piscina.h"
#include "materia_token.h"
#include "umbrator_lexicon.h"

nomen structura {
    s32 cursor;
    i32 linea;
    s32 linea_initium;
} UmbratorSitus;

nomen structura {
                Piscina* piscina;
     constans character* fons;
                    s32  mensura;
          UmbratorSitus  situs;
      MateriaTokenForma  forma;
} UmbratorLector;

/* fons NON copiatur: lexemata in eum monstrant. Fons vacuus licet
 * NIHIL esse (mensura ZEPHYRUM). */
b32
umbrator_lector_incipere (
         UmbratorLector* lector,
                Piscina* piscina,
     constans character* fons,
                    s32  mensura);

/* Lexema proximum; FINIS (vacuum) in fine, iterum et iterum.
 * NIHIL = memoria deficit. */
MateriaToken*
umbrator_lector_proximum (
    UmbratorLector* lector);

UmbratorSitus
umbrator_lector_situs (
    constans UmbratorLector* lector);

vacuum
umbrator_lector_situm_reponere (
    UmbratorLector* lector,
     UmbratorSitus  situs);

#endif /* UMBRATOR_LECTOR_H */
