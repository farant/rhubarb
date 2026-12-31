/* commentarius.c - plagulas commentarii quadrorum (commentarius.h)
 * legere: cur ludus haeserit
 *
 * Usus: commentarius [index] [PLAGULA]
 *       commentarius tempora [PLAGULA] [-quadrum N] [-minimum US]
 *       commentarius pagina [PLAGULA] -o EXITUS.html
 *       commentarius conferre PRIOR NOVA [PRIOR NOVA ...] [-limes P]
 *
 *   index     causae quadrorum tardorum, quadra pessima, partes
 *             gravissimae
 *   tempora   quid in quadro uno quoque filo factum sit (sine -quadrum:
 *             pessimum servatum), spatia breviora quam -minimum
 *             (ordinarium 100 microsecundae) omissa
 *   pagina    tabula temporum HTML, sine rebus externis
 *   conferre  cursus eiusdem itineris, alternatim prior et nova:
 *             haesitationes, non medium. -limes P: exitus III si
 *             quadra tarda novae plus quam P centesimis (et saltem
 *             III per minutum) creverunt
 *
 * PLAGULA omissa: novissima ex ~/.rhubarb/commentarii; -occulti: ex
 * cursibus occultis (~/.rhubarb/commentarii/occulti).
 *
 * Exitus: 0 bene, 1 plagula deest aut legi non potest, 2 usus pravus,
 *         3 limes superatus
 */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/commentarius.c"/> */
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "lectiones.h"
#include "commentarius.h"
#include "commentarius_lectio.h"
#include "commentarius_pagina.h"
#include "provenientia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEDES           ".rhubarb/commentarii"
#define SPATIA_MAXIMA   20000u
#define PESSIMA         XII
#define PARTES_GRAVES   XVI
#define VIAE_MAXIMAE    XL

externus constans ProvenientiaRelatio provenientia_commentarius;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usus: commentarius [index] [PLAGULA] [-occulti]\n"
        "      commentarius tempora [PLAGULA] [-quadrum N]"
        " [-minimum US]\n"
        "      commentarius pagina [PLAGULA] -o EXITUS.html\n"
        "      commentarius conferre PRIOR NOVA [PRIOR NOVA ...]"
        " [-limes P]\n");
    redde II;
}

interior integer
_tarda_ordinare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans LectioTardum* p = *(constans LectioTardum* constans*)a;
    constans LectioTardum* q = *(constans LectioTardum* constans*)b;

    redde p->ms < q->ms ? I : p->ms > q->ms ? -I : ZEPHYRUM;
}

/* quadra tarda, pessimum primum */
interior constans LectioTardum**
_pessima (
    constans CommentariiLectio* l,
                       Piscina* piscina)
{
     constans LectioTardum** ordo;
                       i32   k;

    ordo = (constans LectioTardum**)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(l->tardorum + I) * magnitudo(*ordo), VIII);
    per (k = ZEPHYRUM; ordo && k < l->tardorum; k++)
    {
        ordo[k] = &l->tarda[k];
    }
    si (ordo)
    {
        qsort((vacuum*)ordo, (memoriae_index)l->tardorum,
            magnitudo(*ordo), _tarda_ordinare);
    }
    redde ordo;
}

interior vacuum
_index (
    constans CommentariiLectio* l,
                       Piscina* piscina)
{
     constans LectioTardum** pessima = _pessima(l, piscina);
                       b32   scripta[COMMENTARII_TITULI_MAXIMI];
                       i32   k;
                       i32   j;

    imprimere("cursus: %s\n", l->caput);
    si (l->finita)
    {
        imprimere("quadra %u (%.0f s), typicum %.1f ms; tarda %u, supra"
            " 25 ms %u, supra 50 ms %u, longissimum %.1f ms\n",
            (insignatus integer)l->summa.quadra, l->totum / 1000.0,
            l->summa.typicum, (insignatus integer)l->summa.tarda,
            (insignatus integer)l->summa.supra_xxv,
            (insignatus integer)l->summa.supra_l, l->summa.longissimum);
        si (l->summa.amissa > ZEPHYRUM)
        {
            imprimere("eventa ante scripturam obruta: %u\n",
                (insignatus integer)l->summa.amissa);
        }
    }
    alioquin
    {
        imprimere("cursus non finitus (ruina?): summa deest; quadra"
            " tarda %u\n", (insignatus integer)l->tardorum);
    }
    imprimere("\nCAUSAE\n   pars  quadra   ms supra  pessimum"
        "  causa\n");
    per (k = ZEPHYRUM; k < l->causarum; k++)
    {
        constans LectioCausa* c = &l->causae[k];

        imprimere("  %4.0f%%  %6u  %9.0f  %8.1f  %s\n",
            100.0 * (f64)c->tarda / (f64)l->tardorum,
            (insignatus integer)c->tarda, c->excessus, c->longissimum,
            l->tituli[c->titulus]);
    }
    imprimere("\nQUADRA PESSIMA\n   quadrum        s      ms  charta"
        "  missa KiB  aliena  proprium  stetit  causa: partes supra"
        " solitum\n");
    per (k = ZEPHYRUM; pessima && k < l->tardorum && k < PESSIMA; k++)
    {
        constans LectioTardum* t = pessima[k];

        imprimere("  %8u %8.1f %7.1f %7.1f %10u %6.0f%% %8.0f%%"
            " %7.1f  %s:",
            (insignatus integer)t->quadrum, (f64)t->initium / 1.0e6,
            t->ms, t->charta, (insignatus integer)(t->missa / MXXIV),
            t->alienum, t->proprium, t->stetit,
            l->tituli[t->causa]);
        per (j = ZEPHYRUM; j < t->culparum; j++)
        {
            imprimere("%s %s +%.1f", j ? "," : "",
                l->tituli[t->culpae[j].titulus],
                t->culpae[j].excessus);
        }
        imprimere("\n");
    }
    si (!l->finita)
    {
        redde;
    }
    imprimere("\nPARTES LUDI (filum principale)\n   ms/quadrum  maxima"
        " ms  vocationes  pars\n");
    memset(scripta, ZEPHYRUM, magnitudo(scripta));
    per (k = ZEPHYRUM; k < PARTES_GRAVES; k++)
    {
        s32 optima = -I;

        per (j = ZEPHYRUM; j < l->titulorum; j++)
        {
            si (   !scripta[j] && l->partes[j].propria > 0.0
                && (optima < ZEPHYRUM || l->partes[j].propria
                    > l->partes[optima].propria))
            {
                optima = (s32)j;
            }
        }
        si (optima < ZEPHYRUM)
        {
            frange;
        }
        scripta[optima] = VERUM;
        imprimere("  %11.3f %10.1f %11u  %s\n",
            l->partes[optima].propria / (f64)(l->summa.quadra
                ? l->summa.quadra : I),
            l->partes[optima].maxima,
            (insignatus integer)l->partes[optima].vocationes,
            l->tituli[optima]);
    }
}

interior integer
_tempora (
    constans CommentariiLectio* l,
                           i32  quadrum,
                           s64  minimum,
                       Piscina* piscina)
{
     constans LectioTardum** pessima  = _pessima(l, piscina);
     constans LectioTardum*  t        = NIHIL;
             LectioSpatium*  spatia;
                       i32   numerus  = ZEPHYRUM;
                       i32   filum    = 0xFFFFFFFFu;
                       i32   k;

    spatia = (LectioSpatium*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)SPATIA_MAXIMA * magnitudo(LectioSpatium), VIII);
    si (!pessima || !spatia)
    {
        redde I;
    }
    per (k = ZEPHYRUM; k < l->tardorum && numerus == ZEPHYRUM; k++)
    {
        si (quadrum > ZEPHYRUM && pessima[k]->quadrum != quadrum)
        {
            perge;
        }
        t        = pessima[k];
        numerus  = commentarius_spatia_legere(l, t->initium,
            t->initium + (s64)(t->ms * 1000.0), spatia, SPATIA_MAXIMA);
    }
    si (numerus == ZEPHYRUM)
    {
        fprintf(stderr, "commentarius: quadrum tardum %s\n",
            t ? "adest, sed secundae eius non servatae sunt"
              : "non inventum");
        redde I;
    }
    imprimere("quadrum %u ad %.3f s: %.1f ms (solitum %.1f), causa:"
        " %s\n"
        "charta graphica %.1f ms, missa %u KiB, programmata aliena"
        " %.0f%%, ludus ipse %.0f%%, filum stetit %.1f ms\n",
        (insignatus integer)t->quadrum, (f64)t->initium / 1.0e6, t->ms,
        t->typicum, l->tituli[t->causa], t->charta,
        (insignatus integer)(t->missa / MXXIV), t->alienum,
        t->proprium, t->stetit);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans LectioSpatium* s = &spatia[k];

        si (s->finis - s->initium < minimum)
        {
            perge;
        }
        si (s->linea != filum)
        {
            filum = s->linea;
            imprimere("\n%s\n    ab ms       ms\n",
                filum < COMMENTARII_LINEAE_MAXIMAE ? l->lineae[filum]
                    : "?");
        }
        imprimere("  %7.2f %8.2f  %*s%s%s\n",
            (f64)(s->initium - t->initium) / 1000.0,
            (f64)(s->finis - s->initium) / 1000.0,
            (integer)(s->altitudo * II), "", l->tituli[s->titulus],
            s->exspectatio ? " (exspectat)" : "");
    }
    redde ZEPHYRUM;
}

/* '<' in titulo finem scripti fingere posset */
interior b32
_partem_scribere (
         FilumScriptor* scriptor,
    constans character* textus,
                   i32  mensura,
               Piscina* piscina)
{
    PiscinaNotatio  nota = piscina_notare(piscina);
                i8* copia;
               i32  k;
               b32  bene;

    si (mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    copia = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    si (!copia)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < mensura; k++)
    {
        copia[k] = textus[k] == '<' ? (i8)'(' : (i8)textus[k];
    }
    bene = filum_scriptor_octetos_scribere(scriptor, copia, mensura);
    piscina_reficere(piscina, nota);
    redde bene;
}

interior integer
_pagina (
    constans CommentariiLectio* l,
            constans character* exitus,
                       Piscina* piscina)
{
    FilumScriptor* scriptor = filum_scriptor_aperire(exitus,
        FILUM_MODUS_CREARE, piscina);
              b32 bene     = scriptor != NIHIL;
              i32 k;

    per (k = ZEPHYRUM; bene && COMMENTARII_PAGINA[k]; k++)
    {
        si (strcmp(COMMENTARII_PAGINA[k], COMMENTARII_PAGINAE_LOCUS)
            == ZEPHYRUM)
        {
            bene = _partem_scribere(scriptor,
                (constans character*)l->textus.datum,
                l->textus.mensura, piscina);
            perge;
        }
        bene = filum_scriptor_octetos_scribere(scriptor,
            (constans i8*)COMMENTARII_PAGINA[k],
            (i32)strlen(COMMENTARII_PAGINA[k]));
    }
    si (scriptor)
    {
        filum_scriptor_claudere(scriptor);
    }
    si (!bene)
    {
        fprintf(stderr, "commentarius: '%s' scribi non potest\n",
            exitus);
        redde I;
    }
    imprimere("%s\n", exitus);
    redde ZEPHYRUM;
}

/* pars una comparationis: cursus unus aut plures eiusdem binarii */
nomen structura {
    constans character* tituli[COMMENTARII_TITULI_MAXIMI];
                   f64  tarda[COMMENTARII_TITULI_MAXIMI];
                   i32  titulorum;
                   i32  cursus;
                   f64  minuta;
                   f64  typicum;        /* summa cursuum */
                   f64  longissimum;
                   f64  supra_xxv;
                   f64  supra_l;
                   f64  omnia;
} Pars;

interior f64*
_tarda_causae (
                  Pars* pars,
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < pars->titulorum; k++)
    {
        si (strcmp(pars->tituli[k], titulus) == ZEPHYRUM)
        {
            redde &pars->tarda[k];
        }
    }
    si (k == COMMENTARII_TITULI_MAXIMI)
    {
        redde &pars->tarda[k - I];
    }
    pars->tituli[k]  = titulus;
    pars->tarda[k]   = 0.0;
    pars->titulorum++;
    redde &pars->tarda[k];
}

interior vacuum
_partem_augere (
                          Pars* pars,
    constans CommentariiLectio* l)
{
    i32 k;

    pars->cursus++;
    pars->minuta     += l->totum / 60000.0;
    pars->typicum    += l->summa.typicum;
    pars->supra_xxv  += (f64)l->summa.supra_xxv;
    pars->supra_l    += (f64)l->summa.supra_l;
    pars->omnia      += (f64)l->summa.tarda;
    pars->longissimum  = l->summa.longissimum > pars->longissimum
        ? l->summa.longissimum : pars->longissimum;
    per (k = ZEPHYRUM; k < l->causarum; k++)
    {
        *_tarda_causae(pars, l->tituli[l->causae[k].titulus]) +=
            (f64)l->causae[k].tarda;
    }
}

interior vacuum
_lineam_conferre (
    constans character* titulus,
                   f64  a,
                   f64  b)
{
    imprimere("  %-34s %9.2f %9.2f %+9.2f\n", titulus, a, b, b - a);
}

/* cursus diversae longitudinis esse possunt: omnia per minutum */
interior integer
_conferre (
    Pars* a,
    Pars* b,
     f64  limes)
{
    f64 prius = a->omnia / a->minuta;
    f64 novum = b->omnia / b->minuta;
    i32 k;

    imprimere("cursus: %u prior, %u nova; minuta %.1f et %.1f\n\n"
        "  %-34s %9s %9s %9s\n", (insignatus integer)a->cursus,
        (insignatus integer)b->cursus, a->minuta, b->minuta, "",
        "prior", "nova", "mutatio");
    _lineam_conferre("quadrum typicum, ms",
        a->typicum / (f64)a->cursus, b->typicum / (f64)b->cursus);
    _lineam_conferre("longissimum, ms", a->longissimum,
        b->longissimum);
    _lineam_conferre("supra 25 ms per minutum",
        a->supra_xxv / a->minuta, b->supra_xxv / b->minuta);
    _lineam_conferre("supra 50 ms per minutum", a->supra_l / a->minuta,
        b->supra_l / b->minuta);
    _lineam_conferre("tarda per minutum", prius, novum);
    imprimere("\n  tarda per minutum, per causam\n");
    per (k = ZEPHYRUM; k < a->titulorum; k++)
    {
        (vacuum)_tarda_causae(b, a->tituli[k]);
    }
    per (k = ZEPHYRUM; k < b->titulorum; k++)
    {
        _lineam_conferre(b->tituli[k],
            *_tarda_causae(a, b->tituli[k]) / a->minuta,
            b->tarda[k] / b->minuta);
    }
    si (   limes >= 0.0 && novum > prius * (1.0 + limes / 100.0)
        && novum > prius + 3.0)
    {
        imprimere("\nPEIOR: quadra tarda creverunt\n");
        redde III;
    }
    redde ZEPHYRUM;
}

interior CommentariiLectio*
_aperire (
    constans character* via,
                   b32  occulti,
               Piscina* piscina)
{
     CommentariiLectio* l;
             character  sedes[DXII];
             character  novissima[COMMENTARII_VIA];
    constans character* domus;

    si (!via)
    {
        domus = lectiones_ambitus("HOME");
        domus = domus && domus[ZEPHYRUM] ? domus
            : lectiones_ambitus("USERPROFILE");
        sprintf(sedes, "%.300s/" SEDES "%s", domus ? domus : ".",
            occulti ? "/occulti" : "");
        si (!commentarius_novissimum(sedes, novissima, piscina))
        {
            fprintf(stderr, "commentarius: nulla plagula in %s\n",
                sedes);
            redde NIHIL;
        }
        via = novissima;
    }
    l = commentarius_legere(via, piscina);
    si (!l)
    {
        fprintf(stderr, "commentarius: '%s' commentarius non est\n",
            via);
    }
    redde l;
}

interior integer
_omnes_conferre (
    constans character* constans* viae,
                             i32  viarum,
                             f64  limes,
                         Piscina* piscina)
{
    Pars* partes;
     i32  k;

    partes = (Pars*)piscina_allocare_ordinatum(piscina,
        II * magnitudo(Pars), VIII);
    si (!partes)
    {
        redde I;
    }
    memset(partes, ZEPHYRUM, II * magnitudo(Pars));
    per (k = ZEPHYRUM; k < viarum; k++)
    {
        CommentariiLectio* l = _aperire(viae[k], FALSUM, piscina);

        si (!l || !l->finita || l->totum <= 0.0)
        {
            fprintf(stderr, "commentarius: '%s' cursus finitus non"
                " est\n", viae[k]);
            redde I;
        }
        _partem_augere(&partes[k % II], l);
    }
    redde _conferre(&partes[ZEPHYRUM], &partes[I], limes);
}

integer
principale (
      integer   argc,
    character** argv)
{
               Piscina* piscina   = piscina_generare_dynamicum(
                   "commentarius", (memoriae_index)MXXIV * MXXIV);
     CommentariiLectio* l;
    constans character* mandatum  = "index";
    constans character* viae[VIAE_MAXIMAE];
    constans character* exitus   = NIHIL;
                   i32  viarum   = ZEPHYRUM;
                   i32  quadrum  = ZEPHYRUM;
                   s64  minimum  = C;
                   f64  limes    = -1.0;
                   b32  occulti  = FALSUM;
               integer  codex    = ZEPHYRUM;
               integer  k        = I;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_commentarius))
    {
        piscina_destruere(piscina);
        redde ZEPHYRUM;
    }
    viae[ZEPHYRUM] = NIHIL;
    si (   argc > I && (   strcmp(argv[I], "index") == ZEPHYRUM
                     || strcmp(argv[I], "tempora") == ZEPHYRUM
                     || strcmp(argv[I], "pagina") == ZEPHYRUM
                     || strcmp(argv[I], "conferre") == ZEPHYRUM))
    {
        mandatum  = argv[I];
        k         = II;
    }
    per (; k < argc; k++)
    {
        si (strcmp(argv[k], "-occulti") == ZEPHYRUM)
        {
            occulti = VERUM;
        }
        alioquin si (argv[k][ZEPHYRUM] == '-' && k + I < argc)
        {
            si (strcmp(argv[k], "-o") == ZEPHYRUM)
            {
                exitus = argv[k + I];
            }
            alioquin si (strcmp(argv[k], "-limes") == ZEPHYRUM)
            {
                limes = strtod(argv[k + I], NIHIL);
            }
            alioquin si (strcmp(argv[k], "-quadrum") == ZEPHYRUM)
            {
                quadrum = (i32)strtoul(argv[k + I], NIHIL, X);
            }
            alioquin si (strcmp(argv[k], "-minimum") == ZEPHYRUM)
            {
                minimum = (s64)strtol(argv[k + I], NIHIL, X);
            }
            alioquin
            {
                redde _usus();
            }
            k++;
        }
        alioquin si (argv[k][ZEPHYRUM] != '-' && viarum < VIAE_MAXIMAE)
        {
            viae[viarum++] = argv[k];
        }
        alioquin
        {
            redde _usus();
        }
    }
    si (strcmp(mandatum, "conferre") == ZEPHYRUM)
    {
        si (viarum < II || viarum % II != ZEPHYRUM)
        {
            redde _usus();
        }
        codex = _omnes_conferre(viae, viarum, limes, piscina);
        piscina_destruere(piscina);
        redde codex;
    }
    si (   viarum > I
        || (strcmp(mandatum, "pagina") == ZEPHYRUM && !exitus))
    {
        redde _usus();
    }
    l = _aperire(viae[ZEPHYRUM], occulti, piscina);
    si (!l)
    {
        piscina_destruere(piscina);
        redde I;
    }
    si (strcmp(mandatum, "pagina") == ZEPHYRUM)
    {
        codex = _pagina(l, exitus, piscina);
    }
    alioquin si (strcmp(mandatum, "tempora") == ZEPHYRUM)
    {
        codex = _tempora(l, quadrum, minimum, piscina);
    }
    alioquin
    {
        _index(l, piscina);
    }
    piscina_destruere(piscina);
    redde codex;
}
