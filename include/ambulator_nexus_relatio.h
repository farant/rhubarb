/* ambulator_nexus_relatio.h - ACTA, IMAGINES, TEMPORA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -imago VIA     quadrum ultimum ut PNG in fine scribitur
 * -acta DIR      DIR/ambulator.acta lineas accipit; dum currit, si
 *                DIR/petitio apparet, quadrum in DIR/ambulator.png
 *                scribitur et petitio deletur
 * -defectus VIA  ACTA DEFECTUUM (ambulator_defectus.h): quid pingi
 *                non potuit (tabula plena, persona absens ...), cum
 *                hora, loco, semine, persona. Ordinarie
 *                ~/.rhubarb/ambulator/defectus.acta, sed nulla cum
 *                -occulta, -passus aut -fumus. '-': nulla.
 * -memoriale DIR ludus scribitur (ambulator_nexus_memoriale.h); '-':
 *                nusquam
 * -quadri-tempus 1 machina graphica quadrum TOTUM metitur, ab initio
 *                ad finem (tempora partium tum tacent; in Mac partes
 *                simul currunt, ergo summa earum falsa est); 2 et
 *                quadra singula scribit
 */
#ifndef AMBULATOR_NEXUS_RELATIO_H
#define AMBULATOR_NEXUS_RELATIO_H

/* <aedilis corpus="lib/ambulator_nexus_relatio.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    constans character* via_imaginis;
    constans character* acta;
    constans character* via_defectuum;  /* NIHIL ordinaria */
    constans character* commentarius;  /* NIHIL: domi */
    constans character* memoriale;     /* item */
                   b32  graphum;
                   s64  quadri_tempus;  /* II: et quadra singula */
} OptionesRelationis;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_relatio_optiones (
    OptionesRelationis* o);

/* verba quae tabula iudicare non potest. FALSUM: causa nominata */
b32
ambulator_nexus_relatio_perficere (
    OptionesRelationis* o,
         OptionesCausa* causa);

#endif /* AMBULATOR_NEXUS_RELATIO_H */
