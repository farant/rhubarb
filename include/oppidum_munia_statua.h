/* oppidum_munia_statua.h - STILUS oppidi Italici pro muniis: formae
 * partium (munia.h) et quantum spatii quaeque poscat
 *
 * Alius stilus = alia plagula cum eisdem duabus functionibus; munia et
 * oppidum_munia.h eum nesciunt.
 */
#ifndef OPPIDUM_MUNIA_STATUA_H
#define OPPIDUM_MUNIA_STATUA_H

/* <aedilis corpus="lib/oppidum_munia_statua.c"/> */

#include "latina.h"
#include "munia.h"
#include "oppidum_materia.h"
#include "oppidum_munia.h"
#include "oppidum_statua.h"
#include "piscina.h"
#include "textura_genita.h"

/* MUNIA_PARTIUM; ad oppidum_munia_struere */
constans MuniaForma*
oppidum_munia_formae (
    vacuum);

/*
 * oppidum_munia_statuas_struere - partes ut statuae in axibus oppidi
 *
 * @materia, @rupes: texturae (ut in oppidum_statua.h), aut NIHIL:
 *          colores plani
 * @fixae:  exitus: quae semper stant, cum gressu
 * @vivae:  exitus: quae solum videntur dum locus viget (panes);
 *          pictura NIHIL si nullae. Nemo in eas offendit
 *
 * Redde: FALSUM si argumentum NIHIL, partes nullae aut memoria deficit
 */
b32
oppidum_munia_statuas_struere (
                     Piscina* piscina,
       constans OppidumMunia* m,
     constans OppidumMateria* materia,
      constans TexturaGenita* rupes,
                 OppidumPars* fixae,
                 OppidumPars* vivae);

/* PUTEI partes quae moventur, extra statuas fixas. Axes: origo pes
 * putei medius, +z ad haurientem (d), +y sursum. Quomodo moveantur:
 * ambulator_puteus.h */
#define OPPIDUM_PUTEI_TROCHLEA   2.55f      /* y axis rotae */
#define OPPIDUM_PUTEI_SITULA     1.2f       /* y fundi quiescentis */
#define OPPIDUM_PUTEI_SITULA_Z   (-0.165f)
#define OPPIDUM_PUTEI_ANSA       0.51f      /* supra fundum: ibi funis */

nomen structura {
    Statua* situla;          /* vacua; origo fundus medius */
    Statua* situla_plena;
    Statua* funis;           /* ab origine deorsum, longitudo I */
    Statua* retinaculum;     /* funis a trochlea ad labrum, spirae; in
                              * axibus putei. Solum dum nemo trahit */
} OppidumPuteusMobilis;

/* @materia, @rupes: eaedem quae statuis fixis datae sunt. FALSUM si
 * argumentum NIHIL aut memoria deficit */
b32
oppidum_puteum_mobilem_struere (
                    Piscina* piscina,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
       OppidumPuteusMobilis* mobilis);

#endif /* OPPIDUM_MUNIA_STATUA_H */
