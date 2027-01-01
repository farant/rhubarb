/* telephoni_status_ios.m - limes memoriae et calor (vide
 * telephoni_status.h) */

#include "postulata_ios.h"
#import <Foundation/Foundation.h>
#include <os/proc.h>

#include "telephoni_status.h"

b32
telephoni_statum_legere (
    TelephoniStatus* status)
{
    status->reliqua  = (i64)os_proc_available_memory();
    status->calor    = (s32)[[NSProcessInfo processInfo] thermalState];
    redde VERUM;
}
