/* ambulator_puteus.h - PUTEUS OPPIDI movetur: situla cum manibus
 * haurientis (VitaIncola.funis) descendit, impletur, ascendit
 *
 * Si hauriens abducitur, situla sua sponte ad locum suum redit. Sine
 * vicanis quiescit.
 *
 * USUS:
 *   ambulator_puteum_parare(&p, piscina, &locus, munia, materia, rupes);
 *   post vicanos: ambulator_puteum_gradui(&p, vita, secundae);
 *   ambulator_puteum_locare(&p, oculus, index);
 */
#ifndef AMBULATOR_PUTEUS_H
#define AMBULATOR_PUTEUS_H

/* <aedilis corpus="lib/ambulator_puteus.c"/> */

#include "latina.h"
#include "incola_vita.h"
#include "oppidum_locus.h"
#include "oppidum_materia.h"
#include "oppidum_munia.h"
#include "oppidum_munia_statua.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stereometria.h"
#include "textura_genita.h"

#define AMBULATOR_PUTEI        IV
#define AMBULATOR_PUTEI_VISUS  95.0f    /* ultra: non pingitur */

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 angulus;         /* +z ad haurientem */
    f32 funis;           /* quantum situla infra locum suum sit */
    b32 plena;
    b32 trahitur;        /* aliquis funem tenet */
} AmbulatorPuteusSedes;

nomen structura {
                     s32  numerus;
    AmbulatorPuteusSedes  sedes[AMBULATOR_PUTEI];
    OppidumPuteusMobilis  mobilis;
      StereometriaMatrix  matrix;     /* nodus unus, in quiete */
} AmbulatorPuteus;

/* FALSUM: puteus nullus, argumentum NIHIL aut memoria deficit; tum
 * cetera nihil faciunt */
b32
ambulator_puteum_parare (
            AmbulatorPuteus* p,
                    Piscina* piscina,
      constans OppidumLocus* locus,
      constans OppidumMunia* munia,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes);

/* @vita: NIHIL licet */
vacuum
ambulator_puteum_gradui (
        AmbulatorPuteus* p,
    constans IncolaVita* vita,
                    f32  secundae);

vacuum
ambulator_puteum_locare (
    constans AmbulatorPuteus* p,
          StereometriaVector  oculus,
               StatuaLocatae* index);

#endif /* AMBULATOR_PUTEUS_H */
