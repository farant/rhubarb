/* umbrator_arbor.h - Aedificator linguae umbratorum: lexemata -> arbor
 * materiae (project-specs/umbrator-spec.md par. III)
 *
 * TOTALIS: omnis octetus in arbore; emissio(parsatio(x)) == x pro
 * omni x, valido aut invalido. Quod grammatica ponere non potest
 * 'malum' fit et aedificator recuperat - ergo omnia errata relata,
 * non primum solum:
 *   in summo        ad verbum summum (includere truncus structura
 *                   vertex pixelum), ad identificatorem in initio
 *                   lineae, aut post ';' vel '}'
 *   in clauso       post ';', aut ante '{' '}' vel verbum sententiae
 *   in membris      post ';', aut ante '}'
 *   in ( , , )      ante ',' aut ')'
 * Verbum summum intra clausum, membra aut '( )' ea CLAUDIT (claudens
 * absens): '}' oblitum functionem unam solam perdit.
 *
 * DESCENSUS RECURSIVUS cum limite (UMBRATOR_ARBOR_LIMES gradus
 * nidificationis: clausi, '( )', operatores unarii, rami ':',
 * assignationes catenatae, ET catenae a sinistra - 'a + b + c',
 * 'a.b.c', 'f(x)(y)' - quia hae arborem ALTAM faciunt et
 * ambulatores materiae per altitudinem recurrunt). Ultra limitem
 * expressio aut sententia NON aedificatur: locus vacat (absentia) aut
 * lexema 'malum' fit; relatio->limites id numerat. Acervus C ergo
 * finitus est quidquid fons fert, in aedificatore ET in ambulatoribus.
 * Summa plus quam circa CXX terminorum in una expressione ergo
 * recusatur. (toml et crusta iterativi sunt quia eorum fontes ab
 * hominibus alienis veniunt; umbratores nostri sunt et parvi.)
 *
 * ARBOR SYNTACTICA: 'f4 c = x;' declaratio est quia duo
 * identificatores se sequuntur; cetera sententiae expressionis.
 * Regulas linguae (declarationes primae, forma 'per', quid assignari
 * possit, typi) IUDEX probat (gradus III), non aedificator.
 *
 * PRAECEDENTIA C (a debili ad fortem): assignatio (a dextra), '?:' (a
 * dextra), '||', '&&', '|', '&', '== !=', '< > <= >=', '<< >>',
 * '+ -', '* /', unaria '- !', postfixa (vocatio, '.', '++ --').
 *
 * COMMATA: inter elementa stricte; comma primum, duplex aut caudale
 * et elementum sine commate 'malum' fiunt.
 *
 * LIGATOR (trivia, regula toml): in initio fontis omnia ANTE lexematis
 * primi; aliter usque ad lineam novam PRIMAM (inclusam) POST prioris,
 * reliqua ANTE sequentis ('f4 lux;  commentum' commentum membri est;
 * commentum supra functionem functionis est).
 */

#ifndef UMBRATOR_ARBOR_H
#define UMBRATOR_ARBOR_H

#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "materia_nodus.h"

#define UMBRATOR_ARBOR_LIMES CXXVIII

nomen structura {
    i32 mala;                 /* nodi malum */
    i32 absentiae;            /* loci cum 'absentia' declarata vacui */
    i32 limites;              /* quotiens limes nidificationis tactus */
    i32 profunditas_maxima;   /* nidificatio maxima visa */
    b32 sana;                 /* mala et absentiae nullae */
} UmbratorParsura;

/* fons NON copiatur (lexemata in eum monstrant); relatio NIHIL licet.
 * NIHIL = memoria deficit. */
MateriaNodus*
umbrator_arbor_parsare (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura,
       UmbratorParsura* relatio);

/* Diagnostica syntactica ex declaratione derivata (malum, absentiae):
 * Xar de MateriaDiagnosticum ordine octetorum. Xar vacuum = sanum;
 * NIHIL = memoria defecit. */
Xar*
umbrator_arbor_diagnostica (
                  Piscina* piscina,
    constans MateriaNodus* radix);

#endif /* UMBRATOR_ARBOR_H */
