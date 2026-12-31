/* umbrator_iudex.c - vide umbrator_iudex.h
 *
 * Tres gradus: (I) onus - plagula radicis et quas includit leguntur
 * et parsantur; (II) si omnes sanae sunt, declarationes ordine fontis
 * probantur (plagula inclusa ubi primum includitur); (III) typi
 * expressionum notati per nodum ordinantur ut quaeri possint.
 */

#include "umbrator_iudex.h"
#include "umbrator_lexicon.h"
#include "umbrator_registrum.h"
#include "umbrator_registrum_coctum.h"
#include "materia_diagnostica.h"

#include <stdlib.h>
#include <string.h>

#define LOCALES_MAXIMA   CCLVI
#define ARGUMENTA_MAXIMA XVI
#define PER_GRADUS_MAXIMI 1024.0

#define STATUS_IN_ONERE  I
#define STATUS_ONERATA   II
#define STATUS_DECLARATA III


/* ==================================================
 * Nuntii
 * ================================================== */

nomen structura {
    constans character* titulus;
    constans character* nuntius;
} CulpaTabula;

/* ordo = UmbratorCulpaCodex */
hic_manens constans CulpaTabula CULPAE[] = {
    { "nulla", "nulla culpa" },
    { "syntaxis", "syntaxis prava (vide aedificatorem arboris)" },
    { "plagula-ignota", "plagula radicis in tabula fontium non est" },
    { "inclusio-ignota", "plagula inclusa non invenitur" },
    { "inclusio-circularis",
        "plagula se ipsam per inclusiones includit" },
    { "nomen-occupatum", "nomen iam occupatum est" },
    { "nomen-ignotum", "nomen non declaratum" },
    { "nomen-non-valor", "nomen valorem non nominat" },
    { "typus-ignotus", "typus ignotus" },
    { "typus-non-licet", "typus hic non licet" },
    { "sedes-ignota",
        "sedes trunci ignota (quadrum, transitus, materia, propria)" },
    { "sedes-occupata", "sedes iam truncum habet" },
    { "corpus-vacuum", "truncus aut structura sine membris" },
    { "membrum-duplex", "membrum bis declaratum" },
    { "trunci-membrum", "membrum trunci f4 aut m4 sit" },
    { "structurae-membrum",
        "membrum structurae f32, f2, f3 aut f4 sit" },
    { "sensus-ignotus", "sensus ignotus (positio, index_verticis)" },
    { "sensus-non-licet", "sensus hic non licet" },
    { "res-typus", "res textura2 aut captor sit" },
    { "res-index", "index rei extra limitem" },
    { "res-index-occupatus", "index rei iam occupatus est" },
    { "ingressus-parametrum", "parametra ingressus prava" },
    { "ingressus-fructus", "typus fructus ingressus pravus" },
    { "excide-in-vertice", "'excide' in umbratore verticum non licet" },
    { "pixeli-solius",
        "functio pixeli solius ex umbratore verticum vocatur" },
    { "declaratio-sera", "declaratio post sententiam (primae sint)" },
    { "initium-typus", "typus valoris initialis non convenit" },
    { "sententia-inanis",
        "sententia nec assignatio nec vocatio est" },
    { "assignatio-intus",
        "assignatio aut '++' intra expressionem non licet" },
    { "assignatio-scopus", "hoc assignari non potest" },
    { "assignatio-typus", "typus assignandus non convenit" },
    { "incrementum", "'++' et '--' locali i32 solum" },
    { "conditio-typus", "conditio b32 sit" },
    { "per-forma",
        "'per' formam strictam non tenet: (i = A; i < B; i++)" },
    { "per-longus", "'per' plus quam MXXIV gradus facit" },
    { "redde-typus", "typus redditus non convenit" },
    { "redde-sine-valore",
        "'redde' sine valore in functione non vacua" },
    { "redde-in-vacuo", "'redde' cum valore in functione vacua" },
    { "redde-deest", "functio non per omnem viam reddit" },
    { "non-valor", "truncus aut res ut valor adhiberi nequit" },
    { "valor-vacuus", "vocatio vacua valorem non habet" },
    { "numerus-nimius", "numerus integer i32 excedit" },
    { "operandi", "typi operandorum non conveniunt" },
    { "ternarium", "partes '?:' typi unius non sunt" },
    { "accessus", "'.' hic non licet" },
    { "membrum-ignotum", "membrum ignotum" },
    { "permutatio", "permutatio prava (xyzw aut rgba)" },
    { "series-longitudo", "longitudo seriei inter I et CCLVI sit" },
    { "series-locus", "series in trunco solum licet" },
    { "indicatio", "'[ ]' post seriem trunci solum licet" },
    { "index-typus", "index i32 sit" },
    { "index-extra", "index scriptus extra seriem" },
    { "vocatio-non-nominis", "vocatur quod nomen non est" },
    { "functio-ignota", "functio non declarata" },
    { "recursio", "functio se ipsam vocat" },
    { "vocatio-ingressus",
        "ingressus (vertex, pixelum) vocari nequit" },
    { "argumenta-numerus", "numerus argumentorum non convenit" },
    { "argumentum-typus", "typus argumenti non convenit" },
    { "constructor", "constructor pravus" },
    { "nimis-multa", "limes iudicis excessus (locales aut argumenta)" },
    { "nomen-reservatum",
      "nomen a lingua machinae (HLSL aut Metal) reservatum" }
};

constans character*
umbrator_culpa_nuntius (
    i32 codex)
{
    si (codex >= (i32)UMBRATOR_CULPA_NUMERUS_CODICUM)
    {
        redde "?";
    }
    redde CULPAE[codex].nuntius;
}

constans character*
umbrator_culpa_titulus (
    i32 codex)
{
    si (codex >= (i32)UMBRATOR_CULPA_NUMERUS_CODICUM)
    {
        redde "?";
    }
    redde CULPAE[codex].titulus;
}


/* ==================================================
 * Status
 * ================================================== */

nomen structura {
    chorda titulus;
       i32 typus;
       b32 circuitus;    /* variabilis circuitus 'per' vivi */
} Localis;

nomen structura {
    constans MateriaNodus* nodus;
                      i32  typus;
} TypusNotatus;

nomen structura {
                  Piscina* piscina;
         UmbratorIudicium* iudicium;
    constans UmbratorFons* fontes;
                      i32  fontes_numerus;
                      s32  plagula;          /* culparum locus */
          UmbratorFunctio* functio;          /* quae probatur */
                      Xar* notati;           /* TypusNotatus */
                  Localis  locales[LOCALES_MAXIMA];
                      i32  locales_numerus;
                      b32  syntaxis;         /* plagula non sana */
                      b32  memoria_defecit;
} Iudex;

interior i32
_typus (
                    Iudex* s,
    constans MateriaNodus* n);

interior b32
_clausum (
                    Iudex* s,
    constans MateriaNodus* n);


/* ==================================================
 * Arbor: lectio locorum
 * ================================================== */

interior constans MateriaToken*
_tok (
    constans MateriaNodus* n,
                      i32  locus)
{
    si (   n                    == NIHIL || locus >= n->numerus_locorum
        || n->loci[locus].genus != MATERIA_VALOR_TOKEN)
    {
        redde NIHIL;
    }
    redde n->loci[locus].datum.token;
}

interior constans MateriaNodus*
_filius (
    constans MateriaNodus* n,
                      i32  locus)
{
    si (   n                    == NIHIL || locus >= n->numerus_locorum
        || n->loci[locus].genus != MATERIA_VALOR_NODUS)
    {
        redde NIHIL;
    }
    redde n->loci[locus].datum.nodus;
}

interior i32
_lista (
    constans MateriaNodus* n,
                      i32  locus)
{
    si (   n                    == NIHIL || locus >= n->numerus_locorum
        || n->loci[locus].genus != MATERIA_VALOR_LISTA)
    {
        redde ZEPHYRUM;
    }
    redde n->loci[locus].datum.lista.mensura;
}

/* elementum j listae si nodus est, aliter NIHIL */
interior constans MateriaNodus*
_elementum (
    constans MateriaNodus* n,
                      i32  locus,
                      i32  j)
{
    constans MateriaValor* v = (constans MateriaValor*)xar_obtinere(
        n->loci[locus].datum.lista.xar, j);

    si (v == NIHIL || v->genus != MATERIA_VALOR_NODUS)
    {
        redde NIHIL;
    }
    redde v->datum.nodus;
}

interior constans MateriaToken*
_primum (
    constans MateriaNodus* n)
{
    i32 k;
    i32 j;

    si (n == NIHIL)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < n->numerus_locorum; k++)
    {
        constans MateriaValor* v = &n->loci[k];
        constans MateriaToken* t = NIHIL;

        si (v->genus == MATERIA_VALOR_TOKEN)
        {
            t = v->datum.token;
        }
        alioquin si (v->genus == MATERIA_VALOR_NODUS)
        {
            t = _primum(v->datum.nodus);
        }
        alioquin si (v->genus == MATERIA_VALOR_LISTA)
        {
            per (j = ZEPHYRUM; j < v->datum.lista.mensura && t == NIHIL;
                 j++)
            {
                constans MateriaValor* e = (constans MateriaValor*)
                    xar_obtinere(v->datum.lista.xar, j);

                si (e != NIHIL && e->genus == MATERIA_VALOR_TOKEN)
                {
                    t = e->datum.token;
                }
                alioquin si (   e        != NIHIL
                             && e->genus == MATERIA_VALOR_NODUS)
                {
                    t = _primum(e->datum.nodus);
                }
            }
        }
        si (t != NIHIL)
        {
            redde t;
        }
    }
    redde NIHIL;
}

interior b32
_est (
    constans MateriaToken* t,
         UmbratorLexGenus  genus)
{
    redde t != NIHIL && (s32)t->genus == (s32)genus;
}


/* ==================================================
 * Culpae et typi notati
 * ================================================== */

interior vacuum
_culpa (
                    Iudex* s,
                      i32  codex,
    constans MateriaToken* t)
{
    UmbratorCulpa* c = (UmbratorCulpa*)xar_addere(s->iudicium->culpae);

    si (c == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    c->codex    = codex;
    c->plagula  = s->plagula;
    c->offset   = -I;
    c->mensura  = ZEPHYRUM;
    c->linea    = ZEPHYRUM;
    c->columna  = ZEPHYRUM;
    si (t != NIHIL)
    {
        c->offset   = (s32)t->byte_offset;
        c->mensura  = (i32)t->valor.mensura;
        c->linea    = (i32)t->linea;
        c->columna  = (i32)t->columna;
    }
}

interior vacuum
_culpa_nodi (
                    Iudex* s,
                      i32  codex,
    constans MateriaNodus* n)
{
    _culpa(s, codex, _primum(n));
}

interior i32
_notare (
                    Iudex* s,
    constans MateriaNodus* n,
                      i32  typus)
{
    TypusNotatus* e = (TypusNotatus*)xar_addere(s->notati);

    si (e == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde typus;
    }
    e->nodus = n;
    e->typus = typus;
    redde typus;
}

/* nodi nuper notati a fine quaeruntur (iudex recentes solos mutat) */
interior TypusNotatus*
_notatus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    s32 k;

    per (k = (s32)xar_numerus(s->notati) - I; k >= ZEPHYRUM; k--)
    {
        TypusNotatus* e = (TypusNotatus*)xar_obtinere_s(s->notati, k);

        si (e != NIHIL && e->nodus == n)
        {
            redde e;
        }
    }
    redde NIHIL;
}

/* numerus scriptus (et expressio ex scriptis solis) typum accipit */
interior vacuum
_mutare (
                    Iudex* s,
    constans MateriaNodus* n,
                      i32  typus)
{
    TypusNotatus* e = _notatus(s, n);

    si (e == NIHIL || e->typus != (i32)UMBRATOR_TYPUS_LITTERA)
    {
        redde;
    }
    e->typus = typus;
    commutatio (n->genus)
    {
        casus UMBRATOR_GENUS_GREX:
            _mutare(s, _filius(n, (i32)UMBRATOR_GREX_EXPRESSIO), typus);
            frange;
        casus UMBRATOR_GENUS_UNARIUM:
            _mutare(s, _filius(n, (i32)UMBRATOR_UNARIUM_OPERANDUS),
                typus);
            frange;
        casus UMBRATOR_GENUS_BINARIUM:
            _mutare(s, _filius(n, (i32)UMBRATOR_BINARIUM_SINISTER),
                typus);
            _mutare(s, _filius(n, (i32)UMBRATOR_BINARIUM_DEXTER),
                typus);
            frange;
        casus UMBRATOR_GENUS_TERNARIUM:
            _mutare(s, _filius(n, (i32)UMBRATOR_TERNARIUM_VERUM),
                typus);
            _mutare(s, _filius(n, (i32)UMBRATOR_TERNARIUM_FALSUM),
                typus);
            frange;
        ordinarius:
            frange;
    }
}

/* typus valoris 'a' in locum typi 'scopus' convenit? numerus scriptus
 * in i32 aut f32 fit. NULLUS utrimque tacite convenit. */
interior b32
_convenit (
                    Iudex* s,
    constans MateriaNodus* n,
                      i32  a,
                      i32  scopus)
{
    si (   a      == (i32)UMBRATOR_TYPUS_NULLUS
        || scopus == (i32)UMBRATOR_TYPUS_NULLUS || a == scopus)
    {
        redde VERUM;
    }
    si (   a == (i32)UMBRATOR_TYPUS_LITTERA
        && (   scopus == (i32)UMBRATOR_TYPUS_I32
            || scopus == (i32)UMBRATOR_TYPUS_F32))
    {
        _mutare(s, n, scopus);
        redde VERUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Nomina
 * ================================================== */

interior s32
_structura_quaerere (
     Iudex* s,
    chorda  titulus)
{
    s32 k;
    s32 m = (s32)xar_numerus(s->iudicium->structurae);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorStructura* e = (UmbratorStructura*)xar_obtinere_s(
            s->iudicium->structurae, k);

        si (chorda_aequalis(e->titulus, titulus))
        {
            redde k;
        }
    }
    redde -I;
}

interior UmbratorTruncus*
_truncus_sedis (
    Iudex* s,
      i32  sedes)
{
    i32 k;
    i32 m = xar_numerus(s->iudicium->trunci);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorTruncus* e = (UmbratorTruncus*)xar_obtinere(
            s->iudicium->trunci, k);

        si (e->sedes == sedes)
        {
            redde e;
        }
    }
    redde NIHIL;
}

interior UmbratorRes*
_res_quaerere (
     Iudex* s,
    chorda  titulus)
{
    i32 k;
    i32 m = xar_numerus(s->iudicium->res);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorRes* e = (UmbratorRes*)xar_obtinere(s->iudicium->res,
            k);

        si (chorda_aequalis(e->titulus, titulus))
        {
            redde e;
        }
    }
    redde NIHIL;
}

interior UmbratorFunctio*
_functio_quaerere (
     Iudex* s,
    chorda  titulus)
{
    i32 k;
    i32 m = xar_numerus(s->iudicium->functiones);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorFunctio* e = (UmbratorFunctio*)xar_obtinere(
            s->iudicium->functiones, k);

        si (chorda_aequalis(e->titulus, titulus))
        {
            redde e;
        }
    }
    redde NIHIL;
}

interior Localis*
_localis_quaerere (
     Iudex* s,
    chorda  titulus)
{
    s32 k;

    per (k = (s32)s->locales_numerus - I; k >= ZEPHYRUM; k--)
    {
        si (chorda_aequalis(s->locales[k].titulus, titulus))
        {
            redde &s->locales[k];
        }
    }
    redde NIHIL;
}

interior b32
_membrum_quaerere (
                Xar* membra,
             chorda  titulus,
    UmbratorMembrum* fructus)
{
    i32 k;
    i32 m = xar_numerus(membra);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorMembrum* e = (UmbratorMembrum*)xar_obtinere(membra, k);

        si (chorda_aequalis(e->titulus, titulus))
        {
            si (fructus != NIHIL)
            {
                *fructus = *e;
            }
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* nomen in unitate iam aliquid nominat (praeter locales)? */
interior b32
_globale_occupatum (
     Iudex* s,
    chorda  titulus)
{
    s32 sedes = umbrator_sedes_ex_nomine(titulus);
    i32 k;
    i32 m = xar_numerus(s->iudicium->trunci);

    si (   umbrator_typus_ex_nomine(titulus)
            != (i32)UMBRATOR_TYPUS_NULLUS
        || umbrator_insita_quaerere(titulus) != NIHIL
        || _structura_quaerere(s, titulus)   >= ZEPHYRUM
        || _res_quaerere(s, titulus)         != NIHIL
        || _functio_quaerere(s, titulus)     != NIHIL)
    {
        redde VERUM;
    }
    si (   s->functio != NIHIL
        && chorda_aequalis(s->functio->titulus, titulus))
    {
        redde VERUM;
    }
    si (sedes >= ZEPHYRUM && _truncus_sedis(s, (i32)sedes) != NIHIL)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorTruncus* e = (UmbratorTruncus*)xar_obtinere(
            s->iudicium->trunci, k);

        si (chorda_aequalis(e->titulus, titulus))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* nomen novum declarari potest? aliter culpa NOMEN_OCCUPATUM */
interior b32
_titulus_liber (
                    Iudex* s,
    constans MateriaToken* t)
{
    si (t == NIHIL)
    {
        redde FALSUM;
    }
    si (umbrator_nomen_reservatum(t->valor))
    {
        /* nomen tamen declaratur, ne usus eius culpas alias det */
        _culpa(s, (i32)UMBRATOR_CULPA_NOMEN_RESERVATUM, t);
    }
    si (   _globale_occupatum(s, t->valor)
        || _localis_quaerere(s, t->valor) != NIHIL)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_NOMEN_OCCUPATUM, t);
        redde FALSUM;
    }
    redde VERUM;
}

/* typus ex lexemate nominis typi (fundamentalis aut structura);
 * NULLUS cum culpa TYPUS_IGNOTUS */
interior i32
_typus_nominis (
                    Iudex* s,
    constans MateriaToken* t)
{
    i32 typus;
    s32 k;

    si (t == NIHIL)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    typus = umbrator_typus_ex_nomine(t->valor);
    si (typus != (i32)UMBRATOR_TYPUS_NULLUS)
    {
        redde typus;
    }
    k = _structura_quaerere(s, t->valor);
    si (k >= ZEPHYRUM)
    {
        redde (i32)UMBRATOR_TYPUS_STRUCTURA + (i32)k;
    }
    _culpa(s, (i32)UMBRATOR_CULPA_TYPUS_IGNOTUS, t);
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}

interior b32
_est_res (
    i32 typus)
{
    redde typus == (i32)UMBRATOR_TYPUS_TEXTURA2
        || typus == (i32)UMBRATOR_TYPUS_CAPTOR;
}

interior b32
_est_sedes (
    i32 typus)
{
    redde typus >= (i32)UMBRATOR_TYPUS_SEDES
        && typus < (i32)UMBRATOR_TYPUS_SEDES + UMBRATOR_SEDES_NUMERUS;
}

interior b32
_est_series (
    i32 typus)
{
    redde typus == (i32)UMBRATOR_TYPUS_SERIES_F4
        || typus == (i32)UMBRATOR_TYPUS_SERIES_M4;
}

interior b32
_localem_addere (
                    Iudex* s,
    constans MateriaToken* t,
                      i32  typus)
{
    si (s->locales_numerus >= (i32)LOCALES_MAXIMA)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_NIMIS_MULTA, t);
        redde FALSUM;
    }
    s->locales[s->locales_numerus].titulus    = t->valor;
    s->locales[s->locales_numerus].typus      = typus;
    s->locales[s->locales_numerus].circuitus  = FALSUM;
    s->locales_numerus++;
    redde VERUM;
}

/* numerus integer scriptus in i32 signatum cadit? */
interior b32
_integer (
    constans MateriaToken* t,
                   duplex* valor)
{
    duplex v = 0.0;
       i32 k;

    per (k = ZEPHYRUM; k < (i32)t->valor.mensura; k++)
    {
        character c = (character)t->valor.datum[k];

        si (c >= '0' && c <= '9')
        {
            v = v * 10.0 + (duplex)(c - '0');
            si (v > 2147483647.0)
            {
                redde FALSUM;
            }
        }
    }
    *valor = v;
    redde VERUM;
}


/* ==================================================
 * Expressiones
 * ================================================== */

/* typus valor est? aliter culpa (NULLUS tacet) */
interior i32
_est_valor (
                    Iudex* s,
    constans MateriaNodus* n,
                      i32  typus)
{
    si (_est_res(typus) || _est_sedes(typus) || _est_series(typus))
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_NON_VALOR, n);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (typus == (i32)UMBRATOR_TYPUS_VACUUM)
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_VALOR_VACUUS, n);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    redde typus;
}

interior i32
_valor (
                    Iudex* s,
    constans MateriaNodus* n)
{
    redde _est_valor(s, n, _typus(s, n));
}

interior i32
_titulus_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
                  Localis* l;
              UmbratorRes* r;
                      s32  sedes;

    si (t == NIHIL)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    l = _localis_quaerere(s, t->valor);
    si (l != NIHIL)
    {
        redde l->typus;
    }
    r = _res_quaerere(s, t->valor);
    si (r != NIHIL)
    {
        si (r->typus == (i32)UMBRATOR_TYPUS_TEXTURA2)
        {
            s->functio->texturae |= (i32)I << r->index;
        }
        alioquin
        {
            s->functio->captores |= (i32)I << r->index;
        }
        redde r->typus;
    }
    sedes = umbrator_sedes_ex_nomine(t->valor);
    si (sedes >= ZEPHYRUM && _truncus_sedis(s, (i32)sedes) != NIHIL)
    {
        s->functio->trunci |= (i32)I << sedes;
        redde (i32)UMBRATOR_TYPUS_SEDES + (i32)sedes;
    }
    _culpa(s, _globale_occupatum(s, t->valor)
        ? (i32)UMBRATOR_CULPA_NOMEN_NON_VALOR
        : (i32)UMBRATOR_CULPA_NOMEN_IGNOTUM, t);
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}

interior i32
_numerus_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
                   duplex  v;

    si (_est(t, UMBRATOR_LEX_NUMERUS_FLUITANS))
    {
        redde (i32)UMBRATOR_TYPUS_F32;
    }
    si (t != NIHIL && !_integer(t, &v))
    {
        _culpa(s, (i32)UMBRATOR_CULPA_NUMERUS_NIMIUS, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    redde (i32)UMBRATOR_TYPUS_LITTERA;
}

/* permutatio (.xyz, .rgb): typus fructus aut NULLUS (prava);
 * iterata = littera bis adest */
interior i32
_permutatio (
    chorda  litterae,
       i32  typus,
       b32* iterata)
{
    constans character* ordo    = NIHIL;
                   i32  partes  = umbrator_typus_partes(typus);
                   i32  visae   = ZEPHYRUM;
                   i32  k;
                   i32  j;

    *iterata = FALSUM;
    si (litterae.mensura < I || litterae.mensura > IV)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    per (k = ZEPHYRUM; k < (i32)litterae.mensura; k++)
    {
                 character  c = (character)litterae.datum[k];
        constans character* hic_ordo =
            strchr("xyzw", c) != NIHIL ? "xyzw" : "rgba";

        si (ordo != NIHIL && strcmp(ordo, hic_ordo) != ZEPHYRUM)
        {
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        }
        ordo = hic_ordo;
        per (j = ZEPHYRUM; j < partes; j++)
        {
            si (ordo[j] == c)
            {
                frange;
            }
        }
        si (j >= partes)
        {
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        }
        si (visae & ((i32)I << j))
        {
            *iterata = VERUM;
        }
        visae |= (i32)I << j;
    }
    redde umbrator_typus_componere(umbrator_typus_basis(typus),
        (i32)litterae.mensura);
}

interior i32
_accessus_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* o = _filius(n,
        (i32)UMBRATOR_ACCESSUS_OPERANDUS);
    constans MateriaToken* t = _tok(n,
        (i32)UMBRATOR_ACCESSUS_TOK_TITULUS);
                      i32 typus = _typus(s, o);
          UmbratorMembrum m;
                      b32 iterata;
                      i32 fructus;

    si (typus == (i32)UMBRATOR_TYPUS_NULLUS || t == NIHIL)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (_est_sedes(typus))
    {
        UmbratorTruncus* truncus = _truncus_sedis(s,
            typus - (i32)UMBRATOR_TYPUS_SEDES);

        si (   truncus != NIHIL
            && _membrum_quaerere(truncus->membra, t->valor, &m))
        {
            si (m.series == ZEPHYRUM)
            {
                redde m.typus;
            }
            redde m.typus == (i32)UMBRATOR_TYPUS_M4
                ? (i32)UMBRATOR_TYPUS_SERIES_M4
                : m.typus == (i32)UMBRATOR_TYPUS_F4
                    ? (i32)UMBRATOR_TYPUS_SERIES_F4
                    : (i32)UMBRATOR_TYPUS_NULLUS;
        }
        _culpa(s, (i32)UMBRATOR_CULPA_MEMBRUM_IGNOTUM, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (typus >= (i32)UMBRATOR_TYPUS_STRUCTURA)
    {
        UmbratorStructura* st = (UmbratorStructura*)xar_obtinere(
            s->iudicium->structurae,
            typus - (i32)UMBRATOR_TYPUS_STRUCTURA);

        si (st != NIHIL && _membrum_quaerere(st->membra, t->valor, &m))
        {
            redde m.typus;
        }
        _culpa(s, (i32)UMBRATOR_CULPA_MEMBRUM_IGNOTUM, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (umbrator_typus_partes(typus) >= II)
    {
        fructus = _permutatio(t->valor, typus, &iterata);
        si (fructus == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_PERMUTATIO, t);
        }
        redde fructus;
    }
    _culpa(s, (i32)UMBRATOR_CULPA_ACCESSUS,
        _tok(n, (i32)UMBRATOR_ACCESSUS_TOK_PUNCTUM));
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}

/* series[index]: elementum. Index scriptus hic iudicatur; computatum
 * auctor intra seriem tenere debet */
interior i32
_indicatio_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* o = _filius(n,
        (i32)UMBRATOR_INDICATIO_OPERANDUS);
    constans MateriaNodus* in = _filius(n,
        (i32)UMBRATOR_INDICATIO_INDEX);
                      i32 series  = _typus(s, o);
                      i32 index   = _valor(s, in);
          UmbratorMembrum m;

    si (!_est_series(series))
    {
        si (series != (i32)UMBRATOR_TYPUS_NULLUS)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_INDICATIO, _tok(n,
                (i32)UMBRATOR_INDICATIO_TOK_APERTURA));
        }
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (!_convenit(s, in, index, (i32)UMBRATOR_TYPUS_I32))
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_INDEX_TYPUS, in);
    }
    si (in != NIHIL && in->genus == (s32)UMBRATOR_GENUS_NUMERUS)
    {
        constans MateriaToken* t = _tok(in, (i32)UMBRATOR_LEXEMA_TOK);
        constans MateriaNodus* sedes = _filius(o,
            (i32)UMBRATOR_ACCESSUS_OPERANDUS);
             UmbratorTruncus* truncus = _truncus_sedis(s,
                 _typus(s, sedes) - (i32)UMBRATOR_TYPUS_SEDES);
                       duplex v;

        si (   truncus != NIHIL && _est(t, UMBRATOR_LEX_NUMERUS_INTEGER)
            && _integer(t, &v) && _membrum_quaerere(truncus->membra,
                _tok(o, (i32)UMBRATOR_ACCESSUS_TOK_TITULUS)->valor, &m)
            && v       >= (duplex)m.series)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_INDEX_EXTRA, t);
        }
    }
    redde series == (i32)UMBRATOR_TYPUS_SERIES_M4
        ? (i32)UMBRATOR_TYPUS_M4 : (i32)UMBRATOR_TYPUS_F4;
}

nomen enumeratio {
    OPERATIO_ARITHMETICA,
    OPERATIO_BITORUM,
    OPERATIO_ORDINIS,       /* < > <= >= */
    OPERATIO_AEQUALITATIS,  /* == != */
    OPERATIO_LOGICA
} Operatio;

interior Operatio
_operatio (
    constans MateriaToken* t)
{
    commutatio ((s32)t->genus)
    {
        casus UMBRATOR_LEX_MOTUS_SINISTER:
        casus UMBRATOR_LEX_MOTUS_DEXTER:
        casus UMBRATOR_LEX_ET_BITORUM:
        casus UMBRATOR_LEX_VEL_BITORUM:
            redde OPERATIO_BITORUM;
        casus UMBRATOR_LEX_MINOR:
        casus UMBRATOR_LEX_MAIOR:
        casus UMBRATOR_LEX_MINOR_AEQUALIS:
        casus UMBRATOR_LEX_MAIOR_AEQUALIS:
            redde OPERATIO_ORDINIS;
        casus UMBRATOR_LEX_AEQUALIS:
        casus UMBRATOR_LEX_INAEQUALIS:
            redde OPERATIO_AEQUALITATIS;
        casus UMBRATOR_LEX_ET_LOGICUM:
        casus UMBRATOR_LEX_VEL_LOGICUM:
            redde OPERATIO_LOGICA;
        ordinarius:
            redde OPERATIO_ARITHMETICA;
    }
}

/* typus operationis binariae; NULLUS cum culpa OPERANDI ad 'signum'.
 * 'productum' = signum '*' aut '*=' est (m4 * f4). Numerus scriptus
 * typum alterius accipit. */
interior i32
_binarii_typus (
                    Iudex* s,
    constans MateriaToken* signum,
                 Operatio  operatio,
                      b32  productum,
    constans MateriaNodus* an,
                      i32  a,
    constans MateriaNodus* bn,
                      i32  b)
{
    i32 littera  = (i32)UMBRATOR_TYPUS_LITTERA;
    i32 ab       = umbrator_typus_basis(a);
    i32 bb       = umbrator_typus_basis(b);
    i32 fructus  = (i32)UMBRATOR_TYPUS_NULLUS;
    b32 bene     = FALSUM;

    si (   a == (i32)UMBRATOR_TYPUS_NULLUS
        || b == (i32)UMBRATOR_TYPUS_NULLUS)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (operatio == OPERATIO_LOGICA)
    {
        bene = a == (i32)UMBRATOR_TYPUS_B32
            && b == (i32)UMBRATOR_TYPUS_B32;
        fructus = (i32)UMBRATOR_TYPUS_B32;
    }
    alioquin si (   operatio == OPERATIO_AEQUALITATIS
                 && a        == (i32)UMBRATOR_TYPUS_B32
                 && b        == (i32)UMBRATOR_TYPUS_B32)
    {
        bene     = VERUM;
        fructus  = (i32)UMBRATOR_TYPUS_B32;
    }
    alioquin si (a == littera && b == littera)
    {
        bene     = VERUM;
        fructus  = littera;
    }
    alioquin si (a == littera || b == littera)
    {
        /* numerus scriptus cum numerico: basis alterius */
        i32 alter = a == littera ? b : a;
        i32 basis = a == littera ? bb : ab;

        si (basis != (i32)UMBRATOR_TYPUS_NULLUS)
        {
            bene     = VERUM;
            fructus  = alter;
            _mutare(s, a == littera ? an : bn, basis);
        }
    }
    alioquin si (   productum && a == (i32)UMBRATOR_TYPUS_M4
                 && b == (i32)UMBRATOR_TYPUS_F4)
    {
        bene     = VERUM;
        fructus  = (i32)UMBRATOR_TYPUS_F4;
    }
    alioquin si (ab != (i32)UMBRATOR_TYPUS_NULLUS && ab == bb)
    {
        si (a == b)
        {
            bene     = VERUM;
            fructus  = a;
        }
        alioquin si (a == ab || b == bb)
        {
            /* vector cum scalari eiusdem basis */
            bene     = VERUM;
            fructus  = a == ab ? b : a;
        }
    }
    si (bene && operatio == OPERATIO_BITORUM)
    {
        bene = fructus == littera
            || umbrator_typus_basis(fructus) == (i32)UMBRATOR_TYPUS_I32;
    }
    si (   bene
        && (   operatio == OPERATIO_ORDINIS
            || operatio == OPERATIO_AEQUALITATIS)
        && fructus != (i32)UMBRATOR_TYPUS_B32)
    {
        /* comparationes scalarium solae */
        bene = fructus == littera
            || umbrator_typus_partes(fructus) == I;
        fructus = (i32)UMBRATOR_TYPUS_B32;
    }
    si (!bene)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_OPERANDI, signum);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    redde fructus;
}

/* argumenta vocationis: nodi (commata praeterita) et typi CRUDI.
 * Reddit numerum, aut -I si nimis multa (culpa relata). */
interior s32
_argumenta (
                     Iudex*  s,
     constans MateriaNodus*  argumenta,
     constans MateriaNodus** nodi,
                       i32*  typi)
{
    i32 m        = _lista(argumenta, (i32)UMBRATOR_INCLUSA_LIBERI);
    s32 numerus  = ZEPHYRUM;
    i32 j;

    per (j = ZEPHYRUM; j < m; j++)
    {
        constans MateriaNodus* e = _elementum(argumenta,
            (i32)UMBRATOR_INCLUSA_LIBERI, j);

        si (e == NIHIL || e->genus == (s32)UMBRATOR_GENUS_COMMA)
        {
            perge;
        }
        si (numerus >= (s32)ARGUMENTA_MAXIMA)
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_NIMIS_MULTA, e);
            redde -I;
        }
        nodi[numerus] = e;
        typi[numerus] = _typus(s, e);
        numerus++;
    }
    redde numerus;
}

interior i32
_constructor (
                     Iudex*  s,
     constans MateriaToken*  t,
                       i32   typus,
     constans MateriaNodus** nodi,
                       i32*  typi,
                       i32   numerus)
{
    i32 basis   = umbrator_typus_basis(typus);
    i32 partes  = umbrator_typus_partes(typus);
    i32 summa   = ZEPHYRUM;
    b32 bene    = basis != (i32)UMBRATOR_TYPUS_NULLUS && numerus >= I;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (typi[k] == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            redde typus;       /* erratum iam relatum */
        }
        typi[k] = _est_valor(s, nodi[k], typi[k]);
        si (typi[k] == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            redde typus;
        }
    }
    si (bene && numerus == I)
    {
        /* scalare (dilatatur) aut vector earundem partium (basis
         * convertitur) */
        i32 p = typi[0] == (i32)UMBRATOR_TYPUS_LITTERA
            ? I : umbrator_typus_partes(typi[0]);

        bene = p == I || p == partes;
    }
    alioquin si (bene)
    {
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            i32 p = typi[k] == (i32)UMBRATOR_TYPUS_LITTERA
                ? I : umbrator_typus_partes(typi[k]);

            si (   p == ZEPHYRUM
                || (p > I && umbrator_typus_basis(typi[k]) != basis))
            {
                bene = FALSUM;
            }
            summa += p;
        }
        bene = bene && summa == partes;
    }
    si (!bene)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_CONSTRUCTOR, t);
        redde typus == (i32)UMBRATOR_TYPUS_NULLUS
            || basis == (i32)UMBRATOR_TYPUS_NULLUS
            ? (i32)UMBRATOR_TYPUS_NULLUS : typus;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _mutare(s, nodi[k], basis);
    }
    redde typus;
}

interior b32
_in_classe (
    i32 typus,
    i32 classis)
{
    i32 basis   = umbrator_typus_basis(typus);
    i32 partes  = umbrator_typus_partes(typus);

    commutatio (classis)
    {
        casus UMBRATOR_CLASSIS_FLUITANS:
            redde basis == (i32)UMBRATOR_TYPUS_F32;
        casus UMBRATOR_CLASSIS_VECTOR:
            redde basis == (i32)UMBRATOR_TYPUS_F32 && partes >= II;
        casus UMBRATOR_CLASSIS_NUMERICA:
            redde basis != (i32)UMBRATOR_TYPUS_NULLUS;
        ordinarius:
            redde FALSUM;
    }
}

interior i32
_formae_typus (
    i32 forma)
{
    commutatio (forma)
    {
        casus UMBRATOR_FORMA_TEXTURA2:
            redde (i32)UMBRATOR_TYPUS_TEXTURA2;
        casus UMBRATOR_FORMA_CAPTOR:
            redde (i32)UMBRATOR_TYPUS_CAPTOR;
        casus UMBRATOR_FORMA_F32:
            redde (i32)UMBRATOR_TYPUS_F32;
        casus UMBRATOR_FORMA_F2:
            redde (i32)UMBRATOR_TYPUS_F2;
        casus UMBRATOR_FORMA_F3:
            redde (i32)UMBRATOR_TYPUS_F3;
        casus UMBRATOR_FORMA_F4:
            redde (i32)UMBRATOR_TYPUS_F4;
        casus UMBRATOR_FORMA_I2:
            redde (i32)UMBRATOR_TYPUS_I2;
        ordinarius:
            redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
}

interior i32
_insita (
                      Iudex*  s,
      constans MateriaToken*  t,
    constans UmbratorInsita*  f,
      constans MateriaNodus** nodi,
                        i32*  typi,
                        i32   numerus)
{
    i32 littera    = (i32)UMBRATOR_TYPUS_LITTERA;
    i32 generalis  = (i32)UMBRATOR_TYPUS_NULLUS;   /* T */
    i32 basis;
    i32 k;

    si (f->pixelum_solum)
    {
        s->functio->pixeli_solius = VERUM;
        si (s->functio->gradus == (i32)UMBRATOR_GRADUS_VERTEX)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_PIXELI_SOLIUS, t);
        }
    }
    si (numerus != f->parametra)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_ARGUMENTA_NUMERUS, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (typi[k] == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        }
    }
    /* T: argumentum primum formae T quod numerus scriptus non est;
     * deinde formae T-vel-scalare; denique typus ordinarius classis */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   f->formae[k] == (i8)UMBRATOR_FORMA_T
            && typi[k]      != littera
            && generalis    == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            generalis = typi[k];
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   f->formae[k] == (i8)UMBRATOR_FORMA_T_VEL_SCALARE
            && typi[k]      != littera
            && generalis    == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            generalis = typi[k];
        }
    }
    si (   generalis  == (i32)UMBRATOR_TYPUS_NULLUS
        && f->classis != (i32)UMBRATOR_CLASSIS_NULLA)
    {
        generalis = f->classis == (i32)UMBRATOR_CLASSIS_NUMERICA
            ? (i32)UMBRATOR_TYPUS_I32 : (i32)UMBRATOR_TYPUS_F32;
    }
    basis = umbrator_typus_basis(generalis);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 forma = (i32)f->formae[k];
        b32 bene;

        si (forma == (i32)UMBRATOR_FORMA_T)
        {
            bene = _in_classe(generalis, f->classis)
                && (   typi[k] == generalis
                    || (typi[k] == littera && generalis == basis));
            si (bene)
            {
                _mutare(s, nodi[k], basis);
            }
        }
        alioquin si (forma == (i32)UMBRATOR_FORMA_T_VEL_SCALARE)
        {
            bene = _in_classe(generalis, f->classis)
                && (   typi[k] == generalis || typi[k] == basis
                    || typi[k] == littera);
            si (bene)
            {
                _mutare(s, nodi[k], basis);
            }
        }
        alioquin
        {
            bene = _convenit(s, nodi[k], typi[k], _formae_typus(forma));
        }
        si (!bene)
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_ARGUMENTUM_TYPUS,
                nodi[k]);
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        }
    }
    si (f->fructus == (i32)UMBRATOR_FORMA_T)
    {
        redde generalis;
    }
    redde _formae_typus(f->fructus);
}

interior i32
_vocata (
                     Iudex*  s,
     constans MateriaToken*  t,
           UmbratorFunctio*  f,
     constans MateriaNodus** nodi,
                       i32*  typi,
                       i32   numerus)
{
    i32 m = xar_numerus(f->parametra);
    i32 k;

    si (f->gradus != (i32)UMBRATOR_GRADUS_NULLUS)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_VOCATIO_INGRESSUS, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    s->functio->trunci    |= f->trunci;
    s->functio->texturae  |= f->texturae;
    s->functio->captores  |= f->captores;
    s->functio->excidit   = s->functio->excidit || f->excidit;
    si (f->pixeli_solius)
    {
        s->functio->pixeli_solius = VERUM;
        si (s->functio->gradus == (i32)UMBRATOR_GRADUS_VERTEX)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_PIXELI_SOLIUS, t);
        }
    }
    si (numerus != m)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_ARGUMENTA_NUMERUS, t);
        redde f->typus;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        UmbratorMembrum* p = (UmbratorMembrum*)xar_obtinere(
            f->parametra, k);

        typi[k] = _est_valor(s, nodi[k], typi[k]);
        si (!_convenit(s, nodi[k], typi[k], p->typus))
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_ARGUMENTUM_TYPUS,
                nodi[k]);
        }
    }
    redde f->typus;
}

interior i32
_vocatio_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
     constans MateriaNodus* fn = _filius(n,
         (i32)UMBRATOR_VOCATIO_FUNCTIO);
     constans MateriaNodus* an = _filius(n,
         (i32)UMBRATOR_VOCATIO_ARGUMENTA);
      constans MateriaNodus* nodi[ARGUMENTA_MAXIMA];
                        i32  typi[ARGUMENTA_MAXIMA];
      constans MateriaToken* t = NIHIL;
    constans UmbratorInsita* insita;
            UmbratorFunctio* f;
                        s32  numerus = _argumenta(s, an, nodi, typi);
                        i32  typus;

    si (fn != NIHIL && fn->genus == (s32)UMBRATOR_GENUS_TITULUS)
    {
        t = _tok(fn, (i32)UMBRATOR_LEXEMA_TOK);
    }
    si (t == NIHIL)
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_VOCATIO_NON_NOMINIS, fn);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    si (numerus < ZEPHYRUM)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    typus = umbrator_typus_ex_nomine(t->valor);
    si (typus != (i32)UMBRATOR_TYPUS_NULLUS)
    {
        redde _constructor(s, t, typus, nodi, typi, (i32)numerus);
    }
    si (_structura_quaerere(s, t->valor) >= ZEPHYRUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_CONSTRUCTOR, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    insita = umbrator_insita_quaerere(t->valor);
    si (insita != NIHIL)
    {
        redde _insita(s, t, insita, nodi, typi, (i32)numerus);
    }
    si (chorda_aequalis(s->functio->titulus, t->valor))
    {
        _culpa(s, (i32)UMBRATOR_CULPA_RECURSIO, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    f = _functio_quaerere(s, t->valor);
    si (f == NIHIL)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_FUNCTIO_IGNOTA, t);
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    redde _vocata(s, t, f, nodi, typi, (i32)numerus);
}

interior i32
_typus_crudus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t;
    constans MateriaNodus* an;
    constans MateriaNodus* bn;
                      i32  a;
                      i32  b;

    commutatio (n->genus)
    {
        casus UMBRATOR_GENUS_TITULUS:
            redde _titulus_typus(s, n);
        casus UMBRATOR_GENUS_NUMERUS:
            redde _numerus_typus(s, n);
        casus UMBRATOR_GENUS_GREX:
            redde _valor(s, _filius(n, (i32)UMBRATOR_GREX_EXPRESSIO));
        casus UMBRATOR_GENUS_ACCESSUS:
            redde _accessus_typus(s, n);
        casus UMBRATOR_GENUS_INDICATIO:
            redde _indicatio_typus(s, n);
        casus UMBRATOR_GENUS_VOCATIO:
            redde _vocatio_typus(s, n);
        casus UMBRATOR_GENUS_UNARIUM:
            t = _tok(n, (i32)UMBRATOR_UNARIUM_TOK_OPERATOR);
            a = _valor(s, _filius(n, (i32)UMBRATOR_UNARIUM_OPERANDUS));
            si (a == (i32)UMBRATOR_TYPUS_NULLUS)
            {
                redde a;
            }
            si (_est(t, UMBRATOR_LEX_NEGATIO)
                ? a == (i32)UMBRATOR_TYPUS_B32
                : (   a == (i32)UMBRATOR_TYPUS_LITTERA
                   || umbrator_typus_basis(a)
                       != (i32)UMBRATOR_TYPUS_NULLUS))
            {
                redde a;
            }
            _culpa(s, (i32)UMBRATOR_CULPA_OPERANDI, t);
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        casus UMBRATOR_GENUS_BINARIUM:
            t  = _tok(n, (i32)UMBRATOR_BINARIUM_TOK_OPERATOR);
            an = _filius(n, (i32)UMBRATOR_BINARIUM_SINISTER);
            bn = _filius(n, (i32)UMBRATOR_BINARIUM_DEXTER);
            a  = _valor(s, an);
            b  = _valor(s, bn);
            si (t == NIHIL)
            {
                redde (i32)UMBRATOR_TYPUS_NULLUS;
            }
            redde _binarii_typus(s, t, _operatio(t),
                _est(t, UMBRATOR_LEX_STELLA), an, a, bn, b);
        casus UMBRATOR_GENUS_TERNARIUM:
            an = _filius(n, (i32)UMBRATOR_TERNARIUM_VERUM);
            bn = _filius(n, (i32)UMBRATOR_TERNARIUM_FALSUM);
            a  = _valor(s, _filius(n,
                (i32)UMBRATOR_TERNARIUM_CONDITIO));
            si (   a != (i32)UMBRATOR_TYPUS_NULLUS
                && a != (i32)UMBRATOR_TYPUS_B32)
            {
                _culpa_nodi(s, (i32)UMBRATOR_CULPA_CONDITIO_TYPUS, n);
            }
            a = _valor(s, an);
            b = _valor(s, bn);
            si (   a == (i32)UMBRATOR_TYPUS_NULLUS
                || b == (i32)UMBRATOR_TYPUS_NULLUS)
            {
                redde (i32)UMBRATOR_TYPUS_NULLUS;
            }
            si (   a < (i32)UMBRATOR_TYPUS_STRUCTURA
                && a != (i32)UMBRATOR_TYPUS_M4)
            {
                si (a == b || _convenit(s, bn, b, a))
                {
                    redde a;
                }
                si (_convenit(s, an, a, b))
                {
                    redde b;
                }
            }
            _culpa(s, (i32)UMBRATOR_CULPA_TERNARIUM,
                _tok(n, (i32)UMBRATOR_TERNARIUM_TOK_INTERROGATIO));
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        casus UMBRATOR_GENUS_ASSIGNATIO:
        casus UMBRATOR_GENUS_POSTFIXUM:
            _culpa(s, (i32)UMBRATOR_CULPA_ASSIGNATIO_INTUS,
                _tok(n, n->genus == (s32)UMBRATOR_GENUS_ASSIGNATIO
                    ? (i32)UMBRATOR_BINARIUM_TOK_OPERATOR
                    : (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR));
            redde (i32)UMBRATOR_TYPUS_NULLUS;
        ordinarius:
            redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
}

/* typus CRUDUS expressionis (res et sedes etiam), notatus */
interior i32
_typus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    si (n == NIHIL)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    redde _notare(s, n, _typus_crudus(s, n));
}


/* ==================================================
 * Sententiae
 * ================================================== */

/* scopus assignationis licitus? localis (non circuitus vivi),
 * membrum structurae, permutatio sine littera iterata */
interior b32
_scopus_licet (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t;
             TypusNotatus* e;
                  Localis* l;
                      b32  iterata;

    si (n == NIHIL)
    {
        redde FALSUM;
    }
    si (n->genus == (s32)UMBRATOR_GENUS_TITULUS)
    {
        t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
        l = t != NIHIL ? _localis_quaerere(s, t->valor) : NIHIL;
        redde l != NIHIL && !l->circuitus;
    }
    si (n->genus == (s32)UMBRATOR_GENUS_ACCESSUS)
    {
        constans MateriaNodus* o = _filius(n,
            (i32)UMBRATOR_ACCESSUS_OPERANDUS);

        si (!_scopus_licet(s, o))
        {
            redde FALSUM;
        }
        e = _notatus(s, o);
        t = _tok(n, (i32)UMBRATOR_ACCESSUS_TOK_TITULUS);
        si (   e                               != NIHIL && t != NIHIL
            && umbrator_typus_partes(e->typus) >= II)
        {
            (vacuum)_permutatio(t->valor, e->typus, &iterata);
            redde !iterata;
        }
        redde VERUM;
    }
    redde FALSUM;
}

interior vacuum
_assignationem (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* an = _filius(n,
        (i32)UMBRATOR_BINARIUM_SINISTER);
    constans MateriaNodus* bn = _filius(n,
        (i32)UMBRATOR_BINARIUM_DEXTER);
    constans MateriaToken* t = _tok(n,
        (i32)UMBRATOR_BINARIUM_TOK_OPERATOR);
                      i32 a = _valor(s, an);
                      i32 b;
                      i32 fructus;

    si (a != (i32)UMBRATOR_TYPUS_NULLUS && !_scopus_licet(s, an))
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_ASSIGNATIO_SCOPUS, an);
    }
    b = _valor(s, bn);
    si (t == NIHIL)
    {
        redde;
    }
    si (_est(t, UMBRATOR_LEX_ASSIGNATIO))
    {
        si (!_convenit(s, bn, b, a))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_ASSIGNATIO_TYPUS, t);
        }
        redde;
    }
    fructus = _binarii_typus(s, t, OPERATIO_ARITHMETICA,
        _est(t, UMBRATOR_LEX_STELLA_ASSIGNATIO), an, a, bn, b);
    si (fructus != (i32)UMBRATOR_TYPUS_NULLUS && fructus != a)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_ASSIGNATIO_TYPUS, t);
    }
}

interior vacuum
_incrementum (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* o = _filius(n,
        (i32)UMBRATOR_POSTFIXUM_OPERANDUS);
                      i32 a = _valor(s, o);

    si (a == (i32)UMBRATOR_TYPUS_NULLUS)
    {
        redde;
    }
    si (   a        != (i32)UMBRATOR_TYPUS_I32 || o == NIHIL
        || o->genus != (s32)UMBRATOR_GENUS_TITULUS
        || !_scopus_licet(s, o))
    {
        _culpa(s, (i32)UMBRATOR_CULPA_INCREMENTUM,
            _tok(n, (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR));
    }
}

/* nodus titulus nominis dati? */
interior b32
_titulus_est (
    constans MateriaNodus* n,
                   chorda  titulus)
{
    constans MateriaToken* t;

    si (n == NIHIL || n->genus != (s32)UMBRATOR_GENUS_TITULUS)
    {
        redde FALSUM;
    }
    t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
    redde t != NIHIL && chorda_aequalis(t->valor, titulus);
}

/* numerus integer scriptus, fortasse cum '-' */
interior b32
_numerus_signatus (
    constans MateriaNodus* n,
                   duplex* valor)
{
    constans MateriaToken* t;
                      b32  negatus = FALSUM;

    si (n != NIHIL && n->genus == (s32)UMBRATOR_GENUS_UNARIUM)
    {
        si (!_est(_tok(n, (i32)UMBRATOR_UNARIUM_TOK_OPERATOR),
                UMBRATOR_LEX_MINUS))
        {
            redde FALSUM;
        }
        negatus  = VERUM;
        n        = _filius(n, (i32)UMBRATOR_UNARIUM_OPERANDUS);
    }
    si (n == NIHIL || n->genus != (s32)UMBRATOR_GENUS_NUMERUS)
    {
        redde FALSUM;
    }
    t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
    si (!_est(t, UMBRATOR_LEX_NUMERUS_INTEGER) || !_integer(t, valor))
    {
        redde FALSUM;
    }
    si (negatus)
    {
        *valor = -*valor;
    }
    redde VERUM;
}

interior vacuum
_per (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* in = _filius(n, (i32)UMBRATOR_PER_INITIUM);
    constans MateriaNodus* cn = _filius(n, (i32)UMBRATOR_PER_CONDITIO);
    constans MateriaNodus* gn = _filius(n, (i32)UMBRATOR_PER_GRADUS);
    constans MateriaNodus* corpus = _filius(n,
        (i32)UMBRATOR_PER_CORPUS);
    constans MateriaNodus* vn  = NIHIL;     /* variabilis in initio */
    constans MateriaToken* t   = NIHIL;
                  Localis* l   = NIHIL;
                   duplex  a   = 0.0;
                   duplex  b   = 0.0;
                      b32  bene;

    /* initium: i = A */
    bene = in != NIHIL && in->genus == (s32)UMBRATOR_GENUS_ASSIGNATIO
        && _est(_tok(in, (i32)UMBRATOR_BINARIUM_TOK_OPERATOR),
            UMBRATOR_LEX_ASSIGNATIO);
    si (bene)
    {
        vn    = _filius(in, (i32)UMBRATOR_BINARIUM_SINISTER);
        bene  = vn != NIHIL && vn->genus == (s32)UMBRATOR_GENUS_TITULUS;
    }
    si (bene)
    {
        t = _tok(vn, (i32)UMBRATOR_LEXEMA_TOK);
        l = t != NIHIL ? _localis_quaerere(s, t->valor) : NIHIL;
        bene = l != NIHIL && l->typus == (i32)UMBRATOR_TYPUS_I32
            && !l->circuitus
            && _numerus_signatus(
                _filius(in, (i32)UMBRATOR_BINARIUM_DEXTER), &a);
    }
    si (!bene)
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_PER_FORMA, in);
    }
    /* conditio: i < B aut i <= B */
    si (bene)
    {
        constans MateriaToken* o = _tok(cn,
            (i32)UMBRATOR_BINARIUM_TOK_OPERATOR);

        bene = cn != NIHIL && cn->genus == (s32)UMBRATOR_GENUS_BINARIUM
            && (   _est(o, UMBRATOR_LEX_MINOR)
                || _est(o, UMBRATOR_LEX_MINOR_AEQUALIS))
            && _titulus_est(_filius(cn,
            (i32)UMBRATOR_BINARIUM_SINISTER),
                t->valor)
            && _numerus_signatus(
                _filius(cn, (i32)UMBRATOR_BINARIUM_DEXTER), &b);
        si (!bene)
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_PER_FORMA, cn);
        }
        alioquin si (_est(o, UMBRATOR_LEX_MINOR_AEQUALIS))
        {
            b += 1.0;
        }
    }
    /* gradus: i++ */
    si (bene)
    {
        bene = gn != NIHIL && gn->genus == (s32)UMBRATOR_GENUS_POSTFIXUM
            && _est(_tok(gn, (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR),
                UMBRATOR_LEX_INCREMENTUM)
            && _titulus_est(_filius(gn,
            (i32)UMBRATOR_POSTFIXUM_OPERANDUS),
                t->valor);
        si (!bene)
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_PER_FORMA, gn);
        }
    }
    si (bene)
    {
        /* typi partium notantur (emissores eos legunt) */
        _notare(s, vn, (i32)UMBRATOR_TYPUS_I32);
        (vacuum)_typus(s, _filius(in, (i32)UMBRATOR_BINARIUM_DEXTER));
        _mutare(s, _filius(in, (i32)UMBRATOR_BINARIUM_DEXTER),
            (i32)UMBRATOR_TYPUS_I32);
        (vacuum)_typus(s, cn);
        _notare(s, _filius(gn, (i32)UMBRATOR_POSTFIXUM_OPERANDUS),
            (i32)UMBRATOR_TYPUS_I32);
        si (b - a > PER_GRADUS_MAXIMI)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_PER_LONGUS,
                _tok(n, (i32)UMBRATOR_PER_TOK_PER));
        }
        l->circuitus = VERUM;
    }
    (vacuum)_clausum(s, corpus);
    si (bene)
    {
        l->circuitus = FALSUM;
    }
}

/* reddit VERUM si sententia per omnem viam reddit */
interior b32
_si (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* cn = _filius(n, (i32)UMBRATOR_SI_CONDITIO);
    constans MateriaNodus* an = _filius(n, (i32)UMBRATOR_SI_ALIOQUIN);
    constans MateriaNodus* corpus;
                      i32  a = _valor(s, cn);
                      b32  reddit;
                      b32  alter = FALSUM;

    si (   a != (i32)UMBRATOR_TYPUS_NULLUS
        && a != (i32)UMBRATOR_TYPUS_B32)
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_CONDITIO_TYPUS, cn);
    }
    reddit = _clausum(s, _filius(n, (i32)UMBRATOR_SI_CORPUS));
    si (an != NIHIL)
    {
        corpus = _filius(an, (i32)UMBRATOR_ALIOQUIN_CORPUS);
        si (corpus != NIHIL && corpus->genus == (s32)UMBRATOR_GENUS_SI)
        {
            alter = _si(s, corpus);
        }
        alioquin
        {
            alter = _clausum(s, corpus);
        }
    }
    redde reddit && alter;
}

interior vacuum
_redde (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* vn  = _filius(n, (i32)UMBRATOR_REDDE_VALOR);
    constans MateriaToken* t   = _tok(n, (i32)UMBRATOR_REDDE_TOK_REDDE);
                      i32  a;

    si (vn == NIHIL)
    {
        si (   s->functio->typus != (i32)UMBRATOR_TYPUS_VACUUM
            && s->functio->typus != (i32)UMBRATOR_TYPUS_NULLUS)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_REDDE_SINE_VALORE, t);
        }
        redde;
    }
    a = _valor(s, vn);
    si (s->functio->typus == (i32)UMBRATOR_TYPUS_VACUUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_REDDE_IN_VACUO, t);
        redde;
    }
    si (!_convenit(s, vn, a, s->functio->typus))
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_REDDE_TYPUS, vn);
    }
}

interior vacuum
_declarationem (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* tt = _tok(n,
        (i32)UMBRATOR_DECLARATIO_TOK_TYPUS);
    constans MateriaToken* tn = _tok(n,
        (i32)UMBRATOR_DECLARATIO_TOK_TITULUS);
    constans MateriaNodus* in = _filius(n,
        (i32)UMBRATOR_DECLARATIO_INITIUM);
                      i32 typus = _typus_nominis(s, tt);
                      i32 a;

    si (typus == (i32)UMBRATOR_TYPUS_VACUUM || _est_res(typus))
    {
        _culpa(s, (i32)UMBRATOR_CULPA_TYPUS_NON_LICET, tt);
        typus = (i32)UMBRATOR_TYPUS_NULLUS;
    }
    /* valor initialis ANTE nomen probatur: 'f32 x = x;' x nondum
     * novit */
    si (in != NIHIL)
    {
        constans MateriaNodus* vn = _filius(in,
            (i32)UMBRATOR_INITIUM_VALOR);

        a = _valor(s, vn);
        si (!_convenit(s, vn, a, typus))
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_INITIUM_TYPUS, vn);
        }
    }
    si (tn != NIHIL && _titulus_liber(s, tn))
    {
        (vacuum)_localem_addere(s, tn, typus);
    }
}

/* clausus: ambitus novus; VERUM si per omnem viam reddit */
interior b32
_clausum (
                    Iudex* s,
    constans MateriaNodus* n)
{
    i32 locales = s->locales_numerus;
    i32 m;
    i32 j;
    b32 coepta = FALSUM;     /* sententia non-declaratio iam visa */
    b32 reddit = FALSUM;

    si (n == NIHIL || n->genus != (s32)UMBRATOR_GENUS_CLAUSUS)
    {
        redde FALSUM;
    }
    m = _lista(n, (i32)UMBRATOR_INCLUSA_LIBERI);
    per (j = ZEPHYRUM; j < m; j++)
    {
        constans MateriaNodus* e = _elementum(n,
            (i32)UMBRATOR_INCLUSA_LIBERI, j);
        constans MateriaNodus* x;

        si (e == NIHIL)
        {
            perge;
        }
        si (e->genus == (s32)UMBRATOR_GENUS_DECLARATIO)
        {
            si (coepta)
            {
                _culpa_nodi(s, (i32)UMBRATOR_CULPA_DECLARATIO_SERA, e);
            }
            _declarationem(s, e);
            perge;
        }
        coepta = VERUM;
        commutatio (e->genus)
        {
            casus UMBRATOR_GENUS_SENTENTIA:
                x = _filius(e, (i32)UMBRATOR_SENTENTIA_EXPRESSIO);
                si (x == NIHIL)
                {
                    frange;
                }
                si (x->genus == (s32)UMBRATOR_GENUS_ASSIGNATIO)
                {
                    _assignationem(s, x);
                }
                alioquin si (x->genus == (s32)UMBRATOR_GENUS_POSTFIXUM)
                {
                    _incrementum(s, x);
                }
                alioquin si (x->genus == (s32)UMBRATOR_GENUS_VOCATIO)
                {
                    (vacuum)_typus(s, x);
                }
                alioquin
                {
                    (vacuum)_typus(s, x);
                    _culpa_nodi(s, (i32)UMBRATOR_CULPA_SENTENTIA_INANIS,
                        x);
                }
                frange;
            casus UMBRATOR_GENUS_SI:
                reddit = _si(s, e) || reddit;
                frange;
            casus UMBRATOR_GENUS_PER:
                _per(s, e);
                frange;
            casus UMBRATOR_GENUS_REDDE:
                _redde(s, e);
                reddit = VERUM;
                frange;
            casus UMBRATOR_GENUS_EXCIDE:
                s->functio->excidit       = VERUM;
                s->functio->pixeli_solius = VERUM;
                si (s->functio->gradus == (i32)UMBRATOR_GRADUS_VERTEX)
                {
                    _culpa_nodi(s,
                        (i32)UMBRATOR_CULPA_EXCIDE_IN_VERTICE, e);
                }
                frange;
            casus UMBRATOR_GENUS_CLAUSUS:
                reddit = _clausum(s, e) || reddit;
                frange;
            ordinarius:
                frange;
        }
    }
    s->locales_numerus = locales;
    redde reddit;
}


/* ==================================================
 * Declarationes summae
 * ================================================== */

interior i32
_sensus (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t;

    si (n == NIHIL)
    {
        redde (i32)UMBRATOR_SENSUS_NULLUS;
    }
    t = _tok(n, (i32)UMBRATOR_SENSUS_TOK_TITULUS);
    si (t == NIHIL)
    {
        redde (i32)UMBRATOR_SENSUS_NULLUS;
    }
    si (chorda_aequalis_literis(t->valor, "positio"))
    {
        redde (i32)UMBRATOR_SENSUS_POSITIO;
    }
    si (chorda_aequalis_literis(t->valor, "index_verticis"))
    {
        redde (i32)UMBRATOR_SENSUS_INDEX_VERTICIS;
    }
    _culpa(s, (i32)UMBRATOR_CULPA_SENSUS_IGNOTUS, t);
    redde (i32)UMBRATOR_SENSUS_NULLUS;
}

/* elementa seriei; ZEPHYRUM: series non est aut prava */
interior i32
_seriei_longitudo (
                    Iudex* s,
    constans MateriaNodus* n,
                      b32  est_truncus)
{
    constans MateriaToken* t = _tok(n,
        (i32)UMBRATOR_SERIES_TOK_NUMERUS);
                   duplex v;

    si (n == NIHIL || t == NIHIL)
    {
        redde ZEPHYRUM;
    }
    si (!est_truncus)
    {
        _culpa_nodi(s, (i32)UMBRATOR_CULPA_SERIES_LOCUS, n);
        redde ZEPHYRUM;
    }
    si (   !_integer(t, &v) || v < 1.0
        || v > (duplex)UMBRATOR_SERIES_MAXIMA)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_SERIES_LONGITUDO, t);
        redde I;
    }
    redde (i32)v;
}

/* membra trunci (est_truncus) aut structurae in Xar novum; positio
 * = index membri cum sensu 'positio' aut -I */
interior Xar*
_membra (
                    Iudex* s,
    constans MateriaNodus* n,
                      i32  locus,
                      b32  est_truncus,
                      s32* positio)
{
    Xar* membra = xar_creare(s->piscina,
        (i32)magnitudo(UmbratorMembrum));
    i32 m = _lista(n, locus);
    i32 j;

    *positio = -I;
    si (membra == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde NIHIL;
    }
    per (j = ZEPHYRUM; j < m; j++)
    {
        constans MateriaNodus* e = _elementum(n, locus, j);
        constans MateriaToken* tt;
        constans MateriaToken* tn;
        constans MateriaNodus* sn;
              UmbratorMembrum* x;
                          i32  typus;
                          i32  sensus;
                          i32  series;

        si (e == NIHIL || e->genus != (s32)UMBRATOR_GENUS_MEMBRUM)
        {
            perge;
        }
        tt      = _tok(e, (i32)UMBRATOR_MEMBRUM_TOK_TYPUS);
        tn      = _tok(e, (i32)UMBRATOR_MEMBRUM_TOK_TITULUS);
        sn      = _filius(e, (i32)UMBRATOR_MEMBRUM_SENSUS);
        typus   = _typus_nominis(s, tt);
        sensus  = _sensus(s, sn);
        si (typus != (i32)UMBRATOR_TYPUS_NULLUS)
        {
            si (est_truncus
                ? (   typus != (i32)UMBRATOR_TYPUS_F4
                   && typus != (i32)UMBRATOR_TYPUS_M4)
                : umbrator_typus_basis(typus)
                    != (i32)UMBRATOR_TYPUS_F32)
            {
                _culpa(s, est_truncus
                    ? (i32)UMBRATOR_CULPA_TRUNCI_MEMBRUM
                    : (i32)UMBRATOR_CULPA_STRUCTURAE_MEMBRUM, tt);
                typus = (i32)UMBRATOR_TYPUS_NULLUS;
            }
        }
        si (sensus != (i32)UMBRATOR_SENSUS_NULLUS)
        {
            si (   est_truncus
                || sensus   != (i32)UMBRATOR_SENSUS_POSITIO
                || (   typus != (i32)UMBRATOR_TYPUS_F4
                    && typus != (i32)UMBRATOR_TYPUS_NULLUS)
                || *positio >= ZEPHYRUM)
            {
                _culpa_nodi(s, (i32)UMBRATOR_CULPA_SENSUS_NON_LICET,
                    sn);
                sensus = (i32)UMBRATOR_SENSUS_NULLUS;
            }
            alioquin
            {
                *positio = (s32)xar_numerus(membra);
            }
        }
        si (tn == NIHIL)
        {
            perge;
        }
        series = _seriei_longitudo(s, _filius(e,
            (i32)UMBRATOR_MEMBRUM_SERIES), est_truncus);
        si (_membrum_quaerere(membra, tn->valor, NIHIL))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_MEMBRUM_DUPLEX, tn);
            si (sensus != (i32)UMBRATOR_SENSUS_NULLUS)
            {
                *positio = -I;
            }
            perge;
        }
        si (umbrator_nomen_reservatum(tn->valor))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_NOMEN_RESERVATUM, tn);
        }
        x = (UmbratorMembrum*)xar_addere(membra);
        si (x == NIHIL)
        {
            s->memoria_defecit = VERUM;
            redde membra;
        }
        x->titulus  = tn->valor;
        x->typus    = typus;
        x->sensus   = sensus;
        x->series   = series;
        x->nodus    = e;
    }
    redde membra;
}

interior vacuum
_truncum (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* tn = _tok(n,
        (i32)UMBRATOR_TRUNCUS_TOK_TITULUS);
    constans MateriaToken* ts = _tok(n,
        (i32)UMBRATOR_TRUNCUS_TOK_SEDES);
          UmbratorTruncus* x;
                      Xar* membra;
                      s32  positio;
                      s32  sedes  = -I;
                      b32  bene   = tn != NIHIL && ts != NIHIL;

    si (!bene)
    {
        redde;
    }
    bene   = _titulus_liber(s, tn);
    sedes  = umbrator_sedes_ex_nomine(ts->valor);
    si (sedes < ZEPHYRUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_SEDES_IGNOTA, ts);
        bene = FALSUM;
    }
    alioquin si (_truncus_sedis(s, (i32)sedes) != NIHIL)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_SEDES_OCCUPATA, ts);
        bene = FALSUM;
    }
    alioquin si (_globale_occupatum(s, ts->valor))
    {
        /* nomen sedis iam aliud nominat (e.g. functio 'materia') */
        _culpa(s, (i32)UMBRATOR_CULPA_NOMEN_OCCUPATUM, ts);
        bene = FALSUM;
    }
    membra = _membra(s, n, (i32)UMBRATOR_TRUNCUS_MEMBRA, VERUM,
        &positio);
    si (membra == NIHIL)
    {
        redde;
    }
    si (xar_numerus(membra) == ZEPHYRUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_CORPUS_VACUUM, tn);
    }
    si (!bene)
    {
        redde;
    }
    x = (UmbratorTruncus*)xar_addere(s->iudicium->trunci);
    si (x == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    x->titulus  = tn->valor;
    x->sedes    = (i32)sedes;
    x->membra   = membra;
    x->nodus    = n;
    x->plagula  = s->plagula;
}

interior vacuum
_structuram (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* tn = _tok(n,
        (i32)UMBRATOR_STRUCTURA_TOK_TITULUS);
        UmbratorStructura* x;
                      Xar* membra;
                      s32  positio;
                      b32  bene;

    si (tn == NIHIL)
    {
        redde;
    }
    bene = _titulus_liber(s, tn);
    membra = _membra(s, n, (i32)UMBRATOR_STRUCTURA_MEMBRA, FALSUM,
        &positio);
    si (membra == NIHIL)
    {
        redde;
    }
    si (xar_numerus(membra) == ZEPHYRUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_CORPUS_VACUUM, tn);
    }
    si (!bene)
    {
        redde;
    }
    x = (UmbratorStructura*)xar_addere(s->iudicium->structurae);
    si (x == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    x->titulus  = tn->valor;
    x->membra   = membra;
    x->positio  = positio;
    x->nodus    = n;
    x->plagula  = s->plagula;
}

interior vacuum
_rem (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* tt = _tok(n, (i32)UMBRATOR_RES_TOK_TYPUS);
    constans MateriaToken* tn = _tok(n, (i32)UMBRATOR_RES_TOK_TITULUS);
    constans MateriaToken* ti = _tok(n, (i32)UMBRATOR_RES_TOK_INDEX);
              UmbratorRes* x;
                      i32  typus;
                      i32  k;
                      i32  m = xar_numerus(s->iudicium->res);
                   duplex  v = 0.0;
                      b32  bene;

    si (tt == NIHIL || tn == NIHIL || ti == NIHIL)
    {
        redde;
    }
    typus  = umbrator_typus_ex_nomine(tt->valor);
    bene   = _est_res(typus);
    si (!bene)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_RES_TYPUS, tt);
    }
    bene = _titulus_liber(s, tn) && bene;
    si (!_integer(ti, &v) || v >= (duplex)UMBRATOR_RES_MAXIMAE)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_RES_INDEX, ti);
        redde;
    }
    per (k = ZEPHYRUM; k < m && bene; k++)
    {
        UmbratorRes* e = (UmbratorRes*)xar_obtinere(s->iudicium->res,
            k);

        si (e->typus == typus && e->index == (i32)v)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_RES_INDEX_OCCUPATUS, ti);
            bene = FALSUM;
        }
    }
    si (!bene)
    {
        redde;
    }
    x = (UmbratorRes*)xar_addere(s->iudicium->res);
    si (x == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    x->titulus  = tn->valor;
    x->typus    = typus;
    x->index    = (i32)v;
    x->nodus    = n;
    x->plagula  = s->plagula;
}

/* regulae ingressus (vertex, pixelum) et sensuum parametrorum */
interior vacuum
_ingressum (
                    Iudex* s,
    constans MateriaNodus* n,
          UmbratorFunctio* f)
{
    constans MateriaToken* tt = _tok(n,
        (i32)UMBRATOR_FUNCTIO_TOK_TYPUS);
    constans MateriaToken* tn = _tok(n,
        (i32)UMBRATOR_FUNCTIO_TOK_TITULUS);
                      i32 m = xar_numerus(f->parametra);
                      i32 k;

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorMembrum* p = (UmbratorMembrum*)xar_obtinere(
            f->parametra, k);
        constans MateriaNodus* sn = _filius(p->nodus,
            (i32)UMBRATOR_PARAMETRUM_SENSUS);

        si (   p->sensus != (i32)UMBRATOR_SENSUS_NULLUS
            && (   f->gradus != (i32)UMBRATOR_GRADUS_VERTEX
                || p->sensus != (i32)UMBRATOR_SENSUS_INDEX_VERTICIS
                || (   p->typus != (i32)UMBRATOR_TYPUS_I32
                    && p->typus != (i32)UMBRATOR_TYPUS_NULLUS)))
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_SENSUS_NON_LICET, sn);
            p->sensus = (i32)UMBRATOR_SENSUS_NULLUS;
        }
        si (   f->gradus == (i32)UMBRATOR_GRADUS_VERTEX
            && p->typus  != (i32)UMBRATOR_TYPUS_NULLUS
            && umbrator_typus_basis(p->typus)
                == (i32)UMBRATOR_TYPUS_NULLUS)
        {
            _culpa_nodi(s, (i32)UMBRATOR_CULPA_INGRESSUS_PARAMETRUM,
                p->nodus);
        }
    }
    si (f->gradus == (i32)UMBRATOR_GRADUS_VERTEX)
    {
        UmbratorStructura* st = NIHIL;

        si (f->typus >= (i32)UMBRATOR_TYPUS_STRUCTURA)
        {
            st = (UmbratorStructura*)xar_obtinere(
                s->iudicium->structurae,
                f->typus - (i32)UMBRATOR_TYPUS_STRUCTURA);
        }
        si (   f->typus != (i32)UMBRATOR_TYPUS_NULLUS
            && (st == NIHIL || st->positio < ZEPHYRUM))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_INGRESSUS_FRUCTUS, tt);
        }
    }
    si (f->gradus == (i32)UMBRATOR_GRADUS_PIXELUM)
    {
        UmbratorMembrum* p = m == I
            ? (UmbratorMembrum*)xar_obtinere(f->parametra, ZEPHYRUM)
            : NIHIL;

        si (   p == NIHIL
            || (   p->typus < (i32)UMBRATOR_TYPUS_STRUCTURA
                && p->typus != (i32)UMBRATOR_TYPUS_NULLUS))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_INGRESSUS_PARAMETRUM, tn);
        }
        si (   f->typus != (i32)UMBRATOR_TYPUS_F4
            && f->typus != (i32)UMBRATOR_TYPUS_VACUUM
            && f->typus != (i32)UMBRATOR_TYPUS_NULLUS)
        {
            _culpa(s, (i32)UMBRATOR_CULPA_INGRESSUS_FRUCTUS, tt);
        }
    }
}

interior vacuum
_functionem (
                    Iudex* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* tg = _tok(n,
        (i32)UMBRATOR_FUNCTIO_TOK_GRADUS);
    constans MateriaToken* tt = _tok(n,
        (i32)UMBRATOR_FUNCTIO_TOK_TYPUS);
    constans MateriaToken* tn = _tok(n,
        (i32)UMBRATOR_FUNCTIO_TOK_TITULUS);
    constans MateriaNodus* pn = _filius(n,
        (i32)UMBRATOR_FUNCTIO_PARAMETRA);
    constans MateriaNodus* cn = _filius(n,
        (i32)UMBRATOR_FUNCTIO_CORPUS);
          UmbratorFunctio  f;
          UmbratorFunctio* x;
                      i32  m = _lista(pn, (i32)UMBRATOR_INCLUSA_LIBERI);
                      i32  j;
                      b32  liber;
                      b32  reddit;

    si (tt == NIHIL || tn == NIHIL)
    {
        redde;
    }
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.titulus  = tn->valor;
    f.nodus    = n;
    f.plagula  = s->plagula;
    f.gradus  = _est(tg, UMBRATOR_LEX_VERTEX)
        ? (i32)UMBRATOR_GRADUS_VERTEX
        : _est(tg, UMBRATOR_LEX_PIXELUM)
            ? (i32)UMBRATOR_GRADUS_PIXELUM
            : (i32)UMBRATOR_GRADUS_NULLUS;
    f.typus = _typus_nominis(s, tt);
    si (_est_res(f.typus))
    {
        _culpa(s, (i32)UMBRATOR_CULPA_TYPUS_NON_LICET, tt);
        f.typus = (i32)UMBRATOR_TYPUS_NULLUS;
    }
    liber = _titulus_liber(s, tn);
    f.parametra = xar_creare(s->piscina,
        (i32)magnitudo(UmbratorMembrum));
    si (f.parametra == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    s->functio          = &f;
    s->locales_numerus  = ZEPHYRUM;
    per (j = ZEPHYRUM; j < m; j++)
    {
        constans MateriaNodus* e = _elementum(pn,
            (i32)UMBRATOR_INCLUSA_LIBERI, j);
        constans MateriaToken* pt;
        constans MateriaToken* pp;
              UmbratorMembrum* p;
                          i32  typus;

        si (e == NIHIL || e->genus != (s32)UMBRATOR_GENUS_PARAMETRUM)
        {
            perge;
        }
        pt     = _tok(e, (i32)UMBRATOR_PARAMETRUM_TOK_TYPUS);
        pp     = _tok(e, (i32)UMBRATOR_PARAMETRUM_TOK_TITULUS);
        typus  = _typus_nominis(s, pt);
        si (typus == (i32)UMBRATOR_TYPUS_VACUUM || _est_res(typus))
        {
            _culpa(s, (i32)UMBRATOR_CULPA_TYPUS_NON_LICET, pt);
            typus = (i32)UMBRATOR_TYPUS_NULLUS;
        }
        si (pp == NIHIL)
        {
            perge;
        }
        p = (UmbratorMembrum*)xar_addere(f.parametra);
        si (p == NIHIL)
        {
            s->memoria_defecit = VERUM;
            frange;
        }
        p->titulus  = pp->valor;
        p->typus    = typus;
        p->sensus  = _sensus(s,
            _filius(e, (i32)UMBRATOR_PARAMETRUM_SENSUS));
        p->series  = ZEPHYRUM;
        p->nodus   = e;
        si (_titulus_liber(s, pp))
        {
            (vacuum)_localem_addere(s, pp, typus);
        }
    }
    _ingressum(s, n, &f);
    reddit = _clausum(s, cn);
    si (   !reddit && f.typus != (i32)UMBRATOR_TYPUS_VACUUM
        && f.typus != (i32)UMBRATOR_TYPUS_NULLUS)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_REDDE_DEEST, tn);
    }
    s->functio          = NIHIL;
    s->locales_numerus  = ZEPHYRUM;
    si (!liber)
    {
        redde;
    }
    x = (UmbratorFunctio*)xar_addere(s->iudicium->functiones);
    si (x == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde;
    }
    *x = f;
}


/* ==================================================
 * Plagulae
 * ================================================== */

/* via inter signa citationis */
interior chorda
_via_inclusa (
    constans MateriaToken* t)
{
    chorda via = t->valor;

    si (via.mensura >= II)
    {
        via.datum++;
        via.mensura -= II;
    }
    redde via;
}

interior s32
_plagula_quaerere (
     Iudex* s,
    chorda  via)
{
    s32 k;
    s32 m = (s32)xar_numerus(s->iudicium->plagulae);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorPlagula* p = (UmbratorPlagula*)xar_obtinere_s(
            s->iudicium->plagulae, k);

        si (chorda_aequalis(p->via, via))
        {
            redde k;
        }
    }
    redde -I;
}

/* plagulam (et quas includit) legit et parsat. Reddit indicem; -I
 * ignota, -II circulus. */
interior s32
_onerare (
     Iudex* s,
    chorda  via)
{
    UmbratorPlagula* p;
                s32  index = _plagula_quaerere(s, via);
                s32  prior = s->plagula;
                i32  k;
                i32  m;
                i32  j;

    si (index >= ZEPHYRUM)
    {
        p = (UmbratorPlagula*)xar_obtinere_s(s->iudicium->plagulae,
            index);
        redde p->status == (i32)STATUS_IN_ONERE ? -II : index;
    }
    per (k = ZEPHYRUM; k < s->fontes_numerus; k++)
    {
        si (chorda_aequalis_literis(via, s->fontes[k].via))
        {
            frange;
        }
    }
    si (k >= s->fontes_numerus)
    {
        redde -I;
    }
    index  = (s32)xar_numerus(s->iudicium->plagulae);
    p      = (UmbratorPlagula*)xar_addere(s->iudicium->plagulae);
    si (p == NIHIL)
    {
        s->memoria_defecit = VERUM;
        redde -I;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->via      = chorda_ex_literis(s->fontes[k].via, s->piscina);
    p->textus   = s->fontes[k].textus;
    p->mensura  = s->fontes[k].mensura;
    p->status   = (i32)STATUS_IN_ONERE;
    p->radix   = umbrator_arbor_parsare(s->piscina, p->textus,
        p->mensura, &p->parsura);
    s->plagula = index;
    si (p->radix == NIHIL)
    {
        s->memoria_defecit = VERUM;
    }
    alioquin si (!p->parsura.sana)
    {
        Xar* d = umbrator_arbor_diagnostica(s->piscina, p->radix);

        s->syntaxis  = VERUM;
        m            = d != NIHIL ? xar_numerus(d) : ZEPHYRUM;
        per (j = ZEPHYRUM; j < m; j++)
        {
            MateriaDiagnosticum* e = (MateriaDiagnosticum*)xar_obtinere(
                d, j);
                  UmbratorCulpa* c = (UmbratorCulpa*)xar_addere(
                      s->iudicium->culpae);

            si (c == NIHIL)
            {
                s->memoria_defecit = VERUM;
                frange;
            }
            c->codex    = (i32)UMBRATOR_CULPA_SYNTAXIS;
            c->plagula  = index;
            c->offset   = e->tractus.initium;
            c->mensura = e->tractus.finis > e->tractus.initium
                ? (i32)(e->tractus.finis - e->tractus.initium)
                : ZEPHYRUM;
            c->linea    = e->tractus.linea;
            c->columna  = e->tractus.columna;
        }
    }
    alioquin
    {
        m = _lista(p->radix, (i32)UMBRATOR_DOCUMENTUM_LIBERI);
        per (j = ZEPHYRUM; j < m; j++)
        {
            constans MateriaNodus* e = _elementum(p->radix,
                (i32)UMBRATOR_DOCUMENTUM_LIBERI, j);
            constans MateriaToken* t;
                              s32  r;

            si (e == NIHIL || e->genus != (s32)UMBRATOR_GENUS_INCLUSIO)
            {
                perge;
            }
            t = _tok(e, (i32)UMBRATOR_INCLUSIO_TOK_VIA);
            si (t == NIHIL)
            {
                perge;
            }
            r           = _onerare(s, _via_inclusa(t));
            s->plagula  = index;
            si (r == -I)
            {
                _culpa(s, (i32)UMBRATOR_CULPA_INCLUSIO_IGNOTA, t);
            }
            alioquin si (r == -II)
            {
                _culpa(s, (i32)UMBRATOR_CULPA_INCLUSIO_CIRCULARIS, t);
            }
        }
    }
    /* Xar elementa non movet, sed index tutior est */
    p = (UmbratorPlagula*)xar_obtinere_s(s->iudicium->plagulae, index);
    p->status = (i32)STATUS_ONERATA;
    s->plagula = prior;
    redde index;
}

interior vacuum
_declarare (
    Iudex* s,
      s32  index)
{
    UmbratorPlagula* p = (UmbratorPlagula*)xar_obtinere_s(
        s->iudicium->plagulae, index);
                s32 prior = s->plagula;
                i32 m;
                i32 j;

    si (p == NIHIL || p->status == (i32)STATUS_DECLARATA)
    {
        redde;
    }
    p->status   = (i32)STATUS_DECLARATA;
    s->plagula  = index;
    m           = _lista(p->radix, (i32)UMBRATOR_DOCUMENTUM_LIBERI);
    per (j = ZEPHYRUM; j < m; j++)
    {
        constans MateriaNodus* e = _elementum(p->radix,
            (i32)UMBRATOR_DOCUMENTUM_LIBERI, j);
        constans MateriaToken* t;

        si (e == NIHIL)
        {
            perge;
        }
        commutatio (e->genus)
        {
            casus UMBRATOR_GENUS_INCLUSIO:
                t = _tok(e, (i32)UMBRATOR_INCLUSIO_TOK_VIA);
                si (t != NIHIL)
                {
                    _declarare(s,
                        _plagula_quaerere(s, _via_inclusa(t)));
                    s->plagula = index;
                }
                frange;
            casus UMBRATOR_GENUS_TRUNCUS:
                _truncum(s, e);
                frange;
            casus UMBRATOR_GENUS_STRUCTURA:
                _structuram(s, e);
                frange;
            casus UMBRATOR_GENUS_RES:
                _rem(s, e);
                frange;
            casus UMBRATOR_GENUS_FUNCTIO:
                _functionem(s, e);
                frange;
            ordinarius:
                frange;
        }
    }
    s->plagula = prior;
}


/* ==================================================
 * Typi notati: ordinatio et quaestio
 * ================================================== */

interior integer
_notatos_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    size_t x = (size_t)((constans TypusNotatus*)a)->nodus;
    size_t y = (size_t)((constans TypusNotatus*)b)->nodus;

    redde x < y ? -I : x > y ? I : ZEPHYRUM;
}

i32
umbrator_iudicium_typus (
    constans UmbratorIudicium* iudicium,
        constans MateriaNodus* expressio)
{
    constans TypusNotatus* tabula;
                   size_t  quaesitum  = (size_t)expressio;
                      s32  imum       = ZEPHYRUM;
                      s32  summum;

    si (iudicium == NIHIL || iudicium->typi == NIHIL)
    {
        redde (i32)UMBRATOR_TYPUS_NULLUS;
    }
    tabula = (constans TypusNotatus*)iudicium->typi;
    summum = (s32)iudicium->typi_numerus - I;
    dum (imum <= summum)
    {
           s32 medium  = imum + (summum - imum) / II;
        size_t hic     = (size_t)tabula[medium].nodus;

        si (hic == quaesitum)
        {
            redde tabula[medium].typus;
        }
        si (hic < quaesitum)
        {
            imum = medium + I;
        }
        alioquin
        {
            summum = medium - I;
        }
    }
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}


/* ==================================================
 * Ianua
 * ================================================== */

UmbratorIudicium*
umbrator_iudicare (
                  Piscina* piscina,
    constans UmbratorFons* fontes,
                      i32  numerus,
       constans character* via_radicis)
{
               Iudex* s;
    UmbratorIudicium* x;
        TypusNotatus* tabula;
                 s32  radix;
                 i32  m;
                 i32  k;

    si (piscina == NIHIL || fontes == NIHIL || via_radicis == NIHIL)
    {
        redde NIHIL;
    }
    s = (Iudex*)piscina_allocare(piscina, (i32)magnitudo(Iudex));
    x = (UmbratorIudicium*)piscina_allocare(piscina,
        (i32)magnitudo(UmbratorIudicium));
    si (s == NIHIL || x == NIHIL)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(x, ZEPHYRUM, magnitudo(*x));
    x->culpae    = xar_creare(piscina, (i32)magnitudo(UmbratorCulpa));
    x->plagulae  = xar_creare(piscina,
        (i32)magnitudo(UmbratorPlagula));
    x->trunci    = xar_creare(piscina,
        (i32)magnitudo(UmbratorTruncus));
    x->structurae = xar_creare(piscina,
        (i32)magnitudo(UmbratorStructura));
    x->res = xar_creare(piscina, (i32)magnitudo(UmbratorRes));
    x->functiones = xar_creare(piscina,
        (i32)magnitudo(UmbratorFunctio));
    s->notati = xar_creare(piscina, (i32)magnitudo(TypusNotatus));
    si (   x->culpae == NIHIL || x->plagulae == NIHIL
        || x->trunci == NIHIL || x->structurae == NIHIL
        || x->res    == NIHIL || x->functiones == NIHIL
        || s->notati == NIHIL)
    {
        redde NIHIL;
    }
    s->piscina         = piscina;
    s->iudicium        = x;
    s->fontes          = fontes;
    s->fontes_numerus  = numerus;
    s->plagula         = -I;

    radix = _onerare(s, chorda_ex_literis(via_radicis, piscina));
    si (radix < ZEPHYRUM)
    {
        _culpa(s, (i32)UMBRATOR_CULPA_PLAGULA_IGNOTA, NIHIL);
    }
    alioquin si (!s->syntaxis && xar_numerus(x->culpae) == ZEPHYRUM)
    {
        _declarare(s, radix);
    }
    si (s->memoria_defecit)
    {
        redde NIHIL;
    }
    /* typi notati per nodum ordinati */
    m = xar_numerus(s->notati);
    si (m > ZEPHYRUM)
    {
        tabula = (TypusNotatus*)piscina_allocare(piscina,
            m * (i32)magnitudo(TypusNotatus));
        si (tabula == NIHIL)
        {
            redde NIHIL;
        }
        per (k = ZEPHYRUM; k < m; k++)
        {
            tabula[k] = *(TypusNotatus*)xar_obtinere(s->notati, k);
        }
        qsort(tabula, (size_t)m, magnitudo(TypusNotatus),
            _notatos_comparare);
        x->typi          = tabula;
        x->typi_numerus  = m;
    }
    x->sanum = xar_numerus(x->culpae) == ZEPHYRUM;
    redde x;
}
