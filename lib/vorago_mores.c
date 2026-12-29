/* vorago_mores.c - vide vorago_mores.h */

#include "vorago_mores.h"

VoragoMores
vorago_mores_ordinarii (vacuum)
{
    VoragoMores m;

    m.radius_initialis       = 0.5f;
    m.incrementum            = 0.5f;
    m.radii_celeritas        = 3.0f;
    m.celeritas              = 4.0f;
    m.celeritas_radii        = 0.8f;
    m.acceleratio            = 28.0f;
    m.gravitas               = 16.0f;
    m.volutatio              = 0.02f;
    m.oculi_inclinatio       = 54.0f;
    m.oculi_campus           = 38.0f;
    m.oculi_distantia        = 9.0f;
    m.oculi_distantia_radii  = 5.5f;
    m.oculi_celeritas        = 5.0f;
    m.oculi_recessus         = 1.2f;
    redde m;
}
