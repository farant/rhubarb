/* praeparator.c - praeparatio contextus communis (vide .h)
 *
 * Implementationes ex sessio.c levatae (exemplar recentissimum -
 * sanationem latinae-in-systemate fert). Receptum percursus fidele.
 */

#include "postulata_posix.h"
#include "praeparator.h"

#include "latina.h"
#include "chorda.h"
#include "tabula_dispersa.h"
#include "xar.h"
#include "iter_directoria.h"
#include "nexus_ordines.h"
#include "silva_lexicon.h"
#include "lectiones.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

character*
praeparator_plagulam_legere (
               Piscina* piscina,
    constans character* via,
    insignatus integer* mensura_out)
{
         FILE* pl = lectiones_fopen(via, "rb");
         long  mensura_l;
    character* textus;

    *mensura_out = ZEPHYRUM;
    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    fseek(pl, 0L, SEEK_END);
    mensura_l = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    si (mensura_l < 0L)
    {
        fclose(pl);
        redde NIHIL;
    }
    textus = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura_l > 0L ? mensura_l + 1L : I));
    si (   textus == NIHIL
        || (mensura_l > 0L
            && fread(textus, I, (memoriae_index)mensura_l, pl)
                != (memoriae_index)mensura_l))
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);
    textus[mensura_l]  = '\0';
    *mensura_out       = (insignatus integer)mensura_l;
    redde textus;
}

longus
praeparator_tempus_plagulae (
    constans character* via)
{
    structura stat indicium;

    si (via == NIHIL || lectiones_stat(via, &indicium) != ZEPHYRUM)
    {
        redde 0L;
    }
    redde (longus)indicium.st_mtime;
}


/* ==================================================
 * capita praebere (ambulatio dirent; basename primus-vincit)
 * ================================================== */

/* tempus capitis commemorare (via copiatur in piscinam - fontes
 * saepe in quadris effimeris) */
interior vacuum
_tempus_commemorare (
           Praeparatio* p,
               Piscina* piscina_capitum,
    constans character* via)
{
    PraeparatorCaputTempus* introitus;
            memoriae_index  m;
                 character* copia;

    si (p->tempora_capitum == NIHIL)
    {
        redde;
    }
    m      = strlen(via);
    copia  = (character*)piscina_allocare(piscina_capitum, m + I);
    si (copia == NIHIL)
    {
        redde;
    }
    memcpy(copia, via, m + I);
    introitus = (PraeparatorCaputTempus*)xar_addere(
        p->tempora_capitum);
    si (introitus != NIHIL)
    {
        introitus->via     = copia;
        introitus->tempus  = praeparator_tempus_plagulae(copia);
    }
}

interior b32
_praetermittendum (
    constans character* titulus)
{
    redde (strcmp(titulus, "build") == ZEPHYRUM
        || strcmp(titulus, ".git") == ZEPHYRUM
        || strcmp(titulus, "results") == ZEPHYRUM
        || strcmp(titulus, "node_modules") == ZEPHYRUM)
        ? VERUM : FALSUM;
}

/* candidatus capitis: via plena (copia in piscinam capitum), clavis
 * radici-relativa et basename in eandem copiam spectantes */
nomen structura {
             character* via_plena;
    constans character* clavis;
    constans character* basis;
} PraeparatorCaputCandidatus;

/* ambulatio: candidata colligere (directoria commemorata dum
 * ambulatur - inventio capitum novorum per mtime parentis) */
/* ambulatio: candidata colligere (directoria commemorata dum
 * ambulatur - inventio capitum novorum per mtime parentis). Per
 * directorium_ambulare (iter_directoria - enumeratio in libro
 * lectionum notatur; olim gyrus opendir manu scriptus); callback
 * directoria ipse videt, quia quodque commemorandum est. */
nomen structura {
       Praeparatio* p;
           Piscina* piscina_capitum;
               Xar* candidata;
    memoriae_index  radix_m;
           Piscina* piscina;   /* ambulationis (temporaria) */
} PraeparatorAmbulatio;

interior s32
_introitus_capitum (
                           chorda  via_plena,
    constans DirectoriumIntroitus* introitus,
                           vacuum* contextus)
{
    PraeparatorAmbulatio* a = (PraeparatorAmbulatio*)contextus;
               character* titulus = chorda_ut_cstr(introitus->titulus,
                                        a->piscina);
               character* via_plena_l = chorda_ut_cstr(via_plena,
                                            a->piscina);
          memoriae_index m;

    si (titulus == NIHIL || via_plena_l == NIHIL)
    {
        redde DIRECTORIUM_AMBULATOR_PERGE;
    }
    si (_praetermittendum(titulus))
    {
        redde DIRECTORIUM_AMBULATOR_PRAETERMITTE;
    }
    si (introitus->genus == INTROITUS_DIRECTORIUM)
    {
        si (introitus->est_nexus)
        {
            redde DIRECTORIUM_AMBULATOR_PRAETERMITTE;
        }
        /* DIRECTORIUM ipsum commemoratur (2026-07-14, inventio
         * capitum NOVORUM): plagula nova/deleta/renominata mtime
         * directorii parentis pulsat (POSIX) - caput_stalum ita
         * creationem videt, quam tempora capitum notorum sola videre
         * non possunt. ANTE percursum stat-atur: creatio durante
         * ambulatione proximo examine detegitur (conservativum). */
        _tempus_commemorare(a->p, a->piscina_capitum, via_plena_l);
        redde DIRECTORIUM_AMBULATOR_PERGE;
    }
    m = strlen(titulus);
    si (   m              >= III && titulus[m - II] == '.'
        && titulus[m - I] == 'h')
    {
        PraeparatorCaputCandidatus* c;
                    memoriae_index  mv = strlen(via_plena_l);
                         character* copia;

        copia = (character*)piscina_allocare(a->piscina_capitum,
            mv + I);
        si (copia == NIHIL)
        {
            redde DIRECTORIUM_AMBULATOR_PERGE;
        }
        memcpy(copia, via_plena_l, mv + I);
        c = (PraeparatorCaputCandidatus*)xar_addere(a->candidata);
        si (c == NIHIL)
        {
            redde DIRECTORIUM_AMBULATOR_PERGE;
        }
        c->via_plena = copia;
        /* clavis = via RADICI-RELATIVA (01KYJ6740K): expansor
         * canonicam + basename seponit; resolutio
         * includenti-relativa viam plenam petit. Spatium viarum
         * legati radici-relativum est (ordines, extenta) - clavis
         * absoluta ei aliena esset; valores viae_capitum absoluti
         * manent (URIs) */
        c->clavis = copia;
        si (   a->radix_m > ZEPHYRUM && mv > a->radix_m + I
            && copia[a->radix_m] == '/')
        {
            c->clavis = copia + a->radix_m + I;
        }
        c->basis = copia + mv - m;
    }
    redde DIRECTORIUM_AMBULATOR_PERGE;
}

interior vacuum
_capita_colligere (
           Praeparatio* p,
               Piscina* piscina_capitum,
                   Xar* candidata,
    constans character* via,
        memoriae_index  radix_m)
{
    PraeparatorAmbulatio a;
      DirectoriumFiltrum filtrum = directorium_filtrum_omnia();

    si (!directorium_existit(via))
    {
        redde;
    }
    a.p                = p;
    a.piscina_capitum  = piscina_capitum;
    a.candidata        = candidata;
    a.radix_m          = radix_m;
    a.piscina          = piscina_generare_dynamicum(
        "praeparator_ambulatio", 1048576);
    si (a.piscina == NIHIL)
    {
        redde;
    }
    /* radix ipsa quoque commemoratur (ut directoria infra) */
    _tempus_commemorare(p, piscina_capitum, via);
    (vacuum)directorium_ambulare(via, &filtrum, _introitus_capitum, &a,
        a.piscina);
    piscina_destruere(a.piscina);
}

/* ordo praebitionis: gradus (nexus_ordines_capitis_gradus super
 * clavi radici-relativa), deinde canonicus - eadem lex ac sweep */
interior s32
_candidata_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans PraeparatorCaputCandidatus* ca =
        (constans PraeparatorCaputCandidatus*)a;
    constans PraeparatorCaputCandidatus* cb =
        (constans PraeparatorCaputCandidatus*)b;
    insignatus integer ga = nexus_ordines_capitis_gradus(ca->clavis);
    insignatus integer gb = nexus_ordines_capitis_gradus(cb->clavis);
               integer d;

    si (ga != gb)
    {
        redde (ga < gb) ? -I : I;
    }
    d = strcmp(ca->clavis, cb->clavis);
    redde (d < ZEPHYRUM) ? -I : (d > ZEPHYRUM ? I : ZEPHYRUM);
}

/* caput unum praebere (clavis visa = praetermissum) */
interior vacuum
_caput_praebere (
                            Praeparatio* p,
                                Piscina* piscina_capitum,
                         TabulaDispersa* visa,
    constans PraeparatorCaputCandidatus* c)
{
                chorda  clavis;
             character* textus;
    insignatus integer  mensura;

    clavis = chorda_ex_literis(c->clavis, piscina_capitum);
    si (tabula_dispersa_continet(visa, clavis))
    {
        redde;
    }
    textus = praeparator_plagulam_legere(piscina_capitum,
        c->via_plena, &mensura);
    si (textus == NIHIL)
    {
        redde;
    }
    si (!silva_contextus_praebere(p->ctx, c->clavis, textus,
            mensura))
    {
        redde;
    }
    (vacuum)tabula_dispersa_inserere(visa, clavis, NIHIL);
    _tempus_commemorare(p, piscina_capitum, c->via_plena);
    /* basename -> via absoluta (saltus in capita: legatus definitio
     * URIs inde struit). Clavis BASENAME manet quamvis praebitio via
     * plena clavetur (01KYJ6740K) - primus vincit, ut ante */
    si (p->viae_capitum != NIHIL)
    {
        chorda basis = chorda_ex_literis(c->basis, piscina_capitum);

        si (!tabula_dispersa_continet(p->viae_capitum, basis))
        {
            (vacuum)tabula_dispersa_inserere(p->viae_capitum, basis,
                (vacuum*)c->via_plena);
        }
    }
}

/* capita praeparare: colligere, ordinare GRADU PRAEBITIONIS
 * (2026-09-07, quaestio 01M1TD1FMFT3: ordine readdir fixtura briar
 * latina.h DECURTATUM ante include/ praeberi poterat - eadem lex ac
 * sweep, superpositio a sweep divergere non potest), praebere */
interior vacuum
_capita_praeparare (
           Praeparatio* p,
               Piscina* piscina_capitum,
        TabulaDispersa* visa,
    constans character* via,
        memoriae_index  radix_m)
{
    Xar* candidata = xar_creare(piscina_capitum,
        (i32)magnitudo(PraeparatorCaputCandidatus));
    i32 n;
    i32 k;

    si (candidata == NIHIL)
    {
        redde;
    }
    _capita_colligere(p, piscina_capitum, candidata, via, radix_m);
    xar_ordinare(candidata, _candidata_comparare);
    n = xar_numerus(candidata);
    per (k = ZEPHYRUM; k < n; k++)
    {
        _caput_praebere(p, piscina_capitum, visa,
            (constans PraeparatorCaputCandidatus*)xar_obtinere(
                candidata, k));
    }
}


/* ==================================================
 * praeparare / destruere
 * ================================================== */

integer
praeparator_praeparare (
                         Praeparatio* p,
                             Piscina* piscina_capitum,
    constans PraeparatorConfiguratio* cfg)
{
    si (p == NIHIL || piscina_capitum == NIHIL || cfg == NIHIL)
    {
        redde ZEPHYRUM;
    }
    memset(p, ZEPHYRUM, magnitudo(Praeparatio));
    p->piscina = silva_piscina_generare_dynamicum(
        "praeparator_silva", 67108864);
    si (p->piscina == NIHIL)
    {
        redde ZEPHYRUM;
    }
    p->ctx = silva_contextus_creare(p->piscina);
    si (p->ctx == NIHIL)
    {
        redde ZEPHYRUM;
    }
    si (cfg->radix == NIHIL)
    {
        redde I;   /* sine systemate et capitibus - contextus nudus */
    }
    p->tempora_capitum = xar_creare(piscina_capitum,
        (i32)magnitudo(PraeparatorCaputTempus));

    /* systema: ISO [+POSIX totum-aut-derivatum +externa] [+latina]
     * concatenata in TEXTUM UNUM - lexicon = canalis macrorum;
     * typedefs per parsuram systematis + oraculum fluunt (lectio
     * chunk B: lexicon separatum custodem definit -> inclusio vera
     * tacet -> typedefs evanescunt). Compositio POSIX/externa in
     * silva_lexicon UNO loco (design B 2026-07-27, eadem quam
     * examen/percursus): cum_posix totum onerat ut ante (escape);
     * fons_plagulae sectiones ex inclusionibus plagulae derivat
     * blocosque externa eius excerpit. */
    {
                 character  via_sys[600];
        constans character* hospes = (cfg->hospes != NIHIL)
            ? cfg->hospes : silva_lexicon_hospes_nativus();
        insignatus integer  m_iso  = ZEPHYRUM;
        insignatus integer  m_px   = ZEPHYRUM;
                 character* fons_sys;
        insignatus integer  mensura_sys;

        sprintf(via_sys, "%s/silva/fontes/systema_c89.h",
            cfg->radix);
        fons_sys = praeparator_plagulam_legere(piscina_capitum,
            via_sys, &m_iso);
        si (fons_sys == NIHIL)
        {
            redde ZEPHYRUM;
        }
        _tempus_commemorare(p, piscina_capitum, via_sys);
        /* caput C89 pro hospite (M6 II.2): supplementum sectiones
         * hospitis substituit et vigilatur ut plagula communis;
         * compositum in piscinam capitum exscribitur (fons_sys
         * mutabilis manet) */
        {
            constans character* via_hospitis =
                silva_lexicon_hospitis_via_c89(hospes);

            si (via_hospitis != NIHIL)
            {
                          character  causa[CCLVI];
                 insignatus integer  m_hospitis   = ZEPHYRUM;
                                i32  m_compositi  = ZEPHYRUM;
                 constans character* compositum;
                          character* fons_hospitis;
                          character* exscriptum;

                sprintf(via_sys, "%s/%s", cfg->radix, via_hospitis);
                fons_hospitis = praeparator_plagulam_legere(
                    piscina_capitum, via_sys, &m_hospitis);
                si (fons_hospitis == NIHIL)
                {
                    redde ZEPHYRUM;
                }
                _tempus_commemorare(p, piscina_capitum, via_sys);
                compositum = silva_lexicon_hospitis_componere(
                    p->piscina, fons_sys, (i32)m_iso, fons_hospitis,
                    (i32)m_hospitis, &m_compositi, NIHIL, causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "praeparator: caput C89 hospitis:"
                        " %s\n", causa);
                    redde ZEPHYRUM;
                }
                exscriptum = (character*)piscina_allocare(
                    piscina_capitum,
                    (memoriae_index)m_compositi + I);
                si (exscriptum == NIHIL)
                {
                    redde ZEPHYRUM;
                }
                memcpy(exscriptum, compositum,
                    (memoriae_index)m_compositi);
                exscriptum[m_compositi] = '\0';
                fons_sys = exscriptum;
                m_iso = (insignatus integer)m_compositi;
            }
        }
        mensura_sys = m_iso;
        /* POSIX SEMPER lectus et vigilatus (etiam si systema basis
         * eum non texit): consumptores clavem derivationis ex
         * p->fons_posix legunt, et staleness editiones eius videt
         * antequam praeparatio derivata mendax fiat */
        sprintf(via_sys, "%s/silva/fontes/systema_posix.h",
            cfg->radix);
        p->fons_posix = praeparator_plagulam_legere(piscina_capitum,
            via_sys, &m_px);
        si (p->fons_posix == NIHIL)
        {
            redde ZEPHYRUM;
        }
        p->mensura_posix = m_px;
        _tempus_commemorare(p, piscina_capitum, via_sys);
        /* lexicon hospitis (M6 I.3): supplementum hospitis sectiones
         * textus communis substituit (macos supplemento caret);
         * fons_posix inde COMPOSITUS est, et supplementum vigilatur
         * ut plagula communis */
        {
            constans character* via_hospitis =
                silva_lexicon_hospitis_via(hospes);

            si (via_hospitis != NIHIL)
            {
                          character  causa[CCLVI];
                 insignatus integer  m_hospitis   = ZEPHYRUM;
                                i32  m_compositi  = ZEPHYRUM;
                 constans character* compositum;
                          character* fons_hospitis;

                sprintf(via_sys, "%s/%s", cfg->radix, via_hospitis);
                fons_hospitis = praeparator_plagulam_legere(
                    piscina_capitum, via_sys, &m_hospitis);
                si (fons_hospitis == NIHIL)
                {
                    redde ZEPHYRUM;
                }
                _tempus_commemorare(p, piscina_capitum, via_sys);
                compositum = silva_lexicon_hospitis_componere(
                    p->piscina, p->fons_posix, (i32)m_px,
                    fons_hospitis, (i32)m_hospitis, &m_compositi, NIHIL,
                    causa, CCLVI);
                si (compositum == NIHIL)
                {
                    fprintf(stderr, "praeparator: lexicon hospitis:"
                        " %s\n", causa);
                    redde ZEPHYRUM;
                }
                p->fons_posix     = compositum;
                m_px              = (insignatus integer)m_compositi;
                p->mensura_posix  = m_px;
            }
        }
        /* hospes servatur: consumptor qui DEMITTIT (sessio,
         * vindex_onerator) inde indicem capitum absentium ponit -
         * demissio_capita_absentia_ex_lexico(fons_posix, hospes).
         * Praeparator ipse demissionem non novit (legatus sine ea
         * nectitur). */
        p->hospes = hospes;
        si (cfg->cum_posix || cfg->fons_plagulae != NIHIL)
        {
            character* compositum;
                  i32  m_comp   = ZEPHYRUM;
                  b32  fractum  = FALSUM;

            compositum = silva_lexicon_componere(fons_sys,
                (i32)m_iso, p->fons_posix, (i32)m_px,
                cfg->fons_plagulae, (i32)cfg->mensura_plagulae,
                cfg->cum_posix ? VERUM : FALSUM, piscina_capitum,
                &m_comp, cfg->via_plagulae != NIHIL
                    ? cfg->via_plagulae : "(plagula)", &fractum);
            si (fractum || compositum == NIHIL)
            {
                /* externa fracta: nuntius iam in stderr; iudicium
                 * mundum ex annotatione prava numquam */
                redde ZEPHYRUM;
            }
            fons_sys     = compositum;
            mensura_sys  = (insignatus integer)m_comp;
        }
        si (cfg->cum_latina)
        {
            insignatus integer  m_lat = ZEPHYRUM;
                     character* fons_lat;
                     character* iunctum;

            sprintf(via_sys, "%s/include/latina.h", cfg->radix);
            fons_lat = praeparator_plagulam_legere(piscina_capitum,
                via_sys, &m_lat);
            si (fons_lat == NIHIL)
            {
                redde ZEPHYRUM;
            }
            _tempus_commemorare(p, piscina_capitum, via_sys);
            iunctum = (character*)piscina_allocare(piscina_capitum,
                (memoriae_index)(mensura_sys + m_lat + II));
            si (iunctum == NIHIL)
            {
                redde ZEPHYRUM;
            }
            memcpy(iunctum, fons_sys, (memoriae_index)mensura_sys);
            iunctum[mensura_sys] = '\n';
            memcpy(iunctum + mensura_sys + I, fons_lat,
                (memoriae_index)m_lat);
            mensura_sys           = mensura_sys + I + m_lat;
            iunctum[mensura_sys]  = '\0';
            fons_sys              = iunctum;
        }
        si (!silva_contextus_lexicon_addere(p->ctx, "systema_c89.h",
                fons_sys, mensura_sys))
        {
            redde ZEPHYRUM;
        }
        p->systema_parsura = silva_c89_parsare(p->piscina,
            "systema_c89.h", fons_sys, mensura_sys, NIHIL);
        si (   p->systema_parsura == NIHIL
            || p->systema_parsura->numerus_errorum > ZEPHYRUM)
        {
            redde ZEPHYRUM;
        }
        p->systema_semantica = silva_c89_semantica_analysare(
            p->piscina, p->systema_parsura);
        si (p->systema_semantica == NIHIL)
        {
            redde ZEPHYRUM;
        }
    }

    si (!cfg->sine_capitibus)
    {
        TabulaDispersa* visa = tabula_dispersa_creare_chorda(
            piscina_capitum, DXII);

        p->viae_capitum = tabula_dispersa_creare_chorda(
            piscina_capitum, DXII);
        si (visa != NIHIL)
        {
            _capita_praeparare(p, piscina_capitum, visa, cfg->radix,
                strlen(cfg->radix));
        }
    }
    redde I;
}

vacuum
praeparator_destruere (
    Praeparatio* p)
{
    si (p == NIHIL)
    {
        redde;
    }
    si (p->piscina != NIHIL)
    {
        silva_piscina_destruere(p->piscina);
    }
    memset(p, ZEPHYRUM, magnitudo(Praeparatio));
}


/* ==================================================
 * receptum bis-analysis (percursus fidele)
 * ================================================== */

SilvaSemantica*
praeparator_analysare (
    constans Praeparatio*  p,
            SilvaPiscina*  effimera,
      constans character*  via,
      constans character*  fons,
      insignatus integer   mensura,
            SilvaParsura** parsura_out)
{
    SilvaOraculum* oraculum;
    SilvaParsura* parsura;
    SilvaSemantica* sem;

    *parsura_out = NIHIL;
    si (p == NIHIL || effimera == NIHIL)
    {
        redde NIHIL;
    }
    oraculum = silva_oraculum_creare(effimera);
    si (oraculum != NIHIL && p->systema_semantica != NIHIL)
    {
        (vacuum)silva_c89_semantica_oraculum_augere(
            p->systema_semantica, oraculum);
    }
    parsura = silva_c89_parsare_cum_contextu(effimera, p->ctx, via,
        fons, mensura, oraculum);
    si (   parsura            == NIHIL || !parsura->successus
        || parsura->commissio == NIHIL)
    {
        redde NIHIL;
    }
    sem = silva_c89_semantica_analysare_clausa(effimera, parsura,
        p->systema_parsura, oraculum, SILVA_CLAUSURA_ORDINARIA, NIHIL);
    *parsura_out = parsura;
    redde sem;
}

constans character*
praeparator_caput_stalum (
    constans Praeparatio* p)
{
    i32 n;
    i32 i;

    si (p == NIHIL || p->tempora_capitum == NIHIL)
    {
        redde NIHIL;
    }
    n = xar_numerus(p->tempora_capitum);
    per (i = ZEPHYRUM; i < n; i++)
    {
        constans PraeparatorCaputTempus* introitus =
            (constans PraeparatorCaputTempus*)xar_obtinere(
                p->tempora_capitum, i);

        /* identitas cum se ipso: differentia quaevis (etiam retro -
         * git checkout) = stalum */
        si (   introitus != NIHIL
            && praeparator_tempus_plagulae(introitus->via)
                   != introitus->tempus)
        {
            redde introitus->via;
        }
    }
    redde NIHIL;
}
