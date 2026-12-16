/* moderamen_introitus.c - via captorum (moderamen_introitus.h) */
#include "latina.h"
#include "moderamen_introitus.h"
#include <string.h>

/* sedes occupata quam manubrium tenet */
interior b32
_sedes_manubrii (
    constans Moderamen* moderamen,
                   i32  manubrium,
                   i32* sedes)
{
    i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        si (   moderamen_sedilia_occupata(&moderamen->sedilia, k)
            && moderamen->manubria[k] == manubrium)
        {
            *sedes = k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
moderamen_initiare (
    Moderamen* moderamen)
{
    si (moderamen == NIHIL)
    {
        redde;
    }
    memset(moderamen, ZEPHYRUM, magnitudo(*moderamen));
}

b32
moderamen_accipere (
                   Moderamen* moderamen,
    constans ModeramenCaptum* captum)
{
    ModeramenNotitia notitia;
                 i32 sedes = ZEPHYRUM;
                 b32 ligatum;

    si (moderamen == NIHIL || captum == NIHIL)
    {
        redde FALSUM;
    }
    ligatum = _sedes_manubrii(moderamen, captum->manubrium, &sedes);
    si (captum->genus == MODERAMEN_NOTITIA_CONEXA)
    {
        s32 data;

        si (ligatum)
        {
            redde FALSUM;
        }
        data = moderamen_sedilia_assidere(&moderamen->sedilia,
            &captum->identitas);
        si (data < ZEPHYRUM)
        {
            redde FALSUM;
        }
        sedes                       = (i32)data;
        moderamen->manubria[sedes]  = captum->manubrium;
    } alioquin si (   captum->genus != MODERAMEN_NOTITIA_MUTATA
                   && captum->genus != MODERAMEN_NOTITIA_SEIUNCTA)
    {
        redde FALSUM;
    } alioquin si (!ligatum)
    {
        redde FALSUM;
    }
    notitia.tempus_ms  = captum->tempus_ms;
    notitia.sedes      = sedes;
    notitia.genus      = captum->genus;
    notitia.lectio     = captum->lectio;
    (vacuum)moderamen_anulus_addere(&moderamen->anulus, &notitia);
    si (captum->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        (vacuum)moderamen_sedilia_surgere(&moderamen->sedilia, sedes);
    }
    redde VERUM;
}
