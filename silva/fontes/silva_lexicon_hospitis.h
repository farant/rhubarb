/* silva_lexicon_hospitis.h - lexicon systematis pro hospite
 *
 * silva/fontes/systema_posix.h formas et valores Darwin arm64 fert.
 * Hospes alius SUPPLEMENTUM habet (silva/fontes/systema_linux.h)
 * quod sectioni CUIQUE textus communis respondet, signo uno:
 *
 *   <sectio caput="x.h" .../> + textus   textus hic sectionem
 *                                        communem substituit
 *   <sectio caput="x.h" eadem="verum"/>  eadem in utroque hospite:
 *                                        textus communis manet
 *   <sectio caput="x.h" abest="verum"/>  in hoc hospite non est:
 *                                        sectio omittitur
 *   <sectio caput="x.h" nondum="verum"/> nondum examinata: textus
 *                                        communis manet ET numeratur
 *   <sectio caput="x.h" propria="verum"/> + textus
 *                                        caput quod HIC hospes solus
 *                                        habet (io.h in Windows):
 *                                        post omnes communes additur
 *   <sectio caput="x.h" propria="verum" abest="verum"/>
 *                                        caput hospitis quod NON
 *                                        praebetur (windows.h)
 *
 * Tituli sectionum non sunt unici (unistd.h sexies), ergo sectio
 * congruit titulo (valor caput=, aut "semper") ET numero
 * occurrentiae. Sectio communis sine responso error est, et
 * responsum sine sectione communi: supplementum est dictum TOTUM de
 * hospite, nihil tacite Darwin manet. 'propria' cum sectione communi
 * eiusdem tituli error est.
 *
 * SIGNUM ABSENTIAE (M6 II.6): si responsum ullum 'abest' dicit,
 * textus compositus in fine lineam fert
 *   <absentia capita="a.h,b.h,..."/>   (in commentario)
 * cum titulis omnium sectionum absentium, ut consumptor caput absens
 * NOMINE recusare possit. Titulus ibi stare potest etiam cum sectio
 * alia eiusdem capitis vivit: consumptor subtrahit. Sine absentibus
 * linea deest et textus octetim ut olim est.
 *
 * Modulus PURUS (textus intrat, textus exit): vocator plagulas ipse
 * legit lectore suo. Textus compositus signa sectionum servat, ergo
 * silva_lexicon_posix_derivare super eum ut super communem valet.
 */

#ifndef SILVA_LEXICON_HOSPITIS_H
#define SILVA_LEXICON_HOSPITIS_H

#include "latina.h"
#include "piscina.h"

/* Hospes pro quo hoc binarium structum est: "macos", "linux",
 * "windows". */
constans character*
silva_lexicon_hospes_nativus (
    vacuum);

/* Via supplementi hospitis a radice repositorii
 * ("silva/fontes/systema_linux.h",
 * "silva/fontes/systema_posix_windows.h"); NIHIL = hospes supplemento
 * caret (macos: textus communis integer valet). */
constans character*
silva_lexicon_hospitis_via (
    constans character* hospes);

/* Via supplementi hospitis ad silva/fontes/systema_c89.h
 * ("silva/fontes/systema_c89_linux.h", "..._windows.h"); NIHIL =
 * hospes supplemento caret (macos) aut ignotus est. Componitur
 * eadem functione (silva_lexicon_hospitis_componere). */
constans character*
silva_lexicon_hospitis_via_c89 (
    constans character* hospes);

/* Textum communem cum supplemento hospitis componere, sectio pro
 * sectione, ordine textus communis. Sectio congruit titulo
 * (caput= aut semper=) ET numero occurrentiae. Textus ante sectionem
 * primam ex communi sumitur.
 *
 * 'hospitis' NIHIL: 'commune' ipsum redditur, nullo octeto mutato.
 *
 * NIHIL = error; 'causa' sectionem nominat ("sectio sine responso:
 * unistd.h (3)", "responsum sine sectione: ..."). '*nondum' numerum
 * sectionum nondum examinatarum accipit (NIHIL licet). Fructus NUL
 * terminatur; '*mensura_out' sine NUL. Fructus 'constans' est quia
 * sine supplemento 'commune' ipsum est. */
constans character*
silva_lexicon_hospitis_componere (
               Piscina* piscina,
    constans character* commune,
                   i32  mensura_communis,
    constans character* hospitis,
                   i32  mensura_hospitis,
                   i32* mensura_out,
                   i32* nondum,
             character* causa,
                   i32  capacitas_causae);

#endif /* SILVA_LEXICON_HOSPITIS_H */
