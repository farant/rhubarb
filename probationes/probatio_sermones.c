/* probatio_sermones.c - sententia electa apta est, recens tacet */

#include "latina.h"
#include "credo.h"
#include "sermones.h"
#include <string.h>

#define NULLA  SERMONES_RES_NULLA

hic_manens constans Sermo TABULA[] = {
    { I, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, NULLA, { "a", NIHIL, NIHIL } },
    { II, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, NULLA, { "b", NIHIL, NIHIL } },
    { I, ZEPHYRUM, I, ZEPHYRUM, NULLA, { "c", NIHIL, NIHIL } },
    { I, ZEPHYRUM, ZEPHYRUM, IV, NULLA, { "d", NIHIL, NIHIL } },
    { I, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, VII, { "e", NIHIL, NIHIL } },
    { I, II, ZEPHYRUM, ZEPHYRUM, NULLA, { "f", "g", NIHIL } },
    { I, ZEPHYRUM, ZEPHYRUM, SERMONES_RARUM, NULLA,
        { "h", NIHIL, NIHIL } }
};

#define NUMERUS  VII

/* quoties quaeque ex M electa sit; memoria intacta manet */
interior vacuum
_numerare (
    constans SermonesMemoria* memoria,
    constans SermonesPetitum* petitum,
                         i32* electae)
{
    Sors sors;
     i32 k;

    memset(electae, ZEPHYRUM, NUMERUS * magnitudo(i32));
    sors_seminare(&sors, V, ZEPHYRUM);
    per (k = ZEPHYRUM; k < M; k++)
    {
        i32 index = sermones_eligere(TABULA, NUMERUS, memoria, petitum,
            &sors);

        si (index < NUMERUS)
        {
            electae[index]++;
        }
    }
}

interior vacuum
_sectio_aptae (
    CredoContextus* c)
{
    SermonesMemoria memoria;
    SermonesPetitum petitum;
                i32 electae[NUMERUS];

    (vacuum)c;
    memset(&memoria, ZEPHYRUM, magnitudo(memoria));
    memset(&petitum, ZEPHYRUM, magnitudo(petitum));
    petitum.quis  = I;
    petitum.res   = NULLA;
    _numerare(&memoria, &petitum, electae);
    CREDO_VERUM(electae[ZEPHYRUM] > CD);
    CREDO_AEQUALIS_I32(electae[I], ZEPHYRUM);
    CREDO_AEQUALIS_I32(electae[II], ZEPHYRUM);
    CREDO_AEQUALIS_I32(electae[III], ZEPHYRUM);
    CREDO_AEQUALIS_I32(electae[IV], ZEPHYRUM);
    CREDO_AEQUALIS_I32(electae[V], ZEPHYRUM);
    CREDO_VERUM(electae[VI] > ZEPHYRUM && electae[VI] < CC);
    petitum.adsunt  = VI;
    petitum.socii   = II;
    petitum.res     = VII;
    _numerare(&memoria, &petitum, electae);
    CREDO_VERUM(electae[III] > ZEPHYRUM);
    CREDO_VERUM(electae[V] > ZEPHYRUM);
    /* de re ipsa saepissime */
    CREDO_VERUM(electae[IV] > electae[III]);
    CREDO_VERUM(electae[III] > electae[ZEPHYRUM]);
    petitum.causa = IX;
    _numerare(&memoria, &petitum, electae);
    CREDO_AEQUALIS_I32(electae[ZEPHYRUM], ZEPHYRUM);
}

/* audita tacet donec satis aliae auditae sint */
interior vacuum
_sectio_recentes (
    CredoContextus* c)
{
    SermonesMemoria memoria;
    SermonesPetitum petitum;
               Sors sors;
                i32 k;

    (vacuum)c;
    memset(&memoria, ZEPHYRUM, magnitudo(memoria));
    memset(&petitum, ZEPHYRUM, magnitudo(petitum));
    petitum.quis  = II;
    petitum.res   = NULLA;
    sors_seminare(&sors, I, ZEPHYRUM);
    CREDO_AEQUALIS_I32(sermones_eligere(TABULA, NUMERUS, &memoria,
        &petitum, &sors), I);
    sermones_audire(&memoria, I);
    per (k = ZEPHYRUM; k < SERMONES_RECENTES; k++)
    {
        CREDO_AEQUALIS_I32(sermones_eligere(TABULA, NUMERUS, &memoria,
            &petitum, &sors), SERMONES_NULLUS);
        sermones_audire(&memoria, ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(sermones_eligere(TABULA, NUMERUS, &memoria,
        &petitum, &sors), I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aptae", _sectio_aptae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recentes", _sectio_recentes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sermones", SECTIONES);
}
