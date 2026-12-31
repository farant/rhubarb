/* ambulator_lampyrides.h - lampyrides (lampyrides.h) in terra generata
 * ambulatoris: ubi prata, ripae et margines silvae sint, ex regione
 * quaeritur
 *
 * USUS:
 *   ambulator_lampyrides_initiare(&a, piscina);
 *   quoque quadro, foris:
 *     ambulator_lampyrides_in_lucem(&a, &regio, &caelum, &spectator,
 *         tempus, &lux);
 */
/* <aedilis corpus="lib/ambulator_lampyrides.c"/> */
#ifndef AMBULATOR_LAMPYRIDES_H
#define AMBULATOR_LAMPYRIDES_H

#include "latina.h"
#include "lampyrides.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "terrenum.h"

nomen structura {
         Lampyrides lampyrides;
    LampyridumMores mores;
    StatuaScintilla scintillae[STATUA_PICTRIX_SCINTILLAE_MAXIMAE];
                i32 maximae;    /* lucentes simul, ab initio */
                f64 tempus;     /* ultimae vocationis */
} AmbulatorLampyrides;

/* FALSUM: memoria deest, nullae */
b32
ambulator_lampyrides_initiare (
    AmbulatorLampyrides* a,
                Piscina* piscina);

/* quid de loco (x, z) valeat; idem ac LampyridumTerra.locus */
vacuum
ambulator_lampyridum_locus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
           LampyridumLocus* locus);

/* lucentes nunc in @lux ponere (scintillae, scintillarum); vivunt
 * usque ad vocationem proximam. Non initiata: nihil */
vacuum
ambulator_lampyrides_in_lucem (
             AmbulatorLampyrides* a,
          constans TerrenumRegio* regio,
       constans LampyridumCaelum* caelum,
    constans LampyridumSpectator* spectator,
                             f64  tempus,
                StatuaPictrixLux* lux);

#endif /* AMBULATOR_LAMPYRIDES_H */
