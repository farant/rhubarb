/* vorago_oculus.c - vide vorago_oculus.h */

#include "vorago_oculus.h"
#include <math.h>
#include <string.h>

#define PI  3.14159265f
/* casus oculi: radii foraminis, gradus, pars temporis */
#define SUPER_ORE      2.5f
#define SUB_ORE        6.5f
#define DEORSUM        89.0f
#define VERTENDI_PARS  0.55f
/* acervus spectatur */
#define INCLINATIO_PRIMA  88.0f
#define INCLINATIO        38.0f
#define CAMPUS_ACERVI     38.0f
#define DISTANTIA         4.2f    /* per radium */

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

interior f32
_lenis (
    f32 x)
{
    redde x * x * (3.0f - 2.0f * x);
}

StatuaOculus
vorago_oculus_cadens (
    constans StatuaOculus* oculus,
                      f32  x,
                      f32  z,
                      f32  radius,
                      f32  lapsus)
{
          StatuaOculus o      = *oculus;
    StereometriaVector super  = stereometria_vector(x,
        SUPER_ORE * radius, z);
                   f32 pars   = lapsus < VERTENDI_PARS
                       ? _lenis(lapsus / VERTENDI_PARS) : 1.0f;

    o.locus       = stereometria_miscere(oculus->locus, super, pars);
    o.inclinatio  = oculus->inclinatio
        + (DEORSUM - oculus->inclinatio) * pars;
    si (lapsus > VERTENDI_PARS)
    {
        pars       = (lapsus - VERTENDI_PARS) / (1.0f - VERTENDI_PARS);
        o.locus.y  -= pars * pars * (SUPER_ORE + SUB_ORE) * radius;
    }
    redde o;
}

StatuaOculus
vorago_oculus_cavernae (
    f32 radius,
    f32 tempus)
{
          StatuaOculus o;
    StereometriaVector meta;
    StereometriaVector summum;
                   f32 pars = tempus / (f32)VORAGO_OCULI_INTROITUS;

    pars = _lenis(pars < 1.0f ? pars : 1.0f);
    memset(&o, ZEPHYRUM, magnitudo(o));
    meta    = stereometria_vector(0.0f, radius * -0.15f, 0.0f);
    summum  = stereometria_vector(0.0f, radius * 5.0f, radius * 0.1f);
    o.inclinatio = INCLINATIO_PRIMA + (INCLINATIO - INCLINATIO_PRIMA)
        * pars;
    o.locus = stereometria_miscere(summum,
        stereometria_subtrahere(meta, stereometria_scalare(
        statua_oculi_axis(0.0f, INCLINATIO), radius * DISTANTIA)),
        pars);
    o.campus       = CAMPUS_ACERVI;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(-0.28f, 1.0f, 0.22f);
    redde o;
}
