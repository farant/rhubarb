/* moderamen_intentum.c - vide moderamen_intentum.h */

#include "moderamen_intentum.h"

#define DIAGONALIS  0.70710678f   /* 1 / radix II */

nomen structura {
    i32 bulla;
    i32 actio;
} ActioBullae;

interior constans ActioBullae ACTIONES[] = {
    { MODERAMEN_BULLA_INFERA, MODERAMEN_ACTIO_AGERE },
    { MODERAMEN_BULLA_DEXTRA, MODERAMEN_ACTIO_REDIRE },
    { MODERAMEN_BULLA_INITIUM, MODERAMEN_ACTIO_INDEX },
    { MODERAMEN_BULLA_UMERUS_SINISTER, MODERAMEN_ACTIO_PRIOR },
    { MODERAMEN_BULLA_UMERUS_DEXTER, MODERAMEN_ACTIO_PROXIMA },
    { MODERAMEN_BULLA_SUPERA, MODERAMEN_ACTIO_MODUS },
    { MODERAMEN_BULLA_SINISTRA, MODERAMEN_ACTIO_VISUS }
};

#define ACTIONUM_NUMERUS \
    ((i32)(magnitudo(ACTIONES) / magnitudo(ACTIONES[0])))

ModeramenIntentum
moderamen_intentum_ex_partibus (
    b32 dextra,
    b32 sinistra,
    b32 sursum,
    b32 deorsum)
{
    ModeramenIntentum fructus;

    fructus.dextrorsum  = (dextra ? 1.0f : 0.0f)
                        - (sinistra ? 1.0f : 0.0f);
    fructus.sursum      = (sursum ? 1.0f : 0.0f)
                        - (deorsum ? 1.0f : 0.0f);
    si (fructus.dextrorsum != 0.0f && fructus.sursum != 0.0f)
    {
        fructus.dextrorsum  *= DIAGONALIS;
        fructus.sursum      *= DIAGONALIS;
    }
    redde fructus;
}

ModeramenIntentum
moderamen_intentum (
    constans ModeramenLectio* lectio)
{
    ModeramenIntentum fructus;

    fructus = moderamen_intentum_ex_partibus(
        moderamen_lectio_bulla(lectio, MODERAMEN_BULLA_CRUX_DEXTRA),
        moderamen_lectio_bulla(lectio, MODERAMEN_BULLA_CRUX_SINISTRA),
        moderamen_lectio_bulla(lectio, MODERAMEN_BULLA_CRUX_SURSUM),
        moderamen_lectio_bulla(lectio, MODERAMEN_BULLA_CRUX_DEORSUM));
    si (   lectio         != NIHIL && fructus.dextrorsum == 0.0f
        && fructus.sursum == 0.0f)
    {
        fructus.dextrorsum  = (f32)lectio->sinister_x
                            / (f32)MODERAMEN_AXIS_MAXIMUS;
        fructus.sursum      = (f32)lectio->sinister_y
                            / (f32)MODERAMEN_AXIS_MAXIMUS;
    }
    redde fructus;
}

ModeramenIntentum
moderamen_intentum_dexter (
    constans ModeramenLectio* lectio)
{
    ModeramenIntentum fructus;

    fructus.dextrorsum  = 0.0f;
    fructus.sursum      = 0.0f;
    si (lectio != NIHIL)
    {
        fructus.dextrorsum  = (f32)lectio->dexter_x
                            / (f32)MODERAMEN_AXIS_MAXIMUS;
        fructus.sursum      = (f32)lectio->dexter_y
                            / (f32)MODERAMEN_AXIS_MAXIMUS;
    }
    redde fructus;
}

f32
moderamen_intentum_vis (
    ModeramenIntentum intentum)
{
    redde intentum.dextrorsum * intentum.dextrorsum
        + intentum.sursum * intentum.sursum;
}

i32
moderamen_actiones (
    constans ModeramenLectio* prior,
    constans ModeramenLectio* nova)
{
    i32 fructus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < ACTIONUM_NUMERUS; k++)
    {
        si (   moderamen_lectio_bulla(nova, ACTIONES[k].bulla)
            && !moderamen_lectio_bulla(prior, ACTIONES[k].bulla))
        {
            fructus |= ACTIONES[k].actio;
        }
    }
    redde fructus;
}
