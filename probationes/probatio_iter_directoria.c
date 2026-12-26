/* probatio_iter_directoria.c - Probationes Iterationis Directoriorum */
#include "postulata_posix.h"
#include "latina.h"
#include "iter_directoria.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "lectiones.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

/* mtime cum nanosecundis: nomen membri inter systemata differt (vide
 * lib/iter_directoria.c, ubi ratio custodiae Linux scribitur) */
#ifdef __linux__
#define _MTIME_SECUNDAE(st) ((s64)(st).st_mtim.tv_sec)
#define _MTIME_NANO(st)     ((s64)(st).st_mtim.tv_nsec)
#else
#define _MTIME_SECUNDAE(st) ((s64)(st).st_mtimespec.tv_sec)
#define _MTIME_NANO(st)     ((s64)(st).st_mtimespec.tv_nsec)
#endif

/* Via in area SUITAE (c->suita; in parare_suitae c->datum): cursus duo
 * simul (sessiones, arbores duae) structuram alterius non tangunt */
interior constans character*
_in_suita (
         CredoContextus* c,
     constans character* titulus)
{
    constans character* radix = (constans character*)
        (c->suita != NIHIL ? c->suita : c->datum);

    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(radix,
        c->piscina), chorda_ex_literis(titulus, c->piscina),
        c->piscina), c->piscina);
}

/* Directorium temporarium pro probationibus */
#define VIA_PROBATIONIS _in_suita(c, "")

/* Mandatum crustae intra directorium probationis */
interior vacuum
_iubere (
         CredoContextus* c,
     constans character* mandatum)
{
    character linea[MMXLVIII];

    CREDO_NECESSE(strlen(VIA_PROBATIONIS) + strlen(mandatum) + XVI
        < magnitudo(linea));
    sprintf(linea, "cd '%s' && %s", VIA_PROBATIONIS, mandatum);
    (vacuum)system(linea);
}

/* Contextus pro ambulatore */
nomen structura {
    i32 numerus_filorum;
    i32 numerus_directoriorum;
    i32 numerus_totalis;
} AmbulatorContextus;


/* ==================================================
 * Functiones Auxiliares
 * ================================================== */

/* Creare structuram directorii pro probationibus */
hic_manens vacuum
_creare_structuram_probationis (
    CredoContextus* c)
{
    /* Creare directorium principale */
    c->datum = chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        credo_area(c), c->piscina), chorda_ex_literis("/arbor",
        c->piscina), c->piscina), c->piscina);
    CREDO_NECESSE(filum_directorium_creare_cum_parentibus(
        VIA_PROBATIONIS));
    _iubere(c, "mkdir -p sub1");
    _iubere(c, "mkdir -p sub2");
    _iubere(c, "mkdir -p sub1/deep");
    _iubere(c, "mkdir -p .hidden_dir");

    /* Creare fila */
    _iubere(c, "echo 'content1' > file1.txt");
    _iubere(c, "echo 'content2' > file2.txt");
    _iubere(c, "echo 'markdown' > readme.md");
    _iubere(c, "echo 'sub file' > sub1/subfile.txt");
    _iubere(c, "echo 'deep file' > sub1/deep/deepfile.txt");
    _iubere(c, "echo 'hidden' > .hidden_file");
    _iubere(c, "echo 'hidden sub' > .hidden_dir/inside.txt");
}

/* Callback pro ambulatore - numerare introitus */
hic_manens s32
_callback_numerare (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
    AmbulatorContextus* ctx = (AmbulatorContextus*)contextus;

    (vacuum)via_plena; /* Non usus */

    ctx->numerus_totalis++;

    si (introitus->genus == INTROITUS_FILUM)
    {
        ctx->numerus_filorum++;
    } alioquin si (introitus->genus == INTROITUS_DIRECTORIUM)
    {
        ctx->numerus_directoriorum++;
    }

    redde 0; /* Perge */
}

/* Callback pro terminatione praematura */
hic_manens s32
_callback_terminare_post_tres (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
    i32* numerus = (i32*)contextus;

    (vacuum)via_plena;
    (vacuum)introitus;

    (*numerus)++;

    si (*numerus >= III)
    {
        redde I; /* Termina */
    }

    redde 0; /* Perge */
}


/* Callback: subarborem directorii nominati praetermittit et vias
 * visas colligit (catena una, viae per '\n' separatae) */
nomen structura {
    constans character* praetermittendum;  /* titulus (NIHIL: nihil) */
                   b32  etiam_fila;        /* PRAETERMITTE pro filis */
             character  visa[IV * MXXIV];
                   i32  numerus;
} PraetermissioContextus;

hic_manens s32
_callback_praetermittere (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
    PraetermissioContextus* ctx  = (PraetermissioContextus*)contextus;
            memoriae_index  l    = strlen(ctx->visa);

    si (l + via_plena.mensura + II < magnitudo(ctx->visa))
    {
        memcpy(ctx->visa + l, via_plena.datum, via_plena.mensura);
        ctx->visa[l + via_plena.mensura]      = '\n';
        ctx->visa[l + via_plena.mensura + I]  = '\0';
    }
    ctx->numerus++;
    si (   introitus->genus      == INTROITUS_DIRECTORIUM
        && ctx->praetermittendum != NIHIL
        && chorda_aequalis_literis(introitus->titulus,
               ctx->praetermittendum))
    {
        redde DIRECTORIUM_AMBULATOR_PRAETERMITTE;
    }
    si (ctx->etiam_fila && introitus->genus == INTROITUS_FILUM)
    {
        redde DIRECTORIUM_AMBULATOR_PRAETERMITTE;
    }
    redde DIRECTORIUM_AMBULATOR_PERGE;
}


/* ==================================================
 * Probationes
 * ================================================== */


    /* ==================================================
     * Probare: Iteratio Simplex
     * ================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         DirectoriumIterator* iter;
        DirectoriumIntroitus* e;
                         i32  numerus;

        iter = directorium_iterator_aperire(VIA_PROBATIONIS, piscina);
        CREDO_NON_NIHIL(iter);

        numerus = 0;
        dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
        {
            numerus++;
            CREDO_CHORDA_NON_VACUA(e->titulus);
        }

        /* Debet esse: file1.txt, file2.txt, readme.md, sub1, sub2,
           .hidden_file, .hidden_dir = 7 introitus */
        CREDO_AEQUALIS_I32(numerus, VII);

        directorium_iterator_claudere(iter);
    }
}


    /* ==================================================
     * Probare: Directorium Non Existens
     * ================================================== */

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        DirectoriumIterator* iter;

        iter = directorium_iterator_aperire("/non/existens/via",
            piscina);
        CREDO_NIHIL(iter);
    }
}


    /* ==================================================
     * Probare: Genera Introituum
     * ================================================== */

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         DirectoriumIterator* iter;
        DirectoriumIntroitus* e;
                         i32  fila;
                         i32  directoria;

        iter = directorium_iterator_aperire(VIA_PROBATIONIS, piscina);
        CREDO_NON_NIHIL(iter);

        fila        = 0;
        directoria  = 0;

        dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
        {
            si (e->genus == INTROITUS_FILUM)
            {
                fila++;
            } alioquin si (e->genus == INTROITUS_DIRECTORIUM)
            {
                directoria++;
            }
        }

        /* 4 fila: file1.txt, file2.txt, readme.md, .hidden_file */
        CREDO_AEQUALIS_I32(fila, IV);

        /* 3 directoria: sub1, sub2, .hidden_dir */
        CREDO_AEQUALIS_I32(directoria, III);

        directorium_iterator_claudere(iter);
    }
}


    /* ==================================================
     * Probare: Mensura Fili
     * ================================================== */

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
         DirectoriumIterator* iter;
        DirectoriumIntroitus* e;
                         b32  inventum;

        iter = directorium_iterator_aperire(VIA_PROBATIONIS, piscina);
        CREDO_NON_NIHIL(iter);

        inventum = FALSUM;
        dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
        {
            si (chorda_aequalis_literis(e->titulus, "file1.txt"))
            {
                /* "content1\n" = 9 bytes */
                CREDO_AEQUALIS_I32((i32)e->mensura, IX);
                inventum = VERUM;
            }
        }

        CREDO_VERUM(inventum);
        directorium_iterator_claudere(iter);
    }
}


    /* ==================================================
     * Probare: Pattern Matching - *
     * ================================================== */

interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        chorda titulus;
        chorda exemplar;

        titulus = chorda_ex_literis("file.txt", piscina);

        exemplar = chorda_ex_literis("*.txt", piscina);
        CREDO_VERUM(directorium_titulus_congruit(titulus, exemplar));

        exemplar = chorda_ex_literis("*.md", piscina);
        CREDO_FALSUM(directorium_titulus_congruit(titulus, exemplar));

        exemplar = chorda_ex_literis("file.*", piscina);
        CREDO_VERUM(directorium_titulus_congruit(titulus, exemplar));

        exemplar = chorda_ex_literis("*", piscina);
        CREDO_VERUM(directorium_titulus_congruit(titulus, exemplar));
    }
}


    /* ==================================================
     * Probare: Pattern Matching - ?
     * ================================================== */

interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        chorda titulus;
        chorda exemplar;

        titulus = chorda_ex_literis("file.txt", piscina);

        exemplar = chorda_ex_literis("file.???", piscina);
        CREDO_VERUM(directorium_titulus_congruit(titulus, exemplar));

        exemplar = chorda_ex_literis("????.txt", piscina);
        CREDO_VERUM(directorium_titulus_congruit(titulus, exemplar));

        exemplar = chorda_ex_literis("???.txt", piscina);
        CREDO_FALSUM(directorium_titulus_congruit(titulus, exemplar));
    }
}


    /* ==================================================
     * Probare: Pattern Matching - Vacua
     * ================================================== */

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        chorda titulus;
        chorda exemplar_vacua;

        titulus = chorda_ex_literis("anything.txt", piscina);
        exemplar_vacua.datum = NIHIL;
        exemplar_vacua.mensura = 0;

        /* Exemplar vacua congruit cum omnibus */
        CREDO_VERUM(directorium_titulus_congruit(titulus,
            exemplar_vacua));
    }
}


    /* ==================================================
     * Probare: directorium_existit
     * ================================================== */

interior vacuum
_sectio_octava (
    CredoContextus* c)
{
    (vacuum)c;
    {
        CREDO_VERUM(directorium_existit(VIA_PROBATIONIS));
        CREDO_VERUM(directorium_existit(_in_suita(c, "/sub1")));
        CREDO_FALSUM(directorium_existit(_in_suita(c, "/file1.txt")));
        CREDO_FALSUM(directorium_existit("/non/existens"));
    }
}


    /* ==================================================
     * Probare: Ambulator Simplex
     * ================================================== */

interior vacuum
_sectio_nona (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        AmbulatorContextus ctx;
                       s32 fructus;

        ctx.numerus_filorum        = 0;
        ctx.numerus_directoriorum  = 0;
        ctx.numerus_totalis        = 0;

        fructus = directorium_ambulare(
            VIA_PROBATIONIS,
            NIHIL,  /* Nullum filtrum */
            _callback_numerare,
            &ctx,
            piscina
            );

        CREDO_AEQUALIS_S32(fructus, 0);

        /* Totalis cum recursione (includendo occultos):
           7 introitus in radice + 1 in sub1 + 1 in sub1/deep + 1 in .hidden_dir = 10 */
        CREDO_MAIOR_I32(ctx.numerus_totalis, VIII);
    }
}


    /* ==================================================
     * Probare: Ambulator cum Filtro - Sine Occultis
     * ================================================== */

interior vacuum
_sectio_decima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        AmbulatorContextus ctx;
        DirectoriumFiltrum filtrum;
                       s32 fructus;

        ctx.numerus_filorum        = 0;
        ctx.numerus_directoriorum  = 0;
        ctx.numerus_totalis        = 0;

        filtrum                     = directorium_filtrum_omnia();
        filtrum.includere_occultos  = FALSUM;

        fructus = directorium_ambulare(
            VIA_PROBATIONIS,
            &filtrum,
            _callback_numerare,
            &ctx,
            piscina
            );

        CREDO_AEQUALIS_S32(fructus, 0);

        /* Sine occultis: file1.txt, file2.txt, readme.md, sub1, sub2,
           subfile.txt, deep, deepfile.txt = 8 */
        CREDO_AEQUALIS_I32(ctx.numerus_totalis, VIII);
    }
}


    /* ==================================================
     * Probare: Ambulator cum Filtro - Pattern
     * ================================================== */

interior vacuum
_sectio_decima_prima (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        AmbulatorContextus ctx;
        DirectoriumFiltrum filtrum;
                       s32 fructus;

        ctx.numerus_filorum        = 0;
        ctx.numerus_directoriorum  = 0;
        ctx.numerus_totalis        = 0;

        filtrum = directorium_filtrum_omnia();
        filtrum.exemplar = chorda_ex_literis("*.txt", piscina);
        filtrum.includere_occultos = FALSUM;

        fructus = directorium_ambulare(
            VIA_PROBATIONIS,
            &filtrum,
            _callback_numerare,
            &ctx,
            piscina
            );

        CREDO_AEQUALIS_S32(fructus, 0);

        /* .txt files sine occultis + directoria:
           file1.txt, file2.txt, subfile.txt, deepfile.txt + sub1, sub2, deep = 7 */
        CREDO_AEQUALIS_I32(ctx.numerus_totalis, VII);
    }
}


    /* ==================================================
     * Probare: Ambulator - Terminatio Praematura
     * ================================================== */

interior vacuum
_sectio_decima_secunda (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        i32 numerus;
        s32 fructus;

        numerus = 0;

        fructus = directorium_ambulare(
            VIA_PROBATIONIS,
            NIHIL,
            _callback_terminare_post_tres,
            &numerus,
            piscina
            );

        /* Callback reddit non-0 post 3 */
        CREDO_AEQUALIS_S32(fructus, I);
        CREDO_AEQUALIS_I32(numerus, III);
    }
}


    /* ==================================================
     * Probare: Ambulator - Subarbor Praetermissa
     *
     * Structura: sub1/subfile.txt, sub1/deep/deepfile.txt, sub2,
     * .hidden_dir/inside.txt, fila radicis.
     * ================================================== */

interior vacuum
_sectio_praetermissionis (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    /* sub1 praetermissum: ipsum visum, nihil sub eo; cetera visa;
     * ambulatio 0 reddit (PRAETERMITTE vocanti numquam redditur) */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        ctx.praetermittendum = "sub1";
        fructus = directorium_ambulare(VIA_PROBATIONIS, NIHIL,
            _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_VERUM(strstr(ctx.visa,
            _in_suita(c, "/sub1\n")) != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "sub1/") == NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "deepfile.txt") == NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "/sub2\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "/file1.txt\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, ".hidden_dir/inside.txt\n")
            != NIHIL);
        /* XI introitus toti - III sub sub1 (subfile.txt, deep,
         * deepfile.txt) */
        CREDO_AEQUALIS_I32(ctx.numerus, VIII);
    }
    /* directorium profundius: deep praetermissum, sub1/subfile.txt
     * tamen visum */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        ctx.praetermittendum = "deep";
        fructus = directorium_ambulare(VIA_PROBATIONIS, NIHIL,
            _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_VERUM(strstr(ctx.visa, "sub1/subfile.txt\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "sub1/deep\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "deepfile.txt") == NIHIL);
        CREDO_AEQUALIS_I32(ctx.numerus, X);
    }
    /* PRAETERMITTE pro filo = PERGE: omnia XI visa, ambulatio 0 */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        ctx.etiam_fila = VERUM;
        fructus = directorium_ambulare(VIA_PROBATIONIS, NIHIL,
            _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_AEQUALIS_I32(ctx.numerus, XI);
        CREDO_VERUM(strstr(ctx.visa, "deepfile.txt\n") != NIHIL);
    }
}


    /* ==================================================
     * Probare: Ambulator Fontium
     *
     * Fila .txt structurae: file1.txt, file2.txt, sub1/subfile.txt,
     * sub1/deep/deepfile.txt, .hidden_dir/inside.txt (occultum).
     * ================================================== */

interior vacuum
_sectio_fontium (
    CredoContextus* c)
{
    hic_manens constans character* constans praetermittenda[] = {
        "deep", NIHIL
    };
    Piscina* piscina;

    piscina = c->piscina;
    /* sine indice: IV fila .txt non occulta; directoria et readme.md
     * numquam functioni data */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        fructus = directorium_fontes_ambulare(VIA_PROBATIONIS, ".txt",
            NIHIL, _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_AEQUALIS_I32(ctx.numerus, IV);
        CREDO_VERUM(strstr(ctx.visa, "/file1.txt\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "sub1/subfile.txt\n") != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "sub1/deep/deepfile.txt\n")
            != NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "readme.md") == NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "inside.txt") == NIHIL);
        CREDO_VERUM(strstr(ctx.visa, "sub1\n") == NIHIL);
    }
    /* index: subarbor 'deep' non intratur */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        fructus = directorium_fontes_ambulare(VIA_PROBATIONIS, ".txt",
            praetermittenda, _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_AEQUALIS_I32(ctx.numerus, III);
        CREDO_VERUM(strstr(ctx.visa, "deepfile.txt") == NIHIL);
    }
    /* nexus symbolicus ad directorium non intratur: subfile.txt semel */
    {
        PraetermissioContextus ctx;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        _iubere(c, "ln -s \"$PWD/sub1\" nexus_ad_sub1");
        fructus = directorium_fontes_ambulare(VIA_PROBATIONIS, ".txt",
            NIHIL, _callback_praetermittere, &ctx, piscina);
        _iubere(c, "rm nexus_ad_sub1");
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_AEQUALIS_I32(ctx.numerus, IV);
        CREDO_VERUM(strstr(ctx.visa, "nexus_ad_sub1/") == NIHIL);
    }
    /* suffixum vacuum: omnia fila non occulta (V: + readme.md);
     * terminatio praematura valorem functionis reddit */
    {
        PraetermissioContextus ctx;
                           i32 numerus;
                           s32 fructus;

        memset(&ctx, ZEPHYRUM, magnitudo(ctx));
        fructus = directorium_fontes_ambulare(VIA_PROBATIONIS, NIHIL,
            NIHIL, _callback_praetermittere, &ctx, piscina);
        CREDO_AEQUALIS_S32(fructus, 0);
        CREDO_AEQUALIS_I32(ctx.numerus, V);
        numerus = 0;
        fructus = directorium_fontes_ambulare(VIA_PROBATIONIS, ".txt",
            NIHIL, _callback_terminare_post_tres, &numerus, piscina);
        CREDO_AEQUALIS_S32(fructus, I);
        CREDO_AEQUALIS_I32(numerus, III);
        CREDO_AEQUALIS_S32(directorium_fontes_ambulare(
            _in_suita(c, "/non_est"), ".txt", NIHIL,
            _callback_praetermittere, &ctx, piscina), -I);
    }
}


    /* ==================================================
     * Probare: Ambulator - Profunditas Maxima
     * ================================================== */

interior vacuum
_sectio_decima_tertia (
    CredoContextus* c)
{
    Piscina* piscina;

    piscina = c->piscina;
    {
        AmbulatorContextus ctx;
        DirectoriumFiltrum filtrum;
                       s32 fructus;

        ctx.numerus_filorum        = 0;
        ctx.numerus_directoriorum  = 0;
        ctx.numerus_totalis        = 0;

        filtrum                     = directorium_filtrum_omnia();
        filtrum.profunditas_max     = I; /* Solum primus gradus */
        filtrum.includere_occultos  = FALSUM;

        fructus = directorium_ambulare(
            VIA_PROBATIONIS,
            &filtrum,
            _callback_numerare,
            &ctx,
            piscina
            );

        CREDO_AEQUALIS_S32(fructus, 0);

        /* Cum profunditas 1: radix + sub1, sub2 contents
           file1.txt, file2.txt, readme.md, sub1, sub2, subfile.txt, deep = 7
           (deep est directorium in sub1, non recursimus in illud) */
        CREDO_AEQUALIS_I32(ctx.numerus_totalis, VII);
    }
}


/* ==================================================
 * ENUMERATIO UNO VOCAMINE (2026-10-22): omnis campus introitus contra
 * stat() - genera, nexus (ad filum, ad directorium, fractus), fistula,
 * nomen longum, et MD fila (massa XXXII KiB pluries impletur)
 * ================================================== */

interior vacuum
_sectio_enumerationis (
    CredoContextus* c)
{
                Piscina* piscina = c->piscina;
              character  radix[CCLVI];
              character  mandatum[MXXIV];
              character  via[MXXIV];
    DirectoriumIterator* it;
   DirectoriumIntroitus* in;
                    i32  numerus        = ZEPHYRUM;
                    i32  discrepantiae  = ZEPHYRUM;
                    i32  nexus_visi     = ZEPHYRUM;
                    b32  fractus_visus  = FALSUM;
                    b32  fistula_visa   = FALSUM;
                    b32  longum_visum   = FALSUM;

    sprintf(radix, "/tmp/rhubarb_iter_enumeratio_%d",
        (integer)getpid());
    sprintf(mandatum, "rm -rf %s && mkdir -p %s/sub && cd %s && "
        "echo abc > filum && echo de > sub/intus && "
        "ln -s filum nexus_fili && ln -s sub nexus_dir && "
        "ln -s absens nexus_fractus && mkfifo fistula && "
        ": > %0200d && touch $(seq -f m%%g 1 1500)",
        radix, radix, radix, 7);
    CREDO_AEQUALIS_I32 ((i32)system(mandatum), ZEPHYRUM);

    it = directorium_iterator_aperire(radix, piscina);
    CREDO_NECESSE_NON_NIHIL (it);
    dum ((in = directorium_iterator_proximum(it)) != NIHIL)
    {
        structura stat st;
              integer r;

        numerus++;
        sprintf(via, "%s/%.*s", radix, (integer)in->titulus.mensura,
            (constans character*)in->titulus.datum);
        r = lectiones_stat(via, &st);
        si (r != 0)
        {
            /* solum nexus fractus stat fallit: IGNOTUS, nexus */
            fractus_visus = (b32)(in->genus == INTROITUS_IGNOTUS
                && in->est_nexus && in->mensura == 0
                && in->tempus_ns == 0);
            si (!fractus_visus)
            {
                discrepantiae++;
            }
            perge;
        }
        si (   in->mensura != (memoriae_index)st.st_size
            || in->tempus_ns != _MTIME_SECUNDAE(st)
                * (s64)M * (s64)M * (s64)M
                + _MTIME_NANO(st)
            || in->genus != (S_ISREG(st.st_mode) ? INTROITUS_FILUM
                : S_ISDIR(st.st_mode) ? INTROITUS_DIRECTORIUM
                : INTROITUS_ALIUS))
        {
            discrepantiae++;
        }
        si (in->est_nexus)
        {
            nexus_visi++;
        }
        si (   in->titulus.mensura                       == VII
            && memcmp(in->titulus.datum, "fistula", VII) == 0)
        {
            fistula_visa = (b32)(in->genus == INTROITUS_ALIUS
                && !in->est_nexus);
        }
        si (in->titulus.mensura == CC)
        {
            longum_visum = VERUM;
        }
        /* nexus secutus: ad filum FILUM, ad directorium DIRECTORIUM */
        si (   in->titulus.mensura                        == X
            && memcmp(in->titulus.datum, "nexus_fili", X) == 0)
        {
            CREDO_VERUM (in->est_nexus && in->genus == INTROITUS_FILUM);
        }
        si (   in->titulus.mensura                        == IX
            && memcmp(in->titulus.datum, "nexus_dir", IX) == 0)
        {
            CREDO_VERUM (in->est_nexus
                && in->genus == INTROITUS_DIRECTORIUM);
        }
    }
    directorium_iterator_claudere(it);
    /* filum, sub, III nexus, fistula, nomen longum, MD */
    CREDO_AEQUALIS_I32 (numerus, (i32)(VII + MD));
    CREDO_AEQUALIS_I32 (discrepantiae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (nexus_visi, II);
    CREDO_VERUM (fractus_visus);
    CREDO_VERUM (fistula_visa);
    CREDO_VERUM (longum_visum);
    sprintf(mandatum, "rm -rf %s", radix);
    (vacuum)system(mandatum);
}


    /* ==================================================
     * PROBARE: directorium_titulus_systematis (desideratum …P98RY)
     * ================================================== */

interior vacuum
_sectio_systematis (
    CredoContextus* c)
{
    Piscina* p = c->piscina;

    CREDO_VERUM (directorium_titulus_systematis(
        chorda_ex_literis(".DS_Store", p)));
    /* exacte - nomina vicina domus sunt */
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis(".DS_Store2", p)));
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis("x.DS_Store", p)));
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis("DS_Store", p)));
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis(".DS_Stor", p)));
    /* .git a domo (git) scribitur, non a systemate */
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis(".git", p)));
    CREDO_FALSUM (directorium_titulus_systematis(
        chorda_ex_literis("", p)));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iterationem simplicem", _sectio_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "directorium non existens", _sectio_secunda, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "genera introituum", _sectio_tertia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensuram fili", _sectio_quarta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pattern matching (*)", _sectio_quinta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "pattern matching (?)", _sectio_sexta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "pattern matching (vacua)", _sectio_septima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "directorium_existit", _sectio_octava, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ambulatorem simplicem", _sectio_nona, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ambulatorem sine occultis", _sectio_decima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ambulatorem cum pattern *.txt", _sectio_decima_prima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "terminationem praematuram", _sectio_decima_secunda, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "subarborem praetermissam", _sectio_praetermissionis, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "ambulatorem fontium", _sectio_fontium, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "profunditatem maximam", _sectio_decima_tertia, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "enumerationem uno vocamine", _sectio_enumerationis, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "titulus systematis (.DS_Store)", _sectio_systematis, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("iter_directoria", SECTIONES,
        _creare_structuram_probationis, NIHIL);
}
