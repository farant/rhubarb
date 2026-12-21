/* genitor.c - genitor: vide genitor.h */
#include "genitor.h"
#include <math.h>
#include <string.h>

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
    per (k = ZEPHYRUM; k < g->parametrorum
        && k < GENITOR_PARAMETRA_MAXIMA; k++)
    {
        petitio->valores[k] = g->parametra[k].initialis;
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
    per (k = ZEPHYRUM; k < g->parametrorum; k++)
    {
        si (strcmp(g->parametra[k].titulus, titulus) == ZEPHYRUM)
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
        || index >= (s32)g->parametrorum
        || index >= (s32)GENITOR_PARAMETRA_MAXIMA)
    {
        redde FALSUM;
    }
    petitio->valores[index] = _cogere(&g->parametra[index], valor);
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
        || index >= (s32)g->parametrorum
        || index >= (s32)GENITOR_PARAMETRA_MAXIMA)
    {
        redde FALSUM;
    }
    redde genitor_valorem_ponere(g, petitio, index,
        petitio->valores[index]
            + (f32)gradus * g->parametra[index].gradus);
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
        || g->parametrorum > GENITOR_PARAMETRA_MAXIMA)
    {
        redde NIHIL;
    }
    coacta = *petitio;
    per (k = ZEPHYRUM; k < g->parametrorum; k++)
    {
        coacta.valores[k] = _cogere(&g->parametra[k],
            petitio->valores[k]);
    }
    si (coacta.semen > GENITOR_SEMEN_MAXIMUM)
    {
        coacta.semen = coacta.semen % (GENITOR_SEMEN_MAXIMUM + I);
    }
    coacta.tempus_anni = genitor_tempus_cogere(petitio->tempus_anni);
    redde g->functio(&coacta, piscina);
}
