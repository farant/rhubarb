/* harena_personae.c - vide harena_personae.h */

#include "harena_personae.h"
#include "artes.h"
#include "chorda.h"
#include "experientia.h"
#include "filum.h"
#include "harena_reditus.h"
#include "personae_ludi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLAGULAE      VI
#define SEPOSITA_MAXIMA  M
#define ULTIMA        "ultima.txt"

/* persona.txt prima: qua sublata loculus iam vacuus est, etiam si
 * interitus ceteras relinquit */
hic_manens constans character* constans TITULI[PLAGULAE] = {
    "persona.txt", "artes.txt", "arcus.txt", "ictus.txt",
    "experientia.txt", "cursus.txt"
};

interior vacuum
_directorium (
    constans character* radix,
                   i32  locus,
             character* via)
{
    si (locus == ZEPHYRUM)
    {
        sprintf(via, "%.63s", radix);
        redde;
    }
    sprintf(via, "%.63s/persona-%u", radix,
        (insignatus integer)(locus + I));
}

vacuum
harena_personae_viae (
    constans character* radix,
                   i32  locus,
    HarenaPersonaeViae* viae)
{
    character directorium[HARENA_PERSONAE_VIA];

    _directorium(radix, locus, directorium);
    sprintf(viae->persona, "%.80s/%s", directorium, TITULI[ZEPHYRUM]);
    sprintf(viae->artes, "%.80s/%s", directorium, TITULI[I]);
    sprintf(viae->arcus, "%.80s/%s", directorium, TITULI[II]);
    sprintf(viae->ictus, "%.80s/%s", directorium, TITULI[III]);
    sprintf(viae->experientia, "%.80s/%s", directorium, TITULI[IV]);
    sprintf(viae->cursus, "%.80s/%s", directorium, TITULI[V]);
}

b32
harena_plagulam_substituere (
    constans character* via,
    constans character* textus,
               Piscina* piscina)
{
    character nova[HARENA_PERSONAE_VIA + VIII];

    si (strlen(via) >= HARENA_PERSONAE_VIA)
    {
        redde FALSUM;
    }
    sprintf(nova, "%s.nova", via);
    redde filum_scribere(nova, chorda_ex_literis(textus, piscina))
        && filum_movere(nova, via);
}

/* NIHIL si plagula deest */
interior constans character*
_textus (
    constans character* via,
               Piscina* piscina)
{
    redde filum_existit(via)
        ? chorda_ut_cstr(filum_legere_totum(via, piscina), piscina)
        : NIHIL;
}

/* "fox Hazel\n" */
interior b32
_personam_legere (
    HarenaPersonaServata* s,
      constans character* textus)
{
             character  titulus[XVI];
    constans character* spatium  = strchr(textus, ' ');
    constans character* finis    = strchr(textus, '\n');
                   i32  mensura;
                   i32  persona;

    si (   !spatium || !finis || finis <= spatium + I
        || spatium - textus >= (longus)magnitudo(titulus)
        || finis - spatium > (longus)HARENA_PERSONAE_NOMEN)
    {
        redde FALSUM;
    }
    memcpy(titulus, textus, (memoriae_index)(spatium - textus));
    titulus[spatium - textus] = '\0';
    persona = personam_ludi_invenire(titulus);
    si (persona >= PERSONAE_LUDI)
    {
        redde FALSUM;
    }
    mensura     = (i32)(finis - spatium) - I;
    s->persona  = persona;
    memcpy(s->titulus, spatium + I, (memoriae_index)mensura);
    s->titulus[mensura] = '\0';
    redde VERUM;
}

interior vacuum
_loculum_legere (
    HarenaPersonae* p,
               i32  locus,
           Piscina* piscina)
{
    HarenaPersonaServata* s = &p->loculi[locus];
      HarenaPersonaeViae  viae;
           HarenaReditus  reditus;
                   Artes  artes;
      constans character* persona;
      constans character* textus;
                     b32  cetera;

    memset(s, ZEPHYRUM, magnitudo(*s));
    harena_personae_viae(p->radix, locus, &viae);
    persona  = _textus(viae.persona, piscina);
    cetera   = filum_existit(viae.artes) || filum_existit(viae.cursus);
    s->adest = persona != NIHIL || (locus == ZEPHYRUM && cetera);
    si (!s->adest)
    {
        redde;
    }
    textus     = _textus(viae.artes, piscina);
    s->gradus  = textus && artes_legere(&artes, textus)
        ? experientia_gradus(&artes) : I;
    textus = _textus(viae.cursus, piscina);
    si (textus && harena_reditus_legere(&reditus, textus))
    {
        s->persona  = reditus.persona % PERSONAE_LUDI;
        s->solum    = reditus.profunditas;
        s->nummi    = reditus.peculium.nummi;
    }
    s->vetus = !persona || !_personam_legere(s, persona);
}

interior vacuum
_numerare (
    HarenaPersonae* p)
{
    i32 k;

    p->numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < HARENA_PERSONARUM_LOCULI; k++)
    {
        p->numerus += p->loculi[k].adest ? I : ZEPHYRUM;
    }
    si (   p->ultima < HARENA_PERSONARUM_LOCULI
        && !p->loculi[p->ultima].adest)
    {
        p->ultima = HARENA_PERSONARUM_LOCULI;
    }
}

b32
harena_personas_legere (
        HarenaPersonae* p,
    constans character* radix,
               Piscina* piscina)
{
             character  via[HARENA_PERSONAE_VIA];
    constans character* textus;
                   i32  k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->ultima = HARENA_PERSONARUM_LOCULI;
    si (strlen(radix) >= HARENA_PERSONAE_RADIX)
    {
        redde FALSUM;
    }
    strcpy(p->radix, radix);
    per (k = ZEPHYRUM; k < HARENA_PERSONARUM_LOCULI; k++)
    {
        _loculum_legere(p, k, piscina);
    }
    sprintf(via, "%.63s/%s", radix, ULTIMA);
    textus = _textus(via, piscina);
    si (textus)
    {
        integer n = atoi(textus);

        si (n > ZEPHYRUM && n <= (integer)HARENA_PERSONARUM_LOCULI)
        {
            p->ultima = (i32)n - I;
        }
    }
    _numerare(p);
    redde VERUM;
}

i32
harena_personarum_liber (
    constans HarenaPersonae* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_PERSONARUM_LOCULI
        && p->loculi[k].adest; k++)
    {
    }
    redde k;
}

/* quidquid in loculo est in directorium novum; VERUM etiam si nihil */
interior b32
_plagulas_seponere (
    constans HarenaPersonae* p,
                        i32  locus)
{
    character fons[HARENA_PERSONAE_VIA];
    character meta[HARENA_PERSONAE_VIA];
    character a[HARENA_PERSONAE_VIA + XXXII];
    character b[HARENA_PERSONAE_VIA + XXXII];
          b32 parata = FALSUM;
          i32 n;
          i32 k;

    _directorium(p->radix, locus, fons);
    per (k = ZEPHYRUM; k < PLAGULAE; k++)
    {
        sprintf(a, "%s/%s", fons, TITULI[k]);
        si (!filum_existit(a))
        {
            perge;
        }
        si (!parata)
        {
            n = ZEPHYRUM;
            fac
            {
                n++;
                sprintf(meta, "%.63s/seposita-%u", p->radix,
                    (insignatus integer)n);
            } dum (n < SEPOSITA_MAXIMA && filum_directorium_existit(
                meta));
            si (   n >= SEPOSITA_MAXIMA
                || !filum_directorium_creare_cum_parentibus(meta))
            {
                redde FALSUM;
            }
            parata = VERUM;
        }
        sprintf(b, "%s/%s", meta, TITULI[k]);
        si (!filum_movere(a, b))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
harena_personam_nominare (
        HarenaPersonae* p,
                   i32  locus,
                   i32  persona,
    constans character* titulus,
               Piscina* piscina)
{
    HarenaPersonaServata* s;
      HarenaPersonaeViae  viae;
               character  textus[LXIV];

    si (   locus >= HARENA_PERSONARUM_LOCULI || persona >= PERSONAE_LUDI
        || titulus[ZEPHYRUM] == '\0'
        || strlen(titulus) >= HARENA_PERSONAE_NOMEN)
    {
        redde FALSUM;
    }
    s = &p->loculi[locus];
    harena_personae_viae(p->radix, locus, &viae);
    sprintf(textus, "%.15s %.23s\n", persona_ludi(persona)->titulus,
        titulus);
    si (!harena_plagulam_substituere(viae.persona, textus, piscina))
    {
        redde FALSUM;
    }
    s->persona  = persona;
    s->vetus    = FALSUM;
    memmove(s->titulus, titulus, strlen(titulus) + I);
    redde VERUM;
}

b32
harena_personam_creare (
        HarenaPersonae* p,
                   i32  persona,
    constans character* titulus,
                   i32* locus,
               Piscina* piscina)
{
    character via[HARENA_PERSONAE_VIA];
          i32 k = harena_personarum_liber(p);

    si (k >= HARENA_PERSONARUM_LOCULI)
    {
        redde FALSUM;
    }
    _directorium(p->radix, k, via);
    si (   !filum_directorium_creare_cum_parentibus(via)
        || !_plagulas_seponere(p, k)
        || !harena_personam_nominare(p, k, persona, titulus, piscina))
    {
        redde FALSUM;
    }
    p->loculi[k].adest   = VERUM;
    p->loculi[k].gradus  = I;
    p->loculi[k].solum   = ZEPHYRUM;
    p->loculi[k].nummi   = ZEPHYRUM;
    _numerare(p);
    *locus = k;
    redde VERUM;
}

b32
harena_personam_seponere (
    HarenaPersonae* p,
               i32  locus,
           Piscina* piscina)
{
    b32 bene;

    si (   locus >= HARENA_PERSONARUM_LOCULI || !p->loculi[locus].adest)
    {
        redde FALSUM;
    }
    bene = _plagulas_seponere(p, locus);
    _loculum_legere(p, locus, piscina);
    _numerare(p);
    redde bene;
}

vacuum
harena_personam_ultimam_ponere (
    HarenaPersonae* p,
               i32  locus,
           Piscina* piscina)
{
    character via[HARENA_PERSONAE_VIA];
    character textus[XVI];

    p->ultima = locus;
    sprintf(via, "%.63s/%s", p->radix, ULTIMA);
    sprintf(textus, "%u\n", (insignatus integer)(locus + I));
    (vacuum)harena_plagulam_substituere(via, textus, piscina);
}
