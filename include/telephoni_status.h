/* telephoni_status.h - quid systema telephoni processui adhuc permittat
 *
 * iOS processum necat ubi vestigium limitem eius transit, et machinam
 * calentem tardat: ludus utrumque legit, ut mensura causam nominet.
 * Alibi (lib/telephoni_status.c) nihil notum est.
 */

#ifndef TELEPHONI_STATUS_H
#define TELEPHONI_STATUS_H

#include "latina.h"

nomen structura {
    i64 reliqua;     /* octeti ante limitem processus; 0: ignotum */
    s32 calor;       /* 0 nullus, I levis, II gravis, III extremus;
                      * -I: ignotus */
} TelephoniStatus;

/* FALSUM: systema haec non dicit */
b32
telephoni_statum_legere (
    TelephoniStatus* status);

#endif /* TELEPHONI_STATUS_H */
