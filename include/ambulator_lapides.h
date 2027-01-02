#ifndef AMBULATOR_LAPIDES_H
#define AMBULATOR_LAPIDES_H

/*
 * ambulator_lapides.h - domus oppidi PROPE lapidibus veris vestitae:
 * crusta (oppidum_lapides_struere) ante parietes planos, qui manent.
 * Ab operario fit cum oculus accedit, una quaque vice, proxima prima;
 * redditur cum abit. Dum abest nihil deest: paries pictus videtur.
 *
 * <aedilis corpus="lib/ambulator_lapides.c"/>
 */

#include "latina.h"
#include "ambulator_oppidum.h"
#include "opifices.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "stereometria.h"

/* distantiae ab oculo ad parietem ultra limitem */
#define AMBULATOR_LAPIDES_EXITUS       4.0f     /* ne in limine vacillet */
#define AMBULATOR_LAPIDES_PRAEPARATIO  16.0f
#define AMBULATOR_LAPIDES_ABEST        40.0f

enumeratio {
    AMBULATOR_LAPIDES_NULLI = ZEPHYRUM,  /* nondum facti */
    AMBULATOR_LAPIDES_PETITI,
    AMBULATOR_LAPIDES_FACTI,             /* machina nondum habet */
    AMBULATOR_LAPIDES_PARATI,
    AMBULATOR_LAPIDES_NEGATI             /* domus lapides non habet */
};

nomen structura {
             s32  status;
             b32  prope;
             f32  x;                     /* medium domus in mundo */
             f32  y;
             f32  z;
             f32  radius;
    StatuaLocata  locata;
         Piscina* piscina;
} AmbulatorLapidesDomus;

nomen structura {
    constans AmbulatorOppidum* oppidum;
                          f32  limes;       /* 0: nulli */
                          i32  numerus;
        AmbulatorLapidesDomus* domus;
              OpificisTessera  tessera;
                          i32  petita;      /* index domus petitae */
                          i32  visae;       /* in quadro ultimo */
                          i32  factae;      /* ab initio */
} AmbulatorLapides;

/*
 * ambulator_lapides_initiare
 *
 * @oppidum: vivat dum @a vivit; dimissio eius etiam crustis valet
 * @limes:   unitates; 0: nihil umquam fit
 *
 * Redde: FALSUM si argumentum NIHIL aut memoria deficit
 */
b32
ambulator_lapides_initiare (
             AmbulatorLapides* a,
                      Piscina* piscina,
    constans AmbulatorOppidum* oppidum,
                          f32  limes);

/* quoque quadro, ante picturam: opus unum petere, metere, unam statuam
 * machinae tradere, longinquas reddere. @opifices, @sp: aut NIHIL
 * (tunc nihil fit) */
vacuum
ambulator_lapides_curare (
      AmbulatorLapides* a,
              Opifices* opifices,
         StatuaPictrix* sp,
    StereometriaVector  oculus);

vacuum
ambulator_lapides_locare (
    AmbulatorLapides* a,
       StatuaLocatae* index);

/* ante ambulator_oppidum_finire */
vacuum
ambulator_lapides_finire (
    AmbulatorLapides* a,
            Opifices* opifices);

#endif /* AMBULATOR_LAPIDES_H */
