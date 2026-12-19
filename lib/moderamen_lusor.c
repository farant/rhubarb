/* moderamen_lusor.c - vide moderamen_lusor.h */

#include "moderamen_lusor.h"
#include "moderamen_zona.h"
#include <string.h>

i32
moderamen_lusor_accipere (
               ModeramenLusor* lusor,
    constans ModeramenNotitia* notitia)
{
    ModeramenStatus* status;
    ModeramenLectio  lectio;
                i32  actiones;

    si (notitia->sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde ZEPHYRUM;
    }
    status = &lusor->status[notitia->sedes];
    si (notitia->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        lusor->conexa -= status->conexa ? I : ZEPHYRUM;
        memset(status, ZEPHYRUM, magnitudo(*status));
        redde ZEPHYRUM;
    }
    lectio = moderamen_zona_applicare(&notitia->lectio,
        MODERAMEN_ZONA_ORDINARIA);
    si (!status->conexa)
    {
        lusor->conexa++;
        status->conexa = VERUM;
        status->lectio = lectio;
        redde ZEPHYRUM;
    }
    actiones        = moderamen_actiones(&status->lectio, &lectio);
    status->lectio  = lectio;
    redde actiones;
}

ModeramenIntentum
moderamen_lusor_intentum (
    constans ModeramenLusor* lusor)
{
    ModeramenIntentum fructus = moderamen_intentum(NIHIL);
                  i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        ModeramenIntentum sedis
            = moderamen_intentum(&lusor->status[k].lectio);

        si (   moderamen_intentum_vis(sedis)
             > moderamen_intentum_vis(fructus))
        {
            fructus = sedis;
        }
    }
    redde fructus;
}

ModeramenIntentum
moderamen_lusor_intentum_dexter (
    constans ModeramenLusor* lusor)
{
    ModeramenIntentum fructus = moderamen_intentum_dexter(NIHIL);
                  i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        ModeramenIntentum sedis
            = moderamen_intentum_dexter(&lusor->status[k].lectio);

        si (   moderamen_intentum_vis(sedis)
             > moderamen_intentum_vis(fructus))
        {
            fructus = sedis;
        }
    }
    redde fructus;
}

b32
moderamen_lusor_tenet (
    constans ModeramenLusor* lusor,
                        i32  bulla)
{
    i32 k;

    si (!lusor || bulla >= MODERAMEN_BULLAE_OMNES)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        si (   lusor->status[k].conexa
            && (lusor->status[k].lectio.bullae & ((i32)I << bulla)))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}
