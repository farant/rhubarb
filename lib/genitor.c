/* genitor.c - genitor: vide genitor.h */
#include "genitor.h"
#include <math.h>
#include <string.h>

i32
genitor_parametra_numerus (
    constans Genitor* g)
{
    si (!g)
    {
        redde ZEPHYRUM;
    }
    redde g->parametrorum
        + (g->familia ? g->familia->parametrorum : ZEPHYRUM);
}

constans GenitorParametrum*
genitor_parametrum (
    constans Genitor* g,
                 i32  index)
{
    i32 familiae;

    si (!g)
    {
        redde NIHIL;
    }
    familiae = g->familia ? g->familia->parametrorum : ZEPHYRUM;
    si (index < familiae)
    {
        redde &g->familia->parametra[index];
    }
    si (index - familiae < g->parametrorum)
    {
        redde &g->parametra[index - familiae];
    }
    redde NIHIL;
}

i32
genitor_coetus_numerus (
    constans Genitor* g)
{
    si (!g || !g->familia)
    {
        redde ZEPHYRUM;
    }
    redde g->familia->coetuum
        + (g->parametrorum > ZEPHYRUM ? I : ZEPHYRUM);
}

b32
genitor_coetum (
    constans Genitor* g,
                 i32  index,
       GenitorCoetus* exitus)
{
    si (!g || !exitus || index >= genitor_coetus_numerus(g))
    {
        redde FALSUM;
    }
    si (index < g->familia->coetuum)
    {
        *exitus = g->familia->coetus[index];
        redde VERUM;
    }
    exitus->titulus  = g->coetus ? g->coetus : g->descriptio;
    exitus->primum   = g->familia->parametrorum;
    exitus->numerus  = g->parametrorum;
    redde VERUM;
}

constans character*
genitor_optio (
    constans Genitor* g,
                 i32  parametrum,
                 f32  valor)
{
    i32 k;

    si (!g || !g->familia || !g->familia->optiones)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < g->familia->optionum; k++)
    {
        constans GenitorOptiones* o = &g->familia->optiones[k];

        si (o->parametrum == parametrum && o->numerus > ZEPHYRUM)
        {
            /* non numerus et negativus: optio prima */
            i32 electa = valor > 0.0f ? (i32)(valor + 0.5f)
                : ZEPHYRUM;

            redde o->tituli[electa < o->numerus ? electa
                : o->numerus - I];
        }
    }
    redde NIHIL;
}

vacuum
genitor_petitio_ordinaria (
    constans Genitor* g,
      GenitorPetitio* petitio)
{
    i32 k;

    si (!g || !petitio)
    {
        redde;
    }
    memset(petitio, ZEPHYRUM, magnitudo(*petitio));
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(g)
        && k < GENITOR_PARAMETRA_MAXIMA; k++)
    {
        petitio->valores[k] = genitor_parametrum(g, k)->initialis;
    }
    petitio->tempus_anni = GENITOR_AESTAS;
}

s32
genitor_parametrum_invenire (
       constans Genitor* g,
     constans character* titulus)
{
    i32 k;

    si (!g || !titulus)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(g); k++)
    {
        si (strcmp(genitor_parametrum(g, k)->titulus, titulus)
            == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior f32
_cogere (
    constans GenitorParametrum* p,
                           f32  valor)
{
    /* non numerus: comparatio cum se ipso fallit */
    si (valor != valor)
    {
        redde p->initialis;
    }
    si (valor < p->minimum)
    {
        redde p->minimum;
    }
    si (valor > p->maximum)
    {
        redde p->maximum;
    }
    redde valor;
}

b32
genitor_valorem_ponere (
    constans Genitor* g,
      GenitorPetitio* petitio,
                 s32  index,
                 f32  valor)
{
    si (   !g || !petitio || index < ZEPHYRUM
        || index >= (s32)genitor_parametra_numerus(g)
        || index >= (s32)GENITOR_PARAMETRA_MAXIMA)
    {
        redde FALSUM;
    }
    petitio->valores[index] = _cogere(
        genitor_parametrum(g, (i32)index), valor);
    redde VERUM;
}

b32
genitor_valorem_gradi (
    constans Genitor* g,
      GenitorPetitio* petitio,
                 s32  index,
                 s32  gradus)
{
    si (   !g || !petitio || index < ZEPHYRUM
        || index >= (s32)genitor_parametra_numerus(g)
        || index >= (s32)GENITOR_PARAMETRA_MAXIMA)
    {
        redde FALSUM;
    }
    redde genitor_valorem_ponere(g, petitio, index,
        petitio->valores[index]
            + (f32)gradus
                * genitor_parametrum(g, (i32)index)->gradus);
}

f32
genitor_tempus_cogere (
    f32 tempus_anni)
{
    si (   tempus_anni != tempus_anni || tempus_anni > 1.0e6f
        || tempus_anni < -1.0e6f)
    {
        redde GENITOR_AESTAS;
    }
    tempus_anni -= GENITOR_ANNUS
        * (f32)floor((f64)(tempus_anni / GENITOR_ANNUS));
    redde tempus_anni >= GENITOR_ANNUS ? 0.0f : tempus_anni;
}

vacuum
genitor_temporum_pondera (
    f32 tempus_anni,
    f32 pondera[IV])
{
    f32 t = genitor_tempus_cogere(tempus_anni);
    i32 k = (i32)t;
    f32 f;

    si (k > III)
    {
        k = III;
    }
    f                      = t - (f32)k;
    pondera[ZEPHYRUM]      = 0.0f;
    pondera[I]             = 0.0f;
    pondera[II]            = 0.0f;
    pondera[III]           = 0.0f;
    pondera[k]             = 1.0f - f;
    pondera[(k + I) % IV]  += f;
}

Statua*
genitor_gignere (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    GenitorPetitio coacta;
               i32 k;

    si (   !g || !petitio || !piscina || !g->functio
        || genitor_parametra_numerus(g) > GENITOR_PARAMETRA_MAXIMA)
    {
        redde NIHIL;
    }
    coacta = *petitio;
    per (k = ZEPHYRUM; k < genitor_parametra_numerus(g); k++)
    {
        coacta.valores[k] = _cogere(genitor_parametrum(g, k),
            petitio->valores[k]);
    }
    si (coacta.semen > GENITOR_SEMEN_MAXIMUM)
    {
        coacta.semen = coacta.semen % (GENITOR_SEMEN_MAXIMUM + I);
    }
    coacta.tempus_anni = genitor_tempus_cogere(petitio->tempus_anni);
    redde g->functio(&coacta, piscina);
}

i32
genitor_derivata (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
                        f32* derivata)
{
    f32 valores[GENITOR_PARAMETRA_MAXIMA];
    i32 k;

    si (   !g || !petitio || !derivata || !g->familia
        || !g->familia->derivare
        || g->familia->derivatorum == ZEPHYRUM
        || g->familia->derivatorum > GENITOR_DERIVATA_MAXIMA
        || g->familia->parametrorum > GENITOR_PARAMETRA_MAXIMA)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < g->familia->parametrorum; k++)
    {
        valores[k] = _cogere(&g->familia->parametra[k],
            petitio->valores[k]);
    }
    g->familia->derivare(valores, derivata);
    redde g->familia->derivatorum;
}

constans GenitorDerivatum*
genitor_derivatum (
    constans Genitor* g,
                 i32  index)
{
    si (   !g || !g->familia || !g->familia->derivata
        || index >= g->familia->derivatorum)
    {
        redde NIHIL;
    }
    redde &g->familia->derivata[index];
}
