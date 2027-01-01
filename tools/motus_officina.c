/* tools/motus_officina.c - MOTUUM OFFICINA: gestus figurae in pagina
 * mutantur, ludus currens sequitur
 *
 * Usus: bin/motus_officina heroes/NAME.stml [-portus N]
 *   deinde in navigatro: http://127.0.0.1:N/   (ordinarie 8790)
 *
 * Pagina eadem est ac inspectoris (tools/motus_charta.html); quia hic
 * servus respondet, habitus quoque mutari possunt. Mutatio quaeque
 * statim in plagulam scribitur (heros_gestus.h): ludus cum -figura
 * eadem plagula eam intra quartam secundae partem ostendit. Plagula
 * quam lector recusat numquam scribitur.
 *
 * Servus solum huic machinae patet; quae scribunt caput proprium
 * poscunt, ne pagina aliena scribat.
 */

/* <aedilis obiectum="build/fabrica/provenientia/motus_officina.c"/> */

#include "latina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "heros.h"
#include "heros_descriptio.h"
#include "heros_gestus.h"
#include "heros_mores.h"
#include "heros_motus.h"
#include "hospitium.h"
#include "motus_acta.h"
#include "motus_charta.h"
#include "motus_iudex.h"
#include "piscina.h"
#include "provenientia.h"
#include "sceletus.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXEMPLAR        "tools/motus_charta.html"
#define PORTUS          8790
#define VITIA_MAXIMA    CXXVIII
#define NOTAE_MAXIMAE   CC
#define VIA_MAXIMA      CCLVI

nomen structura {
      character  via[VIA_MAXIMA];
      character  directorium[VIA_MAXIMA];
      character  titulus[VIA_MAXIMA];
        Piscina* piscina;      /* figurae; cum ea vacatur */
    HerosFigura  figura;
       Sceletus  sceletus;
} Officina;

externus constans ProvenientiaRelatio provenientia_motus_officina;

hic_manens Officina officina;

/* causam in @causa (CCLVI) ponit si FALSUM */
interior b32
_figuram_struere (
         Officina* o,
           chorda  textus,
        character* causa)
{
    Piscina* nova = piscina_generare_dynamicum("motus_officina", XVI * M
        * M);
    HerosFigura  figura;
       Sceletus  sceletus;
         chorda* tituli;
            i32  k;

    strcpy(causa, "out of memory");
    si (!nova)
    {
        redde FALSUM;
    }
    figura = heros_descriptionem_legere(textus, heros_fons_directorii,
        o->directorium, nova);
    si (!figura.statua)
    {
        sprintf(causa, "line %u: %.*s", figura.linea,
            (integer)(figura.causa.mensura > CC ? CC
                : figura.causa.mensura),
            (constans character*)figura.causa.datum);
        piscina_destruere(nova);
        redde FALSUM;
    }
    tituli = (chorda*)piscina_allocare_ordinatum(nova,
        (memoriae_index)figura.statua->nodorum * magnitudo(chorda),
        VIII);
    per (k = ZEPHYRUM; tituli && k < figura.statua->nodorum; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k), nova);
    }
    si (   !tituli || !sceletus_legere(&sceletus, figura.statua, tituli,
        nova))
    {
        strcpy(causa, "the figure has no skeleton");
        piscina_destruere(nova);
        redde FALSUM;
    }
    si (o->piscina)
    {
        piscina_destruere(o->piscina);
    }
    o->piscina   = nova;
    o->figura    = figura;
    o->sceletus  = sceletus;
    redde VERUM;
}

interior s32
_cyclum_invenire (
       constans Officina* o,
                  chorda  titulus)
{
    constans Statua* s = o->figura.statua;
                i32  k;

    per (k = ZEPHYRUM; k < s->cyclorum; k++)
    {
        si (   titulus.datum && s->cycli[k].titulus.mensura
                == titulus.mensura
            && memcmp(s->cycli[k].titulus.datum, titulus.datum,
                (memoriae_index)titulus.mensura) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior b32
_acta_parare (
    constans Officina* o,
                  i32  cyclus,
            MotusActa* acta,
          MotusVitium* vitia,
                  i32* vitiorum,
              Piscina* piscina)
{
     constans chorda* titulus = &o->figura.statua->cycli[cyclus]
         .titulus;
           character* litterae = chorda_ut_cstr(*titulus, piscina);

    si (   !litterae || !motus_acta_ex_cyclo(acta, &o->sceletus,
        (s32)cyclus, litterae, motus_naturam_coniicere(*titulus),
        piscina))
    {
        redde FALSUM;
    }
    *vitiorum = motus_iudicare(acta, vitia, VITIA_MAXIMA);
    redde VERUM;
}


/* ==================================================
 * Responsa
 * ================================================== */

interior vacuum
_recusare (
    HospitiumColloquium* c,
                    i32  status,
     constans character* causa)
{
    colloquium_respondere(c, status, "text/plain; charset=utf-8",
        chorda_ex_literis(causa, colloquium_piscina(c)));
}

/* solum ipsa machina, nomine suo: titulus alienus recusatur */
interior b32
_domesticum (
    HospitiumColloquium* c)
{
    chorda h = colloquium_caput(c, "Host");

    si (   h.datum && ((h.mensura >= IX && memcmp(h.datum, "127.0.0.1",
            IX) == ZEPHYRUM && (h.mensura == IX || h.datum[IX] == ':'))
        || (h.mensura >= IX && memcmp(h.datum, "localhost", IX)
            == ZEPHYRUM && (h.mensura == IX || h.datum[IX] == ':'))))
    {
        redde VERUM;
    }
    _recusare(c, 403, "only for this computer");
    redde FALSUM;
}

interior vacuum
_paginam_dare (
    HospitiumColloquium* c)
{
       Officina* o = &officina;
        Piscina* p = colloquium_piscina(c);
      character  causa[CCLVI];
    MotusCharta  charta;
         chorda  pagina;
            i32  k;

    si (!_domesticum(c))
    {
        redde;
    }
    si (!_figuram_struere(o, filum_legere_totum(o->via, p), causa))
    {
        _recusare(c, 500, causa);
        redde;
    }
    si (!motus_chartam_incipere(&charta, &o->sceletus, o->titulus, p))
    {
        _recusare(c, 500, "out of memory");
        redde;
    }
    per (k = ZEPHYRUM; k < o->figura.statua->cyclorum; k++)
    {
            Piscina* opus = piscina_generare_dynamicum("motus", M * M);
          MotusActa  acta;
        MotusVitium  vitia[VITIA_MAXIMA];
                i32  n;

        si (opus && _acta_parare(o, k, &acta, vitia, &n, opus))
        {
            motus_chartae_addere(&charta, &acta, vitia, n);
        }
        si (opus)
        {
            piscina_destruere(opus);
        }
    }
    pagina = motus_chartam_finire(&charta, filum_legere_totum(EXEMPLAR,
        p));
    si (!pagina.mensura)
    {
        _recusare(c, 500, "cannot make the page from " EXEMPLAR);
        redde;
    }
    (vacuum)colloquium_caput_addere(c, "Cache-Control", "no-store");
    colloquium_respondere(c, CC, "text/html; charset=utf-8", pagina);
}

interior b32
_nominatur (
    constans HerosNota* notae,
                   i32  pars)
{
    dum (notae->tempus >= 0.0f && notae->pars != pars)
    {
        notae++;
    }
    redde notae->tempus >= 0.0f;
}

/* otium figurae cuius cyclus ita vocatur; NIHIL: motus communis */
interior constans HerosOtium*
_otium_cycli (
       constans Officina* o,
      constans character* titulus)
{
    memoriae_index l = strlen(HEROIS_OTIUM_PRAEFIXUM);
               i32 k;

    per (k = ZEPHYRUM; strncmp(titulus, HEROIS_OTIUM_PRAEFIXUM, l)
        == ZEPHYRUM && k < o->figura.otiorum; k++)
    {
        si (strcmp(o->figura.otia[k].titulus, titulus + l) == ZEPHYRUM)
        {
            redde &o->figura.otia[k];
        }
    }
    redde NIHIL;
}

/* {"dur":..,"mirror":0,"parts":{"caput":{"own":0,
 * "keys":[[t,a,b,c,d]]}}} */
interior vacuum
_notas_motus (
       constans Officina* o,
      constans character* titulus,
       ChordaAedificator* a)
{
     constans HerosOtium* otium  = _otium_cycli(o, titulus);
      constans HerosNota* g      = otium ? otium->notae : NIHIL;
               HerosNota  notae[NOTAE_MAXIMAE];
               character  t[CCLVI];
                     i32  pars;
                     i32  n;
                     i32  k;

    per (k = ZEPHYRUM; !otium && k < o->figura.gestuum; k++)
    {
        g = strcmp(o->figura.gestus[k].titulus, titulus) == ZEPHYRUM
            ? o->figura.gestus[k].notae : g;
    }
    sprintf(t, "{\"dur\":%.5g,\"mirror\":%d,\"parts\":{",
        (f64)(otium ? otium->duratio : heros_motus_duratio(titulus)),
        heros_motus_speculum(titulus) ? I : ZEPHYRUM);
    (vacuum)chorda_aedificator_appendere_literis(a, t);
    per (pars = ZEPHYRUM; pars < (i32)PARTES; pars++)
    {
        n = ZEPHYRUM;
        per (k = ZEPHYRUM; g && g[k].tempus >= 0.0f; k++)
        {
            si (g[k].pars == pars && n < NOTAE_MAXIMAE)
            {
                notae[n++] = g[k];
            }
        }
        sprintf(t, "%s\"%s\":{\"own\":%d,\"keys\":[", pars ? "," : "",
            heros_mores_partis_titulus(pars), n ? I : ZEPHYRUM);
        (vacuum)chorda_aedificator_appendere_literis(a, t);
        n = n ? n : heros_motus_notas_legere(o->figura.statua,
            otium ? "idle" : titulus, pars, notae, NOTAE_MAXIMAE);
        /* pars otii tacita: unde incipiat, quo ipsa redeat */
        n = otium && !(g && _nominatur(g, pars)) ? I : n;
        per (k = ZEPHYRUM; k < n; k++)
        {
            sprintf(t, "%s[%.5g,%.5g,%.5g,%.5g,%.5g]", k ? "," : "",
                (f64)notae[k].tempus, (f64)notae[k].v[ZEPHYRUM],
                (f64)notae[k].v[I], (f64)notae[k].v[II],
                (f64)notae[k].v[III]);
            (vacuum)chorda_aedificator_appendere_literis(a, t);
        }
        (vacuum)chorda_aedificator_appendere_literis(a, "]}");
    }
    (vacuum)chorda_aedificator_appendere_literis(a, "}}");
}

interior vacuum
_notas_dare (
    HospitiumColloquium* c)
{
             Officina* o = &officina;
              Piscina* p = colloquium_piscina(c);
    ChordaAedificator* a = chorda_aedificator_creare(p, I << XVI);
                  i32  k;

    si (!_domesticum(c))
    {
        redde;
    }
    si (!a || !o->figura.statua)
    {
        _recusare(c, 500, "no figure");
        redde;
    }
    (vacuum)chorda_aedificator_appendere_literis(a, "{");
    per (k = ZEPHYRUM; k < o->figura.statua->cyclorum; k++)
    {
        character* t = chorda_ut_cstr(
            o->figura.statua->cycli[k].titulus, p);

        (vacuum)chorda_aedificator_appendere_literis(a, k ? ",\""
            : "\"");
        (vacuum)chorda_aedificator_appendere_literis(a, t);
        (vacuum)chorda_aedificator_appendere_literis(a, "\":");
        _notas_motus(o, t, a);
    }
    (vacuum)chorda_aedificator_appendere_literis(a, "}");
    colloquium_respondere(c, CC, "application/json",
        chorda_aedificator_finire(a));
}

/* lineae "pars tempus a b c d"; -I: aliquid male scriptum */
interior s32
_corpus_legere (
    character* corpus,
    HerosNota* notae)
{
    s32 n = ZEPHYRUM;

    dum (*corpus)
    {
        character  pars[XXXII];
        character* finis = strchr(corpus, '\n');
              f64  v[V];
              i32  k;

        si (finis)
        {
            *finis = '\0';
        }
        si (*corpus)
        {
            si (   n == (s32)NOTAE_MAXIMAE || sscanf(corpus,
                "%31s %lf %lf %lf %lf %lf", pars, &v[ZEPHYRUM], &v[I],
                &v[II], &v[III], &v[IV]) != VI)
            {
                redde -I;
            }
            notae[n].pars = heros_mores_partem_invenire(pars,
                (i32)strlen(pars));
            si (notae[n].pars >= (i32)PARTES)
            {
                redde -I;
            }
            notae[n].tempus = (f32)v[ZEPHYRUM];
            per (k = ZEPHYRUM; k < IV; k++)
            {
                si (!(v[k + I] > -1000.0 && v[k + I] < 1000.0))
                {
                    redde -I;
                }
                notae[n].v[k] = (f32)v[k + I];
            }
            n++;
        }
        si (!finis)
        {
            frange;
        }
        corpus = finis + I;
    }
    redde n;
}

interior vacuum
_gestum_accipere (
    HospitiumColloquium* c)
{
              Officina* o        = &officina;
               Piscina* p        = colloquium_piscina(c);
                chorda  titulus  = colloquium_quaestio(c, "motus");
                chorda  signum   = colloquium_caput(c, "X-Motus");
             HerosNota  notae[NOTAE_MAXIMAE];
             MotusActa  acta;
           MotusVitium  vitia[VITIA_MAXIMA];
             character  causa[CCLVI];
     ChordaAedificator* a;
   constans HerosOtium* otium;
                chorda  vetus;
                chorda  textus;
                chorda  motus;
                   s32  cyclus;
                   s32  n;
                   i32  vitiorum;

    si (!_domesticum(c))
    {
        redde;
    }
    si (!signum.datum)
    {
        _recusare(c, 403, "only from the page itself");
        redde;
    }
    cyclus  = o->figura.statua ? _cyclum_invenire(o, titulus) : -I;
    /* corpus vacuum: gestus tollitur */
    n       = colloquium_petitio(c)->corpus.mensura ? _corpus_legere(
        chorda_ut_cstr(colloquium_petitio(c)->corpus, p), notae)
        : ZEPHYRUM;
    si (cyclus < 0 || n < 0)
    {
        _recusare(c, 400, cyclus < 0 ? "there is no such move"
            : "the poses are badly written");
        redde;
    }
    otium = _otium_cycli(o, chorda_ut_cstr(titulus, p));
    vetus = filum_legere_totum(o->via, p);
    textus  = otium ? heros_otium_scribere(vetus, otium->titulus,
        otium->duratio, notae, (i32)n, p)
        : heros_gestum_scribere(vetus, chorda_ut_cstr(titulus, p),
            notae, (i32)n, p);
    si (!textus.mensura)
    {
        _recusare(c, 400, "the character file cannot be changed");
        redde;
    }
    si (!_figuram_struere(o, textus, causa))
    {
        _recusare(c, 400, causa);
        redde;
    }
    /* otium solius huius figurae notis omnibus ablatis periret */
    cyclus = _cyclum_invenire(o, titulus);
    si (cyclus < 0)
    {
        (vacuum)_figuram_struere(o, vetus, causa);
        _recusare(c, 400, "an idle move needs at least one pose");
        redde;
    }
    si (!filum_scribere(o->via, textus))
    {
        _recusare(c, 500, "cannot write the character file");
        redde;
    }
    a = chorda_aedificator_creare(p, M * M);
    si (   !a || !_acta_parare(o, (i32)cyclus, &acta, vitia, &vitiorum,
        p))
    {
        _recusare(c, 500, "out of memory");
        redde;
    }
    motus = motus_chartae_motus(&o->sceletus, &acta, vitia, vitiorum,
        p);
    (vacuum)chorda_aedificator_appendere_literis(a, "{\"move\":");
    (vacuum)chorda_aedificator_appendere_chorda(a, motus);
    (vacuum)chorda_aedificator_appendere_literis(a, ",\"notes\":");
    _notas_motus(o, chorda_ut_cstr(titulus, p), a);
    (vacuum)chorda_aedificator_appendere_literis(a, "}");
    colloquium_respondere(c, CC, "application/json",
        chorda_aedificator_finire(a));
}

/* "heroes/fox.stml" -> "heroes", "fox" */
interior b32
_viam_legere (
              Officina* o,
    constans character* via)
{
    memoriae_index l = strlen(via);
    memoriae_index k;
    memoriae_index s = ZEPHYRUM;

    si (   l >= VIA_MAXIMA || l < VI || strcmp(via + l - V, ".stml")
        != ZEPHYRUM)
    {
        redde FALSUM;
    }
    strcpy(o->via, via);
    per (k = ZEPHYRUM; k < l; k++)
    {
        s = via[k] == '/' || via[k] == '\\' ? k + I : s;
    }
    strcpy(o->directorium, ".");
    si (s)
    {
        memcpy(o->directorium, via, s - I);
        o->directorium[s - I] = '\0';
    }
    strcpy(o->titulus, via + s);
    o->titulus[strlen(o->titulus) - V] = '\0';
    redde VERUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
                  Piscina* piscina;
    HospitiumConfiguratio  cfg;
                Hospitium* h;
                character  causa[CCLVI];
                      i32  portus = PORTUS;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_motus_officina))
    {
        redde ZEPHYRUM;
    }
    si (argc == IV && strcmp(argv[II], "-portus") == ZEPHYRUM)
    {
        portus = (i32)atoi(argv[III]);
    }
    alioquin si (argc != II)
    {
        fprintf(stderr, "usage: bin/motus_officina heroes/NAME.stml"
            " [-portus N]\n");
        redde II;
    }
    piscina = piscina_generare_dynamicum("motus_officina", IV * M * M);
    si (   !piscina || !_viam_legere(&officina, argv[I])
        || !filum_existit(officina.via))
    {
        fprintf(stderr, "motus_officina: no character file %s\n",
            argv[I]);
        redde II;
    }
    si (!_figuram_struere(&officina, filum_legere_totum(officina.via,
        piscina), causa))
    {
        fprintf(stderr, "motus_officina: %s: %s\n", officina.via,
            causa);
        redde II;
    }
    memset(&cfg, ZEPHYRUM, magnitudo(cfg));
    cfg.portus  = portus;
    h           = hospitium_creare(piscina, &cfg);
    si (!h)
    {
        fprintf(stderr, "motus_officina: port %u is taken\n", portus);
        redde II;
    }
    hospitium_praebere(h, HTTP_GET, "/", _paginam_dare, NIHIL);
    hospitium_praebere(h, HTTP_GET, "/notae", _notas_dare, NIHIL);
    hospitium_praebere(h, HTTP_POST, "/gestus", _gestum_accipere,
        NIHIL);
    printf("%s: open http://127.0.0.1:%u/\n", officina.via,
        hospitium_portus(h));
    fflush(stdout);
    hospitium_currere(h);
    redde ZEPHYRUM;
}
