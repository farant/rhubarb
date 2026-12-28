/* hypogeum.c - bin/hypogeum: solum subterraneum (hypogeum.h) ut mappa
 * literis picta
 *
 * Usus: hypogeum [-semen N] [-castellum X Z] [-profunditas N]
 *                [-descensus N] [-loca] [-mensura N]
 *
 *   -descensus  quotiens lusores descenderint (ordinarie I)
 *   -loca       locum incolae cuiusque quoque enumerare
 *   -mensura    N sola a semine dato struere et conatus numerare;
 *               nulla mappa
 *
 * In mappa: ### porta, hiatus ostium; Nf fungi, (-N) quot uni
 * lusori desint, Nl limi.
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: ./tools/hypogeum_struere.sh; in Windows
 * ./tools/windows/instrumentum_struere.sh hypogeum */
/* <aedilis obiectum="build/fabrica/provenientia/hypogeum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "hypogeum.h"
#include "piscina.h"
#include "provenientia.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_hypogeum;

nomen structura {
    s32 semen;
    s32 castellum_x;
    s32 castellum_z;
    s32 profunditas;
    s32 descensus;
    s32 mensura;
    b32 loca;
} Optiones;

interior integer
_usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: bin/hypogeum [optiones]\n"
        "  -semen N            semen insulae (ordinarie 1)\n"
        "  -castellum X Z      quadrum castelli (ordinarie 0 0)\n"
        "  -profunditas N      ab 1 (ordinarie 1)\n"
        "  -descensus N        quotiens descensum sit (ordinarie 1)\n"
        "  -loca               locum incolae cuiusque enumerare\n"
        "  -mensura N          N sola struere, conatus numerare\n");
    redde II;
}

interior b32
_numerum_legere (
    constans character* textus,
                   s32* valor)
{
     character* finis;
        longus  n;

    si (!textus)
    {
        redde FALSUM;
    }
    errno  = ZEPHYRUM;
    n      = strtol(textus, &finis, X);
    si (   finis  == textus
        || *finis != '\0'
        || errno  != ZEPHYRUM
        || n > INT_MAX
        || n < INT_MIN)
    {
        redde FALSUM;
    }
    *valor = (s32)n;
    redde VERUM;
}

/* argv NIHIL finitur: _numerum_legere finem ipsum recusat */
interior b32
_optiones_legere (
     character** argv,
      Optiones*  o)
{
    s32 k = I;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->semen        = I;
    o->profunditas  = I;
    o->descensus    = I;
    dum (argv[k])
    {
        constans character* titulus  = argv[k++];
                       s32* locus    = NIHIL;

        si (strcmp(titulus, "-loca") == ZEPHYRUM)
        {
            o->loca = VERUM;
            perge;
        }
        si (strcmp(titulus, "-castellum") == ZEPHYRUM)
        {
            si (!_numerum_legere(argv[k], &o->castellum_x))
            {
                redde FALSUM;
            }
            k++;
            locus = &o->castellum_z;
        }
        si (strcmp(titulus, "-semen") == ZEPHYRUM)
        {
            locus = &o->semen;
        }
        si (strcmp(titulus, "-profunditas") == ZEPHYRUM)
        {
            locus = &o->profunditas;
        }
        si (strcmp(titulus, "-descensus") == ZEPHYRUM)
        {
            locus = &o->descensus;
        }
        si (strcmp(titulus, "-mensura") == ZEPHYRUM)
        {
            locus = &o->mensura;
        }
        si (!locus || !_numerum_legere(argv[k], locus))
        {
            redde FALSUM;
        }
        k++;
    }
    redde o->mensura >= ZEPHYRUM;
}

interior integer
_metiri (
    constans Optiones* o)
{
       HypogeumMores mores = hypogeum_mores_ordinarii();
     HypogeumIncolae incolae;
            Hypogeum solum;
      HypogeumVitium vitium;
                 s64 summa_conatuum  = ZEPHYRUM;
                 s32 maximus         = ZEPHYRUM;
                 s32 incolarum       = ZEPHYRUM;
                 s32 k;

    per (k = ZEPHYRUM; k < o->mensura; k++)
    {
        si (   !hypogeum_struere((s64)o->semen + k, o->castellum_x,
                o->castellum_z, o->profunditas, &solum, &vitium)
            || !hypogeum_incolas_distribuere(&solum, &mores,
                o->descensus, &incolae, &vitium))
        {
            fprintf(stderr, "hypogeum: solum %d: %s\n", k,
                hypogeum_vitium_textus(vitium));
            redde I;
        }
        summa_conatuum += solum.conatus;
        si (solum.conatus > maximus)      maximus = solum.conatus;
        si (incolae.conatus > incolarum)  incolarum = incolae.conatus;
    }
    imprimere("sola %d; conatus: maximus %d, centum sola %d; conatus "
        "incolarum maximus %d\n", o->mensura, maximus,
        (s32)(summa_conatuum * C / (o->mensura > ZEPHYRUM
            ? o->mensura : I)), incolarum);
    redde ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
      HypogeumMores  mores = hypogeum_mores_ordinarii();
    HypogeumIncolae  incolae;
           Hypogeum  solum;
     HypogeumVitium  vitium;
           Optiones  o;
             chorda  mappa;
            Piscina* piscina;
                s32  k;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_hypogeum))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argv, &o))
    {
        redde _usum_imprimere();
    }
    si (o.mensura > ZEPHYRUM)
    {
        redde _metiri(&o);
    }
    si (   !hypogeum_struere(o.semen, o.castellum_x, o.castellum_z,
            o.profunditas, &solum, &vitium)
        || !hypogeum_incolas_distribuere(&solum, &mores, o.descensus,
            &incolae, &vitium))
    {
        fprintf(stderr, "hypogeum: %s\n",
            hypogeum_vitium_textus(vitium));
        redde I;
    }
    piscina = piscina_generare_dynamicum("hypogeum", XVI * M);
    si (!piscina)
    {
        redde I;
    }
    mappa = hypogeum_mappam_scribere(&solum, &incolae, piscina);
    imprimere("%.*s", (integer)mappa.mensura,
        (constans character*)mappa.datum);
    per (k = ZEPHYRUM; o.loca && k < incolae.numerus; k++)
    {
        constans HypogeumIncola* i = &incolae.incolae[k];

        imprimere("  %d %s (%d, %d)%s%s%s\n", i->cubiculum,
            i->genus == HYPOGEUM_LIMUS ? "limus" : "fungus",
            i->x, i->z, i->duorum ? " duorum" : "",
            i->remedia[ZEPHYRUM] ? " remedium" : "",
            i->remedia[I] ? " remedium alterum" : "");
    }
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
