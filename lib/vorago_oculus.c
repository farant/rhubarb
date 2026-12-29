/* vorago_oculus.c - vide vorago_oculus.h */

#include "vorago_oculus.h"
#include <math.h>
#include <string.h>

#define PI  3.14159265f

StatuaOculus
vorago_oculus (
    constans VoragoMores* mores,
                     f32  x,
                     f32  z,
                     f32  distantia)
{
    StatuaOculus oculus;
             f64 angulus = (f64)(mores->oculi_inclinatio * PI / 180.0f);

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(x,
        distantia * (f32)sin(angulus),
        z + distantia * (f32)cos(angulus));
    oculus.inclinatio   = mores->oculi_inclinatio;
    oculus.campus       = mores->oculi_campus;
    oculus.prope        = 0.1f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_vector(-0.55f, 1.0f, 0.35f);
    redde oculus;
}
