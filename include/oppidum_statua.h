/* oppidum_statua.h - statuae oppidi (oppidum.h): formae cum
 * materiis suis (oppidum_materia.h)
 *
 * Oppidum in PARTES dividitur (series domorum, dimidia sinistra et
 * dextra, et quae extra series sunt), ut pictor non visas omittat.
 * Quaeque pars statuas duas habet: PICTURAM, et GRESSUM simpliciorem
 * sine rebus sub quibus ambulatur (fornices portarum, arcus, subgrundae).
 *
 * Axes statuarum: x et z ut in consilio, y altitudo consilii; unitates
 * mundi (OPPIDUM_UNITAS partes = I). Vocans totum transfert.
 */
#ifndef OPPIDUM_STATUA_H
#define OPPIDUM_STATUA_H

/* <aedilis corpus="lib/oppidum_statua.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_materia.h"
#include "piscina.h"
#include "statua.h"

#define OPPIDUM_PARTES_MAXIMAE  XVI

nomen structura {
    Statua* pictura;
    Statua* gressus;    /* aut NIHIL */
       i32  triangula;  /* picturae */
} OppidumPars;

/*
 * oppidum_statuas_struere
 *
 * @gradus: quae ad hunc gradum aedificata sunt (OPPIDUM_GRADUS_*);
 *          OPPIDUM_GRADUUM: omnia
 * @materia: texturae (vivant dum statuae vivunt), aut NIHIL: colores
 *          plani
 * @rupes: superficies petrae loci, quam pes domuum in ora rupis
 *         induit, aut NIHIL
 * @partes: exitus; OPPIDUM_PARTES_MAXIMAE capiat
 *
 * Redde: numerus partium (ZEPHYRUM si argumentum NIHIL aut memoria
 *        deficit)
 */
i32
oppidum_statuas_struere (
                    Piscina* piscina,
           constans Oppidum* o,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
                        i32  gradus,
                OppidumPars* partes);

#endif /* OPPIDUM_STATUA_H */
