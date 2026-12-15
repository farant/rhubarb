/* moderamen_fons_windows.c - fons moderaminum super XInput (vide
 * include/moderamen_fons.h; sorores: moderamen_fons_macos.m,
 * moderamen_fons_posix.c)
 *
 * XInput interrogatur: colligere de quoque loco (0 .. III) quaerit,
 * et moderamen_xinput_differre (pars pura, in omni suggestu
 * probata) dicit quid ducendum sit. Haec plagula testa tenuis est.
 *
 *   locus occupatus   quoque colligere interrogatur
 *   locus vacuus      semel per INTERVALLUM_VACUI ms: XInputGetState
 *                     de loco vacuo tardum est (systema moderamina
 *                     denuo enumerat); moderamen modo accensum ergo
 *                     usque ad secundam unam latet
 *   in_fundo          neglegitur: XInput semper legit, etiam cum
 *                     alia applicatio ante est
 *   bulla media       XInput vocatione nota non dat
 *
 * Tempus: fenestra_tempus_ms in momento interrogationis.
 *
 * Corpus sub _WIN32: percursus Linux et Mac eam sine capitibus
 * Windows compilant.
 */

#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#endif
/* inclusiones domus EXTRA bracchium _WIN32: aedilis clausuram per
 * expansionem sine _WIN32 legit */
#include "moderamen_fons.h"
#include "moderamen_fons_xinput.h"
#include "fenestra_tempus.h"

#ifdef _WIN32
#include <string.h>

#include <xinput.h>

#pragma comment(lib, "xinput")

#define INTERVALLUM_VACUI  M

structura ModeramenFons {
                 Moderamen* moderamen;
      ModeramenAuscultator  auscultator;
                    vacuum* contextus;
    ModeramenXinputMemoria  memoria;
    /* ante hoc tempus locus vacuus non interrogatur */
                       s64  proxima[MODERAMEN_XINPUT_LOCI];
};

hic_manens ModeramenFons* fons_apertus = NIHIL;

interior vacuum
_tradere (
              ModeramenFons* fons,
    constans ModeramenCaptum* captum)
{
    si (fons->auscultator != NIHIL)
    {
        fons->auscultator(captum, fons->contextus);
    }
    (vacuum)moderamen_accipere(fons->moderamen, captum);
}

ModeramenFons*
moderamen_fons_aperire (
    Moderamen* moderamen,
      Piscina* piscina,
          b32  in_fundo)
{
    ModeramenFons* fons;

    (vacuum)in_fundo;
    si (moderamen == NIHIL || piscina == NIHIL || fons_apertus != NIHIL)
    {
        redde NIHIL;
    }
    fons = (ModeramenFons*)piscina_allocare(piscina,
        magnitudo(ModeramenFons));
    si (fons == NIHIL)
    {
        redde NIHIL;
    }
    memset(fons, ZEPHYRUM, magnitudo(*fons));
    fons->moderamen  = moderamen;
    fons_apertus     = fons;
    redde fons;
}

vacuum
moderamen_fons_colligere (
    ModeramenFons* fons)
{
    i32 locus;

    si (fons == NIHIL || fons != fons_apertus)
    {
        redde;
    }
    per (locus = ZEPHYRUM; locus < MODERAMEN_XINPUT_LOCI; locus++)
    {
        ModeramenXinputStatus status;
              ModeramenCaptum captum;
                 XINPUT_STATE crudus;
                          s64 nunc = fenestra_tempus_ms();
                          b32 conexum;

        si (!fons->memoria.conexum[locus]
            && nunc < fons->proxima[locus])
        {
            perge;
        }
        memset(&crudus, ZEPHYRUM, magnitudo(crudus));
        conexum = XInputGetState((DWORD)locus, &crudus)
            == ERROR_SUCCESS;
        si (!conexum)
        {
            fons->proxima[locus] = nunc + INTERVALLUM_VACUI;
        }
        status.bullae            = (i32)crudus.Gamepad.wButtons;
        status.trahens_sinister  = (i8)crudus.Gamepad.bLeftTrigger;
        status.trahens_dexter    = (i8)crudus.Gamepad.bRightTrigger;
        status.sinister_x        = (s16)crudus.Gamepad.sThumbLX;
        status.sinister_y        = (s16)crudus.Gamepad.sThumbLY;
        status.dexter_x          = (s16)crudus.Gamepad.sThumbRX;
        status.dexter_y          = (s16)crudus.Gamepad.sThumbRY;
        si (moderamen_xinput_differre(&fons->memoria, locus, conexum,
            &status, nunc, &captum))
        {
            _tradere(fons, &captum);
        }
    }
}

vacuum
moderamen_fons_auscultare (
           ModeramenFons* fons,
    ModeramenAuscultator  auscultator,
                  vacuum* contextus)
{
    si (fons == NIHIL)
    {
        redde;
    }
    fons->auscultator  = auscultator;
    fons->contextus    = contextus;
}

vacuum
moderamen_fons_claudere (
    ModeramenFons* fons)
{
    i32 locus;

    si (fons == NIHIL || fons != fons_apertus)
    {
        redde;
    }
    per (locus = ZEPHYRUM; locus < MODERAMEN_XINPUT_LOCI; locus++)
    {
        ModeramenCaptum captum;

        si (moderamen_xinput_differre(&fons->memoria, locus, FALSUM,
            NIHIL, fenestra_tempus_ms(), &captum))
        {
            _tradere(fons, &captum);
        }
    }
    fons_apertus = NIHIL;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer moderamen_fons_windows_vacuum;

#endif /* _WIN32 */
