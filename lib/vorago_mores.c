/* vorago_mores.c - vide vorago_mores.h */

#include "vorago_mores.h"

VoragoMores
vorago_mores_ordinarii (vacuum)
{
    VoragoMores m;

    m.fauces                 = fauces_mores_ordinarii();
    m.gravitas               = 16.0f;
    m.volutatio              = 0.02f;
    m.iactus                 = 0.0f;
    m.iactus_maximus         = 9.0f;
    m.oculi_inclinatio       = 54.0f;
    m.oculi_campus           = 38.0f;
    m.oculi_distantia        = 9.0f;
    m.oculi_distantia_radii  = 5.5f;
    m.oculi_celeritas        = 5.0f;
    m.oculi_recessus         = 1.2f;
    m.sagittae_reliquae      = V;
    redde m;
}
