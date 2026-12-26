/* silva_amalgama.c - Implementatio machinae amalgamationis
 *
 * Extracta ex principalia/amalgamator.c (Phase 7 Chunk C tesserae):
 * mechanismus solus - manifesta in plagulis principalibus vivunt.
 * Lexatore silvae tokenizat (bootstrap dev-time). PORTA extractionis:
 * silva.c byte-identicum ante et post.
 */
#include "silva_amalgama.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "xar.h"
#include "tabula_dispersa.h"
#include "silva_token.h"
#include "silva_lexema.h"
#include "silva_unitates.h"
#include "lectiones.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA 1024


/* ==================================================
 * Status amalgamatoris
 * ================================================== */

nomen structura {
    Piscina*            piscina;
    ChordaAedificator*  aed;
    constans character* radix;
    Xar*                systematis;  /* chorda - includenda <...> */
    TabulaDispersa*     statica;     /* titulus -> character* (via) */
    b32                 successus;
    constans AmalgamaManifestum* manifestum;
    /* variantes hospitum (vide infra): custos plagulae currentis
     * (NIHIL = sine custode) et includenda systematis sub custode
     * (elementa IncludendumCustoditum) */
    constans character* custos_currens;
                   Xar* systematis_custodita;
} Amalgamator;

nomen structura {
                chorda  titulus;
    constans character* custos;
} IncludendumCustoditum;


/* ==================================================
 * Auxiliares
 * ================================================== */

interior i8*
_plagulam_legere (
               Piscina* piscina,
    constans character* via,
                   i32* mensura_out)
{
    FILE* pl;
    i8* buffer;
    signatus longus mensura;

    pl = lectiones_fopen(via, "rb");
    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    si (fseek(pl, 0L, SEEK_END) != ZEPHYRUM)
    {
        fclose(pl);
        redde NIHIL;
    }
    mensura = ftell(pl);
    si (mensura < 0L)
    {
        fclose(pl);
        redde NIHIL;
    }
    rewind(pl);

    buffer = (i8*)piscina_allocare(piscina,
        (memoriae_index)(mensura + 1L));
    si (buffer == NIHIL)
    {
        fclose(pl);
        redde NIHIL;
    }
    si (   mensura > 0L
        && fread(buffer, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura)
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);
    *mensura_out = (i32)mensura;
    redde buffer;
}

interior character*
_literis_figere (
               Piscina* piscina,
    constans character* literis)
{
    memoriae_index  m      = strlen(literis) + I;
         character* fixum  = (character*)piscina_allocare(piscina, m);

    si (fixum != NIHIL)
    {
        memcpy(fixum, literis, m);
    }
    redde fixum;
}


/* ==================================================
 * Variantes hospitum
 * ================================================== */

/* Bibliotheca cuius corpus per hospitem differt plagulas sorores
 * fert (x_macos.c, x_posix.c ...). Cum manifestum DUAS aut plures
 * sorores nominat, amalgama omnes fert, quamque sub custode
 * praeprocessoris, ut plagula una commissa in omni hospite eadem
 * sit et compilator cuiusque hospitis ramum suum sumat. Soror SOLA
 * (manifestum unius hospitis) sine custode manet - exitus octetim
 * ut olim. Varians 'posix' macro proprium non habet: custos eius
 * negatio sororum specificarum est. */
nomen structura {
    constans character* suffixum;
    constans character* macro;     /* NIHIL = posix (residuum) */
} VariansHospitis;

hic_manens constans VariansHospitis VARIANTES_HOSPITUM[] = {
    { "_macos",   "__APPLE__" },
    { "_linux",   "__linux__" },
    { "_windows", "_WIN32" },
    { "_posix",   NIHIL },
    { NIHIL,      NIHIL }
};

/* index variantis viae (-I = nulla); stirps = via sine suffixo
 * variantis et sine extensione, extensio = cauda a puncto */
interior s32
_variantem_viae (
     constans character*  via,
                    i32*  stirps_mensura,
     constans character** extensio)
{
    constans character* punctum = strrchr(via, '.');
                   i32  corpus;
                   s32  k;

    si (punctum == NIHIL || strchr(punctum, '/') != NIHIL)
    {
        redde -I;
    }
    corpus = (i32)(punctum - via);
    per (k = ZEPHYRUM; VARIANTES_HOSPITUM[k].suffixum != NIHIL; k++)
    {
        i32 m = (i32)strlen(VARIANTES_HOSPITUM[k].suffixum);

        si (   corpus > m
            && memcmp(via + (corpus - m),
                   VARIANTES_HOSPITUM[k].suffixum,
                   (memoriae_index)m) == ZEPHYRUM)
        {
            *stirps_mensura  = corpus - m;
            *extensio        = punctum;
            redde k;
        }
    }
    redde -I;
}

/* macros sororum plagulae 'pl' in ordine uno colligere; reddit
 * numerum sororum (cum et sine macro) */
interior i32
_sorores_colligere (
    constans AmalgamaPlagula*  ordo,
                         i32   numerus,
    constans AmalgamaPlagula*  pl,
                         i32   stirps_mensura,
          constans character*  extensio,
          constans character** macros,
                         i32*  numerus_macrorum)
{
    i32 sorores = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans character* extensio_k  = NIHIL;
                       i32  stirps_k    = ZEPHYRUM;
                       s32  varians_k;

        si (&ordo[k] == pl)
        {
            perge;
        }
        varians_k = _variantem_viae(ordo[k].via, &stirps_k,
            &extensio_k);
        si (   varians_k < ZEPHYRUM || stirps_k != stirps_mensura
            || memcmp(ordo[k].via, pl->via,
                   (memoriae_index)stirps_mensura) != ZEPHYRUM
            || strcmp(extensio_k, extensio) != ZEPHYRUM)
        {
            perge;
        }
        sorores++;
        si (   VARIANTES_HOSPITUM[varians_k].macro != NIHIL
            && *numerus_macrorum < IV)
        {
            macros[*numerus_macrorum] =
                VARIANTES_HOSPITUM[varians_k].macro;
            (*numerus_macrorum)++;
        }
    }
    redde sorores;
}

/* custos plagulae: NIHIL nisi soror variantis in manifesto adest */
interior constans character*
_custodem_derivare (
                 Amalgamator* am,
    constans AmalgamaPlagula* pl)
{
    constans AmalgamaManifestum* manifestum  = am->manifestum;
             constans character* extensio    = NIHIL;
             constans character* macros[IV];
                      character  textus[CCLVI];
                            i32  stirps    = ZEPHYRUM;
                            i32  n_macros  = ZEPHYRUM;
                            i32  sorores   = ZEPHYRUM;
                            s32  varians;
                            i32  k;

    varians = _variantem_viae(pl->via, &stirps, &extensio);
    si (varians < ZEPHYRUM)
    {
        redde NIHIL;
    }
    sorores += _sorores_colligere(manifestum->capita_vendicata,
        manifestum->numerus_capitum_vendicatorum, pl, stirps, extensio,
        macros, &n_macros);
    sorores += _sorores_colligere(manifestum->capita_propria,
        manifestum->numerus_capitum_propriorum, pl, stirps, extensio,
        macros, &n_macros);
    sorores += _sorores_colligere(manifestum->corpora_vendicata,
        manifestum->numerus_corporum_vendicatorum, pl, stirps, extensio,
        macros, &n_macros);
    sorores += _sorores_colligere(manifestum->corpora_propria,
        manifestum->numerus_corporum_propriorum, pl, stirps, extensio,
        macros, &n_macros);
    si (sorores == ZEPHYRUM)
    {
        redde NIHIL;
    }
    si (VARIANTES_HOSPITUM[varians].macro != NIHIL)
    {
        sprintf(textus, "defined(%s)",
            VARIANTES_HOSPITUM[varians].macro);
        redde _literis_figere(am->piscina, textus);
    }
    si (n_macros == ZEPHYRUM)
    {
        redde NIHIL;
    }
    textus[ZEPHYRUM] = '\0';
    per (k = ZEPHYRUM; k < n_macros; k++)
    {
        sprintf(textus + strlen(textus), "%s!defined(%s)",
            k > ZEPHYRUM ? " && " : "", macros[k]);
    }
    redde _literis_figere(am->piscina, textus);
}

interior b32
_chorda_est (
                chorda  c,
    constans character* literis)
{
    si (c.mensura != (i32)strlen(literis))
    {
        redde FALSUM;
    }
    si (c.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    redde (memcmp(c.datum, literis, (memoriae_index)c.mensura)
        == ZEPHYRUM) ? VERUM : FALSUM;
}

interior SilvaToken*
_ad (
    Xar* lexemata,
    i32  i)
{
    redde *(SilvaToken**)xar_obtinere(lexemata, i);
}

interior vacuum
_trivia_emittere (
            Amalgamator* am,
    constans SilvaToken* token,
                    b32  post)
{
    i32 i;
    i32 n;

    n = post ? silva_token_post_numerus(token)
             : silva_token_ante_numerus(token);
    per (i = ZEPHYRUM; i < n; i++)
    {
        chorda_aedificator_appendere_chorda(am->aed,
            (post ? silva_token_post(token, i)
                  : silva_token_ante(token, i))->valor);
    }
}

/* Emittere lexema, renominatum si tabulae congruunt.
 * NB scissurae hic ignorantur (valor mundus emittitur) - laminae
 * intra lexemata in bibliothecis vendicatis non exsistunt, et textus
 * mundus semper compilat. */
interior vacuum
_lexema_emittere (
    Amalgamator* am,
     SilvaToken* t,
            b32  sine_ante)
{
    i32 k;

    si (!sine_ante)
    {
        _trivia_emittere(am, t, FALSUM);
    }

    si (t->genus == SILVA_LEX_IDENTIFICATOR)
    {
        per (k = ZEPHYRUM; k < am->manifestum->numerus_typorum; k++)
        {
            si (_chorda_est(t->valor,
                    am->manifestum->typi_exacti[k].vetus))
            {
                chorda_aedificator_appendere_literis(am->aed,
                    am->manifestum->typi_exacti[k].novum);
                _trivia_emittere(am, t, VERUM);
                redde;
            }
        }
        per (k = ZEPHYRUM; k < am->manifestum->numerus_praefixorum;
             k++)
        {
            i32 m = (i32)strlen(
                am->manifestum->praefixa_functionum[k].vetus);

            si (   t->valor.mensura > m
                && memcmp(t->valor.datum,
                       am->manifestum->praefixa_functionum[k].vetus,
                       (memoriae_index)m) == ZEPHYRUM)
            {
                chorda cauda;

                chorda_aedificator_appendere_literis(am->aed,
                    am->manifestum->praefixa_functionum[k].novum);
                cauda.datum    = t->valor.datum + m;
                cauda.mensura  = t->valor.mensura - m;
                chorda_aedificator_appendere_chorda(am->aed, cauda);
                _trivia_emittere(am, t, VERUM);
                redde;
            }
        }
    }

    chorda_aedificator_appendere_chorda(am->aed, t->valor);
    _trivia_emittere(am, t, VERUM);
}


/* ==================================================
 * Scansio unitatum: MOTA in silva_unitates.{h,c} 2026-08-17
 * (mechanismus communis - differre consumptor alter; porta
 * extractionis = silva.c byte-identicum)
 * ================================================== */

interior b32
_in_indice (
    chorda titulus,
    constans character* constans* index)
{
    i32 k;

    si (titulus.datum == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; index[k] != NIHIL; k++)
    {
        si (_chorda_est(titulus, index[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_in_servandis (
    chorda titulus,
    constans character* constans* servanda)
{
    i32 k;

    si (servanda == NIHIL)
    {
        redde VERUM;
    }
    si (titulus.datum == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; servanda[k] != NIHIL; k++)
    {
        si (_chorda_est(titulus, servanda[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Processio plagulae
 * ================================================== */

interior vacuum
_includendum_systematis_subferre (
    Amalgamator* am,
            Xar* lexemata,
            i32  i,
            i32  lf)
{
    ChordaAedificator* titulus_aed;
               chorda  titulus;
                  i32  j;
                  b32  novum = VERUM;

    si (   i + II                       >= lf
        || _ad(lexemata, i + II)->genus != SILVA_LEX_MINOR)
    {
        redde;  /* "proiectum.h" - cadit sine sublatione */
    }
    titulus_aed = chorda_aedificator_creare(am->piscina, XXXII);
    per (j = i + III; j < lf; j++)
    {
        SilvaToken* u = _ad(lexemata, j);

        si (u->genus == SILVA_LEX_MAIOR)
        {
            frange;
        }
        chorda_aedificator_appendere_chorda(titulus_aed, u->valor);
    }
    titulus = chorda_aedificator_finire(titulus_aed);
    si (am->custos_currens != NIHIL)
    {
        /* plagula sub custode: includendum sub EODEM custode in
         * prooemio emittitur (caput hospitis alieni alibi deest) */
        IncludendumCustoditum* locus;

        per (j = ZEPHYRUM; j < xar_numerus(am->systematis_custodita);
             j++)
        {
            IncludendumCustoditum* c = (IncludendumCustoditum*)
                xar_obtinere(am->systematis_custodita, j);

            si (   c->titulus.mensura == titulus.mensura
                && strcmp(c->custos, am->custos_currens) == ZEPHYRUM
                && (titulus.mensura == ZEPHYRUM
                    || memcmp(c->titulus.datum, titulus.datum,
                           (memoriae_index)titulus.mensura)
                        == ZEPHYRUM))
            {
                redde;
            }
        }
        locus = (IncludendumCustoditum*)xar_addere(
            am->systematis_custodita);
        si (locus != NIHIL)
        {
            locus->titulus  = titulus;
            locus->custos   = am->custos_currens;
        }
        redde;
    }
    per (j = ZEPHYRUM; j < xar_numerus(am->systematis); j++)
    {
        chorda* c = (chorda*)xar_obtinere(am->systematis, j);

        si (   c->mensura == titulus.mensura
            && (titulus.mensura == ZEPHYRUM
                || memcmp(c->datum, titulus.datum,
                       (memoriae_index)c->mensura) == ZEPHYRUM))
        {
            novum = FALSUM;
            frange;
        }
    }
    si (novum)
    {
        chorda* locus = (chorda*)xar_addere(am->systematis);

        si (locus != NIHIL)
        {
            *locus = titulus;
        }
    }
}

/* CONDICIO _WIN32 CIRCA INCLUDENDUM (officina M6 II.5). Includendum
 * systematis in prooemium tollitur, et olim condicio circa id
 * PERIBAT: <unistd.h> sub '#ifndef _WIN32' plagulae communis nudum
 * in prooemio stabat et compilatorem Windows frangebat (et caput
 * Windows sub '#ifdef _WIN32' compilatorem Mac, 2026-12-09). Nunc
 * condicio de _WIN32 SOLO sequitur includendum in prooemium, eodem
 * custode quo variantes hospitum. Condiciones aliae (ut olim) non
 * servantur. Formae agnitae: ifdef / ifndef _WIN32, if defined(_WIN32),
 * if !defined(_WIN32), cum else; elif condicionem ignotam facit. */
#define CONDICIO_NEUTRA        0
#define CONDICIO_WINDOWS       1
#define CONDICIO_NON_WINDOWS   2
#define CONDICIONES_MAXIMAE    LXIV

hic_manens constans character CUSTOS_WINDOWS[]      = "defined(_WIN32)";
hic_manens constans character CUSTOS_NON_WINDOWS[]  =
    "!defined(_WIN32)";

/* textus directivae post verbum eius, sine spatiis (maxime LXIII) */
interior vacuum
_directivae_textum_colligere (
          Xar* lexemata,
          i32  ab,
          i32  lf,
    character* textus)
{
    i32 longitudo = ZEPHYRUM;
    i32 j;

    per (j = ab; j < lf; j++)
    {
        SilvaToken* u = _ad(lexemata, j);
               i32  k;

        per (k = ZEPHYRUM; k < u->valor.mensura && longitudo < LXIII;
             k++)
        {
            textus[longitudo++] = (character)u->valor.datum[k];
        }
    }
    textus[longitudo] = '\0';
}

/* directiva condicionalis acervum condicionum movet; aliae nihil */
interior vacuum
_condicionem_sequi (
     Xar* lexemata,
     i32  i,
     i32  lf,
     s32* acervus,
     s32* altitudo)
{
    SilvaToken* verbum;
     character  textus[LXIV];
           s32  nova = CONDICIO_NEUTRA;

    si (i + I >= lf)
    {
        redde;
    }
    verbum = _ad(lexemata, i + I);
    _directivae_textum_colligere(lexemata, i + II, lf, textus);

    si (_chorda_est(verbum->valor, "endif"))
    {
        si (*altitudo > ZEPHYRUM)
        {
            *altitudo -= I;
        }
        redde;
    }
    si (_chorda_est(verbum->valor, "else"))
    {
        si (*altitudo > ZEPHYRUM && *altitudo <= CONDICIONES_MAXIMAE)
        {
            s32* summa = &acervus[*altitudo - I];

            si (*summa == CONDICIO_WINDOWS)
            {
                *summa = CONDICIO_NON_WINDOWS;
            }
            alioquin si (*summa == CONDICIO_NON_WINDOWS)
            {
                *summa = CONDICIO_WINDOWS;
            }
        }
        redde;
    }
    si (_chorda_est(verbum->valor, "elif"))
    {
        si (*altitudo > ZEPHYRUM && *altitudo <= CONDICIONES_MAXIMAE)
        {
            acervus[*altitudo - I] = CONDICIO_NEUTRA;
        }
        redde;
    }
    si (_chorda_est(verbum->valor, "ifdef"))
    {
        si (strcmp(textus, "_WIN32") == ZEPHYRUM)
        {
            nova = CONDICIO_WINDOWS;
        }
    }
    alioquin si (_chorda_est(verbum->valor, "ifndef"))
    {
        si (strcmp(textus, "_WIN32") == ZEPHYRUM)
        {
            nova = CONDICIO_NON_WINDOWS;
        }
    }
    alioquin si (_chorda_est(verbum->valor, "if"))
    {
        si (   strcmp(textus, "defined(_WIN32)") == ZEPHYRUM
            || strcmp(textus, "defined_WIN32")   == ZEPHYRUM)
        {
            nova = CONDICIO_WINDOWS;
        }
        alioquin si (   strcmp(textus, "!defined(_WIN32)") == ZEPHYRUM
                     || strcmp(textus, "!defined_WIN32")   == ZEPHYRUM)
        {
            nova = CONDICIO_NON_WINDOWS;
        }
    }
    alioquin
    {
        redde;   /* define, undef, include, pragma ... */
    }
    si (*altitudo < CONDICIONES_MAXIMAE)
    {
        acervus[*altitudo] = nova;
    }
    *altitudo += I;
}

/* custos condicionis intimae de _WIN32 (NIHIL = nulla) */
interior constans character*
_custos_condicionis (
    constans s32* acervus,
             s32  altitudo)
{
    s32 k;

    si (altitudo > CONDICIONES_MAXIMAE)
    {
        altitudo = CONDICIONES_MAXIMAE;
    }
    per (k = altitudo - I; k >= ZEPHYRUM; k--)
    {
        si (acervus[k] == CONDICIO_WINDOWS)
        {
            redde CUSTOS_WINDOWS;
        }
        si (acervus[k] == CONDICIO_NON_WINDOWS)
        {
            redde CUSTOS_NON_WINDOWS;
        }
    }
    redde NIHIL;
}

interior vacuum
_plagulam_processare (
                 Amalgamator* am,
    constans AmalgamaPlagula* pl)
{
    character  via[VIA_MAXIMA];
    character* via_fixa;
           i8* fons;
          i32  mensura;
          Xar* lexemata;
          i32  n;
          i32  i;
          s32  condiciones[CONDICIONES_MAXIMAE];
          s32  altitudo = ZEPHYRUM;

    sprintf(via, "%s/%s", am->radix, pl->via);
    fons = _plagulam_legere(am->piscina, via, &mensura);
    si (fons == NIHIL)
    {
        fprintf(stderr, "amalgamator: plagula non lecta: %s\n", via);
        am->successus = FALSUM;
        redde;
    }
    via_fixa = _literis_figere(am->piscina, pl->via);

    chorda_aedificator_appendere_literis(am->aed,
        "\n/* ================= ex ");
    chorda_aedificator_appendere_literis(am->aed, pl->via);
    chorda_aedificator_appendere_literis(am->aed,
        " ================= */\n");

    am->custos_currens = _custodem_derivare(am, pl);
    si (am->custos_currens != NIHIL)
    {
        chorda_aedificator_appendere_literis(am->aed, "#if ");
        chorda_aedificator_appendere_literis(am->aed,
            am->custos_currens);
        chorda_aedificator_appendere_literis(am->aed, "\n");
    }

    lexemata = silva_lexare(am->piscina, (constans character*)fons,
        mensura, ZEPHYRUM);
    n = xar_numerus(lexemata);
    i = ZEPHYRUM;

    dum (i < n)
    {
        SilvaToken* t = _ad(lexemata, i);

        si (t->genus == SILVA_LEX_EOF)
        {
            _trivia_emittere(am, t, FALSUM);
            frange;
        }

        /* Directivae: includenda systematis sublata, proiecti remota;
         * ceterae (custodiae, defines) verbatim renominatae */
        si (   t->genus == SILVA_LEX_CANCELLUM
            && silva_token_initium_lineae(t))
        {
            i32 lf               = silva_lineam_finire(lexemata, i, n);
            b32 est_includendum  = FALSUM;

            si (i + I < lf)
            {
                SilvaToken* nomen_dir = _ad(lexemata, i + I);

                si (   nomen_dir->genus == SILVA_LEX_IDENTIFICATOR
                    && _chorda_est(nomen_dir->valor, "include"))
                {
                    est_includendum = VERUM;
                }
            }
            si (est_includendum)
            {
                /* custos plagulae (varians hospitis) praevalet; sine
                 * eo condicio _WIN32 circumstans includendum sequitur */
                constans character* custos_plagulae =
                    am->custos_currens;

                si (custos_plagulae == NIHIL)
                {
                    am->custos_currens = _custos_condicionis(
                        condiciones, altitudo);
                }
                _includendum_systematis_subferre(am, lexemata, i, lf);
                am->custos_currens  = custos_plagulae;
                i                   = lf;
                perge;
            }
            _condicionem_sequi(lexemata, i, lf, condiciones, &altitudo);
            {
                i32 j;

                per (j = i; j < lf; j++)
                {
                    _lexema_emittere(am, _ad(lexemata, j), FALSUM);
                }
            }
            i = lf;
            perge;
        }

        /* Unitas suprema */
        {
            chorda titulus;
               b32 est_functio;
               b32 est_statica;
               b32 est_definitio;
               b32 est_typedef;
               b32 est_tag_def;
               b32 inicere;
               i32 finis = silva_unitatem_finire(lexemata, i, n,
                   &titulus, &est_functio, &est_statica,
                   &est_definitio, &est_typedef, &est_tag_def);
            i32 j;

            si (!_in_servandis(titulus, pl->servanda))
            {
                i = finis;  /* unitas exclusa cadit (S44) */
                perge;
            }
            si (   pl->excludenda != NIHIL
                && _in_indice(titulus, pl->excludenda))
            {
                i = finis;  /* inusitata demissa (S44 finis) */
                perge;
            }

            /* CADENDA: typi quos silva.h possidet cadunt ex capitibus
             * (definitio una per TU). Typedef unitates per titulum;
             * definitiones tag solum si silva.h structuram PLENE
             * possidet. */
            si (   !pl->est_corpus
                && ((est_typedef
                        && _in_indice(titulus,
                               am->manifestum->cadenda_typedef))
                    || (est_tag_def
                        && _in_indice(titulus,
                               am->manifestum->cadenda_definitio))))
            {
                i = finis;
                perge;
            }

            /* S41: definitiones staticae duplicatae trans corpora =
             * error in UNO TU (vendicatae iniectae + interiores
             * silvae aeque examinantur) */
            /* plagula sub custode excipitur: sorores EADEM nomina
             * definiunt, una sola per hospitem compilatur
             * (collisionem veram compilator hospitis clamat) */
            si (   pl->est_corpus && est_functio && est_definitio
                && titulus.datum      != NIHIL
                && am->custos_currens == NIHIL
                && (est_statica || pl->est_vendicata))
            {
                vacuum* valor_prior = NIHIL;

                si (tabula_dispersa_invenire(am->statica, titulus,
                        &valor_prior))
                {
                    fprintf(stderr, "amalgamator: definitio duplicata "
                        "'%.*s' (%s et %s)\n",
                        (int)titulus.mensura,
                        (constans character*)titulus.datum,
                        (character*)valor_prior, pl->via);
                    am->successus = FALSUM;
                }
                alioquin
                {
                    chorda  clavis;
                        i8* datum_fixum = (i8*)piscina_allocare(
                            am->piscina,
                            (memoriae_index)(titulus.mensura > ZEPHYRUM
                            ? titulus.mensura : I));

                    si (   datum_fixum != NIHIL
                        && titulus.mensura > ZEPHYRUM)
                    {
                        memcpy(datum_fixum, titulus.datum,
                            (memoriae_index)titulus.mensura);
                    }
                    clavis.datum    = datum_fixum;
                    clavis.mensura  = titulus.mensura;
                    tabula_dispersa_inserere(am->statica, clavis,
                        (vacuum*)via_fixa);
                }
            }

            /* static inicere in functiones vendicatas nondum staticas
             * (S44); publicae vendicatae (NON_STATICA) et functiones
             * silvae (API - extern) intactae */
            inicere = (pl->est_vendicata && est_functio && !est_statica
                && !_in_indice(titulus,
                       am->manifestum->non_statica)) ? VERUM : FALSUM;
            si (inicere)
            {
                SilvaToken* primum = _ad(lexemata, i);

                _trivia_emittere(am, primum, FALSUM);
                chorda_aedificator_appendere_literis(am->aed,
                    "static ");
                _lexema_emittere(am, primum, VERUM);
                per (j = i + I; j < finis; j++)
                {
                    _lexema_emittere(am, _ad(lexemata, j), FALSUM);
                }
            }
            alioquin
            {
                per (j = i; j < finis; j++)
                {
                    _lexema_emittere(am, _ad(lexemata, j), FALSUM);
                }
            }
            i = finis;
        }
    }
    si (am->custos_currens != NIHIL)
    {
        chorda_aedificator_appendere_literis(am->aed, "\n#endif /* ");
        chorda_aedificator_appendere_literis(am->aed,
            am->custos_currens);
        chorda_aedificator_appendere_literis(am->aed, " */\n");
        am->custos_currens = NIHIL;
    }
}

/* includenda systematis plagularum sub custode: quodque sub custode
 * suo, nisi sine custode iam emissum est */
interior vacuum
_includenda_custodita_emittere (
          Amalgamator* am,
    ChordaAedificator* totum)
{
    i32 n = xar_numerus(am->systematis_custodita);
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        IncludendumCustoditum* c = (IncludendumCustoditum*)
            xar_obtinere(am->systematis_custodita, k);
        b32 custos_prior  = FALSUM;
        b32 apertum       = FALSUM;
        i32 j;

        /* custos iam tractatus (ordo primae apparitionis) */
        per (j = ZEPHYRUM; j < k; j++)
        {
            IncludendumCustoditum* p = (IncludendumCustoditum*)
                xar_obtinere(am->systematis_custodita, j);

            si (strcmp(p->custos, c->custos) == ZEPHYRUM)
            {
                custos_prior = VERUM;
                frange;
            }
        }
        si (custos_prior)
        {
            perge;
        }
        per (j = k; j < n; j++)
        {
            IncludendumCustoditum* d = (IncludendumCustoditum*)
                xar_obtinere(am->systematis_custodita, j);
            b32 commune = FALSUM;
            i32 m;

            si (strcmp(d->custos, c->custos) != ZEPHYRUM)
            {
                perge;
            }
            per (m = ZEPHYRUM; m < xar_numerus(am->systematis); m++)
            {
                chorda* s = (chorda*)xar_obtinere(am->systematis, m);

                si (   s->mensura == d->titulus.mensura
                    && (s->mensura == ZEPHYRUM
                        || memcmp(s->datum, d->titulus.datum,
                               (memoriae_index)s->mensura)
                            == ZEPHYRUM))
                {
                    commune = VERUM;
                    frange;
                }
            }
            si (commune)
            {
                perge;
            }
            si (!apertum)
            {
                chorda_aedificator_appendere_literis(totum, "#if ");
                chorda_aedificator_appendere_literis(totum,
                    c->custos);
                chorda_aedificator_appendere_literis(totum, "\n");
                apertum = VERUM;
            }
            chorda_aedificator_appendere_literis(totum, "#include <");
            chorda_aedificator_appendere_chorda(totum, d->titulus);
            chorda_aedificator_appendere_literis(totum, ">\n");
        }
        si (apertum)
        {
            chorda_aedificator_appendere_literis(totum, "#endif\n");
        }
    }
}


/* ==================================================
 * Auxilia viarum
 * ================================================== */

interior constans character*
_basis_viae (
    constans character* via)
{
    constans character* solidus = strrchr(via, '/');

    redde (solidus != NIHIL) ? (solidus + I) : via;
}


/* ==================================================
 * Currere - fluxus totus (olim principale silvae)
 * ================================================== */

b32
silva_amalgama_currere (
                        Piscina* piscina,
             constans character* radix,
             constans character* via_exitus,
    constans AmalgamaManifestum* manifestum)
{
    Amalgamator  am;
      character  via_latinae[VIA_MAXIMA];
             i8* latina;
            i32  mensura_latinae;
         chorda  corpus;
            i32  k;

    si (   piscina    == NIHIL || radix == NIHIL || via_exitus == NIHIL
        || manifestum == NIHIL)
    {
        redde FALSUM;
    }
    am.piscina = piscina;
    am.aed = chorda_aedificator_creare(piscina, 262144);
    am.radix = radix;
    am.systematis = xar_creare(piscina, magnitudo(chorda));
    am.statica = tabula_dispersa_creare_chorda(piscina, CXXVIII);
    am.successus = VERUM;
    am.manifestum = manifestum;
    am.custos_currens = NIHIL;
    am.systematis_custodita  = xar_creare(piscina,
        magnitudo(IncludendumCustoditum));

    /* latina.h verbatim (numquam renominata - S43) */
    sprintf(via_latinae, "%s/include/latina.h", radix);
    latina = _plagulam_legere(piscina, via_latinae, &mensura_latinae);
    si (latina == NIHIL)
    {
        fprintf(stderr, "amalgamator: latina.h non lecta\n");
        redde FALSUM;
    }

    /* Passus 0 (datum latinum) olim hic: nunc actio fabricae sua
     * (silva/latina_datum_generare.sh, 1b T5 D5) - amalgamator plagulas
     * eius solum legit, numquam scribit */

    /* Corpus primum aedificatur (includenda systematis inter
     * processionem colliguntur), prooemium postea praeponitur */
    per (k = ZEPHYRUM; k < manifestum->numerus_capitum_vendicatorum;
         k++)
    {
        _plagulam_processare(&am, &manifestum->capita_vendicata[k]);
    }

    /* Assertiones derivae (manifesti; NIHIL licet) */
    si (manifestum->assertiones != NIHIL)
    {
        chorda_aedificator_appendere_literis(am.aed,
            manifestum->assertiones);
    }

    per (k = ZEPHYRUM; k < manifestum->numerus_capitum_propriorum;
         k++)
    {
        _plagulam_processare(&am, &manifestum->capita_propria[k]);
    }
    per (k = ZEPHYRUM;
         k < manifestum->numerus_corporum_vendicatorum; k++)
    {
        _plagulam_processare(&am, &manifestum->corpora_vendicata[k]);
    }
    per (k = ZEPHYRUM; k < manifestum->numerus_corporum_propriorum;
         k++)
    {
        _plagulam_processare(&am, &manifestum->corpora_propria[k]);
    }
    corpus = chorda_aedificator_finire(am.aed);

    si (!am.successus)
    {
        redde FALSUM;
    }

    {
        ChordaAedificator* totum =
            chorda_aedificator_creare(piscina, 262144);
        chorda latina_chorda;

        chorda_aedificator_appendere_literis(totum,
            manifestum->prooemium);
        per (k = ZEPHYRUM; k < xar_numerus(am.systematis); k++)
        {
            chorda* c = (chorda*)xar_obtinere(am.systematis, k);

            chorda_aedificator_appendere_literis(totum, "#include <");
            chorda_aedificator_appendere_chorda(totum, *c);
            chorda_aedificator_appendere_literis(totum, ">\n");
        }
        _includenda_custodita_emittere(&am, totum);
        /* caput manu scriptum VERBATIM (vanilla C89 - S43);
         * NIHIL = sine capite manuali (ligator genericus - Phasis
         * amalgamatis D: fasciculi domestici caput generatum
         * separatim ferunt) */
        si (manifestum->via_capitis != NIHIL)
        {
            character  via_capitis[VIA_MAXIMA];
                   i8* caput;
                  i32  mensura_capitis;
               chorda  caput_chorda;

            sprintf(via_capitis, "%s/%s", radix,
                manifestum->via_capitis);
            caput = _plagulam_legere(piscina, via_capitis,
                &mensura_capitis);
            si (caput == NIHIL)
            {
                fprintf(stderr,
                    "amalgamator: caput non lectum: %s\n",
                    via_capitis);
                redde FALSUM;
            }
            chorda_aedificator_appendere_literis(totum,
                "\n/* ================= ");
            chorda_aedificator_appendere_literis(totum,
                _basis_viae(manifestum->via_capitis));
            chorda_aedificator_appendere_literis(totum,
                " (verbatim) ================= */\n");
            caput_chorda.datum    = caput;
            caput_chorda.mensura  = mensura_capitis;
            chorda_aedificator_appendere_chorda(totum, caput_chorda);
        }
        chorda_aedificator_appendere_literis(totum,
            "\n/* ================= ex include/latina.h "
            "================= */\n");
        latina_chorda.datum    = latina;
        latina_chorda.mensura  = mensura_latinae;
        chorda_aedificator_appendere_chorda(totum, latina_chorda);
        chorda_aedificator_appendere_chorda(totum, corpus);

        {
            chorda  exitus  = chorda_aedificator_finire(totum);
              FILE* pl      = lectiones_fopen(via_exitus, "wb");

            si (pl == NIHIL)
            {
                fprintf(stderr,
                    "amalgamator: exitus non apertus: %s\n",
                    via_exitus);
                redde FALSUM;
            }
            si (   exitus.mensura > ZEPHYRUM
                && fwrite(exitus.datum, I,
                       (memoriae_index)exitus.mensura, pl)
                    != (memoriae_index)exitus.mensura)
            {
                fprintf(stderr, "amalgamator: scriptio fracta\n");
                fclose(pl);
                redde FALSUM;
            }
            fclose(pl);
            imprimere("amalgamator: %s scriptum (%d octeti, "
                "%d includenda systematis)\n",
                via_exitus, (int)exitus.mensura,
                (int)xar_numerus(am.systematis));
        }
    }
    redde VERUM;
}
