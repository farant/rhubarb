/* arca_situla.c - quae arca in situla tangit (arca_situla.h; arca-
 * plan-2 T5). Tituli, enumerationes, obiecta sigillata sursum et
 * deorsum, obiecta anuli, memoria localis. Nihil hic delet aut
 * superscribit obiectum situlae. */
#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "xar.h"
#include "filum.h"
#include "moneta.h"
#include "horreum.h"
#include "horreum_cliens.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_phrasis.h"
#include "arca_situla.h"
#include <stdio.h>
#include <string.h>

#define IDENTITAS_MAXIMA     LXIV
#define NUMERUS_MAXIMUS      ((s64)9999999999999999L)
#define LATITUDO_K           VIII
#define LATITUDO_NUMERI      XVI
#define PAGINAE_MAXIMAE      100000
#define VIA_MAXIMA           DXII
#define PISCINA_OPERIS       (MXXIV * MXXIV)
#define PISCINA_CLAVIUM      (LXXII * MXXIV * MXXIV)
#define GENUS_CONTENTI       "application/octet-stream"

nomen structura {
         chorda cauda;
            i64 mensura;
    MomentumSec mutatum;
} Enumeratum;


/* ==================================================
 * auxilia
 * ================================================== */

interior vacuum
_vacuare (
    chorda* c)
{
    si (c)
    {
        c->datum    = NIHIL;
        c->mensura  = ZEPHYRUM;
    }
}

/* causam ponere; semper FALSUM reddit. Solum titulus, status et
 * codex horrei - numquam contentum aut secretum. */
interior b32
_recusare (
                   chorda* causa,
                  Piscina* p,
       constans character* quid,
                   chorda  titulus,
    constans HorreumError* e)
{
    ChordaAedificator* a;
            character  capsa[XLVIII];

    si (!causa || !p)
    {
        redde FALSUM;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_literis(a, "arca: ");
    chorda_aedificator_appendere_literis(a, quid);
    si (titulus.mensura > ZEPHYRUM && titulus.datum)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a, titulus);
    }
    si (e)
    {
        sprintf(capsa, " (horreum: genus %u, status %u",
            (insignatus integer)e->genus,
            (insignatus integer)e->status);
        chorda_aedificator_appendere_literis(a, capsa);
        si (e->codex.mensura > ZEPHYRUM && e->codex.datum)
        {
            chorda_aedificator_appendere_literis(a, ", ");
            chorda_aedificator_appendere_chorda(a, e->codex);
        }
        chorda_aedificator_appendere_literis(a, ")");
    }
    *causa = chorda_aedificator_finire(a);
    redde FALSUM;
}

interior b32
_identitas_valida (
    chorda c)
{
    i32 k;

    si (!c.datum || c.mensura < I || c.mensura > IDENTITAS_MAXIMA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c.mensura; k++)
    {
        i8 o = c.datum[k];

        si (!((o >= '0' && o <= '9') || (o >= 'A' && o <= 'Z')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_identitas_literis_valida (
    constans character* litterae)
{
    size_t n = strlen(litterae);
    size_t k;

    si (n < I || n > IDENTITAS_MAXIMA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (!(   (litterae[k] >= '0' && litterae[k] <= '9')
              || (litterae[k] >= 'A' && litterae[k] <= 'Z')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* EXACTE n signa decimalia -> valor */
interior b32
_decimalia_fixa (
    constans i8* d,
            i32  n,
            s64* valor)
{
    s64 v = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (d[k] < '0' || d[k] > '9')
        {
            redde FALSUM;
        }
        v = v * X + (s64)(d[k] - '0');
    }
    *valor = v;
    redde VERUM;
}

/* numerus decimalis nudus (sine zephyro praevio, sine signo) ab
 * *locus usque ad terminum 'finis' (aut finem textus si finis < 0);
 * ad summum 'latitudo' signa. *locus post numerum relinquitur. */
interior b32
_decimale_nudum (
    chorda  textus,
       i32* locus,
       i32  latitudo,
       s64* valor)
{
    s64 v = ZEPHYRUM;
    i32 k = *locus;
    i32 n = ZEPHYRUM;

    dum (   k < textus.mensura && textus.datum[k] >= '0'
         && textus.datum[k] <= '9')
    {
        si (n == latitudo)
        {
            redde FALSUM;
        }
        v = v * X + (s64)(textus.datum[k] - '0');
        k++;
        n++;
    }
    si (n == ZEPHYRUM || (n > I && textus.datum[*locus] == '0'))
    {
        redde FALSUM;
    }
    *locus = k;
    *valor = v;
    redde VERUM;
}

interior b32
_terminus_validus (
    constans ArcaTerminus* t,
                      i32  k_minimus)
{
    redde t && t->k >= k_minimus && t->k <= ARCA_K_MAXIMUS
        && t->m >= ZEPHYRUM && t->m <= NUMERUS_MAXIMUS
        && t->b >= ZEPHYRUM && t->b <= NUMERUS_MAXIMUS;
}

/* "<arca>/<replica>/<genus>/<incarnatio>/" (incarnatio vacua:
 * "<arca>/<replica>/<genus>/"); vacua si identitas mala */
interior chorda
_directorium (
                chorda  arca,
                chorda  replica,
    constans character* genus,
                chorda  incarnatio,
                   b32  cum_incarnatione,
               Piscina* p)
{
    ChordaAedificator* a;
               chorda  vacua;

    _vacuare(&vacua);
    si (   !p || !_identitas_valida(arca) || !_identitas_valida(replica)
        || (cum_incarnatione && !_identitas_valida(incarnatio)))
    {
        redde vacua;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_chorda(a, arca);
    chorda_aedificator_appendere_character(a, '/');
    chorda_aedificator_appendere_chorda(a, replica);
    chorda_aedificator_appendere_character(a, '/');
    chorda_aedificator_appendere_literis(a, genus);
    chorda_aedificator_appendere_character(a, '/');
    si (cum_incarnatione)
    {
        chorda_aedificator_appendere_chorda(a, incarnatio);
        chorda_aedificator_appendere_character(a, '/');
    }
    redde chorda_aedificator_finire(a);
}

interior chorda
_cum_cauda (
                chorda  radix,
    constans character* cauda,
               Piscina* p)
{
    redde chorda_concatenare(radix, chorda_ex_literis(cauda, p), p);
}


/* ==================================================
 * tituli
 * ================================================== */

chorda
arca_titulus_segmenti (
                   chorda  arca,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* terminus,
                  Piscina* piscina)
{
       chorda radix;
    character cauda[LXIV];

    _vacuare(&radix);
    si (!_terminus_validus(terminus, I))
    {
        redde radix;
    }
    radix = _directorium(arca, replica, "acta", incarnatio, VERUM,
        piscina);
    si (radix.mensura == ZEPHYRUM)
    {
        redde radix;
    }
    sprintf(cauda, "%08lu-%016ld-%016ld",
        (insignatus longus)terminus->k,
        (longus)terminus->m, (longus)terminus->b);
    redde _cum_cauda(radix, cauda, piscina);
}

chorda
arca_titulus_imaginis (
     chorda  arca,
     chorda  replica,
     chorda  incarnatio,
        s64  m,
        s64  b,
    Piscina* piscina)
{
       chorda radix;
    character cauda[LXIV];

    _vacuare(&radix);
    si (   m < ZEPHYRUM || m > NUMERUS_MAXIMUS || b < ZEPHYRUM
        || b > NUMERUS_MAXIMUS)
    {
        redde radix;
    }
    radix = _directorium(arca, replica, "imagines", incarnatio, VERUM,
        piscina);
    si (radix.mensura == ZEPHYRUM)
    {
        redde radix;
    }
    sprintf(cauda, "%016ld-%016ld", (longus)m, (longus)b);
    redde _cum_cauda(radix, cauda, piscina);
}

chorda
arca_titulus_massae (
    constans ArcaAnulus* anulus,
                 chorda  sigillum,
                Piscina* piscina)
{
       chorda exitus;
    character hex[LXV];
    character titulus_massae[ARCA_TITULUS_MASSAE_MENSURA];
    character capsa[CXXVIII];

    _vacuare(&exitus);
    si (   !anulus || !piscina || !sigillum.datum
        || sigillum.mensura != LXIV)
    {
        redde exitus;
    }
    memcpy(hex, sigillum.datum, LXIV);
    hex[LXIV] = '\0';
    si (   !_identitas_literis_valida(anulus->arca)
        || !arca_anulum_titulum_massae(anulus, hex, titulus_massae))
    {
        redde exitus;
    }
    sprintf(capsa, "%s/massae/%s", anulus->arca, titulus_massae);
    redde chorda_ex_literis(capsa, piscina);
}

chorda
arca_titulus_clavium (
     chorda  arca,
        i32  versio,
    Piscina* piscina)
{
       chorda exitus;
    character cauda[XXXII];

    _vacuare(&exitus);
    si (   !piscina || !_identitas_valida(arca) || versio < I
        || versio > ARCA_VERSIO_MAXIMA)
    {
        redde exitus;
    }
    sprintf(cauda, "/claves/%lu", (insignatus longus)versio);
    redde _cum_cauda(arca, cauda, piscina);
}

b32
arca_titulum_imaginis_legere (
    chorda  cauda,
       s64* m,
       s64* b)
{
    s64 valor_m;
    s64 valor_b;

    si (   !m || !b || !cauda.datum
        || cauda.mensura                != LATITUDO_NUMERI * II + I
        || cauda.datum[LATITUDO_NUMERI] != '-'
        || !_decimalia_fixa(cauda.datum, LATITUDO_NUMERI, &valor_m)
        || !_decimalia_fixa(cauda.datum + LATITUDO_NUMERI + I,
               LATITUDO_NUMERI, &valor_b))
    {
        redde FALSUM;
    }
    *m = valor_m;
    *b = valor_b;
    redde VERUM;
}

b32
arca_titulum_segmenti_legere (
          chorda  cauda,
    ArcaTerminus* terminus)
{
    s64 valor_k;
    s64 valor_m;
    s64 valor_b;

    si (   !terminus || !cauda.datum
        || cauda.mensura != LATITUDO_K + I + LATITUDO_NUMERI * II + I
        || cauda.datum[LATITUDO_K] != '-'
        || !_decimalia_fixa(cauda.datum, LATITUDO_K, &valor_k)
        || valor_k < (s64)I
        || !arca_titulum_imaginis_legere(chorda_sectio(cauda,
               LATITUDO_K + I, cauda.mensura), &valor_m, &valor_b))
    {
        redde FALSUM;
    }
    terminus->k = (i32)valor_k;
    terminus->m = valor_m;
    terminus->b = valor_b;
    redde VERUM;
}


/* ==================================================
 * enumerationes
 * ================================================== */

/* omnia sub praefixo per paginas; caudae (clavis sine 'radix'
 * octetis primis) in exitus (Xar de Enumeratum), ordine situlae.
 * communia: cum delimitatore '/', praefixa communia (sine '/'
 * finali) pro obiectis. Pagina quaeque in piscina sua. FALSUM:
 * error in e (codex in p transcriptus). */
interior b32
_enumerare (
         Horreum* h,
          chorda  situla,
          chorda  praefixum,
             i32  radix,
             b32  communia,
             Xar* exitus,
    HorreumError* e,
         Piscina* p)
{
    chorda signum;
       i32 paginae  = ZEPHYRUM;
       b32 bene     = VERUM;
       b32 pergere  = VERUM;

    _vacuare(&signum);
    memset(e, ZEPHYRUM, magnitudo(*e));
    dum (bene && pergere)
    {
                  Piscina* pp = piscina_generare_dynamicum(
                                   "arca_pagina", CCLVI * MXXIV);
        HorreumEnumerandi optiones;
            HorreumPagina pagina;
                      i32 k;

        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        memset(&pagina, ZEPHYRUM, magnitudo(pagina));
        optiones.praefixum              = praefixum;
        optiones.signum_continuationis  = signum;
        si (communia)
        {
            optiones.delimitator = chorda_ex_literis("/", pp);
        }
        paginae++;
        si (!horreum_enumerare(h, situla, &optiones, &pagina, e, pp))
        {
            e->codex = chorda_transcribere(e->codex, p);
            _vacuare(&e->nuntius);
            _vacuare(&e->petitio_id);
            bene = FALSUM;
        }
        alioquin
        {
            i32 numerus = communia ? pagina.praefixa_numerus
                                   : pagina.obiecta_numerus;

            per (k = ZEPHYRUM; k < numerus; k++)
            {
                    chorda clavis = communia
                                   ? pagina.praefixa_communia[k]
                                   : pagina.obiecta[k].clavis;
                Enumeratum* n;

                si (   clavis.mensura <= radix
                    || !chorda_incipit(clavis, praefixum))
                {
                    perge;
                }
                si (communia)
                {
                    si (clavis.datum[clavis.mensura - I] != '/')
                    {
                        perge;
                    }
                    clavis.mensura--;
                    si (clavis.mensura <= radix)
                    {
                        perge;
                    }
                }
                n = (Enumeratum*)xar_addere(exitus);
                n->cauda = chorda_transcribere(chorda_sectio(clavis,
                    radix, clavis.mensura), p);
                n->mensura  = communia ? ZEPHYRUM
                                       : pagina.obiecta[k].mensura;
                n->mutatum  = communia ? ZEPHYRUM
                                       : pagina.obiecta[k].mutatum;
            }
            pergere = pagina.truncata;
            si (pergere)
            {
                si (   pagina.signum_proximum.mensura == ZEPHYRUM
                    || paginae >= PAGINAE_MAXIMAE)
                {
                    /* provisor truncatam dicit sine signo: numquam
                     * ut finis accipitur */
                    e->genus  = HORREUM_MALUM;
                    e->codex  = chorda_ex_literis(
                        "EnumeratioSineSigno", p);
                    bene      = FALSUM;
                }
                alioquin
                {
                    signum = chorda_transcribere(
                        pagina.signum_proximum, p);
                }
            }
        }
        piscina_destruere(pp);
    }
    redde bene;
}

interior b32
_situla_parata (
    constans ArcaSitula* s,
                    b32  cum_anulo,
                 chorda* causa,
                Piscina* p)
{
    chorda vacua;

    _vacuare(&vacua);
    si (!s || !p || !s->horreum || !_identitas_valida(s->arca))
    {
        redde _recusare(causa, p, "situla non parata", vacua, NIHIL);
    }
    si (cum_anulo)
    {
        si (   !s->anulus || strlen(s->anulus->arca)
               != (size_t)s->arca.mensura
            || memcmp(s->anulus->arca, s->arca.datum,
               (size_t)s->arca.mensura) != ZEPHYRUM)
        {
            redde _recusare(causa, p,
                "anulus abest aut arcae alterius est", vacua, NIHIL);
        }
    }
    redde VERUM;
}

/* segmenta sub 'praefixum' (directorium + signa prima k) in Xar de
 * ArcaInscriptio; nomina sine forma neglecta. NIHIL = defectus. */
interior Xar*
_segmenta_sub (
    ArcaSitula* s,
        chorda  directorium,
        chorda  praefixum,
        chorda* causa,
       Piscina* p)
{
             Xar* cruda = xar_creare(p, (i32)magnitudo(Enumeratum));
             Xar* exitus = xar_creare(p,
                 (i32)magnitudo(ArcaInscriptio));
    HorreumError e;
             i32 k;

    si (!_enumerare(s->horreum, s->situla, praefixum,
            (i32)directorium.mensura, FALSUM, cruda, &e, p))
    {
        (vacuum)_recusare(causa, p, "enumeratio defecit", directorium,
            &e);
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < (i32)xar_numerus(cruda); k++)
    {
            Enumeratum* n = (Enumeratum*)xar_obtinere(cruda, k);
          ArcaTerminus  t;
        ArcaInscriptio* i;

        si (!arca_titulum_segmenti_legere(n->cauda, &t))
        {
            perge;
        }
        i            = (ArcaInscriptio*)xar_addere(exitus);
        i->terminus  = t;
        i->mensura   = n->mensura;
        i->mutatum   = n->mutatum;
    }
    redde exitus;
}

/* ordo segmentorum ab indice 'ab': k = k_primus, k_primus + I, ...;
 * M et B non decrescentes (et non infra 'prior' si datur) */
interior b32
_ordinem_probare (
                      Xar* x,
                      i32  ab,
                      i32  k_primus,
    constans ArcaTerminus* prior,
                   chorda  directorium,
                   chorda* causa,
                  Piscina* p)
{
    character quid[LXXX];
          s64 m = prior ? prior->m : ZEPHYRUM;
          s64 b = prior ? prior->b : ZEPHYRUM;
          i32 k;

    per (k = ab; k < (i32)xar_numerus(x); k++)
    {
        ArcaInscriptio* i         = (ArcaInscriptio*)xar_obtinere(x, k);
                   i32  speratus  = k_primus + (k - ab);

        si (i->terminus.k > speratus)
        {
            sprintf(quid, "segmentum %08lu deest",
                (insignatus longus)speratus);
            redde _recusare(causa, p, quid, directorium, NIHIL);
        }
        si (i->terminus.k < speratus)
        {
            sprintf(quid, "segmentum %08lu iteratum",
                (insignatus longus)i->terminus.k);
            redde _recusare(causa, p, quid, directorium, NIHIL);
        }
        si (i->terminus.m < m || i->terminus.b < b)
        {
            sprintf(quid, "segmentum %08lu: M aut B decrescit",
                (insignatus longus)i->terminus.k);
            redde _recusare(causa, p, quid, directorium, NIHIL);
        }
        m = i->terminus.m;
        b = i->terminus.b;
    }
    redde VERUM;
}

Xar*
arca_situla_segmenta (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina)
{
    chorda  directorium;
       Xar* x;

    _vacuare(causa);
    si (!_situla_parata(s, FALSUM, causa, piscina))
    {
        redde NIHIL;
    }
    directorium = _directorium(s->arca, replica, "acta", incarnatio,
        VERUM, piscina);
    si (directorium.mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina, "identitas mala", directorium,
            NIHIL);
        redde NIHIL;
    }
    x = _segmenta_sub(s, directorium, directorium, causa, piscina);
    si (   !x || !_ordinem_probare(x, ZEPHYRUM, I, NIHIL, directorium,
            causa, piscina))
    {
        redde NIHIL;
    }
    redde x;
}

Xar*
arca_situla_segmenta_cruda (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina)
{
    chorda directorium;

    _vacuare(causa);
    si (!_situla_parata(s, FALSUM, causa, piscina))
    {
        redde NIHIL;
    }
    directorium = _directorium(s->arca, replica, "acta", incarnatio,
        VERUM, piscina);
    si (directorium.mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina, "identitas mala", directorium,
            NIHIL);
        redde NIHIL;
    }
    redde _segmenta_sub(s, directorium, directorium, causa, piscina);
}

Xar*
arca_situla_massae (
    ArcaSitula* s,
        chorda* causa,
       Piscina* piscina)
{
          chorda  directorium;
             Xar* cruda;
             Xar* exitus;
    HorreumError  e;
             i32  k;

    _vacuare(causa);
    si (!_situla_parata(s, FALSUM, causa, piscina))
    {
        redde NIHIL;
    }
    directorium  = _cum_cauda(s->arca, "/massae/", piscina);
    cruda        = xar_creare(piscina, (i32)magnitudo(Enumeratum));
    exitus       = xar_creare(piscina, (i32)magnitudo(chorda));
    /* radix 0: cauda = titulus totus */
    si (!_enumerare(s->horreum, s->situla, directorium, ZEPHYRUM,
            FALSUM, cruda, &e, piscina))
    {
        (vacuum)_recusare(causa, piscina, "enumeratio defecit",
            directorium, &e);
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < (i32)xar_numerus(cruda); k++)
    {
        *(chorda*)xar_addere(exitus) = ((Enumeratum*)xar_obtinere(cruda,
            k))->cauda;
    }
    redde exitus;
}

/* a noto: VERUM = iudicatum (*successus dicit quid); FALSUM = notus
 * non adest aut non congruit - rivus totus enumerandus */
interior b32
_finis_a_noto (
               ArcaSitula* s,
                   chorda  directorium,
    constans ArcaTerminus* notus,
             ArcaTerminus* finis,
                      b32* successus,
                   chorda* causa,
                  Piscina* p)
{
    ArcaTerminus ultimus     = *notus;
             i32 pars_mille  = notus->k / M;
             b32 inventus    = FALSUM;

    *successus = FALSUM;
    per (;;)
    {
        character  signa[XVI];
              Xar* x;
              i32  ab = ZEPHYRUM;
              i32  n;

        sprintf(signa, "%05lu", (insignatus longus)pars_mille);
        x = _segmenta_sub(s, directorium, _cum_cauda(directorium, signa,
            p), causa, p);
        si (!x)
        {
            redde VERUM;       /* defectus retis: iudicatum, FALSUM */
        }
        n = (i32)xar_numerus(x);
        si (!inventus)
        {
            dum (   ab < n && ((ArcaInscriptio*)xar_obtinere(x,
                ab))->terminus.k != notus->k)
            {
                ab++;
            }
            si (ab == n)
            {
                redde FALSUM;
            }
            {
                ArcaInscriptio* i = (ArcaInscriptio*)xar_obtinere(x,
                                       ab);

                si (   i->terminus.m != notus->m
                    || i->terminus.b != notus->b)
                {
                    redde FALSUM;
                }
            }
            inventus = VERUM;
            si (!_ordinem_probare(x, ab, notus->k, NIHIL, directorium,
                    causa, p))
            {
                redde VERUM;
            }
        }
        alioquin
        {
            si (n == ZEPHYRUM)
            {
                frange;
            }
            si (!_ordinem_probare(x, ZEPHYRUM, ultimus.k + I, &ultimus,
                    directorium, causa, p))
            {
                redde VERUM;
            }
        }
        ultimus = ((ArcaInscriptio*)xar_obtinere(x, n - I))->terminus;
        si (   ultimus.k % M != M - I
            || ultimus.k     >= ARCA_K_MAXIMUS)
        {
            frange;
        }
        pars_mille++;
    }
    *finis      = ultimus;
    *successus  = VERUM;
    redde VERUM;
}

b32
arca_situla_finem_rivi (
               ArcaSitula* s,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* notus,
             ArcaTerminus* finis,
                   chorda* causa,
                  Piscina* piscina)
{
    chorda  directorium;
       Xar* x;
       i32  n;

    _vacuare(causa);
    si (!finis || !_situla_parata(s, FALSUM, causa, piscina))
    {
        redde FALSUM;
    }
    directorium = _directorium(s->arca, replica, "acta", incarnatio,
        VERUM, piscina);
    si (directorium.mensura == ZEPHYRUM)
    {
        redde _recusare(causa, piscina, "identitas mala", directorium,
            NIHIL);
    }
    si (notus && notus->k > ZEPHYRUM && _terminus_validus(notus, I))
    {
        b32 successus;

        si (_finis_a_noto(s, directorium, notus, finis, &successus,
                causa, piscina))
        {
            redde successus;
        }
        _vacuare(causa);
    }
    x = _segmenta_sub(s, directorium, directorium, causa, piscina);
    si (   !x || !_ordinem_probare(x, ZEPHYRUM, I, NIHIL, directorium,
            causa, piscina))
    {
        redde FALSUM;
    }
    n = (i32)xar_numerus(x);
    si (n == ZEPHYRUM)
    {
        finis->k = ZEPHYRUM;
        finis->m = ZEPHYRUM;
        finis->b = ZEPHYRUM;
    }
    alioquin
    {
        *finis = ((ArcaInscriptio*)xar_obtinere(x, n - I))->terminus;
    }
    redde VERUM;
}

Xar*
arca_situla_imagines (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina)
{
          chorda  directorium;
             Xar* cruda;
             Xar* exitus;
    HorreumError  e;
             i32  k;

    _vacuare(causa);
    si (!_situla_parata(s, FALSUM, causa, piscina))
    {
        redde NIHIL;
    }
    directorium = _directorium(s->arca, replica, "imagines", incarnatio,
        VERUM, piscina);
    si (directorium.mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina, "identitas mala", directorium,
            NIHIL);
        redde NIHIL;
    }
    cruda   = xar_creare(piscina, (i32)magnitudo(Enumeratum));
    exitus  = xar_creare(piscina, (i32)magnitudo(ArcaInscriptio));
    si (!_enumerare(s->horreum, s->situla, directorium,
            (i32)directorium.mensura, FALSUM, cruda, &e, piscina))
    {
        (vacuum)_recusare(causa, piscina, "enumeratio defecit",
            directorium, &e);
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < (i32)xar_numerus(cruda); k++)
    {
            Enumeratum* n = (Enumeratum*)xar_obtinere(cruda, k);
        ArcaInscriptio* i;
                   s64  m;
                   s64  b;

        si (!arca_titulum_imaginis_legere(n->cauda, &m, &b))
        {
            perge;
        }
        i              = (ArcaInscriptio*)xar_addere(exitus);
        i->terminus.k  = ZEPHYRUM;
        i->terminus.m  = m;
        i->terminus.b  = b;
        i->mensura     = n->mensura;
        i->mutatum     = n->mutatum;
    }
    redde exitus;
}

/* chordam in Xar ordinatum inserere nisi iam adest */
interior vacuum
_inserere_ordine (
       Xar* x,
    chorda  c)
{
       i32  n = (i32)xar_numerus(x);
       i32  k;
       i32  locus = n;
    chorda* novus;

    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 ordo = chorda_comparare(*(chorda*)xar_obtinere(x, k), c);

        si (ordo == ZEPHYRUM)
        {
            redde;
        }
        si (ordo > ZEPHYRUM)
        {
            locus = k;
            frange;
        }
    }
    novus = (chorda*)xar_addere(x);
    per (k = n; k > locus; k--)
    {
        *(chorda*)xar_obtinere(x, k) = *(chorda*)xar_obtinere(x, k - I);
    }
    (vacuum)novus;
    *(chorda*)xar_obtinere(x, locus) = c;
}

Xar*
arca_situla_incarnationes (
    ArcaSitula* s,
        chorda  replica,
        chorda* causa,
       Piscina* piscina)
{
    hic_manens constans character* genera[] = { "acta", "imagines" };
                              Xar* exitus;
                           chorda  vacua;
                              i32  g;

    _vacuare(causa);
    _vacuare(&vacua);
    si (!_situla_parata(s, FALSUM, causa, piscina))
    {
        redde NIHIL;
    }
    exitus = xar_creare(piscina, (i32)magnitudo(chorda));
    per (g = ZEPHYRUM; g < II; g++)
    {
              chorda directorium = _directorium(s->arca, replica,
                                       genera[g], vacua, FALSUM,
                                       piscina);
                 Xar* cruda;
        HorreumError  e;
                 i32  k;

        si (directorium.mensura == ZEPHYRUM)
        {
            (vacuum)_recusare(causa, piscina, "identitas mala", vacua,
                NIHIL);
            redde NIHIL;
        }
        cruda = xar_creare(piscina, (i32)magnitudo(Enumeratum));
        si (!_enumerare(s->horreum, s->situla, directorium,
                (i32)directorium.mensura, VERUM, cruda, &e, piscina))
        {
            (vacuum)_recusare(causa, piscina, "enumeratio defecit",
                directorium, &e);
            redde NIHIL;
        }
        per (k = ZEPHYRUM; k < (i32)xar_numerus(cruda); k++)
        {
            Enumeratum* n = (Enumeratum*)xar_obtinere(cruda, k);

            si (_identitas_valida(n->cauda))
            {
                _inserere_ordine(exitus, n->cauda);
            }
        }
    }
    redde exitus;
}


/* ==================================================
 * obiecta sigillata
 * ================================================== */

interior b32
_genus_ponendum (
    ArcaGenus genus)
{
    redde genus == ARCA_SEGMENTUM || genus == ARCA_IMAGO
        || genus == ARCA_MASSA;
}

interior b32
_titulus_validus (
    chorda titulus)
{
    redde titulus.datum && titulus.mensura > ZEPHYRUM
        && titulus.mensura <= ARCA_TITULUS_MAXIMUS;
}

/* mensura obiecti sigillati ex mensura plani */
interior i64
_mensura_sigillata (
    i64 plana)
{
    i64 frusta = plana == ZEPHYRUM ? (i64)I
               : (plana + (i64)ARCA_FRUSTUM - (i64)I)
                   / (i64)ARCA_FRUSTUM;

    redde (i64)ARCA_CAPUT_MENSURA + plana + frusta * (i64)ARCA_SIGNUM;
}

interior vacuum
_ponenda (
    HorreumPonendi* ponendi,
               b32  solum_si_abest,
           Piscina* p)
{
    memset(ponendi, ZEPHYRUM, magnitudo(*ponendi));
    ponendi->genus_contenti = chorda_ex_literis(GENUS_CONTENTI, p);
    ponendi->solum_si_abest = solum_si_abest;
}

/* "<opus>/<fortuitum>.arca" */
interior b32
_via_temporaria (
    constans ArcaSitula* s,
              character* via)
{
    character signum[MONETA_NANOID_PLAGULAE_MENSURA];

    via[ZEPHYRUM] = '\0';
    si (   !s->opus || strlen(s->opus) + XXXII > (size_t)VIA_MAXIMA
        || !filum_directorium_existit(s->opus)
        || !moneta_nanoid_plagulae(signum))
    {
        redde FALSUM;
    }
    sprintf(via, "%s/%s.arca", s->opus, signum);
    redde VERUM;
}

/* EXACTE n octetos legere */
interior b32
_legere_plene (
    FilumOctetorumLector* lector,
                      i8* capsa,
                     i32  n)
{
    i32 locus = ZEPHYRUM;

    dum (locus < n)
    {
        s32 lecta = filum_octeti_legere(lector, capsa + locus,
            n - locus);

        si (lecta <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        locus += (i32)lecta;
    }
    redde VERUM;
}

b32
arca_situla_ponere (
    ArcaSitula* s,
     ArcaGenus  genus,
        chorda  titulus,
        chorda  planum,
           b32* iam_aderat,
        chorda* causa,
       Piscina* piscina)
{
            Piscina* tp;
             chorda  obiectum;
     HorreumPonendi  ponendi;
    HorreumObjectum  repositum;
       HorreumError  e;
                b32  bene;

    _vacuare(causa);
    si (iam_aderat)
    {
        *iam_aderat = FALSUM;
    }
    si (!_situla_parata(s, VERUM, causa, piscina))
    {
        redde FALSUM;
    }
    si (   !_genus_ponendum(genus) || !_titulus_validus(titulus)
        || (planum.mensura > ZEPHYRUM && !planum.datum))
    {
        redde _recusare(causa, piscina, "argumentum malum (ponere)",
            titulus, NIHIL);
    }
    si (_mensura_sigillata((i64)planum.mensura)
        > (i64)HORREUM_PARS_ORDINARIA)
    {
        redde _recusare(causa, piscina, "planum nimium pro memoria",
            titulus, NIHIL);
    }
    tp        = piscina_generare_dynamicum("arca_ponere",
        PISCINA_OPERIS);
    obiectum  = arca_sigillare_totum(s->anulus, genus, titulus, planum,
        tp);
    si (obiectum.mensura == ZEPHYRUM)
    {
        piscina_destruere(tp);
        redde _recusare(causa, piscina, "sigillatio defecit", titulus,
            NIHIL);
    }
    _ponenda(&ponendi, VERUM, tp);
    bene = horreum_ponere(s->horreum, s->situla, titulus, obiectum,
        &ponendi, &repositum, &e, tp);
    si (!bene && e.genus == HORREUM_CONDITIO)
    {
        si (iam_aderat)
        {
            *iam_aderat = VERUM;
        }
        bene = VERUM;
    }
    alioquin si (!bene)
    {
        (vacuum)_recusare(causa, piscina, "positio defecit", titulus,
            &e);
    }
    piscina_destruere(tp);
    redde bene;
}

/* filum planum (S octeti) per frusta in 'via_sigillata' */
interior b32
_sigillare_in_filum (
             ArcaSitula* s,
              ArcaGenus  genus,
                 chorda  titulus,
     constans character* via_plana,
                    i64  mensura,
     constans character* via_sigillata,
                Piscina* tp)
{
    FilumOctetorumLector* lector = filum_octeti_aperire(via_plana,
        tp);
           FilumScriptor* scriptor = NIHIL;
               ArcaRivus  rivus;
                      i8  caput[ARCA_CAPUT_MENSURA];
                      i8* capsa = (i8*)piscina_allocare(tp,
                                      (memoriae_index)(ARCA_FRUSTUM
                                      + ARCA_SIGNUM));
                     i64 restat   = mensura;
                     b32 bene     = lector != NIHIL;
                     b32 ultimum  = FALSUM;

    arca_rivum_delere(&rivus);
    si (bene)
    {
        scriptor  = filum_scriptor_aperire(via_sigillata,
            FILUM_MODUS_CREARE, tp);
        bene      = scriptor != NIHIL;
    }
    bene = bene && arca_sigillare_incipere_fortuito(&rivus, s->anulus,
        genus, titulus, caput)
        && filum_scriptor_octetos_scribere(scriptor, caput,
            ARCA_CAPUT_MENSURA);
    dum (bene && !ultimum)
    {
        i32 pars = restat > (i64)ARCA_FRUSTUM ? ARCA_FRUSTUM
                                              : (i32)restat;
        i32 scripta;

        ultimum  = (i64)pars == restat;
        bene     = _legere_plene(lector, capsa, pars);
        si (bene)
        {
            scripta  = arca_sigillare_frustum(&rivus, capsa, pars,
                ultimum);
            bene     = scripta != ZEPHYRUM
                && filum_scriptor_octetos_scribere(scriptor, capsa,
                    scripta);
        }
        restat -= (i64)pars;
    }
    /* filum planum interea crevit? obiectum non esset quod sigillum
     * eius promittit */
    si (bene && filum_octeti_legere(lector, capsa, I) != ZEPHYRUM)
    {
        bene = FALSUM;
    }
    si (scriptor)
    {
        bene = filum_scriptor_sync(scriptor) && bene;
        filum_scriptor_claudere(scriptor);
    }
    filum_octeti_claudere(lector);
    arca_rivum_delere(&rivus);
    memset(capsa, ZEPHYRUM, (size_t)(ARCA_FRUSTUM + ARCA_SIGNUM));
    redde bene && (i64)filum_mensura(via_sigillata)
        == _mensura_sigillata(mensura);
}

b32
arca_situla_ponere_ex_filo (
             ArcaSitula* s,
              ArcaGenus  genus,
                 chorda  titulus,
     constans character* via_plana,
                    b32* iam_aderat,
                 chorda* causa,
                Piscina* piscina)
{
            Piscina* tp;
        FilumStatus  status;
     HorreumPonendi  ponendi;
    HorreumObjectum  repositum;
       HorreumError  e;
          character  via[VIA_MAXIMA];
                i64  mensura;
                b32  magnum;
                b32  bene;

    _vacuare(causa);
    si (iam_aderat)
    {
        *iam_aderat = FALSUM;
    }
    si (!_situla_parata(s, VERUM, causa, piscina))
    {
        redde FALSUM;
    }
    si (   !_genus_ponendum(genus) || !_titulus_validus(titulus)
        || !via_plana)
    {
        redde _recusare(causa, piscina,
            "argumentum malum (ponere_ex_filo)", titulus, NIHIL);
    }
    si (!filum_status(via_plana, &status) || !status.est_filum)
    {
        redde _recusare(causa, piscina, "filum planum non legitur",
            titulus, NIHIL);
    }
    mensura = (i64)status.mensura;
    magnum = _mensura_sigillata(mensura)
        > (i64)HORREUM_PARS_ORDINARIA;
    tp = piscina_generare_dynamicum("arca_ponere_filum",
        PISCINA_OPERIS);
    si (magnum)
    {
        /* multipars condiciones non fert: HEAD prius */
        si (horreum_inspicere(s->horreum, s->situla, titulus,
            &repositum,
                &e, tp))
        {
            si (iam_aderat)
            {
                *iam_aderat = VERUM;
            }
            piscina_destruere(tp);
            redde VERUM;
        }
        si (e.genus != HORREUM_ABEST)
        {
            (vacuum)_recusare(causa, piscina, "inspectio defecit",
                titulus, &e);
            piscina_destruere(tp);
            redde FALSUM;
        }
    }
    si (!_via_temporaria(s, via))
    {
        piscina_destruere(tp);
        redde _recusare(causa, piscina, "directorium operis abest",
            titulus, NIHIL);
    }
    si (!_sigillare_in_filum(s, genus, titulus, via_plana, mensura, via,
            tp))
    {
        (vacuum)filum_delere(via);
        piscina_destruere(tp);
        redde _recusare(causa, piscina, "sigillatio in filum defecit",
            titulus, NIHIL);
    }
    _ponenda(&ponendi, !magnum, tp);
    bene = horreum_ponere_ex_filo(s->horreum, s->situla, titulus, via,
        &ponendi, NIHIL, &repositum, &e, tp);
    si (!bene && !magnum && e.genus == HORREUM_CONDITIO)
    {
        si (iam_aderat)
        {
            *iam_aderat = VERUM;
        }
        bene = VERUM;
    }
    alioquin si (!bene)
    {
        (vacuum)_recusare(causa, piscina, "positio defecit", titulus,
            &e);
    }
    (vacuum)filum_delere(via);
    piscina_destruere(tp);
    redde bene;
}

b32
arca_situla_capere (
    ArcaSitula* s,
        chorda  titulus,
     ArcaGenus  genus_speratus,
        chorda* planum,
        chorda* causa,
       Piscina* piscina)
{
            Piscina* tp;
    HorreumCapiendi  capiendi;
    HorreumObjectum  repositum;
       HorreumError  e;
             chorda  obiectum;
          ArcaGenus  genus = ARCA_ANULUS;
                i32  magistra;
                b32  bene = FALSUM;

    _vacuare(causa);
    _vacuare(planum);
    si (!planum || !_situla_parata(s, VERUM, causa, piscina))
    {
        redde FALSUM;
    }
    si (!_genus_ponendum(genus_speratus) || !_titulus_validus(titulus))
    {
        redde _recusare(causa, piscina, "argumentum malum (capere)",
            titulus, NIHIL);
    }
    tp = piscina_generare_dynamicum("arca_capere", PISCINA_OPERIS);
    memset(&capiendi, ZEPHYRUM, magnitudo(capiendi));
    _vacuare(&obiectum);
    si (!horreum_capere(s->horreum, s->situla, titulus, &capiendi,
            &obiectum, &repositum, &e, tp))
    {
        (vacuum)_recusare(causa, piscina, e.genus == HORREUM_ABEST
            ? "obiectum abest" : "captio defecit", titulus, &e);
    }
    alioquin si (   obiectum.mensura < ARCA_CAPUT_MENSURA + ARCA_SIGNUM
                 || !arca_caput_inspicere(obiectum.datum, &genus,
                        &magistra))
    {
        (vacuum)_recusare(causa, piscina, "obiectum arcae non est",
            titulus, NIHIL);
    }
    alioquin si (genus != genus_speratus)
    {
        (vacuum)_recusare(causa, piscina, "genus alienum", titulus,
            NIHIL);
    }
    alioquin si (   !arca_aperire_totum(s->anulus, titulus, obiectum,
                        piscina, planum, &genus)
                 || genus != genus_speratus)
    {
        _vacuare(planum);
        (vacuum)_recusare(causa, piscina, "obiectum non aperitur",
            titulus, NIHIL);
    }
    alioquin
    {
        bene = VERUM;
    }
    piscina_destruere(tp);
    redde bene;
}

/* obiectum sigillatum in 'via_sigillata' (L octeti) per frusta in
 * 'via_plana' aperire. quid: causa brevis si FALSUM. */
interior b32
_aperire_in_filum (
              ArcaSitula* s,
                  chorda  titulus,
               ArcaGenus  genus_speratus,
      constans character* via_sigillata,
      constans character* via_plana,
     constans character** quid,
                 Piscina* tp)
{
    FilumOctetorumLector* lector;
           FilumScriptor* scriptor = NIHIL;
               ArcaRivus  rivus;
               ArcaGenus  genus = ARCA_ANULUS;
                      i8  caput[ARCA_CAPUT_MENSURA];
                      i8* capsa;
                     i64  restat;
                     i32  plenum = ARCA_FRUSTUM + ARCA_SIGNUM;
                     i32  magistra;
                     b32  bene;
                     b32  ultimum = FALSUM;

    *quid   = "obiectum non aperitur";
    restat  = (i64)filum_mensura(via_sigillata);
    si (restat < (i64)(ARCA_CAPUT_MENSURA + ARCA_SIGNUM))
    {
        *quid = "obiectum arcae non est";
        redde FALSUM;
    }
    restat -= (i64)ARCA_CAPUT_MENSURA;
    lector = filum_octeti_aperire(via_sigillata, tp);
    si (!lector)
    {
        redde FALSUM;
    }
    arca_rivum_delere(&rivus);
    capsa = (i8*)piscina_allocare(tp, (memoriae_index)plenum);
    si (   !_legere_plene(lector, caput, ARCA_CAPUT_MENSURA)
        || !arca_caput_inspicere(caput, &genus, &magistra))
    {
        *quid = "obiectum arcae non est";
        filum_octeti_claudere(lector);
        redde FALSUM;
    }
    si (genus != genus_speratus)
    {
        *quid = "genus alienum";
        filum_octeti_claudere(lector);
        redde FALSUM;
    }
    bene = arca_aperire_incipere(&rivus, s->anulus, titulus, caput,
        &genus) && genus == genus_speratus;
    si (bene)
    {
        scriptor  = filum_scriptor_aperire(via_plana,
            FILUM_MODUS_CREARE,
            tp);
        bene      = scriptor != NIHIL
            && filum_modum_ponere(via_plana, 0600);
    }
    dum (bene && !ultimum)
    {
        /* frustum ultimum EX MENSURA OBIECTI, numquam ex lectione
         * brevi (arca_forma.h, recensio I1) */
        i32 pars = restat > (i64)plenum ? plenum : (i32)restat;
        s32 plana;

        ultimum  = (i64)pars == restat;
        bene     = pars >= ARCA_SIGNUM
            && _legere_plene(lector, capsa, pars);
        si (bene)
        {
            plana  = arca_aperire_frustum(&rivus, capsa, pars, ultimum);
            bene   = plana >= ZEPHYRUM
                && filum_scriptor_octetos_scribere(scriptor, capsa,
                    (i32)plana);
        }
        restat -= (i64)pars;
    }
    /* obiectum TOTUM est solum si finire VERUM reddit */
    bene = arca_aperire_finire(&rivus) && bene;
    si (bene && filum_octeti_legere(lector, capsa, I) != ZEPHYRUM)
    {
        bene = FALSUM;
    }
    si (scriptor)
    {
        bene = filum_scriptor_sync(scriptor) && bene;
        filum_scriptor_claudere(scriptor);
    }
    filum_octeti_claudere(lector);
    arca_rivum_delere(&rivus);
    memset(capsa, ZEPHYRUM, (size_t)plenum);
    redde bene;
}

b32
arca_situla_capere_in_filum (
             ArcaSitula* s,
                 chorda  titulus,
              ArcaGenus  genus_speratus,
     constans character* via_plana,
                 chorda* causa,
                Piscina* piscina)
{
               Piscina* tp;
       HorreumObjectum  repositum;
          HorreumError  e;
             character  via[VIA_MAXIMA];
    constans character* quid = NIHIL;
                   b32  bene = FALSUM;

    _vacuare(causa);
    si (!_situla_parata(s, VERUM, causa, piscina))
    {
        redde FALSUM;
    }
    si (   !_genus_ponendum(genus_speratus)
        || !_titulus_validus(titulus)
        || !via_plana)
    {
        redde _recusare(causa, piscina,
            "argumentum malum (capere_in_filum)", titulus, NIHIL);
    }
    si (filum_existit(via_plana))
    {
        redde _recusare(causa, piscina, "meta iam exsistit", titulus,
            NIHIL);
    }
    si (!_via_temporaria(s, via))
    {
        redde _recusare(causa, piscina, "directorium operis abest",
            titulus, NIHIL);
    }
    tp = piscina_generare_dynamicum("arca_capere_filum",
        PISCINA_OPERIS);
    si (!horreum_capere_in_filum(s->horreum, s->situla, titulus, via,
            &repositum, &e, tp))
    {
        (vacuum)_recusare(causa, piscina, e.genus == HORREUM_ABEST
            ? "obiectum abest" : "captio defecit", titulus, &e);
    }
    alioquin si (!_aperire_in_filum(s, titulus, genus_speratus, via,
                     via_plana, &quid, tp))
    {
        (vacuum)filum_delere(via_plana);
        (vacuum)_recusare(causa, piscina, quid, titulus, NIHIL);
    }
    alioquin
    {
        bene = VERUM;
    }
    (vacuum)filum_delere(via);
    piscina_destruere(tp);
    redde bene;
}

b32
arca_situla_adest (
    ArcaSitula* s,
        chorda  titulus,
           b32* adest,
           i64* mensura,
        chorda* causa,
       Piscina* piscina)
{
            Piscina* tp;
    HorreumObjectum  repositum;
       HorreumError  e;
                b32  bene = VERUM;

    _vacuare(causa);
    si (adest)
    {
        *adest = FALSUM;
    }
    si (mensura)
    {
        *mensura = ZEPHYRUM;
    }
    si (!adest || !_situla_parata(s, FALSUM, causa, piscina))
    {
        redde FALSUM;
    }
    si (!_titulus_validus(titulus))
    {
        redde _recusare(causa, piscina, "argumentum malum (adest)",
            titulus, NIHIL);
    }
    tp = piscina_generare_dynamicum("arca_adest", LXIV * MXXIV);
    si (horreum_inspicere(s->horreum, s->situla, titulus, &repositum,
        &e,
            tp))
    {
        *adest = VERUM;
        si (mensura)
        {
            *mensura = repositum.mensura;
        }
    }
    alioquin si (e.genus != HORREUM_ABEST)
    {
        bene = _recusare(causa, piscina, "inspectio defecit", titulus,
            &e);
    }
    piscina_destruere(tp);
    redde bene;
}


/* ==================================================
 * obiecta anuli
 * ================================================== */

/* versiones sub "<arca>/claves/" ordine DECRESCENTE (Xar de i32);
 * nomina sine forma neglecta. NIHIL = defectus. */
interior Xar*
_claves_versiones (
    Horreum* h,
     chorda  situla,
     chorda  arca,
     chorda* causa,
    Piscina* p)
{
          chorda  directorium;
             Xar* cruda;
             Xar* exitus;
    HorreumError  e;
             i32  k;

    si (!h || !p || !_identitas_valida(arca))
    {
        _vacuare(&directorium);
        (vacuum)_recusare(causa, p, "identitas arcae mala", directorium,
            NIHIL);
        redde NIHIL;
    }
    directorium  = _cum_cauda(arca, "/claves/", p);
    cruda        = xar_creare(p, (i32)magnitudo(Enumeratum));
    exitus       = xar_creare(p, (i32)magnitudo(i32));
    si (!_enumerare(h, situla, directorium, (i32)directorium.mensura,
            FALSUM, cruda, &e, p))
    {
        (vacuum)_recusare(causa, p, "enumeratio defecit", directorium,
            &e);
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < (i32)xar_numerus(cruda); k++)
    {
        Enumeratum* n      = (Enumeratum*)xar_obtinere(cruda, k);
               i32  locus  = ZEPHYRUM;
               s64  valor;
               i32  j;
               i32  numerus;
               i32  sedes;

        si (   !_decimale_nudum(n->cauda, &locus, VIII, &valor)
            || locus != n->cauda.mensura || valor < (s64)I)
        {
            perge;
        }
        numerus  = (i32)xar_numerus(exitus);
        sedes    = numerus;
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            si (*(i32*)xar_obtinere(exitus, j) < (i32)valor)
            {
                sedes = j;
                frange;
            }
        }
        (vacuum)xar_addere(exitus);
        per (j = numerus; j > sedes; j--)
        {
            *(i32*)xar_obtinere(exitus, j) = *(i32*)xar_obtinere(exitus,
                j - I);
        }
        *(i32*)xar_obtinere(exitus, sedes) = (i32)valor;
    }
    redde exitus;
}

b32
arca_claves_versio_summa (
    Horreum* horreum,
     chorda  situla,
     chorda  arca,
        i32* versio,
     chorda* causa,
    Piscina* piscina)
{
    Xar* versiones;

    _vacuare(causa);
    si (!versio)
    {
        redde FALSUM;
    }
    *versio    = ZEPHYRUM;
    versiones  = _claves_versiones(horreum, situla, arca, causa,
        piscina);
    si (!versiones)
    {
        redde FALSUM;
    }
    si (xar_numerus(versiones) > ZEPHYRUM)
    {
        *versio = *(i32*)xar_obtinere(versiones, ZEPHYRUM);
    }
    redde VERUM;
}

/* anulum sub phrasi sigillare et ut claves/<versio> ponere (solum
 * si abest; obiectum ALIENUM sub numero nostro recusatio est) */
interior b32
_claves_ponere (
                Horreum* h,
                 chorda  situla,
    constans ArcaAnulus* anulus,
     constans character* canonica,
                    i32  versio,
                 chorda* causa,
                Piscina* p)
{
            Piscina* tp = piscina_generare_dynamicum("arca_claves",
                            PISCINA_CLAVIUM);
             chorda arca     = chorda_ex_literis(anulus->arca, tp);
             chorda titulus  = arca_titulus_clavium(arca, versio, tp);
             chorda obiectum;
     HorreumPonendi ponendi;
    HorreumObjectum repositum;
       HorreumError e;
                b32 bene = FALSUM;

    si (titulus.mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, p, "versio clavium mala", titulus,
            NIHIL);
        piscina_destruere(tp);
        redde FALSUM;
    }
    obiectum = arca_anulum_sigillare(anulus, canonica, versio, tp);
    si (obiectum.mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, p, "anulus sigillari nequit", titulus,
            NIHIL);
    }
    alioquin
    {
        _ponenda(&ponendi, VERUM, tp);
        bene = horreum_ponere(h, situla, titulus, obiectum, &ponendi,
            &repositum, &e, tp);
        si (!bene)
        {
            (vacuum)_recusare(causa, p, e.genus == HORREUM_CONDITIO
                ? "claves iam adsunt sub hoc numero (alius scripsit)"
                : "positio clavium defecit", titulus, &e);
        }
    }
    piscina_destruere(tp);
    redde bene;
}

/* claves/<versio> capere et cum phrasi canonica aperire.
 * *retis: defectus captionis (non phrasis). */
interior b32
_claves_capere (
               Horreum* h,
                chorda  situla,
                chorda  arca,
    constans character* canonica,
                   i32  versio,
            ArcaAnulus* anulus,
                   b32* retis,
                chorda* causa,
               Piscina* p)
{
            Piscina* tp = piscina_generare_dynamicum("arca_claves",
                            PISCINA_CLAVIUM);
             chorda titulus = arca_titulus_clavium(arca, versio, tp);
             chorda obiectum;
    HorreumCapiendi capiendi;
    HorreumObjectum repositum;
       HorreumError e;
                b32 bene = FALSUM;

    *retis = FALSUM;
    arca_anulum_delere(anulus);
    memset(&capiendi, ZEPHYRUM, magnitudo(capiendi));
    _vacuare(&obiectum);
    si (!horreum_capere(h, situla, titulus, &capiendi, &obiectum,
            &repositum, &e, tp))
    {
        *retis = VERUM;
        (vacuum)_recusare(causa, p, "captio clavium defecit", titulus,
            &e);
    }
    alioquin
    {
        bene = arca_anulum_aperire(obiectum, chorda_ex_literis(canonica,
            tp), versio, anulus, tp);
        si (   bene
            && (   strlen(anulus->arca) != (size_t)arca.mensura
                || memcmp(anulus->arca, arca.datum,
                (size_t)arca.mensura)
                   != ZEPHYRUM))
        {
            arca_anulum_delere(anulus);
            bene = FALSUM;
        }
    }
    piscina_destruere(tp);
    redde bene;
}

b32
arca_claves_condere (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
             character* phrasis_exitus,
                chorda* causa,
               Piscina* piscina)
{
    ArcaAnulus anulus;
        chorda vacua;
           b32 bene = FALSUM;

    _vacuare(causa);
    _vacuare(&vacua);
    si (phrasis_exitus)
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
    }
    si (!horreum || !via_anuli || !phrasis_exitus || !piscina)
    {
        redde _recusare(causa, piscina, "argumentum malum (condere)",
            vacua, NIHIL);
    }
    si (filum_existit(via_anuli))
    {
        redde _recusare(causa, piscina,
            "filum anuli iam exsistit: arca iam condita est", vacua,
            NIHIL);
    }
    si (   !arca_anulum_creare(&anulus)
        || !arca_phrasim_generare(phrasis_exitus))
    {
        (vacuum)_recusare(causa, piscina, "fons fortuitus defecit",
            vacua, NIHIL);
    }
    alioquin si (_claves_ponere(horreum, situla, &anulus,
                 phrasis_exitus,
                     I, causa, piscina))
    {
        /* situla prima, deinde filum */
        bene = arca_anulum_in_filum(&anulus, via_anuli);
        si (!bene)
        {
            (vacuum)_recusare(causa, piscina,
                "filum anuli scribi nequit (claves/1 in situla manet"
                " sine usu)", vacua, NIHIL);
        }
    }
    si (!bene)
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
    }
    arca_anulum_delere(&anulus);
    redde bene;
}

b32
arca_claves_aperire (
       Horreum* horreum,
        chorda  situla,
        chorda  arca,
        chorda  phrasis_scripta,
    ArcaAnulus* anulus,
           i32* versio,
           i32* versio_summa,
        chorda* causa,
       Piscina* piscina)
{
    character  canonica[ARCA_PHRASIS_MENSURA];
       chorda  vacua;
          Xar* versiones;
          i32  k;
          b32  bene = FALSUM;

    _vacuare(causa);
    _vacuare(&vacua);
    si (versio)
    {
        *versio = ZEPHYRUM;
    }
    si (versio_summa)
    {
        *versio_summa = ZEPHYRUM;
    }
    si (anulus)
    {
        arca_anulum_delere(anulus);
    }
    si (!horreum || !anulus || !piscina)
    {
        redde _recusare(causa, piscina, "argumentum malum (aperire)",
            vacua, NIHIL);
    }
    /* phrasis male scripta ANTE ullam petitionem recusatur */
    si (!arca_phrasim_normare(phrasis_scripta, canonica))
    {
        redde _recusare(causa, piscina, "phrasis male scripta", vacua,
            NIHIL);
    }
    versiones = _claves_versiones(horreum, situla, arca, causa,
        piscina);
    si (!versiones)
    {
        memset(canonica, ZEPHYRUM, magnitudo(canonica));
        redde FALSUM;
    }
    si (xar_numerus(versiones) == ZEPHYRUM)
    {
        memset(canonica, ZEPHYRUM, magnitudo(canonica));
        redde _recusare(causa, piscina, "claves in situla desunt", arca,
            NIHIL);
    }
    si (versio_summa)
    {
        *versio_summa = *(i32*)xar_obtinere(versiones, ZEPHYRUM);
    }
    /* a summa deorsum; defectus retis numquam ad veterem labitur */
    per (k = ZEPHYRUM; k < (i32)xar_numerus(versiones) && !bene; k++)
    {
        i32 n = *(i32*)xar_obtinere(versiones, k);
        b32 retis;

        bene = _claves_capere(horreum, situla, arca, canonica, n,
            anulus, &retis, causa, piscina);
        si (bene && versio)
        {
            *versio = n;
        }
        si (!bene && retis)
        {
            frange;
        }
    }
    memset(canonica, ZEPHYRUM, magnitudo(canonica));
    si (!bene && causa && causa->mensura == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina,
            "phrasis nullam versionem clavium aperit", arca, NIHIL);
    }
    redde bene;
}

/* b anulum a continet et superat: eadem arca et nomina, magistrae a
 * initium magistrarum b sunt */
interior b32
_anulus_extendit (
    constans ArcaAnulus* a,
    constans ArcaAnulus* b)
{
    redde strcmp(a->arca, b->arca) == ZEPHYRUM
        && memcmp(a->nomina, b->nomina, ARCA_CLAVIS) == ZEPHYRUM
        && a->numerus >= I && b->numerus >= a->numerus
        && b->numerus <= ARCA_MAGISTRAE_MAXIMAE
        && memcmp(a->magistrae, b->magistrae, (size_t)a->numerus
           * ARCA_CLAVIS) == ZEPHYRUM;
}

b32
arca_claves_magistram_addere (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
                chorda  phrasis_scripta,
                   i32* versio,
                chorda* causa,
               Piscina* piscina)
{
    ArcaAnulus  fili;
    ArcaAnulus  situlae;
     character  canonica[ARCA_PHRASIS_MENSURA];
        chorda  vacua;
        chorda  arca;
           Xar* versiones;
           i32  summa;
           b32  retis;
           b32  bene = FALSUM;

    _vacuare(causa);
    _vacuare(&vacua);
    si (versio)
    {
        *versio = ZEPHYRUM;
    }
    si (!horreum || !via_anuli || !piscina)
    {
        redde _recusare(causa, piscina,
            "argumentum malum (magistram addere)", vacua, NIHIL);
    }
    arca_anulum_delere(&situlae);
    si (!arca_anulum_ex_filo(via_anuli, &fili))
    {
        redde _recusare(causa, piscina, "filum anuli non legitur",
            vacua,
            NIHIL);
    }
    si (!arca_phrasim_normare(phrasis_scripta, canonica))
    {
        arca_anulum_delere(&fili);
        redde _recusare(causa, piscina, "phrasis male scripta", vacua,
            NIHIL);
    }
    arca       = chorda_ex_literis(fili.arca, piscina);
    versiones  = _claves_versiones(horreum, situla, arca, causa,
        piscina);
    si (versiones && xar_numerus(versiones) == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina, "claves in situla desunt",
            arca, NIHIL);
    }
    alioquin si (versiones)
    {
        summa = *(i32*)xar_obtinere(versiones, ZEPHYRUM);
        si (!_claves_capere(horreum, situla, arca, canonica, summa,
                &situlae, &retis, causa, piscina))
        {
            si (!retis)
            {
                (vacuum)_recusare(causa, piscina,
                    "phrasis versionem summam clavium non aperit",
                    arca_titulus_clavium(arca, summa, piscina), NIHIL);
            }
        }
        alioquin si (!_anulus_extendit(&fili, &situlae))
        {
            (vacuum)_recusare(causa, piscina,
                "anulus fili et anulus situlae discrepant",
                arca_titulus_clavium(arca, summa, piscina), NIHIL);
        }
        alioquin si (situlae.numerus > fili.numerus)
        {
            /* ruina prior post positionem: filum completur */
            bene = arca_anulum_in_filum(&situlae, via_anuli);
            si (!bene)
            {
                (vacuum)_recusare(causa, piscina,
                    "filum anuli scribi nequit", vacua, NIHIL);
            }
            alioquin si (versio)
            {
                *versio = summa;
            }
        }
        alioquin si (   summa >= ARCA_VERSIO_MAXIMA
                     || !arca_anulum_magistram_addere(&fili))
        {
            (vacuum)_recusare(causa, piscina,
                "magistra addi nequit (anulus plenus aut fons deficit)",
                vacua, NIHIL);
        }
        alioquin si (_claves_ponere(horreum, situla, &fili, canonica,
                         summa + I, causa, piscina))
        {
            bene = arca_anulum_in_filum(&fili, via_anuli);
            si (!bene)
            {
                (vacuum)_recusare(causa, piscina,
                    "filum anuli scribi nequit (situla iam tenet:"
                    " iterum curre)", vacua, NIHIL);
            }
            alioquin si (versio)
            {
                *versio = summa + I;
            }
        }
    }
    memset(canonica, ZEPHYRUM, magnitudo(canonica));
    arca_anulum_delere(&fili);
    arca_anulum_delere(&situlae);
    redde bene;
}

b32
arca_claves_phrasim_mutare (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
             character* phrasis_exitus,
                   i32* versio,
                chorda* causa,
               Piscina* piscina)
{
    ArcaAnulus  fili;
        chorda  vacua;
        chorda  arca;
           Xar* versiones;
           i32  summa;
           b32  bene = FALSUM;

    _vacuare(causa);
    _vacuare(&vacua);
    si (versio)
    {
        *versio = ZEPHYRUM;
    }
    si (phrasis_exitus)
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
    }
    si (!horreum || !via_anuli || !phrasis_exitus || !piscina)
    {
        redde _recusare(causa, piscina,
            "argumentum malum (phrasim mutare)", vacua, NIHIL);
    }
    si (!arca_anulum_ex_filo(via_anuli, &fili))
    {
        redde _recusare(causa, piscina, "filum anuli non legitur",
            vacua,
            NIHIL);
    }
    arca       = chorda_ex_literis(fili.arca, piscina);
    versiones  = _claves_versiones(horreum, situla, arca, causa,
        piscina);
    si (versiones && xar_numerus(versiones) == ZEPHYRUM)
    {
        (vacuum)_recusare(causa, piscina, "claves in situla desunt",
            arca, NIHIL);
    }
    alioquin si (versiones)
    {
        summa = *(i32*)xar_obtinere(versiones, ZEPHYRUM);
        si (   summa >= ARCA_VERSIO_MAXIMA
            || !arca_phrasim_generare(phrasis_exitus))
        {
            (vacuum)_recusare(causa, piscina,
                "phrasis generari nequit", vacua, NIHIL);
        }
        alioquin
        {
            bene = _claves_ponere(horreum, situla, &fili,
                phrasis_exitus, summa + I, causa, piscina);
            si (bene && versio)
            {
                *versio = summa + I;
            }
        }
    }
    si (!bene)
    {
        memset(phrasis_exitus, ZEPHYRUM, ARCA_PHRASIS_MENSURA);
    }
    arca_anulum_delere(&fili);
    redde bene;
}


/* ==================================================
 * memoria localis
 * ================================================== */

/* "<praefixum><decimale>\n" ab *locus */
interior b32
_lineam_numeri (
                chorda  textus,
                   i32* locus,
    constans character* praefixum,
                   i32  latitudo,
                   s64* valor)
{
    i32 n = (i32)strlen(praefixum);

    si (   *locus + n > textus.mensura
        || memcmp(textus.datum + *locus, praefixum, (size_t)n)
           != ZEPHYRUM)
    {
        redde FALSUM;
    }
    *locus += n;
    si (   !_decimale_nudum(textus, locus, latitudo, valor)
        || *locus >= textus.mensura || textus.datum[*locus] != '\n')
    {
        redde FALSUM;
    }
    (*locus)++;
    redde VERUM;
}

b32
arca_memoria_legere (
    constans character* via,
                chorda* incarnatio,
          ArcaTerminus* terminus,
               Piscina* piscina)
{
    hic_manens constans character caput[] = ARCA_MEMORIA_LINEA
                                            "\nincarnatio ";
                           chorda textus;
                           chorda identitas;
                     ArcaTerminus t;
                              i32 locus = (i32)magnitudo(caput) - I;
                              i32 finis;
                              s64 k;

    _vacuare(incarnatio);
    si (   !via || !incarnatio || !terminus || !piscina
        || !filum_existit(via))
    {
        redde FALSUM;
    }
    textus = filum_legere_totum(via, piscina);
    si (   !textus.datum || textus.mensura <= locus
        || textus.mensura > MXXIV
        || memcmp(textus.datum, caput, (size_t)locus) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    finis = locus;
    dum (finis < textus.mensura && textus.datum[finis] != '\n')
    {
        finis++;
    }
    identitas = chorda_sectio(textus, locus, finis);
    si (finis == textus.mensura || !_identitas_valida(identitas))
    {
        redde FALSUM;
    }
    locus = finis + I;
    si (   !_lineam_numeri(textus, &locus, "k ", LATITUDO_K, &k)
        || !_lineam_numeri(textus, &locus, "m ", LATITUDO_NUMERI, &t.m)
        || !_lineam_numeri(textus, &locus, "b ", LATITUDO_NUMERI, &t.b)
        || locus != textus.mensura)
    {
        redde FALSUM;
    }
    t.k          = (i32)k;
    *terminus    = t;
    *incarnatio  = chorda_transcribere(identitas, piscina);
    redde VERUM;
}

b32
arca_memoria_scribere (
       constans character* via,
                   chorda  incarnatio,
    constans ArcaTerminus* terminus)
{
    character textus[CCLVI];
    character novum[VIA_MAXIMA];

    si (   !via || strlen(via) + VIII > (size_t)VIA_MAXIMA
        || !_identitas_valida(incarnatio)
        || !_terminus_validus(terminus, ZEPHYRUM))
    {
        redde FALSUM;
    }
    sprintf(textus,
        ARCA_MEMORIA_LINEA "\nincarnatio %.*s\nk %lu\nm %ld\n"
        "b %ld\n", (integer)incarnatio.mensura,
        (constans character*)incarnatio.datum,
        (insignatus longus)terminus->k, (longus)terminus->m,
        (longus)terminus->b);
    sprintf(novum, "%s.novum", via);
    si (!filum_scribere_literis(novum, textus))
    {
        (vacuum)filum_delere(novum);
        redde FALSUM;
    }
    si (!filum_movere(novum, via))
    {
        (vacuum)filum_delere(novum);
        redde FALSUM;
    }
    redde VERUM;
}
