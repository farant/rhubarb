/* superficies.c - vide superficies.h */
#include "superficies.h"
#include "fixus.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

Superficies*
superficies_creare (
    Piscina* piscina,
        i32  latus)
{
       Superficies* s;
    memoriae_index  pixela;
    memoriae_index  k;

    si (   !piscina || latus < TEXTURA_GENITA_LATUS_MINIMUM
        || latus > TEXTURA_GENITA_LATUS_MAXIMUM
        || (latus & (latus - I)) != ZEPHYRUM)
    {
        redde NIHIL;
    }
    pixela = (memoriae_index)latus * latus;
    s = (Superficies*)piscina_allocare(piscina, magnitudo(Superficies));
    si (!s)
    {
        redde NIHIL;
    }
    s->latus      = latus;
    s->color      = (s32*)piscina_allocare(piscina,
        pixela * III * magnitudo(s32));
    s->altitudo   = (s32*)piscina_allocare(piscina,
        pixela * magnitudo(s32));
    s->asperitas  = (s32*)piscina_allocare(piscina,
        pixela * magnitudo(s32));
    s->apertura   = (s32*)piscina_allocare(piscina,
        pixela * magnitudo(s32));
    si (!s->color || !s->altitudo || !s->asperitas || !s->apertura)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        s->color[k * III]       = DIMIDIUM;
        s->color[k * III + I]   = DIMIDIUM;
        s->color[k * III + II]  = DIMIDIUM;
        s->altitudo[k]          = DIMIDIUM;
        s->asperitas[k]         = UNUM;
        s->apertura[k]          = UNUM;
    }
    redde s;
}

vacuum
superficies_miscere (
     Superficies* s,
             i32  x,
             i32  y,
    constans s32* color,
             s32  altitudo,
             s32  asperitas,
             s32  apertura,
             s32  velum)
{
    memoriae_index locus;
               i32 k;

    si (!s || !color || x >= s->latus || y >= s->latus)
    {
        redde;
    }
    locus = (memoriae_index)y * s->latus + x;
    velum = fixus_coge(velum, ZEPHYRUM, UNUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s->color[locus * III + k] = fixus_misce(
            s->color[locus * III + k],
            fixus_coge(color[k], ZEPHYRUM, UNUM), velum);
    }
    s->altitudo[locus]   = fixus_misce(s->altitudo[locus],
        fixus_coge(altitudo, ZEPHYRUM, UNUM), velum);
    s->asperitas[locus]  = fixus_misce(s->asperitas[locus],
        fixus_coge(asperitas, ZEPHYRUM, UNUM), velum);
    s->apertura[locus]   = fixus_misce(s->apertura[locus],
        fixus_coge(apertura, ZEPHYRUM, UNUM), velum);
}

vacuum
superficies_illuminare (
    Superficies* s,
            i32  x,
            i32  y,
            s32  factor)
{
    memoriae_index locus;
               i32 k;

    si (!s || x >= s->latus || y >= s->latus)
    {
        redde;
    }
    locus   = (memoriae_index)y * s->latus + x;
    factor  = fixus_coge(factor, ZEPHYRUM, UNUM * IV);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s->color[locus * III + k] = fixus_coge(fixus_duc(
            s->color[locus * III + k], factor), ZEPHYRUM, UNUM);
    }
}

b32
superficies_finire (
    constans Superficies* s,
                     s32  vis_eminentiae,
                 Piscina* piscina,
           TexturaGenita* exitus)
{
    memoriae_index pixela;
               i32 latus;
               i32 x;
               i32 y;

    si (!s || !piscina || !exitus)
    {
        redde FALSUM;
    }
    latus   = s->latus;
    pixela  = (memoriae_index)latus * latus;
    exitus->color.pixela     = (i8*)piscina_allocare(piscina,
        pixela * IV);
    exitus->normales.pixela  = (i8*)piscina_allocare(piscina,
        pixela * IV);
    exitus->physica.pixela   = (i8*)piscina_allocare(piscina,
        pixela * IV);
    si (   !exitus->color.pixela || !exitus->normales.pixela
        || !exitus->physica.pixela)
    {
        redde FALSUM;
    }
    exitus->color.latitudo     = exitus->color.altitudo     = latus;
    exitus->normales.latitudo  = exitus->normales.altitudo  = latus;
    exitus->physica.latitudo   = exitus->physica.altitudo   = latus;
    vis_eminentiae = fixus_coge(vis_eminentiae,
        ZEPHYRUM, UNUM);
    per (y = ZEPHYRUM; y < latus; y++)
    {
        per (x = ZEPHYRUM; x < latus; x++)
        {
            memoriae_index locus   = (memoriae_index)y * latus + x;
                       i32 x_post  = (x + I) % latus;
                       i32 x_ante  = (x + latus - I) % latus;
                       i32 y_post  = (y + I) % latus;
                       i32 y_ante  = (y + latus - I) % latus;
                       s32 clivus_x
                           = s->altitudo[(memoriae_index)y * latus
                               + x_post]
                           - s->altitudo[(memoriae_index)y * latus
                           + x_ante];
            s32 clivus_y
                = s->altitudo[(memoriae_index)y_post * latus + x]
                - s->altitudo[(memoriae_index)y_ante * latus + x];
            /* declivitas: differentia per II pixela, in lateribus */
            s32 nx = -fixus_duc(clivus_x * (s32)(latus / II),
                vis_eminentiae);
            s32 ny = fixus_duc(clivus_y * (s32)(latus / II),
                vis_eminentiae);
            i32  longitudo;
             i8* c = &exitus->color.pixela[locus * IV];
             i8* n = &exitus->normales.pixela[locus * IV];
             i8* f = &exitus->physica.pixela[locus * IV];

            c[ZEPHYRUM]  = fixus_octetus(s->color[locus * III]);
            c[I]         = fixus_octetus(s->color[locus * III + I]);
            c[II]        = fixus_octetus(s->color[locus * III + II]);
            c[III]       = CCLV;
            nx           = fixus_coge(nx, -UNUM * IV, UNUM * IV);
            ny           = fixus_coge(ny, -UNUM * IV, UNUM * IV);
            longitudo = fixus_radix((i64)((s64)nx * nx + (s64)ny * ny
                + (s64)UNUM * UNUM));
            n[ZEPHYRUM]  = fixus_octetus((s32)(((s64)nx * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[I]         = fixus_octetus((s32)(((s64)ny * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[II]        = fixus_octetus((s32)(((s64)UNUM * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[III]       = CCLV;
            f[ZEPHYRUM]  = fixus_octetus(s->apertura[locus]);
            f[I]         = fixus_octetus(s->asperitas[locus]);
            f[II]        = CCLV;
            f[III]       = CCLV;
        }
    }
    redde VERUM;
}
