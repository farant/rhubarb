/* bibliotheca_rerum.c - ubi plagula rei sit; caput
 * include/bibliotheca_rerum.h
 */
#include "bibliotheca_rerum.h"
#include "filum.h"

#include <string.h>

interior b32
_data_est (
    constans character* via)
{
    redde via != NIHIL && via[ZEPHYRUM] != '\0';
}

/* partes per '/' iunctas; FALSUM (exitus "") si non capit */
interior b32
_iungere (
    constans character* a,
    constans character* b,
    constans character* c,
             character* exitus,
                   i32  mensura)
{
    memoriae_index na = strlen(a);
    memoriae_index nb = strlen(b);
    memoriae_index nc = strlen(c);

    si (mensura > ZEPHYRUM)
    {
        exitus[ZEPHYRUM] = '\0';
    }
    /* singulatim: summa ipsa non excedat */
    si (   na >= (memoriae_index)mensura
        || nb >= (memoriae_index)mensura
        || nc >= (memoriae_index)mensura
        || na + nb + nc + III > (memoriae_index)mensura)
    {
        redde FALSUM;
    }
    memcpy(exitus, a, na);
    exitus[na] = '/';
    memcpy(exitus + na + I, b, nb);
    exitus[na + I + nb] = '/';
    memcpy(exitus + na + II + nb, c, nc + I);
    redde VERUM;
}

b32
bibliotheca_rerum_aperire (
      BibliothecaRerum* bibliotheca,
    constans character* optio,
    constans character* ambitus,
    constans character* vicina)
{
    constans character* electa;
        memoriae_index  n;

    memset(bibliotheca, ZEPHYRUM, magnitudo(*bibliotheca));
    si (!_data_est(vicina))
    {
        vicina = BIBLIOTHECA_RERUM_VICINA;
    }
    si (_data_est(optio))
    {
        electa              = optio;
        bibliotheca->origo  = BIBLIOTHECA_RERUM_OPTIO;
    }
    alioquin si (_data_est(ambitus))
    {
        electa              = ambitus;
        bibliotheca->origo  = BIBLIOTHECA_RERUM_EX_AMBITU;
    }
    alioquin si (filum_directorium_existit(vicina))
    {
        electa              = vicina;
        bibliotheca->origo  = BIBLIOTHECA_RERUM_IUXTA;
    }
    alioquin
    {
        redde FALSUM;
    }
    n = strlen(electa);
    si (n >= magnitudo(bibliotheca->radix))
    {
        redde FALSUM;
    }
    memcpy(bibliotheca->radix, electa, n + I);
    /* virgula finalis: Windows directorium "x/" recusat */
    dum (   n > I && (   bibliotheca->radix[n - I] == '/'
                   || bibliotheca->radix[n - I] == '\\'))
    {
        si (bibliotheca->radix[n - II] == ':')
        {
            frange;     /* "D:/" radix disci est */
        }
        n--;
        bibliotheca->radix[n] = '\0';
    }
    bibliotheca->adest = filum_directorium_existit(bibliotheca->radix);
    redde bibliotheca->adest;
}

b32
bibliotheca_rerum_invenire (
    constans BibliothecaRerum* bibliotheca,
           constans character* collectio,
           constans character* via,
           constans character* vetus,
                    character* exitus,
                          i32  mensura)
{
    character locus[BIBLIOTHECA_RERUM_VIA_MAXIMA];
          b32 structa;

    si (mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    exitus[ZEPHYRUM]  = '\0';
    structa           = bibliotheca->origo != BIBLIOTHECA_RERUM_NULLA
        && _iungere(bibliotheca->radix, collectio, via, locus,
            (i32)magnitudo(locus))
        && strlen(locus) < (memoriae_index)mensura;
    si (structa)
    {
        memcpy(exitus, locus, strlen(locus) + I);
        si (bibliotheca->adest && filum_existit(locus))
        {
            redde VERUM;
        }
    }
    si (   _data_est(vetus)
        && strlen(vetus) < (memoriae_index)mensura)
    {
        b32 adest = filum_existit(vetus);

        si (adest || !structa)
        {
            memcpy(exitus, vetus, strlen(vetus) + I);
        }
        redde adest;
    }
    redde FALSUM;
}

constans character*
bibliotheca_rerum_originis_titulus (
    BibliothecaRerumOrigo origo)
{
    commutatio (origo)
    {
        casus BIBLIOTHECA_RERUM_OPTIO:
            redde "optio";
        casus BIBLIOTHECA_RERUM_EX_AMBITU:
            redde "ambitus";
        casus BIBLIOTHECA_RERUM_IUXTA:
            redde "vicina";
        casus BIBLIOTHECA_RERUM_NULLA:
        ordinarius:
            redde "nulla";
    }
}
