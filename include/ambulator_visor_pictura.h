/* <aedilis corpus="lib/ambulator_visor_pictura.c"/> */
/* ambulator_visor_pictura.h - TELUM SUB CAELO visum: missilia, turres,
 * elementa, frusta eorum; signum in medio schirmi et copia sub eo
 *
 * Missilia et elementa eadem forma ac in hypogeo pinguntur
 * (harena_iactus_pictura.h, harena_elementa_pictura.h); frusta autem in
 * particulas ambulatoris (ambulator_pugna_pictura.h) eunt.
 *
 * SIGNUM: album dum solum petitur, rubrum in creatura, fuscum ultra
 * portatam. Iactu patescit; arcus dum tenditur claudit.
 */

#ifndef AMBULATOR_VISOR_PICTURA_H
#define AMBULATOR_VISOR_PICTURA_H

#include "latina.h"
#include "ambulator_pugna_pictura.h"
#include "ambulator_visor.h"
#include "mandatum.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_locatae.h"

nomen structura AmbulatorVisorPictura AmbulatorVisorPictura;

/* NIHIL si memoria deest */
AmbulatorVisorPictura*
ambulator_visor_pictura_creare (
    Piscina* piscina);

/* post gradum quemque: frusta ex eventibus eius */
vacuum
ambulator_visor_picturam_gradui (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
      AmbulatorPugnaPictura* frusta);

/* radius quo glans pingitur:  (0 .. 1, oculus super umerum) eum
 * cogit, ne prope oculum glans magna cum elementis quadrum impleat.
 * Pugna ipsa corpus verum habet */
f32
ambulator_visor_corpus (
    f32 corpus,
    f32 distantia,
    f32 via);

/* ante ambulator_visor_locare, si @locata persona lusoris est: manus
 * figurae domi factae arcum sequuntur */
vacuum
ambulator_visor_personam (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
             constans Pugna* pugna,
                        f32  pars,
               StatuaLocata* locata);

/* omnia in indicem. @oculus: locus eius; @pars 0 .. 1 inter gradus */
vacuum
ambulator_visor_locare (
      AmbulatorVisorPictura* p,
    constans AmbulatorVisor* v,
             constans Pugna* pugna,
              StatuaLocatae* index,
         StereometriaVector  oculus,
                        f32  pars);

/* signum circa medium areae (x, y, latitudo, altitudo), copia sub eo,
 * telum in angulo dextro imo */
vacuum
ambulator_visor_signum_pingere (
    constans AmbulatorVisor* v,
                    Mandata* md,
                        s32  x,
                        s32  y,
                        s32  latitudo,
                        s32  altitudo);

#endif /* AMBULATOR_VISOR_PICTURA_H */
