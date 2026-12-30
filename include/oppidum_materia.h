/*
 * oppidum_materia.h - texturae oppidi: opus quadratum e tofo,
 * tectorium vetus, tegulae, strata viarum, lignum
 *
 * OPUS e muri_materia.h fit (lapides in octo ordinibus, petra loci
 * impleti); cetera hic:
 *
 *   TECTORIUM  calx tincta, passim lapsa: sub ea idem opus apparet.
 *              Colores tres (lacteus, ochra, rosa pallida), relevum
 *              unum
 *   TEGULAE    imbrices supra tegulas, in ordinibus; color cuiusque
 *              suus. Umbra inter imbrices et sub labro cuiusque in
 *              colore ipso est, ut e longinquo quoque legantur
 *   VIA        opus idem ut stratum, medio trito et obscuriore: s ab
 *              0 ad I trans viam currit
 *   LIGNUM     asseres, fere albi: materia tingit
 *
 * Omnes repetunt. COMMUNES sint: semel generentur, et statuae omnes
 * eas monstrent (statua_structor_texturas_alienas).
 *
 * Numeri integri post introitum: octeti iidem in omni machina.
 */

#ifndef OPPIDUM_MATERIA_H
#define OPPIDUM_MATERIA_H

/* <aedilis corpus="lib/oppidum_materia.c"/> */

#include "latina.h"
#include "imago.h"
#include "piscina.h"
#include "textura_genita.h"

#define OPPIDUM_MATERIA_LATUS       DXII
#define OPPIDUM_TECTORII_COLORES    III

/* latera tegularum in unitatibus mundi: s (secus), t (deorsum) */
#define OPPIDUM_OPERIS_TEGULA_S     6.0f   /* lapides I x 0.5 */
#define OPPIDUM_OPERIS_TEGULA_T     4.0f
#define OPPIDUM_TECTORII_TEGULA_S   12.0f
#define OPPIDUM_TECTORII_TEGULA_T   8.0f
#define OPPIDUM_TEGULARUM_TEGULA_S  4.0f   /* octo imbrices */
#define OPPIDUM_TEGULARUM_TEGULA_T  3.2f   /* quattuor ordines */
#define OPPIDUM_LIGNI_TEGULA        2.0f

nomen structura {
    TexturaGenita opus;
            Imago tectorium[OPPIDUM_TECTORII_COLORES];
            Imago tectorium_normales;
            Imago tectorium_physica;
    TexturaGenita tegulae;
            Imago via;       /* color solus: relevum operis valet */
    TexturaGenita lignum;
} OppidumMateria;

/*
 * oppidum_materiam_generare - texturas omnes in piscina facere
 *
 * @petra:  imago coloris petrae loci (repetens), aut NIHIL (lapis
 *          cinereus granosus)
 * @tegula: latus imaginis petrae in unitatibus mundi
 *
 * Redde: FALSUM si argumentum NIHIL, petra prava aut memoria deficit
 */
b32
oppidum_materiam_generare (
            Piscina* piscina,
     constans Imago* petra,
                f32  tegula,
                i32  semen,
     OppidumMateria* exitus);

#endif /* OPPIDUM_MATERIA_H */
