/* onus_machinae.h - quantum nuclei machinae laborent: omnes processus
 * una, et processus hic solus
 *
 * Numeri CRESCENTES sunt (ab initio machinae aut processus): onus inter
 * duas lectiones differentia est. Sic quaestio "num alia programmata
 * machinam tenebant?" respondetur:
 *
 *   alienum = (d occupati - d proprii) / d totius
 *
 * Tempus proprium omnia fila processus complectitur. Granum systematis
 * grossum est (Windows circa XVI ms): lectiones minus quam C ms
 * distantes nihil dicunt.
 *
 * Variantes: Windows GetSystemTimes et GetProcessTimes; macOS
 * host_statistics et getrusage; Linux /proc/stat et getrusage.
 */
#ifndef ONUS_MACHINAE_H
#define ONUS_MACHINAE_H

#include "latina.h"

nomen structura {
    i64 totum;         /* microsecundae omnium nucleorum, otiosae
                        * inclusae */
    i64 occupatum;     /* quibus nuclei laboraverunt, quicumque
                        * processus */
    i64 proprium;      /* processus hic solus */
} OnusMachinae;

/* FALSUM (omnia ZEPHYRUM) si systema non respondet */
b32
onus_machinae_legere (
    OnusMachinae* onus);

/* TEMPUS PROCESSORIS fili vocantis: crescit solum dum filum re vera
 * currit. Quod inter duas lectiones deest, filum stetit (exspectans aut
 * nucleo ab aliis occupato). Pulsus unitas systematis est; ZEPHYRUM si
 * ignotum */
i64
onus_fili_pulsus (vacuum);

/* ms per pulsum; in Windows metiendo quaeritur (circa ms I): semel, ad
 * initium. 0.0 si ignotum */
f64
onus_fili_ms_per_pulsum (vacuum);

#endif /* ONUS_MACHINAE_H */
