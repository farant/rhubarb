/*
 * superficies.h - superficies materiae ut strues stratorum
 * (project-specs/granitum-plan.md, D10)
 *
 * Superficies non una formula fit sed STRATIS ordine positis: quodque
 * stratum scalam suam habet et per VELUM (0 .. 1) in priora miscetur.
 * Stratum colorem, altitudinem, asperitatem et aperturam scribit;
 * relevum (tabula normalium) in fine ex altitudine MIXTA sumitur, ergo
 * strata inter se relevum non corrumpunt.
 *
 * Haec plagula tabulam solam tenet et finem; strata ipsa familiae
 * scribunt (granitum_superficies.h). Strata communia (lichen, rubigo)
 * hic addentur.
 *
 * Omnia in puncto fixo (fixus.h): octeti iidem in omni machina.
 * Tabula REPETIT si strata repetunt: finis differentias circum
 * margines sumit.
 */

#ifndef SUPERFICIES_H
#define SUPERFICIES_H

/* <aedilis corpus="lib/superficies.c"/> */

#include "latina.h"
#include "piscina.h"
#include "textura_genita.h"

nomen structura {
    i32  latus;       /* pixela per latus */
    s32* color;       /* tres per pixelum: sRGB, [0, FIXUS_UNUM] */
    s32* altitudo;    /* [0, FIXUS_UNUM] */
    s32* asperitas;   /* [0, FIXUS_UNUM]: 0 speculum, UNUM hebes */
    s32* apertura;    /* [0, FIXUS_UNUM]: UNUM apertum, 0 cavum
                       * obscurum (lucem ambientem minuit) */
} Superficies;

/*
 * superficies_creare - tabulam vacuam in piscina facere
 *
 * Initio: color medius cinereus, altitudo dimidia, asperitas et
 * apertura plenae.
 *
 * Redde: NIHIL si piscina NIHIL, latus non potentia binarii intra
 * TEXTURA_GENITA_LATUS_MINIMUM .. _MAXIMUM, aut memoria deficit
 */
Superficies*
superficies_creare (
    Piscina* piscina,
        i32  latus);

/*
 * superficies_miscere - stratum in pixelum unum miscere
 *
 * Quisque canalis fit prior + (novus - prior) * velum.
 *
 * @color: tres numeri sRGB in [0, FIXUS_UNUM]
 * @velum: [0, FIXUS_UNUM]; FIXUS_UNUM priora plene tegit. Coguntur
 *     omnia. Superficies NIHIL aut locus extra tabulam: nihil fit
 */
vacuum
superficies_miscere (
     Superficies* s,
             i32  x,
             i32  y,
    constans s32* color,
             s32  altitudo,
             s32  asperitas,
             s32  apertura,
             s32  velum);

/*
 * superficies_illuminare - colorem pixeli per factorem ducere
 * (stratum toni: FIXUS_UNUM nihil mutat). Alii canales manent
 */
vacuum
superficies_illuminare (
    Superficies* s,
            i32  x,
            i32  y,
            s32  factor);

/*
 * superficies_finire - tres imagines ex tabula facere
 *
 * @vis_eminentiae: altitudo plena ut pars lateris tegulae, in puncto
 *     fixo (FIXUS_UNUM / L = 0.02); ZEPHYRUM relevum planum dat
 *
 * color: octeti sRGB, opacus. normales: viride SURSUM imaginis.
 * physica: rubrum apertura, viride asperitas, caeruleum CCLV.
 *
 * Redde: FALSUM si argumentum NIHIL aut memoria deficit
 */
b32
superficies_finire (
    constans Superficies* s,
                     s32  vis_eminentiae,
                 Piscina* piscina,
           TexturaGenita* exitus);

#endif /* SUPERFICIES_H */
