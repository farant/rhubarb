/* rota_iussuum.c - vide rota_iussuum.h */

#include "rota_iussuum.h"
#include <math.h>
#include <string.h>

#define BACULI_LIMEN    0.5f     /* infra: in medio */
#define TACTUS_BREVIS   250      /* ms: rota fixa manet */
#define MEDII_MEMORIA   180      /* ms: electio servatur */
#define MONITI_MORA     2500
#define GYRUS           6.28318530718

vacuum
rota_vacare (
    RotaIussuum* r)
{
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->electum = ROTA_NULLA;
}

b32
rota_addere (
                      RotaIussuum* r,
              constans character*  titulus,
    constans character* constans*  icon,
              constans character*  negatio,
                              s32  actio)
{
    RotaIussum* q;

    si (r->numerus >= ROTAE_IUSSA_MAXIMA || !titulus || actio < 0)
    {
        redde FALSUM;
    }
    q           = &r->iussa[r->numerus++];
    q->titulus  = titulus;
    q->icon     = icon;
    q->negatio  = negatio;
    q->actio    = actio;
    redde VERUM;
}

b32
rota_aperire (
    RotaIussuum* r)
{
    si (r->numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    r->status      = ROTA_TENTA;
    r->electum     = ROTA_NULLA;
    r->ms          = ZEPHYRUM;
    r->medii_ms    = ZEPHYRUM;
    r->inclinatus  = FALSUM;
    r->mus_x       = 0.0f;
    r->mus_y       = 0.0f;
    r->monitum     = NIHIL;
    r->moniti_ms   = ZEPHYRUM;
    redde VERUM;
}

b32
rota_patet (
    constans RotaIussuum* r)
{
    redde r->status != ROTA_CLAUSA;
}

/* sectio in quam (x, y) spectat: prima sursum, secundum horologium */
interior s32
_sectio (
    constans RotaIussuum* r,
                     f32  x,
                     f32  y)
{
    f64 pars   = atan2((f64)x, (f64)y) / GYRUS;
    s32 index;

    si (pars < 0.0)
    {
        pars += 1.0;
    }
    index = (s32)(pars * (f64)r->numerus + 0.5);
    redde index % (s32)r->numerus;
}

vacuum
rota_dirigere (
    RotaIussuum* r,
            f32  x,
            f32  y)
{
    si (!rota_patet(r))
    {
        redde;
    }
    r->inclinatus = x * x + y * y >= BACULI_LIMEN * BACULI_LIMEN;
    si (r->inclinatus)
    {
        r->electum   = _sectio(r, x, y);
        r->medii_ms  = ZEPHYRUM;
        r->mus_x     = 0.0f;
        r->mus_y     = 0.0f;
    }
}

vacuum
rota_murem_movere (
    RotaIussuum* r,
            f32  dx,
            f32  dy)
{
    f32 longe;

    si (!rota_patet(r) || (dx == 0.0f && dy == 0.0f))
    {
        redde;
    }
    r->mus_x  += dx;
    r->mus_y  += dy;
    longe     = (f32)sqrt((f64)(r->mus_x * r->mus_x
        + r->mus_y * r->mus_y));
    si (longe > 1.0f)
    {
        r->mus_x  /= longe;
        r->mus_y  /= longe;
    }
    r->electum = longe >= BACULI_LIMEN
        ? _sectio(r, r->mus_x, r->mus_y) : ROTA_NULLA;
}

vacuum
rota_eligere (
    RotaIussuum* r,
            s32  index)
{
    si (!rota_patet(r))
    {
        redde;
    }
    r->electum = index >= 0 && index < (s32)r->numerus ? index
        : ROTA_NULLA;
    r->medii_ms = ZEPHYRUM;
}

vacuum
rota_promovere (
    RotaIussuum* r,
            s64  ms)
{
    si (r->monitum)
    {
        r->moniti_ms -= ms;
        si (r->moniti_ms <= 0)
        {
            r->monitum = NIHIL;
        }
    }
    si (!rota_patet(r))
    {
        redde;
    }
    r->ms += ms;
    /* dum bulla tenetur, medium est "nihil"; in rota fixa electio
     * manet, ut baculus solutus confirmari possit */
    si (   r->status == ROTA_TENTA && !r->inclinatus
        && r->electum != ROTA_NULLA
        && r->mus_x == 0.0f && r->mus_y == 0.0f)
    {
        r->medii_ms += ms;
        si (r->medii_ms > MEDII_MEMORIA)
        {
            r->electum = ROTA_NULLA;
        }
    }
}

/* electum fit aut recusatur; rota clauditur */
interior s32
_perficere (
    RotaIussuum* r)
{
    constans RotaIussum* q = &r->iussa[r->electum];

    rota_claudere(r);
    si (q->negatio)
    {
        r->monitum    = q->negatio;
        r->moniti_ms  = MONITI_MORA;
        redde ROTA_NULLA;
    }
    redde q->actio;
}

s32
rota_solvere (
    RotaIussuum* r)
{
    si (r->status != ROTA_TENTA)
    {
        redde ROTA_NULLA;
    }
    si (r->electum != ROTA_NULLA)
    {
        redde _perficere(r);
    }
    si (r->ms <= TACTUS_BREVIS)
    {
        r->status = ROTA_FIXA;
    }
    alioquin
    {
        rota_claudere(r);
    }
    redde ROTA_NULLA;
}

s32
rota_confirmare (
    RotaIussuum* r)
{
    redde rota_patet(r) && r->electum != ROTA_NULLA ? _perficere(r)
        : ROTA_NULLA;
}

vacuum
rota_claudere (
    RotaIussuum* r)
{
    r->status      = ROTA_CLAUSA;
    r->inclinatus  = FALSUM;
}
