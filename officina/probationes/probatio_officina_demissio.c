/* probatio_officina_demissio.c - Demissio M1b A: plagulae
 * scalares + fluxus DEMITTUNTUR (sine sistere!), scripturae
 * aureae fixae, vectis lectoris byte-idem. Aurea absentia
 * PINGITUR (inspicienda ante commissionem). */

#include "officina_demissio.h"
#include "officina_medulla_textus.h"
#include "officina_machinula.h"
#include "credo.h"
#include "lectiones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

interior chorda
_ch (
    constans character* literis)
{
    chorda c;
    unio { constans character* c; i8* m; } u;

    u.c        = literis;
    c.datum    = u.m;
    c.mensura  = (i32)strlen(literis);
    redde c;
}

interior chorda
_plagulam_legere (
               Piscina* piscina,
    constans character* via_partis)
{
    character via[CCLVI];
    FILE* plagula;
    chorda fructus;
    long longitudo;
    constans character* radix = getenv("RHUBARB_RADIX");

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;
    sprintf(via, "%s/%s", (radix != NIHIL) ? radix : ".",
        via_partis);
    plagula = lectiones_fopen(via, "rb");
    si (plagula == NIHIL)
    {
        redde fructus;
    }
    fseek(plagula, 0L, SEEK_END);
    longitudo = ftell(plagula);
    fseek(plagula, 0L, SEEK_SET);
    si (longitudo > 0L)
    {
        fructus.datum = (i8*)piscina_allocare(piscina,
            (memoriae_index)longitudo);
        si (   fructus.datum != NIHIL
            && fread(fructus.datum, I, (memoriae_index)longitudo,
                   plagula) == (memoriae_index)longitudo)
        {
            fructus.mensura = (i32)longitudo;
        }
        alioquin
        {
            fructus.datum = NIHIL;
        }
    }
    fclose(plagula);
    redde fructus;
}

interior vacuum
_plagulam_scribere (
    constans character* via_partis,
                chorda  contenta)
{
    character via[CCLVI];
    FILE* plagula;
    constans character* radix = getenv("RHUBARB_RADIX");

    sprintf(via, "%s/%s", (radix != NIHIL) ? radix : ".",
        via_partis);
    plagula = lectiones_fopen(via, "wb");
    si (plagula == NIHIL)
    {
        redde;
    }
    (vacuum)fwrite(contenta.datum, I,
        (memoriae_index)contenta.mensura, plagula);
    fclose(plagula);
}

interior MedullaModulus*
_demittere (
               Piscina* piscina,
          SilvaPiscina* piscina_silvae,
                chorda  fons,
    constans character* titulus)
{
    /* via VERA fistulae (fusor, cursor, interpretare): parsura cum
     * oraculo et analysis CLAUSA. Sine clausura nomen typi intra
     * functionem declarati indecisum manet et 'sizeof(T)' sistit
     * (M5b I.6b) - probatio viam instrumentorum sequi debet. */
       SilvaOraculum* oraculum = silva_oraculum_creare(piscina_silvae);
        SilvaParsura* parsura  = silva_c89_parsare(piscina_silvae,
            "probatio.c", (constans character*)fons.datum, fons.mensura,
            oraculum);
      SilvaSemantica* sem;

    si (parsura == NIHIL || parsura->numerus_errorum != ZEPHYRUM)
    {
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(piscina_silvae, parsura,
        NIHIL, oraculum, SILVA_CLAUSURA_ORDINARIA, NIHIL);
    si (sem == NIHIL)
    {
        redde NIHIL;
    }
    redde demissio_currere(piscina, parsura, sem, _ch(titulus));
}

/* praefixum (aut NIHIL) ante fontem ponitur: '#define HOSPES_LINUX'
 * variantem Linux fixurae eligit (M6 I.5) - ambo aurea in OMNI
 * hospite pinguntur, quisque hospes suum currit */
interior vacuum
_plagulam_probare_cum (
               Piscina* piscina,
          SilvaPiscina* piscina_silvae,
    constans character* via_fontis,
    constans character* via_aurei,
    constans character* titulus,
    constans character* praefixum)
{
            chorda fons = _plagulam_legere(piscina, via_fontis);
    MedullaModulus* modulus;
            chorda  scriptura;
               i32  i;
               i32  m;

    CREDO_VERUM (fons.mensura > ZEPHYRUM);
    si (praefixum != NIHIL && fons.mensura > ZEPHYRUM)
    {
        memoriae_index  ante  = strlen(praefixum);
             character* totum = (character*)piscina_allocare(piscina,
                 ante + (memoriae_index)fons.mensura + I);

        CREDO_NON_NIHIL (totum);
        si (totum == NIHIL)
        {
            redde;
        }
        memcpy(totum, praefixum, ante);
        memcpy(totum + ante, fons.datum, (memoriae_index)fons.mensura);
        totum[ante + (memoriae_index)fons.mensura] = '\0';
        fons.datum = (i8*)totum;
        fons.mensura = (i32)ante + fons.mensura;
    }
    modulus = _demittere(piscina, piscina_silvae, fons, titulus);
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde;
    }
    /* NULLA sistere: plagulae A plene demittuntur */
    CREDO_AEQUALIS_I32 ((i32)xar_numerus(modulus->causae),
        ZEPHYRUM);
    /* omnes functiones terminatae */
    m = xar_numerus(modulus->functiones);
    CREDO_VERUM (m > ZEPHYRUM);
    per (i = ZEPHYRUM; i < m; i++)
    {
        MedullaFunctio** functio = (MedullaFunctio**)xar_obtinere(
            modulus->functiones, i);

        CREDO_VERUM (medulla_functio_terminata(*functio));
    }
    scriptura = medulla_textum_scribere(piscina, modulus);
    CREDO_VERUM (scriptura.mensura > ZEPHYRUM);
    /* vectis lectoris: scriptura byte-idem per circulum */
    {
                   i32  linea = ZEPHYRUM;
        MedullaModulus* iterum = medulla_textum_legere(piscina,
            scriptura, &linea);

        CREDO_NON_NIHIL (iterum);
        CREDO_AEQUALIS_I32 ((i32)linea, ZEPHYRUM);
        si (iterum != NIHIL)
        {
            CREDO_CHORDA_AEQUALIS (scriptura,
                medulla_textum_scribere(piscina, iterum));
        }
    }
    /* aureum: comparare aut pingere */
    {
        chorda aureum = _plagulam_legere(piscina, via_aurei);

        si (aureum.mensura == ZEPHYRUM)
        {
            _plagulam_scribere(via_aurei, scriptura);
            imprimere("AUREUM FIXUM: %s (inspicienda!)\n",
                via_aurei);
        }
        alioquin
        {
            CREDO_CHORDA_AEQUALIS (scriptura, aureum);
        }
    }
}

interior vacuum
_plagulam_probare (
               Piscina* piscina,
          SilvaPiscina* piscina_silvae,
    constans character* via_fontis,
    constans character* via_aurei,
    constans character* titulus)
{
    _plagulam_probare_cum(piscina, piscina_silvae, via_fontis,
        via_aurei, titulus, NIHIL);
}

/* piscina silvae PROPRIA sectionis (olim una omnibus blocis) */
interior vacuum
_silvam_parare (
    CredoContextus* c)
{
    c->datum = silva_piscina_generare_dynamicum(
        "probatio_demissio_silva", 33554432);
    si (c->datum == NIHIL)
    {
        imprimere("FRACTA: piscina silvae\n");
    }
#ifdef _WIN32
    /* aurea communia sub forma LP64 picta sunt (long VIII
     * octetorum); in Windows forma nativa long IV habet - forma
     * figitur, aurea Windows sectiones propriae ('forma Windows')
     * in OMNI hospite probant */
    (vacuum)silva_c89_formam_hospitis_ponere("macos");
#endif
}

interior vacuum
_silvam_purgare (
    CredoContextus* c)
{
    si (c->datum != NIHIL)
    {
        silva_piscina_destruere((SilvaPiscina*)c->datum);
    }
    (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);
}


/* ==================================================
 * PROBARE: plagulae demissae, aureae, vectis lectoris
 * ================================================== */

interior vacuum
_scalaria_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/scalaria.c",
        "officina/probationes/fixa/scalaria.medulla", "scalaria.c");
}

interior vacuum
_fluxum_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/fluxus.c",
        "officina/probationes/fixa/fluxus.medulla", "fluxus.c");
}

interior vacuum
_aggregata_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/aggregata.c",
        "officina/probationes/fixa/aggregata.medulla", "aggregata.c");
}

interior vacuum
_statica_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/statica.c",
        "officina/probationes/fixa/statica.medulla", "statica.c");
}

/* M5b I.6: sizeof operandi localis in conditione, initiatore,
 * ternario, ansa - nulla 'magnitudo inaestimabilis' */
interior vacuum
_magnitudines_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/magnitudines.c",
        "officina/probationes/fixa/magnitudines.medulla",
        "magnitudines.c");
}

/* M6 2b.6: constans fluitans in alium typum conversa */
interior vacuum
_constantes_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/constantes.c",
        "officina/probationes/fixa/constantes.medulla",
        "constantes.c");
}

/* M5b II.1: constantes inscriptionis in initiatoribus staticis -
 * forma offsetof (& viae membri super basim nullam) et acies plus
 * integer plene demittuntur (nulla nota 'inaestimabilis') */
interior vacuum
_inscriptiones_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/inscriptiones.c",
        "officina/probationes/fixa/inscriptiones.medulla",
        "inscriptiones.c");
}

/* M5b II.5: fixura aedificatorum descriptorum - aureum a
 * probatio_officina_machinula curritur */
interior vacuum
_descriptores_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/descriptores.c",
        "officina/probationes/fixa/descriptores.medulla",
        "descriptores.c");
}

/* M5b II.6: fixura aedificatorum libc alterius (sscanf et cetera) */
interior vacuum
_aedificata_altera_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/libc_altera.c",
        "officina/probationes/fixa/libc_altera.medulla",
        "libc_altera.c");
}

/* M6 I.5: variantes Linux earundem fixurarum (valores O_CREAT,
 * O_NONBLOCK, EAGAIN, CLOCK_MONOTONIC Linux x86-64) - aurea
 * *.linux.medulla, a probatio_officina_machinula in Linux cursa */
interior vacuum
_descriptores_linux_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare_cum(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/descriptores.c",
        "officina/probationes/fixa/descriptores.linux.medulla",
        "descriptores.c", "#define HOSPES_LINUX 1\n");
}

interior vacuum
_aedificata_altera_linux_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare_cum(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/libc_altera.c",
        "officina/probationes/fixa/libc_altera.linux.medulla",
        "libc_altera.c", "#define HOSPES_LINUX 1\n");
}

/* M5b II.6b: fixura aedificati qsort (revocatio comparatoris) */
interior vacuum
_ordinationem_probare (
    CredoContextus* c)
{
    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum,
        "officina/probationes/fixa/ordinatio.c",
        "officina/probationes/fixa/ordinatio.medulla",
        "ordinatio.c");
}

/* M6 II.7b: eaedem fixurae sub FORMA WINDOWS (long IV octetorum,
 * LLP64) - aurea *.windows.medulla. Forma per
 * silva_c89_formam_hospitis_ponere figitur, ergo in OMNI hospite
 * pinguntur et probantur: portae Mac demissionem Windows custodiunt.
 * In Windows forma nativa eadem est. Sine fluxus.c (aureum idem
 * octetim) et sine descriptores.c / libc_altera.c (fixurae POSIX:
 * pipe, poll, clock_gettime - in Windows non currunt). */
interior vacuum
_formam_windows_probare (
        CredoContextus* c,
    constans character* basis)
{
    character via_fontis[CXXVIII];
    character via_aurei[CXXVIII];
    character titulus[LXIV];

    si (c->datum == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    sprintf(via_fontis, "officina/probationes/fixa/%s.c", basis);
    sprintf(via_aurei, "officina/probationes/fixa/%s.windows.medulla",
        basis);
    sprintf(titulus, "%s.c", basis);
    CREDO_VERUM (silva_c89_formam_hospitis_ponere("windows"));
    _plagulam_probare(c->piscina, (SilvaPiscina*)c->datum, via_fontis,
        via_aurei, titulus);
}

interior vacuum
_scalaria_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "scalaria");
}

interior vacuum
_aggregata_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "aggregata");
}

interior vacuum
_statica_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "statica");
}

interior vacuum
_magnitudines_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "magnitudines");
}

interior vacuum
_ordinatio_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "ordinatio");
}

interior vacuum
_inscriptiones_windows_probare (
    CredoContextus* c)
{
    _formam_windows_probare(c, "inscriptiones");
}

/* quoties textus in chorda occurrit */
interior i32
_quoties (
                chorda  textus,
    constans character* quaesitum)
{
    memoriae_index m = strlen(quaesitum);
               i32 n = ZEPHYRUM;
               i32 i;

    per (i = ZEPHYRUM; i + (i32)m <= textus.mensura; i++)
    {
        si (memcmp(textus.datum + i, quaesitum, m) == ZEPHYRUM)
        {
            n++;
        }
    }
    redde n;
}

/* M5b II.1: imago statica INCOMPLETA numquam tacite legitur.
 * Initiator globalis quem demissio aestimare nequit (differentia
 * monstratorum - clang eam plicat, nos nondum) notam moduli relinquit
 * ET functio quae datum legit SISTIT nominans; functio quae id non
 * tangit integra manet. */
interior vacuum
_imaginem_mancam_probare (
    CredoContextus* c)
{
    constans character* fons =
        "struct Par { int a; int b; };\n"
        "static struct Par par;\n"
        "static const long distantia =\n"
        "    (long)((char*)&par.b - (char*)&par.a);\n"
        "static const long sanum = 7;\n"
        /* basis NON nulla: forma offsetof non est (clang 12 dat;
         * nos nondum - manca, numquam offset nudus 4) */
        "static const long falsus =\n"
        "    (long)&((struct Par*)8)->b;\n"
        "long legit_falsum(void) { return falsus; }\n"
        "long legit(void) { return distantia; }\n"
        "long legit_iterum(void) { return distantia + 1; }\n"
        "long non_tangit(void) { return sanum; }\n";
    MedullaModulus* modulus;
            chorda  scriptura;

    si (c->datum == NIHIL)
    {
        redde;
    }
    modulus = _demittere(c->piscina, (SilvaPiscina*)c->datum,
        _ch(fons), "incompleta.c");
    CREDO_NECESSE_NON_NIHIL (modulus);
    scriptura = medulla_textum_scribere(c->piscina, modulus);
    /* nota moduli manet (fusor eam numerat) */
    CREDO_VERUM (xar_numerus(modulus->causae) >= I);
    /* utraque lectio sistit nominans datum; tertia functio non */
    CREDO_VERUM (_quoties(scriptura,
        "datum initiatore inaestimabili: distantia") >= II);
    CREDO_AEQUALIS_I32 (_quoties(scriptura,
        "datum initiatore inaestimabili: sanum"), ZEPHYRUM);
    CREDO_VERUM (_quoties(scriptura,
        "datum initiatore inaestimabili: falsus") >= I);
}

/* M5b II.1b: globale EXPORTATUM cuius imago manca est NON definitur
 * - moduli alii symbolum insolutum vident et lectio eorum halitu
 * nominato finitur ('datum externum non solutum'), numquam octetos
 * zephyros legit. Staticum mancum definitum manet (usus in modulo
 * iam sistit). */
interior vacuum
_mancum_patens_probare (
    CredoContextus* c)
{
    constans character* fons =
        "struct Par { int a; int b; };\n"
        "struct Par par;\n"
        "const long patens =\n"
        "    (long)((char*)&par.b - (char*)&par.a);\n"
        "static const long clausum =\n"
        "    (long)((char*)&par.b - (char*)&par.a);\n"
        "const long integrum = 9;\n"
        "long alia(void) { return integrum; }\n";
    MedullaModulus* modulus;
            chorda  scriptura;

    si (c->datum == NIHIL)
    {
        redde;
    }
    modulus = _demittere(c->piscina, (SilvaPiscina*)c->datum,
        _ch(fons), "patens.c");
    CREDO_NECESSE_NON_NIHIL (modulus);
    scriptura = medulla_textum_scribere(c->piscina, modulus);
    CREDO_AEQUALIS_I32 (_quoties(scriptura, "datum $patens "),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_quoties(scriptura, "datum $integrum "), I);
    CREDO_AEQUALIS_I32 (_quoties(scriptura, "datum $par "), I);
    CREDO_AEQUALIS_I32 (_quoties(scriptura,
        "datum $patens_c.clausum "), I);
}

/* M5b I.7: lexicon officinae = ISO + '\n' + POSIX + suffixum quod
 * __ARM_FEATURE_SHA2 tollit (post definitionem lexici POSIX) */
interior vacuum
_lexicon_probare (
    CredoContextus* c)
{
    constans character* sperata =
        "AB\nCDE\n#undef __ARM_FEATURE_SHA2\n";
                  long  mensura = -1L;
             character* textus  = officina_lexicon_componere(
                 c->piscina, "ABx", 2L, "CDEx", 3L, &mensura);

    CREDO_NECESSE(textus != NIHIL);
    CREDO_VERUM(mensura == (long)strlen(sperata));
    CREDO_VERUM(strcmp(textus, sperata) == ZEPHYRUM);
    CREDO_NIHIL(officina_lexicon_componere(c->piscina, NIHIL, 0L,
        "C", 1L, &mensura));
    CREDO_NIHIL(officina_lexicon_componere(c->piscina, "A", 1L,
        NIHIL, 0L, &mensura));
    CREDO_NIHIL(officina_lexicon_componere(c->piscina, "A", -1L,
        "C", 1L, &mensura));
    CREDO_NIHIL(officina_lexicon_componere(c->piscina, "A", 1L,
        "C", -1L, &mensura));
    CREDO_NIHIL(officina_lexicon_componere(c->piscina, "A", 1L,
        "C", 1L, NIHIL));
}


/* ==================================================
 * PROBARE: structura directa: duplum = functio prima scalariae
 * ================================================== */

interior vacuum
_structuram_probare (
    CredoContextus* c)
{
         Piscina* piscina         = c->piscina;
    SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    {
        chorda fons = _plagulam_legere(piscina,
            "officina/probationes/fixa/scalaria.c");
        MedullaModulus* modulus = _demittere(piscina,
            piscina_silvae, fons, "scalaria.c");

        CREDO_NON_NIHIL (modulus);
        si (modulus != NIHIL)
        {
            MedullaFunctio** functio =
                (MedullaFunctio**)xar_obtinere(modulus->functiones,
                    ZEPHYRUM);
               constans MedullaBloccus* bloccus;
            constans MedullaInstructio* ultima;
                                   i32  n;

            CREDO_NON_NIHIL (functio);
            CREDO_AEQUALIS_I32 ((i32)xar_numerus(
                (*functio)->parametra), I);
            bloccus = medulla_bloccum_obtinere(*functio, ZEPHYRUM);
            CREDO_NON_NIHIL ((constans vacuum*)bloccus);
            n = xar_numerus(bloccus->instructiones);
            CREDO_VERUM (n >= II);
            ultima = (constans MedullaInstructio*)xar_obtinere(
                bloccus->instructiones, n - I);
            CREDO_AEQUALIS_S32 (ultima->op, MEDULLA_OP_REDDE);
        }
    }
}


/* ==================================================
 * PROBARE: distillatio linearum (M2a): origo -> (via, linea)
 * ================================================== */

interior vacuum
_distillationem_probare (
    CredoContextus* c)
{
         Piscina* piscina         = c->piscina;
    SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    {
        chorda fons = _plagulam_legere(piscina,
            "officina/probationes/fixa/scalaria.c");
        SilvaParsura* parsura = silva_c89_parsare(piscina_silvae,
            "probatio.c", (constans character*)fons.datum,
            fons.mensura, NIHIL);
        SilvaSemantica* sem;
        MedullaModulus* modulus;
        MedullaLineae* lineae;

        CREDO_NON_NIHIL (parsura);
        sem = silva_c89_semantica_analysare(piscina_silvae, parsura);
        CREDO_NON_NIHIL (sem);
        modulus = demissio_currere(piscina, parsura, sem,
            _ch("scalaria.c"));
        CREDO_NON_NIHIL (modulus);
        lineae = demissio_lineas_colligere(piscina, modulus,
            parsura);
        CREDO_NON_NIHIL (lineae);
        si (modulus != NIHIL && lineae != NIHIL)
        {
            MedullaFunctio** functio =
                (MedullaFunctio**)xar_obtinere(modulus->functiones,
                    ZEPHYRUM);
            constans MedullaBloccus* bloccus =
                medulla_bloccum_obtinere(*functio, ZEPHYRUM);
            constans MedullaInstructio* instructio =
                (constans MedullaInstructio*)xar_obtinere(
                    bloccus->instructiones, ZEPHYRUM);
            chorda via;
               i32 linea = ZEPHYRUM;

            CREDO_NON_NIHIL ((constans vacuum*)instructio->origo);
            CREDO_VERUM (medulla_lineam_quaerere(lineae,
                instructio->origo, &via, &linea));
            CREDO_VERUM (linea > ZEPHYRUM);
            CREDO_VERUM (chorda_aequalis_literis(via, "probatio.c"));
            /* origo alienum -> FALSUM */
            CREDO_FALSUM (medulla_lineam_quaerere(lineae,
                (constans structura SilvaNodus*)(constans vacuum*)
                    &via, NIHIL, NIHIL));
        }
    }
}


/* ==================================================
 * PROBARE: limina vocationum (M5 B4) - typi argumentorum,
 * argumenta_fixa, signaturae externorum, parametra aggregata
 * ================================================== */

interior constans MedullaFunctio*
_functionem_invenire (
    constans MedullaModulus* modulus,
         constans character* titulus)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(modulus->functiones); i++)
    {
        MedullaFunctio** functio = (MedullaFunctio**)xar_obtinere(
            modulus->functiones, i);

        si (chorda_aequalis_literis((*functio)->titulus, titulus))
        {
            redde *functio;
        }
    }
    redde NIHIL;
}

interior constans MedullaSignatura*
_signaturam_invenire (
    constans MedullaModulus* modulus,
         constans character* titulus)
{
    i32 i;

    per (i = ZEPHYRUM; i < xar_numerus(modulus->symbola); i++)
    {
        constans MedullaSymbolum* symbolum =
            medulla_symbolum_obtinere(modulus, (s32)i);

        si (   chorda_aequalis_literis(symbolum->titulus, titulus)
            && symbolum->signatura >= ZEPHYRUM)
        {
            redde (constans MedullaSignatura*)xar_obtinere(
                modulus->signaturae, (i32)symbolum->signatura);
        }
    }
    redde NIHIL;
}

/* vocatio n-ta (0-basis) functionis, ordine canonico */
interior constans MedullaInstructio*
_vocationem_invenire (
    constans MedullaFunctio* functio,
                        i32  n)
{
    i32 b;
    i32 visae = ZEPHYRUM;

    per (b = ZEPHYRUM; b < xar_numerus(functio->blocci); b++)
    {
        constans MedullaBloccus* bloccus = medulla_bloccum_obtinere(
            functio, (s32)b);
        i32 k;

        per (k = ZEPHYRUM; k < xar_numerus(bloccus->instructiones);
             k++)
        {
            constans MedullaInstructio* instructio =
                (constans MedullaInstructio*)xar_obtinere(
                    bloccus->instructiones, k);

            si (instructio->op == (s32)MEDULLA_OP_VOCARE)
            {
                si (visae == n)
                {
                    redde instructio;
                }
                visae++;
            }
        }
    }
    redde NIHIL;
}

interior constans MedullaTypusLiminis*
_typum_argumenti (
       constans MedullaFunctio* functio,
    constans MedullaInstructio* instructio,
                           i32  k)
{
    redde (constans MedullaTypusLiminis*)xar_obtinere(
        functio->operanda_typi, (i32)instructio->extra_index + k);
}

interior constans MedullaTypusLiminis*
_limen_signaturae (
    constans MedullaSignatura* signatura,
                          i32  k)
{
    redde (constans MedullaTypusLiminis*)xar_obtinere(
        signatura->parametra, k);
}

interior vacuum
_limina_probare (
    CredoContextus* c)
{
          Piscina* piscina         = c->piscina;
     SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;
           chorda  fons;
    MedullaModulus* modulus;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    fons = _plagulam_legere(piscina,
        "officina/probationes/fixa/aggregata.c");
    modulus = _demittere(piscina, piscina_silvae, fons,
        "aggregata.c");
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde;
    }
    /* $voca: externa(n + 1, 2.5) + scribens(2, n, 7L) */
    {
        constans MedullaFunctio* voca = _functionem_invenire(modulus,
            "voca");
        constans MedullaInstructio* externa;
        constans MedullaInstructio* scribens;

        CREDO_NON_NIHIL ((constans vacuum*)voca);
        si (voca == NIHIL)
        {
            redde;
        }
        externa   = _vocationem_invenire(voca, ZEPHYRUM);
        scribens  = _vocationem_invenire(voca, I);
        CREDO_NON_NIHIL ((constans vacuum*)externa);
        CREDO_NON_NIHIL ((constans vacuum*)scribens);
        si (externa == NIHIL || scribens == NIHIL)
        {
            redde;
        }
        CREDO_AEQUALIS_S32 (externa->argumenta_fixa, -I);
        CREDO_AEQUALIS_S32 (scribens->argumenta_fixa, I);
        CREDO_AEQUALIS_S32 (_typum_argumenti(voca, externa,
            ZEPHYRUM)->typus, MEDULLA_TYPUS_S32);
        CREDO_AEQUALIS_S32 (_typum_argumenti(voca, externa, I)->typus,
            MEDULLA_TYPUS_F64);
        /* variadica: typi promoti (7L = s64) */
        CREDO_AEQUALIS_S32 (_typum_argumenti(voca, scribens,
            II)->typus, MEDULLA_TYPUS_S64);
    }
    /* $facere declarata solum: signatura (r8, s32, s32) -> vacuum */
    {
        constans MedullaSignatura* facere = _signaturam_invenire(
            modulus, "facere");

        CREDO_NON_NIHIL ((constans vacuum*)facere);
        si (facere == NIHIL)
        {
            redde;
        }
        CREDO_AEQUALIS_S32 (facere->typus_reditus,
            MEDULLA_TYPUS_NIHIL);
        CREDO_FALSUM (facere->est_variadica);
        CREDO_AEQUALIS_I32 (xar_numerus(facere->parametra), III);
        CREDO_VERUM (_limen_signaturae(facere, ZEPHYRUM)->est_reditus);
        CREDO_AEQUALIS_I32 (_limen_signaturae(facere,
            ZEPHYRUM)->magnitudo_octetorum, VIII);
        CREDO_AEQUALIS_S32 (_limen_signaturae(facere, I)->typus,
            MEDULLA_TYPUS_S32);
        CREDO_AEQUALIS_S32 (_limen_signaturae(facere, II)->typus,
            MEDULLA_TYPUS_S32);
    }
    /* $duplicare: %reditus + aggregatum valore a8 */
    {
        constans MedullaFunctio* duplicare = _functionem_invenire(
            modulus, "duplicare");
        constans MedullaParametrum* p0;
        constans MedullaParametrum* p1;

        CREDO_NON_NIHIL ((constans vacuum*)duplicare);
        si (duplicare == NIHIL)
        {
            redde;
        }
        p0 = (constans MedullaParametrum*)xar_obtinere(
            duplicare->parametra, ZEPHYRUM);
        p1 = (constans MedullaParametrum*)xar_obtinere(
            duplicare->parametra, I);
        CREDO_VERUM (p0->limen.est_reditus);
        CREDO_AEQUALIS_S32 (p1->limen.typus, MEDULLA_TYPUS_AGGREGATUM);
        CREDO_AEQUALIS_I32 (p1->limen.magnitudo_octetorum, VIII);
        CREDO_FALSUM (p1->limen.est_reditus);
    }
}

/* HFA (AAPCS64): 1-4 membra eiusdem typi fluitantis; aliter aN */
interior vacuum
_hfa_probare (
    CredoContextus* c)
{
               Piscina* piscina         = c->piscina;
          SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;
    constans character* fons_literis =
        "struct V { double x, y; };\n"
        "struct Q { float a[3]; float b; };\n"
        "struct T { long a, b, c; };\n"
        "struct M { double d; float f; };\n"
        "struct V f(struct V v);\n"
        "long g(struct T t, struct Q q, struct M m);\n"
        "double h(void)\n"
        "{\n"
        "    struct V v; struct T t; struct Q q; struct M m;\n"
        "    v.x = 1.0; v.y = 2.0; t.a = 1; t.b = 2; t.c = 3;\n"
        "    return f(v).x + (double)g(t, q, m);\n"
        "}\n";
    MedullaModulus* modulus;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    modulus = _demittere(piscina, piscina_silvae, _ch(fons_literis),
        "hfa.c");
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde;
    }
    {
        constans MedullaSignatura* f = _signaturam_invenire(modulus,
            "f");
        constans MedullaSignatura* g = _signaturam_invenire(modulus,
            "g");

        CREDO_NON_NIHIL ((constans vacuum*)f);
        CREDO_NON_NIHIL ((constans vacuum*)g);
        si (f == NIHIL || g == NIHIL)
        {
            redde;
        }
        /* f: (rh2xf64, h2xf64) -> vacuum */
        CREDO_AEQUALIS_I32 (xar_numerus(f->parametra), II);
        CREDO_VERUM (_limen_signaturae(f, ZEPHYRUM)->est_reditus);
        CREDO_AEQUALIS_S32 (_limen_signaturae(f, ZEPHYRUM)->hfa_typus,
            MEDULLA_TYPUS_F64);
        CREDO_AEQUALIS_S32 (_limen_signaturae(f, I)->hfa_typus,
            MEDULLA_TYPUS_F64);
        CREDO_AEQUALIS_I32 (_limen_signaturae(f,
            I)->magnitudo_octetorum, XVI);
        /* g: (a24, h4xf32, a16) -> s64 */
        CREDO_AEQUALIS_S32 (g->typus_reditus, MEDULLA_TYPUS_S64);
        CREDO_AEQUALIS_S32 (_limen_signaturae(g, ZEPHYRUM)->typus,
            MEDULLA_TYPUS_AGGREGATUM);
        CREDO_AEQUALIS_I32 (_limen_signaturae(g,
            ZEPHYRUM)->magnitudo_octetorum, XXIV);
        CREDO_AEQUALIS_S32 (_limen_signaturae(g, ZEPHYRUM)->hfa_typus,
            MEDULLA_TYPUS_NIHIL);
        CREDO_AEQUALIS_S32 (_limen_signaturae(g, I)->hfa_typus,
            MEDULLA_TYPUS_F32);
        CREDO_AEQUALIS_I32 (_limen_signaturae(g,
            I)->magnitudo_octetorum, XVI);
        /* membra mixta (f64 + f32) -> non HFA */
        CREDO_AEQUALIS_S32 (_limen_signaturae(g, II)->hfa_typus,
            MEDULLA_TYPUS_NIHIL);
        CREDO_AEQUALIS_I32 (_limen_signaturae(g,
            II)->magnitudo_octetorum, XVI);
    }
    /* vocatio f(v): argumenta typata eadem ac signatura */
    {
        constans MedullaFunctio* h = _functionem_invenire(modulus,
            "h");
        constans MedullaInstructio* vocatio_f;

        CREDO_NON_NIHIL ((constans vacuum*)h);
        si (h == NIHIL)
        {
            redde;
        }
        vocatio_f = _vocationem_invenire(h, ZEPHYRUM);
        CREDO_NON_NIHIL ((constans vacuum*)vocatio_f);
        si (vocatio_f == NIHIL)
        {
            redde;
        }
        CREDO_VERUM (_typum_argumenti(h, vocatio_f,
            ZEPHYRUM)->est_reditus);
        CREDO_AEQUALIS_S32 (_typum_argumenti(h, vocatio_f,
            I)->hfa_typus, MEDULLA_TYPUS_F64);
    }
}


/* ==================================================
 * PROBARE: conditio fluitans (M5 E15) - ramus legit verbum
 * integrum; -0.0 bitis non nullis falsum est in C, ergo demissio
 * 'inaequalis.fT x, 0.0' ante ramum emittit (si, dum, ternarius,
 * &&). Demissum et in machinula curritum: omnes -> 42.
 * ================================================== */

interior s64
_currere_demissum (
               Piscina* piscina,
        MedullaModulus* modulus,
    constans character* functio)
{
       Regio* regio    = regio_generare(piscina);
     Conexio* conexio  = conexio_creare(piscina, regio);
    Machinula* machinula;
    MachinulaExitus exitus;

    si (   !conexio_modulum_addere(conexio, modulus)
        || !conexio_nectere(conexio))
    {
        regio_destruere(regio);
        redde -I;
    }
    machinula = machinula_creare(piscina, conexio, regio);
    si (machinula == NIHIL)
    {
        regio_destruere(regio);
        redde -I;
    }
    exitus = machinula_currere(machinula, _ch(functio));
    regio_destruere(regio);
    si (exitus.genus != MACHINULA_BENE)
    {
        redde -II;
    }
    redde exitus.codex;
}

interior vacuum
_ramum_fluitantem_probare (
    CredoContextus* c)
{
               Piscina* piscina         = c->piscina;
          SilvaPiscina* piscina_silvae  = (SilvaPiscina*)c->datum;
    constans character* fons_literis =
        "int si_negativum(void)\n"
        "{\n"
        "    double d = -0.0;\n"
        "    if (d)\n"
        "        return 1;\n"
        "    return 42;\n"
        "}\n"
        "int ternarius(void)\n"
        "{\n"
        "    float f = -0.0f;\n"
        "    return f ? 1 : 42;\n"
        "}\n"
        "int ansa(void)\n"
        "{\n"
        "    double x = 3.0;\n"
        "    int n = 0;\n"
        "    while (x)\n"
        "    {\n"
        "        x = x - 1.0;\n"
        "        n = n + 14;\n"
        "    }\n"
        "    return n;\n"
        "}\n"
        "int coniunctio(void)\n"
        "{\n"
        "    double a = 0.25;\n"
        "    double z = -0.0;\n"
        "    if (a && z)\n"
        "        return 1;\n"
        "    return 42;\n"
        "}\n";
    MedullaModulus* modulus;
    chorda textus;

    si (piscina_silvae == NIHIL)
    {
        redde;   /* sine assertione: sectio VACUA, suita FRACTA */
    }
    modulus = _demittere(piscina, piscina_silvae, _ch(fons_literis),
        "ramus_fluitans.c");
    CREDO_NON_NIHIL (modulus);
    si (modulus == NIHIL)
    {
        redde;
    }
    textus = medulla_textum_scribere(piscina, modulus);
    CREDO_VERUM (chorda_continet(textus, _ch("inaequalis.f64")));
    CREDO_VERUM (chorda_continet(textus, _ch("inaequalis.f32")));
    CREDO_VERUM (_currere_demissum(piscina, modulus, "si_negativum")
        == (s64)XLII);
    CREDO_VERUM (_currere_demissum(piscina, modulus, "ternarius")
        == (s64)XLII);
    CREDO_VERUM (_currere_demissum(piscina, modulus, "ansa")
        == (s64)XLII);
    CREDO_VERUM (_currere_demissum(piscina, modulus, "coniunctio")
        == (s64)XLII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "demissionem: officina/probationes/fixa/scalaria.c",
        _scalaria_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/fluxus.c",
        _fluxum_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/aggregata.c",
        _aggregata_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/statica.c",
        _statica_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/magnitudines.c",
        _magnitudines_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/constantes.c",
        _constantes_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/descriptores.c",
        _descriptores_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/libc_altera.c",
        _aedificata_altera_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/descriptores.c (variante Linux)",
        _descriptores_linux_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/libc_altera.c (variante Linux)",
        _aedificata_altera_linux_probare, _silvam_parare,
            _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/ordinatio.c",
        _ordinationem_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: officina/probationes/fixa/inscriptiones.c",
        _inscriptiones_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "demissionem: fixa/scalaria.c (forma Windows)",
        _scalaria_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/aggregata.c (forma Windows)",
        _aggregata_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/statica.c (forma Windows)",
        _statica_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/magnitudines.c (forma Windows)",
        _magnitudines_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/ordinatio.c (forma Windows)",
        _ordinatio_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "demissionem: fixa/inscriptiones.c (forma Windows)",
        _inscriptiones_windows_probare, _silvam_parare, _silvam_purgare,
            NIHIL,
        NIHIL },
    { "imago manca exportata", _mancum_patens_probare,
        _silvam_parare, _silvam_purgare, NIHIL, NIHIL },
    { "imago statica incompleta", _imaginem_mancam_probare,
        _silvam_parare, _silvam_purgare, NIHIL, NIHIL },
    { "lexicon officinae", _lexicon_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "structuram (duplum)", _structuram_probare, _silvam_parare,
        _silvam_purgare, NIHIL, NIHIL },
    { "distillationem linearum", _distillationem_probare,
        _silvam_parare, _silvam_purgare, NIHIL, NIHIL },
    { "limina", _limina_probare, _silvam_parare, _silvam_purgare,
        NIHIL, NIHIL },
    { "hfa", _hfa_probare, _silvam_parare, _silvam_purgare, NIHIL,
        NIHIL },
    { "ramus -0.0", _ramum_fluitantem_probare, _silvam_parare,
        _silvam_purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_demissio", SECTIONES);
}
