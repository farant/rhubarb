/* passus_fixus.c - vide include/passus_fixus.h et
 * lib/passus_fixus.worklog.md */
#include "passus_fixus.h"
#include <stdio.h>
#include <string.h>

/* "_", numerus decem digitorum ad summum, ".png", nullum */
#define CAUDA_VIAE_MAXIMA  XVI

b32
passus_fixus_initiare (
    PassusFixus* p,
            s64  passus)
{
    si (!p)
    {
        redde FALSUM;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    si (passus < I || passus > PASSUS_FIXUS_MAXIMUS)
    {
        redde FALSUM;
    }
    p->activus  = VERUM;
    p->passus   = passus;
    p->nunc     = PASSUS_FIXUS_INITIUM;
    redde VERUM;
}

b32
passus_fixus_capturas_legere (
           PassusFixus* p,
    constans character* textus)
{
                   i32  lecta[PASSUS_FIXUS_CAPTURAE_MAXIMAE];
                   i32  numerus  = ZEPHYRUM;
    constans character* c        = textus;
                   i32  k;

    si (!p || !textus)
    {
        redde FALSUM;
    }
    per (;;)
    {
        i32 quadrum = ZEPHYRUM;

        si (   *c < '0' || *c > '9'
            || numerus >= PASSUS_FIXUS_CAPTURAE_MAXIMAE)
        {
            redde FALSUM;
        }
        dum (*c >= '0' && *c <= '9')
        {
            quadrum = quadrum * X + (i32)(*c - '0');
            si (quadrum > PASSUS_FIXUS_QUADRUM_MAXIMUM)
            {
                redde FALSUM;
            }
            c++;
        }
        si (   quadrum == ZEPHYRUM
            || (numerus > ZEPHYRUM && quadrum <= lecta[numerus - I]))
        {
            redde FALSUM;
        }
        lecta[numerus++] = quadrum;
        si (*c == '\0')
        {
            frange;
        }
        si (*c != ',')
        {
            redde FALSUM;
        }
        c++;
    }
    si (p->finis != ZEPHYRUM && p->finis < lecta[numerus - I])
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        p->capturae[k] = lecta[k];
    }
    p->capturarum = numerus;
    redde VERUM;
}

b32
passus_fixus_finem_ponere (
    PassusFixus* p,
            s64  quadrum)
{
    si (   !p || quadrum < I || quadrum > PASSUS_FIXUS_QUADRUM_MAXIMUM
        || (p->capturarum > ZEPHYRUM
            && (i32)quadrum < p->capturae[p->capturarum - I]))
    {
        redde FALSUM;
    }
    p->finis = (i32)quadrum;
    redde VERUM;
}

s64
passus_fixus_promovere (
    PassusFixus* p)
{
    si (!p || !p->activus)
    {
        redde ZEPHYRUM;
    }
    p->quadrum++;
    p->nunc += p->passus;
    redde p->passus;
}

b32
passus_fixus_capiendum (
    constans PassusFixus* p)
{
    i32 k;

    per (k = ZEPHYRUM; p && p->activus && k < p->capturarum; k++)
    {
        si (p->capturae[k] == p->quadrum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
passus_fixus_finitum (
    constans PassusFixus* p)
{
    i32 finis;

    si (!p || !p->activus)
    {
        redde FALSUM;
    }
    finis = p->finis;
    si (finis == ZEPHYRUM && p->capturarum > ZEPHYRUM)
    {
        finis = p->capturae[p->capturarum - I];
    }
    redde finis != ZEPHYRUM && p->quadrum >= finis;
}

b32
passus_fixus_viam_scribere (
    constans PassusFixus* p,
      constans character* basis,
               character* via,
          memoriae_index  capacitas)
{
    si (!via || capacitas == ZEPHYRUM)
    {
        redde FALSUM;
    }
    via[ZEPHYRUM] = '\0';
    si (!p || !basis || strlen(basis) + CAUDA_VIAE_MAXIMA > capacitas)
    {
        redde FALSUM;
    }
    sprintf(via, "%s_%06u.png", basis, (insignatus integer)p->quadrum);
    redde VERUM;
}
