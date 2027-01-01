/* ambulator_nexus_tempus.h - HORA, DIES, TEMPUS ANNI: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -hora H        DIES ET NOX (diurnum.h): hora diei initio (0 ..
 *                XXIII); horologium currit ut -dies dicit. Pictor lucis
 *                solus diem et noctem videt. Claves t et T horam
 *                unam promovent et reducunt (et horologium, si non
 *                datum, a meridie incipiunt)
 *                Clavis n lucem SPECULAREM (nitor et metallum
 *                materiarum) tollit et reddit.
 *                Clavis m TABULAS materiarum (relevum,
 *                asperitas, occlusio) tollit et reddit.
 *                Persona servata horam suam, tempus anni et dies in
 *                eo secum habet (mundus ordinarius): haec -hora et
 *                -tempus-anni vincunt, quae solum personae sine die
 *                servato initium dant. Cum -passus nihil horum
 *                legitur nec scribitur
 * -dies N        dies totus N secundas durat (0: horologium stat);
 *                sine -hora ab hora IX incipit. Ordinarie, cum homo
 *                in terra infinita ludit, "dies.secundae" tabulae
 *                communis (1200); in cursibus sine homine 0
 */
#ifndef AMBULATOR_NEXUS_TEMPUS_H
#define AMBULATOR_NEXUS_TEMPUS_H

/* <aedilis corpus="lib/ambulator_nexus_tempus.c"/> */

#include "latina.h"
#include "optiones_ludi.h"

nomen structura {
    s64 hora;  /* -I: non data */
    s64 minuta;
    s64 dies;  /* -I: non datae */
    s64 tempus_anni;
    s64 tempus_dies;  /* 0: solo iussu; -I: "dies.tempori" */
    s64 lactea;  /* centesimae */
} OptionesTemporis;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_tempus_optiones (
    OptionesTemporis* o);

#endif /* AMBULATOR_NEXUS_TEMPUS_H */
