/* constitutio_tabella.c - vide constitutio_tabella.h */

#include "constitutio_tabella.h"
#include "chorda.h"
#include <stdio.h>
#include <string.h>

#define MARGO        VI
#define LINEA        X
#define COLUMNA      CC                  /* ubi valores stant */
#define UMBRA        RGB(X, XIV, XX)
#define ELECTUS      RGB(CCLV, CCXX, CXX)
#define SOLITUS      RGB(CC, CCVIII, CCXII)
#define MUTATUS      RGB(CXXX, CCXXX, CLXX)

/* estne @titulus inter verba @possessores? */
interior b32
_inter_possessores (
                chorda  titulus,
    constans character* possessores)
{
    constans character* s = possessores;

    dum (*s)
    {
        i32 n = (i32)strcspn(s, " ");

        si (   n == titulus.mensura
            && memcmp(s, titulus.datum, (memoriae_index)n) == ZEPHYRUM)
        {
            redde VERUM;
        }
        s += n;
        s += strspn(s, " ");
    }
    redde FALSUM;
}

b32
constitutio_tabella_initiare (
     ConstitutioTabella* t,
            Constitutio* tabula,
     constans character* possessores)
{
    ConstitutioDescriptio d;
                      i32 ansa;

    memset(t, ZEPHYRUM, magnitudo(*t));
    t->tabula = tabula;
    per (ansa = I; constitutio_describere(tabula, ansa, &d)
        && t->numerus < CONSTITUTIO_TABELLA_MAXIMA; ansa++)
    {
        ConstitutioGenus g = d.forma.genus;

        si (   _inter_possessores(d.possessor, possessores)
            && (g == CONSTITUTIO_VERITAS || g == CONSTITUTIO_NUMERUS
                || g == CONSTITUTIO_FRACTUS))
        {
            t->ansae[t->numerus++] = ansa;
        }
    }
    redde t->numerus > ZEPHYRUM;
}

vacuum
constitutio_tabella_inscribere (
                       ConstitutioTabella* t,
    constans ConstitutioTabellaInscriptio* inscriptiones,
                                      i32  numerus)
{
    t->inscriptiones = inscriptiones;
    t->inscriptionum = inscriptiones ? numerus : ZEPHYRUM;
}

/* inscriptio valoris @titulus, aut NIHIL */
interior constans ConstitutioTabellaInscriptio*
_inscriptio (
    constans ConstitutioTabella* t,
                         chorda  titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < t->inscriptionum; k++)
    {
        si (chorda_aequalis_literis(titulus,
            t->inscriptiones[k].titulus))
        {
            redde &t->inscriptiones[k];
        }
    }
    redde NIHIL;
}

vacuum
constitutio_tabella_movere (
    ConstitutioTabella* t,
                   s32  gradus)
{
    s32 nova = (s32)t->electa + gradus;

    nova       = nova < ZEPHYRUM ? ZEPHYRUM : nova;
    nova       = nova >= (s32)t->numerus ? (s32)t->numerus - I : nova;
    t->electa  = nova < ZEPHYRUM ? ZEPHYRUM : (i32)nova;
}

/* mensura nominis usque ad punctum alterum */
interior chorda
_pars (
    constans ConstitutioTabella* t,
                            i32  index)
{
    ConstitutioDescriptio d;
                      i32 k;
                      i32 puncta = ZEPHYRUM;
                   chorda pars;

    memset(&pars, ZEPHYRUM, magnitudo(pars));
    si (!constitutio_describere(t->tabula, t->ansae[index], &d))
    {
        redde pars;
    }
    pars = d.titulus;
    per (k = ZEPHYRUM; k < pars.mensura; k++)
    {
        si (pars.datum[k] == '.' && ++puncta == II)
        {
            frange;
        }
    }
    /* nomina sine puncto altero partem unam faciunt */
    pars.mensura = puncta == II ? k : ZEPHYRUM;
    redde pars;
}

vacuum
constitutio_tabella_saltare (
    ConstitutioTabella* t,
                   s32  directio)
{
    chorda hic;
       i32 k = t->electa;

    si (t->numerus == ZEPHYRUM)
    {
        redde;
    }
    hic = _pars(t, k);
    si (directio > ZEPHYRUM)
    {
        dum (k + I < t->numerus && chorda_aequalis(_pars(t, k), hic))
        {
            k++;
        }
        t->electa = k;
        redde;
    }
    dum (k > ZEPHYRUM && chorda_aequalis(_pars(t, k), hic))
    {
        k--;
    }
    hic = _pars(t, k);
    dum (k > ZEPHYRUM && chorda_aequalis(_pars(t, k - I), hic))
    {
        k--;
    }
    t->electa = k;
}

/* grex unius operationis; valor nullus: tollitur */
interior b32
_committere (
    ConstitutioTabella* t,
    constans character* titulus,
      ConstitutioValor  valor,
                   s64  tempus,
               Piscina* piscina)
{
    ConstitutioAuctor  auctor;
     ConstitutioCausa  causa;
      ConstitutioGrex* grex;
               chorda  scriptus;

    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("tabella", piscina);
    auctor.tempus = tempus;
    grex = constitutio_gregem_incipere(t->tabula, CONSTITUTIO_MANUS,
        &auctor, piscina);
    si (!grex)
    {
        redde FALSUM;
    }
    si (valor.genus == CONSTITUTIO_NULLUM)
    {
        constitutio_grex_tollere(grex, titulus);
    }
    alioquin
    {
        constitutio_grex_ponere(grex, titulus, valor);
    }
    si (!constitutio_gregem_committere(grex, &causa))
    {
        redde FALSUM;
    }
    valor     = constitutio_valor_ansae(t->tabula, t->ansae[t->electa]);
    scriptus  = constitutio_valorem_scribere(&valor, piscina);
    sprintf(t->mutata, "%.60s %.*s", titulus,
        (integer)(scriptus.mensura < XXX ? scriptus.mensura : XXX),
        (constans character*)scriptus.datum);
    redde VERUM;
}

interior s32
_rotundare (
    f32 x)
{
    redde x < 0.0f ? -(s32)(0.5f - x) : (s32)(x + 0.5f);
}

b32
constitutio_tabella_mutare (
    ConstitutioTabella* t,
                   s32  gradus,
                   s64  tempus,
               Piscina* piscina)
{
    ConstitutioDescriptio d;
         ConstitutioValor v;

    si (   t->numerus == ZEPHYRUM || !constitutio_describere(t->tabula,
        t->ansae[t->electa], &d))
    {
        redde FALSUM;
    }
    v = constitutio_valor_ansae(t->tabula, t->ansae[t->electa]);
    si (d.forma.genus == CONSTITUTIO_VERITAS)
    {
        v = constitutio_valor_veritas(!v.numerus);
    }
    alioquin si (d.forma.genus == CONSTITUTIO_NUMERUS)
    {
        s32 prior = v.numerus;
        s32 novus = prior + gradus * (d.forma.habet_gradum
            ? d.forma.gradus.numerus : I);

        si (d.forma.habet_minimum && novus < d.forma.minimum.numerus)
        {
            novus = d.forma.minimum.numerus;
        }
        si (d.forma.habet_maximum && novus > d.forma.maximum.numerus)
        {
            novus = d.forma.maximum.numerus;
        }
        si (novus == prior)
        {
            redde FALSUM;
        }
        v = constitutio_valor_numerus(novus);
    }
    alioquin
    {
        f32 passus = d.forma.habet_gradum ? d.forma.gradus.fractus
            : 0.1f;
        f32 prior  = v.fractus;
        f32 novus;

        /* ad multiplum gradus proximum, centesimis millesimis purum */
        novus = (f32)_rotundare((f32)(_rotundare(prior / passus)
            + gradus) * passus * 10000.0f) / 10000.0f;
        si (d.forma.habet_minimum && novus < d.forma.minimum.fractus)
        {
            novus = d.forma.minimum.fractus;
        }
        si (d.forma.habet_maximum && novus > d.forma.maximum.fractus)
        {
            novus = d.forma.maximum.fractus;
        }
        si (novus == prior)
        {
            redde FALSUM;
        }
        v = constitutio_valor_fractus(novus);
    }
    redde _committere(t, chorda_ut_cstr(d.titulus, piscina), v, tempus,
        piscina);
}

b32
constitutio_tabella_ordinare (
    ConstitutioTabella* t,
                   s64  tempus,
               Piscina* piscina)
{
    ConstitutioDescriptio d;

    si (   t->numerus == ZEPHYRUM || !constitutio_describere(t->tabula,
        t->ansae[t->electa], &d))
    {
        redde FALSUM;
    }
    redde _committere(t, chorda_ut_cstr(d.titulus, piscina),
        constitutio_valor_nullus(), tempus, piscina);
}

interior vacuum
_scribere (
    TabulaPixelorum* pixela,
                i32  x,
                i32  y,
             chorda  textus,
                i32  color)
{
    tabula_pixelorum_pingere_chordam(pixela, x + I, y + I, textus,
        UMBRA);
    tabula_pixelorum_pingere_chordam(pixela, x, y, textus, color);
}

/* quod lusor pro nomine legit; @f NIHIL: nomen ipsum */
interior chorda
_titulus_lusoris (
    constans ConstitutioTabellaInscriptio* f,
                                   chorda  titulus,
                                  Piscina* piscina)
{
    redde f && f->inscriptio ? chorda_ex_literis(f->inscriptio, piscina)
        : titulus;
}

/* quod lusor pro valore legit: verba solum veritatis mutantur */
interior chorda
_valor_lusoris (
    constans ConstitutioTabellaInscriptio* f,
                constans ConstitutioValor* v,
                                  Piscina* piscina)
{
    si (   f && f->negatum && f->affirmatum
        && v->genus == CONSTITUTIO_VERITAS)
    {
        redde chorda_ex_literis(v->numerus ? f->affirmatum : f->negatum,
            piscina);
    }
    redde constitutio_valorem_scribere(v, piscina);
}

/* @textum in lineas inter verba dividere, ab @y deorsum; verbum linea
 * longius ipsum secatur */
interior vacuum
_scribere_divisum (
    TabulaPixelorum* pixela,
                i32  y,
             chorda  textus,
                i32  color)
{
    i32 spatium = (i32)pixela->latitudo > II * MARGO
        ? (i32)pixela->latitudo - II * MARGO : I;

    dum (textus.mensura > ZEPHYRUM)
    {
        chorda linea    = textus;
           i32 divisio  = textus.mensura;
           i32 sequens;

        dum (   linea.mensura > I
             && fons_latitudo_chordae(linea, I) > spatium)
        {
            linea.mensura--;
        }
        si (linea.mensura < textus.mensura)
        {
            divisio = linea.mensura;
            dum (divisio > ZEPHYRUM && textus.datum[divisio] != ' ')
            {
                divisio--;
            }
            divisio = divisio > ZEPHYRUM ? divisio : linea.mensura;
        }
        linea.mensura = divisio;
        _scribere(pixela, MARGO, y, linea, color);
        sequens = divisio;
        dum (   sequens < textus.mensura
             && textus.datum[sequens] == ' ')
        {
            sequens++;
        }
        textus.datum    += sequens;
        textus.mensura  -= sequens;
        y               += LINEA;
    }
}

vacuum
constitutio_tabella_pingere (
    ConstitutioTabella* t,
       TabulaPixelorum* pixela,
                   i32  y,
                   i32  linearum,
               Piscina* piscina)
{
    ConstitutioDescriptio d;
                      i32 k;

    si (t->numerus == ZEPHYRUM || linearum == ZEPHYRUM)
    {
        redde;
    }
    si (t->electa < t->prima)
    {
        t->prima = t->electa;
    }
    si (t->electa >= t->prima + linearum)
    {
        t->prima = t->electa + I - linearum;
    }
    per (k = t->prima; k < t->numerus && k < t->prima + linearum; k++)
    {
        ConstitutioValor v = constitutio_valor_ansae(t->tabula,
            t->ansae[k]);
                     i32 linea = y + (k - t->prima) * LINEA;
                     i32 color;

        si (!constitutio_describere(t->tabula, t->ansae[k], &d))
        {
            perge;
        }
        color = k == t->electa ? ELECTUS
            : (constitutio_valores_aequales(&v, &d.praestitutum)
                ? SOLITUS : MUTATUS);
        _scribere(pixela, MARGO, linea,
            _titulus_lusoris(_inscriptio(t, d.titulus), d.titulus,
            piscina), color);
        _scribere(pixela, COLUMNA, linea,
            _valor_lusoris(_inscriptio(t, d.titulus), &v, piscina),
            color);
    }
    si (constitutio_describere(t->tabula, t->ansae[t->electa], &d))
    {
        _scribere_divisum(pixela, y + linearum * LINEA + I,
            d.descriptio, ELECTUS);
    }
}
