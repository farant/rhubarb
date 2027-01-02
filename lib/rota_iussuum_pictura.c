/* rota_iussuum_pictura.c - vide rota_iussuum_pictura.h */

#include "rota_iussuum_pictura.h"
#include "chorda.h"
#include <math.h>
#include <string.h>

#define LITTERA        VI
#define ORBIS_IMUS     24.0f      /* radius medii vacui */
#define ORBIS_SUMMUS   74.0f
#define ELECTAE_AUCTUS 4.0f
#define DIGITI_MARGO   12.0f
#define RIMA           1.5f       /* dimidia, inter sectiones */
#define ICONIS_LONGE   50.0f
#define MEDIUM_Y       84         /* in CLXXX */
#define TITULI_Y       163        /* linea sub orbe */
#define MONITI_Y       148
#define GYRUS          6.28318530718

#define ALBUS          RGB(250, 250, 240)
#define CLARUS         RGB(206, 212, 214)
#define PALLIDUS       RGB(112, 120, 132)
#define AURUM          RGB(255, 210, 90)
#define RUBER          RGB(255, 150, 124)
#define UMBRA          RGB(18, 22, 30)
#define SECTIO         RGBA(16, 21, 31, 190)
#define SECTIO_ELECTA  RGBA(74, 88, 110, 235)
#define MARGO_ELECTA   RGBA(255, 210, 90, 255)
#define FASCIA         RGBA(16, 21, 31, 200)

interior vacuum
_pixelum (
    TabulaPixelorum* t,
                s32  x,
                s32  y,
                i32  color)
{
    si (   x >= 0 && y >= 0 && x < (s32)t->latitudo
        && y < (s32)t->altitudo)
    {
        tabula_pixelorum_ponere_pixelum(t, (i32)x, (i32)y, color);
    }
}

interior vacuum
_lineam (
       TabulaPixelorum* t,
               Piscina* piscina,
                   s32  medium,
                   s32  y,
    constans character* textus,
                   i32  color)
{
       s32 x = medium - (s32)(strlen(textus) * LITTERA) / II;
    chorda c = chorda_ex_literis(textus, piscina);

    si (x < 0)
    {
        x = 0;
    }
    si (y < 0)
    {
        redde;
    }
    tabula_pixelorum_pingere_chordam(t, (i32)x + I, (i32)y + I, c,
        UMBRA);
    tabula_pixelorum_pingere_chordam(t, (i32)x, (i32)y, c, color);
}

/* linea cum fascia obscura post eam: super nivem quoque legitur */
interior vacuum
_lineam_fasciatam (
       TabulaPixelorum* t,
               Piscina* piscina,
                   s32  medium,
                   s32  y,
    constans character* textus,
                   i32  color)
{
    s32 dimidia = (s32)(strlen(textus) * LITTERA) / II + V;
    s32 x;
    s32 k;

    per (k = -3; k < 11; k++)
    {
        per (x = -dimidia; x < dimidia; x++)
        {
            _pixelum(t, medium + x, y + k, FASCIA);
        }
    }
    _lineam(t, piscina, medium, y, textus, color);
}

/* ubi in gyro iussorum (x, y) a medio sit: 0 primum iussum, I
 * secundum ... */
interior f64
_partem (
    constans RotaIussuum* r,
                     s32  x,
                     s32  y)
{
    f64 pars = atan2((f64)x, (f64)-y) / GYRUS;

    redde (pars < 0.0 ? pars + 1.0 : pars) * (f64)r->numerus;
}

s32
rota_iussuum_locus (
    constans RotaIussuum* r,
                     i32  latitudo,
                     i32  altitudo,
                     s32  x,
                     s32  y)
{
    s32 a      = x - (s32)latitudo / II;
    s32 b      = y - ((s32)altitudo - CLXXX) / II - MEDIUM_Y;
    f64 longe  = sqrt((f64)(a * a + b * b));

    si (   r->numerus == ZEPHYRUM || longe < (f64)ORBIS_IMUS
        || longe > (f64)(ORBIS_SUMMUS + DIGITI_MARGO))
    {
        redde ROTA_NULLA;
    }
    redde (s32)(_partem(r, a, b) + 0.5) % (s32)r->numerus;
}

/* sectiones: quodque pixelum ad sectionem suam, praeter rimas */
interior vacuum
_orbem_pingere (
    constans RotaIussuum* r,
         TabulaPixelorum* t,
                     s32  medium_x,
                     s32  medium_y)
{
    s32 latus = (s32)(ORBIS_SUMMUS + ELECTAE_AUCTUS) + I;
    s32 x;
    s32 y;

    per (y = -latus; y <= latus; y++)
    {
        per (x = -latus; x <= latus; x++)
        {
            f64 longe = sqrt((f64)(x * x + y * y));
            f64 pars;
            f64 residuum;
            s32 index;
            b32 electa;
            f64 summus;

            si (   longe < (f64)ORBIS_IMUS
                || longe > (f64)(ORBIS_SUMMUS + ELECTAE_AUCTUS))
            {
                perge;
            }
            pars      = _partem(r, x, y);
            index     = (s32)(pars + 0.5);
            residuum  = 0.5 - fabs(pars - (f64)index);
            index     %= (s32)r->numerus;
            electa    = index == r->electum;
            summus    = (f64)(electa ? ORBIS_SUMMUS + ELECTAE_AUCTUS
                : ORBIS_SUMMUS);
            /* distantia a radio limitis, in pixelis */
            si (   longe > summus || (r->numerus > I
                && residuum * GYRUS / (f64)r->numerus * longe
                    < (f64)RIMA))
            {
                perge;
            }
            _pixelum(t, medium_x + x, medium_y + y,
                !electa ? SECTIO
                    : longe > summus - 2.0 ? MARGO_ELECTA
                    : SECTIO_ELECTA);
        }
    }
}

interior vacuum
_iconem_pingere (
              TabulaPixelorum* t,
    constans character* constans* icon,
                          s32  x,
                          s32  y,
                          i32  plenus,
                          i32  dimidius)
{
    i32 j;
    i32 k;
    i32 transitus;

    si (!icon)
    {
        redde;
    }
    /* umbra primum, ne formam tegat */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (j = ZEPHYRUM; j < ROTAE_ICONIS_LATUS; j++)
        {
            per (k = ZEPHYRUM; k < ROTAE_ICONIS_LATUS
                && icon[j][k]; k++)
            {
                character l = icon[j][k];
                      s32 q = transitus == ZEPHYRUM ? I : ZEPHYRUM;

                si (l == '#' || l == 'o')
                {
                    _pixelum(t, x + (s32)k + q, y + (s32)j + q,
                        q ? UMBRA : l == '#' ? plenus : dimidius);
                }
            }
        }
    }
}

interior vacuum
_iussa_pingere (
    constans RotaIussuum* r,
         TabulaPixelorum* t,
                 Piscina* piscina,
                     s32  medium_x,
                     s32  medium_y)
{
    i32 k;

    per (k = ZEPHYRUM; k < r->numerus; k++)
    {
        constans RotaIussum* q       = &r->iussa[k];
                        f64  gyrus   = GYRUS * (f64)k
                            / (f64)r->numerus;
                        s32 x       = medium_x
                            + (s32)floor(sin(gyrus)
                                * (f64)ICONIS_LONGE + 0.5);
                        s32 y       = medium_y
                            - (s32)floor(cos(gyrus)
                                * (f64)ICONIS_LONGE + 0.5);
                        b32 electa  = (s32)k == r->electum;
                        i32 color   = q->negatio ? PALLIDUS
                            : electa ? AURUM : ALBUS;

        _iconem_pingere(t, q->icon, x - (s32)ROTAE_ICONIS_LATUS / II,
            y - 13, color, q->negatio ? RGB(74, 80, 92) : CLARUS);
        _lineam(t, piscina, x, y + V, q->titulus, color);
    }
}

b32
rota_iussuum_pingere (
    constans RotaIussuum* r,
         TabulaPixelorum* tabula,
                 Piscina* piscina,
      constans character* auxilium)
{
    s32 medium_x  = (s32)tabula->latitudo / II;
    s32 supra     = ((s32)tabula->altitudo - CLXXX) / II;

    si (!rota_patet(r))
    {
        si (!r->monitum)
        {
            redde FALSUM;
        }
        _lineam_fasciatam(tabula, piscina, medium_x, supra + MONITI_Y,
            r->monitum, ALBUS);
        redde VERUM;
    }
    _orbem_pingere(r, tabula, medium_x, supra + MEDIUM_Y);
    _iussa_pingere(r, tabula, piscina, medium_x, supra + MEDIUM_Y);
    si (r->electum != ROTA_NULLA && r->iussa[r->electum].negatio)
    {
        _lineam_fasciatam(tabula, piscina, medium_x, supra + TITULI_Y,
            r->iussa[r->electum].negatio, RUBER);
    }
    alioquin si (r->status == ROTA_FIXA && auxilium)
    {
        _lineam_fasciatam(tabula, piscina, medium_x, supra + TITULI_Y,
            auxilium, CLARUS);
    }
    redde VERUM;
}
