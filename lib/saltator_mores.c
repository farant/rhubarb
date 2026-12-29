/* saltator_mores.c - vide saltator_mores.h */

#include "saltator_mores.h"

SaltatorMores
saltator_mores_ordinarii (vacuum)
{
    SaltatorMores m;

    m.celeritas                   = 8.0f;
    m.acceleratio                 = 60.0f;
    m.frictio                     = 80.0f;
    m.acceleratio_aeris           = 45.0f;
    m.frictio_aeris               = 25.0f;
    m.saltus_altitudo             = 3.2f;
    m.saltus_tempus               = 0.38f;
    m.saltus_incisio              = 0.45f;
    m.lapsus_gravitas             = 1.5f;
    m.lapsus_maximus              = 20.0f;
    m.summi_celeritas             = 1.5f;
    m.summi_gravitas              = 0.55f;
    m.mora_marginis               = 0.1f;
    m.mora_saltus                 = 0.12f;
    m.saltus_aeris                = ZEPHYRUM;
    m.venia_anguli                = 0.35f;
    m.venia_marginis              = 0.35f;
    m.venia_soli                  = 0.07f;
    m.venia_periculi              = 0.15f;
    m.venia_nummi                 = 0.25f;
    m.vectoris_impetus            = 0.8f;
    m.oculi_distantia             = 17.0f;
    m.oculi_campus                = 36.0f;
    m.oculi_altitudo              = 2.0f;
    m.oculi_zona                  = 1.0f;
    m.oculi_praevisio             = 3.0f;
    m.oculi_celeritas             = 5.0f;
    m.oculi_celeritas_verticalis  = 4.0f;
    m.oculi_limes_verticalis      = 3.5f;
    m.oculi_despectus             = 3.0f;
    redde m;
}
