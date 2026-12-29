/* bibliotheca_rerum - instrumentum: res extra git (statuae, soni,
 * volumina) contra indicem bibliotheca_rerum.stml. Plerumque per
 * ./tools/bibliotheca_rerum.sh curritur. Nihil scribit.
 *
 * Usus:
 *   bibliotheca_rerum probare    [-radix DIR] [-index P]
 *   bibliotheca_rerum enumerare  [-radix DIR] [-index P] [-genus G]
 *
 *   probare     quae res absit, mutata sit, non inscripta sit
 *   enumerare   TSV: titulus, genus, via integra - ordine indicis
 *   -radix DIR  bibliotheca; aliter RHUBARB_ASSETS, aliter
 *               ../rhubarb-assets
 *   -genus G    persona, res, locus, sonus aut volumen
 *   -index P    ordinarium bibliotheca_rerum.stml
 *
 * Exitus: 0 omnia sana | 1 vitia | 2 nihil iudicatum (usus, index
 * pravus, bibliotheca abest; causa in stderr). */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "bibliotheca_rerum_index.h"
#include "filum.h"
#include "lectiones.h"
#include "piscina.h"
#include "provenientia.h"

#include <stdio.h>
#include <string.h>

/* <aedilis obiectum="build/fabrica/provenientia/bibliotheca_rerum.c"/> */
externus constans ProvenientiaRelatio provenientia_bibliotheca_rerum;

#define C_PARS(c) (integer)(c).mensura, (constans character*)(c).datum

interior s32
_probare (
          constans IndexRerum* index,
    constans BibliothecaRerum* bibliotheca,
                      Piscina* piscina)
{
    chorda  causa;
       Xar* vitia = index_rerum_iudicare(index, bibliotheca->radix,
           piscina, &causa);
       i32 i;

    si (vitia == NIHIL)
    {
        fprintf(stderr, "bibliotheca_rerum: NIHIL IUDICATUM: %.*s\n",
            C_PARS(causa));
        redde II;
    }
    per (i = ZEPHYRUM; i < xar_numerus(vitia); i++)
    {
        constans ResVitium* v = (constans ResVitium*)
            xar_obtinere(vitia, i);

        imprimere("%s\t%.*s\t%.*s\n", res_vitii_titulus(v->genus),
            C_PARS(v->via), C_PARS(v->causa));
    }
    imprimere("bibliotheca_rerum: %s (%s): %u res inscriptae, vitia"
        " %u\n", bibliotheca->radix,
        bibliotheca_rerum_originis_titulus(bibliotheca->origo),
        (insignatus)xar_numerus(index->res),
        (insignatus)xar_numerus(vitia));
    redde xar_numerus(vitia) > ZEPHYRUM ? I : ZEPHYRUM;
}

interior s32
_enumerare (
          constans IndexRerum* index,
    constans BibliothecaRerum* bibliotheca,
           constans character* genus)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(index->res); i++)
    {
        constans ResInscripta* r = (constans ResInscripta*)
            xar_obtinere(index->res, i);

        si (   genus != NIHIL
            && !chorda_aequalis_literis(r->genus, genus))
        {
            perge;
        }
        imprimere("%.*s\t%.*s\t%s/%.*s/%.*s\n", C_PARS(r->titulus),
            C_PARS(r->genus), bibliotheca->radix, C_PARS(r->collectio),
            C_PARS(r->via));
    }
    redde ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    constans character* radix      = NIHIL;
    constans character* via        = "bibliotheca_rerum.stml";
    constans character* genus      = NIHIL;
    constans character* mandatum   = argc > I ? argv[I] : "";
                   b32  probare    = strcmp(mandatum, "probare") == 0;
                   b32  enumerare  = strcmp(mandatum, "enumerare") == 0;
      BibliothecaRerum  bibliotheca;
            IndexRerum* index;
               Piscina* piscina;
                chorda  textus;
                chorda  causa;
                   s32  fructus;
               integer  a;

    si (provenientia_respondere((s32)argc, argv,
            &provenientia_bibliotheca_rerum))
    {
        redde ZEPHYRUM;
    }
    per (a = II; a + I < argc; a += II)
    {
        si (strcmp(argv[a], "-radix") == ZEPHYRUM)
        {
            radix = argv[a + I];
        }
        alioquin si (strcmp(argv[a], "-index") == ZEPHYRUM)
        {
            via = argv[a + I];
        }
        alioquin si (   enumerare
                     && strcmp(argv[a], "-genus") == ZEPHYRUM)
        {
            genus = argv[a + I];
        }
        alioquin
        {
            frange;
        }
    }
    si (a != argc || (!probare && !enumerare))
    {
        fprintf(stderr, "usus: bibliotheca_rerum probare|enumerare"
            " [-radix DIR] [-index PLAGULA] [-genus G]\n");
        redde II;
    }
    si (!bibliotheca_rerum_aperire(&bibliotheca, radix,
            lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL))
    {
        fprintf(stderr, "bibliotheca_rerum: NIHIL IUDICATUM: radix"
            " abest: %s (%s)\n", bibliotheca.radix[ZEPHYRUM]
                ? bibliotheca.radix : BIBLIOTHECA_RERUM_VICINA,
            bibliotheca_rerum_originis_titulus(bibliotheca.origo));
        redde II;
    }
    piscina  = piscina_generare_dynamicum("bibliotheca_rerum", 1048576);
    textus   = filum_legere_totum(via, piscina);
    index    = index_rerum_legere(textus, piscina, &causa);
    si (index == NIHIL)
    {
        fprintf(stderr, "bibliotheca_rerum: NIHIL IUDICATUM: %s:"
            " %.*s\n", via, C_PARS(causa));
        piscina_destruere(piscina);
        redde II;
    }
    fructus = probare ? _probare(index, &bibliotheca, piscina)
        : _enumerare(index, &bibliotheca, genus);
    piscina_destruere(piscina);
    redde fructus;
}
