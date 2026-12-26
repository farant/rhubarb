/* constitutio_valor.c - valor signatus, forma, iudicium; caput
 * include/constitutio_valor.h */

#include "constitutio_valor.h"
#include "utf8.h"

#include <stdio.h>
#include <string.h>

#define ID_MAXIMUM   CXXVIII
#define FIXUS_BASIS  65536

/* FLT_MAX IEEE 754 (float.h examini domestico ignotum est) */
#define FRACTUS_MAXIMUS  3.40282347e+38F

hic_manens constans character* constans TITULI_GENERUM[] = {
    "nullum", "veritas", "numerus", "fractus", "fixus", "textus",
    "referentia", "electio"
};


/* ==================================================
 * Causa
 * ================================================== */

interior chorda
_vacua (
    vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

/* chorda ex litteris STATICIS aut acervi (sine copia) */
interior chorda
_litterae (
    constans character* s)
{
    chorda c;
    unio {
        constans character* fons;
                        i8* datum;
    } u;

    u.fons     = s;
    c.datum    = u.datum;
    c.mensura  = (i32)strlen(s);
    redde c;
}

b32
constitutio_recusare (
       ConstitutioCausa* causa,
     constans character* forma,
                 chorda  a,
                 chorda  b,
                 chorda  c)
{
    chorda partes[III];
       i32 pars;
       i32 n;
       i32 i;

    si (!causa)
    {
        redde FALSUM;
    }
    partes[ZEPHYRUM]  = a;
    partes[I]         = b;
    partes[II]        = c;
    pars              = ZEPHYRUM;
    n                 = ZEPHYRUM;
    per (; *forma && n < CONSTITUTIO_CAUSA_MENSURA - I; forma++)
    {
        si (*forma != '%' || pars >= III)
        {
            causa->textus[n] = *forma;
            n++;
            perge;
        }
        per (i = ZEPHYRUM; i < partes[pars].mensura
            && n < CONSTITUTIO_CAUSA_MENSURA - I; i++)
        {
            causa->textus[n] = (character)partes[pars].datum[i];
            n++;
        }
        pars++;
    }
    causa->textus[n] = '\0';
    redde FALSUM;
}


/* ==================================================
 * Valor
 * ================================================== */

ConstitutioValor
constitutio_valor_nullus (
    vacuum)
{
    ConstitutioValor v;

    v.genus    = CONSTITUTIO_NULLUM;
    v.numerus  = ZEPHYRUM;
    v.fractus  = 0.0f;
    v.textus   = _vacua();
    redde v;
}

ConstitutioValor
constitutio_valor_veritas (
    b32 v)
{
    ConstitutioValor r;

    r          = constitutio_valor_nullus();
    r.genus    = CONSTITUTIO_VERITAS;
    r.numerus  = v ? I : ZEPHYRUM;
    redde r;
}

ConstitutioValor
constitutio_valor_numerus (
    s32 v)
{
    ConstitutioValor r;

    r          = constitutio_valor_nullus();
    r.genus    = CONSTITUTIO_NUMERUS;
    r.numerus  = v;
    redde r;
}

ConstitutioValor
constitutio_valor_fractus (
    f32 v)
{
    ConstitutioValor r;

    r          = constitutio_valor_nullus();
    r.genus    = CONSTITUTIO_FRACTUS;
    r.fractus  = v;
    redde r;
}

ConstitutioValor
constitutio_valor_fixus (
    s32 v)
{
    ConstitutioValor r;

    r          = constitutio_valor_nullus();
    r.genus    = CONSTITUTIO_FIXUS;
    r.numerus  = v;
    redde r;
}

ConstitutioValor
constitutio_valor_textus (
    chorda v)
{
    ConstitutioValor r;

    r         = constitutio_valor_nullus();
    r.genus   = CONSTITUTIO_TEXTUS;
    r.textus  = v;
    redde r;
}

ConstitutioValor
constitutio_valor_referentia (
    chorda id)
{
    ConstitutioValor r;

    r         = constitutio_valor_nullus();
    r.genus   = CONSTITUTIO_REFERENTIA;
    r.textus  = id;
    redde r;
}

ConstitutioValor
constitutio_valor_electio (
    chorda optio)
{
    ConstitutioValor r;

    r         = constitutio_valor_nullus();
    r.genus   = CONSTITUTIO_ELECTIO;
    r.textus  = optio;
    redde r;
}

ConstitutioValor
constitutio_valor_crudus (
    chorda textus)
{
    ConstitutioValor r;

    r         = constitutio_valor_nullus();
    r.textus  = textus;
    redde r;
}

interior b32
_textus_aequales (
    chorda a,
    chorda b)
{
    redde a.mensura == b.mensura
        && (a.mensura == ZEPHYRUM || a.datum == b.datum
        || memcmp(a.datum, b.datum, (size_t)a.mensura) == ZEPHYRUM);
}

b32
constitutio_valores_aequales (
    constans ConstitutioValor* a,
    constans ConstitutioValor* b)
{
    si (a->genus != b->genus)
    {
        redde FALSUM;
    }
    commutatio (a->genus)
    {
        casus CONSTITUTIO_FRACTUS:
            redde memcmp(&a->fractus, &b->fractus, magnitudo(f32))
                == ZEPHYRUM;
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
        casus CONSTITUTIO_ELECTIO:
            redde _textus_aequales(a->textus, b->textus);
        casus CONSTITUTIO_NULLUM:
        casus CONSTITUTIO_VERITAS:
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
        ordinarius:
            redde a->numerus == b->numerus;
    }
}

constans character*
constitutio_genus_titulus (
    ConstitutioGenus genus)
{
    si ((i32)genus > (i32)CONSTITUTIO_ELECTIO)
    {
        redde TITULI_GENERUM[ZEPHYRUM];
    }
    redde TITULI_GENERUM[genus];
}

ConstitutioGenus
constitutio_genus_ex_titulo (
    chorda titulus)
{
    i32 i;

    per (i = I; i <= (i32)CONSTITUTIO_ELECTIO; i++)
    {
        si (chorda_aequalis_literis(titulus, TITULI_GENERUM[i]))
        {
            redde (ConstitutioGenus)i;
        }
    }
    redde CONSTITUTIO_NULLUM;
}


/* ==================================================
 * Tituli et id
 * ================================================== */

interior b32
_minuscula (
    i8 c)
{
    redde c >= 'a' && c <= 'z';
}

interior b32
_cifra (
    i8 c)
{
    redde c >= '0' && c <= '9';
}

b32
constitutio_id_validum (
    chorda id)
{
    b32 initium;
    i32 i;
     i8 c;

    si (id.mensura == ZEPHYRUM || id.mensura > ID_MAXIMUM)
    {
        redde FALSUM;
    }
    initium = VERUM;
    per (i = ZEPHYRUM; i < id.mensura; i++)
    {
        c = id.datum[i];
        si (c == '.' || c == ':')
        {
            si (initium)
            {
                redde FALSUM;
            }
            initium = VERUM;
            perge;
        }
        si (   !_minuscula(c) && !_cifra(c) && c != '_' && c != '-'
            && !(c >= 'A' && c <= 'Z'))
        {
            redde FALSUM;
        }
        initium = FALSUM;
    }
    redde !initium;
}

b32
constitutio_titulus_validus (
    chorda titulus)
{
    b32 initium;
    i32 i;
     i8 c;

    si (titulus.mensura == ZEPHYRUM || titulus.mensura > ID_MAXIMUM)
    {
        redde FALSUM;
    }
    initium = VERUM;
    per (i = ZEPHYRUM; i < titulus.mensura; i++)
    {
        c = titulus.datum[i];
        si (initium)
        {
            si (!_minuscula(c))
            {
                redde FALSUM;
            }
            initium = FALSUM;
            perge;
        }
        si (c == '.')
        {
            initium = VERUM;
            perge;
        }
        si (!_minuscula(c) && !_cifra(c) && c != '_')
        {
            redde FALSUM;
        }
    }
    redde !initium;
}


/* ==================================================
 * Scriptio
 * ================================================== */

/* numerus fixus decimaliter, arithmetica integra sola: V loci
 * decimales gradum unum (1/65536) a proximo distinguunt */
interior vacuum
_fixum_scribere (
          s32  v,
    character* effusio)
{
    i64 moles;
    i64 centies;
    i32 pars;
    i32 n;

    moles    = v < ZEPHYRUM ? (i64)(-(s64)v) : (i64)v;
    centies  = (moles * 100000 + FIXUS_BASIS / II) / FIXUS_BASIS;
    pars     = (i32)(centies % 100000);
    sprintf(effusio, "%s%lu.%05lu", v < ZEPHYRUM ? "-" : "",
        (insignatus longus)(centies / 100000),
        (insignatus longus)pars);
    n = (i32)strlen(effusio);
    dum (n > ZEPHYRUM && effusio[n - I] == '0')
    {
        n--;
    }
    si (n > ZEPHYRUM && effusio[n - I] == '.')
    {
        n--;
    }
    effusio[n] = '\0';
}

interior vacuum
_fractum_scribere (
          f32  v,
    character* effusio)
{
        f64 lectus;
    integer loci;

    per (loci = VI; loci <= IX; loci++)
    {
        sprintf(effusio, "%.*g", loci, (f64)v);
        si (   chorda_ut_f64(_litterae(effusio), &lectus)
            && (f32)lectus == v)
        {
            redde;
        }
    }
}

chorda
constitutio_valorem_scribere (
    constans ConstitutioValor* valor,
                      Piscina* piscina)
{
    character effusio[LXIV];

    effusio[ZEPHYRUM] = '\0';
    commutatio (valor->genus)
    {
        casus CONSTITUTIO_VERITAS:
            redde chorda_ex_literis(valor->numerus ? "verum" : "falsum",
                piscina);
        casus CONSTITUTIO_NUMERUS:
            redde chorda_ex_s32(valor->numerus, piscina);
        casus CONSTITUTIO_FIXUS:
            _fixum_scribere(valor->numerus, effusio);
            redde chorda_ex_literis(effusio, piscina);
        casus CONSTITUTIO_FRACTUS:
            _fractum_scribere(valor->fractus, effusio);
            redde chorda_ex_literis(effusio, piscina);
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
        casus CONSTITUTIO_ELECTIO:
            redde valor->textus;
        casus CONSTITUTIO_NULLUM:
        ordinarius:
            redde _vacua();
    }
}


/* ==================================================
 * Iudicium
 * ================================================== */

interior b32
_extra_fines (
    constans ConstitutioForma* forma,
    constans ConstitutioValor* valor,
             ConstitutioCausa* causa)
{
    character v[LXIV];
    character minimum[LXIV];
    character maximum[LXIV];
          b32 fractus;
          b32 infra;
          b32 supra;

    fractus  = valor->genus == CONSTITUTIO_FRACTUS;
    infra    = forma->habet_minimum && (fractus
        ? valor->fractus < forma->minimum.fractus
        : valor->numerus < forma->minimum.numerus);
    supra    = forma->habet_maximum && (fractus
        ? valor->fractus > forma->maximum.fractus
        : valor->numerus > forma->maximum.numerus);
    si (!infra && !supra)
    {
        redde FALSUM;
    }
    v[ZEPHYRUM]        = '\0';
    minimum[ZEPHYRUM]  = '\0';
    maximum[ZEPHYRUM]  = '\0';
    si (fractus)
    {
        _fractum_scribere(valor->fractus, v);
        _fractum_scribere(forma->minimum.fractus, minimum);
        _fractum_scribere(forma->maximum.fractus, maximum);
    }
    alioquin si (valor->genus == CONSTITUTIO_FIXUS)
    {
        _fixum_scribere(valor->numerus, v);
        _fixum_scribere(forma->minimum.numerus, minimum);
        _fixum_scribere(forma->maximum.numerus, maximum);
    }
    alioquin
    {
        sprintf(v, "%d", (integer)valor->numerus);
        sprintf(minimum, "%d", (integer)forma->minimum.numerus);
        sprintf(maximum, "%d", (integer)forma->maximum.numerus);
    }
    (vacuum)constitutio_recusare(causa, "valor % extra fines [%, %]",
        _litterae(v), forma->habet_minimum ? _litterae(minimum)
        : _litterae("-"), forma->habet_maximum ? _litterae(maximum)
        : _litterae("-"));
    redde VERUM;
}

/* UTF-8 sanum, sine signis imperii praeter lineam et tabulam: aliter
 * textus per acta non redit */
interior b32
_textum_iudicare (
    constans ConstitutioForma* forma,
                       chorda  textus,
             ConstitutioCausa* causa)
{
     constans i8* p;
     constans i8* finis;
             s32  runa;

    si (   forma->habet_maximum
        && textus.mensura > (i32)forma->maximum.numerus)
    {
        character limes[XXXII];

        sprintf(limes, "%d", (integer)forma->maximum.numerus);
        redde constitutio_recusare(causa,
            "textus longior quam % octeti", _litterae(limes), _vacua(),
            _vacua());
    }
    si (textus.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    p      = textus.datum;
    finis  = p + textus.mensura;
    dum (p < finis)
    {
        runa = utf8_decodere(&p, finis);
        si (runa < ZEPHYRUM)
        {
            redde constitutio_recusare(causa, "textus UTF-8 non est",
                _vacua(), _vacua(), _vacua());
        }
        si (   (runa < XXXII && runa != '\n' && runa != '\t')
            || runa == 127)
        {
            redde constitutio_recusare(causa,
                "textus signum imperii continet", _vacua(), _vacua(),
                _vacua());
        }
    }
    redde VERUM;
}

b32
constitutio_valorem_iudicare (
    constans ConstitutioForma* forma,
             ConstitutioValor* valor,
             ConstitutioCausa* causa)
{
    i32 i;

    si (valor->genus != forma->genus)
    {
        redde constitutio_recusare(causa,
            "genus % datum, % declaratum",
            _litterae(constitutio_genus_titulus(valor->genus)),
            _litterae(constitutio_genus_titulus(forma->genus)),
            _vacua());
    }
    commutatio (forma->genus)
    {
        casus CONSTITUTIO_VERITAS:
            valor->numerus = valor->numerus ? I : ZEPHYRUM;
            redde VERUM;
        casus CONSTITUTIO_FRACTUS:
            /* NaN sibi impar est */
            si (   valor->fractus != valor->fractus
                || valor->fractus > FRACTUS_MAXIMUS
                || valor->fractus < -FRACTUS_MAXIMUS)
            {
                redde constitutio_recusare(causa,
                    "fractus finitus non est (NaN aut infinitum)",
                    _vacua(), _vacua(), _vacua());
            }
            si (_extra_fines(forma, valor, causa))
            {
                redde FALSUM;
            }
            si (valor->fractus == 0.0f)
            {
                valor->fractus = 0.0f;
            }
            redde VERUM;
        casus CONSTITUTIO_NUMERUS:
        casus CONSTITUTIO_FIXUS:
            redde !_extra_fines(forma, valor, causa);
        casus CONSTITUTIO_TEXTUS:
            redde _textum_iudicare(forma, valor->textus, causa);
        casus CONSTITUTIO_REFERENTIA:
            si (   valor->textus.mensura > ZEPHYRUM
                && !constitutio_id_validum(valor->textus))
            {
                redde constitutio_recusare(causa,
                    "id recordi malum: '%'", valor->textus, _vacua(),
                    _vacua());
            }
            redde VERUM;
        casus CONSTITUTIO_ELECTIO:
            per (i = ZEPHYRUM; i < forma->optionum; i++)
            {
                si (_textus_aequales(valor->textus, forma->optiones[i]))
                {
                    valor->numerus  = (s32)i;
                    valor->textus   = forma->optiones[i];
                    redde VERUM;
                }
            }
            redde constitutio_recusare(causa,
                "'%' inter optiones non est", valor->textus, _vacua(),
                _vacua());
        casus CONSTITUTIO_NULLUM:
        ordinarius:
            redde constitutio_recusare(causa, "genus nullum", _vacua(),
                _vacua(), _vacua());
    }
}


/* ==================================================
 * Lectio
 * ================================================== */

/* [-]cifrae[.cifrae] ad fixum proximum (dimidium a zephyro);
 * arithmetica integra. FALSUM si forma mala aut extra s32 */
interior b32
_fixum_legere (
    chorda  t,
       s32* exitus)
{
    i64 integrum;
    i64 pars;
    i64 basis;
    i64 moles;
    i32 i;
    i32 cifrae;
    b32 negativus;

    i          = ZEPHYRUM;
    negativus  = t.mensura > ZEPHYRUM && t.datum[ZEPHYRUM] == '-';
    si (negativus)
    {
        i = I;
    }
    integrum  = ZEPHYRUM;
    cifrae    = ZEPHYRUM;
    per (; i < t.mensura && _cifra(t.datum[i]); i++)
    {
        integrum = integrum * X + (i64)(t.datum[i] - '0');
        cifrae++;
        si (integrum > FIXUS_BASIS)
        {
            redde FALSUM;
        }
    }
    pars   = ZEPHYRUM;
    basis  = I;
    si (cifrae > ZEPHYRUM && i < t.mensura && t.datum[i] == '.')
    {
        cifrae = ZEPHYRUM;
        per (i++; i < t.mensura && _cifra(t.datum[i]); i++)
        {
            cifrae++;
            /* XII loci: ultra eos nihil mutatur */
            si (cifrae <= XII)
            {
                pars   = pars * X + (i64)(t.datum[i] - '0');
                basis  = basis * X;
            }
        }
    }
    si (cifrae == ZEPHYRUM || i != t.mensura)
    {
        redde FALSUM;
    }
    moles = integrum * FIXUS_BASIS
        + (pars * FIXUS_BASIS * II + basis) / (basis * II);
    si (moles > (i64)2147483647 + (negativus ? I : ZEPHYRUM))
    {
        redde FALSUM;
    }
    *exitus = negativus ? (s32)(-(s64)moles) : (s32)moles;
    redde VERUM;
}

/* hexadecimalia et "nan" strtod legeret: hic non licent */
interior b32
_decimalis_est (
    chorda textus)
{
    i32 i;

    per (i = ZEPHYRUM; i < textus.mensura; i++)
    {
        si (   !textus.datum[i] || !strchr("0123456789.eE+-",
                (integer)textus.datum[i]))
        {
            redde FALSUM;
        }
    }
    redde textus.mensura > ZEPHYRUM;
}

b32
constitutio_valorem_legere (
    constans ConstitutioForma* forma,
                       chorda  textus,
             ConstitutioValor* exitus,
             ConstitutioCausa* causa)
{
    ConstitutioValor v;
                 f64 lectus;
                 b32 sanum;

    v        = constitutio_valor_nullus();
    v.genus  = forma->genus;
    sanum    = VERUM;
    commutatio (forma->genus)
    {
        casus CONSTITUTIO_VERITAS:
            v.numerus = chorda_aequalis_literis(textus, "verum")
                      ? I : ZEPHYRUM;
            sanum = v.numerus != ZEPHYRUM
                || chorda_aequalis_literis(textus, "falsum");
            frange;
        casus CONSTITUTIO_NUMERUS:
            sanum = chorda_ut_s32(textus, &v.numerus);
            frange;
        casus CONSTITUTIO_FIXUS:
            sanum = _fixum_legere(textus, &v.numerus);
            frange;
        casus CONSTITUTIO_FRACTUS:
            sanum = _decimalis_est(textus)
                && chorda_ut_f64(textus, &lectus);
            si (sanum)
            {
                /* conversio extra fines f32 in C89 indefinita est */
                si (   lectus != lectus || lectus > (f64)FRACTUS_MAXIMUS
                    || lectus < -(f64)FRACTUS_MAXIMUS)
                {
                    redde constitutio_recusare(causa,
                        "fractus finitus non est: '%'", textus,
                        _vacua(), _vacua());
                }
                v.fractus = (f32)lectus;
            }
            frange;
        casus CONSTITUTIO_TEXTUS:
        casus CONSTITUTIO_REFERENTIA:
        casus CONSTITUTIO_ELECTIO:
            v.textus = textus;
            frange;
        casus CONSTITUTIO_NULLUM:
        ordinarius:
            frange;
    }
    si (!sanum)
    {
        redde constitutio_recusare(causa, "'%' % non est", textus,
            _litterae(constitutio_genus_titulus(forma->genus)),
            _vacua());
    }
    si (!constitutio_valorem_iudicare(forma, &v, causa))
    {
        redde FALSUM;
    }
    *exitus = v;
    redde VERUM;
}
