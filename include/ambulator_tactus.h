/* ambulator_tactus.h - ambulator SUB DIGITIS, et acta mensurae eius
 *
 * PERICULUM primum in telephono (2026-12-31): baculus sinister
 * ambulat, "Look" oculum vertit, "Jump" salit, "Run" currit; cetera
 * (natatio in undis, aliger, scansio, charta) bullas nondum habent.
 * Digiti ut moderamen verum loquuntur (moderamen_tactile.h).
 *
 * MENSURA: linea quaque X secundarum in AMBULATOR_MENSURAE_VIA, quia
 * in telephono nemo terminale videt.
 *
 * USUS:
 *   ambulator_tactum_initiare(&t, pictrix);
 *   eventu quoque:  si (ambulator_tactus_eventum(&t, &e, l, a)) perge;
 *   per gradum:     dum (ambulator_tactum_haurire(&t, nunc, &n)) ...
 *   per quadrum:    ambulator_tactum_pingere(&t, l, a, piscina);
 *                   ambulator_mensuram_addere(&m, ...);
 */

#ifndef AMBULATOR_TACTUS_H
#define AMBULATOR_TACTUS_H

/* <aedilis corpus="lib/ambulator_tactus.c"/> */

#include "latina.h"
#include "eventus.h"
#include "moderamen.h"
#include "moderamen_tactile.h"
#include "moderamen_tactile_pictura.h"
#include "pictrix.h"
#include "piscina.h"

#define AMBULATOR_MENSURAE_VIA      "build/ambulator/mensura.txt"
#define AMBULATOR_MENSURAE_SPATIUM  10000     /* ms per lineam */

nomen structura {
           ModeramenTactile tactile;
    ModeramenTactilePictura pictura;
                        b32 activus;          /* digitus hic fuit */
                        b32 tuber_petitum;    /* "Simple" tacta;
                                               * vocans legit et delet */
                        b32 tuber_tentum;
} AmbulatorTactus;

vacuum
ambulator_tactum_initiare (
    AmbulatorTactus* t,
            Pictrix* pictrix);

vacuum
ambulator_tactum_solvere (
    AmbulatorTactus* t);

/* VERUM si eventus digiti est: vocans eum ultra non tradit */
b32
ambulator_tactus_eventum (
     AmbulatorTactus* t,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo);

b32
ambulator_tactum_haurire (
      AmbulatorTactus* t,
                  s64  tempus,
    ModeramenNotitia*  notitia);

vacuum
ambulator_tactum_pingere (
    AmbulatorTactus* t,
                i32  latitudo,
                i32  altitudo,
            Piscina* officina);

nomen structura {
    b32 activa;
    s64 initium;      /* ms: cursus coeptus */
    s64 ante;         /* quadrum prius */
    s64 spatium;      /* summa quadrorum lineae huius */
    s64 pessimum;
    i32 quadra;
    i32 tarda;        /* supra XXV ms */
    f64 machinae_ms;
    i32 machinae;
} AmbulatorMensura;

/* caput scribit; @initium: quando programma coepit */
vacuum
ambulator_mensuram_initiare (
    AmbulatorMensura* m,
                 s64  initium,
                 s64  nunc);

/* quadrum unum praesentatum. @machinae_ms: tempus machinae graphicae,
 * aut negativum si ignotum */
vacuum
ambulator_mensuram_addere (
    AmbulatorMensura* m,
                 s64  nunc,
                 f64  machinae_ms,
                 b32  tuber,
                 f32  x,
                 f32  z);

#endif /* AMBULATOR_TACTUS_H */
