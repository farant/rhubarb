/* tools/motus_inspector.c - MOTUS INSPICERE: quid in motibus figurae
 * fractum sit, et charta in qua homo eos ab omni latere spectat
 *
 * Usus: vide _usus. Exitus: 0 sine vitiis | 1 vitia, 2 usus */

#include "latina.h"
#include "chorda.h"
#include "filum.h"
#include "motus_acta.h"
#include "motus_charta.h"
#include "motus_figurae.h"
#include "gressus.h"
#include "imago_png.h"
#include "motus_iudex.h"
#include "motus_tabula.h"
#include "pendula.h"
#include "piscina.h"
#include "sceletus.h"
#include "statua_glb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VITIA_MAXIMA  CXXVIII
#define EXEMPLAR      "tools/motus_charta.html"
#define TABULAE_MOTUS XII     /* motus in pictura una */

nomen structura {
    constans character* figura;
    constans character* exemplar;
    constans character* cyclus;
                   b32  tabellae;
    constans character* charta;
                   f32  gressus;    /* > 0: celeritas gressus geniti */
    constans character* tabula;
                   b32  quadratim;
} Optiones;

interior integer
_usus (vacuum)
{
                   i32  k;
    constans character* t;

    fprintf(stderr,
        "usage: motus_inspector FIGURE|FILE.glb [-cyclus NAME] [-tsv]\n"
        "                                 [-quadra] [-charta OUT.html]\n"
        "                                 [-tabula OUT.png]\n"
        "Checks every animation of a two-legged figure.\n"
        "  -cyclus NAME  only animations whose name contains NAME\n"
        "  -gressus V    instead: the walk or run of gressus.h at\n"
        "                V units per second\n"
        "  -tsv          figure, animation, kind, part, value\n"
        "  -charta OUT   one HTML page to watch the figure from all"
        " sides\n"
        "  -tabula OUT   PNG, two rows per animation: side, front,\n"
        "                time runs to the right; red frame: a finding\n"
        "  -quadra       feet and legs at every frame, as text\n"
        "figures:");
    per (k = ZEPHYRUM; (t = motus_figurae_titulus(k)) != NIHIL; k++)
    {
        fprintf(stderr, " %s", t);
    }
    fprintf(stderr, "\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-tsv") == ZEPHYRUM)
        {
            o->tabellae = VERUM;
        }
        alioquin si (strcmp(argv[k], "-quadra") == ZEPHYRUM)
        {
            o->quadratim = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-cyclus") == ZEPHYRUM && k + I
                     < argc)
        {
            o->cyclus = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-gressus") == ZEPHYRUM && k
                     + I < argc)
        {
            o->gressus = (f32)atof(argv[++k]);
        }
        alioquin si (   strcmp(argv[k], "-tabula") == ZEPHYRUM && k + I
                     < argc)
        {
            o->tabula = argv[++k];
        }
        alioquin si (   strcmp(argv[k], "-charta") == ZEPHYRUM && k + I
                     < argc)
        {
            o->charta = argv[++k];
        }
        alioquin si (argv[k][ZEPHYRUM] == '-' || o->figura)
        {
            redde FALSUM;
        }
        alioquin
        {
            o->figura = argv[k];
        }
    }
    redde o->figura != NIHIL;
}

interior b32
_figuram_legere (
    constans character* titulus,
           MotusFigura* figura,
               Piscina* piscina)
{
                   i32  k;
    constans character* t;

    per (k = ZEPHYRUM; (t = motus_figurae_titulus(k)) != NIHIL; k++)
    {
        si (strcmp(t, titulus) == ZEPHYRUM)
        {
            redde motus_figuram_struere(k, figura, piscina);
        }
    }
    {
               chorda octeti = filum_legere_totum(titulus, piscina);
        StatuaFructus f;

        si (octeti.mensura == ZEPHYRUM)
        {
            fprintf(stderr, "motus_inspector: no figure and no file"
                " called %s\n", titulus);
            redde FALSUM;
        }
        f = statua_glb_legere(octeti, piscina);
        si (!f.successus)
        {
            fprintf(stderr, "motus_inspector: %.*s\n",
                (integer)f.error.mensura, (character*)f.error.datum);
            redde FALSUM;
        }
        figura->statua = f.statua;
        figura->tituli = f.tituli;
        redde VERUM;
    }
}

/* altitudines in centesimis figurae, anguli in gradibus */
interior vacuum
_quadra_scribere (
    constans MotusActa* a)
{
    f32 c = 100.0f / a->sceletus->altitudo;
    i32 k;
    i32 l;

    printf("  time | left: height slide  speed x,z | knee | right\n");
    per (k = ZEPHYRUM; k < a->quadra; k++)
    {
        printf("  %.3f", (f64)(a->intervallum * (f32)k));
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            constans MotusTactus* t = &a->tactus[k];

            printf(" | %c %6.2f %6.2f %7.1f %7.1f | %4.0f", t->tangit[l]
                ? '#' : '.', (f64)(a->habitus[k].imum[l] * c),
                (f64)(t->lapsus[l] * c), (f64)(t->velocitas[l].x * c),
                (f64)(t->velocitas[l].z * c), (f64)
                a->habitus[k].mensurae[l][SCELETUS_GENU_FLEXIO]);
        }
        printf("\n");
    }
}

interior b32
_gressum_scribere (
           MotusActa* a,
   constans Sceletus* s,
                 f32  celeritas,
             Piscina* piscina)
{
               Gressus  g;
               Pendula  laxa;
    StereometriaMatrix* m = (StereometriaMatrix*)piscina_allocare(
        piscina, (memoriae_index)s->statua->nodorum
            * magnitudo(StereometriaMatrix));
    i32 n;
    i32 k;

    si (   !gressum_parare(&g, s, celeritas, NIHIL)
        || !pendula_ex_sceleto(&laxa, s, piscina))
    {
        redde FALSUM;
    }
    n = (i32)(g.duratio * MOTUS_FREQUENTIA + 0.5f) + I;
    si (!motus_acta_parare(a, s, "generated", MOTUS_CIRCULUS
        | MOTUS_SOLUM | MOTUS_ITER, g.duratio / (f32)n, n + I,
        piscina))
    {
        redde FALSUM;
    }
    /* circuitus tres primi: cauda et sarcina in numerum veniunt */
    per (k = ZEPHYRUM; k <= IV * n; k++)
    {
        StereometriaMatrix via = stereometria_translatio(
            stereometria_vector(0.0f, 0.0f, celeritas
                * a->intervallum * (f32)k));

        memcpy(m, s->quies, (memoriae_index)s->statua->nodorum
            * magnitudo(StereometriaMatrix));
        gressum_ponere(&g, m, (f32)k / (f32)n);
        pendula_agere(&laxa, m, &via, stereometria_vector(0.0f, 0.0f,
            0.0f), a->intervallum);
        si (k >= III * n)
        {
            (vacuum)motus_acta_addere(a, m);
        }
    }
    redde motus_acta_finire(a, piscina);
}

/* tabulam motus unius sub prioribus ponit */
interior vacuum
_tabulam_addere (
                 Imago* summa,
    constans MotusActa* acta,
  constans MotusVitium* vitia,
                   i32  n,
               Piscina* opus)
{
    Imago t;

    si (motus_tabulam_pingere(&t, acta, vitia, n, opus))
    {
        memcpy(summa->pixela + (memoriae_index)summa->altitudo
            * summa->latitudo * IV, t.pixela, (memoriae_index)t.altitudo
            * t.latitudo * IV);
        summa->altitudo += t.altitudo;
    }
}

integer
principale (
      integer   argc,
    character** argv)
{
       Optiones  o;
        Piscina* piscina;
    MotusFigura  figura;
       Sceletus  sceletus;
    MotusCharta  charta;
          Imago  tabula;
            i32  tabulae  = ZEPHYRUM;
            i32  summa    = ZEPHYRUM;
            i32  c;

    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina = piscina_generare_dynamicum("motus_inspector", XVI * M
        * M);
    si (!piscina || !_figuram_legere(o.figura, &figura, piscina))
    {
        redde II;
    }
    si (!sceletus_legere(&sceletus, figura.statua, figura.tituli,
        piscina))
    {
        fprintf(stderr, "motus_inspector: %s has no two-legged"
            " skeleton\n", o.figura);
        redde II;
    }
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    si (o.tabula)
    {
        tabula.latitudo = MOTUS_TABULAE_COLUMNAE
            * MOTUS_TABULAE_LATITUDO;
        tabula.pixela = (i8*)piscina_allocare(piscina,
            (memoriae_index)tabula.latitudo * TABULAE_MOTUS
                * MOTUS_TABULAE_ORDINES * MOTUS_TABULAE_ALTITUDO * IV);
    }
    si (   o.charta && !motus_chartam_incipere(&charta, &sceletus,
        o.figura, piscina))
    {
        fprintf(stderr, "motus_inspector: out of memory\n");
        redde II;
    }
    si (!o.tabellae)
    {
        printf("%s: height %.2f, joints", o.figura,
            (f64)sceletus.altitudo);
        per (c = ZEPHYRUM; c < (i32)SCELETI_OSSA; c++)
        {
            si (sceletus.nodi[c] < ZEPHYRUM)
            {
                printf(" [no %s]", sceletus_os_anglice(c));
            }
        }
        printf("%s%s\n", sceletus.pes_aversus[ZEPHYRUM]
            ? " LEFT FOOT BUILT BACKWARDS" : "",
            sceletus.pes_aversus[I] ? " RIGHT FOOT BUILT BACKWARDS"
            : "");
    }
    per (c = ZEPHYRUM; c < (o.gressus > 0.0f ? (i32)I
        : figura.statua->cyclorum); c++)
    {
        character* titulus = o.gressus > 0.0f ? chorda_ut_cstr(
            chorda_ex_literis("generated", piscina), piscina)
            : chorda_ut_cstr(figura.statua->cycli[c].titulus, piscina);
          Piscina* opus;
        MotusActa  acta;
      MotusVitium  vitia[VITIA_MAXIMA];
        character  alveus[CCLVI];
              i32  n;
              i32  k;

        si (!titulus || (o.cyclus && !strstr(titulus, o.cyclus)))
        {
            perge;
        }
        opus = piscina_generare_dynamicum("motus", M * M);
        si (   !opus || !(o.gressus > 0.0f ? _gressum_scribere(&acta,
            &sceletus, o.gressus, opus) : motus_acta_ex_cyclo(&acta,
            &sceletus, (s32)c, titulus, motus_naturam_coniicere(
            figura.statua->cycli[c].titulus), opus)))
        {
            fprintf(stderr, "motus_inspector: no knees or soles,"
                " or out of memory\n");
            redde II;
        }
        n      = motus_iudicare(&acta, vitia, VITIA_MAXIMA);
        summa  += n;
        si (!o.tabellae)
        {
            printf("%-22s %5.2f s  ground %5.2f  %s\n", titulus,
                (f64)(acta.intervallum * (f32)(acta.quadra - I)),
                (f64)stereometria_longitudo(acta.solum), n ? "" : "ok");
        }
        si (o.tabula && tabulae < TABULAE_MOTUS)
        {
            _tabulam_addere(&tabula, &acta, vitia, n, opus);
            tabulae++;
        }
        si (o.charta)
        {
            motus_chartae_addere(&charta, &acta, vitia, n);
        }
        si (o.quadratim)
        {
            _quadra_scribere(&acta);
        }
        per (k = ZEPHYRUM; k < n; k++)
        {
            si (o.tabellae)
            {
                printf("%s\t%s\t%s\t%s\t%.1f\n", o.figura, titulus,
                    motus_vitii_genus(vitia[k].genus), motus_vitii_quid(
                    &vitia[k], alveus, CCLVI), (f64)vitia[k].valor);
            }
            alioquin
            {
                printf("    %-8s %s\n", motus_vitii_genus(
                    vitia[k].genus), motus_vitium_describere(&acta,
                    &vitia[k], alveus, CCLVI));
            }
        }
        piscina_destruere(opus);
    }
    si (   o.tabula && (tabulae == ZEPHYRUM || !imago_png_scribere(
        &tabula, o.tabula, piscina).successus))
    {
        fprintf(stderr, "motus_inspector: cannot write %s\n", o.tabula);
        redde II;
    }
    si (o.tabula && !o.tabellae)
    {
        printf("%s: the first %u animations listed above, top to"
            " bottom\n", o.tabula, tabulae);
    }
    si (o.charta)
    {
        chorda pagina = motus_chartam_finire(&charta,
            filum_legere_totum(EXEMPLAR, piscina));

        si (   pagina.mensura == ZEPHYRUM || !filum_scribere(o.charta,
            pagina))
        {
            fprintf(stderr, "motus_inspector: cannot write %s (template"
                " " EXEMPLAR ")\n", o.charta);
            redde II;
        }
    }
    si (!o.tabellae)
    {
        printf("%u findings\n", summa);
    }
    piscina_destruere(piscina);
    redde summa ? I : ZEPHYRUM;
}
