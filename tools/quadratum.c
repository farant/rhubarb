/* quadratum - quadratum coloratum in schirmo toto, quod moderamen
 * movet (project-specs/fenestra-windows-spec.md V.3; issues/00634).
 * Regulae et pictura in lib/quadratum.c; hic fenestra, fons
 * moderaminum, horologium et argumenta sola.
 *
 * Usus:
 *
 *   quadratum [-fenestra] [-altitudo N] [-secundae N]
 *             [-imago VIA] [-acta DIR]
 *   quadratum -fumus N [-altitudo N] [-imago VIA] [-acta DIR]
 *
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -altitudo N    pixela nostra ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -fumus N       N quadra SINE fenestra et sine moderamine
 * -imago VIA     quadrum ultimum ut PNG in fine scribitur
 * -acta DIR      DIR/quadratum.acta lineas accipit (initium,
 *                moderamina, finis); dum currit, si DIR/petitio
 *                apparet, quadrum in DIR/quadratum.png scribitur et
 *                petitio deletur - sic alius sine schirmo videt
 *
 * Exitus programmatis: Esc, Menu moderaminis, aut clausura fenestrae.
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/quadratum_struere.sh, in Windows
 * ./tools/windows/instrumentum_struere.sh quadratum */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/quadratum.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "delineare_mandata.h"
#include "imago_png.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_fons.h"
#include "quadratum.h"
#include "provenientia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MORA_QUADRI          XVI      /* ms */
#define VIA_MAXIMA           M
#define MENSURA_PISCINAE     (XVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540

nomen structura {
    constans character* via_imaginis;
    constans character* acta;
                   s64  altitudo;
                   s64  secundae;
                   s64  fumus;
                   b32  in_fenestra;
} Optiones;

nomen structura {
               Piscina* piscina;
       TabulaPixelorum* tabula;
    constans character* acta;
                   s64  initium_ms;
             Quadratum  quadratum;
             Moderamen  moderamen;
                   i32  quadra;
                   s64  ms_pictionis;       /* pingere et praesentare */
                   s64  ms_maximum;
} Cursus;

externus constans ProvenientiaRelatio provenientia_quadratum;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: quadratum [-fenestra] [-altitudo N] [-secundae N]\n"
        "                [-imago VIA] [-acta DIR]\n"
        "      quadratum -fumus N [-altitudo N] [-imago VIA]"
        " [-acta DIR]\n");
    redde II;
}

/* linea una: ms ab initio et nuntius */
interior vacuum
_notare (
                Cursus* cursus,
    constans character* nuntius)
{
    character via[VIA_MAXIMA];
    character linea[CCLVI];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(via, "%s/quadratum.acta", cursus->acta);
    sprintf(linea, "[%8lu] %.200s\n",
        (insignatus longus)(fenestra_tempus_ms() - cursus->initium_ms),
        nuntius);
    (vacuum)filum_appendere_literis(via, linea);
}

interior b32
_imaginem_scribere (
                Cursus* cursus,
    constans character* via)
{
       Piscina* piscina = piscina_generare_dynamicum("imago",
           MENSURA_PISCINAE);
         Imago imago;
           b32 bene;

    si (!piscina)
    {
        redde FALSUM;
    }
    bene = tabula_pixelorum_in_imaginem(cursus->tabula, piscina,
            &imago)
        && imago_png_scribere(&imago, via, piscina).successus;
    piscina_destruere(piscina);
    redde bene;
}

interior vacuum
_petitioni_respondere (
    Cursus* cursus)
{
    character petitio[VIA_MAXIMA];
    character via[VIA_MAXIMA];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(petitio, "%s/petitio", cursus->acta);
    si (!filum_existit(petitio))
    {
        redde;
    }
    sprintf(via, "%s/quadratum.png", cursus->acta);
    _notare(cursus, _imaginem_scribere(cursus, via)
        ? "imago scripta" : "imago FRACTA");
    /* post imaginem: qui petitionem deletam videt imaginem habet */
    (vacuum)filum_delere(petitio);
}

interior vacuum
_moderamina_haurire (
    Cursus* cursus)
{
    ModeramenNotitia notitia;

    dum (moderamen_anulus_haurire(&cursus->moderamen.anulus,
        &notitia))
    {
        quadratum_notitiam_accipere(&cursus->quadratum, &notitia);
        si (notitia.genus != MODERAMEN_NOTITIA_MUTATA)
        {
            _notare(cursus, notitia.genus == MODERAMEN_NOTITIA_CONEXA
                ? "moderamen conexum" : "moderamen seiunctum");
        }
    }
}

interior vacuum
_finem_notare (
    Cursus* cursus)
{
    character linea[CC];

    sprintf(linea, "finis: quadra %u, pictio media %.2f ms,"
        " maxima %lu ms, locus %.0f,%.0f color %u",
        (insignatus integer)cursus->quadra,
        cursus->quadra > ZEPHYRUM
            ? (duplex)cursus->ms_pictionis / (duplex)cursus->quadra
            : 0.0,
        (insignatus longus)cursus->ms_maximum,
        (duplex)cursus->quadratum.x, (duplex)cursus->quadratum.y,
        (insignatus integer)cursus->quadratum.color);
    _notare(cursus, linea);
    imprimere("quadratum: %s\n", linea);
}

interior b32
_fumare (
    Cursus* cursus,
       s64  quadra,
       i32  altitudo)
{
    cursus->tabula = tabula_pixelorum_creare_nuda(cursus->piscina,
        altitudo * XVI / IX, altitudo);
    si (!cursus->tabula)
    {
        redde FALSUM;
    }
    quadratum_initiare(&cursus->quadratum, cursus->tabula->latitudo,
        altitudo);
    dum ((s64)cursus->quadra < quadra)
    {
        quadratum_promovere(&cursus->quadratum,
            (f32)MORA_QUADRI / 1000.0f);
        quadratum_pingere(&cursus->quadratum, cursus->tabula);
        cursus->quadra++;
        _petitioni_respondere(cursus);
    }
    redde VERUM;
}

interior vacuum
_eventa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;

    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        si (e.genus == EVENTUS_MUTARE_MAGNITUDINEM)
        {
            si (tabula_pixelorum_ad_fenestram(cursus->tabula,
                cursus->piscina,
                e.datum.mutare_magnitudinem.latitudo,
                e.datum.mutare_magnitudinem.altitudo))
            {
                quadratum_aream_ponere(&cursus->quadratum,
                    cursus->tabula->latitudo,
                    cursus->tabula->altitudo);
            }
            perge;
        }
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->quadratum.exeundum = VERUM;
        }
        quadratum_eventum_accipere(&cursus->quadratum, &e);
    }
}

interior Fenestra*
_fenestram_aperire (
     Piscina* piscina,
         b32  in_fenestra)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "quadratum";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (!in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    redde fenestra_creare(piscina, &configuratio);
}

interior b32
_vivere (
               Cursus* cursus,
    constans Optiones* optiones)
{
         Fenestra* fenestra;
    ModeramenFons* fons;
              s64  prius;
              s64  finis;

    fenestra = _fenestram_aperire(cursus->piscina,
        optiones->in_fenestra);
    si (!fenestra)
    {
        fprintf(stderr, "quadratum: fenestra aperiri non potest\n");
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(fenestra);
    cursus->tabula = fenestra_creare_tabulam_pixelorum(cursus->piscina,
        fenestra, (i32)optiones->altitudo);
    si (!cursus->tabula)
    {
        fprintf(stderr, "quadratum: tabula pixelorum deest\n");
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    quadratum_initiare(&cursus->quadratum, cursus->tabula->latitudo,
        cursus->tabula->altitudo);
    fenestra_focus(fenestra);
    si (!optiones->in_fenestra)
    {
        fenestra_occultare_cursorem(fenestra);
    }
    /* NIHIL: platforma sine fonte; claves manent */
    fons   = moderamen_fons_aperire(&cursus->moderamen,
        cursus->piscina, FALSUM);
    prius = fenestra_tempus_ms();
    finis = prius + optiones->secundae * (s64)M;
    dum (!cursus->quadratum.exeundum)
    {
        s64 nunc = fenestra_tempus_ms();
        s64 ms;

        si (optiones->secundae > ZEPHYRUM && nunc >= finis)
        {
            frange;
        }
        /* eventus expergefacit, sed quadrum suum tempus exspectat:
         * mus motus celeritatem quadrorum non auget */
        fenestra_expectare_eventus(fenestra, nunc - prius
            >= (s64)MORA_QUADRI ? (Mora)ZEPHYRUM
            : (Mora)MORA_QUADRI - (nunc - prius));
        _eventa_tractare(cursus, fenestra);
        nunc = fenestra_tempus_ms();
        si (nunc - prius < (s64)MORA_QUADRI)
        {
            perge;
        }
        si (fons)
        {
            moderamen_fons_colligere(fons);
            _moderamina_haurire(cursus);
        }
        quadratum_promovere(&cursus->quadratum,
            (f32)(nunc - prius) / 1000.0f);
        prius = nunc;
        quadratum_pingere(&cursus->quadratum, cursus->tabula);
        fenestra_praesentare_pixela(fenestra, cursus->tabula);
        ms                    = fenestra_tempus_ms() - nunc;
        cursus->ms_pictionis  += ms;
        cursus->ms_maximum     = ms > cursus->ms_maximum
            ? ms : cursus->ms_maximum;
        cursus->quadra++;
        _petitioni_respondere(cursus);
    }
    si (fons)
    {
        moderamen_fons_claudere(fons);
        _moderamina_haurire(cursus);
    }
    fenestra_destruere(fenestra);
    redde VERUM;
}

/* numerus positivus intra fines; aliter FALSUM */
interior b32
_numerum_legere (
    constans character* textus,
                   s64  minimum,
                   s64  maximum,
                   s64* valor)
{
    character* finis;

    *valor = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0' && *valor >= minimum
        && *valor <= maximum;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  optiones)
{
    integer k;

    memset(optiones, ZEPHYRUM, magnitudo(*optiones));
    optiones->altitudo = ALTITUDO_ORDINARIA;
    per (k = I; k < argc; k++)
    {
        constans character* valor  = k + I < argc ? argv[k + I] : NIHIL;
                       b32  bene   = FALSUM;

        si (strcmp(argv[k], "-fenestra") == ZEPHYRUM)
        {
            optiones->in_fenestra = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-altitudo") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ALTITUDO_MINIMA,
                ALTITUDO_MAXIMA, &optiones->altitudo);
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->secundae);
        }
        alioquin si (strcmp(argv[k], "-fumus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->fumus);
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-acta") == ZEPHYRUM)
        {
            optiones->acta  = valor;
            bene            = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        si (!bene)
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Optiones  optiones;
     Piscina* piscina;
      Cursus* cursus;
         b32  bene;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_quadratum))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    si (   optiones.acta
        && !filum_directorium_creare_si_necesse(optiones.acta))
    {
        fprintf(stderr, "quadratum: directorium '%s' creari non"
            " potest\n", optiones.acta);
        redde I;
    }
    piscina = piscina_generare_dynamicum("quadratum",
        MENSURA_PISCINAE);
    cursus = piscina ? (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Cursus), VIII) : NIHIL;
    si (!cursus)
    {
        fprintf(stderr, "quadratum: memoria deest\n");
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina     = piscina;
    cursus->acta        = optiones.acta;
    cursus->initium_ms  = fenestra_tempus_ms();
    moderamen_initiare(&cursus->moderamen);
    _notare(cursus, "initium");
    bene = optiones.fumus > ZEPHYRUM
        ? _fumare(cursus, optiones.fumus, (i32)optiones.altitudo)
        : _vivere(cursus, &optiones);
    si (bene)
    {
        _finem_notare(cursus);
    }
    si (   bene && optiones.via_imaginis
        && !_imaginem_scribere(cursus, optiones.via_imaginis))
    {
        fprintf(stderr, "quadratum: imago '%s' scribi non potest\n",
            optiones.via_imaginis);
        bene = FALSUM;
    }
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
