/* genitor_electa.c - vide genitor_electa.h */
#include "genitor_electa.h"
#include "filum.h"
#include "iter_directoria.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA      CCLVI
#define PLAGULA_MAXIMA  (VIII * MXXIV)
#define PISCINA_LECTIO  (IV * MXXIV * MXXIV)

b32
genitor_electa_clavis_licita (
    constans character* clavis)
{
    i32 k;

    si (!clavis || !clavis[ZEPHYRUM])
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; clavis[k]; k++)
    {
        character littera = clavis[k];

        si (   k >= GENITOR_ELECTA_CLAVIS - I
            || !(   (littera >= 'a' && littera <= 'z')
                 || (littera >= '0' && littera <= '9')
                 || littera == '_' || littera == '-'))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* via directorii electorum; FALSUM si nimis longa */
interior b32
_directorium (
    constans character* radix,
      constans Genitor* g,
             character* via)
{
    constans character* titulus;

    radix = radix ? radix : GENITOR_ELECTA_RADIX;
    si (!g)
    {
        redde FALSUM;
    }
    /* genitores familiae electa COMMUNIA habent, sub titulo
     * familiae: electum unum petram omni genitori eius describit */
    titulus = g->familia ? g->familia->titulus : g->titulus;
    si (strlen(radix) + strlen(titulus) + LXXX > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%s/electa", radix, titulus);
    redde VERUM;
}

i32
genitor_electa_enumerare (
         constans Genitores* genitores,
         constans character* radix,
           constans Genitor* g,
     GenitorElectaIntroitus* introitus,
                        i32  capacitas)
{
                 Piscina* piscina;
     DirectoriumIterator* iter;
    DirectoriumIntroitus* lectus;
               character  directorium[VIA_MAXIMA];
                     i32  numerus = ZEPHYRUM;
                     i32  k;
                     i32  j;

    si (!introitus || !_directorium(radix, g, directorium))
    {
        redde ZEPHYRUM;
    }
    piscina = piscina_generare_dynamicum("genitor_electa",
        (memoriae_index)PISCINA_LECTIO);
    si (!piscina)
    {
        redde ZEPHYRUM;
    }
    iter = directorium_iterator_aperire(directorium, piscina);
    dum (   iter && (lectus = directorium_iterator_proximum(iter))
        != NIHIL)
    {
        chorda t = lectus->titulus;

        si (   numerus >= capacitas
            || lectus->genus != INTROITUS_FILUM
            || t.mensura < VI
            || t.mensura - V >= GENITOR_ELECTA_CLAVIS
            || memcmp(t.datum + t.mensura - V, ".stml", V) != ZEPHYRUM)
        {
            perge;
        }
        memset(&introitus[numerus], ZEPHYRUM,
            magnitudo(introitus[numerus]));
        memcpy(introitus[numerus].clavis, t.datum,
            (memoriae_index)(t.mensura - V));
        si (genitor_electa_clavis_licita(introitus[numerus].clavis))
        {
            numerus++;
        }
    }
    si (iter)
    {
        directorium_iterator_claudere(iter);
    }
    piscina_destruere(piscina);
    /* ordo stabilis (iterator ordinem non promittit) */
    per (k = I; k < numerus; k++)
    {
        per (j = k; j > ZEPHYRUM && strcmp(introitus[j - I].clavis,
            introitus[j].clavis) > ZEPHYRUM; j--)
        {
            GenitorElectaIntroitus alter = introitus[j];

            introitus[j]      = introitus[j - I];
            introitus[j - I]  = alter;
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        GenitorElectum e;

        introitus[k].valet = genitor_electa_legere(genitores, radix, g,
            introitus[k].clavis, &e, NIHIL);
        si (introitus[k].valet)
        {
            strcpy(introitus[k].titulus, e.titulus);
        }
    }
    redde numerus;
}

b32
genitor_electa_legere (
    constans Genitores* genitores,
    constans character* radix,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e,
             character* causa)
{
      Piscina* piscina;
    character  via[VIA_MAXIMA + GENITOR_ELECTA_CLAVIS];
    character  propria[GENITOR_LECTIO_CAUSA];
          b32  bene;

    causa            = causa ? causa : propria;
    causa[ZEPHYRUM]  = '\0';
    si (!e)
    {
        redde FALSUM;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    si (   !genitor_electa_clavis_licita(clavis)
        || !_directorium(radix, g, via))
    {
        sprintf(causa, "favourite name not allowed: '%.40s'",
            clavis ? clavis : "");
        redde FALSUM;
    }
    strcat(via, "/");
    strcat(via, clavis);
    strcat(via, ".stml");
    si (!filum_existit(via))
    {
        sprintf(causa, "no such favourite: '%.40s'", clavis);
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("genitor_electa",
        (memoriae_index)PISCINA_LECTIO);
    si (!piscina)
    {
        sprintf(causa, "no memory");
        redde FALSUM;
    }
    bene = genitor_electum_legere(genitores,
        filum_legere_totum(via, piscina),
        piscina, e, causa);
    piscina_destruere(piscina);
    si (   bene && e->genitor != g && g->familia
        && e->genitor->familia == g->familia)
    {
        /* electum genitoris fratris: parametra familiae sumuntur,
         * propria huius genitoris ordinaria manent */
        GenitorPetitio petitio;
                   i32 k;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen = e->petitio.semen;
        per (k = ZEPHYRUM; k < GENITOR_PARAMETRA_MAXIMA; k++)
        {
            si (k < g->familia->parametrorum)
            {
                petitio.valores[k] = e->petitio.valores[k];
            }
            alioquin
            {
                e->dispersiones[k] = 0.0f;
            }
        }
        e->petitio = petitio;
        e->genitor = g;
    }
    si (bene && e->genitor != g)
    {
        sprintf(causa, "favourite '%.40s' belongs to generator '%.40s'",
            clavis, e->genitor->titulus);
        bene = FALSUM;
    }
    redde bene;
}

b32
genitor_electa_servare (
    constans character* radix,
        GenitorElectum* e,
             character* clavis)
{
    character directorium[VIA_MAXIMA];
    character via[VIA_MAXIMA + GENITOR_ELECTA_CLAVIS];
    character textus[PLAGULA_MAXIMA];
    character electa[GENITOR_ELECTA_CLAVIS];
          i32 n;

    si (clavis)
    {
        clavis[ZEPHYRUM] = '\0';
    }
    si (   !e || !e->genitor
        || !_directorium(radix, e->genitor, directorium)
        || !filum_directorium_creare_cum_parentibus(directorium))
    {
        redde FALSUM;
    }
    per (n = I; n < M; n++)
    {
        sprintf(electa, "electum_%03d", (integer)n);
        sprintf(via, "%s/%s.stml", directorium, electa);
        si (!filum_existit(via))
        {
            frange;
        }
    }
    si (n >= M)
    {
        redde FALSUM;
    }
    si (!e->titulus[ZEPHYRUM])
    {
        sprintf(e->titulus, "favourite %d", (integer)n);
    }
    si (   genitor_electum_scribere(e, textus, PLAGULA_MAXIMA)
            == ZEPHYRUM
        || !filum_scribere_literis(via, textus))
    {
        redde FALSUM;
    }
    si (clavis)
    {
        strcpy(clavis, electa);
    }
    redde VERUM;
}

b32
genitor_electa_quaerere (
                vacuum* ctx,
    constans Genitores* genitores,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e)
{
    redde genitor_electa_legere(genitores,
        (constans character*)ctx, g, clavis, e,
        NIHIL);
}
