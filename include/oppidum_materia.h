/*
 * oppidum_materia.h - texturae oppidi: opus quadratum e tofo,
 * tectorium vetus, tegulae, strata viarum, lignum
 *
 * OPUS: lapides secti in octo ordinibus, iuncturis tenuibus, petra loci
 * impleti. Cetera:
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
#include "muri_materia.h"
#include "piscina.h"
#include "textura_genita.h"

#define OPPIDUM_MATERIA_LATUS       DXII
/* tectorium: pixelum operis = pixelum tectorii (tegula operis bis et
 * quater repetita), ut lapides sub calce lapsa iidem sint */
#define OPPIDUM_TECTORII_LATITUDO   (OPPIDUM_MATERIA_LATUS * II)
#define OPPIDUM_TECTORII_ALTITUDO   (OPPIDUM_MATERIA_LATUS * IV)
#define OPPIDUM_TECTORII_COLORES    III

/* latera tegularum in unitatibus mundi: s (secus), t (deorsum) */
#define OPPIDUM_OPERIS_TEGULA_S     6.0f   /* lapides I x 0.5 */
#define OPPIDUM_OPERIS_TEGULA_T     4.0f
#define OPPIDUM_TECTORII_TEGULA_S   12.0f
#define OPPIDUM_TECTORII_TEGULA_T   16.0f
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
    TexturaGenita testa;       /* argilla cocta: levis, sine foveis */
              i32 semen;       /* quo opus factum est */
      MuriMateria arcuum;          /* lapides arcuum (muri_statua.h) */
} OppidumMateria;

/*
 * oppidum_operis_lapidem - lapidem unum in textura operis invenire
 *
 * @ordo:     ordo in tegula, a summo; quivis numerus (repetit)
 * @latitudo: minima in unitatibus mundi; ordo quisque lapidem unitatis
 *            I habet. Nullus tam latus: latissimus
 * @sors:     quis ex satis latis
 * @s0, @s1:  fines in coordinatis texturae (I = tegula tota), in
 *            mediis iuncturis
 */
vacuum
oppidum_operis_lapidem (
     i32  semen,
     s32  ordo,
     f32  latitudo,
     i32  sors,
     f32* s0,
     f32* s1);

/*
 * oppidum_materiam_generare - texturas omnes in piscina facere
 *
 * @petra:  imago coloris petrae loci (repetens, IV unitates per
 *          latus), aut NIHIL (lapis granosus)
 *
 * Redde: FALSUM si argumentum NIHIL, petra prava aut memoria deficit
 */
b32
oppidum_materiam_generare (
            Piscina* piscina,
     constans Imago* petra,
                i32  semen,
     OppidumMateria* exitus);

#endif /* OPPIDUM_MATERIA_H */
