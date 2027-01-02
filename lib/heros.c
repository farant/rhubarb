/* heros.c - vide heros.h */

#include "heros.h"
#include <string.h>

#define SCALA_MUNDI  0.5525f    /* 3.62 -> 2.00 */
#define CUCULLI_RATIO  1024.0f  /* potentia duorum: exacta */

nomen structura {
    constans character* titulus;
                   s32  parens;
    StereometriaVector  locus;
} Os;

hic_manens constans Os OSSA[HEROIS_ARTICULI] = {
    { "radix", -1, { 0.0f, 0.0f, 0.0f } },
    { "corpus", HEROIS_RADIX, { 0.0f, 1.22f, 0.0f } },
    { "caput", HEROIS_CORPUS, { 0.0f, 2.52f, -0.02f } },
    { "pilleus", HEROIS_CAPUT, { 0.0f, 3.06f, 0.04f } },
    { "oculus_sin", HEROIS_CAPUT, { 0.205f, 2.915f, 0.435f } },
    { "oculus_dex", HEROIS_CAPUT, { -0.205f, 2.915f, 0.435f } },
    { "auris_sin", HEROIS_CAPUT, { 0.34f, 3.14f, 0.0f } },
    { "auris_dex", HEROIS_CAPUT, { -0.34f, 3.14f, 0.0f } },
    { "bracchium_sin", HEROIS_CORPUS, { 0.42f, 2.36f, 0.0f } },
    { "antebracchium_sin", HEROIS_BRACCHIUM_SINISTRUM,
        { 0.42f, 1.90f, 0.0f } },
    { "bracchium_dex", HEROIS_CORPUS, { -0.42f, 2.36f, 0.0f } },
    { "antebracchium_dex", HEROIS_BRACCHIUM_DEXTRUM,
        { -0.42f, 1.90f, 0.0f } },
    { "crus_sin", HEROIS_RADIX, { 0.225f, 1.20f, 0.0f } },
    { "crus_dex", HEROIS_RADIX, { -0.225f, 1.20f, 0.0f } },
    { "cauda", HEROIS_CORPUS, { 0.0f, 1.64f, -0.31f } },
    { "manus_sin", HEROIS_ANTEBRACCHIUM_SINISTRUM,
        { 0.42f, 1.53f, 0.0f } },
    { "manus_dex", HEROIS_ANTEBRACCHIUM_DEXTRUM,
        { -0.42f, 1.53f, 0.0f } },
    { "stola_ant", HEROIS_CORPUS, { 0.0f, 1.76f, 0.0f } },
    { "stola_post", HEROIS_CORPUS, { 0.0f, 1.76f, 0.0f } },
    { "mandibula", HEROIS_CAPUT, { 0.0f, 2.74f, 0.36f } },
    { "saccus", HEROIS_SARCINA, { 0.46f, 1.80f, -0.66f } },
    { "pes_sin", HEROIS_TIBIA_SINISTRA, { 0.225f, 0.18f, 0.0f } },
    { "pes_dex", HEROIS_TIBIA_DEXTRA, { -0.225f, 0.18f, 0.0f } },
    { "tibia_sin", HEROIS_CRUS_SINISTRUM, { 0.225f, 0.70f, 0.0f } },
    { "tibia_dex", HEROIS_CRUS_DEXTRUM, { -0.225f, 0.70f, 0.0f } },
    { "cauda_apex", HEROIS_CAUDA, { 0.0f, 1.14f, -0.58f } },
    { "sarcina", HEROIS_CORPUS, { 0.0f, 2.45f, -0.34f } },
    { "baculum", HEROIS_MANUS_DEXTRA, { -0.42f, 1.42f, 0.0f } },
    { "baculum_sarcinae", HEROIS_SARCINA, { -0.60f, 2.20f, -0.88f } },
    { "lacinia_sin", HEROIS_CORPUS, { 0.12f, 1.76f, 0.0f } },
    { "lacinia_dex", HEROIS_CORPUS, { -0.12f, 1.76f, 0.0f } },
    { "focale", HEROIS_CORPUS, { 0.0f, 2.42f, 0.40f } },
    { "patina", HEROIS_SARCINA, { 0.0f, 2.63f, -1.10f } },
    { "perspicilla", HEROIS_CAPUT, { 0.0f, 2.87f, 0.45f } },
    { "petasi_apex", HEROIS_PILLEUS, { 0.12f, 3.44f, -0.19f } },
    { "scintilla", HEROIS_BACULUM,
        { -0.42f, 1.42f - HEROIS_VIRGAE_LONGITUDO, 0.0f } },
    { "pera", HEROIS_CORPUS, { 0.775f, 1.36f, 0.02f } },
    { "cauda_cuspis", HEROIS_CAUDA_APEX, { 0.0f, 0.62f, -0.53f } },
    { "favilla", HEROIS_CORPUS, { 0.42f, 2.50f, -0.02f } },
    { "flamma", HEROIS_FAVILLA, { 0.43f, 2.60f, -0.07f } },
    { "rutabulum", HEROIS_MANUS_SINISTRA, { 0.42f, 1.42f, 0.0f } },
    { "cucullus", HEROIS_CORPUS, { 0.0f, 2.60f, -0.30f } },
    { "pallium", HEROIS_CORPUS, { 0.0f, 2.42f, -0.27f } },
    { "sinus_sin", HEROIS_ANTEBRACCHIUM_SINISTRUM,
        { 0.42f, 1.78f, 0.0f } },
    { "sinus_dex", HEROIS_ANTEBRACCHIUM_DEXTRUM,
        { -0.42f, 1.78f, 0.0f } }
};

constans character*
heros_articuli_titulus (
    i32 articulus)
{
    redde articulus < (i32)HEROIS_ARTICULI ? OSSA[articulus].titulus
        : NIHIL;
}

s32
heros_articuli_parens (
    i32 articulus)
{
    redde articulus < (i32)HEROIS_ARTICULI ? OSSA[articulus].parens
        : -1;
}

b32
heros_figura_est (
    constans Statua* statua)
{
    i32 k;

    si (!statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        si (statua->nodi[k].parens != heros_articuli_parens(k))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

StereometriaVector
heros_articuli_locus (
    i32 articulus)
{
    redde articulus < (i32)HEROIS_ARTICULI ? OSSA[articulus].locus
        : stereometria_vector(0.0f, 0.0f, 0.0f);
}

b32
heros_nodus_pingitur (
    constans Statua* statua,
                i32  nodus)
{
    constans StatuaRete* rete;
                    i32  k;

    si (   !statua || nodus >= statua->nodorum
        || statua->nodi[nodus].rete < 0)
    {
        redde FALSUM;
    }
    rete = &statua->retia[statua->nodi[nodus].rete];
    per (k = ZEPHYRUM; k < rete->partium; k++)
    {
        si (statua->partes[rete->pars_prima + k].indicum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
heros_mensurae (
    HerosMensurae* m)
{
    m->scala    = SCALA_MUNDI;
    m->coxa     = OSSA[HEROIS_CRUS_SINISTRUM].locus;
    m->genu     = OSSA[HEROIS_TIBIA_SINISTRA].locus;
    m->talus    = OSSA[HEROIS_PES_SINISTER].locus;
    m->umerus   = OSSA[HEROIS_BRACCHIUM_SINISTRUM].locus;
    m->cubitus  = OSSA[HEROIS_ANTEBRACCHIUM_SINISTRUM].locus;
    m->carpus   = OSSA[HEROIS_MANUS_SINISTRA].locus;
    m->pugnus   = m->carpus.y - OSSA[HEROIS_BACULUM].locus.y;
}

interior vacuum
_contrahere (
    StereometriaMatrix* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < XII; k++)
    {
        m->e[k] = 0.0f;
    }
}

vacuum
heros_partes_celare (
    StereometriaMatrix* matrices,
                   i32  partes)
{
    si (partes & HEROS_PARS_PILLEUS)
    {
        _contrahere(&matrices[HEROIS_PILLEUS]);
        _contrahere(&matrices[HEROIS_PETASI_APEX]);
    }
    si (partes & HEROS_PARS_PERSPICILLA)
    {
        _contrahere(&matrices[HEROIS_PERSPICILLA]);
    }
    si (partes & HEROS_PARS_PERA)
    {
        _contrahere(&matrices[HEROIS_PERA]);
    }
    si (partes & HEROS_PARS_SARCINA)
    {
        _contrahere(&matrices[HEROIS_SARCINA]);
        _contrahere(&matrices[HEROIS_SACCUS]);
        _contrahere(&matrices[HEROIS_PATINA]);
    }
    si (partes & HEROS_PARS_BACULUM)
    {
        _contrahere(&matrices[HEROIS_BACULUM]);
        _contrahere(&matrices[HEROIS_SCINTILLA]);
        _contrahere(&matrices[HEROIS_RUTABULUM]);
    }
    si (partes & HEROS_PARS_FAVILLA)
    {
        _contrahere(&matrices[HEROIS_FAVILLA]);
        _contrahere(&matrices[HEROIS_FLAMMA]);
    }
    si (partes & (HEROS_PARS_SARCINA | HEROS_PARS_BACULUM))
    {
        _contrahere(&matrices[HEROIS_BACULUM_SARCINAE]);
    }
}

b32
heros_cucullum_habet (
    constans Statua* statua)
{
    redde statua && statua->nodorum == (i32)HEROIS_ARTICULI
        && heros_nodus_pingitur(statua, HEROIS_CUCULLUS)
        && heros_nodus_pingitur(statua, HEROIS_PILLEUS);
}

vacuum
heros_cucullum_deicere (
    Statua* statua)
{
    si (heros_cucullum_habet(statua))
    {
        statua->nodi[HEROIS_PILLEUS].scala = stereometria_vector(
            1.0f / CUCULLI_RATIO, 1.0f / CUCULLI_RATIO,
            1.0f / CUCULLI_RATIO);
    }
}

vacuum
heros_cucullum_ponere (
    StereometriaMatrix* matrices,
                   b32  sursum)
{
    i32 k;

    si (!sursum)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < XII; k++)
    {
        matrices[HEROIS_PILLEUS].e[k] *= CUCULLI_RATIO;
    }
    _contrahere(&matrices[HEROIS_CUCULLUS]);
    _contrahere(&matrices[HEROIS_AURIS_SINISTRA]);
    _contrahere(&matrices[HEROIS_AURIS_DEXTRA]);
}

interior f32
_altitudo_nodi (
    constans Statua* statua,
                i32  nodus)
{
    f32 y = 0.0f;
    s32 k;

    per (k = (s32)nodus; k >= ZEPHYRUM; k = statua->nodi[k].parens)
    {
        y += statua->nodi[k].translatio.y;
    }
    redde y;
}

b32
heros_tricam_gerit (
    constans Statua* statua,
                i32  cauda,
                i32  cuspis,
                i32  bracchium)
{
    redde heros_nodus_pingitur(statua, cauda)
        && heros_nodus_pingitur(statua, cuspis)
        && bracchium < statua->nodorum && _altitudo_nodi(statua, cauda)
            > _altitudo_nodi(statua, bracchium);
}
