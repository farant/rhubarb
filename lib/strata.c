/* strata.c - STRATA MACHINAE: lector inclusionum, lector declarationis,
 * iudicium; caput include/strata.h
 */
#include "strata.h"
#include "chorda_aedificator.h"
#include "internamentum.h"
#include "tabula_dispersa.h"
#include "stml.h"
#include <string.h>


/* ==================================================
 * Lectio inclusionum
 * ================================================== */

nomen structura {
    chorda textus;
       i32 locus;
       i32 linea;
} StrataCursor;

interior character
_octetus (
    constans StrataCursor* k,
                      i32  ultra)
{
    si (k->locus + ultra >= k->textus.mensura)
    {
        redde '\0';
    }
    redde (character)k->textus.datum[k->locus + ultra];
}

/* '\' ante finem lineae: longitudo iuncturae, aliter 0 */
interior i32
_iunctura (
    constans StrataCursor* k)
{
    si (_octetus(k, ZEPHYRUM) != '\\')
    {
        redde ZEPHYRUM;
    }
    si (_octetus(k, I) == '\n')
    {
        redde II;
    }
    si (_octetus(k, I) == '\r' && _octetus(k, II) == '\n')
    {
        redde III;
    }
    redde ZEPHYRUM;
}

/* commentarium aut iuncturam hic incipientem transire */
interior b32
_commentarium_transire (
    StrataCursor* k)
{
    i32 iunctura = _iunctura(k);

    si (iunctura > ZEPHYRUM)
    {
        k->locus += iunctura;
        k->linea++;
        redde VERUM;
    }
    si (_octetus(k, ZEPHYRUM) != '/')
    {
        redde FALSUM;
    }
    si (_octetus(k, I) == '*')
    {
        k->locus += II;
        dum (k->locus < k->textus.mensura)
        {
            si (   _octetus(k, ZEPHYRUM) == '*'
                && _octetus(k, I)        == '/')
            {
                k->locus += II;
                redde VERUM;
            }
            si (_octetus(k, ZEPHYRUM) == '\n')
            {
                k->linea++;
            }
            k->locus++;
        }
        redde VERUM;
    }
    si (_octetus(k, I) == '/')
    {
        dum (   k->locus < k->textus.mensura
             && _octetus(k, ZEPHYRUM) != '\n')
        {
            iunctura = _iunctura(k);
            si (iunctura > ZEPHYRUM)
            {
                k->locus += iunctura;
                k->linea++;
            }
            alioquin
            {
                k->locus++;
            }
        }
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_spatium_est (
    character c)
{
    redde c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v';
}

/* spatia et commentaria intra directivam */
interior vacuum
_spatia_transire (
    StrataCursor* k)
{
    dum (k->locus < k->textus.mensura)
    {
        si (_spatium_est(_octetus(k, ZEPHYRUM)))
        {
            k->locus++;
        }
        alioquin si (!_commentarium_transire(k))
        {
            redde;
        }
    }
}

/* litterae aut character: usque ad signum par aut finem lineae */
interior vacuum
_litteras_transire (
    StrataCursor* k)
{
    character signum = _octetus(k, ZEPHYRUM);

    k->locus++;
    dum (   k->locus < k->textus.mensura
         && _octetus(k, ZEPHYRUM) != '\n')
    {
        character c = _octetus(k, ZEPHYRUM);

        si (_iunctura(k) > ZEPHYRUM)
        {
            k->locus += _iunctura(k);
            k->linea++;
        }
        alioquin si (c == '\\')
        {
            k->locus += II;
        }
        alioquin
        {
            k->locus++;
            si (c == signum)
            {
                redde;
            }
        }
    }
}

/* cursor in '#': directivam legere, inclusionem addere */
interior vacuum
_directivam_legere (
    StrataCursor* k,
             Xar* inclusiones)
{
    StrataInclusio* inclusio;
            chorda  verbum;
               i32  linea    = k->linea;
               i32  initium;
         character  clausura;

    k->locus++;
    _spatia_transire(k);
    initium = k->locus;
    dum (   (   _octetus(k, ZEPHYRUM) >= 'a'
             && _octetus(k, ZEPHYRUM) <= 'z')
         || _octetus(k, ZEPHYRUM) == '_')
    {
        k->locus++;
    }
    verbum = chorda_sectio(k->textus, initium, k->locus);
    si (   !chorda_aequalis_literis(verbum, "include")
        && !chorda_aequalis_literis(verbum, "include_next")
        && !chorda_aequalis_literis(verbum, "import"))
    {
        redde;
    }
    _spatia_transire(k);
    inclusio            = (StrataInclusio*)xar_addere(inclusiones);
    inclusio->linea     = linea;
    inclusio->angulata  = _octetus(k, ZEPHYRUM) == '<';
    inclusio->obscura   = FALSUM;
    clausura            = inclusio->angulata ? '>' : '"';
    si (inclusio->angulata || _octetus(k, ZEPHYRUM) == '"')
    {
        k->locus++;
    }
    alioquin
    {
        inclusio->obscura = VERUM;
    }
    initium = k->locus;
    dum (   k->locus < k->textus.mensura
         && _octetus(k, ZEPHYRUM) != '\n'
         && _octetus(k, ZEPHYRUM) != '\r'
         && (   inclusio->obscura
             || _octetus(k, ZEPHYRUM) != clausura))
    {
        k->locus++;
    }
    inclusio->titulus = chorda_sectio(k->textus, initium, k->locus);
    si (!inclusio->obscura)
    {
        si (_octetus(k, ZEPHYRUM) == clausura)
        {
            k->locus++;
        }
        alioquin
        {
            inclusio->obscura = VERUM;
        }
    }
}

Xar*
strata_inclusiones_legere (
      chorda  textus,
     Piscina* piscina)
{
             Xar* inclusiones = xar_creare(piscina,
                 (i32)magnitudo(StrataInclusio));
    StrataCursor k;
             b32 initium_lineae = VERUM;

    k.textus  = textus;
    k.locus   = ZEPHYRUM;
    k.linea   = I;
    dum (k.locus < textus.mensura)
    {
        character c = _octetus(&k, ZEPHYRUM);

        si (c == '\n')
        {
            k.locus++;
            k.linea++;
            initium_lineae = VERUM;
        }
        alioquin si (_spatium_est(c))
        {
            k.locus++;
        }
        alioquin si (_commentarium_transire(&k))
        {
            perge;
        }
        alioquin si (c == '#' && initium_lineae)
        {
            initium_lineae = FALSUM;
            _directivam_legere(&k, inclusiones);
        }
        alioquin
        {
            initium_lineae = FALSUM;
            si (c == '"' || c == '\'')
            {
                _litteras_transire(&k);
            }
            alioquin
            {
                k.locus++;
            }
        }
    }
    redde inclusiones;
}


/* ==================================================
 * Declaratio
 * ================================================== */

nomen structura {
    chorda  titulus;
       i32  ordo;          /* ab I, ab imo; externum: 0 */
       b32  declarandae;   /* familiae usus suos declarant */
       Xar* patet;         /* externum: strata quibus patet; chorda */
    chorda  conspectus;    /* via documenti; vacua: nullum */
} StrataStratum;

nomen structura {
    chorda  titulus;
       i32  linea;
       Xar* utitur;        /* chorda */
       Xar* usi;           /* b32, utitur parallela */
} StrataFamilia;

nomen structura {
           chorda  titulus;
              i32  linea;
    StrataStratum* stratum;
    StrataFamilia* familia;
              b32  alienus;   /* extra include/ et lib/ (vendor/) */
              b32  visus;     /* plagula eius lecta */
              b32  monstratus;   /* in conspectu scriptus */
} StrataModulus;

nomen structura {
           chorda  via;
    StrataModulus* modulus;
} StrataPlagula;

nomen structura {
               Piscina* piscina;
                chorda  via;           /* declarationis */
                   Xar* suffixa;       /* chorda: _windows ... */
                   Xar* strata;        /* StrataStratum* */
                   Xar* familiae;      /* StrataFamilia* */
                   Xar* moduli;        /* StrataModulus* */
        TabulaDispersa* tabula;        /* titulus -> StrataModulus* */
        TabulaDispersa* propriae;      /* via -> StrataModulus* */
                   i32  summum;        /* ordo strati supremi */
     ChordaAedificator* causae;
                   i32  causarum;
        StrataIudicium* iudicium;
} StrataOpus;

interior vacuum
_causa (
             StrataOpus* o,
                    i32  linea,
     constans character* ante,
                 chorda  medium,
     constans character* post)
{
    si (o->causarum > ZEPHYRUM)
    {
        chorda_aedificator_appendere_character(o->causae, '\n');
    }
    o->causarum++;
    chorda_aedificator_appendere_chorda(o->causae, o->via);
    si (linea > ZEPHYRUM)
    {
        chorda_aedificator_appendere_character(o->causae, ':');
        chorda_aedificator_appendere_i32(o->causae, linea);
    }
    chorda_aedificator_appendere_literis(o->causae, ": ");
    chorda_aedificator_appendere_literis(o->causae, ante);
    chorda_aedificator_appendere_chorda(o->causae, medium);
    chorda_aedificator_appendere_literis(o->causae, post);
}

/* valor attributi; absens: chorda vacua */
interior chorda
_valor (
             StmlNodus* nodus,
    constans character* titulus)
{
    chorda* v = stml_attributum_capere(nodus, titulus);
    chorda  vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    redde v != NIHIL ? *v : vacua;
}

interior chorda
_necessarium (
            StrataOpus* o,
             StmlNodus* nodus,
    constans character* titulus)
{
    chorda v = _valor(nodus, titulus);

    si (v.mensura == ZEPHYRUM)
    {
        _causa(o, nodus->linea, "attributum '",
            chorda_ex_literis(titulus, o->piscina), "' abest");
    }
    redde v;
}

/* verba spatiis aut lineis divisa: Xar de chorda */
interior Xar*
_verba (
      chorda  valor,
     Piscina* piscina)
{
    Xar* verba    = xar_creare(piscina, (i32)magnitudo(chorda));
    i32  initium  = ZEPHYRUM;
    i32  i;

    per (i = ZEPHYRUM; i <= valor.mensura; i++)
    {
        si (   i == valor.mensura || valor.datum[i] == '\n'
            || _spatium_est((character)valor.datum[i]))
        {
            si (i > initium)
            {
                *(chorda*)xar_addere(verba) = chorda_sectio(valor,
                    initium, i);
            }
            initium = i + I;
        }
    }
    redde verba;
}

/* vocabulum clausum: error scripturae numquam tacet (familiae= male
 * scriptum regulam solveret) */
interior vacuum
_attributa_probare (
                 StrataOpus* o,
                  StmlNodus* nodus,
    constans character* constans* nota)
{
    i32 i;
    i32 j;

    per (i = ZEPHYRUM;
        nodus->attributa != NIHIL && i < xar_numerus(nodus->attributa);
        i++)
    {
        StmlAttributum* a = (StmlAttributum*)xar_obtinere(
            nodus->attributa, i);
        b32 notum = FALSUM;

        per (j = ZEPHYRUM; nota[j] != NIHIL; j++)
        {
            notum = notum || chorda_aequalis_literis(*a->titulus,
                nota[j]);
        }
        si (!notum)
        {
            _causa(o, nodus->linea, "attributum ignotum '",
                *a->titulus, "'");
        }
    }
}

hic_manens constans character* constans NOTA_PARTIUM[] = {
    "suffixa", NIHIL
};
hic_manens constans character* constans NOTA_STRATI[] = {
    "titulus", "descriptio", "familiae", "conspectus", NIHIL
};
hic_manens constans character* constans NOTA_EXTERNI[] = {
    "titulus", "descriptio", "patet", NIHIL
};
hic_manens constans character* constans NOTA_FAMILIAE[] = {
    "titulus", "descriptio", "moduli", "plagulae", "utitur", "aliena",
    NIHIL
};
hic_manens constans character* constans NOTA_EXCEPTIONIS[] = {
    "ex", "ad", "gradus", "causa", NIHIL
};

interior StrataModulus*
_modulum_addere (
       StrataOpus* o,
           chorda  titulus,
              i32  linea,
    StrataStratum* stratum,
    StrataFamilia* familia,
              b32  alienus)
{
    StrataModulus* m;

    si (tabula_dispersa_continet(o->tabula, titulus))
    {
        _causa(o, linea, "modulus '", titulus, "' bis declaratus");
        redde NIHIL;
    }
    m = (StrataModulus*)piscina_allocare(o->piscina,
        (memoriae_index)magnitudo(StrataModulus));
    m->titulus                               = titulus;
    m->linea                                 = linea;
    m->stratum                               = stratum;
    m->familia                               = familia;
    m->alienus                               = alienus;
    m->visus                                 = FALSUM;
    m->monstratus                            = FALSUM;
    *(StrataModulus**)xar_addere(o->moduli)  = m;
    (vacuum)tabula_dispersa_inserere(o->tabula, titulus, m);
    redde m;
}

/* via sine extensione: "tools/x.c" -> "tools/x" */
interior chorda
_sine_extensione (
    chorda via)
{
    i32 i;

    per (i = via.mensura; i > ZEPHYRUM; i--)
    {
        si (via.datum[i - I] == '/')
        {
            frange;
        }
        si (via.datum[i - I] == '.')
        {
            redde chorda_sectio(via, ZEPHYRUM, i - I);
        }
    }
    redde via;
}

interior StrataFamilia*
_familiam_invenire (
    constans StrataOpus* o,
                 chorda  titulus)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(o->familiae); i++)
    {
        StrataFamilia* f = *(StrataFamilia**)xar_obtinere(o->familiae,
            i);

        si (chorda_aequalis(f->titulus, titulus))
        {
            redde f;
        }
    }
    redde NIHIL;
}

interior vacuum
_familiam_legere (
       StrataOpus* o,
        StmlNodus* nodus,
    StrataStratum* stratum)
{
    StrataFamilia* f = (StrataFamilia*)piscina_allocare(o->piscina,
        (memoriae_index)magnitudo(StrataFamilia));
              Xar* tituli = _verba(_valor(nodus, "moduli"),
                  o->piscina);
              Xar* plagulae = _verba(_valor(nodus, "plagulae"),
                  o->piscina);
              b32 alienus = stml_attributum_habet(nodus, "aliena");
              i32 i;

    _attributa_probare(o, nodus, NOTA_FAMILIAE);
    f->titulus  = _necessarium(o, nodus, "titulus");
    f->linea    = nodus->linea;
    f->utitur   = _verba(_valor(nodus, "utitur"), o->piscina);
    f->usi      = xar_creare(o->piscina, (i32)magnitudo(b32));
    per (i = ZEPHYRUM; i < xar_numerus(f->utitur); i++)
    {
        *(b32*)xar_addere(f->usi) = FALSUM;
    }
    si (xar_numerus(f->utitur) > ZEPHYRUM && !stratum->declarandae)
    {
        _causa(o, nodus->linea, "familia '", f->titulus,
            "': utitur= solum in strato familiae=\"declarandae\"");
    }
    si (_familiam_invenire(o, f->titulus) != NIHIL)
    {
        _causa(o, nodus->linea, "familia '", f->titulus,
            "' bis declarata");
    }
    *(StrataFamilia**)xar_addere(o->familiae) = f;

    si (   xar_numerus(tituli)   == ZEPHYRUM
        && xar_numerus(plagulae) == ZEPHYRUM)
    {
        _causa(o, nodus->linea, "familia '", f->titulus,
            "' sine modulis");
    }
    per (i = ZEPHYRUM; i < xar_numerus(tituli); i++)
    {
        (vacuum)_modulum_addere(o, *(chorda*)xar_obtinere(tituli, i),
            nodus->linea, stratum, f, alienus);
    }
    per (i = ZEPHYRUM; i < xar_numerus(plagulae); i++)
    {
               chorda  via = *(chorda*)xar_obtinere(plagulae, i);
        StrataModulus* m = _modulum_addere(o, _sine_extensione(via),
            nodus->linea, stratum, f, FALSUM);

        si (m != NIHIL)
        {
            (vacuum)tabula_dispersa_inserere(o->propriae, via, m);
        }
    }
}

interior vacuum
_stratum_legere (
    StrataOpus* o,
     StmlNodus* nodus,
           b32  externum)
{
    StrataStratum* s = (StrataStratum*)piscina_allocare(o->piscina,
        (memoriae_index)magnitudo(StrataStratum));
              i32 i;

    _attributa_probare(o, nodus, externum ? NOTA_EXTERNI
        : NOTA_STRATI);
    s->titulus  = _necessarium(o, nodus, "titulus");
    s->ordo     = externum ? ZEPHYRUM : ++o->summum;
    s->declarandae  = chorda_aequalis_literis(_valor(nodus,
        "familiae"), "declarandae");
    s->conspectus  = _valor(nodus, "conspectus");
    s->patet       = _verba(_valor(nodus, "patet"), o->piscina);
    si (   !s->declarandae
        && _valor(nodus, "familiae").mensura > ZEPHYRUM)
    {
        _causa(o, nodus->linea, "familiae= ignotum '", _valor(nodus,
            "familiae"), "' (notum: declarandae)");
    }
    *(StrataStratum**)xar_addere(o->strata) = s;

    per (i = ZEPHYRUM; i < stml_numerus_liberorum(nodus); i++)
    {
        StmlNodus* n = stml_liberum_ad_indicem(nodus, i);

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (!chorda_aequalis_literis(*n->titulus, "familia"))
        {
            _causa(o, n->linea, "elementum ignotum '", *n->titulus,
                "'");
            perge;
        }
        _familiam_legere(o, n, s);
    }
}

interior vacuum
_exceptionem_legere (
    StrataOpus* o,
     StmlNodus* nodus)
{
    StrataExceptio* e = (StrataExceptio*)xar_addere(
        o->iudicium->exceptiones);

    _attributa_probare(o, nodus, NOTA_EXCEPTIONIS);
    e->ex      = _necessarium(o, nodus, "ex");
    e->ad      = _necessarium(o, nodus, "ad");
    e->gradus  = _necessarium(o, nodus, "gradus");
    e->causa   = _necessarium(o, nodus, "causa");
    e->linea   = nodus->linea;
    e->usus    = ZEPHYRUM;
}

/* utitur= et patet= nomina nota nominant */
interior vacuum
_nomina_probare (
    StrataOpus* o)
{
    i32 i;
    i32 j;
    i32 k;

    per (i = ZEPHYRUM; i < xar_numerus(o->familiae); i++)
    {
        StrataFamilia* f = *(StrataFamilia**)xar_obtinere(o->familiae,
            i);

        per (j = ZEPHYRUM; j < xar_numerus(f->utitur); j++)
        {
            chorda t = *(chorda*)xar_obtinere(f->utitur, j);

            si (_familiam_invenire(o, t) == NIHIL)
            {
                _causa(o, f->linea, "utitur= familiam ignotam '", t,
                    "' nominat");
            }
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(o->strata); i++)
    {
        StrataStratum* s = *(StrataStratum**)xar_obtinere(o->strata,
            i);

        per (j = ZEPHYRUM; j < xar_numerus(s->patet); j++)
        {
            chorda t      = *(chorda*)xar_obtinere(s->patet, j);
               b32 notum  = FALSUM;

            per (k = ZEPHYRUM; k < xar_numerus(o->strata); k++)
            {
                notum = notum || chorda_aequalis(t,
                    (*(StrataStratum**)xar_obtinere(o->strata, k))
                        ->titulus);
            }
            si (!notum)
            {
                _causa(o, ZEPHYRUM, "patet= stratum ignotum '", t,
                    "' nominat");
            }
        }
    }
}

interior vacuum
_declarationem_legere (
    StrataOpus* o,
        chorda  textus)
{
    StmlResultus r = stml_legere(textus, o->piscina,
        internamentum_creare(o->piscina));
             i32 i;

    si (!r.successus || r.elementum_radix == NIHIL)
    {
        _causa(o, r.linea_erroris, "STML illegibile", _valor(NIHIL,
            ""), "");
        redde;
    }
    si (!chorda_aequalis_literis(*r.elementum_radix->titulus,
            "strata"))
    {
        _causa(o, r.elementum_radix->linea, "radix '",
            *r.elementum_radix->titulus, "' non est 'strata'");
        redde;
    }
    per (i = ZEPHYRUM; i < stml_numerus_liberorum(r.elementum_radix);
        i++)
    {
        StmlNodus* n = stml_liberum_ad_indicem(r.elementum_radix, i);

        si (n->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
        si (chorda_aequalis_literis(*n->titulus, "partes"))
        {
            _attributa_probare(o, n, NOTA_PARTIUM);
            o->suffixa = _verba(_necessarium(o, n, "suffixa"),
                o->piscina);
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "stratum"))
        {
            _stratum_legere(o, n, FALSUM);
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "externum"))
        {
            _stratum_legere(o, n, VERUM);
        }
        alioquin si (chorda_aequalis_literis(*n->titulus, "exceptio"))
        {
            _exceptionem_legere(o, n);
        }
        alioquin
        {
            _causa(o, n->linea, "elementum ignotum '", *n->titulus,
                "'");
        }
    }
    si (o->summum == ZEPHYRUM)
    {
        _causa(o, ZEPHYRUM, "nullum stratum declaratum", _valor(NIHIL,
            ""), "");
    }
    _nomina_probare(o);
}


/* ==================================================
 * Iudicium
 * ================================================== */

/* basis -> modulus declaratus: ipsa, aut sine suffixo hospitis */
interior StrataModulus*
_modulum_invenire (
    constans StrataOpus* o,
                 chorda  basis)
{
    vacuum* m;
       i32  i;

    si (tabula_dispersa_invenire(o->tabula, basis, &m))
    {
        redde (StrataModulus*)m;
    }
    per (i = ZEPHYRUM; i < xar_numerus(o->suffixa); i++)
    {
        chorda s = *(chorda*)xar_obtinere(o->suffixa, i);

        si (   basis.mensura > s.mensura
            && chorda_terminatur(basis, s)
            && tabula_dispersa_invenire(o->tabula, chorda_sectio(basis,
                ZEPHYRUM, basis.mensura - s.mensura), &m))
        {
            redde (StrataModulus*)m;
        }
    }
    redde NIHIL;
}

/* pars viae post '/' ultimum */
interior chorda
_basis (
    chorda via)
{
    i32 i;

    per (i = via.mensura; i > ZEPHYRUM; i--)
    {
        si (via.datum[i - I] == '/')
        {
            redde chorda_sectio(via, i, via.mensura);
        }
    }
    redde via;
}

/* include/X.h, lib/X.h .c .m: directorium ipsum, nihil infra */
interior b32
_bibliothecae_est (
    chorda via)
{
    chorda basis      = _basis(via);
       i32 longitudo  = via.mensura - basis.mensura;
    chorda radix      = chorda_sectio(via, ZEPHYRUM, longitudo);
    chorda titulus    = _sine_extensione(basis);
    chorda extensio   = chorda_sectio(basis, titulus.mensura,
        basis.mensura);

    redde (   chorda_aequalis_literis(radix, "include/")
           || chorda_aequalis_literis(radix, "lib/"))
        && (   chorda_aequalis_literis(extensio, ".h")
            || chorda_aequalis_literis(extensio, ".c")
            || chorda_aequalis_literis(extensio, ".m"));
}

interior vacuum
_vitium (
           StrataOpus* o,
    StrataVitiumGenus  genus,
               chorda  via,
                  i32  linea,
    ChordaAedificator* causa)
{
    StrataVitium* v = (StrataVitium*)xar_addere(o->iudicium->vitia);

    v->genus  = genus;
    v->via    = via;
    v->linea  = linea;
    v->causa  = chorda_aedificator_finire(causa);
}

/* "genitores (stratum 3 supellex)" */
interior vacuum
_modulum_scribere (
         ChordaAedificator* a,
    constans StrataModulus* m)
{
    chorda_aedificator_appendere_chorda(a, m->titulus);
    si (m->stratum->ordo == ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, " (extra strata: ");
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(a, " (stratum ");
        chorda_aedificator_appendere_i32(a, m->stratum->ordo);
        chorda_aedificator_appendere_character(a, ' ');
    }
    chorda_aedificator_appendere_chorda(a, m->stratum->titulus);
    chorda_aedificator_appendere_character(a, ')');
}

interior b32
_in_verbis (
    constans Xar* verba,
          chorda  verbum)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(verba); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(verba, i), verbum))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_stratum_licet (
    constans StrataStratum* ex,
    constans StrataStratum* ad)
{
    si (ad->ordo == ZEPHYRUM)
    {
        redde _in_verbis(ad->patet, ex->titulus);
    }
    redde ad->ordo <= ex->ordo;
}

/* exceptio par (ex, ad)? usum numerat */
interior b32
_excipitur (
    constans StrataOpus* o,
                 chorda  ex,
                 chorda  ad)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(o->iudicium->exceptiones); i++)
    {
        StrataExceptio* e = (StrataExceptio*)xar_obtinere(
            o->iudicium->exceptiones, i);

        si (   chorda_aequalis(e->ex, ex)
            && chorda_aequalis(e->ad, ad))
        {
            e->usus++;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* familia ex familiam ad nominat? usum notat */
interior b32
_usus_declaratus (
    StrataFamilia* ex,
    StrataFamilia* ad)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(ex->utitur); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(ex->utitur, i),
                ad->titulus))
        {
            *(b32*)xar_obtinere(ex->usi, i) = VERUM;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_directivam_iudicare (
                 StrataOpus* o,
              StrataPlagula* p,
    constans StrataInclusio* n)
{
        StrataModulus* ex = p->modulus;
        StrataModulus* ad;
    ChordaAedificator* a = chorda_aedificator_creare(o->piscina,
        (memoriae_index)CXXVIII);
               chorda basis = _sine_extensione(_basis(n->titulus));

    _modulum_scribere(a, ex);
    si (n->obscura)
    {
        chorda_aedificator_appendere_literis(a,
            ": #include non legitur: ");
        chorda_aedificator_appendere_chorda(a, n->titulus);
        _vitium(o, STRATA_OBSCURA, p->via, n->linea, a);
        redde;
    }
    ad = _modulum_invenire(o, basis);
    si (ad == ex)
    {
        redde;
    }
    chorda_aedificator_appendere_literis(a, " includit ");
    si (ad == NIHIL)
    {
        chorda_aedificator_appendere_chorda(a, basis);
        chorda_aedificator_appendere_literis(a,
            ", modulum non declaratum: locum ei da in ");
        chorda_aedificator_appendere_chorda(a, o->via);
        _vitium(o, STRATA_NON_DECLARATUS, p->via, n->linea, a);
        redde;
    }
    _modulum_scribere(a, ad);
    si (!_stratum_licet(ex->stratum, ad->stratum))
    {
        si (_excipitur(o, ex->titulus, ad->titulus))
        {
            redde;
        }
        chorda_aedificator_appendere_literis(a,
            ad->stratum->ordo == ZEPHYRUM
                ? ": extra strata, huic strato clausum"
                : ": stratum superius");
        _vitium(o, STRATA_SUPERIUS, p->via, n->linea, a);
        redde;
    }
    si (   ex->stratum == ad->stratum && ex->stratum->declarandae
        && ex->familia != ad->familia
        && !_usus_declaratus(ex->familia, ad->familia))
    {
        chorda_aedificator_appendere_literis(a, ": familia '");
        chorda_aedificator_appendere_chorda(a, ex->familia->titulus);
        chorda_aedificator_appendere_literis(a, "' utitur=\"");
        chorda_aedificator_appendere_chorda(a, ad->familia->titulus);
        chorda_aedificator_appendere_literis(a, "\" non declarat");
        _vitium(o, STRATA_USUS_NON_DECLARATUS, p->via, n->linea, a);
    }
}

interior integer
_plagulas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    redde (integer)chorda_comparare(((constans StrataPlagula*)a)->via,
        ((constans StrataPlagula*)b)->via);
}

/* quod declaratur sed non est: exceptiones, usus, moduli */
interior vacuum
_vana_iudicare (
    StrataOpus* o)
{
    i32 i;
    i32 j;

    per (i = ZEPHYRUM; i < xar_numerus(o->iudicium->exceptiones); i++)
    {
        StrataExceptio* e = (StrataExceptio*)xar_obtinere(
            o->iudicium->exceptiones, i);

        si (e->usus == ZEPHYRUM)
        {
            ChordaAedificator* a = chorda_aedificator_creare(
                o->piscina, (memoriae_index)CXXVIII);

            chorda_aedificator_appendere_literis(a, "exceptio vana: ");
            chorda_aedificator_appendere_chorda(a, e->ex);
            chorda_aedificator_appendere_literis(a, " -> ");
            chorda_aedificator_appendere_chorda(a, e->ad);
            chorda_aedificator_appendere_literis(a,
                " nulli inclusioni vetitae respondet; dele eam");
            _vitium(o, STRATA_EXCEPTIO_VANA, o->via, e->linea, a);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(o->familiae); i++)
    {
        StrataFamilia* f = *(StrataFamilia**)xar_obtinere(o->familiae,
            i);

        per (j = ZEPHYRUM; j < xar_numerus(f->utitur); j++)
        {
            ChordaAedificator* a;

            si (*(b32*)xar_obtinere(f->usi, j))
            {
                perge;
            }
            a = chorda_aedificator_creare(o->piscina,
                (memoriae_index)CXXVIII);
            chorda_aedificator_appendere_literis(a, "usus vanus: ");
            chorda_aedificator_appendere_chorda(a, f->titulus);
            chorda_aedificator_appendere_literis(a, " utitur=\"");
            chorda_aedificator_appendere_chorda(a,
                *(chorda*)xar_obtinere(f->utitur, j));
            chorda_aedificator_appendere_literis(a,
                "\" nulli inclusioni respondet; dele eum");
            _vitium(o, STRATA_USUS_VANUS, o->via, f->linea, a);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(o->moduli); i++)
    {
        StrataModulus* m = *(StrataModulus**)xar_obtinere(o->moduli,
            i);

        si (!m->visus && !m->alienus)
        {
            ChordaAedificator* a = chorda_aedificator_creare(
                o->piscina, (memoriae_index)CXXVIII);

            chorda_aedificator_appendere_literis(a, "modulus ");
            chorda_aedificator_appendere_chorda(a, m->titulus);
            chorda_aedificator_appendere_literis(a,
                " declaratus, sed plagula eius nulla est");
            _vitium(o, STRATA_MODULUS_ABSENS, o->via, m->linea, a);
        }
    }
}


/* ==================================================
 * Conspectus: documentum pro homine (stratum conspectus="VIA")
 * ================================================== */

/* textus primus inter '`' a loco dato; vacuus si nullus. *finis: post
 * '`' alterum */
interior chorda
_codex_proximus (
    chorda  linea,
       i32  initium,
       i32* finis)
{
    i32 a = initium;
    i32 b;

    dum (a < linea.mensura && linea.datum[a] != '`')
    {
        a++;
    }
    b = a + I;
    dum (b < linea.mensura && linea.datum[b] != '`')
    {
        b++;
    }
    si (b >= linea.mensura)
    {
        *finis = linea.mensura;
        redde _valor(NIHIL, "");
    }
    *finis = b + I;
    redde chorda_sectio(linea, a + I, b);
}

interior b32
_littera_nominis (
    i8 c)
{
    redde (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9') || c == '_';
}

/* nomen integrum in textu capitis stat? */
interior b32
_nomen_continet (
    chorda textus,
    chorda titulus)
{
    i32 i;

    per (i = ZEPHYRUM; i + titulus.mensura <= textus.mensura; i++)
    {
        si (   textus.datum[i] == titulus.datum[ZEPHYRUM]
            && memcmp(textus.datum + i, titulus.datum,
                (memoriae_index)titulus.mensura) == ZEPHYRUM
            && (i == ZEPHYRUM || !_littera_nominis(textus.datum[i - I]))
            && (   i + titulus.mensura == textus.mensura
                || !_littera_nominis(
                    textus.datum[i + titulus.mensura])))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_conspectus_vitium (
            StrataOpus* o,
                chorda  via,
                   i32  linea,
    constans character* ante,
                chorda  medium,
    constans character* post)
{
    ChordaAedificator* a = chorda_aedificator_creare(o->piscina,
        (memoriae_index)CXXVIII);

    chorda_aedificator_appendere_literis(a, ante);
    chorda_aedificator_appendere_chorda(a, medium);
    chorda_aedificator_appendere_literis(a, post);
    _vitium(o, STRATA_CONSPECTUS, via, linea, a);
}

/* exemplum ordinis: functio quaeque vocata in capite moduli est; sine
 * functione, nomen primum. Modulus sine capite non iudicatur */
interior vacuum
_exemplum_iudicare (
                 StrataOpus* o,
    constans UnitatesSutura* sutura,
                     chorda  via,
                        i32  linea,
                     chorda  titulus,
                     chorda  exemplum)
{
    constans character* constans RADICES[] = { "include/", "lib/" };
                         chorda caput;
                            b32 lectum   = FALSUM;
                            b32 functio  = FALSUM;
                         chorda primum   = _valor(NIHIL, "");
                            i32 i;
                            i32 initium;

    per (i = ZEPHYRUM; i < II && !lectum; i++)
    {
        ChordaAedificator* a = chorda_aedificator_creare(o->piscina,
            (memoriae_index)CXXVIII);

        chorda_aedificator_appendere_literis(a, RADICES[i]);
        chorda_aedificator_appendere_chorda(a, titulus);
        chorda_aedificator_appendere_literis(a, ".h");
        lectum = sutura->plagulam_legere(sutura->datum,
            chorda_aedificator_finire(a), o->piscina, &caput);
    }
    si (!lectum)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < exemplum.mensura; i++)
    {
        chorda verbum;

        si (!_littera_nominis(exemplum.datum[i]))
        {
            perge;
        }
        initium = i;
        dum (   i < exemplum.mensura
             && _littera_nominis(exemplum.datum[i]))
        {
            i++;
        }
        verbum = chorda_sectio(exemplum, initium, i);
        si (primum.mensura == ZEPHYRUM)
        {
            primum = verbum;
        }
        si (i < exemplum.mensura && exemplum.datum[i] == '(')
        {
            functio = VERUM;
            si (!_nomen_continet(caput, verbum))
            {
                _conspectus_vitium(o, via, linea, "exemplum '", verbum,
                    "' vocat, quod in capite moduli non est");
            }
        }
    }
    si (   !functio
        && (   primum.mensura == ZEPHYRUM
            || !_nomen_continet(caput, primum)))
    {
        _conspectus_vitium(o, via, linea, "exemplum moduli ", titulus,
            " nihil ex capite eius nominat");
    }
}

/* ordo tabulae: "| `modulus` | quid agat | `exemplum` |" */
interior vacuum
_ordinem_iudicare (
                 StrataOpus* o,
    constans UnitatesSutura* sutura,
                     chorda  via,
                        i32  numerus,
                     chorda  linea,
                     chorda  stratum,
                     chorda  familia)
{
              i32  finis;
           chorda  titulus = _codex_proximus(linea, ZEPHYRUM, &finis);
           chorda  exemplum;
           vacuum* inventus;
    StrataModulus* m;

    si (!tabula_dispersa_invenire(o->tabula, titulus, &inventus))
    {
        _conspectus_vitium(o, via, numerus, "modulus ", titulus,
            " non declaratus est");
        redde;
    }
    m = (StrataModulus*)inventus;
    si (m->monstratus)
    {
        _conspectus_vitium(o, via, numerus, "modulus ", titulus,
            " bis scriptus");
        redde;
    }
    m->monstratus = VERUM;
    si (   !chorda_aequalis(m->stratum->titulus, stratum)
        || !chorda_aequalis(m->familia->titulus, familia))
    {
        _conspectus_vitium(o, via, numerus, "modulus ", titulus,
            " sub strato aut familia aliena stat");
    }
    exemplum = _codex_proximus(linea, finis, &finis);
    _exemplum_iudicare(o, sutura, via, numerus, titulus, exemplum);
}

interior vacuum
_conspectum_legere (
                 StrataOpus* o,
    constans UnitatesSutura* sutura,
                     chorda  via)
{
    chorda textus;
    chorda stratum = _valor(NIHIL, "");
    chorda familia = _valor(NIHIL, "");
       i32 numerus = I;
       i32 initium = ZEPHYRUM;
       i32 i;
       i32 finis;

    si (!sutura->plagulam_legere(sutura->datum, via, o->piscina,
            &textus))
    {
        _conspectus_vitium(o, via, ZEPHYRUM, "conspectus ", via,
            " abest");
        redde;
    }
    per (i = ZEPHYRUM; i <= textus.mensura; i++)
    {
        chorda linea;

        si (i < textus.mensura && textus.datum[i] != '\n')
        {
            perge;
        }
        linea = chorda_sectio(textus, initium, i);
        si (chorda_incipit(linea, chorda_ex_literis("### `",
                o->piscina)))
        {
            familia = _codex_proximus(linea, ZEPHYRUM, &finis);
        }
        alioquin si (chorda_incipit(linea, chorda_ex_literis("## `",
                     o->piscina)))
        {
            stratum = _codex_proximus(linea, ZEPHYRUM, &finis);
        }
        alioquin si (chorda_incipit(linea, chorda_ex_literis("| `",
                     o->piscina)))
        {
            _ordinem_iudicare(o, sutura, via, numerus, linea, stratum,
                familia);
        }
        initium = i + I;
        numerus++;
    }
}

/* conspectus quisque semel legitur, deinde moduli strati eius quos
 * nemo monstravit nominantur */
interior vacuum
_conspectus_iudicare (
                 StrataOpus* o,
    constans UnitatesSutura* sutura)
{
    i32 i;
    i32 j;

    per (i = ZEPHYRUM; i < xar_numerus(o->strata); i++)
    {
        StrataStratum* s = *(StrataStratum**)xar_obtinere(o->strata,
            i);
                  b32 lectus = s->conspectus.mensura == ZEPHYRUM;

        per (j = ZEPHYRUM; j < i && !lectus; j++)
        {
            lectus = chorda_aequalis(s->conspectus,
                (*(StrataStratum**)xar_obtinere(o->strata, j))
                    ->conspectus);
        }
        si (!lectus)
        {
            _conspectum_legere(o, sutura, s->conspectus);
        }
    }
    per (i = ZEPHYRUM; i < xar_numerus(o->moduli); i++)
    {
        StrataModulus* m = *(StrataModulus**)xar_obtinere(o->moduli,
            i);

        si (   m->stratum->conspectus.mensura > ZEPHYRUM
            && !m->monstratus)
        {
            _conspectus_vitium(o, m->stratum->conspectus, ZEPHYRUM,
                "modulus ", m->titulus, " in conspectu abest");
        }
    }
}

StrataIudicium*
strata_iudicare (
    constans UnitatesSutura* sutura,
         constans character* via_declarationis,
                    Piscina* piscina,
                     chorda* causa_out)
{
        StrataOpus  o;
               Xar* viae;
               Xar* plagulae;
    TabulaDispersa* domesticae;   /* titulus "x.h" -> VERUM */
            chorda  textus;
               i32  i;
               i32  j;

    o.piscina   = piscina;
    o.via       = chorda_ex_literis(via_declarationis, piscina);
    o.suffixa   = xar_creare(piscina, (i32)magnitudo(chorda));
    o.strata    = xar_creare(piscina, (i32)magnitudo(StrataStratum*));
    o.familiae  = xar_creare(piscina, (i32)magnitudo(StrataFamilia*));
    o.moduli    = xar_creare(piscina, (i32)magnitudo(StrataModulus*));
    o.tabula    = tabula_dispersa_creare_chorda(piscina, CCLVI);
    o.propriae  = tabula_dispersa_creare_chorda(piscina, XVI);
    o.summum    = ZEPHYRUM;
    o.causae    = chorda_aedificator_creare(piscina,
        (memoriae_index)CCLVI);
    o.causarum  = ZEPHYRUM;
    o.iudicium  = (StrataIudicium*)piscina_allocare(piscina,
        (memoriae_index)magnitudo(StrataIudicium));
    o.iudicium->vitia = xar_creare(piscina, (i32)magnitudo(
        StrataVitium));
    o.iudicium->exceptiones = xar_creare(piscina, (i32)magnitudo(
        StrataExceptio));
    o.iudicium->plagulae     = ZEPHYRUM;
    o.iudicium->inclusiones  = ZEPHYRUM;

    si (!sutura->plagulam_legere(sutura->datum, o.via, piscina,
            &textus))
    {
        _causa(&o, ZEPHYRUM, "declaratio abest", _valor(NIHIL, ""),
            "");
        *causa_out = chorda_aedificator_finire(o.causae);
        redde NIHIL;
    }
    _declarationem_legere(&o, textus);
    viae = o.causarum == ZEPHYRUM
        ? sutura->plagulas_enumerare(sutura->datum, piscina) : NIHIL;
    si (o.causarum == ZEPHYRUM && viae == NIHIL)
    {
        _causa(&o, ZEPHYRUM, "plagulae arboris enumerari nequeunt",
            _valor(NIHIL, ""), "");
    }
    si (o.causarum > ZEPHYRUM)
    {
        *causa_out = chorda_aedificator_finire(o.causae);
        redde NIHIL;
    }

    plagulae    = xar_creare(piscina, (i32)magnitudo(StrataPlagula));
    domesticae  = tabula_dispersa_creare_chorda(piscina, MXXIV);
    per (i = ZEPHYRUM; i < xar_numerus(viae); i++)
    {
               chorda  via      = *(chorda*)xar_obtinere(viae, i);
               vacuum* propria  = NIHIL;
        StrataModulus* m        = NIHIL;

        si (tabula_dispersa_invenire(o.propriae, via, &propria))
        {
            m = (StrataModulus*)propria;
        }
        alioquin si (_bibliothecae_est(via))
        {
            (vacuum)tabula_dispersa_inserere(domesticae, _basis(via),
                &o);
            m = _modulum_invenire(&o, _sine_extensione(_basis(via)));
        }
        si (m != NIHIL)
        {
            StrataPlagula* p = (StrataPlagula*)xar_addere(plagulae);

            p->via      = via;
            p->modulus  = m;
        }
    }
    /* ordo stabilis: enumeratio per hospites et statum git differt */
    xar_ordinare(plagulae, _plagulas_comparare);

    per (i = ZEPHYRUM; i < xar_numerus(plagulae); i++)
    {
        StrataPlagula* p = (StrataPlagula*)xar_obtinere(plagulae, i);
                  Xar* inclusiones;

        /* git plagulam deletam adhuc enumerat: non est */
        si (!sutura->plagulam_legere(sutura->datum, p->via, piscina,
                &textus))
        {
            perge;
        }
        p->modulus->visus = VERUM;
        si (p->modulus->stratum->ordo == ZEPHYRUM)
        {
            perge;   /* applicationes non iudicantur */
        }
        si (textus.mensura == ZEPHYRUM)
        {
            _causa(&o, ZEPHYRUM, "plagula ", p->via,
                " vacua aut illegibilis");
            perge;
        }
        o.iudicium->plagulae++;
        inclusiones = strata_inclusiones_legere(textus, piscina);
        per (j = ZEPHYRUM; j < xar_numerus(inclusiones); j++)
        {
            StrataInclusio* n = (StrataInclusio*)xar_obtinere(
                inclusiones, j);

            /* systematis (<stdio.h>, <Cocoa/Cocoa.h>): compilatoris;
             * sed <chorda.h> per -Iinclude domesticum est */
            si (   n->angulata && !n->obscura
                && !tabula_dispersa_continet(domesticae, n->titulus))
            {
                perge;
            }
            o.iudicium->inclusiones++;
            _directivam_iudicare(&o, p, n);
        }
    }
    si (o.causarum > ZEPHYRUM)
    {
        *causa_out = chorda_aedificator_finire(o.causae);
        redde NIHIL;
    }
    _vana_iudicare(&o);
    _conspectus_iudicare(&o, sutura);
    o.iudicium->moduli = xar_numerus(o.moduli);
    redde o.iudicium;
}

constans character*
strata_vitii_titulus (
    StrataVitiumGenus genus)
{
    commutatio (genus)
    {
        casus STRATA_SUPERIUS:
            redde "superius";
        casus STRATA_NON_DECLARATUS:
            redde "non-declaratus";
        casus STRATA_USUS_NON_DECLARATUS:
            redde "usus-non-declaratus";
        casus STRATA_OBSCURA:
            redde "obscura";
        casus STRATA_EXCEPTIO_VANA:
            redde "exceptio-vana";
        casus STRATA_USUS_VANUS:
            redde "usus-vanus";
        casus STRATA_MODULUS_ABSENS:
            redde "modulus-absens";
        casus STRATA_CONSPECTUS:
            redde "conspectus";
        ordinarius:
            redde "ignotum";
    }
}
