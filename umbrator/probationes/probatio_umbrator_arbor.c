/* probatio_umbrator_arbor.c - Aedificator linguae umbratorum
 *
 * Omnis casus per TRES custodias it:
 *   1. emissio(parsatio(x)) == x, octetim;
 *   2. FORMA arboris contra exspectatam (scriptura brevis infra);
 *   3. numeri: mala et absentiae relationis contra exspectata, et
 *      diagnostica ex declaratione derivata == mala + absentiae.
 *
 * SCRIPTURA FORMAE: 'genus(locus locus ...)'; lexema textu suo; locus
 * vacuus '_'; lista '[a b]'; titulus, numerus et comma textu solo;
 * malum 'malum[lexemata]'.
 *
 * I.   sententiae sanae: praecedentia, associatio, formae
 * II.  sententiae pravae: recuperatio
 * III. declarationes summae, sanae et pravae
 * IV.  ligator: cui trivia haerent
 * V.   diagnostica: codex et sedes
 * VI.  octo umbratores veri: sani, emissio == fons
 * VII. limes nidificationis
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_arbor.h"
#include "umbrator_lexicon.h"
#include "umbrator_registrum.h"
#include "materia_diagnosticum.h"
#include "materia_scribere.h"
#include "materia_token.h"
#include "piscina.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define FORMA_MAXIMA 4096

/* forma scripta casus unius (in acervo vocantis, non plagulae) */
nomen structura {
    character textus[FORMA_MAXIMA];
          i32 mensura;
} Forma;

interior vacuum
_addere (
                 Forma* f,
    constans character* textus,
                   i32  mensura)
{
    si (f->mensura + mensura >= (i32)FORMA_MAXIMA)
    {
        redde;
    }
    memcpy(f->textus + f->mensura, textus, (size_t)mensura);
    f->mensura             += mensura;
    f->textus[f->mensura]  = '\0';
}

interior vacuum
_addere_litteras (
                 Forma* f,
    constans character* litterae)
{
    _addere(f, litterae, (i32)strlen(litterae));
}

interior vacuum
_addere_token (
                    Forma* f,
    constans MateriaToken* t)
{
    _addere(f, (constans character*)t->valor.datum,
        (i32)t->valor.mensura);
}

interior vacuum
_formare (
                    Forma* f,
    constans MateriaNodus* n);

interior vacuum
_formare_listam (
                     Forma* f,
    MateriaListaProspectus  lista)
{
    i32 j;

    per (j = ZEPHYRUM; j < lista.mensura; j++)
    {
        constans MateriaValor* v = (constans MateriaValor*)xar_obtinere(
            lista.xar, j);

        si (j > ZEPHYRUM)
        {
            _addere_litteras(f, " ");
        }
        si (v->genus == MATERIA_VALOR_TOKEN)
        {
            _addere_token(f, v->datum.token);
        }
        alioquin
        {
            _formare(f, v->datum.nodus);
        }
    }
}

interior vacuum
_formare (
                    Forma* f,
    constans MateriaNodus* n)
{
    i32 j;

    si (   n->genus == (s32)UMBRATOR_GENUS_TITULUS
        || n->genus == (s32)UMBRATOR_GENUS_NUMERUS
        || n->genus == (s32)UMBRATOR_GENUS_COMMA)
    {
        _addere_token(f, n->loci[ZEPHYRUM].datum.token);
        redde;
    }
    _addere_litteras(f, UMBRATOR_REGISTRUM.genera[n->genus].titulus);
    si (n->genus == (s32)UMBRATOR_GENUS_MALUM)
    {
        _addere_litteras(f, "[");
        _formare_listam(f, n->loci[ZEPHYRUM].datum.lista);
        _addere_litteras(f, "]");
        redde;
    }
    _addere_litteras(f, "(");
    per (j = ZEPHYRUM; j < n->numerus_locorum; j++)
    {
        constans MateriaValor* v = &n->loci[j];

        si (j > ZEPHYRUM)
        {
            _addere_litteras(f, " ");
        }
        commutatio (v->genus)
        {
            casus MATERIA_VALOR_NODUS:
                _formare(f, v->datum.nodus);
                frange;
            casus MATERIA_VALOR_TOKEN:
                _addere_token(f, v->datum.token);
                frange;
            casus MATERIA_VALOR_LISTA:
                _addere_litteras(f, "[");
                _formare_listam(f, v->datum.lista);
                _addere_litteras(f, "]");
                frange;
            ordinarius:
                /* lista numquam scripta etiam vacua est */
                _addere_litteras(f, UMBRATOR_REGISTRUM.loci[
                    UMBRATOR_REGISTRUM.genera[n->genus].loci_offset + j]
                        .species >= (s32)MATERIA_LOCUS_LISTA_NODUS
                    ? "[]" : "_");
                frange;
        }
    }
    _addere_litteras(f, ")");
}

nomen structura {
    constans character* fons;
    constans character* forma;
                   i32  mala;
                   i32  absentiae;
} Casus;

/* parsat, emissionem et numeros probat; radicem reddit */
interior MateriaNodus*
_parsare (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura,
       UmbratorParsura* relatio)
{
                 MateriaNodus* radix;
             MateriaScriptura  emissa;
    MateriaScripturaConsilium  consilium;
                          Xar* diagnostica;
                          b32  idem;

    radix = umbrator_arbor_parsare(piscina, fons, mensura, relatio);
    si (radix == NIHIL)
    {
        redde NIHIL;
    }
    materia_scriptura_consilium_nudum(&consilium, &UMBRATOR_REGISTRUM);
    emissa  = materia_scribere_nodum(piscina, radix, &consilium);
    idem    = emissa.successus && emissa.textus.mensura == (i32)mensura
        && (mensura == ZEPHYRUM || memcmp(emissa.textus.datum, fons,
            (size_t)mensura) == ZEPHYRUM);
    si (!idem)
    {
        imprimere("    emissio discrepat: '%.*s'\n", (integer)mensura,
            fons);
    }
    CREDO_VERUM(idem);
    diagnostica = umbrator_arbor_diagnostica(piscina, radix);
    CREDO_NON_NIHIL(diagnostica);
    si (diagnostica != NIHIL)
    {
        si (xar_numerus(diagnostica)
            != relatio->mala + relatio->absentiae)
        {
            imprimere("    diagnostica %u, mala %u, absentiae %u: "
                "'%.*s'\n", xar_numerus(diagnostica), relatio->mala,
                relatio->absentiae, (integer)mensura, fons);
        }
        CREDO_AEQUALIS_I32(xar_numerus(diagnostica),
            relatio->mala + relatio->absentiae);
    }
    CREDO_VERUM(relatio->sana == (relatio->mala == ZEPHYRUM
        && relatio->absentiae == ZEPHYRUM));
    redde radix;
}

/* fons in piscina SINE octeto terminante */
interior constans character*
_copia (
               Piscina* piscina,
    constans character* litterae,
                   s32* mensura)
{
    character* copia;

    *mensura  = (s32)strlen(litterae);
    copia     = (character*)piscina_allocare(piscina,
        (memoriae_index)(*mensura + I));
    memcpy(copia, litterae, (size_t)*mensura);
    copia[*mensura] = '#';
    redde copia;
}

/* in_functione: fons in 'vacuum f() { ... }' involvitur et sententiae
 * corporis solae formantur */
interior vacuum
_casus_probare (
           Piscina* piscina,
    constans Casus* casus_datus,
               b32  in_functione)
{
                   Forma  forma_casus;
                   Forma* f = &forma_casus;
               character  involutum[DXII];
      constans character* fons;
         UmbratorParsura  relatio;
            MateriaNodus* radix;
                     s32  mensura;

    si (in_functione)
    {
        sprintf(involutum, "vacuum f() { %s }", casus_datus->fons);
        fons = _copia(piscina, involutum, &mensura);
    }
    alioquin
    {
        fons = _copia(piscina, casus_datus->fons, &mensura);
    }
    radix = _parsare(piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    f->mensura    = ZEPHYRUM;
    f->textus[0]  = '\0';
    si (in_functione)
    {
        constans MateriaNodus* functio;
        constans MateriaNodus* corpus;

        functio = ((constans MateriaValor*)xar_obtinere(
            radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista.xar,
            ZEPHYRUM))->datum.nodus;
        CREDO_NECESSE(functio->genus == (s32)UMBRATOR_GENUS_FUNCTIO);
        CREDO_NECESSE(functio->loci[UMBRATOR_FUNCTIO_CORPUS].genus
            == MATERIA_VALOR_NODUS);
        corpus = functio->loci[UMBRATOR_FUNCTIO_CORPUS].datum.nodus;
        si (corpus->loci[UMBRATOR_INCLUSA_LIBERI].genus
            == MATERIA_VALOR_LISTA)
        {
            _formare_listam(f,
                corpus->loci[UMBRATOR_INCLUSA_LIBERI].datum.lista);
        }
        si (corpus->loci[UMBRATOR_INCLUSA_TOK_CLAUSURA].genus
            != MATERIA_VALOR_TOKEN)
        {
            _addere_litteras(f, " APERTUM");
        }
    }
    alioquin si (radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].genus
                 == MATERIA_VALOR_LISTA)
    {
        _formare_listam(f,
            radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista);
    }
    si (   strcmp(f->textus, casus_datus->forma) != ZEPHYRUM
        || relatio.mala != casus_datus->mala
        || relatio.absentiae != casus_datus->absentiae)
    {
        imprimere("    '%s'\n      forma       %s\n"
            "      exspectata  %s\n"
            "      mala %u (%u), absentiae %u (%u)\n",
            casus_datus->fons,
            f->textus, casus_datus->forma, relatio.mala,
            casus_datus->mala,
            relatio.absentiae, casus_datus->absentiae);
    }
    CREDO_VERUM(strcmp(f->textus, casus_datus->forma) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.mala, casus_datus->mala);
    CREDO_AEQUALIS_I32(relatio.absentiae, casus_datus->absentiae);
}

interior vacuum
_tabulam_probare (
    CredoContextus* c,
    constans Casus* tabula,
               i32  numerus,
               b32  in_functione)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _casus_probare(c->piscina, &tabula[k], in_functione);
    }
    imprimere("  casus %u\n", numerus);
}

#define NUMERUS(tabula) (i32)(magnitudo(tabula) / magnitudo(tabula[0]))


/* ==================================================
 * I. sententiae sanae
 * ================================================== */

hic_manens constans Casus SANAE[] = {
    /* praecedentia: fortior intus */
    { "a + b * c;", "sententia(binarium(a + binarium(b * c)) ;)", 0,
        0 },
    { "a * b + c;", "sententia(binarium(binarium(a * b) + c) ;)", 0,
        0 },
    { "a || b && c;", "sententia(binarium(a || binarium(b && c)) ;)",
        0, 0 },
    { "a && b | c;", "sententia(binarium(a && binarium(b | c)) ;)",
        0, 0 },
    { "a | b & c;", "sententia(binarium(a | binarium(b & c)) ;)", 0,
        0 },
    { "a & b == c;", "sententia(binarium(a & binarium(b == c)) ;)",
        0, 0 },
    { "a == b < c;", "sententia(binarium(a == binarium(b < c)) ;)",
        0, 0 },
    { "a >= b != c;", "sententia(binarium(binarium(a >= b) != c) ;)",
        0, 0 },
    { "a < b << c;", "sententia(binarium(a < binarium(b << c)) ;)",
        0, 0 },
    { "a >> b + c;", "sententia(binarium(a >> binarium(b + c)) ;)",
        0, 0 },
    { "a - b / c;", "sententia(binarium(a - binarium(b / c)) ;)", 0,
        0 },
    { "a <= b > c;", "sententia(binarium(binarium(a <= b) > c) ;)",
        0, 0 },
    /* associatio */
    { "a - b - c;", "sententia(binarium(binarium(a - b) - c) ;)", 0,
        0 },
    { "a / b * c;", "sententia(binarium(binarium(a / b) * c) ;)", 0,
        0 },
    { "a = b = c;", "sententia(assignatio(a = assignatio(b = c)) ;)",
        0, 0 },
    { "a ? b : c ? d : e;",
        "sententia(ternarium(a ? b : ternarium(c ? d : e)) ;)", 0, 0 },
    { "a = b ? c : d;",
        "sententia(assignatio(a = ternarium(b ? c : d)) ;)", 0, 0 },
    { "a ? b = c : d;",
        "sententia(ternarium(a ? assignatio(b = c) : d) ;)", 0, 0 },
    { "a || b ? c : d;",
        "sententia(ternarium(binarium(a || b) ? c : d) ;)", 0, 0 },
    /* unaria et postfixa */
    { "-a * b;", "sententia(binarium(unarium(- a) * b) ;)", 0, 0 },
    { "a - -b;", "sententia(binarium(a - unarium(- b)) ;)", 0, 0 },
    { "!-a;", "sententia(unarium(! unarium(- a)) ;)", 0, 0 },
    { "-a.x;", "sententia(unarium(- accessus(a . x)) ;)", 0, 0 },
    { "a.b.c;", "sententia(accessus(accessus(a . b) . c) ;)", 0, 0 },
    { "a.b[i + 1].x;", "sententia(accessus(indicatio(accessus(a . b) "
        "[ binarium(i + 1) ]) . x) ;)", 0, 0 },
    { "a[b[0]];", "sententia(indicatio(a [ indicatio(b [ 0 ]) ]) ;)",
        0, 0 },
    { "i++;", "sententia(postfixum(i ++) ;)", 0, 0 },
    { "i--;", "sententia(postfixum(i --) ;)", 0, 0 },
    { "f();", "sententia(vocatio(f argumenta(( [] ))) ;)", 0, 0 },
    { "f(a, b).xy;",
        "sententia(accessus(vocatio(f argumenta(( [a , b] ))) . xy) ;)",
        0, 0 },
    { "f(g(a));", "sententia(vocatio(f argumenta(( [vocatio(g "
        "argumenta(( [a] )))] ))) ;)", 0, 0 },
    { "(a + b) * c;",
        "sententia(binarium(grex(( binarium(a + b) )) * c) ;)", 0, 0 },
    { "x += 1.5;", "sententia(assignatio(x += 1.5) ;)", 0, 0 },
    { "x -= 1;", "sententia(assignatio(x -= 1) ;)", 0, 0 },
    { "x *= y;", "sententia(assignatio(x *= y) ;)", 0, 0 },
    { "x /= y;", "sententia(assignatio(x /= y) ;)", 0, 0 },
    /* sententiae */
    { "f4 c = v;", "declaratio(f4 c initium(= v) ;)", 0, 0 },
    { "f32 s;", "declaratio(f32 s _ ;)", 0, 0 },
    { "redde;", "redde(redde _ ;)", 0, 0 },
    { "redde a + b;", "redde(redde binarium(a + b) ;)", 0, 0 },
    { "excide;", "excide(excide ;)", 0, 0 },
    { "{ a; }", "clausus({ [sententia(a ;)] })", 0, 0 },
    { "si (a) { b; }",
        "si(si ( a ) clausus({ [sententia(b ;)] }) _)", 0, 0 },
    { "si (a) { } alioquin { }", "si(si ( a ) clausus({ [] }) "
        "alioquin(alioquin clausus({ [] })))", 0, 0 },
    { "si (a) { } alioquin si (b) { }", "si(si ( a ) clausus({ [] }) "
        "alioquin(alioquin si(si ( b ) clausus({ [] }) _)))", 0, 0 },
    { "per (i = 0; i < 4; i++) { }", "per(per ( assignatio(i = 0) ; "
        "binarium(i < 4) ; postfixum(i ++) ) clausus({ [] }))", 0, 0 },
    { "", "", 0, 0 }
};

interior vacuum
_sanas_probare (
    CredoContextus* c)
{
    _tabulam_probare(c, SANAE, NUMERUS(SANAE), VERUM);
}


/* ==================================================
 * II. sententiae pravae
 * ================================================== */

hic_manens constans Casus PRAVAE[] = {
    /* operandus absens: nodus manet, locus vacat */
    { "a + ;", "sententia(binarium(a + _) ;)", 0, 1 },
    { "a + + b;",
        "sententia(binarium(binarium(a + _) + b) ;)", 0, 1 },
    { "-;", "sententia(unarium(- _) ;)", 0, 1 },
    { "x = ;", "sententia(assignatio(x = _) ;)", 0, 1 },
    { "f4 c = ;", "declaratio(f4 c initium(= _) ;)", 0, 1 },
    { "a[;", "sententia(indicatio(a [ _ _) ;)", 0, 2 },
    { "a[1;", "sententia(indicatio(a [ 1 _) ;)", 0, 1 },
    { "a.;", "sententia(accessus(a . _) ;)", 0, 1 },
    { "a ? b;", "sententia(ternarium(a ? b _ _) ;)", 0, 2 },
    { "a ? : c;", "sententia(ternarium(a ? _ : c) ;)", 0, 1 },
    { "();", "sententia(grex(( _ )) ;)", 0, 1 },
    /* claudens aut finis absens */
    { "(a;", "sententia(grex(( a _) ;)", 0, 1 },
    { "f(a;", "sententia(vocatio(f argumenta(( [a] _)) ;)", 0, 1 },
    { "redde a", "redde(redde a _)", 0, 1 },
    { "a", "sententia(a _)", 0, 1 },
    { "excide", "excide(excide _)", 0, 1 },
    { "f32 s", "declaratio(f32 s _ _)", 0, 1 },
    { "a b c;", "declaratio(a b _ _) sententia(c ;)", 0, 1 },
    /* commata */
    { "f(a b);", "sententia(vocatio(f argumenta(( [a malum[b]] ))) ;)",
        1, 0 },
    { "f(a,);", "sententia(vocatio(f argumenta(( [a malum[,]] ))) ;)",
        1, 0 },
    { "f(,a);", "sententia(vocatio(f argumenta(( [malum[,] a] ))) ;)",
        1, 0 },
    { "f(a,,b);",
        "sententia(vocatio(f argumenta(( [a , malum[,] b] ))) ;)", 1,
            0 },
    { "f(a b c, d);", "sententia(vocatio(f argumenta(( [a malum[b c] , "
        "d] ))) ;)", 1, 0 },
    /* lexemata quae lector pravum iudicavit locum operandi tenent */
    { "1.0f + a;", "sententia(binarium(malum[1.0f] + a) ;)", 1, 0 },
    { "\"x\";", "sententia(malum[\"x\"] ;)", 1, 0 },
    { "a % b;",
        "sententia(a _) sententia(malum[%] _) sententia(b ;)", 1, 2 },
    /* quod sententiam non incipit: usque ad ';' */
    { ") a;", "malum[) a ;]", 1, 0 },
    { ", ; a;", "malum[, ;] sententia(a ;)", 1, 0 },
    { "; a;", "malum[;] sententia(a ;)", 1, 0 },
    { ") a { }", "malum[) a] clausus({ [] })", 1, 0 },
    { ") a si (b) { }",
        "malum[) a] si(si ( b ) clausus({ [] }) _)", 1, 0 },
    { ") a excide;", "malum[) a] excide(excide ;)", 1, 0 },
    { ") a redde b;", "malum[) a] redde(redde b ;)", 1, 0 },
    { ") a per", "malum[) a] per(per _ _ _ _ _ _ _ _)", 1, 8 },
    { "f(a excide;", "sententia(vocatio(f argumenta(( [a] _)) _) "
        "excide(excide ;)", 0, 2 },
    { "alioquin { }", "malum[alioquin] clausus({ [] })", 1, 0 },
    /* formae sententiarum */
    { "si a { }", "si(si _ a _ clausus({ [] }) _)", 0, 2 },
    { "si (a) b;", "si(si ( a ) _ _) sententia(b ;)", 0, 1 },
    { "si () { }", "si(si ( _ ) clausus({ [] }) _)", 0, 1 },
    { "si (a) { } alioquin b;", "si(si ( a ) clausus({ [] }) "
        "alioquin(alioquin _)) sententia(b ;)", 0, 1 },
    { "per (i = 0; i < 4) { }", "per(per ( assignatio(i = 0) ; "
        "binarium(i < 4) _ _ ) clausus({ [] }))", 0, 2 },
    { "per { }", "per(per _ _ _ _ _ _ _ clausus({ [] }))", 0, 7 },
    /* clausus non clausus: claudens involucri eum claudit, et corpus
     * functionis apertum manet */
    { "{ a;", "clausus({ [sententia(a ;)] }) APERTUM", 0, 1 }
};

interior vacuum
_pravas_probare (
    CredoContextus* c)
{
    _tabulam_probare(c, PRAVAE, NUMERUS(PRAVAE), VERUM);
}


/* ==================================================
 * III. declarationes summae
 * ================================================== */

hic_manens constans Casus SUMMAE[] = {
    { "", "", 0, 0 },
    { "includere \"communis.umbrator\"",
        "inclusio(includere \"communis.umbrator\")", 0, 0 },
    { "truncus Q : quadrum { m4 visus; f4 lux; }",
        "truncus(truncus Q : "
        "quadrum { [membrum(m4 visus _ _ ;) membrum(f4 lux _ _ ;)] })",
        0, 0 },
    { "structura V { f4 locus : positio; }", "structura(structura V { "
        "[membrum(f4 locus _ sensus(: positio) ;)] })", 0, 0 },
    { "truncus Q : quadrum { f4 a[4]; }", "truncus(truncus Q : "
        "quadrum { [membrum(f4 a series([ 4 ]) _ ;)] })", 0, 0 },
    { "textura2 color : 0;", "res(textura2 color : 0 ;)", 0, 0 },
    { "vertex V princeps(i32 i : index_verticis) { }",
        "functio(vertex V princeps parametra(( [parametrum(i32 i "
        "sensus(: index_verticis))] )) clausus({ [] }))", 0, 0 },
    { "pixelum f4 p() { }",
        "functio(pixelum f4 p parametra(( [] )) clausus({ [] }))", 0,
            0 },
    { "f32 f(f32 a, f32 b) { redde a; }", "functio(_ f32 f parametra(( "
        "[parametrum(f32 a _) , parametrum(f32 b _)] )) "
        "clausus({ [redde(redde a ;)] }))", 0, 0 },
    { "f32 x : 0; f32 y : 1;",
        "res(f32 x : 0 ;) res(f32 y : 1 ;)", 0, 0 },
    /* pravae */
    { "includere", "inclusio(includere _)", 0, 1 },
    { "includere x", "inclusio(includere _) malum[x]", 1, 1 },
    { "truncus Q { f4 a; }",
        "truncus(truncus Q _ _ { [membrum(f4 a _ _ ;)] })", 0, 2 },
    { "truncus Q : quadrum { f4 a[; f4 b[2; }", "truncus(truncus Q : "
        "quadrum { [membrum(f4 a series([ _ _) _ ;) "
        "membrum(f4 b series([ 2 _) _ ;)] })", 0, 3 },
    { "truncus Q : quadrum", "truncus(truncus Q : quadrum _ [] _)",
        0, 2 },
    { "truncus", "truncus(truncus _ _ _ _ [] _)", 0, 5 },
    { "structura V", "structura(structura V _ [] _)", 0, 2 },
    { "structura V { f4 a f4 b; }", "structura(structura V { "
        "[membrum(f4 a _ _ _) membrum(f4 b _ _ ;)] })", 0, 1 },
    { "structura V { f4; }",
        "structura(structura V { [membrum(f4 _ _ _ ;)] })", 0, 1 },
    { "structura V { f4 a : ; }",
        "structura(structura V { [membrum(f4 a _ sensus(: _) ;)] })",
        0, 1 },
    { "structura V { 3 x; f4 a; }", "structura(structura V { "
        "[malum[3 x ;] membrum(f4 a _ _ ;)] })", 1, 0 },
    { "structura V { ; }", "structura(structura V { [malum[;]] })",
        1, 0 },
    /* verbum summum claudit quod apertum mansit */
    { "structura V { f4 a;\nvertex f4 g() { }",
        "structura(structura V { [membrum(f4 a _ _ ;)] _) functio(vertex "
        "f4 g parametra(( [] )) clausus({ [] }))", 0, 1 },
    { "f32 f() { a;\npixelum f4 g() { }", "functio(_ f32 f parametra(( "
        "[] )) clausus({ [sententia(a ;)] _)) functio(pixelum f4 g "
        "parametra(( [] )) clausus({ [] }))", 0, 1 },
    { "f32 f(f32 a\nstructura V { }", "functio(_ f32 f parametra(( "
        "[parametrum(f32 a _)] _) _) structura(structura V { [] })",
        0, 2 },
    { "f32 f() { g(a\ntruncus Q : quadrum { }",
        "functio(_ f32 f parametra(( [] )) clausus({ "
        "[sententia(vocatio(g argumenta(( [a] _)) _)] _)) "
        "truncus(truncus Q : quadrum { [] })", 0, 3 },
    /* parametra */
    { "f32 f(f32 a f32 b) { }", "functio(_ f32 f parametra(( "
        "[parametrum(f32 a _) malum[f32 b]] )) clausus({ [] }))", 1,
            0 },
    { "f32 f(3) { }",
        "functio(_ f32 f parametra(( [malum[3]] )) clausus({ [] }))",
        1, 0 },
    { "f32 f(f32) { }", "functio(_ f32 f parametra(( "
        "[parametrum(f32 _ _)] )) clausus({ [] }))", 0, 1 },
    { "f32 f(f32 a,) { }", "functio(_ f32 f parametra(( "
        "[parametrum(f32 a _) malum[,]] )) clausus({ [] }))", 1, 0 },
    /* formae ruptae */
    { "f32 f", "res(f32 f _ _ _)", 0, 3 },
    { "f()", "functio(_ f _ parametra(( [] )) _)", 0, 2 },
    { "f32 f { }", "functio(_ f32 f _ clausus({ [] }))", 0, 1 },
    { "f32 f();", "functio(_ f32 f parametra(( [] )) _) malum[;]",
        1, 1 },
    { "vertex", "functio(vertex _ _ _ _)", 0, 4 },
    { "x", "malum[x]", 1, 0 },
    { "textura2 color : x;", "res(textura2 color : _ _) malum[x ;]",
        1, 2 },
    { "; f32 x : 0;", "malum[;] res(f32 x : 0 ;)", 1, 0 },
    { "} f32 x : 0;", "malum[}] res(f32 x : 0 ;)", 1, 0 },
    /* malum summum ad identificatorem in initio lineae sistit */
    { "+ quid hoc\nf32 x : 0;", "malum[+ quid hoc] res(f32 x : 0 ;)",
        1, 0 },
    { "+ a ; b", "malum[+ a ;] malum[b]", 2, 0 },
    /* commentum non clausum substantivum est */
    { "f32 x : 0; /* a", "res(f32 x : 0 ;) malum[/* a]", 1, 0 }
};

interior vacuum
_summas_probare (
    CredoContextus* c)
{
    UmbratorParsura relatio;
       MateriaNodus* radix;

    _tabulam_probare(c, SUMMAE, NUMERUS(SUMMAE), FALSUM);

    CREDO_GRADUS("fons NIHIL cum mensura nulla");
    radix = umbrator_arbor_parsare(c->piscina, NIHIL, ZEPHYRUM,
        &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    CREDO_AEQUALIS_S32(radix->genus, (s32)UMBRATOR_GENUS_DOCUMENTUM);
    CREDO_VERUM(radix->loci[UMBRATOR_DOCUMENTUM_CAUDA].genus
        == MATERIA_VALOR_TOKEN);

    CREDO_GRADUS("relatio NIHIL licet; piscina NIHIL recusatur");
    CREDO_NON_NIHIL(umbrator_arbor_parsare(c->piscina, "f32 x : 0;", X,
        NIHIL));
    CREDO_NIHIL(umbrator_arbor_parsare(NIHIL, "f32 x : 0;", X,
        &relatio));
    CREDO_NIHIL(umbrator_arbor_diagnostica(c->piscina, NIHIL));
}


/* ==================================================
 * IV. ligator
 * ================================================== */

interior constans MateriaToken*
_token_summae (
    constans MateriaNodus* radix,
                      i32  index,
                      i32  locus)
{
    constans MateriaNodus* n = ((constans MateriaValor*)xar_obtinere(
        radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista.xar, index))
            ->datum.nodus;

    redde n->loci[locus].datum.token;
}

interior vacuum
_ligatorem_probare (
    CredoContextus* c)
{
       constans character* fons;
          UmbratorParsura  relatio;
             MateriaNodus* radix;
    constans MateriaToken* t;
                      s32  mensura;

    fons = _copia(c->piscina,
        "/* caput */\n"
        "f32 a : 0; /* de a */\n"
        "\n"
        "/* de b */\n"
        "f32 b : 1;\n"
        "  /* cauda */ ", &mensura);
    radix = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);

    CREDO_GRADUS("in initio fontis omnia ANTE primi");
    t = _token_summae(radix, ZEPHYRUM, (i32)UMBRATOR_RES_TOK_TYPUS);
    CREDO_AEQUALIS_I32(t->numerus_ante, II);    /* commentum, linea */
    CREDO_AEQUALIS_I32(t->numerus_post, I);     /* spatium */
    CREDO_VERUM(materia_token_initium_lineae(t));

    CREDO_GRADUS("usque ad lineam primam POST prioris");
    t = _token_summae(radix, ZEPHYRUM, (i32)UMBRATOR_RES_TOK_FINIS);
    CREDO_AEQUALIS_I32(t->numerus_ante, ZEPHYRUM);
    CREDO_AEQUALIS_I32(t->numerus_post, III);   /* sp, comm., linea */
    CREDO_AEQUALIS_S32(t->spatia_post[I]->genus,
        (s32)UMBRATOR_LEX_COMMENTUM);
    CREDO_FALSUM(materia_token_initium_lineae(t));

    CREDO_GRADUS("reliqua ANTE sequentis");
    t = _token_summae(radix, I, (i32)UMBRATOR_RES_TOK_TYPUS);
    CREDO_AEQUALIS_I32(t->numerus_ante, III);   /* linea, comm., li */
    CREDO_AEQUALIS_S32(t->spatia_ante[I]->genus,
        (s32)UMBRATOR_LEX_COMMENTUM);
    CREDO_VERUM(materia_token_initium_lineae(t));
    t = _token_summae(radix, I, (i32)UMBRATOR_RES_TOK_TITULUS);
    CREDO_FALSUM(materia_token_initium_lineae(t));

    CREDO_GRADUS("cauda: post lineam ANTE finis");
    t = _token_summae(radix, I, (i32)UMBRATOR_RES_TOK_FINIS);
    CREDO_AEQUALIS_I32(t->numerus_post, I);     /* linea */
    t = radix->loci[UMBRATOR_DOCUMENTUM_CAUDA].datum.token;
    CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_FINIS);
    CREDO_AEQUALIS_I32(t->numerus_ante, III);   /* sp, commentum, sp */

    CREDO_GRADUS("sine linea omnia POST prioris");
    fons   = _copia(c->piscina, "f32 a : 0; /* x */ ", &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    /* lexema primum fontis in initio lineae est, sine linea ante */
    t = _token_summae(radix, ZEPHYRUM, (i32)UMBRATOR_RES_TOK_TYPUS);
    CREDO_VERUM(materia_token_initium_lineae(t));
    t = _token_summae(radix, ZEPHYRUM, (i32)UMBRATOR_RES_TOK_FINIS);
    CREDO_AEQUALIS_I32(t->numerus_post, III);
    t = radix->loci[UMBRATOR_DOCUMENTUM_CAUDA].datum.token;
    CREDO_AEQUALIS_I32(t->numerus_ante, ZEPHYRUM);

    CREDO_GRADUS("fons triviorum solorum: omnia ANTE finis");
    fons   = _copia(c->piscina, " \n/* x */\n", &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    t = radix->loci[UMBRATOR_DOCUMENTUM_CAUDA].datum.token;
    CREDO_AEQUALIS_I32(t->numerus_ante, IV);
}


/* ==================================================
 * V. diagnostica
 * ================================================== */

interior vacuum
_diagnostica_probare (
    CredoContextus* c)
{
            constans character* fons;
               UmbratorParsura  relatio;
                  MateriaNodus* radix;
                           Xar* diagnostica;
    constans MateriaDiagnosticum* d;
                           s32  mensura;

    CREDO_GRADUS("fons sanus: nulla");
    fons   = _copia(c->piscina, "f32 x : 0;", &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    diagnostica = umbrator_arbor_diagnostica(c->piscina, radix);
    CREDO_NECESSE_NON_NIHIL(diagnostica);
    CREDO_AEQUALIS_I32(xar_numerus(diagnostica), ZEPHYRUM);

    CREDO_GRADUS("absentia: codex generis et loci, sedes ubi deest");
    fons = _copia(c->piscina,
        "f32 f()\n"
        "{\n"
        "    redde a +;\n"
        "}\n", &mensura);
    radix = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_AEQUALIS_I32(relatio.absentiae, I);
    diagnostica = umbrator_arbor_diagnostica(c->piscina, radix);
    CREDO_NECESSE_NON_NIHIL(diagnostica);
    CREDO_NECESSE(xar_numerus(diagnostica) == I);
    d = (constans MateriaDiagnosticum*)xar_obtinere(diagnostica,
        ZEPHYRUM);
    imprimere("  %s: %s (%u:%u)\n", d->codex, d->causa,
        d->tractus.linea,
        d->tractus.columna);
    CREDO_VERUM(strcmp(d->codex, "binarium/dexter") == ZEPHYRUM);
    CREDO_NON_NIHIL(d->causa);
    CREDO_AEQUALIS_I32(d->tractus.linea, III);

    CREDO_GRADUS("malum: codex et sedes lexematis primi");
    fons = _copia(c->piscina,
        "f32 x : 0;\n"
        "  quid\n", &mensura);
    radix = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_AEQUALIS_I32(relatio.mala, I);
    diagnostica = umbrator_arbor_diagnostica(c->piscina, radix);
    CREDO_NECESSE_NON_NIHIL(diagnostica);
    CREDO_NECESSE(xar_numerus(diagnostica) == I);
    d = (constans MateriaDiagnosticum*)xar_obtinere(diagnostica,
        ZEPHYRUM);
    imprimere("  %s: %s (%u:%u)\n", d->codex, d->causa,
        d->tractus.linea,
        d->tractus.columna);
    CREDO_VERUM(strcmp(d->codex, "malum") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(d->tractus.linea, II);
    CREDO_AEQUALIS_I32(d->tractus.columna, III);
    CREDO_AEQUALIS_S32(d->tractus.initium, XIII);
    CREDO_AEQUALIS_S32(d->tractus.finis, XVII);

    CREDO_GRADUS("plura: ordine octetorum");
    fons = _copia(c->piscina,
        "structura V { f4 a }\n"
        "f32 f() { x = ; }\n", &mensura);
    radix = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    diagnostica = umbrator_arbor_diagnostica(c->piscina, radix);
    CREDO_NECESSE_NON_NIHIL(diagnostica);
    CREDO_NECESSE(xar_numerus(diagnostica) == II);
    d = (constans MateriaDiagnosticum*)xar_obtinere(diagnostica,
        ZEPHYRUM);
    CREDO_VERUM(strcmp(d->codex, "membrum/tok_finis") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(d->tractus.linea, I);
    d = (constans MateriaDiagnosticum*)xar_obtinere(diagnostica, I);
    CREDO_VERUM(strcmp(d->codex, "assignatio/dexter") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(d->tractus.linea, II);
}


/* ==================================================
 * VI. octo umbratores veri
 * ================================================== */

hic_manens constans character* constans UMBRATORES[] = {
    "communis", "planus", "umbrosus", "lucidus", "triangulum", "caelum",
    "nebula", "tonus"
};

interior vacuum
_umbratores_probare (
    CredoContextus* c)
{
          character via[CXXVIII];
             chorda fons;
    UmbratorParsura relatio;
       MateriaNodus* radix;
                i32  k;
                i32  summae = ZEPHYRUM;
                i32  maxima = ZEPHYRUM;

    per (k = ZEPHYRUM; k < NUMERUS(UMBRATORES); k++)
    {
        sprintf(via, "umbrator/probationes/fixa/umbratores/%s.umbrator",
            UMBRATORES[k]);
        fons = filum_legere_totum(via, c->piscina);
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        radix = _parsare(c->piscina, (constans character*)fons.datum,
            (s32)fons.mensura, &relatio);
        CREDO_NECESSE_NON_NIHIL(radix);
        si (!relatio.sana)
        {
            imprimere("  %s: mala %u, absentiae %u\n", via,
                relatio.mala,
                relatio.absentiae);
        }
        CREDO_VERUM(relatio.sana);
        CREDO_AEQUALIS_I32(relatio.limites, ZEPHYRUM);
        CREDO_MAIOR_I32(radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum
            .lista.mensura, ZEPHYRUM);
        summae += radix->loci[UMBRATOR_DOCUMENTUM_LIBERI].datum.lista
            .mensura;
        si (relatio.profunditas_maxima > maxima)
        {
            maxima = relatio.profunditas_maxima;
        }
    }
    imprimere("  umbratores %u, declarationes summae %u, nidificatio "
        "maxima %u\n", k, summae, maxima);
    CREDO_MAIOR_I32(summae, XX);
    CREDO_MAIOR_I32(maxima, III);
    CREDO_MINOR_I32(maxima, XXXII);
}


/* ==================================================
 * VII. limes nidificationis
 * ================================================== */

/* 'vacuum f() { x = ' + n * aperiens + 'a' + n * claudens + '; }' */
interior constans character*
_nidus (
               Piscina* piscina,
    constans character* aperiens,
    constans character* claudens,
                   i32  n,
                   s32* mensura)
{
    constans character* caput  = "vacuum f() { x = ";
    constans character* cauda  = "; }";
                   i32  la     = (i32)strlen(aperiens);
                   i32  lc     = (i32)strlen(claudens);
             character* textus;
                   i32  situs = ZEPHYRUM;
                   i32  k;

    textus = (character*)piscina_allocare(piscina, (memoriae_index)(
        strlen(caput) + strlen(cauda) + (size_t)(n * (la + lc)) + II));
    memcpy(textus, caput, strlen(caput));
    situs += (i32)strlen(caput);
    per (k = ZEPHYRUM; k < n; k++)
    {
        memcpy(textus + situs, aperiens, (size_t)la);
        situs += la;
    }
    textus[situs++] = 'a';
    per (k = ZEPHYRUM; k < n; k++)
    {
        memcpy(textus + situs, claudens, (size_t)lc);
        situs += lc;
    }
    memcpy(textus + situs, cauda, strlen(cauda));
    situs     += (i32)strlen(cauda);
    *mensura  = (s32)situs;
    redde textus;
}

interior vacuum
_limitem_probare (
    CredoContextus* c)
{
    constans character* fons;
       UmbratorParsura  relatio;
          MateriaNodus* radix;
                   s32  mensura;

    CREDO_GRADUS("sub limite: sanum");
    fons   = _nidus(c->piscina, "(", ")", C, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    CREDO_AEQUALIS_I32(relatio.limites, ZEPHYRUM);
    CREDO_MAIOR_I32(relatio.profunditas_maxima, C);
    CREDO_MINOR_I32(relatio.profunditas_maxima,
        (i32)UMBRATOR_ARBOR_LIMES + I);

    CREDO_GRADUS("ultra limitem: relatum, emissio integra");
    fons   = _nidus(c->piscina, "(", ")", CC, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_FALSUM(relatio.sana);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);
    CREDO_AEQUALIS_I32(relatio.profunditas_maxima,
        (i32)UMBRATOR_ARBOR_LIMES);

    CREDO_GRADUS("unaria catenata");
    /* '- -': duo signa iuncta DECREMENTUM essent */
    fons   = _nidus(c->piscina, "- ", "", C, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    fons   = _nidus(c->piscina, "!", "", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_FALSUM(relatio.sana);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);

    CREDO_GRADUS("rami ':' et assignationes catenatae");
    fons   = _nidus(c->piscina, "b ? c : ", "", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);
    fons   = _nidus(c->piscina, "y = ", "", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);

    CREDO_GRADUS("vocationes et clausi nidificati");
    fons   = _nidus(c->piscina, "f(", ")", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);
    fons   = _nidus(c->piscina, "; { x = ", "; }", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);
    fons   = _nidus(c->piscina, "; si (a) { } alioquin si (b) { x = ",
        "; }", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);

    CREDO_GRADUS("clausi SEQUENTES non nidificant");
    fons   = _nidus(c->piscina, "a; { } si (a) { } x = ", "", CCC,
        &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    CREDO_AEQUALIS_I32(relatio.limites, ZEPHYRUM);
    CREDO_MINOR_I32(relatio.profunditas_maxima, VIII);

    CREDO_GRADUS("catenae a sinistra arborem altam faciunt");
    fons   = _nidus(c->piscina, "a + ", "", C, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    CREDO_MAIOR_I32(relatio.profunditas_maxima, C);
    fons   = _nidus(c->piscina, "a + ", "", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_FALSUM(relatio.sana);
    CREDO_AEQUALIS_I32(relatio.limites, I);
    CREDO_AEQUALIS_I32(relatio.absentiae, I);   /* ';' ante '+' */
    CREDO_AEQUALIS_I32(relatio.mala, I);        /* reliqua summae */
    fons   = _nidus(c->piscina, "", ".x", C, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    fons   = _nidus(c->piscina, "", ".x", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_AEQUALIS_I32(relatio.limites, I);
    fons   = _nidus(c->piscina, "", "(b)", M, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_MAIOR_I32(relatio.limites, ZEPHYRUM);
    /* post catenam profunditas restituitur: sententia sequens sana */
    fons   = _nidus(c->piscina, "a + ", "; y = b", C, &mensura);
    radix  = _parsare(c->piscina, fons, mensura, &relatio);
    CREDO_NECESSE_NON_NIHIL(radix);
    CREDO_VERUM(relatio.sana);
    CREDO_MINOR_I32(relatio.profunditas_maxima,
        (i32)UMBRATOR_ARBOR_LIMES + I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sententiae sanae", _sanas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sententiae pravae", _pravas_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "declarationes summae", _summas_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ligator", _ligatorem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "diagnostica", _diagnostica_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbratores", _umbratores_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limes", _limitem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_arbor", SECTIONES);
}
