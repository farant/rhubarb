/* probatio_fixa_decipula.c - fixtura cursoris (M5b I.4)
 *
 * CREDO_NON_RUIT circa vocationem functionis hospitis quam machinula
 * NON praebet (getppid: in lexico declarata, aedificatum non est).
 * Sub cursore proles DECIPULA halitat et signo SIGABRT perit, ergo
 * assertio FRACTA est - numquam transitus falsus. Nativa transit
 * (functio adest): ideo AUREUM NULLUM. Si getppid umquam aedificatum
 * fit, probatio lanceatorum rubet: aliam functionem elige.
 */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include <stdio.h>
#include <unistd.h>

interior vacuum
_sectio_decipulae (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NON_RUIT ((vacuum)getppid());
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "decipula in prole", _sectio_decipulae, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fixa_decipula", SECTIONES);
}
