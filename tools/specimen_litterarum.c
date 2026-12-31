/* specimen_litterarum - pagina exemplaris linguarum in fenestra aut
 * in PNG. lib/pagina_exemplaris.c paginam pingit; hic argumenta et
 * fenestra.
 *
 * Usus:
 *
 *   specimen_litterarum [-fontes DIR] [-secundae N]
 *   specimen_litterarum -imago VIA [-fontes DIR]
 *
 * -fontes DIR   specimen.tsv et fontes (ordinarium: fixa probationum,
 *               e radice repositorii)
 * -imago VIA    PNG scribitur, fenestra nulla
 * -secundae N   post N secundas finit
 *
 * In fenestra: rota aut sagittae volvunt; Esc finit.
 * Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: ./tools/specimen_litterarum_struere.sh, in Windows
 * ./tools/windows/instrumentum_struere.sh specimen_litterarum */
/* <aedilis obiectum="build/fabrica/provenientia/specimen_litterarum.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "imago_png.h"
#include "pagina_exemplaris.h"
#include "provenientia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FONTES_ORDINARII  "probationes/fixa/fusura"
#define FENESTRA_ALTITUDO 800
#define GRADUS_VOLVENDI   60
#define MORA_MAXIMA       250       /* ms */

nomen structura {
    constans character* fontes;
    constans character* via_imaginis;
                   s64  secundae;
} Optiones;

nomen structura {
    Imago pagina;
      s32 volutum;        /* pixela paginae supra fenestram */
      b32 exeundum;
      b32 pingendum;
} Visus;

externus constans ProvenientiaRelatio provenientia_specimen_litterarum;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usage: specimen_litterarum [-fontes DIR] [-secundae N]\n"
        "       specimen_litterarum -imago FILE.png [-fontes DIR]\n");
    redde II;
}

interior vacuum
_volvere (
              Visus* v,
                s32  quantum,
    TabulaPixelorum* t)
{
    s32 maximum = (s32)v->pagina.altitudo - (s32)t->altitudo;

    v->volutum += quantum;
    si (v->volutum > maximum)
    {
        v->volutum = maximum;
    }
    si (v->volutum < ZEPHYRUM)
    {
        v->volutum = ZEPHYRUM;
    }
    v->pingendum = VERUM;
}

interior vacuum
_pingere (
     constans Visus* v,
    TabulaPixelorum* t)
{
    i32 y;
    i32 x;

    tabula_pixelorum_vacare(t, RGB(251, 248, 241));
    per (y = ZEPHYRUM; y < t->altitudo
        && y + (i32)v->volutum < v->pagina.altitudo; y++)
    {
        constans i8* p = v->pagina.pixela
            + (y + (i32)v->volutum) * v->pagina.latitudo * IV;

        per (x = ZEPHYRUM; x < t->latitudo && x < v->pagina.latitudo;
            x++)
        {
            t->pixela[y * t->latitudo + x] = RGB(p[ZEPHYRUM], p[I],
                p[II]);
            p += IV;
        }
    }
}

interior vacuum
_eventum_tractare (
               Visus* v,
     TabulaPixelorum* t,
             Piscina* piscina,
    constans Eventus* e)
{
    si (e->genus == EVENTUS_CLAUDERE)
    {
        v->exeundum = VERUM;
    }
    alioquin si (e->genus == EVENTUS_MUTARE_MAGNITUDINEM)
    {
        (vacuum)tabula_pixelorum_ad_fenestram(t, piscina,
            e->datum.mutare_magnitudinem.latitudo,
            e->datum.mutare_magnitudinem.altitudo);
        _volvere(v, ZEPHYRUM, t);
    }
    alioquin si (e->genus == EVENTUS_MUS_ROTULA)
    {
        _volvere(v, -e->datum.rotula.dy, t);
    }
    alioquin si (e->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        si (e->datum.clavis.clavis == CLAVIS_EFFUGIUM)
        {
            v->exeundum = VERUM;
        }
        alioquin si (e->datum.clavis.clavis == CLAVIS_DEORSUM)
        {
            _volvere(v, GRADUS_VOLVENDI, t);
        }
        alioquin si (e->datum.clavis.clavis == CLAVIS_SURSUM)
        {
            _volvere(v, -GRADUS_VOLVENDI, t);
        }
    }
}

interior b32
_monstrare (
      Visus* v,
        s64  secundae,
    Piscina* piscina)
{
    FenestraConfiguratio  configuratio;
                Fenestra* fenestra;
         TabulaPixelorum* tabula;
                     s64  finis;

    finis = fenestra_tempus_ms() + secundae * 1000;
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "specimen litterarum";
    configuratio.latitudo  = v->pagina.latitudo;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    fenestra               = fenestra_creare(piscina, &configuratio);
    si (!fenestra)
    {
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(fenestra);
    tabula = fenestra_creare_tabulam_pixelorum(piscina, fenestra,
        FENESTRA_ALTITUDO);
    si (!tabula)
    {
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    fenestra_focus(fenestra);
    v->pingendum = VERUM;
    dum (!v->exeundum)
    {
        Eventus e;

        si (secundae > ZEPHYRUM && fenestra_tempus_ms() >= finis)
        {
            frange;
        }
        dum (fenestra_obtinere_eventus(fenestra, &e))
        {
            _eventum_tractare(v, tabula, piscina, &e);
        }
        si (v->pingendum)
        {
            _pingere(v, tabula);
            fenestra_praesentare_pixela(fenestra, tabula);
            v->pingendum = FALSUM;
        }
        fenestra_expectare_eventus(fenestra, (Mora)MORA_MAXIMA);
    }
    fenestra_destruere(fenestra);
    redde VERUM;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->fontes = FONTES_ORDINARII;
    per (k = I; k + I < argc; k += II)
    {
        si (strcmp(argv[k], "-fontes") == ZEPHYRUM)
        {
            o->fontes = argv[k + I];
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            o->via_imaginis = argv[k + I];
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            o->secundae = (s64)strtol(argv[k + I], NIHIL, X);
            si (o->secundae <= ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde (b32)(k == argc);
}

s32
principale (
      integer   argc,
    character** argv)
{
               Optiones  optiones;
                Piscina* piscina;
                  Visus  visus;
     constans character* causa = NIHIL;
                    b32  bene;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_specimen_litterarum))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    piscina = piscina_generare_dynamicum("specimen",
        XVI * MXXIV * MXXIV);
    bene = piscina && pagina_exemplaris_pingere(optiones.fontes,
        &visus.pagina, &causa, piscina);
    si (!bene)
    {
        fprintf(stderr, "specimen_litterarum: %s\n",
            causa ? causa : "out of memory");
    }
    alioquin si (optiones.via_imaginis)
    {
        bene = imago_png_scribere(&visus.pagina, optiones.via_imaginis,
            piscina).successus;
        si (!bene)
        {
            fprintf(stderr, "specimen_litterarum: could not write"
                " '%s'\n", optiones.via_imaginis);
        }
    }
    alioquin
    {
        bene = _monstrare(&visus, optiones.secundae, piscina);
        si (!bene)
        {
            fprintf(stderr, "specimen_litterarum: could not open a"
                " window\n");
        }
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde bene ? ZEPHYRUM : I;
}
