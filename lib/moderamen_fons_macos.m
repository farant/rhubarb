/* moderamen_fons_macos.m - fons moderaminum per GameController (vide
 * include/moderamen_fons.h)
 *
 * Via a proba electa (project-specs/moderamen-spec.md, sectio IV):
 * GCController, forma "extended". Platforma conexionem et
 * seiunctionem per nuntios dat, mutationem per valueChangedHandler;
 * utrumque in filo principali cum ansa cursus vertitur (in colligere,
 * et ubi fenestra eventus suos legit). Quodque statim in captum
 * vertitur et ducitur: agmen proprium nullum, nihil quod impleri
 * possit.
 *
 * MANUBRIUM: locus in tabula fontis (FONS_LOCI). Moderamen ultra
 * tabulam non auditur.
 *
 * LECTIO TOTA ad omnem mutationem ex statu praesenti legitur
 * (elementum mutatum non spectatur); eadem ac ultima missa non
 * mittitur. Valores per moderamen_fons_forma.h: bulla trahentis ex
 * limine nostro, non ex isPressed platformae (verum ad 0.005).
 *
 * Sine ARC (ut fenestra): moderatores et observatores retinentur et
 * in claudere dimittuntur.
 */

/* capita systematis ANTE latina.h: macra eius ('character', numeri
 * Romani) capita Apple alioquin corrumpunt */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#import <Foundation/Foundation.h>
#import <GameController/GameController.h>
#include <string.h>

#include "moderamen_fons.h"
#include "moderamen_fons_forma.h"
#include "fenestra_tempus.h"

#define FONS_LOCI      VIII
#define FONS_VERSURAE  LXIV   /* versurae ansae per colligere */

nomen structura {
       GCController* moderator;  /* retentus; nil = locus vacuus */
    ModeramenLectio  ultima;     /* ultima lectio missa */
} FonsLocus;

structura ModeramenFons {
               Moderamen* moderamen;
    ModeramenAuscultator  auscultator;
                  vacuum* contextus;
               FonsLocus  loci[FONS_LOCI];
                      id  observator_conexionis;
                      id  observator_seiunctionis;
                     b32  enumerata;  /* iam conexa semel lecta */
};

/* fons UNUS per processum (sicut fenestra) */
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

/* locus moderatoris in tabula, aut -1 */
interior s32
_locus (
    ModeramenFons* fons,
     GCController* moderator)
{
    s32 k;

    per (k = ZEPHYRUM; k < (s32)FONS_LOCI; k++)
    {
        si (fons->loci[k].moderator == moderator)
        {
            redde k;
        }
    }
    redde -1;
}

interior i32
_bulla (
    GCControllerButtonInput* elementum,
             ModeramenBulla  bulla)
{
    si (elementum != nil && elementum.isPressed)
    {
        redde (i32)I << bulla;
    }
    redde ZEPHYRUM;
}

/* lectio tota ex statu praesenti formae */
interior vacuum
_legere (
    GCExtendedGamepad* forma,
      ModeramenLectio* lectio)
{
    i32 bullae = ZEPHYRUM;

    /* totum, ut memcmp lectionum etiam impletionem conferat */
    memset(lectio, ZEPHYRUM, magnitudo(*lectio));
    bullae |= _bulla(forma.buttonA, MODERAMEN_BULLA_INFERA);
    bullae |= _bulla(forma.buttonB, MODERAMEN_BULLA_DEXTRA);
    bullae |= _bulla(forma.buttonX, MODERAMEN_BULLA_SINISTRA);
    bullae |= _bulla(forma.buttonY, MODERAMEN_BULLA_SUPERA);
    bullae |= _bulla(forma.leftShoulder,
        MODERAMEN_BULLA_UMERUS_SINISTER);
    bullae |= _bulla(forma.rightShoulder,
        MODERAMEN_BULLA_UMERUS_DEXTER);
    bullae |= _bulla(forma.buttonOptions, MODERAMEN_BULLA_SELECTIO);
    bullae |= _bulla(forma.buttonMenu, MODERAMEN_BULLA_INITIUM);
    bullae |= _bulla(forma.leftThumbstickButton,
        MODERAMEN_BULLA_BACULUS_SINISTER);
    bullae |= _bulla(forma.rightThumbstickButton,
        MODERAMEN_BULLA_BACULUS_DEXTER);
    bullae |= _bulla(forma.dpad.up, MODERAMEN_BULLA_CRUX_SURSUM);
    bullae |= _bulla(forma.dpad.down, MODERAMEN_BULLA_CRUX_DEORSUM);
    bullae |= _bulla(forma.dpad.left, MODERAMEN_BULLA_CRUX_SINISTRA);
    bullae |= _bulla(forma.dpad.right, MODERAMEN_BULLA_CRUX_DEXTRA);
    /* solum si systema dat (Xbox in macOS: numquam) */
    bullae |= _bulla(forma.buttonHome, MODERAMEN_BULLA_DOMUS);

    lectio->sinister_x
        = moderamen_forma_axis(forma.leftThumbstick.xAxis.value);
    lectio->sinister_y
        = moderamen_forma_axis(forma.leftThumbstick.yAxis.value);
    lectio->dexter_x
        = moderamen_forma_axis(forma.rightThumbstick.xAxis.value);
    lectio->dexter_y
        = moderamen_forma_axis(forma.rightThumbstick.yAxis.value);
    lectio->trahens_sinister
        = moderamen_forma_trahens(forma.leftTrigger.value);
    lectio->trahens_dexter
        = moderamen_forma_trahens(forma.rightTrigger.value);
    lectio->bullae = moderamen_forma_bullae(bullae,
        lectio->trahens_sinister, lectio->trahens_dexter);
}

/* platforma mutationem nuntiavit */
interior vacuum
_mutare (
        ModeramenFons* fons,
    GCExtendedGamepad* forma)
{
    ModeramenCaptum captum;
                s32 k;

    k = _locus(fons, forma.controller);
    si (k < ZEPHYRUM)
    {
        redde;
    }
    memset(&captum, ZEPHYRUM, magnitudo(captum));
    captum.tempus_ms  = fenestra_tempus_ms();
    captum.manubrium  = (i32)k;
    captum.genus      = MODERAMEN_NOTITIA_MUTATA;
    _legere(forma, &captum.lectio);
    si (memcmp(&captum.lectio, &fons->loci[k].ultima,
            magnitudo(captum.lectio)) == ZEPHYRUM)
    {
        redde;
    }
    fons->loci[k].ultima = captum.lectio;
    _tradere(fons, &captum);
}

interior vacuum
_conectere (
    ModeramenFons* fons,
     GCController* moderator)
{
    GCExtendedGamepad* forma;
      ModeramenCaptum  captum;
                  s32  k;

    si (moderator == nil || _locus(fons, moderator) >= ZEPHYRUM)
    {
        redde;
    }
    forma = moderator.extendedGamepad;
    si (forma == nil)
    {
        redde;
    }
    k = _locus(fons, nil);
    si (k < ZEPHYRUM)
    {
        redde;
    }
    memset(&captum, ZEPHYRUM, magnitudo(captum));
    captum.tempus_ms  = fenestra_tempus_ms();
    captum.manubrium  = (i32)k;
    captum.genus      = MODERAMEN_NOTITIA_CONEXA;
    _legere(forma, &captum.lectio);
    captum.identitas.familia = moderamen_forma_familia(
        moderator.productCategory.UTF8String);
    /* titulus ex productCategory, NON ex vendorName: vendorName inter
     * conexiones eiusdem moderaminis mutatur (modo titulus generalis,
     * modo titulus Bluetooth ab usore datus), et sedes vacata titulum
     * confert - moderamen rediens sedem suam amitteret (probatum
     * 2026-12-08) */
    captum.identitas.tituli_longitudo = moderamen_forma_titulus(
        moderator.productCategory.UTF8String, captum.identitas.titulus);

    fons->loci[k].moderator  = [moderator retain];
    fons->loci[k].ultima     = captum.lectio;
    forma.valueChangedHandler
        = ^(GCExtendedGamepad* mutata, GCControllerElement* elementum) {
            (vacuum)elementum;
            _mutare(fons, mutata);
        };
    _tradere(fons, &captum);
}

interior vacuum
_seiungere (
    ModeramenFons* fons,
     GCController* moderator)
{
    ModeramenCaptum captum;
                s32 k;

    si (moderator == nil)
    {
        redde;
    }
    k = _locus(fons, moderator);
    si (k < ZEPHYRUM)
    {
        redde;
    }
    moderator.extendedGamepad.valueChangedHandler = nil;
    fons->loci[k].moderator = nil;
    [moderator release];

    memset(&captum, ZEPHYRUM, magnitudo(captum));
    captum.tempus_ms  = fenestra_tempus_ms();
    captum.manubrium  = (i32)k;
    captum.genus      = MODERAMEN_NOTITIA_SEIUNCTA;
    _tradere(fons, &captum);
}

ModeramenFons*
moderamen_fons_aperire (
    Moderamen* moderamen,
      Piscina* piscina,
          b32  in_fundo)
{
    ModeramenFons* fons;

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
    fons->moderamen = moderamen;

    @autoreleasepool {
        NSNotificationCenter* centrum;

        GCController.shouldMonitorBackgroundEvents
            = in_fundo ? YES : NO;
        centrum = [NSNotificationCenter defaultCenter];
        fons->observator_conexionis = [[centrum
            addObserverForName:GCControllerDidConnectNotification
                        object:nil
                         queue:nil
                    usingBlock:^(NSNotification* nuntius) {
                        _conectere(fons, (GCController*)nuntius.object);
                    }] retain];
        fons->observator_seiunctionis = [[centrum
            addObserverForName:GCControllerDidDisconnectNotification
                        object:nil
                         queue:nil
                    usingBlock:^(NSNotification* nuntius) {
                        _seiungere(fons, (GCController*)nuntius.object);
                    }] retain];
    }
    fons_apertus = fons;
    redde fons;
}

vacuum
moderamen_fons_colligere (
    ModeramenFons* fons)
{
    si (fons == NIHIL || fons != fons_apertus)
    {
        redde;
    }
    @autoreleasepool {
        s32 k;

        si (!fons->enumerata)
        {
            NSArray* conexa = [GCController controllers];
            NSUInteger j;

            fons->enumerata = VERUM;
            per (j = ZEPHYRUM; j < conexa.count; j++)
            {
                _conectere(fons,
                    (GCController*)[conexa objectAtIndex:j]);
            }
        }
        /* ansam vertere donec nihil paratum est; numquam exspectat */
        per (k = ZEPHYRUM; k < (s32)FONS_VERSURAE; k++)
        {
            si (CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.0, YES)
                != kCFRunLoopRunHandledSource)
            {
                frange;
            }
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
    si (fons == NIHIL || fons != fons_apertus)
    {
        redde;
    }
    @autoreleasepool {
        NSNotificationCenter* centrum;
                         s32  k;

        centrum = [NSNotificationCenter defaultCenter];
        [centrum removeObserver:fons->observator_conexionis];
        [centrum removeObserver:fons->observator_seiunctionis];
        [fons->observator_conexionis release];
        [fons->observator_seiunctionis release];
        fons->observator_conexionis    = nil;
        fons->observator_seiunctionis  = nil;
        per (k = ZEPHYRUM; k < (s32)FONS_LOCI; k++)
        {
            si (fons->loci[k].moderator != nil)
            {
                _seiungere(fons, fons->loci[k].moderator);
            }
        }
    }
    fons_apertus = NIHIL;
}
