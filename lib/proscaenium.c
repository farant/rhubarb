/* proscaenium.c - vide proscaenium.h */

#include "proscaenium.h"
#include <string.h>

b32
proscaenium_fenestram_aperire (
                      Proscaenium* p,
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio)
{
    moderamen_initiare(&p->moderamen);
    p->fenestra = fenestra_creare(piscina, configuratio);
    redde p->fenestra != NIHIL;
}

b32
proscaenium_pictricem_aperire (
                     Proscaenium* p,
                         Piscina* piscina,
    constans ProscaeniumOptiones* optiones)
{
    si (!p->fenestra)
    {
        redde FALSUM;
    }
    p->pictrix = pictrix_creare(piscina, p->fenestra,
        &optiones->pictrix);
    si (p->pictrix)
    {
        p->sp = statua_pictrix_creare(piscina, p->pictrix,
            optiones->pictiones);
    }
    si (p->sp)
    {
        p->index = statua_locatae_creare(piscina, optiones->locatae);
    }
    redde p->index != NIHIL;
}

b32
proscaenium_moderamen_aperire (
    Proscaenium* p,
        Piscina* piscina)
{
    p->fons = moderamen_fons_aperire(&p->moderamen, piscina, FALSUM);
    redde p->fons != NIHIL;
}

vacuum
proscaenium_moderamen_colligere (
    Proscaenium* p)
{
    si (p->fons)
    {
        moderamen_fons_colligere(p->fons);
    }
}

b32
proscaenium_notitiam_haurire (
         Proscaenium* p,
    ModeramenNotitia* notitia)
{
    redde moderamen_frons_haurire(&p->frons, &p->moderamen.anulus,
        p->fons && p->fenestra && fenestra_habet_focus(p->fenestra),
        notitia);
}

vacuum
proscaenium_moderamen_claudere (
    Proscaenium* p)
{
    si (p->fons)
    {
        moderamen_fons_claudere(p->fons);
        p->fons = NIHIL;
    }
}

i32
proscaenium_pictricem_claudere (
    Proscaenium* p)
{
    i32 relictae = ZEPHYRUM;

    si (p->sp)
    {
        statua_pictrix_destruere(p->sp);
        p->sp = NIHIL;
    }
    si (p->pictrix)
    {
        relictae    = pictrix_destruere(p->pictrix);
        p->pictrix  = NIHIL;
    }
    p->index = NIHIL;       /* piscinae est */
    redde relictae;
}

i32
proscaenium_claudere (
    Proscaenium* p)
{
    i32 relictae;

    proscaenium_moderamen_claudere(p);
    relictae = proscaenium_pictricem_claudere(p);
    si (p->fenestra)
    {
        fenestra_destruere(p->fenestra);
        p->fenestra = NIHIL;
    }
    redde relictae;
}
