/* moderamen_frons.c - vide moderamen_frons.h */

#include "moderamen_frons.h"
#include <string.h>

b32
moderamen_frons_haurire (
      ModeramenFrons* frons,
     ModeramenAnulus* anulus,
                 b32  in_fronte,
    ModeramenNotitia* exitus)
{
    i32 k;

    in_fronte = in_fronte ? VERUM : FALSUM;
    si (in_fronte != frons->in_fronte)
    {
        frons->in_fronte   = in_fronte;
        frons->nuntiandae  = ((i32)I << MODERAMEN_SEDES_MAXIMAE) - I;
    }
    /* prius quae in anulo sunt: status eius ea iam sequitur */
    dum (moderamen_anulus_haurire(anulus, exitus))
    {
        si (   in_fronte && !(frons->nuntiandae
            & ((i32)I << exitus->sedes)))
        {
            i32* tentae = &frons->tentae[exitus->sedes];

            *tentae                &= exitus->lectio.bullae;
            exitus->lectio.bullae  &= ~*tentae;
            redde VERUM;
        }
        si (exitus->genus != MODERAMEN_NOTITIA_MUTATA)
        {
            memset(&exitus->lectio, ZEPHYRUM,
                magnitudo(exitus->lectio));
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        constans ModeramenLectio* lectio = moderamen_anulus_lectio(
            anulus, k);

        si (!(frons->nuntiandae & ((i32)I << k)))
        {
            perge;
        }
        frons->nuntiandae &= ~((i32)I << k);
        si (!lectio)
        {
            frons->tentae[k] = ZEPHYRUM;
            perge;
        }
        memset(exitus, ZEPHYRUM, magnitudo(*exitus));
        exitus->genus = MODERAMEN_NOTITIA_MUTATA;
        exitus->sedes = k;
        si (in_fronte)
        {
            exitus->lectio         = *lectio;
            frons->tentae[k]       = lectio->bullae;
            exitus->lectio.bullae  = ZEPHYRUM;
        }
        redde VERUM;
    }
    redde FALSUM;
}
