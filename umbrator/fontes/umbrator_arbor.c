/* umbrator_arbor.c - Aedificator linguae umbratorum (vide
 * umbrator_arbor.h)
 *
 * Duo gradus: (I) lector totus currit, trivia lexematibus substantivis
 * ligantur, substantiva in seriem planam eunt; (II) descensus
 * recursivus per seriem cum prospectu (lexema currens + duo).
 *
 * LEX PROGRESSUS: omnis circuitus qui listam legit aut lexema sumit
 * aut exit. Functio quae NIHIL reddit NIHIL sumpsit.
 */

#include "umbrator_arbor.h"
#include "umbrator_lector.h"
#include "umbrator_lexicon.h"
#include "umbrator_registrum.h"
#include "materia_diagnostica.h"
#include "materia_lexicon.h"
#include "materia_token.h"


/* ==================================================
 * Status aedificationis
 * ================================================== */

nomen structura {
              Piscina*  piscina;
         MateriaToken** lexemata;    /* substantiva; ultimum FINIS */
                  i32   numerus;
                  i32   cursor;
                  i32   profunditas;
      UmbratorParsura*  relatio;
                  b32   memoria_defecit;
} UmbratorStructio;

interior MateriaNodus*
_expressio (
    UmbratorStructio* p);

interior MateriaNodus*
_clausus (
    UmbratorStructio* p);

interior MateriaNodus*
_si (
    UmbratorStructio* p);


/* ==================================================
 * Prospectus et sumptio
 * ================================================== */

/* genus lexematis k post currens; ultra finem FINIS */
interior s32
_genus (
    constans UmbratorStructio* p,
                          i32  k)
{
    i32 i = p->cursor + k;

    si (i >= p->numerus)
    {
        i = p->numerus - I;
    }
    redde p->lexemata[i]->genus;
}

interior MateriaToken*
_currens (
    constans UmbratorStructio* p)
{
    redde p->lexemata[p->cursor];
}

/* lexema currens sumere; FINIS numquam transitur */
interior MateriaToken*
_sumere (
    UmbratorStructio* p)
{
    MateriaToken* t = p->lexemata[p->cursor];

    si (p->cursor < p->numerus - I)
    {
        p->cursor++;
    }
    redde t;
}


/* ==================================================
 * Nodi et loci
 * ================================================== */

interior MateriaNodus*
_nodus (
    UmbratorStructio* p,
       UmbratorGenus  genus)
{
    MateriaNodus* n = materia_nodus_creare(p->piscina, (s32)genus,
        UMBRATOR_REGISTRUM.genera[genus].loci_numerus);

    si (n == NIHIL)
    {
        p->memoria_defecit = VERUM;
    }
    redde n;
}

interior MateriaLocusSpecies
_species (
    s32 genus,
    i32 locus)
{
    redde (MateriaLocusSpecies)UMBRATOR_REGISTRUM.loci[
        UMBRATOR_REGISTRUM.genera[genus].loci_offset + locus].species;
}

interior vacuum
_ponere_token (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus,
        MateriaToken* t)
{
    si (   nodus == NIHIL || !materia_nodus_ponere(nodus, locus,
        materia_valor_token(t), _species(nodus->genus, locus)))
    {
        p->memoria_defecit = VERUM;
    }
}

interior vacuum
_ponere_nodum (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus,
        MateriaNodus* filius)
{
    si (   nodus == NIHIL || filius == NIHIL
        || !materia_nodus_ponere(nodus, locus,
            materia_valor_nodus(filius), MATERIA_LOCUS_NODUS))
    {
        p->memoria_defecit = VERUM;
    }
}

interior vacuum
_appendere_nodum (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus,
        MateriaNodus* filius)
{
    si (   nodus == NIHIL || filius == NIHIL
        || !materia_nodus_appendere(p->piscina, nodus, locus,
            materia_valor_nodus(filius), MATERIA_LOCUS_LISTA_NODUS))
    {
        p->memoria_defecit = VERUM;
    }
}

interior vacuum
_absentia (
    UmbratorStructio* p)
{
    p->relatio->absentiae++;
}

/* lexema generis dati in locum ponere si adest; aliter absentia */
interior b32
_exspectare (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus,
                 s32  genus_lex)
{
    si (_genus(p, ZEPHYRUM) != genus_lex)
    {
        _absentia(p);
        redde FALSUM;
    }
    _ponere_token(p, nodus, locus, _sumere(p));
    redde VERUM;
}

/* filius in locum, aut absentia si NIHIL */
interior vacuum
_nodum_aut_absentiam (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus,
        MateriaNodus* filius)
{
    si (filius == NIHIL)
    {
        _absentia(p);
        redde;
    }
    _ponere_nodum(p, nodus, locus, filius);
}

/* nodus unius lexematis (comma, titulus, numerus): currens sumitur */
interior MateriaNodus*
_lexema (
    UmbratorStructio* p,
       UmbratorGenus  genus)
{
    MateriaNodus* n = _nodus(p, genus);

    _ponere_token(p, n, (i32)UMBRATOR_LEXEMA_TOK, _sumere(p));
    redde n;
}

/* nidificatio: VERUM si descendere licet (profunditas aucta; vocans
 * _ascendere debet), FALSUM si limes tactus */
interior b32
_descendere (
    UmbratorStructio* p)
{
    si (p->profunditas >= (i32)UMBRATOR_ARBOR_LIMES)
    {
        p->relatio->limites++;
        redde FALSUM;
    }
    p->profunditas++;
    si (p->profunditas > p->relatio->profunditas_maxima)
    {
        p->relatio->profunditas_maxima = p->profunditas;
    }
    redde VERUM;
}

interior vacuum
_ascendere (
    UmbratorStructio* p)
{
    p->profunditas--;
}


/* ==================================================
 * Classes lexematum
 * ================================================== */

/* verbum quod declarationem summam incipit */
interior b32
_summum (
    s32 g)
{
    redde g == (s32)UMBRATOR_LEX_INCLUDERE
        || g == (s32)UMBRATOR_LEX_TRUNCUS
        || g == (s32)UMBRATOR_LEX_STRUCTURA
        || g == (s32)UMBRATOR_LEX_VERTEX
        || g == (s32)UMBRATOR_LEX_PIXELUM;
}

/* verbum sententiae */
interior b32
_verbum_sententiae (
    s32 g)
{
    redde g == (s32)UMBRATOR_LEX_SI
        || g == (s32)UMBRATOR_LEX_ALIOQUIN
        || g == (s32)UMBRATOR_LEX_PER
        || g == (s32)UMBRATOR_LEX_REDDE
        || g == (s32)UMBRATOR_LEX_EXCIDE;
}

/* lexema quod listam inter '( )' certe finit (claudens absens) */
interior b32
_finit_inclusa (
    s32 g)
{
    redde g == (s32)UMBRATOR_LEX_FINIS
        || g == (s32)UMBRATOR_LEX_SEMICOLON
        || g == (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM
        || g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM
        || _summum(g) || _verbum_sententiae(g);
}

/* lexema quod lector ipse pravum iudicavit */
interior b32
_pravum (
    s32 g)
{
    redde g == (s32)UMBRATOR_LEX_NUMERUS_PRAVUS
        || g == (s32)UMBRATOR_LEX_CHORDA
        || g == (s32)UMBRATOR_LEX_CHORDA_APERTA
        || g == (s32)UMBRATOR_LEX_COMMENTUM_APERTUM
        || g == (s32)UMBRATOR_LEX_IGNOTUM;
}


/* ==================================================
 * Malum: lexema primum SEMPER sumit (vocans FINIS non tradit)
 * ================================================== */

nomen enumeratio {
    MALUM_UNUM = 0,     /* lexema unum */
    MALUM_SUMMUM,       /* in documento */
    MALUM_CLAUSI,       /* inter sententias */
    MALUM_MEMBRORUM,    /* inter membra trunci aut structurae */
    MALUM_INCLUSORUM    /* inter '( )' */
} MalumModus;

interior vacuum
_malo_addere (
    UmbratorStructio* p,
        MateriaNodus* m)
{
    si (   m == NIHIL || !materia_nodus_appendere(p->piscina, m,
        (i32)UMBRATOR_MALUM_TOKENS, materia_valor_token(_sumere(p)),
        MATERIA_LOCUS_LISTA_TOKEN))
    {
        p->memoria_defecit = VERUM;
    }
}

interior MateriaNodus*
_malum (
    UmbratorStructio* p,
          MalumModus  modus)
{
    MateriaNodus* m = _nodus(p, UMBRATOR_GENUS_MALUM);
             s32  g = _genus(p, ZEPHYRUM);
             b32  finitum;

    p->relatio->mala++;
    /* ';' aut '}' primum: malum eo solo constat */
    finitum = modus == MALUM_UNUM || g == (s32)UMBRATOR_LEX_SEMICOLON
        || g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM;
    _malo_addere(p, m);
    dum (!finitum && !p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (g == (s32)UMBRATOR_LEX_FINIS || _summum(g))
        {
            frange;
        }
        commutatio (modus)
        {
            casus MALUM_SUMMUM:
                si (   g == (s32)UMBRATOR_LEX_IDENTIFICATOR
                    && materia_token_initium_lineae(_currens(p)))
                {
                    finitum = VERUM;
                }
                alioquin si (   g == (s32)UMBRATOR_LEX_SEMICOLON
                             || g
                                 == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM)
                {
                    _malo_addere(p, m);
                    finitum = VERUM;
                }
                frange;
            casus MALUM_CLAUSI:
                si (   g == (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM
                    || g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM
                    || _verbum_sententiae(g))
                {
                    finitum = VERUM;
                }
                alioquin si (g == (s32)UMBRATOR_LEX_SEMICOLON)
                {
                    _malo_addere(p, m);
                    finitum = VERUM;
                }
                frange;
            casus MALUM_MEMBRORUM:
                si (g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM)
                {
                    finitum = VERUM;
                }
                alioquin si (g == (s32)UMBRATOR_LEX_SEMICOLON)
                {
                    _malo_addere(p, m);
                    finitum = VERUM;
                }
                frange;
            casus MALUM_INCLUSORUM:
                si (   g == (s32)UMBRATOR_LEX_COMMA
                    || g == (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA
                    || _finit_inclusa(g))
                {
                    finitum = VERUM;
                }
                frange;
            ordinarius:
                finitum = VERUM;
                frange;
        }
        si (!finitum)
        {
            _malo_addere(p, m);
        }
    }
    redde m;
}


/* ==================================================
 * Expressiones
 * ================================================== */

/* ( elementum, elementum ): argumenta. Commata stricte inter
 * elementa. */
interior MateriaNodus*
_argumenta (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_ARGUMENTA);
    MateriaNodus* e;
             b32  post_elementum = FALSUM;
             s32  g;

    _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_APERTURA, _sumere(p));
    dum (!p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (g == (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA)
        {
            _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA,
                _sumere(p));
            redde n;
        }
        si (_finit_inclusa(g))
        {
            frange;
        }
        si (g == (s32)UMBRATOR_LEX_COMMA)
        {
            /* comma primum, duplex aut caudale malum est */
            si (   post_elementum
                && _genus(p, I) != (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA)
            {
                e = _lexema(p, UMBRATOR_GENUS_COMMA);
            }
            alioquin
            {
                e = _malum(p, MALUM_UNUM);
            }
            post_elementum = FALSUM;
        }
        alioquin si (post_elementum)
        {
            /* elementum sine commate */
            e = _malum(p, MALUM_INCLUSORUM);
        }
        alioquin
        {
            e = _expressio(p);
            si (e == NIHIL)
            {
                e = _malum(p, MALUM_INCLUSORUM);
            }
            post_elementum = VERUM;
        }
        _appendere_nodum(p, n, (i32)UMBRATOR_INCLUSA_LIBERI, e);
    }
    _absentia(p);
    redde n;
}

/* NIHIL = lexema currens expressionem non incipit (nihil sumptum) */
interior MateriaNodus*
_primaria (
    UmbratorStructio* p)
{
    MateriaNodus* n;
             s32  g = _genus(p, ZEPHYRUM);

    si (g == (s32)UMBRATOR_LEX_IDENTIFICATOR)
    {
        redde _lexema(p, UMBRATOR_GENUS_TITULUS);
    }
    si (   g == (s32)UMBRATOR_LEX_NUMERUS_INTEGER
        || g == (s32)UMBRATOR_LEX_NUMERUS_FLUITANS)
    {
        redde _lexema(p, UMBRATOR_GENUS_NUMERUS);
    }
    si (_pravum(g))
    {
        /* locum operandi tenet: structura circa id manet */
        redde _malum(p, MALUM_UNUM);
    }
    si (g == (s32)UMBRATOR_LEX_PARENTHESIS_APERTA)
    {
        n = _nodus(p, UMBRATOR_GENUS_GREX);
        _ponere_token(p, n, (i32)UMBRATOR_GREX_TOK_APERTURA,
            _sumere(p));
        _nodum_aut_absentiam(p, n, (i32)UMBRATOR_GREX_EXPRESSIO,
            _expressio(p));
        _exspectare(p, n, (i32)UMBRATOR_GREX_TOK_CLAUSURA,
            (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA);
        redde n;
    }
    redde NIHIL;
}

interior MateriaNodus*
_postfixa (
    UmbratorStructio* p)
{
    MateriaNodus* e = _primaria(p);
    MateriaNodus* n;
             i32  altitudo = ZEPHYRUM;
             s32  g;

    dum (e != NIHIL && !p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (   g != (s32)UMBRATOR_LEX_PARENTHESIS_APERTA
            && g != (s32)UMBRATOR_LEX_PUNCTUM
            && g != (s32)UMBRATOR_LEX_QUADRATUM_APERTUM
            && g != (s32)UMBRATOR_LEX_INCREMENTUM
            && g != (s32)UMBRATOR_LEX_DECREMENTUM)
        {
            frange;
        }
        /* catena arborem ALTIOREM facit: in limitem numeratur */
        si (!_descendere(p))
        {
            frange;
        }
        altitudo++;
        si (g == (s32)UMBRATOR_LEX_PARENTHESIS_APERTA)
        {
            n = _nodus(p, UMBRATOR_GENUS_VOCATIO);
            _ponere_nodum(p, n, (i32)UMBRATOR_VOCATIO_FUNCTIO, e);
            _ponere_nodum(p, n, (i32)UMBRATOR_VOCATIO_ARGUMENTA,
                _argumenta(p));
        }
        alioquin si (g == (s32)UMBRATOR_LEX_PUNCTUM)
        {
            n = _nodus(p, UMBRATOR_GENUS_ACCESSUS);
            _ponere_nodum(p, n, (i32)UMBRATOR_ACCESSUS_OPERANDUS, e);
            _ponere_token(p, n, (i32)UMBRATOR_ACCESSUS_TOK_PUNCTUM,
                _sumere(p));
            _exspectare(p, n, (i32)UMBRATOR_ACCESSUS_TOK_TITULUS,
                (s32)UMBRATOR_LEX_IDENTIFICATOR);
        }
        alioquin si (g == (s32)UMBRATOR_LEX_QUADRATUM_APERTUM)
        {
            n = _nodus(p, UMBRATOR_GENUS_INDICATIO);
            _ponere_nodum(p, n, (i32)UMBRATOR_INDICATIO_OPERANDUS, e);
            _ponere_token(p, n, (i32)UMBRATOR_INDICATIO_TOK_APERTURA,
                _sumere(p));
            _nodum_aut_absentiam(p, n, (i32)UMBRATOR_INDICATIO_INDEX,
                _expressio(p));
            _exspectare(p, n, (i32)UMBRATOR_INDICATIO_TOK_CLAUSURA,
                (s32)UMBRATOR_LEX_QUADRATUM_CLAUSUM);
        }
        alioquin
        {
            n = _nodus(p, UMBRATOR_GENUS_POSTFIXUM);
            _ponere_nodum(p, n, (i32)UMBRATOR_POSTFIXUM_OPERANDUS, e);
            _ponere_token(p, n, (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR,
                _sumere(p));
        }
        e = n;
    }
    p->profunditas -= altitudo;
    redde e;
}

interior MateriaNodus*
_unaria (
    UmbratorStructio* p)
{
    MateriaNodus* n;
             s32  g = _genus(p, ZEPHYRUM);

    si (g != (s32)UMBRATOR_LEX_MINUS && g != (s32)UMBRATOR_LEX_NEGATIO)
    {
        redde _postfixa(p);
    }
    n = _nodus(p, UMBRATOR_GENUS_UNARIUM);
    _ponere_token(p, n, (i32)UMBRATOR_UNARIUM_TOK_OPERATOR, _sumere(p));
    si (_descendere(p))
    {
        _nodum_aut_absentiam(p, n, (i32)UMBRATOR_UNARIUM_OPERANDUS,
            _unaria(p));
        _ascendere(p);
    }
    alioquin
    {
        _absentia(p);
    }
    redde n;
}

/* gradus praecedentiae binariae, a debili ad fortem */
#define GRADUS_BINARII IX

interior b32
_operator_gradus (
    s32 g,
    i32 gradus)
{
    commutatio (gradus)
    {
        casus 0:
            redde g == (s32)UMBRATOR_LEX_VEL_LOGICUM;
        casus 1:
            redde g == (s32)UMBRATOR_LEX_ET_LOGICUM;
        casus 2:
            redde g == (s32)UMBRATOR_LEX_VEL_BITORUM;
        casus 3:
            redde g == (s32)UMBRATOR_LEX_ET_BITORUM;
        casus 4:
            redde g == (s32)UMBRATOR_LEX_AEQUALIS
                || g == (s32)UMBRATOR_LEX_INAEQUALIS;
        casus 5:
            redde g == (s32)UMBRATOR_LEX_MINOR
                || g == (s32)UMBRATOR_LEX_MAIOR
                || g == (s32)UMBRATOR_LEX_MINOR_AEQUALIS
                || g == (s32)UMBRATOR_LEX_MAIOR_AEQUALIS;
        casus 6:
            redde g == (s32)UMBRATOR_LEX_MOTUS_SINISTER
                || g == (s32)UMBRATOR_LEX_MOTUS_DEXTER;
        casus 7:
            redde g == (s32)UMBRATOR_LEX_PLUS
                || g == (s32)UMBRATOR_LEX_MINUS;
        casus 8:
            redde g == (s32)UMBRATOR_LEX_STELLA
                || g == (s32)UMBRATOR_LEX_SOLIDUS;
        ordinarius:
            frange;
    }
    redde FALSUM;
}

/* a sinistra associat: circuitus, non recursio. Catena tamen arborem
 * ALTIOREM facit (ambulatores materiae per altitudinem recurrunt),
 * ergo quisque operator in limitem numeratur. */
interior MateriaNodus*
_binaria (
    UmbratorStructio* p,
                 i32  gradus)
{
    MateriaNodus* s;
    MateriaNodus* n;
             i32  altitudo = ZEPHYRUM;

    si (gradus >= (i32)GRADUS_BINARII)
    {
        redde _unaria(p);
    }
    s = _binaria(p, gradus + I);
    dum (   s != NIHIL && !p->memoria_defecit
         && _operator_gradus(_genus(p, ZEPHYRUM), gradus))
    {
        si (!_descendere(p))
        {
            frange;
        }
        altitudo++;
        n = _nodus(p, UMBRATOR_GENUS_BINARIUM);
        _ponere_nodum(p, n, (i32)UMBRATOR_BINARIUM_SINISTER, s);
        _ponere_token(p, n, (i32)UMBRATOR_BINARIUM_TOK_OPERATOR,
            _sumere(p));
        _nodum_aut_absentiam(p, n, (i32)UMBRATOR_BINARIUM_DEXTER,
            _binaria(p, gradus + I));
        s = n;
    }
    p->profunditas -= altitudo;
    redde s;
}

interior MateriaNodus*
_ternaria (
    UmbratorStructio* p)
{
    MateriaNodus* c = _binaria(p, ZEPHYRUM);
    MateriaNodus* n;

    si (   c                   == NIHIL
        || _genus(p, ZEPHYRUM) != (s32)UMBRATOR_LEX_INTERROGATIO)
    {
        redde c;
    }
    n = _nodus(p, UMBRATOR_GENUS_TERNARIUM);
    _ponere_nodum(p, n, (i32)UMBRATOR_TERNARIUM_CONDITIO, c);
    _ponere_token(p, n, (i32)UMBRATOR_TERNARIUM_TOK_INTERROGATIO,
        _sumere(p));
    _nodum_aut_absentiam(p, n, (i32)UMBRATOR_TERNARIUM_VERUM,
        _expressio(p));
    _exspectare(p, n, (i32)UMBRATOR_TERNARIUM_TOK_COLON,
        (s32)UMBRATOR_LEX_COLON);
    /* ramus falsus a dextra associat */
    si (_descendere(p))
    {
        _nodum_aut_absentiam(p, n, (i32)UMBRATOR_TERNARIUM_FALSUM,
            _ternaria(p));
        _ascendere(p);
    }
    alioquin
    {
        _absentia(p);
    }
    redde n;
}

interior b32
_operator_assignationis (
    s32 g)
{
    redde g == (s32)UMBRATOR_LEX_ASSIGNATIO
        || g == (s32)UMBRATOR_LEX_PLUS_ASSIGNATIO
        || g == (s32)UMBRATOR_LEX_MINUS_ASSIGNATIO
        || g == (s32)UMBRATOR_LEX_STELLA_ASSIGNATIO
        || g == (s32)UMBRATOR_LEX_SOLIDUS_ASSIGNATIO;
}

/* NIHIL = nihil sumptum (lexema currens expressionem non incipit aut
 * limes nidificationis tactus) */
interior MateriaNodus*
_expressio (
    UmbratorStructio* p)
{
    MateriaNodus* s;
    MateriaNodus* n;

    si (!_descendere(p))
    {
        redde NIHIL;
    }
    s = _ternaria(p);
    si (s != NIHIL && _operator_assignationis(_genus(p, ZEPHYRUM)))
    {
        n = _nodus(p, UMBRATOR_GENUS_ASSIGNATIO);
        _ponere_nodum(p, n, (i32)UMBRATOR_BINARIUM_SINISTER, s);
        _ponere_token(p, n, (i32)UMBRATOR_BINARIUM_TOK_OPERATOR,
            _sumere(p));
        /* a dextra associat */
        _nodum_aut_absentiam(p, n, (i32)UMBRATOR_BINARIUM_DEXTER,
            _expressio(p));
        s = n;
    }
    _ascendere(p);
    redde s;
}


/* ==================================================
 * Sententiae
 * ================================================== */

/* '{ }' in locum si adest; aliter absentia */
interior vacuum
_corpus (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus)
{
    si (_genus(p, ZEPHYRUM) == (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM)
    {
        _nodum_aut_absentiam(p, nodus, locus, _clausus(p));
        redde;
    }
    _absentia(p);
}

interior MateriaNodus*
_si (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_SI);
    MateriaNodus* a;

    _ponere_token(p, n, (i32)UMBRATOR_SI_TOK_SI, _sumere(p));
    _exspectare(p, n, (i32)UMBRATOR_SI_TOK_APERTURA,
        (s32)UMBRATOR_LEX_PARENTHESIS_APERTA);
    _nodum_aut_absentiam(p, n, (i32)UMBRATOR_SI_CONDITIO,
        _expressio(p));
    _exspectare(p, n, (i32)UMBRATOR_SI_TOK_CLAUSURA,
        (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA);
    _corpus(p, n, (i32)UMBRATOR_SI_CORPUS);
    si (_genus(p, ZEPHYRUM) != (s32)UMBRATOR_LEX_ALIOQUIN)
    {
        redde n;
    }
    a = _nodus(p, UMBRATOR_GENUS_ALIOQUIN);
    _ponere_token(p, a, (i32)UMBRATOR_ALIOQUIN_TOK_ALIOQUIN,
        _sumere(p));
    si (_genus(p, ZEPHYRUM) == (s32)UMBRATOR_LEX_SI)
    {
        /* catena 'alioquin si' recursio est */
        si (_descendere(p))
        {
            _ponere_nodum(p, a, (i32)UMBRATOR_ALIOQUIN_CORPUS, _si(p));
            _ascendere(p);
        }
        alioquin
        {
            _absentia(p);
        }
    }
    alioquin
    {
        _corpus(p, a, (i32)UMBRATOR_ALIOQUIN_CORPUS);
    }
    _ponere_nodum(p, n, (i32)UMBRATOR_SI_ALIOQUIN, a);
    redde n;
}

interior MateriaNodus*
_per (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_PER);

    _ponere_token(p, n, (i32)UMBRATOR_PER_TOK_PER, _sumere(p));
    _exspectare(p, n, (i32)UMBRATOR_PER_TOK_APERTURA,
        (s32)UMBRATOR_LEX_PARENTHESIS_APERTA);
    _nodum_aut_absentiam(p, n, (i32)UMBRATOR_PER_INITIUM,
        _expressio(p));
    _exspectare(p, n, (i32)UMBRATOR_PER_TOK_FINIS_PRIMUS,
        (s32)UMBRATOR_LEX_SEMICOLON);
    _nodum_aut_absentiam(p, n, (i32)UMBRATOR_PER_CONDITIO,
        _expressio(p));
    _exspectare(p, n, (i32)UMBRATOR_PER_TOK_FINIS_ALTER,
        (s32)UMBRATOR_LEX_SEMICOLON);
    _nodum_aut_absentiam(p, n, (i32)UMBRATOR_PER_GRADUS, _expressio(p));
    _exspectare(p, n, (i32)UMBRATOR_PER_TOK_CLAUSURA,
        (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA);
    _corpus(p, n, (i32)UMBRATOR_PER_CORPUS);
    redde n;
}

/* sententia una; SEMPER lexema sumit (vocans FINIS, '}' et verba
 * summa non tradit) */
interior MateriaNodus*
_sententia (
    UmbratorStructio* p)
{
    MateriaNodus* n;
    MateriaNodus* e;
             s32  g = _genus(p, ZEPHYRUM);

    commutatio (g)
    {
        casus UMBRATOR_LEX_BRACCHIUM_APERTUM:
            n = _clausus(p);
            redde n != NIHIL ? n : _malum(p, MALUM_UNUM);
        casus UMBRATOR_LEX_SI:
            redde _si(p);
        casus UMBRATOR_LEX_PER:
            redde _per(p);
        casus UMBRATOR_LEX_REDDE:
            n = _nodus(p, UMBRATOR_GENUS_REDDE);
            _ponere_token(p, n, (i32)UMBRATOR_REDDE_TOK_REDDE,
                _sumere(p));
            e = _expressio(p);
            si (e != NIHIL)
            {
                _ponere_nodum(p, n, (i32)UMBRATOR_REDDE_VALOR, e);
            }
            _exspectare(p, n, (i32)UMBRATOR_REDDE_TOK_FINIS,
                (s32)UMBRATOR_LEX_SEMICOLON);
            redde n;
        casus UMBRATOR_LEX_EXCIDE:
            n = _nodus(p, UMBRATOR_GENUS_EXCIDE);
            _ponere_token(p, n, (i32)UMBRATOR_EXCIDE_TOK_EXCIDE,
                _sumere(p));
            _exspectare(p, n, (i32)UMBRATOR_EXCIDE_TOK_FINIS,
                (s32)UMBRATOR_LEX_SEMICOLON);
            redde n;
        ordinarius:
            frange;
    }
    si (   g            == (s32)UMBRATOR_LEX_IDENTIFICATOR
        && _genus(p, I) == (s32)UMBRATOR_LEX_IDENTIFICATOR)
    {
        n = _nodus(p, UMBRATOR_GENUS_DECLARATIO);
        _ponere_token(p, n, (i32)UMBRATOR_DECLARATIO_TOK_TYPUS,
            _sumere(p));
        _ponere_token(p, n, (i32)UMBRATOR_DECLARATIO_TOK_TITULUS,
            _sumere(p));
        si (_genus(p, ZEPHYRUM) == (s32)UMBRATOR_LEX_ASSIGNATIO)
        {
            e = _nodus(p, UMBRATOR_GENUS_INITIUM);
            _ponere_token(p, e, (i32)UMBRATOR_INITIUM_TOK_SIGNUM,
                _sumere(p));
            _nodum_aut_absentiam(p, e, (i32)UMBRATOR_INITIUM_VALOR,
                _expressio(p));
            _ponere_nodum(p, n, (i32)UMBRATOR_DECLARATIO_INITIUM, e);
        }
        _exspectare(p, n, (i32)UMBRATOR_DECLARATIO_TOK_FINIS,
            (s32)UMBRATOR_LEX_SEMICOLON);
        redde n;
    }
    e = _expressio(p);
    si (e == NIHIL)
    {
        redde _malum(p, MALUM_CLAUSI);
    }
    n = _nodus(p, UMBRATOR_GENUS_SENTENTIA);
    _ponere_nodum(p, n, (i32)UMBRATOR_SENTENTIA_EXPRESSIO, e);
    _exspectare(p, n, (i32)UMBRATOR_SENTENTIA_TOK_FINIS,
        (s32)UMBRATOR_LEX_SEMICOLON);
    redde n;
}

/* { sententiae }; NIHIL = limes nidificationis (nihil sumptum) */
interior MateriaNodus*
_clausus (
    UmbratorStructio* p)
{
    MateriaNodus* n;
             s32  g;

    si (!_descendere(p))
    {
        redde NIHIL;
    }
    n = _nodus(p, UMBRATOR_GENUS_CLAUSUS);
    _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_APERTURA, _sumere(p));
    dum (!p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM)
        {
            _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA,
                _sumere(p));
            _ascendere(p);
            redde n;
        }
        si (g == (s32)UMBRATOR_LEX_FINIS || _summum(g))
        {
            frange;
        }
        _appendere_nodum(p, n, (i32)UMBRATOR_INCLUSA_LIBERI,
            _sententia(p));
    }
    _absentia(p);
    _ascendere(p);
    redde n;
}


/* ==================================================
 * Declarationes summae
 * ================================================== */

/* [: titulus] post membrum aut parametrum */
interior vacuum
_sensus (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus)
{
    MateriaNodus* s;

    si (_genus(p, ZEPHYRUM) != (s32)UMBRATOR_LEX_COLON)
    {
        redde;
    }
    s = _nodus(p, UMBRATOR_GENUS_SENSUS);
    _ponere_token(p, s, (i32)UMBRATOR_SENSUS_TOK_COLON, _sumere(p));
    _exspectare(p, s, (i32)UMBRATOR_SENSUS_TOK_TITULUS,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    _ponere_nodum(p, nodus, locus, s);
}

/* membra trunci aut structurae usque ad '}' */
/* '[' numerus ']' post nomen membri */
interior vacuum
_seriem (
    UmbratorStructio* p,
        MateriaNodus* nodus)
{
    MateriaNodus* s;

    si (_genus(p, ZEPHYRUM) != (s32)UMBRATOR_LEX_QUADRATUM_APERTUM)
    {
        redde;
    }
    s = _nodus(p, UMBRATOR_GENUS_SERIES);
    _ponere_token(p, s, (i32)UMBRATOR_SERIES_TOK_APERTURA, _sumere(p));
    _exspectare(p, s, (i32)UMBRATOR_SERIES_TOK_NUMERUS,
        (s32)UMBRATOR_LEX_NUMERUS_INTEGER);
    _exspectare(p, s, (i32)UMBRATOR_SERIES_TOK_CLAUSURA,
        (s32)UMBRATOR_LEX_QUADRATUM_CLAUSUM);
    _ponere_nodum(p, nodus, (i32)UMBRATOR_MEMBRUM_SERIES, s);
}

interior vacuum
_membra (
    UmbratorStructio* p,
        MateriaNodus* nodus,
                 i32  locus_membrorum,
                 i32  locus_clausurae)
{
    MateriaNodus* m;
             s32  g;

    dum (!p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (g == (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM)
        {
            _ponere_token(p, nodus, locus_clausurae, _sumere(p));
            redde;
        }
        si (g == (s32)UMBRATOR_LEX_FINIS || _summum(g))
        {
            frange;
        }
        si (g == (s32)UMBRATOR_LEX_IDENTIFICATOR)
        {
            m = _nodus(p, UMBRATOR_GENUS_MEMBRUM);
            _ponere_token(p, m, (i32)UMBRATOR_MEMBRUM_TOK_TYPUS,
                _sumere(p));
            _exspectare(p, m, (i32)UMBRATOR_MEMBRUM_TOK_TITULUS,
                (s32)UMBRATOR_LEX_IDENTIFICATOR);
            _seriem(p, m);
            _sensus(p, m, (i32)UMBRATOR_MEMBRUM_SENSUS);
            _exspectare(p, m, (i32)UMBRATOR_MEMBRUM_TOK_FINIS,
                (s32)UMBRATOR_LEX_SEMICOLON);
        }
        alioquin
        {
            m = _malum(p, MALUM_MEMBRORUM);
        }
        _appendere_nodum(p, nodus, locus_membrorum, m);
    }
    _absentia(p);
}

interior MateriaNodus*
_truncus (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_TRUNCUS);

    _ponere_token(p, n, (i32)UMBRATOR_TRUNCUS_TOK_TRUNCUS, _sumere(p));
    _exspectare(p, n, (i32)UMBRATOR_TRUNCUS_TOK_TITULUS,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    _exspectare(p, n, (i32)UMBRATOR_TRUNCUS_TOK_COLON,
        (s32)UMBRATOR_LEX_COLON);
    _exspectare(p, n, (i32)UMBRATOR_TRUNCUS_TOK_SEDES,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    si (!_exspectare(p, n, (i32)UMBRATOR_TRUNCUS_TOK_APERTURA,
        (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM))
    {
        _absentia(p);   /* '}' quoque */
        redde n;
    }
    _membra(p, n, (i32)UMBRATOR_TRUNCUS_MEMBRA,
        (i32)UMBRATOR_TRUNCUS_TOK_CLAUSURA);
    redde n;
}

interior MateriaNodus*
_structura (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_STRUCTURA);

    _ponere_token(p, n, (i32)UMBRATOR_STRUCTURA_TOK_STRUCTURA,
        _sumere(p));
    _exspectare(p, n, (i32)UMBRATOR_STRUCTURA_TOK_TITULUS,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    si (!_exspectare(p, n, (i32)UMBRATOR_STRUCTURA_TOK_APERTURA,
        (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM))
    {
        _absentia(p);   /* '}' quoque */
        redde n;
    }
    _membra(p, n, (i32)UMBRATOR_STRUCTURA_MEMBRA,
        (i32)UMBRATOR_STRUCTURA_TOK_CLAUSURA);
    redde n;
}

/* ( parametrum, parametrum ) */
interior MateriaNodus*
_parametra (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_PARAMETRA);
    MateriaNodus* e;
             b32  post_elementum = FALSUM;
             s32  g;

    _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_APERTURA, _sumere(p));
    dum (!p->memoria_defecit)
    {
        g = _genus(p, ZEPHYRUM);
        si (g == (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA)
        {
            _ponere_token(p, n, (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA,
                _sumere(p));
            redde n;
        }
        si (_finit_inclusa(g))
        {
            frange;
        }
        si (g == (s32)UMBRATOR_LEX_COMMA)
        {
            si (   post_elementum
                && _genus(p, I) != (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA)
            {
                e = _lexema(p, UMBRATOR_GENUS_COMMA);
            }
            alioquin
            {
                e = _malum(p, MALUM_UNUM);
            }
            post_elementum = FALSUM;
        }
        alioquin si (   post_elementum
                     || g != (s32)UMBRATOR_LEX_IDENTIFICATOR)
        {
            e               = _malum(p, MALUM_INCLUSORUM);
            post_elementum  = VERUM;
        }
        alioquin
        {
            e = _nodus(p, UMBRATOR_GENUS_PARAMETRUM);
            _ponere_token(p, e, (i32)UMBRATOR_PARAMETRUM_TOK_TYPUS,
                _sumere(p));
            _exspectare(p, e, (i32)UMBRATOR_PARAMETRUM_TOK_TITULUS,
                (s32)UMBRATOR_LEX_IDENTIFICATOR);
            _sensus(p, e, (i32)UMBRATOR_PARAMETRUM_SENSUS);
            post_elementum = VERUM;
        }
        _appendere_nodum(p, n, (i32)UMBRATOR_INCLUSA_LIBERI, e);
    }
    _absentia(p);
    redde n;
}

/* [vertex | pixelum] typus titulus (parametra) { corpus } */
interior MateriaNodus*
_functio (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_FUNCTIO);
             s32  g = _genus(p, ZEPHYRUM);

    si (g == (s32)UMBRATOR_LEX_VERTEX || g == (s32)UMBRATOR_LEX_PIXELUM)
    {
        _ponere_token(p, n, (i32)UMBRATOR_FUNCTIO_TOK_GRADUS,
            _sumere(p));
    }
    _exspectare(p, n, (i32)UMBRATOR_FUNCTIO_TOK_TYPUS,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    _exspectare(p, n, (i32)UMBRATOR_FUNCTIO_TOK_TITULUS,
        (s32)UMBRATOR_LEX_IDENTIFICATOR);
    si (_genus(p, ZEPHYRUM) == (s32)UMBRATOR_LEX_PARENTHESIS_APERTA)
    {
        _ponere_nodum(p, n, (i32)UMBRATOR_FUNCTIO_PARAMETRA,
            _parametra(p));
    }
    alioquin
    {
        _absentia(p);
    }
    _corpus(p, n, (i32)UMBRATOR_FUNCTIO_CORPUS);
    redde n;
}

/* typus titulus : index ; */
interior MateriaNodus*
_res (
    UmbratorStructio* p)
{
    MateriaNodus* n = _nodus(p, UMBRATOR_GENUS_RES);

    _ponere_token(p, n, (i32)UMBRATOR_RES_TOK_TYPUS, _sumere(p));
    _ponere_token(p, n, (i32)UMBRATOR_RES_TOK_TITULUS, _sumere(p));
    _exspectare(p, n, (i32)UMBRATOR_RES_TOK_COLON,
        (s32)UMBRATOR_LEX_COLON);
    _exspectare(p, n, (i32)UMBRATOR_RES_TOK_INDEX,
        (s32)UMBRATOR_LEX_NUMERUS_INTEGER);
    _exspectare(p, n, (i32)UMBRATOR_RES_TOK_FINIS,
        (s32)UMBRATOR_LEX_SEMICOLON);
    redde n;
}

/* declaratio summa una; SEMPER lexema sumit (vocans FINIS non
 * tradit) */
interior MateriaNodus*
_summa (
    UmbratorStructio* p)
{
    MateriaNodus* n;
             s32  g = _genus(p, ZEPHYRUM);
             s32  h = _genus(p, I);

    commutatio (g)
    {
        casus UMBRATOR_LEX_INCLUDERE:
            n = _nodus(p, UMBRATOR_GENUS_INCLUSIO);
            _ponere_token(p, n, (i32)UMBRATOR_INCLUSIO_TOK_INCLUDERE,
                _sumere(p));
            _exspectare(p, n, (i32)UMBRATOR_INCLUSIO_TOK_VIA,
                (s32)UMBRATOR_LEX_CHORDA);
            redde n;
        casus UMBRATOR_LEX_TRUNCUS:
            redde _truncus(p);
        casus UMBRATOR_LEX_STRUCTURA:
            redde _structura(p);
        casus UMBRATOR_LEX_VERTEX:
        casus UMBRATOR_LEX_PIXELUM:
            redde _functio(p);
        ordinarius:
            frange;
    }
    si (g == (s32)UMBRATOR_LEX_IDENTIFICATOR)
    {
        si (h == (s32)UMBRATOR_LEX_PARENTHESIS_APERTA)
        {
            redde _functio(p);   /* nomen deest */
        }
        si (h == (s32)UMBRATOR_LEX_IDENTIFICATOR)
        {
            g = _genus(p, II);
            redde g == (s32)UMBRATOR_LEX_PARENTHESIS_APERTA
                || g == (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM
                ? _functio(p) : _res(p);
        }
    }
    redde _malum(p, MALUM_SUMMUM);
}


/* ==================================================
 * Gradus I: lector totus et ligator
 * ================================================== */

/* trivia pendentia inter 'prior' et 'sequens' dividere (regula in
 * umbrator_arbor.h) */
interior b32
_ligare (
          Piscina* piscina,
              Xar* pendentia,
     MateriaToken* prior,
     MateriaToken* sequens)
{
              i32 numerus = xar_numerus(pendentia);
     MateriaToken** plana;
              i32   divisio = ZEPHYRUM;
              i32   j;
              b32   post_lineam = prior == NIHIL;

    si (numerus > ZEPHYRUM)
    {
        plana = (MateriaToken**)piscina_allocare_ordinatum(piscina,
            (memoriae_index)magnitudo(MateriaToken*)
                * (memoriae_index)numerus,
            (memoriae_index)magnitudo(MateriaToken*));
        si (plana == NIHIL)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            plana[j] = *(MateriaToken**)xar_obtinere(pendentia, j);
            si (plana[j]->genus == (s32)UMBRATOR_LEX_LINEA)
            {
                si (!post_lineam && prior != NIHIL)
                {
                    divisio = j + I;
                }
                post_lineam = VERUM;
            }
        }
        si (prior != NIHIL && !post_lineam)
        {
            divisio = numerus;
        }
        si (   divisio > ZEPHYRUM
            && !materia_token_trivia_post_ponere(prior, piscina, plana,
                divisio))
        {
            redde FALSUM;
        }
        si (   divisio < numerus
            && !materia_token_trivia_ante_ponere(sequens, piscina,
                plana + divisio, numerus - divisio))
        {
            redde FALSUM;
        }
        xar_vacare(pendentia);
    }
    materia_token_initium_lineae_ponere(sequens, post_lineam);
    redde VERUM;
}

interior b32
_legere (
      UmbratorStructio* p,
    constans character* fons,
                   s32  mensura)
{
    MateriaLexiconRatum  lexicon;
     MateriaLexIudicium  iudicium;
         UmbratorLector  lector;
                    Xar* substantiva;
                    Xar* pendentia;
           MateriaToken* t;
           MateriaToken* prior = NIHIL;
           MateriaToken** sedes;
                    i32  j;

    substantiva = xar_creare(p->piscina,
        (i32)magnitudo(MateriaToken*));
    pendentia = xar_creare(p->piscina,
        (i32)magnitudo(MateriaToken*));
    si (   substantiva == NIHIL || pendentia == NIHIL
        || !umbrator_lector_incipere(&lector, p->piscina, fons, mensura)
        || !materia_lexicon_ratum_facere(&lexicon, &UMBRATOR_LEXICON,
            &iudicium))
    {
        redde FALSUM;
    }
    per (;;)
    {
        t = umbrator_lector_proximum(&lector);
        si (t == NIHIL)
        {
            redde FALSUM;
        }
        si (materia_lexicon_trivium_est(&lexicon, t->genus))
        {
            sedes = (MateriaToken**)xar_addere(pendentia);
        }
        alioquin
        {
            si (!_ligare(p->piscina, pendentia, prior, t))
            {
                redde FALSUM;
            }
            prior = t;
            sedes = (MateriaToken**)xar_addere(substantiva);
        }
        si (sedes == NIHIL)
        {
            redde FALSUM;
        }
        *sedes = t;
        si (t->genus == (s32)UMBRATOR_LEX_FINIS)
        {
            frange;
        }
    }
    p->numerus   = xar_numerus(substantiva);
    p->lexemata  =
        (MateriaToken**)piscina_allocare_ordinatum(p->piscina,
        (memoriae_index)magnitudo(MateriaToken*)
            * (memoriae_index)p->numerus,
        (memoriae_index)magnitudo(MateriaToken*));
    si (p->lexemata == NIHIL)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < p->numerus; j++)
    {
        p->lexemata[j] = *(MateriaToken**)xar_obtinere(substantiva, j);
    }
    redde VERUM;
}


/* ==================================================
 * Publica
 * ================================================== */

MateriaNodus*
umbrator_arbor_parsare (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura,
       UmbratorParsura* relatio)
{
    UmbratorStructio p;
     UmbratorParsura vacua;
        MateriaNodus* documentum;

    si (relatio == NIHIL)
    {
        relatio = &vacua;
    }
    relatio->mala                = ZEPHYRUM;
    relatio->absentiae           = ZEPHYRUM;
    relatio->limites             = ZEPHYRUM;
    relatio->profunditas_maxima  = ZEPHYRUM;
    relatio->sana                = FALSUM;
    si (piscina == NIHIL)
    {
        redde NIHIL;
    }
    p.piscina          = piscina;
    p.lexemata         = NIHIL;
    p.numerus          = ZEPHYRUM;
    p.cursor           = ZEPHYRUM;
    p.profunditas      = ZEPHYRUM;
    p.relatio          = relatio;
    p.memoria_defecit  = FALSUM;
    si (!_legere(&p, fons, mensura))
    {
        redde NIHIL;
    }
    documentum = _nodus(&p, UMBRATOR_GENUS_DOCUMENTUM);
    dum (   !p.memoria_defecit
         && _genus(&p, ZEPHYRUM) != (s32)UMBRATOR_LEX_FINIS)
    {
        _appendere_nodum(&p, documentum,
            (i32)UMBRATOR_DOCUMENTUM_LIBERI, _summa(&p));
    }
    si (p.memoria_defecit)
    {
        redde NIHIL;
    }
    _ponere_token(&p, documentum, (i32)UMBRATOR_DOCUMENTUM_CAUDA,
        _currens(&p));
    si (p.memoria_defecit)
    {
        redde NIHIL;
    }
    relatio->sana = relatio->mala == ZEPHYRUM
        && relatio->absentiae == ZEPHYRUM;
    redde documentum;
}

Xar*
umbrator_arbor_diagnostica (
                  Piscina* piscina,
    constans MateriaNodus* radix)
{
    si (piscina == NIHIL || radix == NIHIL)
    {
        redde NIHIL;
    }
    redde materia_diagnostica_derivare(piscina, radix,
        &UMBRATOR_REGISTRUM, &UMBRATOR_DIAGNOSTICA, NIHIL, NIHIL);
}
