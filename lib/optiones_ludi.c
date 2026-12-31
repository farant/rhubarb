/* optiones_ludi.c - vide optiones_ludi.h */

#include "optiones_ludi.h"
#include "chorda_aedificator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ubi descriptiones in auxilio incipiunt */
#define COLUMNA  26

interior b32
_queri (
         OptionesCausa* causa,
    constans character* titulus,
    constans character* quid,
    constans character* valor)
{
    sprintf(causa->textus, "%.60s: %.80s%s%.80s", titulus, quid,
        valor ? " " : "", valor ? valor : "");
    redde FALSUM;
}

/* totus textus numerus integer sit; NIHIL et vacuus recusantur. Manu
 * lectus, quia strtol longum reddit, qui in Windows XXXII bitorum
 * est: numerum nimium ibi tacite ad finem suum contraheret */
interior b32
_longum_legere (
    constans character* textus,
                   s64* valor)
{
    s64 maximus  = (s64)(~(i64)ZEPHYRUM >> I);
    s64 n        = ZEPHYRUM;
    b32 negativus;

    si (!textus)
    {
        redde FALSUM;
    }
    negativus = *textus == '-';
    si (*textus == '-' || *textus == '+')
    {
        textus++;
    }
    si (!*textus)
    {
        redde FALSUM;
    }
    per (; *textus; textus++)
    {
        s64 cifra = (s64)(*textus - '0');

        si (cifra < 0 || cifra > 9 || n > (maximus - cifra) / 10)
        {
            redde FALSUM;
        }
        n = n * 10 + cifra;
    }
    *valor = negativus ? -n : n;
    redde VERUM;
}

interior b32
_numerum_legere (
    constans character* textus,
                   s32* valor)
{
    s64 n;

    si (   !_longum_legere(textus, &n) || n > 2147483647
        || n < -2147483647)
    {
        redde FALSUM;
    }
    *valor = (s32)n;
    redde VERUM;
}

interior b32
_fractum_legere (
    constans character* textus,
                   f64* valor)
{
    character* finis;

    si (!textus || !textus[ZEPHYRUM])
    {
        redde FALSUM;
    }
    *valor = strtod(textus, &finis);
    /* nec infinitum nec "nan" */
    redde !*finis && *valor > -1.0e30 && *valor < 1.0e30;
}

/* fines absentes nihil cohibent; numeri integri sine f64 iudicantur,
 * qui ultra LIII bitos rotundat */
interior b32
_longus_intra_fines (
    constans OptioLudi* o,
                   s64  valor)
{
    s64 finis;

    si (_longum_legere(o->minimum, &finis) && valor < finis)
    {
        redde FALSUM;
    }
    redde !(_longum_legere(o->maximum, &finis) && valor > finis);
}

interior b32
_fractus_intra_fines (
    constans OptioLudi* o,
                   f64  valor)
{
    f64 finis;

    si (_fractum_legere(o->minimum, &finis) && valor < finis)
    {
        redde FALSUM;
    }
    redde !(_fractum_legere(o->maximum, &finis) && valor > finis);
}

/* finis qui legi non potest tacite nihil cohiberet: hic recusatur */
interior b32
_fines_sani (
    constans OptioLudi* o)
{
    s64 n;
    f64 f;

    commutatio (o->genus)
    {
        casus OPTIO_NUMERUS:
        casus OPTIO_LONGUS:
        casus OPTIO_MAGNITUDO:
            si (o->maximum && !_longum_legere(o->maximum, &n))
            {
                redde FALSUM;
            }
            redde !o->minimum || (_longum_legere(o->minimum, &n)
                && _longus_intra_fines(o, n));
        casus OPTIO_FRACTUS:
            si (o->maximum && !_fractum_legere(o->maximum, &f))
            {
                redde FALSUM;
            }
            redde !o->minimum || (_fractum_legere(o->minimum, &f)
                && _fractus_intra_fines(o, f));
        casus OPTIO_VEXILLUM:
        casus OPTIO_NEGATIO:
        casus OPTIO_VERITAS:
        casus OPTIO_TEXTUS:
        casus OPTIO_SERIES:
        ordinarius:
            redde !o->minimum && !o->maximum;
    }
}

interior b32
_magnitudinem_legere (
    constans OptioLudi* o,
    constans character* textus,
                   i32* latera)
{
    constans character* x = strchr(textus, 'x');
             character  prius[XVI];
                   s32  a;
                   s32  b;

    si (!x || x - textus >= XVI)
    {
        redde FALSUM;
    }
    memcpy(prius, textus, (memoriae_index)(x - textus));
    prius[x - textus] = '\0';
    si (   !_numerum_legere(prius, &a) || !_numerum_legere(x + I, &b)
        || a <= 0 || b <= 0 || !_longus_intra_fines(o, (s64)a)
        || !_longus_intra_fines(o, (s64)b))
    {
        redde FALSUM;
    }
    latera[ZEPHYRUM]  = (i32)a;
    latera[I]         = (i32)b;
    redde VERUM;
}

/* @sedes NIHIL: solum iudicare */
interior b32
_valorem_ponere (
    constans OptioLudi* o,
    constans character* textus,
                vacuum* sedes)
{
     i8* locus = sedes ? (i8*)sedes + o->locus : NIHIL;
    s32  n;
    s64  m;
    f64  f;
    i32  latera[II];

    commutatio (o->genus)
    {
        casus OPTIO_VERITAS:
            si (strcmp(textus, "0") && strcmp(textus, "1"))
            {
                redde FALSUM;
            }
            si (locus)
            {
                *(b32*)(vacuum*)locus = textus[ZEPHYRUM] == '1';
            }
            redde VERUM;
        casus OPTIO_NUMERUS:
            si (!_numerum_legere(textus, &n) || !_longus_intra_fines(o,
                (s64)n))
            {
                redde FALSUM;
            }
            si (locus)
            {
                *(s32*)(vacuum*)locus = n;
            }
            redde VERUM;
        casus OPTIO_LONGUS:
            si (!_longum_legere(textus, &m) || !_longus_intra_fines(o,
                m))
            {
                redde FALSUM;
            }
            si (locus)
            {
                *(s64*)(vacuum*)locus = m;
            }
            redde VERUM;
        casus OPTIO_FRACTUS:
            si (   !_fractum_legere(textus, &f)
                || !_fractus_intra_fines(o, f))
            {
                redde FALSUM;
            }
            si (locus)
            {
                *(f32*)(vacuum*)locus = (f32)f;
            }
            redde VERUM;
        casus OPTIO_TEXTUS:
            si (locus)
            {
                *(constans character**)(vacuum*)locus = textus;
            }
            redde VERUM;
        casus OPTIO_MAGNITUDO:
            si (!_magnitudinem_legere(o, textus, latera))
            {
                redde FALSUM;
            }
            si (locus)
            {
                memcpy(locus, latera, magnitudo(latera));
            }
            redde VERUM;
        casus OPTIO_SERIES:
            si (locus)
            {
                OptionumSeries* s = (OptionumSeries*)(vacuum*)locus;

                si (s->numerus >= OPTIONES_LUDI_SERIES)
                {
                    redde FALSUM;
                }
                s->valores[s->numerus++] = textus;
            }
            redde VERUM;
        casus OPTIO_VEXILLUM:
        casus OPTIO_NEGATIO:
        ordinarius:
            redde FALSUM;
    }
}

/* optio @tituli et pars eius; NIHIL si ignota */
interior constans OptioLudi*
_invenire (
    constans OptionesPars* partes,
                      i32  numerus,
       constans character* titulus,
                      i32* pars)
{
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < numerus; p++)
    {
        per (k = ZEPHYRUM; k < partes[p].numerus; k++)
        {
            si (strcmp(partes[p].tabula[k].titulus, titulus)
                == ZEPHYRUM)
            {
                *pars = p;
                redde &partes[p].tabula[k];
            }
        }
    }
    redde NIHIL;
}

b32
optiones_ludi_probare (
    constans OptionesPars* partes,
                      i32  numerus,
            OptionesCausa* causa)
{
    i32 p;
    i32 k;

    memset(causa, ZEPHYRUM, magnitudo(*causa));
    per (p = ZEPHYRUM; p < numerus; p++)
    {
        per (k = ZEPHYRUM; k < partes[p].numerus; k++)
        {
            constans OptioLudi* o = &partes[p].tabula[k];
                           i32  pars;

            si (o->titulus[ZEPHYRUM] != '-' || !o->descriptio)
            {
                redde _queri(causa, o->titulus,
                    "an option needs a leading - and a help line",
                    NIHIL);
            }
            si (_invenire(partes, numerus, o->titulus, &pars) != o)
            {
                redde _queri(causa, o->titulus, "declared twice, in",
                    partes[p].titulus);
            }
            si (!_fines_sani(o))
            {
                redde _queri(causa, o->titulus,
                    "the limits cannot be read or do not fit its kind",
                    NIHIL);
            }
            si (   o->praestitutum && (o->genus == OPTIO_SERIES
                || !_valorem_ponere(o, o->praestitutum, NIHIL)))
            {
                redde _queri(causa, o->titulus,
                    "the default does not fit:", o->praestitutum);
            }
        }
    }
    redde VERUM;
}

interior vacuum
_praestituta_ponere (
    constans OptionesPars* partes,
                      i32  numerus)
{
    i32 p;
    i32 k;

    per (p = ZEPHYRUM; p < numerus; p++)
    {
        per (k = ZEPHYRUM; k < partes[p].numerus; k++)
        {
            constans OptioLudi* o = &partes[p].tabula[k];
                            i8* locus = (i8*)partes[p].sedes + o->locus;

            si (o->genus == OPTIO_VEXILLUM)
            {
                *(b32*)(vacuum*)locus = FALSUM;
            }
            alioquin si (o->genus == OPTIO_SERIES)
            {
                memset(locus, ZEPHYRUM, magnitudo(OptionumSeries));
            }
            alioquin si (o->praestitutum)
            {
                (vacuum)_valorem_ponere(o, o->praestitutum,
                    partes[p].sedes);
            }
        }
    }
}

/* quid valor recusatus esse debuerit */
interior b32
_valorem_recusare (
         OptionesCausa* causa,
    constans OptioLudi* o,
    constans character* valor)
{
    character quid[LXXX];

    si (o->genus == OPTIO_SERIES)
    {
        redde _queri(causa, o->titulus, "given too often", NIHIL);
    }
    si (o->minimum && o->maximum)
    {
        sprintf(quid, "takes %.12s from %.20s to %.20s, not",
            o->argumentum ? o->argumentum : "a value", o->minimum,
            o->maximum);
    }
    alioquin
    {
        sprintf(quid, "takes %.12s, not", o->argumentum
            ? o->argumentum : "0 or 1");
    }
    redde _queri(causa, o->titulus, quid, valor);
}

b32
optiones_ludi_legere (
    constans OptionesPars*  partes,
                      i32   numerus,
                  integer   argc,
     character* constans*   argv,
            OptionesCausa*  causa)
{
    integer k;

    si (!optiones_ludi_probare(partes, numerus, causa))
    {
        redde FALSUM;
    }
    _praestituta_ponere(partes, numerus);
    per (k = I; k < argc; k++)
    {
        constans OptioLudi* o;
                       i32  pars = ZEPHYRUM;

        si (   strcmp(argv[k], "-usus")  == ZEPHYRUM
            || strcmp(argv[k], "-help")  == ZEPHYRUM
            || strcmp(argv[k], "--help") == ZEPHYRUM)
        {
            causa->usus = VERUM;
            redde FALSUM;
        }
        o = _invenire(partes, numerus, argv[k], &pars);
        si (!o)
        {
            redde _queri(causa, argv[k], "no such option", NIHIL);
        }
        si (o->genus == OPTIO_VEXILLUM || o->genus == OPTIO_NEGATIO)
        {
            *(b32*)(vacuum*)((i8*)partes[pars].sedes + o->locus)
                = o->genus == OPTIO_VEXILLUM;
            perge;
        }
        si (k + I >= argc)
        {
            redde _queri(causa, argv[k], "needs a value", NIHIL);
        }
        si (!_valorem_ponere(o, argv[k + I], partes[pars].sedes))
        {
            redde _valorem_recusare(causa, o, argv[k + I]);
        }
        k++;
    }
    redde VERUM;
}

chorda
optiones_ludi_usus (
       constans character* ludus,
    constans OptionesPars* partes,
                      i32  numerus,
                  Piscina* piscina)
{
    ChordaAedificator* a = chorda_aedificator_creare(piscina, M);
                  i32  p;
                  i32  k;

    (vacuum)chorda_aedificator_appendere_literis(a, "usage: ");
    (vacuum)chorda_aedificator_appendere_literis(a, ludus);
    (vacuum)chorda_aedificator_appendere_literis(a, " [options]\n");
    per (p = ZEPHYRUM; p < numerus; p++)
    {
        (vacuum)chorda_aedificator_appendere_literis(a, "\n");
        (vacuum)chorda_aedificator_appendere_literis(a,
            partes[p].titulus);
        (vacuum)chorda_aedificator_appendere_literis(a, ":\n");
        per (k = ZEPHYRUM; k < partes[p].numerus; k++)
        {
            constans OptioLudi* o = &partes[p].tabula[k];
                     character  caput[LXXX];

            sprintf(caput, "  %.40s %.20s", o->titulus, o->argumentum
                ? o->argumentum : "");
            (vacuum)chorda_aedificator_appendere_literis(a, caput);
            (vacuum)chorda_aedificator_appendere_repetita(a, ' ',
                strlen(caput) < COLUMNA ? COLUMNA - (i32)strlen(caput)
                : I);
            (vacuum)chorda_aedificator_appendere_literis(a,
                o->descriptio);
            si (o->praestitutum && o->praestitutum[ZEPHYRUM])
            {
                (vacuum)chorda_aedificator_appendere_literis(a, " (");
                (vacuum)chorda_aedificator_appendere_literis(a,
                    o->praestitutum);
                (vacuum)chorda_aedificator_appendere_literis(a, ")");
            }
            (vacuum)chorda_aedificator_appendere_literis(a, "\n");
        }
    }
    redde chorda_aedificator_finire(a);
}
