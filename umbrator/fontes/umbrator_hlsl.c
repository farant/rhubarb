/* umbrator_hlsl.c - vide umbrator_hlsl.h */

#include "umbrator_hlsl.h"
#include "umbrator_typi.h"
#include "umbrator_registrum.h"
#include "umbrator_registrum_coctum.h"
#include "umbrator_lexicon.h"
#include "chorda_aedificator.h"
#include "materia_nodus.h"
#include "materia_token.h"
#include "xar.h"
#include <string.h>

#define ARGUMENTA_MAXIMA XVI
#define LINEAE_VACUAE    III    /* supra hoc '#line N' scribitur */
#define GRADUS_INDENTIS  IV

nomen structura {
            ChordaAedificator* a;
    constans UmbratorIudicium* x;
                          i32  linea;      /* linea fontis quam linea
                                            * effusionis currens
                                            * repraesentat */
                          b32 initium;    /* in initio lineae */
                          i32 altitudo;
                          b32 defecit;
} Scriptor;

interior vacuum
_expressio (
                 Scriptor* s,
    constans MateriaNodus* n);

interior vacuum
_sententia (
                 Scriptor* s,
    constans MateriaNodus* n);


/* ==================================================
 * Effusio
 * ================================================== */

interior vacuum
_lit (
              Scriptor* s,
    constans character* textus)
{
    si (!chorda_aedificator_appendere_literis(s->a, textus))
    {
        s->defecit = VERUM;
    }
}

interior vacuum
_chordam (
    Scriptor* s,
      chorda  textus)
{
    si (!chorda_aedificator_appendere_chorda(s->a, textus))
    {
        s->defecit = VERUM;
    }
}

interior vacuum
_num (
    Scriptor* s,
         i32  n)
{
    si (!chorda_aedificator_appendere_i32(s->a, n))
    {
        s->defecit = VERUM;
    }
}

interior vacuum
_linea_nova (
    Scriptor* s)
{
    _lit(s, "\n");
    s->linea++;
    s->initium = VERUM;
}

/* effusionem ad lineam fontis 'linea' ducit; deinde indentat (in
 * initio lineae) aut spatium unum ponit */
interior vacuum
_ad_lineam (
    Scriptor* s,
         i32  linea)
{
    si (linea > s->linea)
    {
        si (!s->initium)
        {
            _linea_nova(s);
        }
        si (linea - s->linea > (i32)LINEAE_VACUAE)
        {
            _lit(s, "#line ");
            _num(s, linea);
            _lit(s, "\n");
            s->linea = linea;
        }
        dum (s->linea < linea)
        {
            _linea_nova(s);
        }
    }
    si (s->initium)
    {
        si (!chorda_aedificator_appendere_repetita(s->a, ' ',
                s->altitudo * (i32)GRADUS_INDENTIS))
        {
            s->defecit = VERUM;
        }
        s->initium = FALSUM;
    }
    alioquin
    {
        _lit(s, " ");
    }
}


/* ==================================================
 * Arbor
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

/* elementum k-tum listae in loco; NIHIL extra fines aut si nodus non
 * est */
interior constans MateriaNodus*
_elementum (
    constans MateriaNodus* n,
                      i32  locus,
                      i32  k)
{
    constans MateriaValor* v;

    si (   n                    == NIHIL || locus >= n->numerus_locorum
        || n->loci[locus].genus != MATERIA_VALOR_LISTA
        || k                    >= n->loci[locus].datum.lista.mensura)
    {
        redde NIHIL;
    }
    v = (constans MateriaValor*)xar_obtinere(
        n->loci[locus].datum.lista.xar, k);
    si (v == NIHIL || v->genus != MATERIA_VALOR_NODUS)
    {
        redde NIHIL;
    }
    redde v->datum.nodus;
}

interior i32
_longitudo (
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

/* lexema primum nodi (sinistrum) */
interior constans MateriaToken*
_primus (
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
        constans MateriaToken* t = NIHIL;

        commutatio (n->loci[k].genus)
        {
            casus MATERIA_VALOR_TOKEN:
                t = n->loci[k].datum.token;
                frange;
            casus MATERIA_VALOR_NODUS:
                t = _primus(n->loci[k].datum.nodus);
                frange;
            casus MATERIA_VALOR_LISTA:
                per (j = ZEPHYRUM;
                     j < n->loci[k].datum.lista.mensura && t == NIHIL;
                     j++)
                {
                    t = _primus(_elementum(n, k, j));
                }
                frange;
            ordinarius:
                frange;
        }
        si (t != NIHIL)
        {
            redde t;
        }
    }
    redde NIHIL;
}

/* unitas (sententia, uncus) ad lineam lexematis sui */
interior vacuum
_unitas (
                 Scriptor* s,
    constans MateriaToken* t)
{
    _ad_lineam(s, t != NIHIL ? (i32)t->linea : s->linea);
}


/* ==================================================
 * Typi
 * ================================================== */

hic_manens constans character* constans TYPI_HLSL[] = {
    "?", "void", "bool", "int", "int2", "int3", "int4", "float",
    "float2", "float3", "float4", "float4x4", "Texture2D",
    "SamplerState"
};

/* nomen typi ex lexemate: typus fundamentalis aut nomen structurae */
interior vacuum
_typus_lexematis (
                 Scriptor* s,
    constans MateriaToken* t)
{
    i32 typus;

    si (t == NIHIL)
    {
        redde;
    }
    typus = umbrator_typus_ex_nomine(t->valor);
    si (typus == (i32)UMBRATOR_TYPUS_NULLUS)
    {
        _chordam(s, t->valor);
    }
    alioquin
    {
        _lit(s, TYPI_HLSL[typus]);
    }
}

interior vacuum
_typus_numeri (
    Scriptor* s,
         i32  typus)
{
    si (typus <= (i32)UMBRATOR_TYPUS_CAPTOR)
    {
        _lit(s, TYPI_HLSL[typus]);
    }
    alioquin si (typus >= (i32)UMBRATOR_TYPUS_STRUCTURA)
    {
        UmbratorStructura* st = (UmbratorStructura*)xar_obtinere(
            s->x->structurae, typus - (i32)UMBRATOR_TYPUS_STRUCTURA);

        si (st != NIHIL)
        {
            _chordam(s, st->titulus);
        }
    }
}


/* ==================================================
 * Expressiones
 * ================================================== */

/* argumenta vocationis (sine commatibus); reddit numerum */
interior i32
_argumenta (
     constans MateriaNodus*  vocatio,
     constans MateriaNodus** nodi)
{
    constans MateriaNodus* an = _filius(vocatio,
        (i32)UMBRATOR_VOCATIO_ARGUMENTA);
                      i32 m = _longitudo(an,
                          (i32)UMBRATOR_INCLUSA_LIBERI);
                      i32 numerus = ZEPHYRUM;
                      i32 k;

    per (k = ZEPHYRUM; k < m && numerus < (i32)ARGUMENTA_MAXIMA; k++)
    {
        constans MateriaNodus* e = _elementum(an,
            (i32)UMBRATOR_INCLUSA_LIBERI, k);

        si (e != NIHIL && e->genus != (s32)UMBRATOR_GENUS_COMMA)
        {
            nodi[numerus++] = e;
        }
    }
    redde numerus;
}

interior vacuum
_argumenta_scribere (
                 Scriptor*  s,
    constans MateriaNodus** nodi,
                      i32   numerus)
{
    i32 k;

    _lit(s, "(");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (k > ZEPHYRUM)
        {
            _lit(s, ", ");
        }
        _expressio(s, nodi[k]);
    }
    _lit(s, ")");
}

/* exemplar functionis insitae: %1..%4 argumenta sunt */
interior vacuum
_exemplar (
                 Scriptor*  s,
       constans character*  exemplar,
    constans MateriaNodus** nodi,
                      i32   numerus)
{
    constans character* p = exemplar;
             character  unus[II];

    unus[I] = '\0';
    dum (*p != '\0')
    {
        si (p[0] == '%' && p[I] >= '1' && p[I] <= '4')
        {
            i32 k = (i32)(p[I] - '1');

            si (k < numerus)
            {
                _expressio(s, nodi[k]);
            }
            p += II;
            perge;
        }
        unus[0] = *p;
        _lit(s, unus);
        p++;
    }
}

interior vacuum
_vocatio (
                 Scriptor* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* nodi[ARGUMENTA_MAXIMA];
    constans MateriaNodus* fn = _filius(n,
        (i32)UMBRATOR_VOCATIO_FUNCTIO);
       constans MateriaToken* t = _tok(fn, (i32)UMBRATOR_LEXEMA_TOK);
     constans UmbratorInsita* insita;
                         i32  numerus = _argumenta(n, nodi);
                         i32  typus;

    si (t == NIHIL)
    {
        redde;
    }
    typus = umbrator_typus_ex_nomine(t->valor);
    si (typus != (i32)UMBRATOR_TYPUS_NULLUS)
    {
        _lit(s, TYPI_HLSL[typus]);
        _argumenta_scribere(s, nodi, numerus);
        redde;
    }
    insita = umbrator_insita_quaerere(t->valor);
    si (insita != NIHIL)
    {
        _exemplar(s, insita->hlsl, nodi, numerus);
        redde;
    }
    _chordam(s, t->valor);
    _argumenta_scribere(s, nodi, numerus);
}

interior vacuum
_expressio (
                 Scriptor* s,
    constans MateriaNodus* n)
{
    constans MateriaToken* t;
    constans MateriaNodus* a;
    constans MateriaNodus* b;

    si (n == NIHIL)
    {
        redde;
    }
    commutatio (n->genus)
    {
        casus UMBRATOR_GENUS_TITULUS:
            t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
            }
            frange;
        casus UMBRATOR_GENUS_NUMERUS:
            t = _tok(n, (i32)UMBRATOR_LEXEMA_TOK);
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
                /* numerus integer scriptus qui f32 factus est */
                si (   t->genus == (s32)UMBRATOR_LEX_NUMERUS_INTEGER
                    && umbrator_iudicium_typus(s->x, n)
                        == (i32)UMBRATOR_TYPUS_F32)
                {
                    _lit(s, ".0");
                }
            }
            frange;
        casus UMBRATOR_GENUS_GREX:
            _lit(s, "(");
            _expressio(s, _filius(n, (i32)UMBRATOR_GREX_EXPRESSIO));
            _lit(s, ")");
            frange;
        casus UMBRATOR_GENUS_UNARIUM:
            t = _tok(n, (i32)UMBRATOR_UNARIUM_TOK_OPERATOR);
            a = _filius(n, (i32)UMBRATOR_UNARIUM_OPERANDUS);
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
            }
            /* '- -a' non fit '--a' */
            si (a != NIHIL && a->genus == (s32)UMBRATOR_GENUS_UNARIUM)
            {
                _lit(s, " ");
            }
            _expressio(s, a);
            frange;
        casus UMBRATOR_GENUS_BINARIUM:
        casus UMBRATOR_GENUS_ASSIGNATIO:
            a = _filius(n, (i32)UMBRATOR_BINARIUM_SINISTER);
            b = _filius(n, (i32)UMBRATOR_BINARIUM_DEXTER);
            t = _tok(n, (i32)UMBRATOR_BINARIUM_TOK_OPERATOR);
            si (   n->genus == (s32)UMBRATOR_GENUS_BINARIUM
                && umbrator_iudicium_typus(s->x, a)
                    == (i32)UMBRATOR_TYPUS_M4)
            {
                /* m4 * f4: productum matricis */
                _lit(s, "mul(");
                _expressio(s, a);
                _lit(s, ", ");
                _expressio(s, b);
                _lit(s, ")");
                frange;
            }
            _expressio(s, a);
            _lit(s, " ");
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
            }
            _lit(s, " ");
            _expressio(s, b);
            frange;
        casus UMBRATOR_GENUS_TERNARIUM:
            _expressio(s, _filius(n, (i32)UMBRATOR_TERNARIUM_CONDITIO));
            _lit(s, " ? ");
            _expressio(s, _filius(n, (i32)UMBRATOR_TERNARIUM_VERUM));
            _lit(s, " : ");
            _expressio(s, _filius(n, (i32)UMBRATOR_TERNARIUM_FALSUM));
            frange;
        casus UMBRATOR_GENUS_POSTFIXUM:
            _expressio(s, _filius(n,
                (i32)UMBRATOR_POSTFIXUM_OPERANDUS));
            t = _tok(n, (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR);
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
            }
            frange;
        casus UMBRATOR_GENUS_ACCESSUS:
            _expressio(s, _filius(n, (i32)UMBRATOR_ACCESSUS_OPERANDUS));
            _lit(s, ".");
            t = _tok(n, (i32)UMBRATOR_ACCESSUS_TOK_TITULUS);
            si (t != NIHIL)
            {
                _chordam(s, t->valor);
            }
            frange;
        casus UMBRATOR_GENUS_INDICATIO:
            _expressio(s, _filius(n,
                (i32)UMBRATOR_INDICATIO_OPERANDUS));
            _lit(s, "[");
            _expressio(s, _filius(n, (i32)UMBRATOR_INDICATIO_INDEX));
            _lit(s, "]");
            frange;
        casus UMBRATOR_GENUS_VOCATIO:
            _vocatio(s, n);
            frange;
        ordinarius:
            frange;
    }
}


/* ==================================================
 * Sententiae
 * ================================================== */

interior vacuum
_clausus (
                 Scriptor* s,
    constans MateriaNodus* n,
       constans character* post_aperturam)
{
    i32 m = _longitudo(n, (i32)UMBRATOR_INCLUSA_LIBERI);
    i32 k;

    si (n == NIHIL)
    {
        redde;
    }
    _unitas(s, _tok(n, (i32)UMBRATOR_INCLUSA_TOK_APERTURA));
    _lit(s, "{");
    si (post_aperturam != NIHIL)
    {
        _lit(s, post_aperturam);
    }
    s->altitudo++;
    per (k = ZEPHYRUM; k < m; k++)
    {
        _sententia(s, _elementum(n, (i32)UMBRATOR_INCLUSA_LIBERI, k));
    }
    s->altitudo--;
    _unitas(s, _tok(n, (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA));
    _lit(s, "}");
}

interior vacuum
_sententia (
                 Scriptor* s,
    constans MateriaNodus* n)
{
    constans MateriaNodus* a;

    si (n == NIHIL)
    {
        redde;
    }
    commutatio (n->genus)
    {
        casus UMBRATOR_GENUS_DECLARATIO:
            _unitas(s, _tok(n, (i32)UMBRATOR_DECLARATIO_TOK_TYPUS));
            _typus_lexematis(s,
                _tok(n, (i32)UMBRATOR_DECLARATIO_TOK_TYPUS));
            _lit(s, " ");
            si (_tok(n, (i32)UMBRATOR_DECLARATIO_TOK_TITULUS) != NIHIL)
            {
                _chordam(s, _tok(n,
                    (i32)UMBRATOR_DECLARATIO_TOK_TITULUS)->valor);
            }
            a = _filius(n, (i32)UMBRATOR_DECLARATIO_INITIUM);
            si (a != NIHIL)
            {
                _lit(s, " = ");
                _expressio(s, _filius(a, (i32)UMBRATOR_INITIUM_VALOR));
            }
            _lit(s, ";");
            frange;
        casus UMBRATOR_GENUS_SENTENTIA:
            a = _filius(n, (i32)UMBRATOR_SENTENTIA_EXPRESSIO);
            _unitas(s, _primus(a));
            _expressio(s, a);
            _lit(s, ";");
            frange;
        casus UMBRATOR_GENUS_SI:
            _unitas(s, _tok(n, (i32)UMBRATOR_SI_TOK_SI));
            _lit(s, "if (");
            _expressio(s, _filius(n, (i32)UMBRATOR_SI_CONDITIO));
            _lit(s, ")");
            _clausus(s, _filius(n, (i32)UMBRATOR_SI_CORPUS), NIHIL);
            a = _filius(n, (i32)UMBRATOR_SI_ALIOQUIN);
            si (a != NIHIL)
            {
                constans MateriaNodus* c = _filius(a,
                    (i32)UMBRATOR_ALIOQUIN_CORPUS);

                _unitas(s, _tok(a,
                    (i32)UMBRATOR_ALIOQUIN_TOK_ALIOQUIN));
                _lit(s, "else");
                si (c != NIHIL && c->genus == (s32)UMBRATOR_GENUS_SI)
                {
                    _sententia(s, c);
                }
                alioquin
                {
                    _clausus(s, c, NIHIL);
                }
            }
            frange;
        casus UMBRATOR_GENUS_PER:
            _unitas(s, _tok(n, (i32)UMBRATOR_PER_TOK_PER));
            _lit(s, "for (");
            _expressio(s, _filius(n, (i32)UMBRATOR_PER_INITIUM));
            _lit(s, "; ");
            _expressio(s, _filius(n, (i32)UMBRATOR_PER_CONDITIO));
            _lit(s, "; ");
            _expressio(s, _filius(n, (i32)UMBRATOR_PER_GRADUS));
            _lit(s, ")");
            _clausus(s, _filius(n, (i32)UMBRATOR_PER_CORPUS), NIHIL);
            frange;
        casus UMBRATOR_GENUS_REDDE:
            _unitas(s, _tok(n, (i32)UMBRATOR_REDDE_TOK_REDDE));
            _lit(s, "return");
            a = _filius(n, (i32)UMBRATOR_REDDE_VALOR);
            si (a != NIHIL)
            {
                _lit(s, " ");
                _expressio(s, a);
            }
            _lit(s, ";");
            frange;
        casus UMBRATOR_GENUS_EXCIDE:
            _unitas(s, _tok(n, (i32)UMBRATOR_EXCIDE_TOK_EXCIDE));
            _lit(s, "discard;");
            frange;
        casus UMBRATOR_GENUS_CLAUSUS:
            _clausus(s, n, NIHIL);
            frange;
        ordinarius:
            frange;
    }
}


/* ==================================================
 * Declarationes summae
 * ================================================== */

interior vacuum
_truncos (
    Scriptor* s)
{
    i32 m = xar_numerus(s->x->trunci);
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorTruncus* e =
            (UmbratorTruncus*)xar_obtinere(s->x->trunci,
            k);
                    i32 membra = xar_numerus(e->membra);

        _lit(s, "struct ");
        _chordam(s, e->titulus);
        _lit(s, " {\n");
        per (j = ZEPHYRUM; j < membra; j++)
        {
            UmbratorMembrum* x = (UmbratorMembrum*)xar_obtinere(
                e->membra, j);

            _lit(s, "    ");
            _typus_numeri(s, x->typus);
            _lit(s, " ");
            _chordam(s, x->titulus);
            si (x->series > ZEPHYRUM)
            {
                _lit(s, "[");
                _num(s, x->series);
                _lit(s, "]");
            }
            _lit(s, ";\n");
        }
        _lit(s, "};\ncbuffer ");
        _chordam(s, e->titulus);
        _lit(s, " : register(b");
        _num(s, e->sedes);
        _lit(s, ") { ");
        _chordam(s, e->titulus);
        _lit(s, " ");
        _lit(s, umbrator_sedes_titulus(e->sedes));
        _lit(s, "; };\n");
    }
}

interior vacuum
_res (
    Scriptor* s)
{
    i32 m = xar_numerus(s->x->res);
    i32 k;

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorRes* e = (UmbratorRes*)xar_obtinere(s->x->res, k);
                b32  textura = e->typus == (i32)UMBRATOR_TYPUS_TEXTURA2;

        _typus_numeri(s, e->typus);
        _lit(s, " ");
        _chordam(s, e->titulus);
        _lit(s, textura ? " : register(t" : " : register(s");
        _num(s, e->index);
        _lit(s, ");\n");
    }
}

interior vacuum
_structuras (
    Scriptor* s)
{
    i32 m = xar_numerus(s->x->structurae);
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorStructura* e = (UmbratorStructura*)xar_obtinere(
            s->x->structurae, k);
                      i32 membra  = xar_numerus(e->membra);
                      i32 ordo    = ZEPHYRUM;

        _lit(s, "struct ");
        _chordam(s, e->titulus);
        _lit(s, " {\n");
        per (j = ZEPHYRUM; j < membra; j++)
        {
            UmbratorMembrum* x = (UmbratorMembrum*)xar_obtinere(
                e->membra, j);

            _lit(s, "    ");
            _typus_numeri(s, x->typus);
            _lit(s, " ");
            _chordam(s, x->titulus);
            si (x->sensus == (i32)UMBRATOR_SENSUS_POSITIO)
            {
                _lit(s, " : SV_Position;\n");
            }
            alioquin
            {
                _lit(s, " : TEXCOORD");
                _num(s, ordo++);
                _lit(s, ";\n");
            }
        }
        _lit(s, "};\n");
    }
}

interior vacuum
_functionem (
           Scriptor* s,
    UmbratorFunctio* f)
{
    constans MateriaToken* primus = _primus(f->nodus);
          UmbratorPlagula* plagula = (UmbratorPlagula*)xar_obtinere_s(
              s->x->plagulae, f->plagula);
          UmbratorMembrum* index       = NIHIL;
                      i32  m           = xar_numerus(f->parametra);
                      i32  attributum  = ZEPHYRUM;
                      i32  k;

    /* '#line N "via"': linea sequens linea N fontis est */
    si (!s->initium)
    {
        _lit(s, "\n");
    }
    _lit(s, "#line ");
    _num(s, primus != NIHIL ? (i32)primus->linea : I);
    _lit(s, " \"");
    si (plagula != NIHIL)
    {
        _chordam(s, plagula->via);
    }
    _lit(s, "\"\n");
    s->linea     = primus != NIHIL ? (i32)primus->linea : I;
    s->initium   = VERUM;
    s->altitudo  = ZEPHYRUM;

    _typus_numeri(s, f->typus);
    _lit(s, " ");
    _chordam(s, f->titulus);
    _lit(s, "(");
    s->initium = FALSUM;
    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorMembrum* p =
            (UmbratorMembrum*)xar_obtinere(f->parametra,
            k);

        si (k > ZEPHYRUM)
        {
            _lit(s, ", ");
        }
        si (   f->gradus == (i32)UMBRATOR_GRADUS_VERTEX
            && p->sensus == (i32)UMBRATOR_SENSUS_INDEX_VERTICIS)
        {
            _lit(s, "uint umbrator_");
            _chordam(s, p->titulus);
            _lit(s, " : SV_VertexID");
            index = p;
            perge;
        }
        _typus_numeri(s, p->typus);
        _lit(s, " ");
        _chordam(s, p->titulus);
        si (f->gradus == (i32)UMBRATOR_GRADUS_VERTEX)
        {
            _lit(s, " : ATTR");
            _num(s, attributum++);
        }
    }
    _lit(s, ")");
    si (   f->gradus == (i32)UMBRATOR_GRADUS_PIXELUM
        && f->typus  == (i32)UMBRATOR_TYPUS_F4)
    {
        _lit(s, " : SV_Target");
    }
    si (index != NIHIL)
    {
        /* HLSL indicem uint postulat; lingua nostra i32 habet */
        _unitas(s, _tok(_filius(f->nodus, (i32)UMBRATOR_FUNCTIO_CORPUS),
            (i32)UMBRATOR_INCLUSA_TOK_APERTURA));
        _lit(s, "{ int ");
        _chordam(s, index->titulus);
        _lit(s, " = (int)umbrator_");
        _chordam(s, index->titulus);
        _lit(s, ";");
        /* corpus sine unco aperiente iterum scripto */
        {
            constans MateriaNodus* c = _filius(f->nodus,
                (i32)UMBRATOR_FUNCTIO_CORPUS);
                              i32 n = _longitudo(c,
                                  (i32)UMBRATOR_INCLUSA_LIBERI);

            s->altitudo++;
            per (k = ZEPHYRUM; k < n; k++)
            {
                _sententia(s, _elementum(c,
                    (i32)UMBRATOR_INCLUSA_LIBERI, k));
            }
            s->altitudo--;
            _unitas(s, _tok(c, (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA));
            _lit(s, "}");
        }
    }
    alioquin
    {
        _clausus(s, _filius(f->nodus, (i32)UMBRATOR_FUNCTIO_CORPUS),
            NIHIL);
    }
    _lit(s, "\n");
    s->initium = VERUM;
}


/* ==================================================
 * Interfacies
 * ================================================== */

chorda
umbrator_hlsl_scribere (
                      Piscina* piscina,
    constans UmbratorIudicium* iudicium)
{
           Scriptor  s;
             chorda  nulla;
    UmbratorPlagula* radix;
                i32  m;
                i32  k;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    si (piscina == NIHIL || iudicium == NIHIL || !iudicium->sanum)
    {
        redde nulla;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.a = chorda_aedificator_creare(piscina, 4096);
    si (s.a == NIHIL)
    {
        redde nulla;
    }
    s.x        = iudicium;
    s.initium  = VERUM;
    s.linea    = I;

    radix = (UmbratorPlagula*)xar_obtinere(iudicium->plagulae,
        ZEPHYRUM);
    _lit(&s, "/* GENERATUM ab umbratore ex ");
    si (radix != NIHIL)
    {
        _chordam(&s, radix->via);
    }
    _lit(&s, " - noli manu mutare */\n");
    _truncos(&s);
    _res(&s);
    _structuras(&s);
    m = xar_numerus(iudicium->functiones);
    per (k = ZEPHYRUM; k < m; k++)
    {
        _functionem(&s, (UmbratorFunctio*)xar_obtinere(
            iudicium->functiones, k));
    }
    si (s.defecit)
    {
        redde nulla;
    }
    redde chorda_aedificator_finire(s.a);
}
