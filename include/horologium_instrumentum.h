/* horologium_instrumentum.h - quae bin/ferramenta horologium AGIT:
 * tempus nunc, differentia, comparatio, quotiens numerorum decimalium.
 * tools/ferramenta.c solum horologium legit et exitum scribit; omnia
 * hic probantur.
 *
 * CUR: scripta suitarum tempus per 'perl -MTime::HiRes' legebant et
 * intervalla per 'bc' computabant - duo instrumenta externa (bc in
 * Windows deest; perl cum macOS venit, non in perpetuum). Hoc
 * instrumentum domus ea duo ibi supplet, nihil ultra: calculator
 * generalis NON est.
 *
 * NUMERI: secundae decimales, "12.5", "-0.25", ".5", "7". In
 * MICROSECUNDIS integris computatur (s64), sine fluitantibus: digiti
 * fractionis post sextum ABSCIDUNTUR. Pars integra ad XI digitos.
 * Exitus semper sex digitos fractionis habet ("0.744230"), linea
 * nova finitus.
 *
 * VERBA:
 *   nunc                 tempus horologii (a vocatore datum) ut
 *                        secundae; 'nunc -ms' millisecundae integrae
 *   differentia A B...   A - B - ... (unum saltem B)
 *   minor A B            nihil scribit; reditus BENE si A < B,
 *                        NON si non
 *   quotiens A B [N]     A / B cum N digitis fractionis (0..6,
 *                        ordinarium 1), abscisum; B zephyrum recusatur
 *
 * Reditus: HOROLOGIUM_INSTRUMENTUM_BENE, _NON (solum 'minor'), _USUS
 * (verbum ignotum, numerus malus, argumenta non apta; cum causa). */
#ifndef HOROLOGIUM_INSTRUMENTUM_H
#define HOROLOGIUM_INSTRUMENTUM_H

/* <aedilis corpus="lib/horologium_instrumentum.c"/> */

#include "latina.h"

#define HOROLOGIUM_INSTRUMENTUM_BENE  ZEPHYRUM
#define HOROLOGIUM_INSTRUMENTUM_NON   I
#define HOROLOGIUM_INSTRUMENTUM_USUS  II

/* alveus exitus: tantum saltem */
#define HOROLOGIUM_EXITUS_MAXIMUS     LXIV

/* textus decimalis -> microsecundae. FALSUM si forma mala aut pars
 * integra nimis longa. */
b32
horologium_numerum_legere (
    constans character* textus,
                   s64* valor);

/* microsecundae -> textus cum 'decimales' digitis fractionis (0..6),
 * abscisus versus zephyrum; sine linea nova. alveus:
 * HOROLOGIUM_EXITUS_MAXIMUS. */
vacuum
horologium_numerum_scribere (
          s64  valor,
      integer  decimales,
    character* alveus);

/* verba: argumenta post nomen programmatis. tempus_nunc: horologium a
 * vocatore lectum (probatio fixum dat). exitus: alveus
 * HOROLOGIUM_EXITUS_MAXIMUS, textus cum linea nova aut vacuus. causa:
 * nuntius staticus si USUS, aliter NIHIL. */
s32
horologium_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                            s64   tempus_nunc,
                      character*  exitus,
            constans character**  causa);

#endif /* HOROLOGIUM_INSTRUMENTUM_H */
