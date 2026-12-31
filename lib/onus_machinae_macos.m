/* onus_machinae_macos.m - onus machinae per host_statistics et
 * getrusage (vide onus_machinae.h). In .m solum quia examen typos
 * mach/mach.h non novit; nihil hic Objective-C est. */

#include "postulata_macos.h"
#include "onus_machinae.h"
#include <mach/mach.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

/* pulsus C per secundam: Darwin (CLK_TCK) et Linux (USER_HZ) */
#define PULSUS_UNUS   ((i64)10000)

b32
onus_machinae_legere (
    OnusMachinae* onus)
{
    host_cpu_load_info_data_t pulsus;
       mach_msg_type_number_t numerus = HOST_CPU_LOAD_INFO_COUNT;
              structura rusage usus;
                  mach_port_t hospes;
                kern_return_t status;

    si (!onus)
    {
        redde FALSUM;
    }
    memset(onus, ZEPHYRUM, magnitudo(*onus));
    hospes  = mach_host_self();
    status  = host_statistics(hospes, HOST_CPU_LOAD_INFO,
        (host_info_t)&pulsus, &numerus);
    (vacuum)mach_port_deallocate(mach_task_self(), hospes);
    si (status != KERN_SUCCESS)
    {
        redde FALSUM;
    }
    si (getrusage(RUSAGE_SELF, &usus) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    onus->occupatum = ((i64)pulsus.cpu_ticks[CPU_STATE_USER]
        + (i64)pulsus.cpu_ticks[CPU_STATE_SYSTEM]
        + (i64)pulsus.cpu_ticks[CPU_STATE_NICE]) * PULSUS_UNUS;
    onus->totum = onus->occupatum
        + (i64)pulsus.cpu_ticks[CPU_STATE_IDLE] * PULSUS_UNUS;
    onus->proprium =
        ((i64)usus.ru_utime.tv_sec + (i64)usus.ru_stime.tv_sec)
            * (i64)1000000
        + (i64)usus.ru_utime.tv_usec + (i64)usus.ru_stime.tv_usec;
    redde VERUM;
}

i64
onus_fili_pulsus (vacuum)
{
    structura timespec t;

    si (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t) != ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (i64)t.tv_sec * (i64)1000000000 + (i64)t.tv_nsec;
}

f64
onus_fili_ms_per_pulsum (vacuum)
{
    redde 1.0e-6;
}
