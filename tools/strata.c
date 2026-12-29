/* strata - instrumentum: strata machinae ludorum iudicat (strata.stml,
 * lib/strata.c). Plerumque per ./tools/strata.sh curritur.
 *
 * Usus:
 *   strata [-radix DIR] [-machina]
 *
 *   -radix DIR   arbor (ordinarium: directorium praesens)
 *   -machina     TSV: VITIUM genus via linea causa; EXCEPTIO ex ad
 *                gradus usus causa; SUMMA moduli plagulae inclusiones
 *                exceptiones vitia
 *
 * Exitus: 0 strata servantur | 1 vitia | 2 nihil iudicatum (usus,
 * declaratio prava, arbor illegibilis; causa in stderr). */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "provenientia.h"
#include "unitates_arboris.h"
#include "strata.h"

#include <stdio.h>
#include <string.h>

/* <aedilis obiectum="build/fabrica/provenientia/strata.c"/> */
externus constans ProvenientiaRelatio provenientia_strata;

/* chorda in '%.*s' */
#define C_PARS(c) (integer)(c).mensura, (constans character*)(c).datum

interior vacuum
_vitium_imprimere (
    constans StrataVitium* v,
                      b32  machina)
{
    si (machina)
    {
        imprimere("VITIUM\t%s\t%.*s\t%u\t%.*s\n",
            strata_vitii_titulus(v->genus), C_PARS(v->via),
            (insignatus)v->linea, C_PARS(v->causa));
        redde;
    }
    imprimere("%.*s:%u: [%s] %.*s\n", C_PARS(v->via),
        (insignatus)v->linea, strata_vitii_titulus(v->genus),
        C_PARS(v->causa));
}

interior vacuum
_exceptionem_imprimere (
    constans StrataExceptio* e,
                        b32  machina)
{
    si (machina)
    {
        imprimere("EXCEPTIO\t%.*s\t%.*s\t%.*s\t%u\t%.*s\n",
            C_PARS(e->ex), C_PARS(e->ad), C_PARS(e->gradus),
            (insignatus)e->usus, C_PARS(e->causa));
        redde;
    }
    imprimere("  exceptio: %.*s -> %.*s (gradus %.*s): %.*s\n",
        C_PARS(e->ex), C_PARS(e->ad), C_PARS(e->gradus),
        C_PARS(e->causa));
}

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* radix    = NIHIL;
                   b32  machina  = FALSUM;
               Piscina* piscina;
        StrataIudicium* iudicium;
                chorda  causa;
                   i32  vitia;
                   i32  k;
               integer  a;

    si (provenientia_respondere((s32)argc, argv, &provenientia_strata))
    {
        redde ZEPHYRUM;
    }
    per (a = I; a < argc; a++)
    {
        si (strcmp(argv[a], "-machina") == ZEPHYRUM)
        {
            machina = VERUM;
        }
        alioquin si (   strcmp(argv[a], "-radix") == ZEPHYRUM
                     && a + I < argc)
        {
            radix = argv[++a];
        }
        alioquin
        {
            fprintf(stderr, "usus: strata [-radix DIR] [-machina]\n");
            redde II;
        }
    }
    piscina   = piscina_generare_dynamicum("strata", 4194304);
    iudicium  = strata_iudicare(unitates_sutura_arboris(radix, piscina),
        STRATA_DECLARATIO, piscina, &causa);
    si (iudicium == NIHIL)
    {
        fprintf(stderr, "strata: NIHIL IUDICATUM\n%.*s\n",
            C_PARS(causa));
        piscina_destruere(piscina);
        redde II;
    }
    vitia = xar_numerus(iudicium->vitia);
    per (k = ZEPHYRUM; k < vitia; k++)
    {
        _vitium_imprimere((constans StrataVitium*)xar_obtinere(
            iudicium->vitia, k), machina);
    }
    per (k = ZEPHYRUM; k < xar_numerus(iudicium->exceptiones); k++)
    {
        _exceptionem_imprimere((constans StrataExceptio*)xar_obtinere(
            iudicium->exceptiones, k), machina);
    }
    imprimere(machina ? "SUMMA\t%u\t%u\t%u\t%u\t%u\n"
        : "strata: %u moduli, %u plagulae, %u inclusiones; exceptiones"
            " %u, vitia %u\n",
        (insignatus)iudicium->moduli, (insignatus)iudicium->plagulae,
        (insignatus)iudicium->inclusiones,
        (insignatus)xar_numerus(iudicium->exceptiones),
        (insignatus)vitia);
    piscina_destruere(piscina);
    redde vitia > ZEPHYRUM ? I : ZEPHYRUM;
}
