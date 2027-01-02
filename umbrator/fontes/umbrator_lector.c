/* umbrator_lector.c - Lector linguae umbratorum (vide
 * umbrator_lector.h)
 *
 * Functio positionis: nulla memoria praeter situm. Lexema =
 * segmentum fontis [cursor, ad); fons numquam copiatur. Columnae in
 * octetis.
 */

#include "umbrator_lector.h"
#include "utf8.h"
#include <string.h>


/* ==================================================
 * Octeti et situs
 * ================================================== */

interior s32
_octetus (
    constans UmbratorLector* l,
                        s32  i)
{
    si (i < ZEPHYRUM || i >= l->mensura)
    {
        redde (s32)-I;
    }
    redde (s32)(insignatus character)l->fons[i];
}

interior b32
_digitus (
    s32 c)
{
    redde c >= '0' && c <= '9';
}

interior b32
_littera (
    s32 c)
{
    redde (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

interior vacuum
_progredi (
    UmbratorLector* l,
               s32  ad)
{
    s32 i;

    per (i = l->situs.cursor; i < ad; i++)
    {
        si (l->fons[i] == '\n')
        {
            l->situs.linea++;
            l->situs.linea_initium = i + I;
        }
    }
    l->situs.cursor = ad;
}

/* chorda.datum i8* est sed fons constans: unio (exemplar toml). */
interior chorda
_segmentum (
    constans character* fons,
                   s32  ab,
                   s32  ad)
{
    chorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = fons + ab;
    c.datum    = u.m;
    c.mensura  = (i32)(ad - ab);
    redde c;
}

/* lexema [cursor, ad) generis dati */
interior MateriaToken*
_facere (
    UmbratorLector* l,
               s32  genus,
               s32  ad)
{
    MateriaToken* t;
             s32  ab = l->situs.cursor;

    t = materia_token_creare(l->piscina, &l->forma, genus,
        _segmentum(l->fons, ab, ad), ab, l->situs.linea,
        (i32)(ab - l->situs.linea_initium) + I, ZEPHYRUM);
    si (t == NIHIL)
    {
        redde NIHIL;
    }
    _progredi(l, ad);
    redde t;
}

/* sequentia UTF-8 una (aut octetus unus si invalida) ut IGNOTUM */
interior MateriaToken*
_ignotum (
    UmbratorLector* l)
{
    constans i8* p        = (constans i8*)(l->fons + l->situs.cursor);
    constans i8* initium  = p;
    constans i8* finis    = (constans i8*)(l->fons + l->mensura);
            s32  longitudo;

    (vacuum)utf8_decodere(&p, finis);
    longitudo = (s32)(p - initium);
    si (longitudo < (s32)I)
    {
        longitudo = (s32)I;
    }
    redde _facere(l, (s32)UMBRATOR_LEX_IGNOTUM,
        l->situs.cursor + longitudo);
}


/* ==================================================
 * Nomina et verba reservata
 * ================================================== */

nomen structura {
    constans character* verbum;
                   s32  genus;
} VerbumReservatum;

hic_manens constans VerbumReservatum VERBA_RESERVATA[] = {
    { "includere", (s32)UMBRATOR_LEX_INCLUDERE },
    { "truncus",   (s32)UMBRATOR_LEX_TRUNCUS },
    { "structura", (s32)UMBRATOR_LEX_STRUCTURA },
    { "vertex",    (s32)UMBRATOR_LEX_VERTEX },
    { "pixelum",   (s32)UMBRATOR_LEX_PIXELUM },
    { "si",        (s32)UMBRATOR_LEX_SI },
    { "alioquin",  (s32)UMBRATOR_LEX_ALIOQUIN },
    { "per",       (s32)UMBRATOR_LEX_PER },
    { "redde",     (s32)UMBRATOR_LEX_REDDE },
    { "excide",    (s32)UMBRATOR_LEX_EXCIDE }
};

interior MateriaToken*
_verbum_legere (
    UmbratorLector* l)
{
    s32 i = l->situs.cursor;
    s32 j = i;
    s32 n;
    i32 k;

    dum (_littera(_octetus(l, j)) || _digitus(_octetus(l, j)))
    {
        j++;
    }
    n = j - i;
    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(VERBA_RESERVATA)
             / magnitudo(VERBA_RESERVATA[0]));
         k++)
    {
        si (   (s32)strlen(VERBA_RESERVATA[k].verbum) == n
            && memcmp(l->fons + i, VERBA_RESERVATA[k].verbum, (size_t)n)
                == ZEPHYRUM)
        {
            redde _facere(l, VERBA_RESERVATA[k].genus, j);
        }
    }
    redde _facere(l, (s32)UMBRATOR_LEX_IDENTIFICATOR, j);
}


/* ==================================================
 * Numeri
 * ================================================== */

/* cursus digitorum ab i; reddit finem (i si nullus) */
interior s32
_digiti (
    constans UmbratorLector* l,
                        s32  i)
{
    dum (_digitus(_octetus(l, i)))
    {
        i++;
    }
    redde i;
}

/* [ab, ad) forma recta est: digiti, aut digiti '.' digiti, utrumque
 * cum exponente licito. *punctatus dicit an punctum aut exponens
 * adsit. */
interior b32
_numerus_rectus (
    constans UmbratorLector* l,
                        s32  ab,
                        s32  ad,
                        b32* punctatus)
{
    s32 i = _digiti(l, ab);
    s32 j;

    *punctatus = FALSUM;
    si (i == ab)
    {
        redde FALSUM;
    }
    si (i < ad && _octetus(l, i) == '.')
    {
        j = _digiti(l, i + I);
        si (j == i + I)
        {
            redde FALSUM;
        }
        i           = j;
        *punctatus  = VERUM;
    }
    si (i < ad && (_octetus(l, i) == 'e' || _octetus(l, i) == 'E'))
    {
        i++;
        si (i < ad && (_octetus(l, i) == '+' || _octetus(l, i) == '-'))
        {
            i++;
        }
        j = _digiti(l, i);
        si (j == i)
        {
            redde FALSUM;
        }
        i           = j;
        *punctatus  = VERUM;
    }
    redde i == ad;
}

interior MateriaToken*
_numerum_legere (
    UmbratorLector* l)
{
    s32 i = l->situs.cursor;
    s32 j = i;
    s32 c;
    b32 nudus = VERUM;   /* adhuc digiti et puncta sola */
    b32 punctatus;

    per (;;)
    {
        c = _octetus(l, j);
        si (_digitus(c) || c == '.')
        {
            j++;
        }
        alioquin si (_littera(c))
        {
            /* exponens: signum cursum continuat solum post 'e' quod
             * digitos et puncta sola sequitur */
            si (   nudus && (c == 'e' || c == 'E')
                && (_octetus(l, j + I) == '+'
                || _octetus(l, j + I) == '-')
                && _digitus(_octetus(l, j + II)))
            {
                j++;
            }
            nudus = FALSUM;
            j++;
        }
        alioquin
        {
            frange;
        }
    }
    si (!_numerus_rectus(l, i, j, &punctatus))
    {
        redde _facere(l, (s32)UMBRATOR_LEX_NUMERUS_PRAVUS, j);
    }
    redde _facere(l, punctatus ? (s32)UMBRATOR_LEX_NUMERUS_FLUITANS
        : (s32)UMBRATOR_LEX_NUMERUS_INTEGER, j);
}


/* ==================================================
 * Commenta et chordae
 * ================================================== */

interior MateriaToken*
_commentum_legere (
    UmbratorLector* l)
{
    s32 j = l->situs.cursor + II;

    dum (j < l->mensura)
    {
        si (_octetus(l, j) == '*' && _octetus(l, j + I) == '/')
        {
            redde _facere(l, (s32)UMBRATOR_LEX_COMMENTUM, j + II);
        }
        j++;
    }
    redde _facere(l, (s32)UMBRATOR_LEX_COMMENTUM_APERTUM, l->mensura);
}

interior MateriaToken*
_chordam_legere (
    UmbratorLector* l)
{
    s32 j = l->situs.cursor + I;
    s32 c;

    dum (j < l->mensura)
    {
        c = _octetus(l, j);
        si (c == '"')
        {
            redde _facere(l, (s32)UMBRATOR_LEX_CHORDA, j + I);
        }
        si (c == '\n' || (c == '\r' && _octetus(l, j + I) == '\n'))
        {
            frange;
        }
        j++;
    }
    redde _facere(l, (s32)UMBRATOR_LEX_CHORDA_APERTA, j);
}


/* ==================================================
 * Interpunctio et operatores: longissimus congruens
 * ================================================== */

nomen structura {
    constans character* orthographia;
                   s32  genus;
} SignumFixum;

/* ordo: longiora ante breviora eiusdem initii */
hic_manens constans SignumFixum SIGNA[] = {
    { "<<", (s32)UMBRATOR_LEX_MOTUS_SINISTER },
    { ">>", (s32)UMBRATOR_LEX_MOTUS_DEXTER },
    { "<=", (s32)UMBRATOR_LEX_MINOR_AEQUALIS },
    { ">=", (s32)UMBRATOR_LEX_MAIOR_AEQUALIS },
    { "==", (s32)UMBRATOR_LEX_AEQUALIS },
    { "!=", (s32)UMBRATOR_LEX_INAEQUALIS },
    { "&&", (s32)UMBRATOR_LEX_ET_LOGICUM },
    { "||", (s32)UMBRATOR_LEX_VEL_LOGICUM },
    { "+=", (s32)UMBRATOR_LEX_PLUS_ASSIGNATIO },
    { "-=", (s32)UMBRATOR_LEX_MINUS_ASSIGNATIO },
    { "*=", (s32)UMBRATOR_LEX_STELLA_ASSIGNATIO },
    { "/=", (s32)UMBRATOR_LEX_SOLIDUS_ASSIGNATIO },
    { "++", (s32)UMBRATOR_LEX_INCREMENTUM },
    { "--", (s32)UMBRATOR_LEX_DECREMENTUM },
    { "(",  (s32)UMBRATOR_LEX_PARENTHESIS_APERTA },
    { ")",  (s32)UMBRATOR_LEX_PARENTHESIS_CLAUSA },
    { "{",  (s32)UMBRATOR_LEX_BRACCHIUM_APERTUM },
    { "}",  (s32)UMBRATOR_LEX_BRACCHIUM_CLAUSUM },
    { "[",  (s32)UMBRATOR_LEX_QUADRATUM_APERTUM },
    { "]",  (s32)UMBRATOR_LEX_QUADRATUM_CLAUSUM },
    { ",",  (s32)UMBRATOR_LEX_COMMA },
    { ";",  (s32)UMBRATOR_LEX_SEMICOLON },
    { ":",  (s32)UMBRATOR_LEX_COLON },
    { ".",  (s32)UMBRATOR_LEX_PUNCTUM },
    { "?",  (s32)UMBRATOR_LEX_INTERROGATIO },
    { "=",  (s32)UMBRATOR_LEX_ASSIGNATIO },
    { "+",  (s32)UMBRATOR_LEX_PLUS },
    { "-",  (s32)UMBRATOR_LEX_MINUS },
    { "*",  (s32)UMBRATOR_LEX_STELLA },
    { "/",  (s32)UMBRATOR_LEX_SOLIDUS },
    { "!",  (s32)UMBRATOR_LEX_NEGATIO },
    { "<",  (s32)UMBRATOR_LEX_MINOR },
    { ">",  (s32)UMBRATOR_LEX_MAIOR },
    { "&",  (s32)UMBRATOR_LEX_ET_BITORUM },
    { "|",  (s32)UMBRATOR_LEX_VEL_BITORUM }
};

interior MateriaToken*
_signum_legere (
    UmbratorLector* l)
{
    s32 i = l->situs.cursor;
    s32 n;
    i32 k;

    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(SIGNA) / magnitudo(SIGNA[0])); k++)
    {
        n = (s32)strlen(SIGNA[k].orthographia);
        si (   i + n <= l->mensura
            && memcmp(l->fons + i, SIGNA[k].orthographia, (size_t)n)
                == ZEPHYRUM)
        {
            redde _facere(l, SIGNA[k].genus, i + n);
        }
    }
    redde _ignotum(l);
}


/* ==================================================
 * Publica
 * ================================================== */

b32
umbrator_lector_incipere (
         UmbratorLector* lector,
                Piscina* piscina,
     constans character* fons,
                    s32  mensura)
{
    si (fons == NIHIL && mensura == ZEPHYRUM)
    {
        fons = "";
    }
    si (   lector == NIHIL || piscina == NIHIL || fons == NIHIL
        || mensura < ZEPHYRUM)
    {
        redde FALSUM;
    }
    lector->piscina               = piscina;
    lector->fons                  = fons;
    lector->mensura               = mensura;
    lector->situs.cursor          = ZEPHYRUM;
    lector->situs.linea           = I;
    lector->situs.linea_initium   = ZEPHYRUM;
    lector->forma.mensura_caudae  = ZEPHYRUM;
    redde VERUM;
}

MateriaToken*
umbrator_lector_proximum (
    UmbratorLector* l)
{
    s32 i = l->situs.cursor;
    s32 c = _octetus(l, i);
    s32 j;

    si (i >= l->mensura)
    {
        redde _facere(l, (s32)UMBRATOR_LEX_FINIS, l->mensura);
    }
    si (c == ' ' || c == '\t')
    {
        j = i;
        dum (_octetus(l, j) == ' ' || _octetus(l, j) == '\t')
        {
            j++;
        }
        redde _facere(l, (s32)UMBRATOR_LEX_SPATIUM, j);
    }
    si (c == '\n' || (c == '\r' && _octetus(l, i + I) == '\n'))
    {
        redde _facere(l, (s32)UMBRATOR_LEX_LINEA,
            i + (c == '\r' ? II : I));
    }
    si (c == '/' && _octetus(l, i + I) == '*')
    {
        redde _commentum_legere(l);
    }
    si (_littera(c))
    {
        redde _verbum_legere(l);
    }
    si (_digitus(c))
    {
        redde _numerum_legere(l);
    }
    si (c == '"')
    {
        redde _chordam_legere(l);
    }
    redde _signum_legere(l);
}

UmbratorSitus
umbrator_lector_situs (
    constans UmbratorLector* lector)
{
    redde lector->situs;
}

vacuum
umbrator_lector_situm_reponere (
    UmbratorLector* lector,
     UmbratorSitus  situs)
{
    lector->situs = situs;
}
