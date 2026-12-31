/*
 * muri_materia.h - texturae operis lapidei castellorum
 * (castella-spec, gradus V: "a laid-stone tile with coordinates along
 * the path, brick, core and rubble; shared textures")
 *
 * Duae tegulae repetentes, ut in officina (view.js: `laid`, `rough`):
 *
 *   STRATA  lapides in octo ordinibus cum iuncturis calcis. Latus
 *           tegulae MURI_MATERIA_TEGULA unitatum muri est, ergo
 *           ordo tegulae ordo muri est. Facies muri (et, minore
 *           mensura, fasciae latericiae) eam ferunt.
 *   RUDIS   caementa in calce: nucleus, summa fracta, latera, acervi.
 *
 * et tertia minor, LAPIS: lapis solus sine iuncturis, pro saxis
 * solutis (per locum proiecta, MURI_MATERIA_LAPIDIS_TEGULA).
 *
 * LAPIS LOCI: si imago petrae datur (tegula graniti qua rupes terreni
 * vestiuntur), quisque lapis ex ea impletur, loco suo fortuito, ut
 * grana per iuncturam non transeant. Imago ad medium suum
 * normalizatur (tegula paene alba manet) et 'medius' colorem petrae
 * dat: materia muri eum multiplicat, ergo murus ex petra loci
 * caesus apparet. Sine imagine lapis cinereus granosus est.
 *
 * Texturae COMMUNES esse debent (castella-spec C20): semel generentur
 * et omnes muri eas monstrent (statua_structor_texturas_alienas).
 *
 * Octeti iidem in omni machina: numeri integri, radix sola fluitans.
 */

#ifndef MURI_MATERIA_H
#define MURI_MATERIA_H

/* <aedilis corpus="lib/muri_materia.c"/> */

#include "latina.h"
#include "imago.h"
#include "piscina.h"
#include "textura_genita.h"

#define MURI_MATERIA_LATUS    DXII   /* pixela per latus */
#define MURI_MATERIA_ORDINES  VIII   /* ordines lapidum in tegula */
#define MURI_MATERIA_TEGULA   8.0    /* latus in unitatibus muri */
#define MURI_MATERIA_LAPIDIS_LATUS   CCLVI
#define MURI_MATERIA_LAPIDIS_TEGULA  4.0f   /* eadem densitas */

nomen structura {
    TexturaGenita strata;
    TexturaGenita rudis;
    TexturaGenita lapis;
              f32 medius[III];  /* color medius petrae, sRGB 0 .. 255;
                                 * sine petra cinereus */
              b32 petra;        /* imago petrae data est */
              s32 lapides;      /* opus quadratum: lapides aequi per
                                 * ordinem tegulae, quisque cellula una
                                 * muri; 0: latitudines fortuitae */
} MuriMateria;

/* OPUS QUADRATUM: lapides aequi in ordinibus aequis, impares dimidio
 * moti, ut cellulae muri. Qui videtur lapis is est qui cadit */
nomen structura {
    s32 lapides;        /* per latus tegulae, II .. XVI */
    f64 iunctura;       /* latitudo tota, unitates muri */
    f64 cellula;        /* mensura lapidis, unitates muri */
    f64 ordo_altitudo;
    f64 inaequalitas;   /* 0 .. 1: quantum toni lapidum differant */
} MuriMateriaQuadrata;

/*
 * muri_materia_generare - tegulas in piscina facere
 *
 * @petra:  imago coloris petrae loci (repetens), aut NIHIL
 * @tegula: latus imaginis petrae in unitatibus muri (maius ZEPHYRO
 *          si petra datur)
 * @semen:  iuncturae et toni lapidum
 *
 * Redde: FALSUM si argumentum NIHIL, petra sine pixelis aut tegula
 *        prava, aut memoria deficit
 */
b32
muri_materia_generare (
            Piscina* piscina,
     constans Imago* petra,
                f32  tegula,
                i32  semen,
        MuriMateria* exitus);

/*
 * muri_materia_quadrata_generare - ut muri_materia_generare, sed
 * tegula STRATA opere quadrato
 *
 * Redde: FALSUM ut illa, aut si forma prava
 */
b32
muri_materia_quadrata_generare (
                         Piscina* piscina,
                  constans Imago* petra,
                             f32  tegula,
                             i32  semen,
    constans MuriMateriaQuadrata* forma,
                     MuriMateria* exitus);

#endif /* MURI_MATERIA_H */
