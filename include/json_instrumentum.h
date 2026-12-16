/* json_instrumentum.h - quae bin/ferramenta json AGIT: valorem ex JSON
 * legere, objectum ex paribus condere. lib/ferramenta.c argumenta
 * distribuit, tools/ferramenta.c introitum et exitum tractat; omnia hic
 * probantur.
 *
 * CUR: unci (.claude/hooks) haec duo per 'jq' faciebant - instrumentum
 * externum quod in macOS adest, in Linux et Windows non. Lingua jq hic
 * NON imitatur: via punctata et paria clavis=valor, nihil ultra.
 *
 * LEGERE:   bin/ferramenta json legere tool_input.file_path < introitus
 *   Valor ad viam punctatam (json_via: "a.b.0.c"). Chorda CRUDA
 *   scribitur (sine virgulis, effugia soluta); numerus, boolean,
 *   objectum, tabulatum ut JSON compactum. Valor absens aut null:
 *   'ordinarium' si datum, aliter NIHIL scribitur. Exitus non vacuus
 *   linea nova finitur.
 *
 * CONDERE:  bin/ferramenta json condere a.b=textus a.c=alius
 *   Objectum ex paribus; pars ante '=' PRIMUM clavis est, punctata
 *   objecta imbricat; valor (omnia post '=' primum, vacuum licet)
 *   semper CHORDA est. Effugia JSON scriptor facit (lineae novae,
 *   virgulae, characteres regiminis). Octeti qui UTF-8 validum non
 *   sunt in U+FFFD vertuntur, ne exitus JSON invalidum sit. Ordo
 *   clavium = ordo argumentorum. Exitus compactus, linea nova finitus.
 *   Recusatur: par sine '=', clavis aut segmentum vacuum, clavis bis
 *   posita, clavis quae et valorem et filios haberet.
 *
 * Reditus: JSON_INSTRUMENTUM_BENE aut _DEFECTUS (cum causa). Usus
 * malus lib/ferramenta.c iudicatur. */
#ifndef JSON_INSTRUMENTUM_H
#define JSON_INSTRUMENTUM_H

/* <aedilis corpus="lib/json_instrumentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define JSON_INSTRUMENTUM_BENE      ZEPHYRUM
#define JSON_INSTRUMENTUM_DEFECTUS  I
#define JSON_INSTRUMENTUM_USUS      II

/* introitus: textus JSON totus. ordinarium: NIHIL = nihil scribere.
 * JSON invalidum: DEFECTUS, causa lineam et columnam nominat. */
s32
json_instrumentum_legere (
                chorda  introitus,
    constans character* via,
    constans character* ordinarium,
                chorda* exitus,
                chorda* causa,
               Piscina* piscina);

/* paria: 'numerus' argumenta "clavis=valor". */
s32
json_instrumentum_condere (
                        integer   numerus,
    constans character* constans* paria,
                         chorda*  exitus,
                         chorda*  causa,
                        Piscina*  piscina);

#endif /* JSON_INSTRUMENTUM_H */
