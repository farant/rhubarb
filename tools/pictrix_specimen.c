/* pictrix_specimen - machina graphica in fenestra: color qui lente
 * mutatur, et super eum tabula pixelorum cum textu (consilium:
 * project-specs/pictura-gpu-spec.md, gradus I).
 *
 * Usus:
 *
 *   pictrix_specimen [-fenestra] [-mollis] [-sine_mora]
 *                    [-altitudo N] [-secundae N] [-imago VIA]
 *
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -mollis        machina programmata, sine charta graphica
 * -sine_mora     schirmum non expectat (mensurae)
 * -altitudo N    pixela tabulae ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -imago VIA     quadrum ultimum, ex machina relectum, ut PNG
 *
 * Claves: Esc exit; F plenam visionem commutat.
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/windows/instrumentum_struere.sh
 * pictrix_specimen */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/pictrix_specimen.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "tabula_pixelorum.h"
#include "imago.h"
#include "imago_png.h"
#include "pictrix.h"
#include "provenientia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MENSURA_PISCINAE     (CCLVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
#define COLOR_TEXTUS         RGB(255, 255, 255)
#define COLOR_UMBRAE         RGBA(0, 0, 0, 160)
#define PERLUCIDUM           RGBA(0, 0, 0, 0)

nomen structura {
    constans character* via_imaginis;
                   s64  altitudo;
                   s64  secundae;
                   b32  in_fenestra;
                   b32  mollis;
                   b32  sine_mora;
} Optiones;

nomen structura {
            Piscina* piscina;
           Fenestra* fenestra;
            Pictrix* pictrix;
    TabulaPixelorum* tabula;
                i32  quadra;
                f64  ms_operis;     /* sine praesentatione */
                f64  ms_maximum;
                f64  ms_ultimum;
                i32  mutationes;    /* metae magnitudo mutata */
                i32  meta_lata;
                i32  meta_alta;
                b32  exeundum;
} Cursus;

externus constans ProvenientiaRelatio provenientia_pictrix_specimen;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: pictrix_specimen [-fenestra] [-mollis] [-sine_mora]\n"
        "                       [-altitudo N] [-secundae N]"
        " [-imago VIA]\n");
    redde II;
}

interior f64
_nunc_ms (vacuum)
{
    redde (f64)fenestra_tempus_obtinere_pulsus() * 1000.0
        / fenestra_tempus_obtinere_frequentiam();
}

/* color fundi: circuitus lentus, quo motus quadrorum videtur */
interior i32
_color_fundi (
    f64 ms)
{
    i32 gradus  = (i32)(ms / 20.0) % 512u;
    i32 valor   = gradus < 256u ? gradus : 511u - gradus;

    redde RGB(20u + valor / 4u, 40u + valor / 2u, 90u + valor / 2u);
}

interior vacuum
_lineam (
    Cursus* cursus,
       i32  y,
    constans character* textus)
{
    character copia[CC];
          i32 longitudo = (i32)strlen(textus);

    si (longitudo >= (i32)magnitudo(copia))
    {
        longitudo = (i32)magnitudo(copia) - I;
    }
    memcpy(copia, textus, longitudo);
    tabula_pixelorum_pingere_chordam(cursus->tabula, XVI, y,
        chorda_ex_buffer((i8*)copia, longitudo), COLOR_TEXTUS);
}

/* tabula perlucida cum tabella obscura et textu */
interior vacuum
_tabulam_pingere (
    Cursus* cursus)
{
    character linea[CC];
          i32 latitudo;
          i32 altitudo;
          i32 cellula_lata;
          i32 cellula_alta;
          i32 x;
          i32 y;

    tabula_pixelorum_vacare(cursus->tabula, PERLUCIDUM);
    tabula_pixelorum_cellula_textus(&cellula_lata, &cellula_alta);
    per (y = VIII; y < VIII + cellula_alta * V
        && y < cursus->tabula->altitudo; y++)
    {
        per (x = VIII; x < VIII + cellula_lata * LII
            && x < cursus->tabula->latitudo; x++)
        {
            cursus->tabula->pixela[y * cursus->tabula->latitudo + x]
                = COLOR_UMBRAE;
        }
    }
    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    si (latitudo != cursus->meta_lata || altitudo != cursus->meta_alta)
    {
        cursus->mutationes++;
        cursus->meta_lata = latitudo;
        cursus->meta_alta = altitudo;
    }
    _lineam(cursus, XVI, "pictrix: Direct3D XI in fenestra");
    sprintf(linea, "meta %u x %u, tabula %u x %u%s",
        (insignatus integer)latitudo, (insignatus integer)altitudo,
        (insignatus integer)cursus->tabula->latitudo,
        (insignatus integer)cursus->tabula->altitudo,
        pictrix_vigilat(cursus->pictrix) ? ", vigil adest" : "");
    _lineam(cursus, XVI + cellula_alta, linea);
    sprintf(linea, "quadrum %u, opus %.2f ms",
        (insignatus integer)cursus->quadra, cursus->ms_ultimum);
    _lineam(cursus, XVI + cellula_alta * II, linea);
    _lineam(cursus, XVI + cellula_alta * III,
        "Esc exit, F plenam visionem commutat");
}

interior vacuum
_eventa_tractare (
    Cursus* cursus)
{
    Eventus e;

    dum (fenestra_obtinere_eventus(cursus->fenestra, &e))
    {
        si (e.genus == EVENTUS_MUTARE_MAGNITUDINEM)
        {
            (vacuum)tabula_pixelorum_ad_fenestram(cursus->tabula,
                cursus->piscina,
                e.datum.mutare_magnitudinem.latitudo,
                e.datum.mutare_magnitudinem.altitudo);
            perge;
        }
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->exeundum = VERUM;
            perge;
        }
        si (e.genus != EVENTUS_CLAVIS_DEPRESSUS)
        {
            perge;
        }
        si ((i32)e.datum.clavis.codex == EVENTUS_CODEX_EFFUGIUM)
        {
            cursus->exeundum = VERUM;
        }
        alioquin si ((i32)e.datum.clavis.codex
                     == EVENTUS_CODEX_LITTERAE + ('F' - 'A'))
        {
            fenestra_commutare_plenam_visionem(cursus->fenestra);
        }
    }
}

/* quadrum ultimum ex machina relectum, ut PNG */
interior b32
_imaginem_scribere (
                Cursus* cursus,
    constans character* via)
{
    Imago imago;
      i32 latitudo;
      i32 altitudo;
      i32 capacitas;

    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    capacitas = latitudo * altitudo;
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.pixela = (i8*)piscina_allocare_ordinatum(cursus->piscina,
        (memoriae_index)capacitas * magnitudo(i32), VIII);
    si (   !imago.pixela
        || !pictrix_quadrum_incipere(cursus->pictrix,
            _color_fundi(_nunc_ms()))
        || !pictrix_tabulam_pingere(cursus->pictrix, cursus->tabula,
            VERUM)
        || !pictrix_quadrum_legere(cursus->pictrix,
            (i32*)(vacuum*)imago.pixela, capacitas, &latitudo,
            &altitudo))
    {
        redde FALSUM;
    }
    imago.latitudo = latitudo;
    imago.altitudo = altitudo;
    redde imago_png_scribere(&imago, via, cursus->piscina).successus;
}

interior b32
_currere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones pictricis;
                     f64 initium;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "pictrix_specimen";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (!optiones->in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    cursus->fenestra = fenestra_creare(cursus->piscina, &configuratio);
    si (!cursus->fenestra)
    {
        fprintf(stderr, "pictrix_specimen: fenestra aperiri non"
            " potest\n");
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(cursus->fenestra);
    cursus->tabula = fenestra_creare_tabulam_pixelorum(cursus->piscina,
        cursus->fenestra, (i32)optiones->altitudo);
    memset(&pictricis, ZEPHYRUM, magnitudo(pictricis));
    pictricis.mollis     = optiones->mollis;
    pictricis.vigil      = VERUM;
    pictricis.sine_mora  = optiones->sine_mora;
    cursus->pictrix = pictrix_creare(cursus->piscina, cursus->fenestra,
        &pictricis);
    si (!cursus->tabula || !cursus->pictrix)
    {
        fprintf(stderr, "pictrix_specimen: %s\n", cursus->tabula
            ? "machina graphica hic non adest"
            : "tabula pixelorum deest");
        fenestra_destruere(cursus->fenestra);
        redde FALSUM;
    }
    fenestra_focus(cursus->fenestra);
    initium = _nunc_ms();
    dum (!cursus->exeundum)
    {
        f64 nunc = _nunc_ms();
        f64 opus;

        si (   optiones->secundae > ZEPHYRUM
            && nunc - initium >= (f64)optiones->secundae * 1000.0)
        {
            frange;
        }
        fenestra_perscrutari_eventus(cursus->fenestra);
        _eventa_tractare(cursus);
        si (!pictrix_quadrum_incipere(cursus->pictrix,
            _color_fundi(nunc - initium)))
        {
            /* fenestra minuta: nihil pingendum */
            fenestra_dormire(16000);
            perge;
        }
        _tabulam_pingere(cursus);
        (vacuum)pictrix_tabulam_pingere(cursus->pictrix,
            cursus->tabula, VERUM);
        opus                = _nunc_ms() - nunc;
        cursus->ms_ultimum  = opus;
        cursus->ms_operis   += opus;
        cursus->ms_maximum  = opus > cursus->ms_maximum
            ? opus : cursus->ms_maximum;
        cursus->quadra++;
        si (!pictrix_praesentare(cursus->pictrix))
        {
            fprintf(stderr, "pictrix_specimen: praesentatio"
                " fracta\n");
            frange;
        }
    }
    imprimere("pictrix_specimen: finis: quadra %u in %.1f s"
        " (%.1f per secundam), opus medium %.2f ms, maximum"
        " %.2f ms\n",
        (insignatus integer)cursus->quadra,
        (_nunc_ms() - initium) / 1000.0,
        (f64)cursus->quadra * 1000.0 / (_nunc_ms() - initium + 0.001),
        cursus->quadra > ZEPHYRUM
            ? cursus->ms_operis / (f64)cursus->quadra : 0.0,
        cursus->ms_maximum);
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
        si (strcmp(argv[k], "-mollis") == ZEPHYRUM)
        {
            optiones->mollis = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine_mora") == ZEPHYRUM)
        {
            optiones->sine_mora = VERUM;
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
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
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
    character monitum[CCLVI];
     Optiones optiones;
       Cursus cursus;
          b32 bene;
          i32 monita;
          i32 viva;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_pictrix_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    memset(&cursus, ZEPHYRUM, magnitudo(cursus));
    cursus.piscina = piscina_generare_dynamicum("pictrix_specimen",
        MENSURA_PISCINAE);
    si (!cursus.piscina)
    {
        fprintf(stderr, "pictrix_specimen: memoria deest\n");
        redde I;
    }
    bene = _currere(&cursus, &optiones);
    si (!bene)
    {
        piscina_destruere(cursus.piscina);
        redde I;
    }
    si (   optiones.via_imaginis
        && !_imaginem_scribere(&cursus, optiones.via_imaginis))
    {
        fprintf(stderr, "pictrix_specimen: imago '%s' scribi non"
            " potest\n", optiones.via_imaginis);
        bene = FALSUM;
    }
    monita = pictrix_monita(cursus.pictrix);
    si (pictrix_monitum_legere(cursus.pictrix, ZEPHYRUM, monitum,
        (i32)magnitudo(monitum)) > ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: vigil: %s\n", monitum);
    }
    viva = pictrix_destruere(cursus.pictrix);
    fenestra_destruere(cursus.fenestra);
    imprimere("pictrix_specimen: monita vigilis %u, res vivae %u,"
        " meta %u x %u, mutationes %u\n",
        (insignatus integer)monita, (insignatus integer)viva,
        (insignatus integer)cursus.meta_lata,
        (insignatus integer)cursus.meta_alta,
        (insignatus integer)cursus.mutationes);
    piscina_destruere(cursus.piscina);
    redde bene && monita == ZEPHYRUM && viva == ZEPHYRUM
        ? ZEPHYRUM : I;
}
