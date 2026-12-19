/* probatio_umbrator_totalitas.c - Aedificator umbratorum TOTALIS est
 *
 * Quidquid fons fert - ruinam, truncationem, mutationem, nidos
 * profundos - aedificator:
 *   1. arborem reddit (numquam NIHIL, numquam ruit aut pendet);
 *   2. emissio(parsatio(x)) == x, octetim;
 *   3. diagnostica derivata == mala + absentiae relationis, et fons
 *      non sanus diagnosticum certe fert.
 *
 * I.   ruina ex vocabulario: lexemata linguae ordine fortuito
 * II.  truncatio: quisque umbrator verus ad omnem octetum sectus
 * III. mutatio: umbratores veri cum octetis deletis, insertis, mutatis
 * IV.  moles: catenae longae et nidi profundi
 *
 * DIAGNOSTICA IN MOLE NON DERIVANTUR: materia_diagnostica_derivare
 * in mensura fontis QUADRATICA est (mensum 2026-12-18: CXL milia
 * lexematum sanorum 3.4 s, DXX milia 52 s; lector et aedificator
 * eadem in 0.1 s). Substrati res est, non huius clientis; umbratores
 * veri centena lexemata habent. Ultra MOLES_LIMEN octetos custodia
 * tertia ergo numeros relationis solos probat.
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_arbor.h"
#include "umbrator_registrum.h"
#include "materia_scribere.h"
#include "piscina.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define MOLES_LIMEN 20000

nomen structura {
    i32 fontes;
    i32 sani;
    i32 mala;
    i32 absentiae;
    i32 limites;
} Summa;

/* VERUM si omnes tres custodiae tenent */
interior b32
_tenet_intus (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura,
                 Summa* summa)
{
                 MateriaNodus* radix;
              UmbratorParsura  relatio;
             MateriaScriptura  emissa;
    MateriaScripturaConsilium  consilium;
                          Xar* diagnostica;

    radix = umbrator_arbor_parsare(piscina, fons, mensura, &relatio);
    si (radix == NIHIL)
    {
        imprimere("    arbor NIHIL\n");
        redde FALSUM;
    }
    materia_scriptura_consilium_nudum(&consilium, &UMBRATOR_REGISTRUM);
    emissa = materia_scribere_nodum(piscina, radix, &consilium);
    si (   !emissa.successus || emissa.textus.mensura != (i32)mensura
        || (mensura > ZEPHYRUM && memcmp(emissa.textus.datum, fons,
            (size_t)mensura) != ZEPHYRUM))
    {
        imprimere("    emissio discrepat (%u contra %u)\n",
            (i32)emissa.textus.mensura, (i32)mensura);
        redde FALSUM;
    }
    si (mensura <= (s32)MOLES_LIMEN)
    {
        diagnostica = umbrator_arbor_diagnostica(piscina, radix);
        si (   diagnostica == NIHIL || xar_numerus(diagnostica)
            != relatio.mala + relatio.absentiae)
        {
            imprimere("    diagnostica %u, mala %u, absentiae %u\n",
                diagnostica != NIHIL ? xar_numerus(diagnostica)
                    : ZEPHYRUM, relatio.mala, relatio.absentiae);
            redde FALSUM;
        }
    }
    si (relatio.sana != (relatio.mala + relatio.absentiae == ZEPHYRUM))
    {
        imprimere("    sana %u cum malis %u, absentiis %u\n",
            (i32)relatio.sana, relatio.mala, relatio.absentiae);
        redde FALSUM;
    }
    si (relatio.limites > ZEPHYRUM && relatio.sana)
    {
        imprimere("    limes tactus sed sana\n");
        redde FALSUM;
    }
    summa->fontes++;
    summa->sani       += relatio.sana ? I : ZEPHYRUM;
    summa->mala       += relatio.mala;
    summa->absentiae  += relatio.absentiae;
    summa->limites    += relatio.limites;
    redde VERUM;
}

/* memoria casus post casum redditur (fons vocantis manet) */
interior b32
_tenet (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura,
                 Summa* summa)
{
    PiscinaNotatio nota = piscina_notare(piscina);
               b32 bene = _tenet_intus(piscina, fons, mensura, summa);

    piscina_reficere(piscina, nota);
    redde bene;
}

interior vacuum
_summam_imprimere (
    constans Summa* summa)
{
    imprimere("  casus %u, sani %u, mala %u, absentiae %u, "
        "limites %u\n",
        summa->fontes, summa->sani, summa->mala, summa->absentiae,
        summa->limites);
}

interior i32
_sors (
    i32* semen,
    i32  modulus)
{
    *semen = *semen * 1103515245u + 12345u;
    redde (*semen >> XVI) % modulus;
}


/* ==================================================
 * I. ruina ex vocabulario
 * ================================================== */

hic_manens constans character* constans VOCABULA[] = {
    "includere", "truncus", "structura", "vertex", "pixelum", "si",
    "alioquin", "per", "redde", "excide", "f4", "f32", "a", "b", "f",
    "quadrum", "0", "1.5", "1.0f", "\"x\"", "\"y", "(", ")", "{", "}",
    ",", ";", ":", ".", "?", "=", "+=", "++", "--", "+", "-", "*", "/",
    "!", "<", ">", "<=", "==", "!=", "&&", "||", "&", "|", "<<", ">>",
    "%", "/* c */", "/* d", "\n", " ", "\t"
};

interior vacuum
_ruinam_probare (
    CredoContextus* c)
{
               i32 semen;
    PiscinaNotatio nota;
         character textus[DXII];
             Summa summa;
               i32 k;
               i32 j;
               i32 n;
               i32 situs;
               b32 bene;

    memset(&summa, ZEPHYRUM, magnitudo(summa));
    semen = 20261218u;
    per (k = ZEPHYRUM; k < (i32)(IV * M); k++)
    {
        n      = _sors(&semen, XL);
        situs  = ZEPHYRUM;
        per (j = ZEPHYRUM; j < n; j++)
        {
            constans character* v = VOCABULA[_sors(&semen, (i32)(
                magnitudo(VOCABULA) / magnitudo(VOCABULA[0])))];

            memcpy(textus + situs, v, strlen(v));
            situs += (i32)strlen(v);
            si (_sors(&semen, III) == ZEPHYRUM)
            {
                textus[situs++] = ' ';
            }
        }
        nota = piscina_notare(c->piscina);
        bene = _tenet(c->piscina, textus, (s32)situs, &summa);
        piscina_reficere(c->piscina, nota);
        si (!bene)
        {
            imprimere("    casus %u: '%.*s'\n", k, (integer)situs,
                textus);
        }
        CREDO_NECESSE(bene);
    }
    _summam_imprimere(&summa);
    /* ruina vera erat, sed non omnis casus fractus */
    CREDO_MAIOR_I32(summa.mala, M);
    CREDO_MAIOR_I32(summa.absentiae, M);
    CREDO_MAIOR_I32(summa.sani, X);
}


/* ==================================================
 * II. truncatio et III. mutatio
 * ================================================== */

hic_manens constans character* constans UMBRATORES[] = {
    "communis", "planus", "umbrosus", "lucidus", "triangulum", "caelum",
    "nebula", "tonus"
};

#define NUMERUS_UMBRATORUM \
    (i32)(magnitudo(UMBRATORES) / magnitudo(UMBRATORES[0]))

interior chorda
_umbrator (
    Piscina* piscina,
        i32  index)
{
    character via[CXXVIII];

    sprintf(via, "umbrator/probationes/fixa/umbratores/%s.umbrator",
        UMBRATORES[index]);
    redde filum_legere_totum(via, piscina);
}

interior vacuum
_truncationem_probare (
    CredoContextus* c)
{
    PiscinaNotatio nota;
            chorda fons;
             Summa summa;
               i32 k;
               s32 m;
               b32 bene;

    memset(&summa, ZEPHYRUM, magnitudo(summa));
    per (k = ZEPHYRUM; k < NUMERUS_UMBRATORUM; k++)
    {
        fons = _umbrator(c->piscina, k);
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        per (m = ZEPHYRUM; m <= (s32)fons.mensura; m++)
        {
            nota  = piscina_notare(c->piscina);
            bene  = _tenet(c->piscina, (constans character*)fons.datum,
                m, &summa);
            piscina_reficere(c->piscina, nota);
            si (!bene)
            {
                imprimere("    %s ad octetum %d sectus\n",
                    UMBRATORES[k],
                    m);
            }
            CREDO_NECESSE(bene);
        }
    }
    _summam_imprimere(&summa);
    CREDO_MAIOR_I32(summa.fontes, V * M);
    /* fons integer cuiusque sanus est; secti plerumque non */
    CREDO_MAIOR_I32(summa.sani, NUMERUS_UMBRATORUM - I);
    CREDO_MINOR_I32(summa.sani, summa.fontes / II);
}

interior vacuum
_mutationem_probare (
    CredoContextus* c)
{
                              i32 semen;
    hic_manens constans character OCTETI[] =
        "(){};,:.=+-*/!<>?\"a1 \n%";
    PiscinaNotatio  nota;
            chorda  fons;
         character* mutatus;
             Summa  summa;
               i32  k;
               i32  j;
               i32  vices;
               s32  mensura;
               i32  situs;
               b32  bene;

    memset(&summa, ZEPHYRUM, magnitudo(summa));
    semen = 18122026u;
    per (k = ZEPHYRUM; k < NUMERUS_UMBRATORUM; k++)
    {
        fons = _umbrator(c->piscina, k);
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        per (j = ZEPHYRUM; j < CCC; j++)
        {
            nota     = piscina_notare(c->piscina);
            mutatus  = (character*)piscina_allocare(c->piscina,
                (memoriae_index)(fons.mensura + VIII));
            memcpy(mutatus, fons.datum, (size_t)fons.mensura);
            mensura = (s32)fons.mensura;
            per (vices = I + _sors(&semen, III); vices
                > ZEPHYRUM; vices--)
            {
                situs = _sors(&semen, (i32)mensura);
                commutatio (_sors(&semen, III))
                {
                    casus 0:   /* octetum delere */
                        memmove(mutatus + situs, mutatus + situs + I,
                            (size_t)((i32)mensura - situs - I));
                        mensura--;
                        frange;
                    casus 1:   /* octetum inserere */
                        memmove(mutatus + situs + I, mutatus + situs,
                            (size_t)((i32)mensura - situs));
                        mutatus[situs] = OCTETI[_sors(&semen, (i32)(
                            magnitudo(OCTETI) - I))];
                        mensura++;
                        frange;
                    ordinarius:   /* octetum mutare */
                        mutatus[situs] = OCTETI[_sors(&semen, (i32)(
                            magnitudo(OCTETI) - I))];
                        frange;
                }
            }
            bene = _tenet(c->piscina, mutatus, mensura, &summa);
            si (!bene)
            {
                imprimere("    %s mutatio %u\n", UMBRATORES[k], j);
            }
            piscina_reficere(c->piscina, nota);
            CREDO_NECESSE(bene);
        }
    }
    _summam_imprimere(&summa);
    CREDO_AEQUALIS_I32(summa.fontes, NUMERUS_UMBRATORUM * CCC);
    /* pleraeque mutationes syntaxim frangunt; quaedam (in commento,
     * in nomine) non */
    CREDO_MAIOR_I32(summa.fontes - summa.sani, summa.fontes / II);
    CREDO_MAIOR_I32(summa.sani, X);
}


/* ==================================================
 * IV. moles
 * ================================================== */

/* caput + n * unitas + cauda */
interior constans character*
_repetere (
               Piscina* piscina,
    constans character* caput,
    constans character* unitas,
                   i32  n,
    constans character* cauda,
                   s32* mensura)
{
          i32  lu = (i32)strlen(unitas);
    character* textus;
          i32  situs;
          i32  k;

    textus = (character*)piscina_allocare(piscina, (memoriae_index)(
        strlen(caput) + strlen(cauda) + (size_t)(n * lu) + I));
    memcpy(textus, caput, strlen(caput));
    situs = (i32)strlen(caput);
    per (k = ZEPHYRUM; k < n; k++)
    {
        memcpy(textus + situs, unitas, (size_t)lu);
        situs += lu;
    }
    memcpy(textus + situs, cauda, strlen(cauda));
    *mensura = (s32)(situs + (i32)strlen(cauda));
    redde textus;
}

interior vacuum
_molem_probare (
    CredoContextus* c)
{
    hic_manens constans character* constans NIDI[] = {
        "(", "f(", "- ", "!", "a ? b : ", "a = ", "a ? ", "a + (",
        "; { x = ", "; si (a) { x = ",
        "; si (a) { } alioquin si (b) { x = ",
        "; per (;;) { x = ", "a.b(", "{", "}", ")", "((a) + ", "f(a, "
    };
    constans character* fons;
                 Summa  summa;
                   s32  mensura;
                   i32  k;

    memset(&summa, ZEPHYRUM, magnitudo(summa));

    CREDO_GRADUS("nidi profundi sine claudentibus");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(NIDI) / magnitudo(NIDI[0]));
         k++)
    {
        fons = _repetere(c->piscina, "vacuum f() { x = ", NIDI[k],
            (i32)(XX * M), "a; }", &mensura);
        si (!_tenet(c->piscina, fons, mensura, &summa))
        {
            imprimere("    nidus '%s'\n", NIDI[k]);
            CREDO_CULPA("nidus profundus non tenet");
        }
    }
    _summam_imprimere(&summa);
    CREDO_AEQUALIS_I32(summa.fontes,
        (i32)(magnitudo(NIDI) / magnitudo(NIDI[0])));
    CREDO_AEQUALIS_I32(summa.sani, ZEPHYRUM);
    CREDO_MAIOR_I32(summa.limites, X);

    CREDO_GRADUS("catenae longae a sinistra: limes arborem humilem "
        "tenet");
    memset(&summa, ZEPHYRUM, magnitudo(summa));
    fons = _repetere(c->piscina, "vacuum f() { x = a", " + a",
        (i32)(XX * M), "; }", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "vacuum f() { x = a", ".b",
        (i32)(XX * M), "; }", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "vacuum f() { x = a", "(a)",
        (i32)(XX * M), "; }", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "vacuum f() { x = a", " * a + a",
        (i32)(XX * M), "; }", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    _summam_imprimere(&summa);
    CREDO_AEQUALIS_I32(summa.fontes, IV);
    CREDO_AEQUALIS_I32(summa.sani, ZEPHYRUM);
    CREDO_MAIOR_I32(summa.limites, III);

    CREDO_GRADUS("listae longae: sanae, limes intactus");
    memset(&summa, ZEPHYRUM, magnitudo(summa));
    fons = _repetere(c->piscina, "vacuum f() { ", "x = a; ",
        (i32)(XX * M), "}", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "", "f32 x : 0;\n", (i32)(XX * M), "",
        &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "vacuum f(", "f32 a, ", (i32)(XX * M),
        "f32 b) { }", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    _summam_imprimere(&summa);
    CREDO_AEQUALIS_I32(summa.fontes, III);
    CREDO_AEQUALIS_I32(summa.sani, III);
    CREDO_AEQUALIS_I32(summa.limites, ZEPHYRUM);

    CREDO_GRADUS("mala longa");
    memset(&summa, ZEPHYRUM, magnitudo(summa));
    fons = _repetere(c->piscina, "", ") ", (i32)(XX * M), "", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    fons = _repetere(c->piscina, "vacuum f() { ", "; ", (i32)(XX * M),
        "}", &mensura);
    CREDO_VERUM(_tenet(c->piscina, fons, mensura, &summa));
    _summam_imprimere(&summa);
    CREDO_AEQUALIS_I32(summa.sani, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ruina ex vocabulario", _ruinam_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "truncatio", _truncationem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutatio", _mutationem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moles", _molem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_totalitas", SECTIONES);
}
