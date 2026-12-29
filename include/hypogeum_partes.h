/* hypogeum_partes.h - quid in cubiculo hypogei stet: pontes, pulpita,
 * columnae, moles, ara, arca
 *
 * Ex munere, forma, varietate et ostiis cubiculi series capsarum fit.
 * Eadem series et corpora sistit et pictoribus dicit quid ubi pingant:
 * qui partes pulchriores habet, genus et mensuram legit.
 *
 * MENSURAE integrae, in QUARTIS unitatis; x et z a medio cubiculi.
 * Ubi neque SOLUM neque PONS est, ibi HIATUS est.
 *
 * SALIENDA: spatium maximum inter pulpita HYPOGEUM_SALTUS_LATUS,
 * ascensus maximus HYPOGEUM_SALTUS_ALTUS. Pulpita ordine itineris
 * veniunt, a limine ad mercedem.
 *
 * USUS:
 *   HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
 *   s32 numerus = hypogeum_partes(&solum, cubiculum, partes);
 */
#ifndef HYPOGEUM_PARTES_H
#define HYPOGEUM_PARTES_H

/* <aedilis corpus="lib/hypogeum_partes.c"/> */

#include "latina.h"
#include "hypogeum.h"

#define HYPOGEUM_PARTES_MAXIMAE   16
#define HYPOGEUM_QUARTAE          4      /* per unitatem */
#define HYPOGEUM_SOLI_IMUM        (-8)
#define HYPOGEUM_SALTUS_LATUS     10     /* quartae: II.V unitates */
#define HYPOGEUM_SALTUS_ALTUS     3      /* quartae: 0.75 */
#define HYPOGEUM_MOLIS_SUMMUM     24

nomen enumeratio {
    HYPOGEUM_PARS_SOLUM = ZEPHYRUM,
    HYPOGEUM_PARS_PONS,
    HYPOGEUM_PARS_PULPITUM,
    HYPOGEUM_PARS_COLUMNA,
    HYPOGEUM_PARS_MOLES,
    HYPOGEUM_PARS_ARA,
    HYPOGEUM_PARS_ARCA,
    HYPOGEUM_PARS_MERCES,             /* locus solus, sine capsa */
    HYPOGEUM_PARS_DOLIUM          /* explodere potest */
} HypogeumParsGenus;

nomen structura {
    HypogeumParsGenus genus;
                  s32 x;              /* medium */
                  s32 z;
                  s32 latitudo;       /* secundum x */
                  s32 profunditas;    /* secundum z */
                  s32 imum;
                  s32 summum;
} HypogeumPars;

/* Redde: quot partes scriptae, semper I aut ultra */
s32
hypogeum_partes (
    constans Hypogeum* solum,
                  s32  cubiculum,
         HypogeumPars* exitus);

/* latera cubiculi quae ostia habent. Directiones: 0 +z, I +x, II -z,
 * III -x. Redde: numerus */
s32
hypogeum_ostia_cubiculi (
    constans Hypogeum* solum,
                  s32  cubiculum,
                  b32* latera);

#endif /* HYPOGEUM_PARTES_H */
