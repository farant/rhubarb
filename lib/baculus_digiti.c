/* baculus_digiti.c - vide baculus_digiti.h */

#include "baculus_digiti.h"
#include <math.h>
#include <string.h>

interior f32
_longitudo (
    f32 x,
    f32 y)
{
    redde (f32)sqrt((f64)(x * x + y * y));
}

vacuum
baculus_digiti_initiare (
    BaculusDigiti* b)
{
    memset(b, ZEPHYRUM, magnitudo(*b));
}

b32
baculus_digiti_deprimere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y,
              s64  tempus)
{
    si (b->tentus)
    {
        redde FALSUM;
    }
    b->tentus     = VERUM;
    b->tractus    = FALSUM;
    b->indicator  = indicator;
    b->initium    = tempus;
    b->origo_x    = x;
    b->origo_y    = y;
    b->medium_x   = x;
    b->medium_y   = y;
    b->x          = x;
    b->y          = y;
    redde VERUM;
}

vacuum
baculus_digiti_movere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y)
{
    f32 dx;
    f32 dy;
    f32 longitudo;

    si (!b->tentus || b->indicator != indicator)
    {
        redde;
    }
    b->x = x;
    b->y = y;
    si (_longitudo(x - b->origo_x, y - b->origo_y)
        > BACULUS_DIGITI_PULSUS)
    {
        b->tractus = VERUM;
    }
    dx         = x - b->medium_x;
    dy         = y - b->medium_y;
    longitudo  = _longitudo(dx, dy);
    si (longitudo > BACULUS_DIGITI_RADIUS)
    {
        /* medium trahitur: digitus in margine manet */
        b->medium_x = x - dx * BACULUS_DIGITI_RADIUS / longitudo;
        b->medium_y = y - dy * BACULUS_DIGITI_RADIUS / longitudo;
    }
}

b32
baculus_digiti_solvere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y,
              s64  tempus)
{
    si (!b->tentus || b->indicator != indicator)
    {
        redde FALSUM;
    }
    baculus_digiti_movere(b, indicator, x, y);
    b->tentus = FALSUM;
    redde !b->tractus
        && tempus - b->initium <= (s64)BACULUS_DIGITI_PULSUS_MS;
}

vacuum
baculus_digiti_legere (
    constans BaculusDigiti* b,
                       f32* dextrorsum,
                       f32* deorsum)
{
    f32 dx         = b->x - b->medium_x;
    f32 dy         = b->y - b->medium_y;
    f32 longitudo  = _longitudo(dx, dy);
    f32 vis;

    *dextrorsum  = 0.0f;
    *deorsum     = 0.0f;
    si (!b->tentus || longitudo <= BACULUS_DIGITI_MORTUUM)
    {
        redde;
    }
    vis = (longitudo - BACULUS_DIGITI_MORTUUM)
        / (BACULUS_DIGITI_RADIUS - BACULUS_DIGITI_MORTUUM);
    si (vis > 1.0f)
    {
        vis = 1.0f;
    }
    *dextrorsum  = dx / longitudo * vis;
    *deorsum     = dy / longitudo * vis;
}
