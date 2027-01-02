/* ambulator_nexus_conclavia.h - DOMUS INTRANDAE: domus quae intrantur
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 */
#ifndef AMBULATOR_NEXUS_CONCLAVIA_H
#define AMBULATOR_NEXUS_CONCLAVIA_H

/* <aedilis corpus="lib/ambulator_nexus_conclavia.c"/> */

#include "latina.h"
#include "oppidum_materia.h"
#include "oppidum_munia.h"
#include "moderamen.h"
#include "optiones_ludi.h"

structura Cursus;
structura Optiones;

nomen structura {
    /* I: domus intrantur. Probationes: II persona ipsa intrat et exit;
     * III omnes domus ordine; IV prima, et manet; V ordine inverso */
    s64 conclavia;
} OptionesConclavium;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_conclavia_optiones (
    OptionesConclavium* o);

/* CONCLAVIA (-conclavia): quae domus intrari possint, et texturae
 * oppidi quibus et foris et intus utuntur */
vacuum
ambulator_nexus_conclavia_parare (
                    structura Cursus* cursus,
         constans structura Optiones* optiones,
              OppidumMunia* munia,
             OppidumMateria* materia);

vacuum
ambulator_nexus_conclavia_agere (
    structura Cursus* cursus,
       s64  ms);

/* texturae oppidi non mutantur: semel leguntur, cum ludus incipit, ne
 * ambulans ad ianuam haereat */
vacuum
ambulator_nexus_conclavia_texturis_fidere (
    structura Cursus* cursus);

/* A quae intus tenta erat (exitus) foris tacet donec solvitur */
vacuum
ambulator_nexus_conclavia_bullam_tacere (
              structura Cursus* cursus,
    ModeramenNotitia* notitia);

#endif /* AMBULATOR_NEXUS_CONCLAVIA_H */
