/* motus_figurae.c - vide motus_figurae.h */

#include "motus_figurae.h"
#include "heros.h"
#include "heros_motus.h"
#include "heros_vulpes.h"
#include "incola.h"
#include "incola_motus.h"

nomen vacuum (*Praescribere)(IncolaePraescriptum* p);

nomen structura {
    constans character* titulus;
          Praescribere  praescribere;
} Persona;

interior vacuum
_corvus (
    IncolaePraescriptum* p)
{
    incola_corvus(p, VERUM);
}

hic_manens constans Persona PERSONAE[] = {
    { "merchant", incola_ordinarius },
    { "farmer", incola_agricola },
    { "greengrocer", incola_olitrix },
    { "baker", incola_pistor },
    { "crow", _corvus },
    { "clerk", incola_scriba },
    { "newsboy", incola_diarius },
    { "coachman", incola_raedarius },
    { "widow", incola_vidua },
    { "seamstress", incola_sarcinatrix }
};

/* oppidani: idem corpus, mensurae et vestes variae */
hic_manens constans character* constans OPPIDANI[INCOLAE_OPPIDANI] = {
    "town-merchant", "town-farmer", "town-boy", "town-baker",
    "town-smith", "town-miller", "town-old-man", "town-gardener",
    "town-fisherman", "town-postman"
};

#define HEROUM        I
#define PERSONARUM    ((i32)(magnitudo(PERSONAE) \
                          / magnitudo(PERSONAE[ZEPHYRUM])))

constans character*
motus_figurae_titulus (
    i32 index)
{
    si (index < HEROUM)
    {
        redde "fox";
    }
    index -= HEROUM;
    si (index < PERSONARUM)
    {
        redde PERSONAE[index].titulus;
    }
    index -= PERSONARUM;
    redde index < INCOLAE_OPPIDANI ? OPPIDANI[index] : NIHIL;
}

b32
motus_figuram_struere (
            i32  index,
    MotusFigura* figura,
        Piscina* piscina)
{
    IncolaePraescriptum p;
                    b32 heros = index < HEROUM;
                    i32 k;

    figura->statua = NIHIL;
    figura->tituli = NIHIL;
    si (!motus_figurae_titulus(index))
    {
        redde FALSUM;
    }
    si (heros)
    {
        figura->statua = heros_vulpes(piscina);
        si (   !figura->statua
            || !heros_motus_addere(figura->statua, piscina))
        {
            redde FALSUM;
        }
    }
    alioquin
    {
        index -= HEROUM;
        si (index < PERSONARUM)
        {
            PERSONAE[index].praescribere(&p);
        }
        alioquin
        {
            (vacuum)incola_oppidanus(&p, index - PERSONARUM);
        }
        figura->statua = incola_struere(&p, piscina);
        si (   !figura->statua
            || !incola_motus_addere(figura->statua, &p, piscina)
            || !incola_opera_addere(figura->statua, &p, piscina))
        {
            redde FALSUM;
        }
    }
    figura->tituli = (chorda*)piscina_conari_allocare(piscina,
        (memoriae_index)figura->statua->nodorum * magnitudo(chorda));
    per (k = ZEPHYRUM; figura->tituli && k < figura->statua->nodorum;
        k++)
    {
        figura->tituli[k] = chorda_ex_literis(heros
            ? heros_articuli_titulus(k) : incola_articuli_titulus(k),
            piscina);
    }
    redde figura->tituli != NIHIL;
}
