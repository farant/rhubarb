/* ordo - instrumentum ordinis cursuum (ordo_cursuum.h). Vocatur per
 * tools/ordo.sh, quod usum describit; hic formae internae:
 *
 *   ordo -mitte PLAGULA      custodem solvit, numerum exspectat,
 *                            effusionem sequitur, exitum reddit
 *   ordo -custos PLAGULA     custos ipse (numquam manu)
 *   ordo -quis | -sequi N | -tolle N ARBOR | -quies S
 *
 * Sedes: ambitus ORDO_SEDES. PLAGULA: optiones, "--", mandatum,
 * singula octeto ZEPHYRO finita.
 *
 * CUSTOS a vocante statim solvitur et seram tesserae suae tenet donec
 * exit: sessio vocantis mori potest, exspectatio et cursus pergunt.
 * Vocans solum sequitur. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "fenestra_tempus.h"
#include "ordo_cursuum.h"
#include "ordo_hospes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PAUSA_ORDINIS     300000
#define PAUSAE_MAXIMAE    X       /* longe retro: rarius quaerit */
#define PAUSA_CURSUS      100000
#define PAUSA_QUIETIS     1000000
#define PORTA_QUIETIS_MS     3000
#define PORTA_MORA_MS        30000
#define GRATIA_FINIENDI_S    V
#define MORA_NUMERI_S        XL
#define CAPSA_MAXIMA         16384

nomen structura {
     constans character* bash;
     constans character* intus;
     constans character* directorium;
     constans character* locus;
     constans character* vetus;
     constans character* scopus;
     constans character* commissum;
                    s64  exspecta;    /* -I = sine fine */
                    s64  terminus;
                    b32  gravis;
                    b32  levis;
                    b32  mensura;
                    b32  dimitte;
                    b32  tace;
    constans character* constans* mandatum;
                    i32 mandati_numerus;
} Optiones;

interior s64
_nunc (
    vacuum)
{
    redde fenestra_tempus_parietis_ms() / M;
}

interior constans character*
_sedes (
    vacuum)
{
    constans character* s = getenv("ORDO_SEDES");

    si (s == NIHIL || s[0] == '\0')
    {
        fprintf(stderr,
            "ordo: ORDO_SEDES deest (voca tools/ordo.sh)\n");
        exit(ORDO_EXITUS_NIHIL);
    }
    redde s;
}

interior FilumSera*
_portam_intra (
    constans character* sedes,
                   i32  mora_ms,
               Piscina* piscina)
{
    character* via = (character*)piscina_allocare(piscina,
        strlen(sedes) + XX);

    sprintf(via, "%s/porta.sera", sedes);
    redde filum_seram_capere(via, mora_ms, piscina);
}

interior FilumSera*
_portam_capere (
    constans character* sedes,
               Piscina* piscina)
{
    redde _portam_intra(sedes, PORTA_MORA_MS, piscina);
}

interior b32
_optiones_legere (
    constans character* via,
              Optiones* o,
               Piscina* piscina)
{
     constans character** v;
                    i32   n;
                    i32   k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->exspecta   = -I;
    o->commissum  = "";
    v             = ordo_argumenta_legere(via, &n, piscina);
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans character* a = v[k];
        constans character* b = v[k + I];

        si (strcmp(a, "--") == ZEPHYRUM)
        {
            o->mandatum         = v + k + I;
            o->mandati_numerus  = n - k - I;
            redde o->mandati_numerus > ZEPHYRUM && o->bash != NIHIL
                && o->intus != NIHIL && o->directorium != NIHIL
                && o->locus != NIHIL && o->vetus != NIHIL;
        }
        si (strcmp(a, "-gravis") == ZEPHYRUM)
        { o->gravis  = VERUM; perge;
        }
        si (strcmp(a, "-levis") == ZEPHYRUM)
        { o->levis   = VERUM; perge;
        }
        si (strcmp(a, "-mensura") == ZEPHYRUM)
        { o->mensura = VERUM; perge;
        }
        si (strcmp(a, "-dimitte") == ZEPHYRUM)
        { o->dimitte = VERUM; perge;
        }
        si (strcmp(a, "-tace") == ZEPHYRUM)
        {
            o->tace = VERUM;
            perge;
        }
        si (b == NIHIL)
        {
            redde FALSUM;
        }
        k++;
        si (strcmp(a, "-bash") == ZEPHYRUM)             o->bash = b;
        alioquin si (strcmp(a, "-intus") == ZEPHYRUM)   o->intus = b;
        alioquin si (strcmp(a, "-directorium")
                     == ZEPHYRUM) o->directorium = b;
        alioquin si (strcmp(a, "-locus") == ZEPHYRUM)   o->locus = b;
        alioquin si (strcmp(a, "-vetus") == ZEPHYRUM)   o->vetus = b;
        alioquin si (strcmp(a, "-scopus") == ZEPHYRUM)  o->scopus = b;
        alioquin si (strcmp(a, "-commissum") == ZEPHYRUM)
        {
            o->commissum = b;
        }
        alioquin si (strcmp(a, "-exspecta") == ZEPHYRUM)
        {
            o->exspecta = (s64)atol(b);
        }
        alioquin si (strcmp(a, "-terminus") == ZEPHYRUM)
        {
            o->terminus = (s64)atol(b);
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde FALSUM;
}

interior constans character*
_scopum_facere (
    constans Optiones* o,
              Piscina* piscina)
{
    memoriae_index  l = I;
         character* t;
               i32  k;

    si (o->scopus != NIHIL)
    {
        redde o->scopus;
    }
    per (k = ZEPHYRUM; k < o->mandati_numerus; k++)
    {
        l += strlen(o->mandatum[k]) + I;
    }
    t     = (character*)piscina_allocare(piscina, l);
    t[0]  = '\0';
    per (k = ZEPHYRUM; k < o->mandati_numerus; k++)
    {
        si (k > ZEPHYRUM)
        {
            strcat(t, " ");
        }
        strcat(t, o->mandatum[k]);
    }
    redde t;
}

/* ---- custos ---- */

nomen structura {
     constans character* sedes;
               Optiones* o;
                    i32  numerus;
                    b32  gravis;
              FilumSera* viva;
                integer  vetus;
                    s64  cedit;       /* ex quo levi cedit; ZEPHYRUM */
                    i32  ante;        /* quot vivae ante eam stant */
                    s64  ludus_visum; /* inspectio nostra ultima */
                    s64  quies_ab;    /* mensurae cedere coepit */
} Custos;

/* tessera finita: exitus scribitur, serae solvuntur */
interior s32
_finire (
                 Custos* c,
                    i32  codex,
     constans character* causa,
                Piscina* piscina)
{
    FilumSera* porta = _portam_capere(c->sedes, piscina);

    (vacuum)ordo_exitum_scribere(c->sedes, c->numerus, codex, causa,
        piscina);
    ordo_hospes_veterem_solvere(c->vetus, !c->gravis);
    filum_seram_liberare(c->viva);
    (vacuum)filum_delere(
        ordo_via(c->sedes, "viva", c->numerus, NIHIL, piscina));
    filum_seram_liberare(porta);
    redde ZEPHYRUM;
}

interior b32
_tesseram_capere (
                 Custos* c,
     constans character* nova,
                Piscina* piscina)
{
       OrdoTessera  forma;
        OrdoPondus  pondus;
         FilumSera* porta;
         character  textus[LXIV];
         character* via;

    pondus = ordo_pondus_derivare(c->o->mandatum, c->o->mandati_numerus,
        c->o->locus, c->o->directorium, piscina);
    si (c->o->gravis || c->o->mensura)
    {
        pondus.gravis = VERUM;
    }
    alioquin si (c->o->levis)
    {
        pondus.gravis = FALSUM;
    }
    c->gravis = pondus.gravis;
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.gravis    = pondus.gravis;
    forma.mensura   = c->o->mensura;
    forma.arbor     = pondus.arbor;
    forma.fixae     = pondus.fixae;
    forma.scopus    = _scopum_facere(c->o, piscina);
    forma.terminus  = c->o->terminus;
    forma.petita    = _nunc();
    forma.petitum   = c->o->commissum;

    porta = _portam_capere(c->sedes, piscina);
    si (porta == NIHIL)
    {
        redde FALSUM;
    }
    c->numerus = ordo_tesseram_creare(c->sedes, &forma, piscina);
    si (c->numerus != ZEPHYRUM)
    {
        c->viva = filum_seram_capere(
            ordo_via(c->sedes, "viva", c->numerus, NIHIL, piscina),
            ZEPHYRUM, piscina);
    }
    (vacuum)filum_movere(nova,
        ordo_via(c->sedes, "cursus", c->numerus, "argumenta", piscina));
    filum_seram_liberare(porta);
    si (c->viva == NIHIL)
    {
        redde FALSUM;
    }
    via = (character*)piscina_allocare(piscina, strlen(nova) + XVI);
    sprintf(via, "%s.numerus", nova);
    sprintf(textus, "%u\n", c->numerus);
    redde ordo_plagulam_scribere(via, textus, piscina);
}

/* numerus ex ambitu (porta natalis sola his utitur) */
interior s64
_ex_ambitu (
    constans character* titulus,
                   s64  ordinarium)
{
    constans character* t = getenv(titulus);

    redde (t != NIHIL && t[0] >= '0' && t[0] <= '9')
        ? (s64)atol(t) : ordinarium;
}

interior constans character*
_horam_scribere (
          s64  secundae,
    character* capsa)
{
    time_t t = (time_t)secundae;

    (vacuum)strftime(capsa, XVI, "%H:%M:%S", localtime(&t));
    redde capsa;
}

/* Tenetne ludus apertus cursum novum? causa tum impletur. Inspicitur
 * semel per ORDO_LUDUS_PAUSA_S ab omnibus custodibus simul (sedes/ludus
 * commune est), et iterum statim antequam cursus incipit. Inspectio
 * quae defecit: nullus ludus. */
interior b32
_ludus_tenet (
                   Custos* c,
     constans OrdoTessera* v,
                      i32  numerus,
                      b32  incipit,
                character* causa,
                  Piscina* piscina)
{
     constans character* classis  = getenv("ORDO_LUDUS_CLASSIS");
              OrdoLudus  prior;
              OrdoLudus  ludus;
                    s64  oblitus;
                    s64  nunc     = _nunc();
                    s64  ultimum;
              character  hora[XVI];
              character  programma[ORDO_PROGRAMMA_MAXIMUM];

    /* ordinarie non quaeritur; ambitus plagulae praestat */
    si (_ex_ambitu("ORDO_LUDUS",
            ordo_ludus_observatur(c->sedes, piscina) ? I : ZEPHYRUM)
        == ZEPHYRUM)
    {
        redde FALSUM;
    }
    oblitus = _ex_ambitu("ORDO_LUDUS_OBLITUS_S", ORDO_LUDUS_OBLITUS_S);
    ordo_ludum_legere(c->sedes, &prior, piscina);
    ludus    = prior;
    ultimum  = prior.visum > c->ludus_visum ? prior.visum
                                            : c->ludus_visum;
    si (   nunc < ultimum
        || nunc - ultimum >= _ex_ambitu("ORDO_LUDUS_PAUSA_S",
               ORDO_LUDUS_PAUSA_S)
        || (   incipit && nunc != c->ludus_visum
            && !ordo_ludus_tenet(&prior, nunc, oblitus)))
    {
         constans character** opera;
                        b32   apertus    = FALSUM;
                        b32   in_fronte  = FALSUM;
                        i32   n          = ZEPHYRUM;
                        i32   k;
         constans character*  altera   = getenv("ORDO_LUDUS_SEDES");
                OrdoTessera*  w        = NIHIL;
                        i32   alterae  = ZEPHYRUM;

        /* fenestra probationis ex ordine ALTERO (aedifica.sh: ordo
         * probationum) ludus non est */
        si (altera != NIHIL)
        {
            character* numeri = (character*)piscina_allocare(piscina,
                strlen(altera) + XX);
            FilumSera* porta  = NIHIL;

            sprintf(numeri, "%s/numerus", altera);
            si (filum_existit(numeri))
            {
                porta = _portam_intra(altera, PORTA_QUIETIS_MS,
                    piscina);
            }
            si (porta != NIHIL)
            {
                w = ordo_vivas_legere(altera, ZEPHYRUM, &alterae,
                    piscina);
                filum_seram_liberare(porta);
            }
        }
        opera = (constans character**)piscina_allocare(piscina,
            (memoriae_index)(numerus + alterae + I)
                * magnitudo(*opera));
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (v[k].currit)
            {
                opera[n++] = ordo_via(c->sedes, "opus", v[k].numerus,
                    NIHIL, piscina);
            }
        }
        per (k = ZEPHYRUM; k < alterae; k++)
        {
            si (w[k].currit)
            {
                opera[n++] = ordo_via(altera, "opus", w[k].numerus,
                    NIHIL, piscina);
            }
        }
        opera[n]      = NIHIL;
        programma[0]  = '\0';
        si (!ordo_hospes_ludum_quaerere(
                classis != NIHIL ? classis : ORDO_LUDORUM_CLASSIS,
                opera, &apertus, &in_fronte, programma))
        {
            apertus = FALSUM;
        }
        c->ludus_visum = nunc;
        ludus = ordo_ludum_promovere(&prior, apertus, in_fronte,
            programma, nunc, oblitus);
        si (ludus.apertus || prior.apertus)
        {
            (vacuum)ordo_ludum_scribere(c->sedes, &ludus, piscina);
        }
    }
    si (!ordo_ludus_tenet(&ludus, nunc, oblitus))
    {
        redde FALSUM;
    }
    sprintf(causa, "ludus apertus ab %s: %.60s",
        _horam_scribere(ludus.ab, hora), ludus.programma);
    redde VERUM;
}

/* Cursus mensurae qui NUNC currit (exspectans neminem tenet). FALSUM si
 * nullus est, aut si sedes abest vel legi nequit: sedes non creatur. */
interior b32
_mensuram_invenire (
    constans character* sedes,
           OrdoTessera* mensura,
               Piscina* piscina)
{
      FilumSera* porta;
    OrdoTessera* v;
            i32  numerus;
            i32  k;

    porta = _portam_intra(sedes, PORTA_QUIETIS_MS, piscina);
    si (porta == NIHIL)
    {
        redde FALSUM;
    }
    v = ordo_vivas_legere(sedes, ZEPHYRUM, &numerus, piscina);
    filum_seram_liberare(porta);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (v[k].mensura && v[k].currit)
        {
            *mensura = v[k];
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Aedificatio IN ORDINE mensurae cedit, locum nondum tenens: ambitus
 * ORDO_QUIES_SEDES ordinem probationum nominat (tools/aedifica.sh). Ad
 * summum ORDO_QUIES_S secundas in toto, deinde pergit. */
interior b32
_mensura_tenet (
       Custos* c,
    character* causa,
      Piscina* piscina)
{
    constans character* altera = getenv("ORDO_QUIES_SEDES");
             character* numeri;
           OrdoTessera  t;

    si (altera == NIHIL || altera[0] == '\0')
    {
        redde FALSUM;
    }
    numeri = (character*)piscina_allocare(piscina,
        strlen(altera) + XX);
    sprintf(numeri, "%s/numerus", altera);
    si (   !filum_existit(numeri)
        || !_mensuram_invenire(altera, &t, piscina))
    {
        redde FALSUM;
    }
    si (c->quies_ab == ZEPHYRUM)
    {
        c->quies_ab = _nunc();
    }
    si (_nunc() - c->quies_ab >= _ex_ambitu("ORDO_QUIES_S", DC))
    {
        redde FALSUM;
    }
    sprintf(causa, "mensura %u currit: %.120s", t.numerus, t.scopus);
    redde VERUM;
}

/* VERUM si cursus nunc incipere licet (status iam CURRIT scriptus) */
interior b32
_admitti (
       Custos* c,
    character* causa_prior,
      Piscina* piscina)
{
      OrdoTessera* v;
        FilumSera* porta;
        character  causa[DXII];
              i32  numerus;
              i32  ego;
              i32  obstat = ZEPHYRUM;
              b32  licet;
              b32  ludus;

    porta = _portam_capere(c->sedes, piscina);
    si (porta == NIHIL)
    {
        redde FALSUM;
    }
    v = ordo_vivas_legere(c->sedes, c->numerus, &numerus, piscina);
    per (ego = ZEPHYRUM; ego + I < numerus; ego++)
    {
        si (v[ego].numerus == c->numerus)
        {
            frange;
        }
    }
    c->ante = ego;
    licet = numerus > ZEPHYRUM && ordo_licet(v, numerus, ego, &obstat);
    si (licet)
    {
        /* transitus ex plagulis multis legitur: solum cum cetera
         * iam sinunt */
        ordo_transitus_numerare(c->sedes, v, numerus, piscina);
        licet = ordo_licet(v, numerus, ego, &obstat);
    }
    ludus = numerus > ZEPHYRUM
        && _ludus_tenet(c, v, numerus, licet, causa, piscina);
    si (ludus && _ex_ambitu("ORDO_LUDUS", ZEPHYRUM) == ORDO_LUDUS_UNUS)
    {
        i32 k;

        /* aedificationes (tools/aedifica.sh): dum luditur una currit */
        ludus = FALSUM;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            ludus = ludus || v[k].currit;
        }
    }
    si (licet && !ludus)
    {
        ludus = _mensura_tenet(c, causa, piscina);
    }
    si (licet && !ludus && ordo_cedit(v, numerus, ego))
    {
        si (c->cedit == ZEPHYRUM)
        {
            c->cedit = _nunc();
        }
        si (_nunc() - c->cedit < ORDO_CESSIO_S)
        {
            filum_seram_liberare(porta);
            redde FALSUM;
        }
    }
    alioquin
    {
        c->cedit = ZEPHYRUM;
    }
    si (!licet)
    {
        sprintf(causa, "%s %u: %.120s",
            v[obstat].currit ? "currit" : "ante exspectat",
            v[obstat].numerus, v[obstat].scopus);
    }
    alioquin si (ludus)
    {
        licet = FALSUM;      /* causa iam scripta */
    }
    alioquin
    {
        character textus[DXII];
        character hora[XXXII];
           time_t t = (time_t)_nunc();

        (vacuum)strftime(hora, magnitudo(hora), "%Y-%m-%d %H:%M:%S",
            localtime(&t));
        sprintf(textus, "ordo %u, %.300s, ab %s: %.120s\n", c->numerus,
            v[ego].arbor, hora, v[ego].scopus);
        c->vetus = ordo_hospes_veterem_capere(c->o->vetus, !c->gravis,
            textus);
        si (c->vetus < ZEPHYRUM)
        {
            licet = FALSUM;
            sprintf(causa, "sera vetus (sera_machinae.sh) tenetur");
        }
    }
    si (licet)
    {
        (vacuum)ordo_statum_scribere(c->sedes, c->numerus, _nunc(),
            "currit", piscina);
    }
    alioquin si (strcmp(causa, causa_prior) != ZEPHYRUM)
    {
        (vacuum)ordo_statum_scribere(c->sedes, c->numerus, ZEPHYRUM,
            causa, piscina);
        strcpy(causa_prior, causa);
    }
    filum_seram_liberare(porta);
    redde licet;
}

interior vacuum
_horam_ponere (
    constans character* via,
                   s64  hora)
{
    character  t[LXIV];
      Piscina* parva = piscina_generare_dynamicum("ordo_hora", 4096);

    sprintf(t, "%lld\n", hora);
    (vacuum)ordo_plagulam_scribere(via, t, parva);
    piscina_destruere(parva);
}

interior constans character*
_monitum (
      constans character* sedes,
    constans OrdoTessera* t,
                 Piscina* piscina)
{
    redde ordo_monitum(sedes, t, _nunc(),
        _ex_ambitu("ORDO_SILENTIUM_S", ORDO_SILENTIUM_S),
        _ex_ambitu("ORDO_OTIUM_S", ORDO_OTIUM_S), piscina);
}

interior s32
_cursum_agere (
     Custos* c,
    Piscina* piscina)
{
    constans character* argumenta[VIII];
    constans character* via_tolle;
    constans character* via_ef;
    constans character* via_er;
    constans character* causa  = "finitus";
    constans character* via_ultimi;
    constans character* via_laboris;
                   s64  fenestra;
                   s64  labor_ab;
                   s64  labor;
            OrdoProles* p;
                   s64  initium;
                   s64  sectio   = ZEPHYRUM;
                   s64  mensura  = ZEPHYRUM;
                   i32  codex    = ZEPHYRUM;
                   i32  coactus  = ZEPHYRUM;
                   i32  relicti;

    via_tolle  = ordo_via(c->sedes, "cursus", c->numerus, "tolle",
        piscina);
    via_ef     = ordo_via(c->sedes, "cursus", c->numerus, "effusio.txt",
        piscina);
    via_er     = ordo_via(c->sedes, "cursus", c->numerus, "erratum.txt",
        piscina);
    via_ultimi = ordo_via(c->sedes, "cursus", c->numerus, "ultimum",
        piscina);
    via_laboris = ordo_via(c->sedes, "cursus", c->numerus, "labor",
        piscina);
    argumenta[0] = c->o->bash;
    argumenta[I] = c->o->intus;
    argumenta[II]   = ordo_via(c->sedes, "cursus", c->numerus,
        "argumenta", piscina);
    argumenta[III]  = c->gravis ? "gravis" : "levis";
    argumenta[IV]   = c->sedes;
    argumenta[V]    = c->o->vetus;
    argumenta[VI]   = NIHIL;
    initium         = _nunc();
    p = ordo_hospes_incipere(argumenta, via_ef, via_er,
        ordo_via(c->sedes, "opus", c->numerus, NIHIL, piscina),
        piscina);
    si (p == NIHIL)
    {
        redde _finire(c, ORDO_EXITUS_NIHIL,
            "cursus incipere non potuit",
            piscina);
    }
    fenestra  = _ex_ambitu("ORDO_LABOR_FENESTRA_S",
        ORDO_LABOR_FENESTRA_S);
    labor_ab  = initium;
    labor     = ordo_hospes_labor(p);
    si (labor >= ZEPHYRUM)
    {
        _horam_ponere(via_laboris, initium);
    }
    dum (!ordo_hospes_finitum(p, &codex))
    {
        s64 nunc = _nunc();

        fenestra_dormire(PAUSA_CURSUS);
        si (coactus == ZEPHYRUM)
        {
            si (filum_existit(via_tolle))
            {
                coactus  = ORDO_EXITUS_SUBLATUS;
                causa    = "sublatus";
            }
            alioquin si (   c->o->terminus > ZEPHYRUM
                         && nunc - initium >= c->o->terminus)
            {
                coactus  = ORDO_EXITUS_TERMINUS;
                causa    = "terminus excessus";
            }
            si (coactus != ZEPHYRUM)
            {
                ordo_hospes_terminare(p, FALSUM);
                sectio = nunc;
            }
        }
        alioquin si (nunc - sectio >= GRATIA_FINIENDI_S)
        {
            ordo_hospes_terminare(p, VERUM);
            sectio = nunc;
        }
        /* silentium: quando effusio ultimum crevit, semel per II s */
        si (coactus == ZEPHYRUM && nunc - sectio >= II)
        {
            s64 m = (s64)filum_mensura(via_ef)
                + (s64)filum_mensura(via_er);

            sectio = nunc;
            si (m != mensura)
            {
                mensura = m;
                _horam_ponere(via_ultimi, nunc);
            }
            si (labor >= ZEPHYRUM && nunc - labor_ab >= fenestra)
            {
                s64 l = ordo_hospes_labor(p);

                si ((l - labor) / X
                    >= (nunc - labor_ab) * ORDO_LABOR_CENTESIMAE)
                {
                    _horam_ponere(via_laboris, nunc);
                }
                labor_ab  = nunc;
                labor     = l;
            }
        }
    }
    relicti = ordo_hospes_claudere(p);
    si (coactus != ZEPHYRUM)
    {
        codex = coactus;
    }
    alioquin si (relicti > ZEPHYRUM)
    {
        character* t = (character*)piscina_allocare(piscina, LXXX);

        sprintf(t, "finitus; %u processus relicti occisi", relicti);
        causa = t;
    }
    redde _finire(c, codex, causa, piscina);
}

interior s32
_custodire (
    constans character* nova,
               Piscina* piscina)
{
              Optiones  o;
                Custos  c;
             character  causa[DXII];
    constans character* via_tolle;
                   s64  initium = _nunc();

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.sedes   = _sedes();
    c.o       = &o;
    c.vetus   = -I;
    causa[0]  = '\0';
    si (   !_optiones_legere(nova, &o, piscina)
        || !_tesseram_capere(&c, nova, piscina))
    {
        redde ORDO_EXITUS_NIHIL;
    }
    via_tolle = ordo_via(c.sedes, "cursus", c.numerus, "tolle",
        piscina);
    per (;;)
    {
        Piscina* gradus = piscina_generare_dynamicum("ordo_gradus",
            65536);
             b32 licet = _admitti(&c, causa, gradus);

        piscina_destruere(gradus);
        si (licet)
        {
            redde _cursum_agere(&c, piscina);
        }
        si (filum_existit(via_tolle))
        {
            redde _finire(&c, ORDO_EXITUS_SUBLATUS,
                "sublatus dum exspectat - NIHIL cursum", piscina);
        }
        si (o.exspecta >= ZEPHYRUM && _nunc() - initium >= o.exspecta)
        {
            redde _finire(&c, ORDO_EXITUS_NIHIL,
                "exspectatio finita - NIHIL cursum", piscina);
        }
        /* viginti custodes ter per secundam quaerentes dimidium nuclei
         * edebant: qui longe retro stat rarius quaerit (ad III s,
         * infra ORDO_CESSIO_S) */
        fenestra_dormire(PAUSA_ORDINIS
            * (c.ante < PAUSAE_MAXIMAE ? c.ante + I : PAUSAE_MAXIMAE));
    }
}

/* quod in plagula novum est transmittere; VERUM si quid erat */
interior b32
_transmittere (
               integer* descriptor,
    constans character* via,
               integer  flumen)
{
    hic_manens character capsa[CAPSA_MAXIMA];
                     s32 n;
                     b32 aliquid = FALSUM;

    si (*descriptor < ZEPHYRUM)
    {
        si (!filum_existit(via))
        {
            redde FALSUM;
        }
        *descriptor = ordo_hospes_plagulam_aperire(via);
        si (*descriptor < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    dum ((n = ordo_hospes_partem_legere(*descriptor, capsa,
              CAPSA_MAXIMA)) > ZEPHYRUM)
    {
        aliquid = VERUM;
        si (!ordo_hospes_scribere(flumen, capsa, (i32)n))
        {
            /* lector noster abiit: cursus sine nobis pergit */
            exit(ORDO_EXITUS_NIHIL);
        }
    }
    redde aliquid;
}

interior s32
_sequi (
    constans character* sedes,
                   i32  numerus,
                   b32  tace)
{
               Piscina* piscina =
                   piscina_generare_dynamicum("ordo_sequi",
                   65536);
    constans character* via_ef;
    constans character* via_er;
             character  causa_prior[DXII];
               integer  def     = -I;
               integer  der     = -I;
                   i32  pulsus  = ZEPHYRUM;
                   i32  monita[ORDO_LEVES_MAXIMI + I];

    memset(monita, ZEPHYRUM, magnitudo(monita));
    causa_prior[0] = '\0';
    via_ef = ordo_via(sedes, "cursus", numerus, "effusio.txt", piscina);
    via_er = ordo_via(sedes, "cursus", numerus, "erratum.txt", piscina);
    si (!filum_existit(ordo_via(sedes, "cursus", numerus, "tessera",
            piscina)))
    {
        fprintf(stderr, "ordo: cursus %u ignotus\n", numerus);
        redde ORDO_EXITUS_NIHIL;
    }
    per (;; pulsus++)
    {
                   Piscina* g =
                       piscina_generare_dynamicum("ordo_pulsus",
                       65536);
        constans character* causa;
                       i32  codex;
                       b32  finitus;

        /* exitus ANTE lectionem ultimam: nihil post eum scribitur */
        finitus = ordo_exitum_legere(sedes, numerus, &codex, &causa, g);
        (vacuum)_transmittere(&def, via_ef, I);
        (vacuum)_transmittere(&der, via_er, II);
        si (finitus)
        {
                   OrdoTessera  t;
            constans character* q;

            si (   !tace
                && ordo_tesseram_legere(sedes, numerus, &t, g)
                && (q = ordo_commissum_scribere(&t, g))[0] != '\0')
            {
                fprintf(stderr, "ordo: cursus %u probavit %s\n",
                    numerus, q);
            }
            si (!tace && strcmp(causa, "finitus") != ZEPHYRUM)
            {
                fprintf(stderr, "ordo: cursus %u: %s (exitus %u)\n",
                    numerus, causa, codex);
            }
            piscina_destruere(g);
            piscina_destruere(piscina);
            redde (s32)codex;
        }
        si (!tace && pulsus % V == ZEPHYRUM)
        {
            OrdoTessera t;

            si (   ordo_tesseram_legere(sedes, numerus, &t, g)
                && !t.currit && t.causa[0] != '\0'
                && strncmp(t.causa, causa_prior, D) != ZEPHYRUM)
            {
                fprintf(stderr, "ordo: cursus %u exspectat - %s\n",
                    numerus, t.causa);
                sprintf(causa_prior, "%.500s", t.causa);
            }
        }
        /* semel per cursum currentem: silet aut vix laborat */
        si (!tace && pulsus % CCC == CCXCIX)
        {
            FilumSera* porta = _portam_capere(sedes, g);

            si (porta != NIHIL)
            {
                OrdoTessera* v;
                        i32  n;
                        i32  k;

                v = ordo_vivas_legere(sedes, ZEPHYRUM, &n, g);
                filum_seram_liberare(porta);
                per (k = ZEPHYRUM; k < n; k++)
                {
                    constans character* m =
                        _monitum(sedes, &v[k], g);
                                   i32 j;

                    per (j = ZEPHYRUM; j <= ORDO_LEVES_MAXIMI; j++)
                    {
                        si (monita[j] == v[k].numerus)
                        {
                            m = "";
                        }
                    }
                    si (m[0] != '\0')
                    {
                        fprintf(stderr, "ordo: MONITUM: cursus %u (%s)"
                            " %s\n", v[k].numerus, v[k].arbor, m);
                        memmove(monita + I, monita,
                            ORDO_LEVES_MAXIMI * magnitudo(monita[0]));
                        monita[0] = v[k].numerus;
                    }
                }
            }
        }
        /* custos occisus exitum non scribit: qui sequitur notat */
        si (pulsus % XX == XIX)
        {
            FilumSera* porta = _portam_capere(sedes, g);

            si (porta != NIHIL)
            {
                i32 n;

                (vacuum)ordo_vivas_legere(sedes, ZEPHYRUM, &n, g);
                filum_seram_liberare(porta);
            }
        }
        piscina_destruere(g);
        fenestra_dormire(PAUSA_CURSUS);
    }
}

interior s32
_mittere (
    constans character* programma,
    constans character* nova,
               Piscina* piscina)
{
    constans character* sedes = _sedes();
              Optiones  o;
             character* via;
                   i32  numerus;
                   b32  solutus;
                   s64  initium = _nunc();

    si (!_optiones_legere(nova, &o, piscina))
    {
        fprintf(stderr, "ordo: optiones fractae\n");
        redde ORDO_EXITUS_NIHIL;
    }
    si (!ordo_sedem_parare(sedes, piscina))
    {
        fprintf(stderr, "ordo: sedes creari nequit: %s\n", sedes);
        redde ORDO_EXITUS_NIHIL;
    }
    si (!ordo_hospes_solvere(programma, "-custos", nova, &solutus))
    {
        fprintf(stderr, "ordo: custos non natus - NIHIL cursum\n");
        redde ORDO_EXITUS_NIHIL;
    }
    via = (character*)piscina_allocare(piscina, strlen(nova) + XVI);
    sprintf(via, "%s.numerus", nova);
    dum (!filum_existit(via))
    {
        si (_nunc() - initium > MORA_NUMERI_S)
        {
            fprintf(stderr, "ordo: custos numerum non dedit (%s)\n",
                nova);
            redde ORDO_EXITUS_NIHIL;
        }
        fenestra_dormire(20000);
    }
    numerus = (i32)atol(chorda_ut_cstr(filum_legere_totum(via, piscina),
        piscina));
    (vacuum)filum_delere(via);
    si (!o.tace)
    {
        OrdoTessera t;

        (vacuum)ordo_tesseram_legere(sedes, numerus, &t, piscina);
        fprintf(stderr, "ordo: cursus %u (%s); sine te pergit, iterum:"
            " ordo.sh -sequi %u\n", numerus,
            t.gravis ? "gravis" : "levis",
            numerus);
        si (!solutus)
        {
            fprintf(stderr, "ordo: CAVE: custos in opere (job) vocantis"
                " manet et cum eo mori potest\n");
        }
    }
    si (o.dimitte)
    {
        imprimere("%u\n", numerus);
        redde ZEPHYRUM;
    }
    redde _sequi(sedes, numerus, o.tace);
}

/* versus de ludo: cur nihil novi incipiat */
interior vacuum
_ludum_nuntiare (
    constans character* sedes,
                   s64  nunc,
               Piscina* piscina)
{
    OrdoLudus ludus;
    character hora[XVI];

    ordo_ludum_legere(sedes, &ludus, piscina);
    si (   nunc - ludus.visum > ORDO_LUDUS_LACUNA_S
        || !ordo_ludus_tenet(&ludus, nunc,
               _ex_ambitu("ORDO_LUDUS_OBLITUS_S",
               ORDO_LUDUS_OBLITUS_S)))
    {
        redde;
    }
    imprimere("LUDUS     %s apertus ab %s (%s): nihil novi incipit"
        " donec clauditur. Desinere: rm %s/ludus.observa\n",
        ludus.programma, _horam_scribere(ludus.ab, hora),
        ordo_mora_scribere(nunc - ludus.ab, piscina), sedes);
}

interior s32
_quis (
    Piscina* piscina)
{
    constans character* sedes = _sedes();
             FilumSera* porta;
           OrdoTessera* v;
                   i32  numerus;
                   i32  k;
                   s64  nunc = _nunc();

    si (!ordo_sedem_parare(sedes, piscina))
    {
        redde ORDO_EXITUS_NIHIL;
    }
    porta = _portam_capere(sedes, piscina);
    si (porta == NIHIL)
    {
        fprintf(stderr, "ordo: porta tenetur\n");
        redde ORDO_EXITUS_NIHIL;
    }
    v = ordo_vivas_legere(sedes, ZEPHYRUM, &numerus, piscina);
    filum_seram_liberare(porta);
    si (numerus == ZEPHYRUM)
    {
        imprimere("ordo: liber\n");
        _ludum_nuntiare(sedes, nunc, piscina);
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans character* pondus  = v[k].mensura ? "gravis MENSURA"
                                    : v[k].gravis ? "gravis" : "levis";
                       s64 silet   = ZEPHYRUM;

        si (v[k].currit)
        {
            silet = ordo_silentium(sedes, &v[k], nunc, piscina);
            imprimere("CURRIT    %u %s %s, silet %s", v[k].numerus,
                pondus,
                ordo_mora_scribere(nunc - v[k].coepta, piscina),
                ordo_mora_scribere(silet, piscina));
            si (v[k].terminus > ZEPHYRUM)
            {
                imprimere(", terminus %s",
                    ordo_mora_scribere(v[k].terminus, piscina));
            }
        }
        alioquin
        {
            imprimere("EXSPECTAT %u %s %s (%s)", v[k].numerus, pondus,
                ordo_mora_scribere(nunc - v[k].petita, piscina),
                v[k].causa);
        }
        imprimere(" | %s | %s", v[k].arbor, v[k].scopus);
        si (ordo_commissum_scribere(&v[k], piscina)[0] != '\0')
        {
            imprimere(" | %s", ordo_commissum_scribere(&v[k], piscina));
        }
        imprimere("\n");
        si (_monitum(sedes, &v[k], piscina)[0] != '\0')
        {
            imprimere("          MONITUM: cursus %u %s. Rogate arborem"
                " %s\n", v[k].numerus,
                _monitum(sedes, &v[k], piscina), v[k].arbor);
        }
    }
    _ludum_nuntiare(sedes, nunc, piscina);
    redde I;
}

/* Aedificatio cursui mensurae cedit, sine tessera: statim redit nisi
 * mensura currit; aliter donec nulla currit, ad summum 'limes'
 * secundas. Semper ZEPHYRUM: aedificatio postea pergit. */
interior s32
_quies (
         s64  limes,
     Piscina* piscina)
{
    constans character* sedes    = _sedes();
                   s64  initium  = _nunc();
                   b32  dictum   = FALSUM;

    per (;;)
    {
            Piscina* g =
                piscina_generare_dynamicum("ordo_quies", 65536);
        OrdoTessera t;

        si (!_mensuram_invenire(sedes, &t, g))
        {
            piscina_destruere(g);
            redde ZEPHYRUM;
        }
        si (_nunc() - initium >= limes)
        {
            fprintf(stderr, "ordo: mensura %u adhuc currit, sed limes"
                " exspectandi (%s) attactus est: aedificatio pergit\n",
                t.numerus, ordo_mora_scribere(limes, piscina));
            piscina_destruere(g);
            redde ZEPHYRUM;
        }
        si (!dictum)
        {
            fprintf(stderr, "ordo: mensura %u currit iam %s (%s | %s):"
                " aedificatio exspectat, ad summum %s\n", t.numerus,
                ordo_mora_scribere(_nunc() - t.coepta, g), t.arbor,
                t.scopus, ordo_mora_scribere(limes, g));
            dictum = VERUM;
        }
        piscina_destruere(g);
        fenestra_dormire(PAUSA_QUIETIS);
    }
}

interior s32
_tollere (
                   i32  numerus,
    constans character* directorium,
               Piscina* piscina)
{
     constans character* sedes = _sedes();
            OrdoTessera  t;
             OrdoPondus  p;
                    i32  codex;
     constans character* causa;

    si (!ordo_tesseram_legere(sedes, numerus, &t, piscina))
    {
        fprintf(stderr, "ordo: cursus %u ignotus\n", numerus);
        redde ORDO_EXITUS_NIHIL;
    }
    si (ordo_exitum_legere(sedes, numerus, &codex, &causa, piscina))
    {
        fprintf(stderr, "ordo: cursus %u iam finitus (%s)\n", numerus,
            causa);
        redde ORDO_EXITUS_NIHIL;
    }
    /* suum quisque: ex arbore ipsius cursus solum */
    p = ordo_pondus_derivare(NIHIL, ZEPHYRUM, directorium, directorium,
        piscina);
    si (strcmp(p.arbor, t.arbor) != ZEPHYRUM)
    {
        fprintf(stderr, "ordo: cursus %u arboris alienae est (%s) -"
            " non tangitur\n", numerus, t.arbor);
        redde ORDO_EXITUS_NIHIL;
    }
    si (!ordo_plagulam_scribere(
            ordo_via(sedes, "cursus", numerus, "tolle", piscina),
            "tolle\n",
            piscina))
    {
        redde ORDO_EXITUS_NIHIL;
    }
    imprimere("ordo: cursus %u tollitur\n", numerus);
    redde ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Piscina* piscina = piscina_generare_dynamicum("ordo", 262144);

    ordo_hospes_parare();
    si (argc == III && strcmp(argv[I], "-mitte") == ZEPHYRUM)
    {
        redde _mittere(argv[0], argv[II], piscina);
    }
    si (argc == III && strcmp(argv[I], "-custos") == ZEPHYRUM)
    {
        redde _custodire(argv[II], piscina);
    }
    si (argc == III && strcmp(argv[I], "-medius") == ZEPHYRUM)
    {
        redde ordo_hospes_medius(argv[0], "-custos", argv[II]);
    }
    si (argc == II && strcmp(argv[I], "-quis") == ZEPHYRUM)
    {
        redde _quis(piscina);
    }
    si (argc == III && strcmp(argv[I], "-quies") == ZEPHYRUM)
    {
        redde _quies((s64)atol(argv[II]), piscina);
    }
    si (argc >= III && strcmp(argv[I], "-sequi") == ZEPHYRUM)
    {
        redde _sequi(_sedes(), (i32)atol(argv[II]), argc > III);
    }
    si (argc == IV && strcmp(argv[I], "-tolle") == ZEPHYRUM)
    {
        redde _tollere((i32)atol(argv[II]), argv[III], piscina);
    }
    fprintf(stderr, "ordo: per tools/ordo.sh vocatur\n");
    redde ORDO_EXITUS_NIHIL;
}
