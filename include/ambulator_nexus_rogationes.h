/* ambulator_nexus_rogationes.h - PORTUS ROGATIONUM: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -rogationes N  PORTUS ROGATIONUM: I (ordinarium) ambulator in
 *                127.0.0.1 audit et numerum portus in
 *                build/ambulator/portus.txt scribit. Verba: locus,
 *                status, castella, mandatum, imago NOMEN.png (in
 *                build/ambulator/), valores [PRAEFIXUM], valor
 *                NOMEN, explica NOMEN (tabula communis,
 *                ambulator_constitutio.h). Haec nihil in ludo mutant.
 *                'mandatum' optiones dat quibus ambulator alter
 *                eundem visum repetit. Si alius ambulator iam ex
 *                eodem directorio audit, hic id dicit et sine portu
 *                currit. 0: portus non aperitur.
 *                II: IUSSA quoque accipit, quae ludum currentem
 *                mutant (ambulator_iussum.h): i X Z, specta G [I],
 *                hora H, tempus-anni N, aura N [1], nubes N,
 *                persona G. Rogatio
 *                'status' dat 'saltus' (I dum saltus iussus
 *                pendet: tesserae circa metam per quadra struuntur)
 *                et quadra_quieta (tot quadra nihil structum est).
 */
#ifndef AMBULATOR_NEXUS_ROGATIONES_H
#define AMBULATOR_NEXUS_ROGATIONES_H

/* <aedilis corpus="lib/ambulator_nexus_rogationes.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 rogationes;  /* 0 portus non aperitur */
} OptionesRogationum;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_rogationes_optiones (
    OptionesRogationum* o);

#endif /* AMBULATOR_NEXUS_ROGATIONES_H */
