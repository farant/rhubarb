/*
 * machina_posix.c - Identitas machinae (POSIX + Darwin): fons
 * platformae et nota. Nucleus purus et identitas persistens in
 * machina.c sunt.
 *
 * Fons identitatis per platformam differt, sed AMBO fontes iam sunt
 * id quod volumus - identificator machinae stabilis. Nos eos
 * sigillamus solum ut opaci et unius longitudinis fiant.
 */

#include "postulata_posix.h"

#include "machina.h"
#include "chorda_aedificator.h"
#include "lectiones.h"
#include "filum.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>

/* iOS (machina et simulator): clang praedefinit
 * __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__; gethostuuid ibi deest
 * (testa-ios R1) - ramus plagulae ut Android */
#if defined(__APPLE__) \
    && !defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
#include <uuid/uuid.h>
#endif


/* ============================================================
 * Fons platformae
 * ============================================================ */

chorda
machina_identitas (
    Piscina* piscina)
{
    chorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;

    si (piscina == NIHIL)
    {
        redde vacua;
    }

#if defined(__APPLE__) \
    && !defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
    {
        uuid_t          id;
        structura timespec mora;
        chorda          fons;

        mora.tv_sec  = 0;
        mora.tv_nsec = 0;

        si (gethostuuid(id, &mora) == 0)
        {
            fons.datum   = (i8*)id;
            fons.mensura = (i32)XVI;   /* uuid_t = XVI octeti */
            redde machina_identitas_ex_fonte(fons, piscina);
        }
    }
#elif defined(__ANDROID__) \
    || defined(__ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__)
    {
        /* Android: nec gethostuuid nec /etc/machine-id. Identitas
         * persistens sub $HOME/.rhubarb/machina - cursor tabulae HOME
         * radicem suam ponit, applicatio directorium suum privatum
         * (identitas = haec institutio; android-gradus T4). iOS
         * (testa-ios R2): HOME = receptaculum applicationis, cuius
         * Library/ scribi potest et servatur:
         * $HOME/Library/.rhubarb */
        constans character* domus;
                 character  directorium[DXII];
                 character  via[DXII];

        domus = getenv("HOME");
        si (domus != NIHIL && domus[0] != '\0' && strlen(domus) < CDXL)
        {
#ifdef __ANDROID__
            sprintf(directorium, "%s/.rhubarb", domus);
#else
            sprintf(directorium, "%s/Library/.rhubarb", domus);
#endif
            sprintf(via, "%s/machina", directorium);
            si (filum_directorium_creare_cum_parentibus(directorium))
            {
                redde machina_identitas_ex_plagula(via, piscina);
            }
        }
    }
#else
    {
        FILE*     plagula;
        character tabula[LXIV];
        size_t    lecta;
        chorda    fons;

        plagula = lectiones_fopen("/etc/machine-id", "rb");
        si (plagula != NIHIL)
        {
            lecta = fread(tabula, (size_t)I, magnitudo(tabula),
                plagula);
            fclose(plagula);

            si (lecta > 0)
            {
                fons.datum    = (i8*)tabula;
                fons.mensura  = (i32)lecta;
                redde machina_identitas_ex_fonte(fons, piscina);
            }
        }
    }
#endif

    /* RECUSAT. Constans hic mensuras omnium machinarum
     * confunderet - id est vitium quod haec bibliotheca vetat. */
    redde vacua;
}


/* ============================================================
 * Nota plena
 * ============================================================ */

MachinaNota
machina_nota (
    Piscina* piscina)
{
          MachinaNota nota;
    structura utsname  nomina;
               longus  numerus_nucleorum;
    ChordaAedificator* aedificator;

    nota.valida                = FALSUM;
    nota.identitas.datum       = NIHIL;
    nota.identitas.mensura     = ZEPHYRUM;
    nota.systema.datum         = NIHIL;
    nota.systema.mensura       = ZEPHYRUM;
    nota.architectura.datum    = NIHIL;
    nota.architectura.mensura  = ZEPHYRUM;
    nota.nuclei                = ZEPHYRUM;
    nota.causa.datum           = NIHIL;
    nota.causa.mensura         = ZEPHYRUM;

    si (piscina == NIHIL)
    {
        redde nota;
    }

    nota.identitas = machina_identitas(piscina);
    si (nota.identitas.mensura == ZEPHYRUM)
    {
        nota.causa = chorda_ex_literis(
            "Identitas machinae deprehendi non potest "
            "(gethostuuid et /etc/machine-id ambo defecerunt)",
            piscina);
        redde nota;
    }

    si (uname(&nomina) == 0)
    {
        aedificator = chorda_aedificator_creare(piscina, (i32)C);
        si (aedificator != NIHIL)
        {
            chorda_aedificator_appendere_literis(aedificator,
                nomina.sysname);
            chorda_aedificator_appendere_literis(aedificator, " ");
            chorda_aedificator_appendere_literis(aedificator,
                nomina.release);
            nota.systema = chorda_aedificator_finire(aedificator);
        }
        nota.architectura = chorda_ex_literis(nomina.machine, piscina);
    }

    numerus_nucleorum = sysconf(_SC_NPROCESSORS_ONLN);
    si (numerus_nucleorum > 0)
    {
        nota.nuclei = (i32)numerus_nucleorum;
    }

    nota.valida = VERUM;

    redde nota;
}
