/* tormentum.c - Tormentum: persona se in metam procul iacit.
 * Vide include/tormentum.h. */

#include "tormentum.h"
#include <math.h>

#define GRADUS_IN_RADIO     57.29577951308232
#define DISTANTIA_NULLA     0.001f

b32
tormentum_iactum_computare (
                f32  origo_x,
                f32  origo_y,
                f32  origo_z,
                f32  meta_x,
                f32  meta_y,
                f32  meta_z,
                f32  celeritas,
                f32  gravitas,
    TormentumIactus* exitus)
{
    f64 dx   = (f64)meta_x - (f64)origo_x;
    f64 d_z  = (f64)meta_z - (f64)origo_z;
    f64 d    = sqrt(dx * dx + d_z * d_z);
    f64 h    = (f64)meta_y - (f64)origo_y;
    f64 v2   = (f64)celeritas * (f64)celeritas;
    f64 g    = (f64)gravitas;
    f64 discrimen;
    f64 angulus;

    si (   !exitus || !(celeritas > 0.0f) || !(gravitas > 0.0f)
        || d < (f64)DISTANTIA_NULLA)
    {
        redde FALSUM;
    }
    discrimen = v2 * v2 - g * (g * d * d + 2.0 * h * v2);
    si (discrimen < 0.0)
    {
        redde FALSUM;
    }
    /* radix maior: elevatio altior */
    angulus                   = atan2(v2 + sqrt(discrimen), g * d);
    exitus->origo_x           = origo_x;
    exitus->origo_y           = origo_y;
    exitus->origo_z           = origo_z;
    exitus->directio_x        = (f32)(dx / d);
    exitus->directio_z        = (f32)(d_z / d);
    exitus->distantia         = (f32)d;
    exitus->elevatio          = (f32)(angulus * GRADUS_IN_RADIO);
    exitus->celeritas_plana   = (f32)((f64)celeritas * cos(angulus));
    exitus->celeritas_sursum  = (f32)((f64)celeritas * sin(angulus));
    exitus->gravitas          = gravitas;
    exitus->tempus            = (f32)(d / ((f64)celeritas
        * cos(angulus)));
    exitus->summum            = origo_y + (f32)(v2 * sin(angulus)
        * sin(angulus) / (2.0 * g));
    redde VERUM;
}

vacuum
tormentum_iactus_locus (
    constans TormentumIactus* iactus,
                         f32  tempus,
                         f32* x,
                         f32* y,
                         f32* z)
{
    f32 iter;

    si (!iactus || !x || !y || !z)
    {
        redde;
    }
    si (!(tempus > 0.0f))
    {
        tempus = 0.0f;
    }
    si (tempus > iactus->tempus)
    {
        tempus = iactus->tempus;
    }
    iter  = iactus->celeritas_plana * tempus;
    *x    = iactus->origo_x + iactus->directio_x * iter;
    *z    = iactus->origo_z + iactus->directio_z * iter;
    *y    = iactus->origo_y + iactus->celeritas_sursum * tempus
        - 0.5f * iactus->gravitas * tempus * tempus;
}

f32
tormentum_iactus_maximus (
    f32 celeritas,
    f32 gravitas,
    f32 altior)
{
    f64 v2 = (f64)celeritas * (f64)celeritas;
    f64 sub;

    si (!(celeritas > 0.0f) || !(gravitas > 0.0f))
    {
        redde 0.0f;
    }
    sub = v2 - 2.0 * (f64)gravitas * (f64)altior;
    si (sub < 0.0)
    {
        redde 0.0f;
    }
    redde (f32)((f64)celeritas / (f64)gravitas * sqrt(sub));
}

vacuum
tormentum_initiare (
    Tormentum* t)
{
    si (!t)
    {
        redde;
    }
    t->status            = TORMENTUM_QUIES;
    t->refectio_restat   = 0.0f;
    t->origo_x           = 0.0f;
    t->origo_y           = 0.0f;
    t->origo_z           = 0.0f;
    t->meta_x            = 0.0f;
    t->meta_y            = 0.0f;
    t->meta_z            = 0.0f;
    t->meta_licet        = FALSUM;
    t->iactus_valet      = FALSUM;
    t->numeratio_restat  = 0.0f;
    t->tempus_volatus    = 0.0f;
}

b32
tormentum_incipere (
    Tormentum* t,
          f32  x,
          f32  y,
          f32  z,
          f32  facies)
{
    f64 radii = (f64)facies / GRADUS_IN_RADIO;

    si (   !t || t->status != TORMENTUM_QUIES
        || t->refectio_restat > 0.0f)
    {
        redde FALSUM;
    }
    t->status        = TORMENTUM_DIRIGIT;
    t->origo_x       = x;
    t->origo_y       = y;
    t->origo_z       = z;
    t->meta_x        = x + (f32)sin(radii) * TORMENTUM_META_INITIALIS;
    t->meta_z        = z + (f32)cos(radii) * TORMENTUM_META_INITIALIS;
    t->meta_y        = y;
    t->meta_licet    = FALSUM;
    t->iactus_valet  = FALSUM;
    redde VERUM;
}

vacuum
tormentum_metam_movere (
    Tormentum* t,
          f32  dx,
          f32  d_z)
{
    f32 x;
    f32 z;
    f32 d;
    f32 meta;

    si (!t || t->status != TORMENTUM_DIRIGIT)
    {
        redde;
    }
    x = t->meta_x + dx - t->origo_x;
    z = t->meta_z + d_z - t->origo_z;
    d = (f32)sqrt((f64)(x * x + z * z));
    si (d < DISTANTIA_NULLA)
    {
        /* in originem ipsam: directio prior manet, distantia minima */
        x = t->meta_x - t->origo_x;
        z = t->meta_z - t->origo_z;
        d = (f32)sqrt((f64)(x * x + z * z));
    }
    meta = d < TORMENTUM_DISTANTIA_MINIMA ? TORMENTUM_DISTANTIA_MINIMA
        : d > TORMENTUM_DISTANTIA_MAXIMA ? TORMENTUM_DISTANTIA_MAXIMA
        : d;
    si (d >= DISTANTIA_NULLA)
    {
        x = x / d * meta;
        z = z / d * meta;
    }
    t->meta_x        = t->origo_x + x;
    t->meta_z        = t->origo_z + z;
    t->meta_licet    = FALSUM;
    t->iactus_valet  = FALSUM;
}

vacuum
tormentum_solum_dare (
    Tormentum* t,
          f32  y,
          b32  licet)
{
    si (!t || t->status != TORMENTUM_DIRIGIT)
    {
        redde;
    }
    t->meta_y      = y;
    t->meta_licet  = licet;
    t->iactus_valet  = tormentum_iactum_computare(t->origo_x,
        t->origo_y, t->origo_z, t->meta_x, y, t->meta_z,
        TORMENTUM_CELERITAS, TORMENTUM_GRAVITAS, &t->iactus)
        && licet;
}

b32
tormentum_confirmare (
    Tormentum* t)
{
    si (!t || t->status != TORMENTUM_DIRIGIT || !t->iactus_valet)
    {
        redde FALSUM;
    }
    t->status            = TORMENTUM_NUMERAT;
    t->numeratio_restat  = TORMENTUM_NUMERATIO;
    redde VERUM;
}

b32
tormentum_desinere (
    Tormentum* t)
{
    si (   !t
        || (   t->status != TORMENTUM_DIRIGIT
            && t->status != TORMENTUM_NUMERAT))
    {
        redde FALSUM;
    }
    t->status = TORMENTUM_QUIES;
    redde VERUM;
}

b32
tormentum_descendit (
    constans Tormentum* t)
{
    redde t && t->status == TORMENTUM_VOLAT
        && t->tempus_volatus * t->iactus.gravitas
            > t->iactus.celeritas_sursum;
}

b32
tormentum_abrumpere (
    Tormentum* t)
{
    si (!tormentum_descendit(t))
    {
        redde FALSUM;
    }
    t->status           = TORMENTUM_QUIES;
    t->refectio_restat  = TORMENTUM_REFECTIO;
    redde VERUM;
}

s32
tormentum_gradi (
    Tormentum* t,
          f32  dt)
{
    si (!t || !(dt > 0.0f))
    {
        redde TORMENTUM_EVENTUS_NULLUS;
    }
    si (t->status == TORMENTUM_QUIES)
    {
        t->refectio_restat -= dt;
        si (!(t->refectio_restat > 0.0f))
        {
            t->refectio_restat = 0.0f;
        }
    }
    alioquin si (t->status == TORMENTUM_NUMERAT)
    {
        t->numeratio_restat -= dt;
        si (!(t->numeratio_restat > 0.0f))
        {
            t->numeratio_restat  = 0.0f;
            t->tempus_volatus    = 0.0f;
            t->status            = TORMENTUM_VOLAT;
            redde TORMENTUM_EVENTUS_EMISSUM;
        }
    }
    alioquin si (t->status == TORMENTUM_VOLAT)
    {
        t->tempus_volatus += dt;
        si (t->tempus_volatus >= t->iactus.tempus)
        {
            t->tempus_volatus   = t->iactus.tempus;
            t->status           = TORMENTUM_QUIES;
            t->refectio_restat  = TORMENTUM_REFECTIO;
            redde TORMENTUM_EVENTUS_ADVENIT;
        }
    }
    redde TORMENTUM_EVENTUS_NULLUS;
}

s32
tormentum_numerus (
    constans Tormentum* t)
{
    si (!t || t->status != TORMENTUM_NUMERAT)
    {
        redde ZEPHYRUM;
    }
    redde (s32)ceil((f64)t->numeratio_restat);
}

b32
tormentum_locus (
    constans Tormentum* t,
                   f32* x,
                   f32* y,
                   f32* z)
{
    si (!t || !x || !y || !z || t->status == TORMENTUM_QUIES)
    {
        redde FALSUM;
    }
    si (t->status == TORMENTUM_VOLAT)
    {
        tormentum_iactus_locus(&t->iactus, t->tempus_volatus, x, y, z);
        redde VERUM;
    }
    *x = t->origo_x;
    *y = t->origo_y;
    *z = t->origo_z;
    redde VERUM;
}
