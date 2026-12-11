/* fortuita.c - Octeti fortuiti systematis (contractus in capite) */

#include "postulata_posix.h"
#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h; <bcrypt.h> fert */
#endif
#include "fortuita.h"
#include "lectiones.h"
#include <stdio.h>

#ifdef _WIN32
/* BCryptGenRandom in bcrypt.lib habitat: nexus hic petitur, ne
 * quodque scriptum aedificationis bibliothecam nominare debeat */
#pragma comment(lib, "bcrypt")
#endif

b32
fortuita_systematis (
     i8* effusio,
    i32  mensura)
{
    si (effusio == NIHIL || mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }

#ifdef _WIN32
    /* algorithmus NIHIL + vexillum: generator systematis praelatus,
     * sine ansa aperienda */
    redde BCryptGenRandom(NULL, (PUCHAR)effusio, (ULONG)mensura,
        BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
#else
    {
        FILE* fons;

        fons = lectiones_fopen("/dev/urandom", "rb");
        si (fons == NIHIL)
        {
            redde FALSUM;
        }
        /* lectio brevis = defectus: octeti residui indefiniti essent */
        si (   fread(effusio, I, (size_t)mensura, fons)
            != (size_t)mensura)
        {
            fclose(fons);
            redde FALSUM;
        }
        fclose(fons);
        redde VERUM;
    }
#endif
}
