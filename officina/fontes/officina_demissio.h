/* officina_demissio.h - Demissio: arbor typata -> medulla (M1b)
 *
 * UNICUM domicilium ubi semantica C89 explicita fit: conversiones
 * annotatae (M0b {naturalis, conversus} - contractus CONGELATUS)
 * operationes conversionum visibiles fiunt; arithmetica monstratorum
 * per formas scalatur; && / || / ternarius in fluxum linearizantur.
 * NULLA probatio typorum hic - demissio annotationibus OBOEDIT
 * (lamina exsecutionis futura iudicat); numquam ruit - inlowerabilia
 * -> sistere cum causa classificata (postura tree-sitter).
 *
 * Silva TRANS AMALGAMA SOLUM (silva.h - officina a silva pendet EX
 * ARCHITECTURA; dependentia externa unica documentata). Praesumit
 * sem POST-FLIP (typatio canonicae-relativa; fistula bis-analysans
 * VOCANTIS est - fusor percursum exscribit).
 *
 * NB sem NON-constans: forma pigra (formam_computare) et aestimator
 * tabulas per quaestionem mutant (INTENTIO const dicebat -
 * emendatio, vide worklog).
 */

#ifndef OFFICINA_DEMISSIO_H
#define OFFICINA_DEMISSIO_H

#include "officina_medulla.h"
#include "silva.h"

/* Modulus ex TU uno (conexio ad M2). titulus_moduli = via fontis
 * ("lib/chorda.c") - praefixum staticorum internorum ex eo. */
MedullaModulus*
demissio_currere (
                  Piscina* piscina,
    constans SilvaParsura* parsura,
           SilvaSemantica* sem,
                   chorda  titulus_moduli);

/* Distillatio linearum (M2a): origo -> (via, linea) DUM frons vivit
 * (parsura->expansio necessaria pro viis fontium; nulla via publica
 * post liberationem). Post hanc arbores liberari possunt - clavis
 * origo opaca manet. Consumptor: recordator volatus (M2b);
 * proto-indicium (M3). */
MedullaLineae*
demissio_lineas_colligere (
                    Piscina* piscina,
    constans MedullaModulus* modulus,
      constans SilvaParsura* parsura);

/* LEXICON OFFICINAE (M5b I.7): textus systematis quem oneratores
 * mundi (cursor, fusor, interpretare) silvae tradunt = plagula ISO
 * + '\n' + supplementum POSIX + OFFICINA_LEXICON_SUFFIXUM. Unus
 * locus pro tribus.
 *
 * Suffixum __ARM_FEATURE_SHA2 TOLLIT. Lexicon silvae id consulto
 * definit ut examen ramum vectorum iudicet (decretum Frani
 * 2026-10-20, include/postulata_neon.h); officina vectores ARMv8 non
 * interpretatur, ergo demissio ramum PORTABILEM capit (sigillum).
 * DIFFERENTIA NOMINATA: interpres SHA-256 portabile currit, binarium
 * clang vectorum. Silva et examen (et praeparator: legatus, vindex,
 * sessio) lexicon suum integrum servant.
 *
 * Fructus NUL terminatur; *mensura_out sine NUL. NIHIL si piscina
 * deficit aut argumentum NIHIL. */
#define OFFICINA_LEXICON_SUFFIXUM "\n#undef __ARM_FEATURE_SHA2\n"

/* CAPITA IN HOSPITE ABSENTIA (M6 II.6). Lexicon officinae plagula UNA
 * est, ante fontem processata: omnes declarationes semper visibiles
 * sunt et '#include <x.h>' programmatis nihil eligit. Ergo caput quod
 * hospes NON HABET (unistd.h in Windows) tacite transiret. Lexicon
 * hospitis compositum titulos sectionum absentium in fine fert
 * (signum absentiae, silva_lexicon_hospitis.h); demissio_currere
 * plagulam quae tale caput includit (forma angulata, insoluta) sic
 * demittit ut FUNCTIO QUAEQUE eius in introitu sistat, causa
 * 'caput <unistd.h> in hospite windows abest'. Capita ISO C89 numquam
 * absentia sunt, nec caput cuius sectio alia vivit.
 *
 * Status processus. officina_lexicon_componere eum ex 'posix' suo
 * ponit (hospes nativus); probationes et instrumenta quae lexicon
 * hospitis ALIENI componunt functiones infra ipsae vocant. */

/* ex textu POSIX composito (signum absentiae legitur; sine signo
 * index vacuatur). hospes = nomen in causa ("windows"). */
vacuum
demissio_capita_absentia_ex_lexico (
    constans character* posix,
    constans character* hospes);

/* index directe: tituli commate separati ("unistd.h,dirent.h");
 * NIHIL aut vacuum = nullum caput absens */
vacuum
demissio_capita_absentia_ponere (
    constans character* capita,
    constans character* hospes);

character*
officina_lexicon_componere (
               Piscina* piscina,
    constans character* iso,
                  long  mensura_iso,
    constans character* posix,
                  long  mensura_posix,
                  long* mensura_out);

#endif /* OFFICINA_DEMISSIO_H */
