/* probatio_auris.c - auris_metiri (auris.h; auris planum T6-T7)
 *
 * Signa synthetica cum responsis notis (spec V.1): sinus, strepitus
 * albus et roseus, involucrum notum, crepitus periodici, vitia
 * plantata, stereo, sonoritas, spectrogramma; Review Focus I-IV
 * (sonus brevior tabula, silentium, frequentiae aliae, non finita);
 * memoria. Definitiones communes cum auscultatio (D12). */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "sors.h"
#include "sonitus.h"
#include "sonoritas.h"
#include "carmen.h"
#include "auscultatio.h"
#include "auris.h"
#include "credo.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "lectiones.h"
#include <math.h>
#include <stdio.h>

#define PI_DUPLEX 3.14159265358979323846

/* sinus mono: amplitudo, frequentia, secunda, phase 0 */
interior f32*
_sinus (
         f64  amplitudo,
         f64  frequentia_soni,
         i32  quadra,
         i32  frequentia,
     Piscina* p)
{
    f32* x = (f32*)piscina_allocare(p, (memoriae_index)(quadra + I)
                                       * magnitudo(f32));
    i32 t;

    per (t = ZEPHYRUM; t < quadra; t++)
    {
        x[t] = (f32)(amplitudo * sin(II * PI_DUPLEX * frequentia_soni
                                     * (f64)t / (f64)frequentia));
    }
    redde x;
}

interior b32
_finitum (
    f32 v)
{
    redde v == v && v < 1e30f && v > -1e30f;
}

/* omnes numeri analysis finiti? */
interior b32
_finita (
    constans AurisAnalysis* a)
{
    i32 t;
    i32 k;

    si (   !_finitum(a->apex_dbfs) || !_finitum(a->rms_dbfs)
        || !_finitum(a->crista_db) || !_finitum(a->centrum_medium)
        || !_finitum(a->declinatio_media)
        || !_finitum(a->planities_media)
        || !_finitum(a->sonoritas.integrata)
        || !_finitum(a->sonoritas.ambitus)
        || !_finitum(a->sonoritas.momentanea_maxima)
        || !_finitum(a->impetus) || !_finitum(a->lapsus_sexaginta)
        || !_finitum(a->continuum) || !_finitum(a->correlatio)
        || !_finitum(a->latitudo) || !_finitum(a->aequilibrium_db)
        || !_finitum(a->iactura_mono_db))
    {
        redde FALSUM;
    }
    per (t = ZEPHYRUM; t < a->tabularum_numerus; t++)
    {
        constans AurisTabula* b = &a->tabulae[t];

        si (   !_finitum(b->rms_dbfs) || !_finitum(b->apex_dbfs)
            || !_finitum(b->centrum) || !_finitum(b->planities)
            || !_finitum(b->fluxus) || !_finitum(b->declinatio)
            || !_finitum(b->sonoritas_momentanea))
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
        {
            si (!_finitum(b->bandae[k]))
            {
                redde FALSUM;
            }
        }
        per (k = ZEPHYRUM; k < a->ordines; k++)
        {
            si (!_finitum(a->spectrogramma[t * a->ordines + k]))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* vitia generis in analysi */
interior i32
_vitia (
    constans AurisAnalysis* a,
          AurisVitiumGenus  genus,
                       f32* tempus,
                       f32* valor)
{
    i32 k;
    i32 n = ZEPHYRUM;

    per (k = ZEPHYRUM; k < a->vitiorum_numerus; k++)
    {
        si (a->vitia[k].genus == genus)
        {
            si (n == ZEPHYRUM && tempus != NIHIL)
            {
                *tempus = a->vitia[k].tempus;
            }
            si (n == ZEPHYRUM && valor != NIHIL)
            {
                *valor = a->vitia[k].valor;
            }
            n++;
        }
    }
    redde n;
}

interior vacuum
_gradus_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             f32  maximus = 0.0f;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_gradus", 1048576);
    x = _sinus(0.5011872336, 1000.0, 48000, 48000, p);   /* -6 dBFS */
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_F32_PROXIMUS(a->apex_dbfs, -6.0f, 0.01f);
    CREDO_F32_PROXIMUS(a->rms_dbfs, -9.0103f, 0.01f);
    CREDO_F32_PROXIMUS(a->crista_db, 3.0103f, 0.02f);
    CREDO_F32_PROXIMUS(a->centrum_medium, 1000.0f, 30.0f);
    CREDO_AEQUALIS_I32(a->banda_dominans, III);
    CREDO_VERUM(a->planities_media < 0.05f);
    CREDO_VERUM(a->declinatio_media > 500.0f
                && a->declinatio_media < 2000.0f);
    CREDO_VERUM(!a->stereo);
    CREDO_VERUM(!a->silentium);
    per (t = II; t + VI < a->tabularum_numerus; t++)
    {
        si (a->tabulae[t].fluxus > maximus)
        {
            maximus = a->tabulae[t].fluxus;
        }
    }
    CREDO_VERUM(maximus < 0.05f * a->tabulae[ZEPHYRUM].fluxus);
    piscina_destruere(p);
}

/* strepitus roseus (Paul Kellet, 'economy') */
interior vacuum
_roseum (
     f32* x,
     i32  n,
    Sors* s)
{
    f64 b0 = 0.0;
    f64 b1 = 0.0;
    f64 b2 = 0.0;
    i32 t;

    per (t = ZEPHYRUM; t < n; t++)
    {
        f64 albus = sors_f64(s) * 2.0 - 1.0;

        b0    = 0.99765 * b0 + albus * 0.0990460;
        b1    = 0.96300 * b1 + albus * 0.2965164;
        b2    = 0.57000 * b2 + albus * 1.0526913;
        x[t]  = (f32)(0.1 * (b0 + b1 + b2 + albus * 0.1848));
    }
}

interior vacuum
_strepitus_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* albus;
             f32* roseus;
             f32* sinus;
   AurisAnalysis* a;
   AurisAnalysis* r;
   AurisAnalysis* s;
            Sors  sors;
             i32  t;
             i32  k;
             f64  albi[AURIS_BANDAE];
             f64  rosei[AURIS_BANDAE];

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_strepitus", 1048576);
    sors_seminare(&sors, XLII, ZEPHYRUM);
    albus   = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    roseus  = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 96000; t++)
    {
        albus[t] = (f32)(sors_f64(&sors) - 0.5);
    }
    _roseum(roseus, 96000, &sors);
    sinus  = _sinus(0.5, 1000.0, 96000, 48000, p);
    a      = auris_metiri(albus, 96000, I, 48000, NIHIL, p);
    r      = auris_metiri(roseus, 96000, I, 48000, NIHIL, p);
    s      = auris_metiri(sinus, 96000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL && r != NIHIL && s != NIHIL);
    CREDO_VERUM(a->planities_media > 0.5f);
    CREDO_VERUM(s->planities_media < a->planities_media);
    /* densitas: albus per Hz aequalis, roseus per octavam aequalis
     * (bandae II..VI: 250 Hz - 20 kHz), potentia media tabularum
     * (tabula una: banda angusta XI receptacula, +-1.5 dB fortuito) */
    per (k = II; k < AURIS_BANDAE; k++)
    {
        f32 infima;
        f32 suprema;
        f64 pa       = 0.0;
        f64 pr       = 0.0;
        i32 numerus  = ZEPHYRUM;

        per (t = VIII; t + VIII < a->tabularum_numerus; t++)
        {
            pa += pow(10.0, (f64)a->tabulae[t].bandae[k] / 10.0);
            pr += pow(10.0, (f64)r->tabulae[t].bandae[k] / 10.0);
            numerus++;
        }
        auris_bandae_fines(k, &infima, &suprema);
        albi[k]  = 10.0 * log10(pa / (f64)numerus)
                   - 10.0 * log10((f64)(suprema - infima));
        rosei[k] = 10.0 * log10(pr / (f64)numerus)
                   - 10.0 * log10(log((f64)suprema / (f64)infima)
                                  / log(2.0));
    }
    per (k = III; k < AURIS_BANDAE; k++)
    {
        si (   fabs(albi[k] - albi[II]) > 1.0
            || fabs(rosei[k] - rosei[II]) > 1.0)
        {
            imprimere("  banda %u: albus %.2f (II %.2f), roseus %.2f "
                      "(II %.2f)\n", k, albi[k], albi[II], rosei[k],
                      rosei[II]);
        }
        CREDO_F64_PROXIMUS(albi[k], albi[II], 1.0);
        CREDO_F64_PROXIMUS(rosei[k], rosei[II], 1.0);
    }
    piscina_destruere(p);
}

interior vacuum
_involucrum_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             i32  impetus        = CMLX;            /* XX ms */
             f64  tempus_lapsus  = 0.5 / log(1000.0);  /* -60 dB */

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_involucrum", 1048576);
    /* L ms silentium, deinde impetus XX ms et lapsus */
    x = _sinus(1.0, 1000.0, 36000, 48000, p);   /* 0.75 s */
    per (t = ZEPHYRUM; t < 36000; t++)
    {
        f64 g;
        i32 u = t >= MMCD ? t - MMCD : ZEPHYRUM;

        si (t < MMCD)
        {
            g = 0.0;
        }
        alioquin si (u < impetus)
        {
            g = (f64)u / (f64)impetus;
        }
        alioquin
        {
            g = exp(-(f64)(u - impetus) / 48000.0 / tempus_lapsus);
        }
        x[t] = (f32)((f64)x[t] * g * 0.5);
    }
    a = auris_metiri(x, 36000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_F32_PROXIMUS(a->impetus, 0.016f, 0.002f);
    CREDO_F32_PROXIMUS(a->lapsus_viginti, 0.1667f, 0.02f);
    CREDO_F32_PROXIMUS(a->lapsus_sexaginta, 0.5f, 0.03f);
    CREDO_F32_PROXIMUS(a->tempus_apicis, 0.070f, 0.006f);
    piscina_destruere(p);
}

interior vacuum
_initia_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             i32  k;
             b32  recta = VERUM;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_initia", 1048576);
    x = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 96000; t++)
    {
        x[t] = (t % 12000 == ZEPHYRUM) ? 0.8f : 0.0f;
    }
    a = auris_metiri(x, 96000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_AEQUALIS_I32(a->initiorum_numerus, VIII);
    per (k = ZEPHYRUM; k < a->initiorum_numerus && k < VIII; k++)
    {
        si (fabs((f64)a->initia[k] - 0.25 * (f64)k) > 0.015)
        {
            imprimere("  initium %u: %.4f s\n", k,
                (duplex)a->initia[k]);
            recta = FALSUM;
        }
    }
    CREDO_VERUM(recta);
    /* strepitus albus constans: initium unum summum (in principio) */
    {
        Sors s;

        sors_seminare(&s, XIII, ZEPHYRUM);
        per (t = ZEPHYRUM; t < 96000; t++)
        {
            x[t] = (f32)(sors_f64(&s) - 0.5) * 0.5f;
        }
        a = auris_metiri(x, 96000, I, 48000, NIHIL, p);
        CREDO_NECESSE(a != NIHIL);
        si (a->initiorum_numerus > I)
        {
            imprimere("  strepitus: %u initia\n", a->initiorum_numerus);
        }
        CREDO_VERUM(a->initiorum_numerus <= I);
    }
    piscina_destruere(p);
}

/* unda quadrata non limitata (ut sonus_unda: phasis 2^32 insignata,
 * acies in exemplo) in x ADDITA; phasis initialis in cyclo */
interior vacuum
_quadratam_addere (
         f32* x,
         i32  quadra,
         f64  amplitudo,
         f64  frequentia_soni,
         i32  phasis)
{
    i32 incrementum = (i32)(frequentia_soni / 48000.0 * 4294967296.0
                            + 0.5);
    i32 t;

    per (t = ZEPHYRUM; t < quadra; t++)
    {
        x[t]    += (f32)(phasis < 0x80000000U ? amplitudo : -amplitudo);
        phasis  += incrementum;   /* circumvolutio insignata */
    }
}

/* sinus CDXL Hz -6 dBFS, I s (CDXL cycli integri) */
interior f32*
_basis (
    Piscina* p)
{
    redde _sinus(0.5, 440.0, 48000, 48000, p);
}

interior vacuum
_vitia_probare (
    CredoContextus* c)
{
          Piscina* p;
              f32* x;
              f32* y;
    AurisAnalysis* a;
    AurisOptiones  circulus;
              f32  tempus  = 0.0f;
              f32  valor   = 0.0f;
              i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_vitia", 4194304);
    circulus.circulus = VERUM;
    circulus.ordines = ZEPHYRUM;
    /* purum: nulla, etiam in circulo */
    x = _basis(p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(a->vitiorum_numerus, ZEPHYRUM);
    CREDO_VERUM(a->sutura == AURIS_ABSENS
                && a->sutura_limes == AURIS_ABSENS);
    a = auris_metiri(x, 48000, I, 48000, &circulus, p);
    CREDO_AEQUALIS_I32(a->vitiorum_numerus, ZEPHYRUM);
    /* sutura mensa etiam sana (relatio lineam 'sutura' scribit) */
    CREDO_VERUM(a->sutura != AURIS_ABSENS && a->sutura >= 0.0f);
    CREDO_VERUM(a->sutura_limes >= 0.001f);
    CREDO_VERUM(a->sutura <= a->sutura_limes);
    /* crepitus */
    x         = _basis(p);
    x[24000]  += 0.5f;
    a         = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_CREPITUS, &tempus, NIHIL),
                       I);
    CREDO_F32_PROXIMUS(tempus, 0.5f, 0.001f);
    /* duae quadratae in antiphasi fere (cauda c4 sub e4, ut cantus
     * "c4 e4"): acies uno exemplo distantes exemplum a+b inter -(a-b)
     * et a-b dant - summa recta, non crepitus (nota 01M7N3H17R) */
    y = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        y[t] = 0.0f;
    }
    _quadratam_addere(y, 48000, 0.32, 261.63, ZEPHYRUM);
    _quadratam_addere(y, 48000, 0.35, 329.63, 0x80000000U);
    a = auris_metiri(y, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_CREPITUS, NIHIL, NIHIL),
                       ZEPHYRUM);
    /* crepitus super quadratam: saltus maior quam acies undae ipsius */
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        y[t] = 0.0f;
    }
    _quadratam_addere(y, 48000, 0.25, 220.0, ZEPHYRUM);
    y[24010]  += 0.8f;
    a         = auris_metiri(y, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_CREPITUS, &tempus, NIHIL),
                       I);
    CREDO_F32_PROXIMUS(tempus, 24010.0f / 48000.0f, 0.001f);
    /* tonsura: X exempla 1.2 */
    x = _basis(p);
    per (t = 30000; t < 30010; t++)
    {
        x[t] = 1.2f;
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_TONSURA, &tempus, NIHIL),
        I);
    CREDO_F32_PROXIMUS(tempus, 0.625f, 0.001f);
    CREDO_AEQUALIS_I32(a->tonsa, X);
    /* tonsura codicum: planities X exemplorum ad 1.0 ipsum */
    x = _basis(p);
    per (t = 30000; t < 30010; t++)
    {
        x[t] = 1.0f;
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_TONSURA, NIHIL, NIHIL),
        I);
    CREDO_AEQUALIS_I32(a->tonsa, ZEPHYRUM);
    /* continuum */
    x = _basis(p);
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t] += 0.05f;
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_CONTINUUM, NIHIL, &valor),
                       I);
    CREDO_F32_PROXIMUS(valor, 0.05f, 0.001f);
    /* silentium 0.3 s ante et post */
    x = _basis(p);
    y = (f32*)piscina_allocare(p, 76800 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 76800; t++)
    {
        y[t] = (t >= 14400 && t < 62400) ? x[t - 14400] : 0.0f;
    }
    a = auris_metiri(y, 76800, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_SILENTIUM_PRAEVIUM, NIHIL,
                              &valor), I);
    CREDO_F32_PROXIMUS(valor, 0.3f, 0.01f);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_SILENTIUM_CAUDAE, NIHIL,
                              &valor), I);
    CREDO_F32_PROXIMUS(valor, 0.3f, 0.01f);
    /* sutura: sinus in medio cycli abscisus (48030 exempla) */
    x = _sinus(0.5, 440.0, 48030, 48000, p);
    a = auris_metiri(x, 48030, I, 48000, &circulus, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_SUTURA, NIHIL, NIHIL), I);
    CREDO_VERUM(a->sutura > a->sutura_limes);
    a = auris_metiri(x, 48030, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_SUTURA, NIHIL, NIHIL),
                       ZEPHYRUM);
    piscina_destruere(p);
}

/* carmen breve pro auscultatio_metiri */
interior Carmen*
_carmen (
    Piscina* p)
{
           Carmina* liber;
    CarminisVitium  vitium;

    liber = (Carmina*)piscina_allocare(p, magnitudo(Carmina));
    si (   !carmina_legere(chorda_ex_literis(
            "<carmina><carmen titulus=\"m\"><pars titulus=\"a\" "
            "instrumentum=\"aether\"><frustum mensura=\"1\">"
            "<textus!>o4 "
            "c1</textus></frustum></pars></carmen></carmina>", p), p,
            liber, &vitium) || liber->numerus < I)
    {
        redde NIHIL;
    }
    redde &liber->carmina[ZEPHYRUM];
}

interior vacuum
_auscultatio_probare (
    CredoContextus* c)
{
                 Piscina* p;
                     f32* x;
           AurisAnalysis* a;
    AuscultatioSummarium  s;
                  Carmen* k;
                     i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_auscultatio", 4194304);
    k = _carmen(p);
    CREDO_NECESSE(k != NIHIL);
    x = (f32*)piscina_allocare(p, 192000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 96000; t++)
    {
        f32 v = (f32)(0.4 * sin(II * PI_DUPLEX * 330.0 * (f64)t
                                / 48000.0));

        x[t * II]      = v;
        x[t * II + I]  = v * 0.5f;
    }
    per (t = 50000; t < 50012; t++)
    {
        x[t * II] = 1.3f;
    }
    a = auris_metiri(x, 96000, II, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL
                  && auscultatio_metiri(k, x, 96000, p, &s));
    CREDO_F64_PROXIMUS((f64)a->apex_dbfs, 20.0 * log10((f64)s.apex),
                       1e-4);
    CREDO_AEQUALIS_I32(a->tonsa, s.tonsa);
    CREDO_F64_PROXIMUS((f64)a->rms_dbfs, 20.0 * log10((f64)s.rms),
                       1e-4);
    piscina_destruere(p);
}

interior vacuum
_stereo_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
             f32* m;
   AurisAnalysis* a;
             i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_stereo", 4194304);
    m = _sinus(0.5, 500.0, 48000, 48000, p);
    x = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t * II]      = m[t];
        x[t * II + I]  = m[t];
    }
    a = auris_metiri(x, 48000, II, 48000, NIHIL, p);
    CREDO_VERUM(a->stereo);
    CREDO_F32_PROXIMUS(a->correlatio, 1.0f, 1e-4f);
    CREDO_F32_PROXIMUS(a->latitudo, 0.0f, 1e-4f);
    CREDO_F32_PROXIMUS(a->iactura_mono_db, 0.0f, 0.01f);
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t * II + I] = -m[t];
    }
    a = auris_metiri(x, 48000, II, 48000, NIHIL, p);
    CREDO_F32_PROXIMUS(a->correlatio, -1.0f, 1e-4f);
    CREDO_F32_PROXIMUS(a->latitudo, 1.0f, 1e-4f);
    CREDO_F32_PROXIMUS(a->iactura_mono_db, AURIS_FUNDUS_DBFS, 0.0f);
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t * II + I] = m[t] * 0.5011872f;
    }
    a = auris_metiri(x, 48000, II, 48000, NIHIL, p);
    CREDO_F32_PROXIMUS(a->aequilibrium_db, 6.0f, 0.1f);
    a = auris_metiri(m, 48000, I, 48000, NIHIL, p);
    CREDO_VERUM(!a->stereo);
    piscina_destruere(p);
}

interior vacuum
_sonoritas_probare (
    CredoContextus* c)
{
               Piscina* p;
                   f32* x;
                   f32* m;
         AurisAnalysis* a;
    SonoritasSummarium  s;
                   i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_sonoritas", 4194304);
    m = _sinus(0.1, 1000.0, 144000, 48000, p);
    x = (f32*)piscina_allocare(p, 288000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 144000; t++)
    {
        x[t * II]      = m[t];
        x[t * II + I]  = m[t];
    }
    a = auris_metiri(x, 144000, II, 48000, NIHIL, p);
    CREDO_VERUM(sonoritas_metiri(x, 144000, II, 48000, ZEPHYRUM, NIHIL,
                                 NIHIL, &s, p));
    CREDO_F32_PROXIMUS(a->sonoritas.integrata, s.integrata, 1e-6f);
    CREDO_F32_PROXIMUS(a->sonoritas.ambitus, s.ambitus, 1e-6f);
    CREDO_F32_PROXIMUS(a->sonoritas.brevis_maxima, s.brevis_maxima,
                       1e-6f);
    CREDO_F32_PROXIMUS(a->tabulae[a->tabularum_numerus / II]
                       .sonoritas_momentanea, -20.0f, 0.2f);
    piscina_destruere(p);
}

/* frequentia centralis ordinis r (lex in auris.c) */
interior f64
_ordinis_frequentia (
    constans AurisAnalysis* a,
                       i32  r)
{
    redde (f64)a->frequentia_infima
          * pow((f64)a->frequentia_suprema / (f64)a->frequentia_infima,
                ((f64)r + 0.5) / (f64)a->ordines);
}

interior vacuum
_spectrogramma_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             i32  r;
             i32  optimus = ZEPHYRUM;
             f64  gradus;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_spectrogramma", 4194304);
    x = _sinus(0.5, 1000.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(a->ordines, AURIS_ORDINES_ORDINARII);
    CREDO_F32_PROXIMUS(a->frequentia_infima, 20.0f, 0.0f);
    CREDO_F32_PROXIMUS(a->frequentia_suprema, 20000.0f, 0.0f);
    t = a->tabularum_numerus / II;
    per (r = I; r < a->ordines; r++)
    {
        si (a->spectrogramma[t * a->ordines + r]
            > a->spectrogramma[t * a->ordines + optimus])
        {
            optimus = r;
        }
    }
    gradus = log((f64)a->frequentia_suprema / (f64)a->frequentia_infima)
             / (f64)a->ordines;
    CREDO_VERUM(fabs(log(_ordinis_frequentia(a, (i32)optimus) / 1000.0))
                <= 1.5 * gradus);
    piscina_destruere(p);
}

interior vacuum
_brevis_probare (
    CredoContextus* c)
{
                      Piscina* p;
    constans SonitusParametra* s = sonitus_praeparatum("baculum");
                          f32* x;
                          i32  n;
                AurisAnalysis* a;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_brevis", 1048576);
    CREDO_NECESSE(s != NIHIL);
    n = sonitus_longitudo(s, I);
    x = (f32*)piscina_allocare(p, (memoriae_index)n * magnitudo(f32));
    n = sonitus_reddere(s, I, x, n);
    CREDO_VERUM(n < MMXLVIII);
    a = auris_metiri(x, n, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_AEQUALIS_I32(a->tabularum_numerus, (n + DXI) / DXII);
    CREDO_VERUM(_finita(a));
    CREDO_VERUM(a->apex_dbfs > -60.0f);
    piscina_destruere(p);
}

interior vacuum
_silentium_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_silentium", 1048576);
    x = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t] = 0.0f;
    }
    a = auris_metiri(x, ZEPHYRUM, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_VERUM(a->silentium);
    CREDO_AEQUALIS_I32(a->tabularum_numerus, ZEPHYRUM);
    CREDO_F32_PROXIMUS(a->apex_dbfs, AURIS_FUNDUS_DBFS, 0.0f);
    CREDO_VERUM(_finita(a));
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_VERUM(a->silentium);
    CREDO_F32_PROXIMUS(a->rms_dbfs, AURIS_FUNDUS_DBFS, 0.0f);
    CREDO_VERUM(_finita(a));
    a = auris_metiri(x, I, I, 48000, NIHIL, p);
    CREDO_VERUM(a->silentium && _finita(a));
    CREDO_VERUM(auris_metiri(x, X, III, 48000, NIHIL, p) == NIHIL);
    CREDO_VERUM(auris_metiri(x, X, I, ZEPHYRUM, NIHIL, p) == NIHIL);
    piscina_destruere(p);
}

interior vacuum
_frequentiae_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_frequentiae", 1048576);
    x = _sinus(0.5, 1000.0, 22050, 22050, p);
    a = auris_metiri(x, 22050, I, 22050, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_F32_PROXIMUS(a->frequentia_suprema, 11025.0f, 0.0f);
    CREDO_VERUM(a->tabulae[II].bandae[VI] != AURIS_ABSENS);
    CREDO_F32_PROXIMUS(a->centrum_medium, 1000.0f, 30.0f);
    CREDO_VERUM(_finita(a));
    x = _sinus(0.5, 1000.0, 8000, 8000, p);
    a = auris_metiri(x, 8000, I, 8000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_F32_PROXIMUS(a->frequentia_suprema, 4000.0f, 0.0f);
    CREDO_F32_PROXIMUS(a->tabulae[II].bandae[V], AURIS_ABSENS, 0.0f);
    CREDO_F32_PROXIMUS(a->tabulae[II].bandae[VI], AURIS_ABSENS, 0.0f);
    CREDO_VERUM(a->tabulae[II].bandae[IV] != AURIS_ABSENS);
    CREDO_F32_PROXIMUS(a->centrum_medium, 1000.0f, 30.0f);
    piscina_destruere(p);
}

interior vacuum
_non_finita_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             f32  nihil = 0.0f;
             i32  k;

    (vacuum)c;
    p       = piscina_generare_dynamicum("auris_non_finita", 1048576);
    x       = _basis(p);
    x[100]  = nihil / nihil;
    x[200]  = 1.0f / nihil;
    a       = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_AEQUALIS_I32(_vitia(a, AURIS_VITIUM_NON_FINITA, NIHIL, NIHIL),
                       I);
    per (k = ZEPHYRUM; k < a->vitiorum_numerus; k++)
    {
        si (a->vitia[k].genus == AURIS_VITIUM_NON_FINITA)
        {
            CREDO_AEQUALIS_I32(a->vitia[k].numerus, II);
        }
    }
    CREDO_VERUM(_finita(a));
    CREDO_F32_PROXIMUS(a->apex_dbfs, -6.0206f, 0.01f);
    piscina_destruere(p);
}

/* memoria: III minuta stereo; duplicata longitudo per tabulas solum */
interior memoriae_index
_usus_metiendi (
    i32 quadra)
{
          Piscina* p = piscina_generare_dynamicum("auris_memoria",
                                                   16777216);
               f32* x;
              Sors  s;
               i32  t;
    memoriae_index  ante;
    memoriae_index  post;

    sors_seminare(&s, VII, ZEPHYRUM);
    x = (f32*)piscina_allocare(p, (memoriae_index)quadra * II
                                  * magnitudo(f32));
    per (t = ZEPHYRUM; t < quadra * II; t++)
    {
        x[t] = (f32)(sors_f64(&s) - 0.5) * 0.5f;
    }
    ante = piscina_summa_usus(p);
    (vacuum)auris_metiri(x, quadra, II, 48000, NIHIL, p);
    post = piscina_summa_usus(p);
    piscina_destruere(p);
    redde post - ante;
}

interior vacuum
_memoria_probare (
    CredoContextus* c)
{
    memoriae_index tres;
    memoriae_index sesqui;
               i32 tabulae_differentia;
    memoriae_index per_tabulam;

    (vacuum)c;
    tres    = _usus_metiendi(8640000);
    sesqui  = _usus_metiendi(4320000);
    imprimere("  memoria auris: III min %lu MB, I.5 min %lu MB\n",
              (longus insignatus)(tres >> XX),
              (longus insignatus)(sesqui >> XX));
    CREDO_VERUM(tres <= (memoriae_index)40 * 1048576);
    tabulae_differentia = (8640000 - 4320000 + DXI) / DXII;
    per_tabulam = magnitudo(AurisTabula)
                  + (AURIS_ORDINES_ORDINARII + IV) * magnitudo(f32)
                  + CCLVI;
    CREDO_VERUM(tres - sesqui
                <= (memoriae_index)tabulae_differentia * per_tabulam
                   + 1048576);
}


    /* ==================================================
     * T7: ALTITUDO, PARTIALIA, CHROMA, NOTA
     * ================================================== */

interior vacuum
_altitudo_probare (
    CredoContextus* c)
{
    hic_manens constans f64 frequentiae[V] = {
        55.0, 220.0, 440.0, 1000.0, 1800.0
    };
                      Piscina* p;
                          f32* x;
                AurisAnalysis* a;
                          i32  k;
                          i32  t;
                          f64  phasis      = 0.0;
                          b32  descendens  = VERUM;
                          b32  prope       = VERUM;
                          f32  prior       = 1e9f;
                         Sors  s;
    constans SonitusParametra* tonus = sonitus_praeparatum("tonus");

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_altitudo", 4194304);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f64 centesimae;

        x = _sinus(0.5, frequentiae[k], 48000, 48000, p);
        a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
        CREDO_NECESSE(a != NIHIL);
        centesimae = 1200.0 * log((f64)a->altitudo_media
            / frequentiae[k])
                / log(2.0);
        si (fabs(centesimae) > 5.0 || a->vocalium_pars < 0.9f)
        {
            imprimere("  %g Hz: %.2f Hz (%.1f cents), vocalia %.2f\n",
                      frequentiae[k], (duplex)a->altitudo_media,
                      centesimae,
                      (duplex)a->vocalium_pars);
        }
        CREDO_F64_PROXIMUS(centesimae, 0.0, 5.0);
        CREDO_VERUM(a->vocalium_pars >= 0.9f);
    }
    /* strepitus albus: non vocalis */
    sors_seminare(&s, V, ZEPHYRUM);
    x = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        x[t] = (f32)(sors_f64(&s) - 0.5);
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_VERUM(a->vocalium_pars < 0.1f);
    /* glissando 880 -> 440 Hz in I s: descendens, +-20 centesimae */
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        f64 f = 880.0 - 440.0 * (f64)t / 48000.0;

        x[t]    = (f32)(0.5 * sin(phasis));
        phasis  += II * PI_DUPLEX * f / 48000.0;
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    per (t = ZEPHYRUM; t < a->tabularum_numerus; t++)
    {
        constans AurisTabula* b      = &a->tabulae[t];
                         f64  verus  = 880.0 - 440.0 * (f64)b->tempus;

        si (b->tempus < 0.05f || b->tempus > 0.95f)
        {
            perge;
        }
        si (   !b->vocalis
            || fabs(1200.0 * log((f64)b->altitudo / verus) / log(2.0))
               > 20.0)
        {
            prope = FALSUM;
        }
        si (b->altitudo > prior * 1.0006f)
        {
            descendens = FALSUM;
        }
        prior = b->altitudo;
    }
    CREDO_VERUM(prope);
    CREDO_VERUM(descendens);
    /* praeparatum tonus: A4 +- X centesimae */
    CREDO_NECESSE(tonus != NIHIL);
    {
        i32 n = sonitus_longitudo(tonus, I);
        f64 centesimae;

        x = (f32*)piscina_allocare(p,
            (memoriae_index)n * magnitudo(f32));
        n = sonitus_reddere(tonus, I, x, n);
        a = auris_metiri(x, n, I, 48000, NIHIL, p);
        centesimae = 1200.0 * log((f64)a->altitudo_media / 440.0)
            / log(2.0);
        imprimere("  tonus: %.2f Hz (%.1f cents)\n",
                  (duplex)a->altitudo_media, centesimae);
        CREDO_F64_PROXIMUS(centesimae, 0.0, 10.0);
    }
    piscina_destruere(p);
}

interior vacuum
_partialia_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             i32  n;
             i32  k;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_partialia", 4194304);
    /* dens serrae CCXX Hz, XVI harmonicae 1/n */
    x = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        f64 v = 0.0;

        per (n = I; n <= XVI; n++)
        {
            v += sin(II * PI_DUPLEX * 220.0 * (f64)n * (f64)t / 48000.0)
                 / (f64)n;
        }
        x[t] = (f32)(0.3 * v);
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_VERUM(a->partialium_numerus >= IV);
    per (k = ZEPHYRUM; k < IV && k < a->partialium_numerus; k++)
    {
        CREDO_F32_PROXIMUS(a->partialia[k].ratio, (f32)(k + I), 0.01f);
    }
    si (a->partialium_numerus >= IV)
    {
        CREDO_F32_PROXIMUS(a->partialia[I].dbfs - a->partialia[ZEPHYRUM]
                           .dbfs, -6.02f, 1.0f);
        CREDO_F32_PROXIMUS(a->partialia[III].dbfs
            - a->partialia[I].dbfs,
                           -6.02f, 1.0f);
    }
    /* campana: 1, 2.76, 5.40 x CCC Hz */
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        f64 u = II * PI_DUPLEX * 300.0 * (f64)t / 48000.0;

        x[t] = (f32)(0.2 * (sin(u) + sin(2.76 * u) + sin(5.40 * u)));
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL && a->partialium_numerus >= III);
    CREDO_F32_PROXIMUS(a->partialia[ZEPHYRUM].ratio, 1.0f, 0.01f);
    CREDO_F32_PROXIMUS(a->partialia[I].ratio, 2.76f, 0.01f);
    CREDO_F32_PROXIMUS(a->partialia[II].ratio, 5.40f, 0.01f);
    CREDO_F32_PROXIMUS(a->partialia[ZEPHYRUM].frequentia, 300.0f, 1.0f);
    piscina_destruere(p);
}

interior vacuum
_chroma_probare (
    CredoContextus* c)
{
         Piscina* p;
             f32* x;
   AurisAnalysis* a;
             i32  t;
             i32  k;
             b32  alia_parva = VERUM;

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_chroma", 4194304);
    x = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        f64 u = II * PI_DUPLEX * (f64)t / 48000.0;

        x[t] = (f32)(0.2 * (sin(261.6256 * u) + sin(329.6276 * u)
                            + sin(391.9954 * u)));
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    CREDO_VERUM(a->chroma[ZEPHYRUM] > 0.5f && a->chroma[IV] > 0.5f
                && a->chroma[VII] > 0.5f);
    per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
    {
        si (   k            != ZEPHYRUM && k != IV && k != VII
            && a->chroma[k] >= 0.2f)
        {
            imprimere("  chroma[%u] = %.3f\n", k, (duplex)a->chroma[k]);
            alia_parva = FALSUM;
        }
    }
    CREDO_VERUM(alia_parva);
    x = _sinus(0.5, 440.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_F32_PROXIMUS(a->chroma[IX], 1.0f, 1e-6f);
    piscina_destruere(p);
}

interior vacuum
_nota_probare (
    CredoContextus* c)
{
    Piscina* p = c->piscina;

    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(440.0f, p), "A4 +0");
    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(261.6256f, p), "C4 +0");
    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(450.0f, p), "A4 +39");
    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(430.0f, p), "A4 -40");
    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(55.0f, p), "A1 +0");
    CREDO_CHORDA_AEQUALIS_LITERIS(auris_nota(0.0f, p), "-");
}


/* praeparata XVII ad semen I (spec V.2, D9): linea per praeparatum,
 * IV cifrae significantes; AURIS_SCRIBERE=1 tabulam rescribit (mutatio
 * praeparati deliberata: causa in commissione) */
#define VIA_PRAEPARATORUM "probationes/fixa/auris/praeparata.tsv"

interior vacuum
_praeparata_probare (
    CredoContextus* c)
{
    ChordaAedificator* t;
               chorda  nostra;
               chorda  fixa;
                  i32  k;
                  s32  i;
                  s32  linea = I;

    t = chorda_aedificator_creare(c->piscina, M * IV);
    CREDO_NECESSE(t != NIHIL);
    CREDO_AEQUALIS_I32(sonitus_praeparatorum_numerus(), XVII);
    chorda_aedificator_appendere_literis(t, "# titulus\tduratio\tapex\t"
        "centrum\tplanities\timpetus\tbanda\taltitudo (semen I; "
        "AURIS_SCRIBERE=1 rescribit)\n");
    per (k = ZEPHYRUM; k < sonitus_praeparatorum_numerus(); k++)
    {
               constans character* titulus;
        constans SonitusParametra* s;
                          Piscina* q;
                              f32* x;
                              i32  n;
                    AurisAnalysis* a;
                        character  ordo[CCLVI];

        titulus  = sonitus_praeparati_titulus(k);
        s        = sonitus_praeparatum(titulus);
        q = piscina_generare_dynamicum("auris_praeparatum",
            4194304);
        CREDO_NECESSE(q != NIHIL && s != NIHIL);
        n = sonitus_longitudo(s, I);
        x = (f32*)piscina_allocare(q,
            (memoriae_index)n * magnitudo(f32));
        n = sonitus_reddere(s, I, x, n);
        a = auris_metiri(x, n, I, 48000, NIHIL, q);
        CREDO_NECESSE(a != NIHIL);
        sprintf(ordo, "%s\t%.4g\t%.4g\t%.4g\t%.4g\t%.4g\t%s\t%.4g\n",
                titulus, (f64)a->duratio, (f64)a->apex_dbfs,
                (f64)a->centrum_medium, (f64)a->planities_media,
                (f64)a->impetus,
                auris_bandae_titulus(a->banda_dominans),
                (f64)a->altitudo_media);
        chorda_aedificator_appendere_literis(t, ordo);
        piscina_destruere(q);
    }
    nostra = chorda_aedificator_spectare(t);
    si (lectiones_ambitus("AURIS_SCRIBERE") != NIHIL)
    {
        CREDO_VERUM(filum_scribere(VIA_PRAEPARATORUM, nostra));
        imprimere("  scriptum: %s\n", VIA_PRAEPARATORUM);
        redde;
    }
    fixa = filum_legere_totum(VIA_PRAEPARATORUM, c->piscina);
    /* linea prima discors monstratur */
    per (i = ZEPHYRUM; i < (s32)nostra.mensura && i < (s32)fixa.mensura
                       && nostra.datum[i] == fixa.datum[i]; i++)
    {
        linea += nostra.datum[i] == '\n' ? I : ZEPHYRUM;
    }
    si (!chorda_aequalis(nostra, fixa))
    {
        imprimere("  praeparata: discordia in linea %d "
                  "(AURIS_SCRIBERE=1 si deliberata)\n", (int)linea);
    }
    CREDO_VERUM(chorda_aequalis(nostra, fixa));
}

/* recensio finalis (I1-I5): mensurae quae in sonis veris errabant */
interior vacuum
_recensio_probare (
    CredoContextus* c)
{
                      Piscina* p;
                          f32* x;
                          f32* y;
                AurisAnalysis* a;
                AurisAnalysis* b;
                          i32  t;
                          i32  k;
                         Sors  s;
    constans SonitusParametra* tonus = sonitus_praeparatum("tonus");

    (vacuum)c;
    p = piscina_generare_dynamicum("auris_recensio", 8388608);

    /* I1: tonus constans initium unum habet (ad 0), non undulationem */
    x = _sinus(0.5, 440.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    si (a->initiorum_numerus != I)
    {
        imprimere("  sinus CDXL: %u initia\n", a->initiorum_numerus);
    }
    CREDO_AEQUALIS_I32(a->initiorum_numerus, I);
    CREDO_VERUM(a->initiorum_numerus >= I
        && a->initia[ZEPHYRUM] < 0.01f);
    CREDO_NECESSE(tonus != NIHIL);
    {
        i32 n = sonitus_longitudo(tonus, I);

        y = (f32*)piscina_allocare(p,
            (memoriae_index)n * magnitudo(f32));
        n = sonitus_reddere(tonus, I, y, n);
        a = auris_metiri(y, n, I, 48000, NIHIL, p);
        CREDO_AEQUALIS_I32(a->initiorum_numerus, I);
    }

    /* I2: tonus supra ambitum altitudinis non vocalis (non subharmonica
     * cum fiducia) */
    x = _sinus(0.5, 3000.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    si (a->vocalium_pars >= 0.1f)
    {
        imprimere("  MMM Hz: %.1f Hz, vocalia %.2f\n",
                  (duplex)a->altitudo_media, (duplex)a->vocalium_pars);
    }
    CREDO_VERUM(a->vocalium_pars < 0.1f);
    x = _sinus(0.5, 1500.0, 8000, 8000, p);
    a = auris_metiri(x, 8000, I, 8000, NIHIL, p);
    CREDO_VERUM(a->vocalium_pars < 0.1f);

    /* I3: sonus brevior fenestra partialium: apex unus verus, gradus
     * verus (non lobi laterales) */
    x = _sinus(0.5, 900.0, 1584, 48000, p);
    a = auris_metiri(x, 1584, I, 48000, NIHIL, p);
    si (a->partialium_numerus != I)
    {
        per (k = ZEPHYRUM; k < a->partialium_numerus; k++)
        {
            imprimere("  partiale %.1f Hz %.1f dBFS\n",
                      (duplex)a->partialia[k].frequentia,
                      (duplex)a->partialia[k].dbfs);
        }
    }
    CREDO_AEQUALIS_I32(a->partialium_numerus, I);
    CREDO_F32_PROXIMUS(a->partialia[ZEPHYRUM].frequentia, 900.0f, 2.0f);
    CREDO_F32_PROXIMUS(a->partialia[ZEPHYRUM].dbfs, -6.02f, 0.5f);
    y = (f32*)piscina_allocare(p, 1584 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 1584; t++)
    {
        f64 u = II * PI_DUPLEX * 900.0 * (f64)t / 48000.0;

        y[t] = (f32)(0.25 * sin(u) + 0.25 * sin(2.0 * u));
    }
    a = auris_metiri(y, 1584, I, 48000, NIHIL, p);
    CREDO_AEQUALIS_I32(a->partialium_numerus, II);
    CREDO_F32_PROXIMUS(a->partialia[I].ratio, 2.0f, 0.01f);

    /* I4: strepitus angustus (IV polos ad MM Hz) non tonus legitur */
    sors_seminare(&s, XVII, ZEPHYRUM);
    x = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    {
        f64 g      = 1.0 - exp(-II * PI_DUPLEX * 2000.0 / 48000.0);
        f64 z[IV]  = { 0.0, 0.0, 0.0, 0.0 };

        per (t = ZEPHYRUM; t < 48000; t++)
        {
            f64 v = sors_f64(&s) - 0.5;

            per (k = ZEPHYRUM; k < IV; k++)
            {
                z[k]  += g * (v - z[k]);
                v     = z[k];
            }
            x[t] = (f32)(4.0 * v);
        }
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    si (a->planities_media < 0.2f)
    {
        imprimere("  strepitus angustus: planities %.3f\n",
                  (duplex)a->planities_media);
    }
    CREDO_VERUM(a->planities_media >= 0.2f);
    b = auris_metiri(_sinus(0.5, 440.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    CREDO_VERUM(b->planities_media < 0.05f);

    /* I5: continuum (DC) centrum et bandas non movet */
    x = _sinus(0.5, 2400.0, 48000, 48000, p);
    y = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        y[t] = x[t] - 0.125f;
    }
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    b = auris_metiri(y, 48000, I, 48000, NIHIL, p);
    imprimere("  DC: centrum %.0f / %.0f Hz, infimum %.1f / %.1f dB\n",
              (duplex)a->centrum_medium, (duplex)b->centrum_medium,
              (duplex)a->tabulae[L].bandae[ZEPHYRUM],
              (duplex)b->tabulae[L].bandae[ZEPHYRUM]);
    CREDO_F32_PROXIMUS(b->centrum_medium, a->centrum_medium,
                       0.01f * a->centrum_medium);
    CREDO_AEQUALIS_I32(b->banda_dominans, a->banda_dominans);
    CREDO_F32_PROXIMUS(b->tabulae[L].bandae[ZEPHYRUM],
                       a->tabulae[L].bandae[ZEPHYRUM], 3.0f);
    CREDO_F32_PROXIMUS(b->continuum, -0.125f, 0.001f);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "gradus et forma (sinus)", _gradus_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "strepitus albus et roseus", _strepitus_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "involucrum", _involucrum_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "initia", _initia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _vitia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "auscultatio (D12)", _auscultatio_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "stereo", _stereo_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sonoritas", _sonoritas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "spectrogramma", _spectrogramma_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "brevis (RF I)", _brevis_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "silentium (RF II)", _silentium_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "frequentiae (RF III)", _frequentiae_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "non finita (RF IV)", _non_finita_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "memoria", _memoria_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "altitudo (YIN)", _altitudo_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partialia", _partialia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "chroma", _chroma_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nota", _nota_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "praeparata (D9)", _praeparata_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "recensio finalis (I1-I5)", _recensio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("auris", SECTIONES, NIHIL, NIHIL);
}
