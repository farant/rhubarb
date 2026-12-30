/* scriptum_ludi.c - scripta ludi per officinam: vide scriptum_ludi.h */

#include "scriptum_ludi.h"
#include "chorda.h"
#include "filum.h"
#include "officina.h"
#include "silva.h"
#include <stdio.h>
#include <string.h>

#define VIAE_CAPACITAS    DXII
#define CAPUT_PORTAE      "porta_ludi.h"
#define ARGUMENTA_MAXIMA  VIII
#define ALVEUS_FONTIUM    (LXIV * MXXIV)
#define ALVEUS_ARBORIS    (II * MXXIV * MXXIV)
#define ALVEUS_OFFICINAE  (II * MXXIV * MXXIV)

nomen structura {
    constans character* titulus;
       ScriptumFunctio  functio;
                vacuum* contextus;
} FunctioLudi;

nomen structura {
          i32 subiectum;
    character clavis[SCRIPTUM_CLAVIS];
          f64 numerus;
} Memoria;

/* scriptum unum lectum et nexum; piscinae cum eo abeunt */
nomen structura {
            Piscina* fontes;        /* textus: quibus mutatio videatur */
             chorda  scriptum;
             chorda  caput;
    OfficinaPiscina* officina;
     MedullaModulus* modulus;
      MedullaLineae* lineae;
              Regio* regio;
          Machinula* machinula;     /* NIHIL: nihil currit */
} Generatio;

structura Scriptum {
    constans character* introitus;
             character  via[VIAE_CAPACITAS];
             character  via_capitis[VIAE_CAPACITAS];
             Generatio  currens;
    /* textus ultimi lecti, etiam recusati: idem bis non legitur */
               Piscina* visi;
                chorda  scriptum_visum;
                chorda  caput_visum;
           FunctioLudi  functiones[SCRIPTUM_FUNCTIONES];
                   i32  functionum;
               Memoria  memoriae[SCRIPTUM_MEMORIAE];
                   i32  memoriarum;
                   i32  subiectum;
                   b32  sistitur;
                   i64  instructiones;
             character  causa[SCRIPTUM_CAUSA];
};

interior OfficinaChorda
_och (
    constans character* litterae)
{
    unio { constans character* c; insignatus character* m; } u;
    OfficinaChorda fructus;

    u.c              = litterae;
    fructus.datum    = u.m;
    fructus.mensura  = (insignatus integer)strlen(litterae);
    redde fructus;
}


/* ==================================================
 * Memoria
 * ================================================== */

interior Memoria*
_memoriam_quaerere (
              Scriptum* s,
    constans character* clavis)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->memoriarum; k++)
    {
        si (   s->memoriae[k].subiectum              == s->subiectum
            && strcmp(s->memoriae[k].clavis, clavis) == ZEPHYRUM)
        {
            redde &s->memoriae[k];
        }
    }
    redde NIHIL;
}

interior b32
_memoriam_legere (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    constans Memoria* m;

    si (numerus != I || argumenta[ZEPHYRUM].genus != SCRIPTUM_LITTERAE)
    {
        redde FALSUM;
    }
    m = _memoriam_quaerere((Scriptum*)contextus,
        argumenta[ZEPHYRUM].litterae);
    exitus->genus    = SCRIPTUM_NUMERUS;
    exitus->numerus  = m ? m->numerus : 0.0;
    redde VERUM;
}

interior b32
_memoriam_scribere (
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus)
{
    Scriptum* s = (Scriptum*)contextus;
     Memoria* m;

    (vacuum)exitus;
    si (   numerus                              != II
        || argumenta[ZEPHYRUM].genus            != SCRIPTUM_LITTERAE
        || argumenta[I].genus                   != SCRIPTUM_NUMERUS
        || strlen(argumenta[ZEPHYRUM].litterae) >= SCRIPTUM_CLAVIS)
    {
        redde FALSUM;
    }
    m = _memoriam_quaerere(s, argumenta[ZEPHYRUM].litterae);
    si (!m)
    {
        si (s->memoriarum >= SCRIPTUM_MEMORIAE)
        {
            redde FALSUM;
        }
        m             = &s->memoriae[s->memoriarum++];
        m->subiectum  = s->subiectum;
        strcpy(m->clavis, argumenta[ZEPHYRUM].litterae);
    }
    m->numerus = argumenta[I].numerus;
    redde VERUM;
}


/* ==================================================
 * Porta
 * ================================================== */

/* 'porta' scripti: litterae et tabulae omnes per machinulam probantur
 * antequam ludus eas legit */
interior integer
_portam_agere (
                             Machinula* machinula,
                                vacuum* contextus,
     constans insignatus longus longus* a,
                               integer  numerus,
              insignatus longus longus* fructus)
{
              Scriptum* s = (Scriptum*)contextus;
         ScriptumValor  argumenta[ARGUMENTA_MAXIMA];
         ScriptumValor  exitus;
    constans character* titulus;
             character  nuntius[CLX];
               integer  quot;
                   i32  k;

    si (numerus != IV)
    {
        machinula_vitium_ponere(machinula, "porta: forma prava");
        redde FALSUM;
    }
    titulus  = machinula_textum_legere(machinula, a[ZEPHYRUM]);
    quot     = (integer)a[II];
    si (!titulus)
    {
        redde FALSUM;
    }
    si (quot < ZEPHYRUM || quot > ARGUMENTA_MAXIMA)
    {
        machinula_vitium_ponere(machinula,
            "porta: numerus argumentorum pravus");
        redde FALSUM;
    }
    si (   (quot > ZEPHYRUM && !machinula_memoriam_legere(machinula,
               a[I], argumenta, (memoriae_index)quot
                   * magnitudo(ScriptumValor)))
        || !machinula_memoriam_legere(machinula, a[III], &exitus,
               magnitudo(exitus)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)quot; k++)
    {
        si (argumenta[k].genus == SCRIPTUM_LITTERAE)
        {
            argumenta[k].litterae = machinula_textum_legere(machinula,
                (insignatus longus longus)(memoriae_index)
                    argumenta[k].litterae);
            si (!argumenta[k].litterae)
            {
                redde FALSUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < s->functionum; k++)
    {
        si (strcmp(s->functiones[k].titulus, titulus) == ZEPHYRUM)
        {
            memset(&exitus, ZEPHYRUM, magnitudo(exitus));
            si (!s->functiones[k].functio(s->functiones[k].contextus,
                argumenta, (i32)quot, &exitus))
            {
                sprintf(nuntius, "porta: argumenta prava: %.100s",
                    titulus);
                machinula_vitium_ponere(machinula, nuntius);
                redde FALSUM;
            }
            *fructus = I;
            redde machinula_memoriam_scribere(machinula, a[III],
                &exitus, magnitudo(exitus));
        }
    }
    sprintf(nuntius, "porta: functio ignota: %.100s", titulus);
    machinula_vitium_ponere(machinula, nuntius);
    redde FALSUM;
}


/* ==================================================
 * Generatio
 * ================================================== */

interior vacuum
_generationem_delere (
    Generatio* g)
{
    si (g->machinula)
    {
        machinula_ansas_claudere(g->machinula);
    }
    si (g->regio)
    {
        regio_destruere(g->regio);
    }
    si (g->officina)
    {
        officina_piscina_destruere(g->officina);
    }
    si (g->fontes)
    {
        piscina_destruere(g->fontes);
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
}

interior b32
_introitum_habet (
    constans MedullaModulus* modulus,
         constans character* introitus)
{
    memoriae_index mensura = strlen(introitus);
               i32 k;

    per (k = ZEPHYRUM; k < officina_xar_numerus(modulus->functiones);
        k++)
    {
        constans MedullaFunctio* f = *(MedullaFunctio**)
            officina_xar_obtinere(modulus->functiones, k);

        si (   f->titulus.mensura                           == mensura
            && memcmp(f->titulus.datum, introitus, mensura) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* causae brevi nomen plagulae sufficit: via longa id ipsum absconderet
 * (schirmus litteras paucas capit) */
interior constans character*
_plagulae_nomen (
    constans Scriptum* s)
{
    constans character* nomen_solum = strrchr(s->via, '/');

    redde nomen_solum ? nomen_solum + I : s->via;
}

/* relatio plena in terminale; causa brevis: 'via:linea: ...' */
interior vacuum
_syntaxin_dicere (
                  Scriptum* s,
              SilvaPiscina* arbor,
     constans SilvaParsura* parsura,
        constans character* fons,
                       i32  mensura)
{
    SilvaChorda relatio;
            i32 linea = ZEPHYRUM;

    si (parsura && parsura->numerus_errorum > ZEPHYRUM)
    {
        relatio = silva_mortes_scribere(arbor, s->via, parsura,
            &SILVA_C89_REGISTRUM, fons, mensura, FALSUM, NIHIL, NIHIL,
            &linea);
        fprintf(stderr, "%.*s\n", (integer)relatio.mensura,
            (constans character*)relatio.datum);
    }
    sprintf(s->causa, "%.180s:%u: syntaxis fracta", _plagulae_nomen(s),
        linea);
}

/* parsura et demissio: mundus prior adhuc vivit et currere potest */
interior b32
_demittere (
     Scriptum* s,
    Generatio* g)
{
      SilvaPiscina* arbor = silva_piscina_generare_dynamicum(
          "scriptum arbor", ALVEUS_ARBORIS);
    SilvaContextus* ctx;
     SilvaOraculum* oraculum;
      SilvaParsura* parsura  = NIHIL;
    SilvaSemantica* sem      = NIHIL;
         character* caput    = chorda_ut_cstr(g->caput, g->fontes);
         character* fons     = chorda_ut_cstr(g->scriptum, g->fontes);

    g->officina = officina_piscina_generare_dynamicum(
        "scriptum officina", ALVEUS_OFFICINAE);
    si (!arbor || !g->officina || !caput || !fons)
    {
        silva_piscina_destruere(arbor);
        sprintf(s->causa, "memoria deest");
        redde FALSUM;
    }
    ctx       = silva_contextus_creare(arbor);
    oraculum  = silva_oraculum_creare(arbor);
    si (   ctx && oraculum
        && silva_contextus_praebere(ctx, CAPUT_PORTAE, caput,
               g->caput.mensura))
    {
        parsura = silva_c89_parsare_cum_contextu(arbor, ctx, s->via,
            fons, g->scriptum.mensura, oraculum);
    }
    si (   parsura && parsura->successus && parsura->commissio
        && parsura->numerus_errorum == ZEPHYRUM)
    {
        sem = silva_c89_semantica_analysare_clausa(arbor, parsura,
            NIHIL, oraculum, SILVA_CLAUSURA_ORDINARIA, NIHIL);
    }
    si (!sem)
    {
        _syntaxin_dicere(s, arbor, parsura, fons, g->scriptum.mensura);
        silva_piscina_destruere(arbor);
        redde FALSUM;
    }
    g->modulus = demissio_currere(g->officina, parsura, sem,
        _och(s->via));
    si (g->modulus)
    {
        g->lineae = demissio_lineas_colligere(g->officina, g->modulus,
            parsura);
    }
    silva_piscina_destruere(arbor);
    si (!g->modulus)
    {
        sprintf(s->causa, "%.180s: demissio fracta",
            _plagulae_nomen(s));
        redde FALSUM;
    }
    si (!_introitum_habet(g->modulus, s->introitus))
    {
        sprintf(s->causa, "%.160s: functio '%.40s' deest",
            _plagulae_nomen(s),
            s->introitus);
        redde FALSUM;
    }
    redde VERUM;
}

/* basis regionis una est: generatio prior iam deleta sit */
interior b32
_nectere (
     Scriptum* s,
    Generatio* g)
{
    Conexio* conexio;

    g->regio  = regio_generare(g->officina);
    conexio   = g->regio ? conexio_creare(g->officina, g->regio)
        : NIHIL;
    si (   conexio && conexio_modulum_addere(conexio, g->modulus)
        && conexio_nectere(conexio))
    {
        g->machinula = machinula_creare(g->officina, conexio, g->regio);
    }
    si (!g->machinula)
    {
        sprintf(s->causa, "%.180s: nexus fractus", _plagulae_nomen(s));
        redde FALSUM;
    }
    regio_custodiam_ponere(g->regio, VERUM);
    si (g->lineae)
    {
        machinula_lineas_praebere(g->machinula, ZEPHYRUM, g->lineae);
    }
    machinula_modum_ponere(g->machinula, SCRIPTUM_MODUS);
    /* scriptum ludum per portam solam tangit */
    machinula_recusationes_ponere(g->machinula,
        MACHINULA_RECUSARE_SCRIPTURAS | MACHINULA_RECUSARE_TEMPUS
        | MACHINULA_RECUSARE_INITUM | MACHINULA_RECUSARE_PROCESSUS
        | MACHINULA_RECUSARE_DESCRIPTORES);
    /* scriptum quod portam non vocat licet */
    (vacuum)machinula_portam_ponere(g->machinula, _och("porta"),
        _portam_agere, s);
    redde VERUM;
}

interior b32
_plagulas_legere (
    Scriptum* s,
     Piscina* piscina,
      chorda* scriptum,
      chorda* caput)
{
    si (!filum_existit(s->via) || !filum_existit(s->via_capitis))
    {
        redde FALSUM;
    }
    *scriptum  = filum_legere_totum(s->via, piscina);
    *caput     = filum_legere_totum(s->via_capitis, piscina);
    redde scriptum->mensura > ZEPHYRUM && caput->mensura > ZEPHYRUM;
}

interior b32
_onerare (
    Scriptum* s)
{
    Generatio nova;

    memset(&nova, ZEPHYRUM, magnitudo(nova));
    nova.fontes = piscina_generare_dynamicum("scriptum fontes",
        ALVEUS_FONTIUM);
    si (!nova.fontes)
    {
        sprintf(s->causa, "memoria deest");
        redde FALSUM;
    }
    si (!_plagulas_legere(s, nova.fontes, &nova.scriptum, &nova.caput))
    {
        sprintf(s->causa, "%.180s aut " CAPUT_PORTAE " non legitur",
            _plagulae_nomen(s));
        _generationem_delere(&nova);
        redde FALSUM;
    }
    piscina_vacare(s->visi);
    s->scriptum_visum  = chorda_transcribere(nova.scriptum, s->visi);
    s->caput_visum     = chorda_transcribere(nova.caput, s->visi);
    si (!_demittere(s, &nova))
    {
        _generationem_delere(&nova);
        redde FALSUM;
    }
    _generationem_delere(&s->currens);
    s->sistitur = FALSUM;
    si (!_nectere(s, &nova))
    {
        _generationem_delere(&nova);
        redde FALSUM;
    }
    s->currens          = nova;
    s->causa[ZEPHYRUM]  = '\0';
    redde VERUM;
}


/* ==================================================
 * Publica
 * ================================================== */

Scriptum*
scriptum_creare (
               Piscina* piscina,
    constans character* introitus)
{
    Scriptum* s = (Scriptum*)piscina_allocare_ordinatum(piscina,
        magnitudo(Scriptum), VIII);

    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->introitus  = introitus;
    s->visi       = piscina_generare_dynamicum("scriptum visum",
        ALVEUS_FONTIUM);
    si (   !s->visi
        || !scriptum_functionem_addere(s, "memoria.legere",
               _memoriam_legere, s)
        || !scriptum_functionem_addere(s, "memoria.scribere",
               _memoriam_scribere, s))
    {
        redde NIHIL;
    }
    redde s;
}

vacuum
scriptum_destruere (
    Scriptum* s)
{
    si (!s)
    {
        redde;
    }
    _generationem_delere(&s->currens);
    si (s->visi)
    {
        piscina_destruere(s->visi);
        s->visi = NIHIL;
    }
}

b32
scriptum_functionem_addere (
              Scriptum* s,
    constans character* titulus,
       ScriptumFunctio  functio,
                vacuum* contextus)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->functionum; k++)
    {
        si (strcmp(s->functiones[k].titulus, titulus) == ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    si (s->functionum >= SCRIPTUM_FUNCTIONES)
    {
        redde FALSUM;
    }
    s->functiones[s->functionum].titulus    = titulus;
    s->functiones[s->functionum].functio    = functio;
    s->functiones[s->functionum].contextus  = contextus;
    s->functionum++;
    redde VERUM;
}

b32
scriptum_onerare (
              Scriptum* s,
    constans character* via)
{
    memoriae_index directorium = strlen(via);

    dum (   directorium > ZEPHYRUM && via[directorium - I] != '/'
         && via[directorium - I] != '\\')
    {
        directorium--;
    }
    si (   strlen(via) >= VIAE_CAPACITAS
        || directorium + magnitudo(CAPUT_PORTAE) > VIAE_CAPACITAS)
    {
        sprintf(s->causa, "via nimis longa");
        redde FALSUM;
    }
    strcpy(s->via, via);
    memcpy(s->via_capitis, via, directorium);
    strcpy(s->via_capitis + directorium, CAPUT_PORTAE);
    redde _onerare(s);
}

ScriptumEventus
scriptum_renovare (
    Scriptum* s)
{
    PiscinaNotatio nota;
            chorda scriptum;
            chorda caput;
               b32 idem;

    si (!s->via[ZEPHYRUM])
    {
        redde SCRIPTUM_IDEM;
    }
    nota = piscina_notare(s->visi);
    /* editor plagulam modo tollit et reponit: postea iterum */
    idem = !_plagulas_legere(s, s->visi, &scriptum, &caput)
        || (   chorda_aequalis(scriptum, s->scriptum_visum)
            && chorda_aequalis(caput, s->caput_visum));
    piscina_reficere(s->visi, nota);
    si (idem)
    {
        redde SCRIPTUM_IDEM;
    }
    redde _onerare(s) ? SCRIPTUM_NOVUM : SCRIPTUM_RECUSATUM;
}

b32
scriptum_vocare (
    Scriptum* s,
         i32  subiectum)
{
             Machinula* m = s->currens.machinula;
       MachinulaExitus  exitus;
                   i64  prior;
        OfficinaChorda  via;
    insignatus integer  linea = ZEPHYRUM;

    si (!m || s->sistitur)
    {
        redde FALSUM;
    }
    s->subiectum      = subiectum;
    prior             = machinula_numerus_instructionum(m);
    exitus            = machinula_currere(m, _och(s->introitus));
    s->instructiones  = machinula_numerus_instructionum(m) - prior;
    si (exitus.genus == MACHINULA_BENE)
    {
        redde VERUM;
    }
    s->sistitur = VERUM;
    /* locus in scripto ipso, non in capite portae */
    {
        i32 k = machinula_tabulata_numerus(m);

        via.mensura = ZEPHYRUM;
        dum (k > ZEPHYRUM)
        {
            k--;
            si (   machinula_locum_inspicere(m, k, &via, &linea)
                && via.mensura == strlen(s->via)
                && memcmp(via.datum, s->via, via.mensura) == ZEPHYRUM)
            {
                frange;
            }
            linea = ZEPHYRUM;
        }
    }
    sprintf(s->causa, "%.120s:%u: %.*s", _plagulae_nomen(s), linea,
        (integer)(exitus.nuntius.mensura > C ? C
            : exitus.nuntius.mensura),
        (constans character*)exitus.nuntius.datum);
    redde FALSUM;
}

vacuum
scriptum_memoriam_vacare (
    Scriptum* s)
{
    s->memoriarum = ZEPHYRUM;
}

constans character*
scriptum_causa (
    constans Scriptum* s)
{
    redde s->causa;
}

i64
scriptum_instructiones (
    constans Scriptum* s)
{
    redde s->instructiones;
}
