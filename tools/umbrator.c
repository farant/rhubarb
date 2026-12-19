/* umbrator - instrumentum linguae umbratorum
 * (project-specs/umbrator-spec.md V, VI). Logica in umbrator/fontes;
 * hic argumenta et effusio sola.
 *
 * Usus:
 *
 *   umbrator proba VIA...
 *   umbrator hlsl VIA
 *   umbrator metal VIA
 *   umbrator generare -caput VIA.h -corpus VIA.c OPUS...
 *
 * proba: quamque plagulam (cum inclusis ex directorio eius) iudicat.
 * Culpae in stderr:
 *
 *   plagula:linea:columna: nuntius [codex]
 *   <linea fontis>
 *   <signa ^ sub lexemate>
 *
 * hlsl, metal: plagulam iudicat et textum HLSL aut Metal in stdout
 * scribit.
 *
 * generare: OPUS est TITULUS=VIA aut TITULUS=VIA:VERTEX:PIXELUM
 * (nomina introituum; ordinaria 'vertices' et 'pixela'). Quodque
 * opus iudicatur et in HLSL et Metal vertitur; deinde caput et corpus C
 * scribuntur (umbrator_c.h). Culpa ulla: NIHIL scribitur.
 *
 * Exitus: 0 bene | 1 culpae in fontibus | 2 usus aut plagula legi aut
 * scribi non potuit
 */

/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/umbrator.c"/> */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "xar.h"
#include "umbrator_iudex.h"
#include "umbrator_fontes.h"
#include "umbrator_hlsl.h"
#include "umbrator_metal.h"
#include "umbrator_c.h"
#include "provenientia.h"
#include <stdio.h>
#include <string.h>

#define OPERA_MAXIMA LXIV

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: umbrator proba VIA...\n"
        "      umbrator hlsl VIA\n"
        "      umbrator metal VIA\n"
        "      umbrator generare -caput VIA.h -corpus VIA.c"
        " TITULUS=VIA[:VERTEX:PIXELUM]...\n");
    redde II;
}

/* culpas iudicii in stderr; reddit numerum */
interior i32
culpas_imprimere (
    constans UmbratorIudicium* x)
{
    i32 m = xar_numerus(x->culpae);
    i32 k;

    per (k = ZEPHYRUM; k < m; k++)
    {
          UmbratorCulpa* c = (UmbratorCulpa*)xar_obtinere(x->culpae, k);
        UmbratorPlagula* p = c->plagula >= ZEPHYRUM
            ? (UmbratorPlagula*)xar_obtinere_s(x->plagulae, c->plagula)
            : NIHIL;
                    s32 a;
                    s32 b;
                    i32 j;

        si (p == NIHIL || c->offset < ZEPHYRUM)
        {
            fprintf(stderr, "umbrator: %s [%s]\n",
                umbrator_culpa_nuntius(c->codex),
                umbrator_culpa_titulus(c->codex));
            perge;
        }
        fprintf(stderr, "%.*s:%u:%u: %s [%s]\n",
            (integer)p->via.mensura,
            (constans character*)p->via.datum, c->linea, c->columna,
            umbrator_culpa_nuntius(c->codex),
            umbrator_culpa_titulus(c->codex));
        /* linea fontis et signa sub lexemate */
        a = c->offset > p->mensura ? p->mensura : c->offset;
        b = a;
        dum (a > ZEPHYRUM && p->textus[a - I] != '\n')
        {
            a--;
        }
        dum (   b < p->mensura && p->textus[b] != '\n'
             && p->textus[b] != '\r')
        {
            b++;
        }
        fprintf(stderr, "    %.*s\n    ", (integer)(b - a), p->textus
            + a);
        per (j = ZEPHYRUM; j < (i32)(c->offset - a); j++)
        {
            fputc(p->textus[a + (s32)j] == '\t' ? '\t' : ' ', stderr);
        }
        per (j = ZEPHYRUM; j < (c->mensura > ZEPHYRUM ? c->mensura : I)
             && c->offset + (s32)j < b; j++)
        {
            fputc('^', stderr);
        }
        fputc('\n', stderr);
    }
    redde m;
}

/* plagulam cum inclusis legit et iudicat; NIHIL = legi non potuit
 * (nuntius iam scriptus) */
interior UmbratorIudicium*
iudicare (
               Piscina* piscina,
    constans character* via)
{
      UmbratorFontes* fontes =
          (UmbratorFontes*)piscina_allocare(piscina,
          magnitudo(UmbratorFontes));
    UmbratorIudicium* x;

    si (   fontes == NIHIL
        || !umbrator_fontes_legere(piscina, via, fontes))
    {
        fprintf(stderr, "umbrator: %s legi non potest\n", via);
        redde NIHIL;
    }
    x = umbrator_iudicare(piscina, fontes->fontes, fontes->numerus,
        fontes->radix);
    si (x == NIHIL)
    {
        fprintf(stderr, "umbrator: %s: memoria deficit\n", via);
    }
    redde x;
}

interior s32
probare (
        Piscina*  piscina,
        integer   argc,
      character** argv)
{
    integer k;
        s32 r = ZEPHYRUM;

    si (argc < III)
    {
        redde usum_imprimere();
    }
    per (k = II; k < argc; k++)
    {
        UmbratorIudicium* x = iudicare(piscina, argv[k]);

        si (x == NIHIL)
        {
            redde II;
        }
        si (culpas_imprimere(x) > ZEPHYRUM)
        {
            r = I;
        }
        alioquin
        {
            imprimere("%s: sana (functiones %u)\n", argv[k],
                xar_numerus(x->functiones));
        }
    }
    redde r;
}

interior s32
textum_scribere (
        Piscina*  piscina,
        integer   argc,
      character** argv,
            b32   metal)
{
    UmbratorIudicium* x;
              chorda  textus;

    si (argc != III)
    {
        redde usum_imprimere();
    }
    x = iudicare(piscina, argv[II]);
    si (x == NIHIL)
    {
        redde II;
    }
    si (culpas_imprimere(x) > ZEPHYRUM)
    {
        redde I;
    }
    textus = metal ? umbrator_metal_scribere(piscina, x)
        : umbrator_hlsl_scribere(piscina, x);
    si (textus.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "umbrator: %s: emissio defecit\n", argv[II]);
        redde II;
    }
    imprimere("%.*s", (integer)textus.mensura,
        (constans character*)textus.datum);
    redde ZEPHYRUM;
}

/* nomen plagulae sine directorio */
interior constans character*
titulus_plagulae (
    constans character* via)
{
    constans character* t = via;
    constans character* p;

    per (p = via; *p != '\0'; p++)
    {
        si (*p == '/' || *p == '\\')
        {
            t = p + I;
        }
    }
    redde t;
}

interior s32
generare (
        Piscina*  piscina,
        integer   argc,
      character** argv)
{
          UmbratorOpus  opera[OPERA_MAXIMA];
    constans character* caput   = NIHIL;
    constans character* corpus  = NIHIL;
                chorda  textus;
                   i32  numerus  = ZEPHYRUM;
                   s32  r        = ZEPHYRUM;
               integer  k;

    per (k = II; k < argc; k++)
    {
        character* aequale;
        character* via;
        character* vertex;
        character* pixelum = NIHIL;

        si (strcmp(argv[k], "-caput") == ZEPHYRUM && k + I < argc)
        {
            caput = argv[++k];
            perge;
        }
        si (strcmp(argv[k], "-corpus") == ZEPHYRUM && k + I < argc)
        {
            corpus = argv[++k];
            perge;
        }
        aequale = strchr(argv[k], '=');
        si (aequale == NIHIL || numerus >= (i32)OPERA_MAXIMA)
        {
            redde usum_imprimere();
        }
        *aequale  = '\0';
        via       = aequale + I;
        /* ':' post litteram discum (C:\...) nomen introitus non est:
         * a positione II quaeritur */
        vertex = strlen(via) > II ? strchr(via + II, ':') : NIHIL;
        si (vertex != NIHIL)
        {
            *vertex++  = '\0';
            pixelum    = strchr(vertex, ':');
            si (pixelum == NIHIL)
            {
                redde usum_imprimere();
            }
            *pixelum++ = '\0';
        }
        opera[numerus].titulus = argv[k];
        opera[numerus].vertex = vertex != NIHIL ? vertex : "vertices";
        opera[numerus].pixelum = pixelum != NIHIL ? pixelum : "pixela";
        opera[numerus].iudicium = iudicare(piscina, via);
        si (opera[numerus].iudicium == NIHIL)
        {
            redde II;
        }
        si (culpas_imprimere(opera[numerus].iudicium) > ZEPHYRUM)
        {
            r = I;
            numerus++;
            perge;
        }
        si (   umbrator_c_introitus(opera[numerus].iudicium,
                    opera[numerus].vertex, (i32)UMBRATOR_GRADUS_VERTEX)
                == NIHIL
            || umbrator_c_introitus(opera[numerus].iudicium,
                    opera[numerus].pixelum,
                    (i32)UMBRATOR_GRADUS_PIXELUM)
                == NIHIL)
        {
            fprintf(stderr, "umbrator: %s: introitus '%s' (vertex) aut "
                "'%s' (pixelum) in %s deest\n", opera[numerus].titulus,
                opera[numerus].vertex, opera[numerus].pixelum, via);
            r = I;
        }
        opera[numerus].hlsl = umbrator_hlsl_scribere(piscina,
            opera[numerus].iudicium);
        opera[numerus].metal = umbrator_metal_scribere(piscina,
            opera[numerus].iudicium);
        numerus++;
    }
    si (caput == NIHIL || corpus == NIHIL || numerus == ZEPHYRUM)
    {
        redde usum_imprimere();
    }
    si (r != ZEPHYRUM)
    {
        redde r;
    }
    textus = umbrator_c_caput_scribere(piscina, opera, numerus,
        titulus_plagulae(caput));
    si (textus.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "umbrator: caput recusatum (titulus operis "
            "pravus aut bis datus?)\n");
        redde II;
    }
    si (!filum_scribere(caput, textus))
    {
        fprintf(stderr, "umbrator: %s scribi non potest\n", caput);
        redde II;
    }
    textus = umbrator_c_corpus_scribere(piscina, opera, numerus,
        titulus_plagulae(corpus), titulus_plagulae(caput));
    si (textus.mensura == ZEPHYRUM || !filum_scribere(corpus, textus))
    {
        fprintf(stderr, "umbrator: %s scribi non potest\n", corpus);
        redde II;
    }
    imprimere("umbrator: %u umbratores -> %s, %s\n", numerus, caput,
        corpus);
    redde ZEPHYRUM;
}

externus constans ProvenientiaRelatio provenientia_umbrator;

s32
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina;
        s32  r;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_umbrator))
    {
        redde ZEPHYRUM;
    }
    si (argc < II)
    {
        redde usum_imprimere();
    }
    piscina = piscina_generare_dynamicum("umbrator", 1 << 20);
    si (piscina == NIHIL)
    {
        redde II;
    }
    si (strcmp(argv[I], "proba") == ZEPHYRUM)
    {
        r = probare(piscina, argc, argv);
    }
    alioquin si (strcmp(argv[I], "hlsl") == ZEPHYRUM)
    {
        r = textum_scribere(piscina, argc, argv, FALSUM);
    }
    alioquin si (strcmp(argv[I], "metal") == ZEPHYRUM)
    {
        r = textum_scribere(piscina, argc, argv, VERUM);
    }
    alioquin si (strcmp(argv[I], "generare") == ZEPHYRUM)
    {
        r = generare(piscina, argc, argv);
    }
    alioquin
    {
        r = usum_imprimere();
    }
    piscina_destruere(piscina);
    redde r;
}
