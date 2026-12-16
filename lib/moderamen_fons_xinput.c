/* moderamen_fons_xinput.c - pars pura fontis Windows (vide
 * include/moderamen_fons_xinput.h)
 */
#include "latina.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_fons_forma.h"
#include "moderamen_fons_xinput.h"
#include <string.h>

#define BULLAE_TABULAE  XV

nomen structura {
    i32 xinput;  /* bit in wButtons */
    i32 nostra;  /* index bullae nostrae */
} Par;

hic_manens constans Par TABULA[BULLAE_TABULAE] = {
    { 0x0001, MODERAMEN_BULLA_CRUX_SURSUM },
    { 0x0002, MODERAMEN_BULLA_CRUX_DEORSUM },
    { 0x0004, MODERAMEN_BULLA_CRUX_SINISTRA },
    { 0x0008, MODERAMEN_BULLA_CRUX_DEXTRA },
    { 0x0010, MODERAMEN_BULLA_INITIUM },
    { 0x0020, MODERAMEN_BULLA_SELECTIO },
    { 0x0040, MODERAMEN_BULLA_BACULUS_SINISTER },
    { 0x0080, MODERAMEN_BULLA_BACULUS_DEXTER },
    { 0x0100, MODERAMEN_BULLA_UMERUS_SINISTER },
    { 0x0200, MODERAMEN_BULLA_UMERUS_DEXTER },
    { 0x0400, MODERAMEN_BULLA_DOMUS },
    { 0x1000, MODERAMEN_BULLA_INFERA },
    { 0x2000, MODERAMEN_BULLA_DEXTRA },
    { 0x4000, MODERAMEN_BULLA_SINISTRA },
    { 0x8000, MODERAMEN_BULLA_SUPERA }
};

hic_manens constans character TITULUS[] = "XInput";

/* -32768 (quod XInput dat) extra ambitum nostrum est */
interior s16
_axis (
    s16 valor)
{
    si ((s32)valor < -MODERAMEN_AXIS_MAXIMUS)
    {
        redde (s16)-MODERAMEN_AXIS_MAXIMUS;
    }
    redde valor;
}

interior b32
_eadem (
    constans ModeramenLectio* a,
    constans ModeramenLectio* b)
{
    redde a->bullae == b->bullae && a->sinister_x == b->sinister_x
        && a->sinister_y == b->sinister_y
        && a->dexter_x == b->dexter_x && a->dexter_y == b->dexter_y
        && a->trahens_sinister == b->trahens_sinister
        && a->trahens_dexter == b->trahens_dexter;
}

ModeramenLectio
moderamen_xinput_lectio (
    constans ModeramenXinputStatus* status)
{
    ModeramenLectio lectio;
                i32 bullae = ZEPHYRUM;
                i32 k;

    memset(&lectio, ZEPHYRUM, magnitudo(lectio));
    si (status == NIHIL)
    {
        redde lectio;
    }
    per (k = ZEPHYRUM; k < BULLAE_TABULAE; k++)
    {
        si (status->bullae & TABULA[k].xinput)
        {
            bullae |= (i32)I << TABULA[k].nostra;
        }
    }
    lectio.bullae            = moderamen_forma_bullae(bullae,
        status->trahens_sinister, status->trahens_dexter);
    lectio.sinister_x        = _axis(status->sinister_x);
    lectio.sinister_y        = _axis(status->sinister_y);
    lectio.dexter_x          = _axis(status->dexter_x);
    lectio.dexter_y          = _axis(status->dexter_y);
    lectio.trahens_sinister  = status->trahens_sinister;
    lectio.trahens_dexter    = status->trahens_dexter;
    redde lectio;
}

b32
moderamen_xinput_differre (
            ModeramenXinputMemoria* memoria,
                               i32  locus,
                               b32  conexum,
    constans ModeramenXinputStatus* status,
                               s64  tempus_ms,
                   ModeramenCaptum* captum)
{
    ModeramenLectio lectio;

    si (   memoria == NIHIL || captum == NIHIL
        || locus   >= MODERAMEN_XINPUT_LOCI
        || (conexum && status == NIHIL))
    {
        redde FALSUM;
    }
    si (!conexum && !memoria->conexum[locus])
    {
        redde FALSUM;
    }
    memset(captum, ZEPHYRUM, magnitudo(*captum));
    captum->tempus_ms = tempus_ms;
    captum->manubrium = locus;
    si (!conexum)
    {
        captum->genus            = MODERAMEN_NOTITIA_SEIUNCTA;
        memoria->conexum[locus]  = FALSUM;
        redde VERUM;
    }
    lectio = moderamen_xinput_lectio(status);
    si (!memoria->conexum[locus])
    {
        captum->genus                       = MODERAMEN_NOTITIA_CONEXA;
        captum->identitas.familia           = MODERAMEN_FAMILIA_XBOX;
        captum->identitas.tituli_longitudo  = (i32)strlen(TITULUS);
        memcpy(captum->identitas.titulus, TITULUS, strlen(TITULUS));
    } alioquin si (_eadem(&lectio, &memoria->lectio[locus]))
    {
        redde FALSUM;
    } alioquin
    {
        captum->genus = MODERAMEN_NOTITIA_MUTATA;
    }
    captum->lectio           = lectio;
    memoria->conexum[locus]  = VERUM;
    memoria->lectio[locus]   = lectio;
    redde VERUM;
}
