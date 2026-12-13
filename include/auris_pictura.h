/* auris_pictura.h - PICTURA AURIS: analysis ut imago
 * (spec project-specs/auris-spec.md IV.4, D4; planum
 * project-specs/auris-plan.md T4, T9).
 *
 * QUID: pictura UNA ut Mandata (index delineandi vici, mandatum.h),
 * ut latus vici postea idem vocet quod auditio nunc in PNG vertit.
 *   supra (~XX%)  unda (minima/maxima per columnam) cum involucro rms
 *                 superposito; initia ut notae
 *   infra         spectrogramma: frequentia LOGARITHMICA (XX Hz ad
 *                 frequentia_suprema), dB per scalam colorum cuius
 *                 luminositas STRICTE crescit (in griseo quoque
 *                 legitur); lineae et tituli ad 100, 1k, 10k; via
 *                 altitudinis superposita ubi vocalis
 *   ima           axis temporis in s, fons 6x8
 *
 * SPECTROGRAMMA ut IMAGO: auris_picturam_componere imaginem (pixellum
 * per tabulam et ordinem, ex analysis->spectrogramma) in piscina
 * vocantis aedificat et REDDIT, et mandata_imago cum fonte
 * "auris:spectrogramma" ponit. Rasterizator imaginem per ImagoFons
 * petit: auris_imago_fons, ctx = imago reddita. Status occultus nullus;
 * mandata pixela numquam ferunt (delineare_mandata.h).
 *
 * USUS:
 *   (PNG)   auris_picturam_scribere(a, MCC, DC, "x.png", piscina);
 *   (vicus) Imago* s = auris_picturam_componere(a, fines,
 *                                   mandata, piscina);
 *           delineare_mandata(mandata, tabula, auris_imago_fons,
 *                             (vacuum*)s);
 */
/* <aedilis corpus="lib/auris_pictura.c"/> */
#ifndef AURIS_PICTURA_H
#define AURIS_PICTURA_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "mandatum.h"
#include "imago_typus.h"
#include "auris.h"

/* fons imaginis spectrogrammatis in mandatis */
#define AURIS_FONS_SPECTROGRAMMATIS "auris:spectrogramma"

/* pictura intra fines in mandata (omnia primitiva intra fines);
 * reddit imaginem spectrogrammatis (ctx pro auris_imago_fons), NIHIL
 * si memoria deest. Non constans: imago vocantis est, et ctx
 * ImagoFons vacuum* est (constans abiectum -Wcast-qual vetat) */
Imago*
auris_picturam_componere (
    constans AurisAnalysis* analysis,
                     Fines  fines,
                   Mandata* mandata,
                   Piscina* piscina);

/* ImagoFons (delineare_mandata.h): ctx = imago ab
 * auris_picturam_componere reddita; provenientia alia quam
 * AURIS_FONS_SPECTROGRAMMATIS -> NIHIL */
constans Imago*
auris_imago_fons (
    chorda  provenientia,
    vacuum* ctx);

/* componere + rasterizare (tabula nuda) + PNG (RGB). FALSUM: latitudo
 * aut altitudo 0, memoria, scriptio */
b32
auris_picturam_scribere (
    constans AurisAnalysis* analysis,
                       i32  latitudo,
                       i32  altitudo,
        constans character* via,
                   Piscina* piscina);

#endif /* AURIS_PICTURA_H */
