/* pagina_exemplaris.c - vide pagina_exemplaris.h */

#include "pagina_exemplaris.h"
#include "chorda.h"
#include "filum.h"
#include "utf8.h"
#include "fusura.h"
#include "lineamenta.h"
#include "atramentum.h"
#include <stdio.h>
#include <string.h>

#define PAGINA_LATITUDO   1440
#define MARGO             48
#define SECTIO_ALTITUDO   140
#define SECTIONES_MAXIMAE XXXII
#define CAMPI             IV
#define VIA_MAXIMA        M
#define SPATIUM_INTER     24        /* inter magnitudines parvas */

#define MAGNA             48
#define LECTIO_PIXELA     20
#define LECTIO_SUPRA      48
#define GLOSSA_PIXELA     22
#define GLOSSA_INFRA      32

#define COLOR_CHARTAE     0xFBF8F1u
#define COLOR_ATRAMENTI   0x1D1A16u
#define COLOR_TITULI      0x9A3B26u

nomen structura {
     chorda campi[CAMPI];
     Fusura fons;
        b32 sinistrorsum;
        b32 verba;           /* verba notata, linea una */
} Sectio;

nomen structura {
         Imago* imago;
       Piscina* piscina;        /* paginae */
       Piscina* glypharum;      /* post glypham quamque vacatur */
    Lineamenta  semita;
} Pagina;

hic_manens constans i32 PARVAE[] = { XXIV, XVI, XII };

interior b32
_viam_componere (
              character* via,
     constans character* directorium,
                 chorda  titulus)
{
    memoriae_index n = strlen(directorium);
    memoriae_index m = (memoriae_index)titulus.mensura;

    si (n + m + II > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    memcpy(via, directorium, n);
    via[n] = '/';
    memcpy(via + n + I, titulus.datum, m);
    via[n + I + m] = '\0';
    redde VERUM;
}

/* linea TSV in campos; reddit octetos consumptos */
interior i32
_lineam_legere (
     constans i8* datum,
             i32  mensura,
          Sectio* s,
             b32* plena)
{
    i32 campus   = ZEPHYRUM;
    i32 initium  = ZEPHYRUM;
    i32 k;

    *plena = FALSUM;
    per (k = ZEPHYRUM; k <= mensura; k++)
    {
        b32 finis = (b32)(k == mensura || datum[k] == '\n');

        si (finis || datum[k] == '\t')
        {
            si (campus < CAMPI)
            {
                /* chorda textum non mutat: solum legitur */
                memcpy(&s->campi[campus].datum, &datum,
                    magnitudo(datum));
                s->campi[campus].datum    += initium;
                s->campi[campus].mensura  = k - initium;
                /* CRLF toleratur */
                si (   finis && k > initium && datum[k - I] == '\r')
                {
                    s->campi[campus].mensura--;
                }
            }
            campus++;
            initium = k + I;
        }
        si (finis)
        {
            *plena = (b32)(campus == CAMPI);
            redde k < mensura ? k + I : mensura;
        }
    }
    redde mensura;
}

interior s64
_progressus_pixelis (
    constans Fusura* f,
                s64  summa,
                i32  pixela)
{
    s64 divisor = (s64)f->unitates;

    /* summa >= 0: progressus insignati sunt */
    redde (summa * (s64)pixela * ATRAMENTUM_PIXELUM + divisor / II)
        / divisor;
}

/* latitudo lineae in pixelis, sursum rotundata */
interior s32
_latitudo (
    constans Fusura* f,
             chorda  textus,
                i32  pixela)
{
    constans i8* q      = textus.datum;
    constans i8* finis  = textus.datum + textus.mensura;
            s64  summa  = ZEPHYRUM;

    dum (q < finis)
    {
        summa += fusura_progressus(f, fusura_glypha(f,
            utf8_decodere(&q, finis)));
    }
    redde (s32)((_progressus_pixelis(f, summa, pixela)
        + ATRAMENTUM_PIXELUM - I) / ATRAMENTUM_PIXELUM);
}

/* Linea a margine x (sinistro aut, si sinistrorsum, dextro) in linea
 * basis y. Reddit latitudinem in pixelis. Positiones ex SUMMA
 * progressuum computantur, ergo rotundationes non accumulantur. */
interior s32
_lineam_pingere (
             Pagina* p,
    constans Fusura* f,
             chorda  textus,
                i32  pixela,
                b32  sinistrorsum,
                s32  x,
                s32  y,
                i32  color)
{
    constans i8* q      = textus.datum;
    constans i8* finis  = textus.datum + textus.mensura;
            i32* glyphae  = (i32*)piscina_allocare(p->piscina,
                ((memoriae_index)textus.mensura + I) * magnitudo(i32));
            s32 latitudo  = _latitudo(f, textus, pixela);
            i32 numerus   = ZEPHYRUM;
            s64 summa     = ZEPHYRUM;
            i32 k;

    dum (q < finis)
    {
        /* octeti mali: glypha ZEPHYRUM (capsa vacua) */
        glyphae[numerus] = fusura_glypha(f, utf8_decodere(&q, finis));
        numerus++;
    }
    x = sinistrorsum ? x - latitudo : x;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
               i32 glypha = glyphae[sinistrorsum ? numerus - I - k : k];
               s64 calamus = _progressus_pixelis(f, summa, pixela);
        Atramentum a;

        si (   lineamenta_glyphae(&p->semita, f, glypha)
            && atramentum_pingere(&a, &p->semita, f->unitates,
                pixela * ATRAMENTUM_PIXELUM,
                (i32)(calamus % ATRAMENTUM_PIXELUM), p->glypharum))
        {
            atramentum_miscere(&a, p->imago->pixela, p->imago->latitudo,
                p->imago->altitudo,
                x + (s32)(calamus / ATRAMENTUM_PIXELUM), y, color,
                CCLV);
        }
        piscina_vacare(p->glypharum);
        summa += fusura_progressus(f, glypha);
    }
    redde latitudo;
}

/* pars textus usque ad signum c aut finem; residuum post signum */
interior chorda
_usque (
    chorda* residuum,
       i32  c)
{
    chorda pars  = *residuum;
       i32 k     = ZEPHYRUM;

    dum (k < residuum->mensura && (i32)residuum->datum[k] != c)
    {
        k++;
    }
    pars.mensura       = k;
    k                  = k < residuum->mensura ? k + I : k;
    residuum->datum    += k;
    residuum->mensura  -= k;
    redde pars;
}

/* Verba notata: {verbum|lectio|glossa}. Lectio (furigana) supra,
 * glossa infra, utraque in medio verbi; verbum spatium accipit si nota
 * latior est. Campus vacuus: nulla nota (verbum nondum collectum). */
interior vacuum
_verba_pingere (
             Pagina* p,
    constans Fusura* f,
    constans Fusura* fons_glossae,
             chorda  textus,
                s32  x,
                s32  y)
{
    dum (textus.mensura > ZEPHYRUM)
    {
        chorda notatum;
        chorda verbum;
        chorda lectio;
           s32 verbi;
           s32 lectionis;
           s32 glossae;
           s32 cellula;

        verbum  = _usque(&textus, '{');
        x      += _lineam_pingere(p, f, verbum, MAGNA, FALSUM, x, y,
            COLOR_ATRAMENTI);
        si (textus.mensura == ZEPHYRUM)
        {
            redde;
        }
        notatum    = _usque(&textus, '}');
        verbum     = _usque(&notatum, '|');
        lectio     = _usque(&notatum, '|');
        verbi      = _latitudo(f, verbum, MAGNA);
        lectionis  = _latitudo(f, lectio, LECTIO_PIXELA);
        glossae    = _latitudo(fons_glossae, notatum, GLOSSA_PIXELA);
        cellula    = verbi > lectionis ? verbi : lectionis;
        cellula    = cellula > glossae ? cellula : glossae;
        (vacuum)_lineam_pingere(p, f, verbum, MAGNA, FALSUM,
            x + (cellula - verbi) / II, y, COLOR_ATRAMENTI);
        (vacuum)_lineam_pingere(p, f, lectio, LECTIO_PIXELA, FALSUM,
            x + (cellula - lectionis) / II, y - LECTIO_SUPRA,
            COLOR_ATRAMENTI);
        (vacuum)_lineam_pingere(p, fons_glossae, notatum,
            GLOSSA_PIXELA, FALSUM, x + (cellula - glossae) / II,
            y + GLOSSA_INFRA, COLOR_TITULI);
        x += cellula;
    }
}

interior vacuum
_sectionem_pingere (
             Pagina* p,
    constans Sectio* s,
    constans Fusura* fons_titulorum,
                s32  y)
{
    s32 margo  = s->sinistrorsum ? PAGINA_LATITUDO - MARGO : MARGO;
    s32 x      = margo;
    i32 k;

    (vacuum)_lineam_pingere(p, fons_titulorum, s->campi[II], XVI,
        FALSUM, MARGO, y + XVI, COLOR_TITULI);
    si (s->verba)
    {
        _verba_pingere(p, &s->fons, fons_titulorum, s->campi[III],
            margo, y + 88);
        redde;
    }
    (vacuum)_lineam_pingere(p, &s->fons, s->campi[III], MAGNA,
        s->sinistrorsum, margo, y + 68, COLOR_ATRAMENTI);
    per (k = ZEPHYRUM; k < magnitudo(PARVAE) / magnitudo(PARVAE[0]);
        k++)
    {
        s32 latitudo = _lineam_pingere(p, &s->fons, s->campi[III],
            PARVAE[k], s->sinistrorsum, x, y + 108, COLOR_ATRAMENTI)
            + SPATIUM_INTER;

        x += s->sinistrorsum ? -latitudo : latitudo;
    }
}

interior b32
_sectiones_legere (
     constans character*  directorium,
                 Sectio*  sectiones,
                    i32*  numerus,
     constans character** causa,
                Piscina*  piscina)
{
    character via[VIA_MAXIMA];
       chorda index;
       chorda octeti;
          i32 locus = ZEPHYRUM;

    *numerus       = ZEPHYRUM;
    index.datum    = NIHIL;
    index.mensura  = ZEPHYRUM;
    si (strlen(directorium) + XVI > VIA_MAXIMA)
    {
        *causa = "folder path is too long";
        redde FALSUM;
    }
    sprintf(via, "%s/specimen.tsv", directorium);
    index = filum_legere_totum(via, piscina);
    dum (locus < index.mensura && *numerus < SECTIONES_MAXIMAE)
    {
        Sectio* s = &sectiones[*numerus];
           b32  plena;

        locus += _lineam_legere(index.datum + locus,
            index.mensura - locus, s, &plena);
        si (!plena)
        {
            perge;
        }
        s->sinistrorsum = (b32)(s->campi[I].mensura > ZEPHYRUM
            && s->campi[I].datum[ZEPHYRUM] == 's');
        s->verba        = (b32)(s->campi[I].mensura > ZEPHYRUM
            && s->campi[I].datum[ZEPHYRUM] == 'v');
        si (!_viam_componere(via, directorium, s->campi[ZEPHYRUM]))
        {
            *causa = "font file name is too long";
            redde FALSUM;
        }
        octeti = filum_legere_totum(via, piscina);
        si (fusura_aperire(&s->fons, octeti.datum, octeti.mensura,
                ZEPHYRUM) != FUSURA_BONA)
        {
            *causa = "a font named in specimen.tsv is missing or"
                " damaged";
            redde FALSUM;
        }
        (*numerus)++;
    }
    si (*numerus == ZEPHYRUM)
    {
        *causa = "specimen.tsv is missing or empty";
        redde FALSUM;
    }
    redde VERUM;
}

b32
pagina_exemplaris_pingere (
     constans character*  directorium,
                  Imago*  imago,
     constans character** causa,
                Piscina*  piscina)
{
    Pagina  p;
    Sectio* sectiones = (Sectio*)piscina_allocare(piscina,
        SECTIONES_MAXIMAE * magnitudo(Sectio));
       i32 numerus;
       i32 k;

    si (!_sectiones_legere(directorium, sectiones, &numerus, causa,
            piscina))
    {
        redde FALSUM;
    }
    imago->latitudo = PAGINA_LATITUDO;
    imago->altitudo = numerus * SECTIO_ALTITUDO + II * MARGO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)imago->latitudo * imago->altitudo * IV);
    per (k = ZEPHYRUM; k < imago->latitudo * imago->altitudo; k++)
    {
        imago->pixela[k * IV]        = (i8)(COLOR_CHARTAE >> XVI);
        imago->pixela[k * IV + I]    = (i8)((COLOR_CHARTAE >> VIII)
            & 0xFFu);
        imago->pixela[k * IV + II]   = (i8)(COLOR_CHARTAE & 0xFFu);
        imago->pixela[k * IV + III]  = CCLV;
    }
    p.imago    = imago;
    p.piscina  = piscina;
    p.glypharum  = piscina_generare_dynamicum("glyphae specimenis",
        MXXIV * MXXIV);
    si (!p.glypharum)
    {
        *causa = "out of memory";
        redde FALSUM;
    }
    lineamenta_initiare(&p.semita, piscina);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        /* tituli Anglici: fons primus paginae */
        _sectionem_pingere(&p, &sectiones[k], &sectiones[0].fons,
            (s32)(MARGO + k * SECTIO_ALTITUDO));
    }
    piscina_destruere(p.glypharum);
    redde VERUM;
}
