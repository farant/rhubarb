/* memoria_processus_ios.m - vestigium per task_info (TASK_VM_INFO).
 * proc_pid_rusage in iOS non datur: processus SE SOLUM legit, pid
 * alienus FALSUM. Vide memoria_processus.h. */

#include "postulata_ios.h"
#include "memoria_processus.h"
#include <string.h>
#include <unistd.h>
#include <mach/mach.h>

b32
memoria_processus_legere (
                  s32  pid,
     MemoriaProcessus* exitus)
{
              task_vm_info_data_t usus;
           mach_msg_type_number_t numerus = TASK_VM_INFO_COUNT;

    si (exitus == NIHIL)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(MemoriaProcessus));
    si (pid != ZEPHYRUM && pid != (s32)getpid())
    {
        redde FALSUM;
    }
    memset(&usus, ZEPHYRUM, magnitudo(usus));
    si (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&usus,
        &numerus) != KERN_SUCCESS)
    {
        redde FALSUM;
    }
    exitus->vestigium       = (i64)usus.phys_footprint;
    exitus->vestigium_apex  = (i64)usus.ledger_phys_footprint_peak;
    exitus->residens        = (i64)usus.resident_size;
    redde VERUM;
}
