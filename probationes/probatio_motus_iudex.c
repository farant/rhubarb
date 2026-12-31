/* probatio_motus_iudex.c - iudex motus: quodque vitium consulto
 * factum invenit, figuram sanam tacet */

#include "credo.h"
#include "heros.h"
#include "heros_motus.h"
#include "heros_vulpes.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include "sceletus.h"
#include <string.h>

#define QUADRA   XXX
#define VITIA    LXIV

hic_manens  Piscina* piscina_suitae;
hic_manens  Sceletus sceletus;
hic_manens MotusActa acta;
hic_manens MotusVitium vitia[VITIA];

/* vulpes stans, omnia quadra eadem */
interior vacuum
_parare (
    i32 natura)
{
    i32 k;

    si (sceletus.statua == NIHIL)
    {
        Statua* s = heros_vulpes(piscina_suitae);
        chorda* t = (chorda*)piscina_allocare(piscina_suitae,
            (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));

        per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
        {
            t[k] = chorda_ex_literis(heros_articuli_titulus(k),
                piscina_suitae);
        }
        CREDO_VERUM(sceletus_legere(&sceletus, s, t, piscina_suitae));
    }
    CREDO_VERUM(motus_acta_parare(&acta, &sceletus, "proba", natura,
        1.0f / MOTUS_FREQUENTIA, QUADRA, piscina_suitae));
    per (k = ZEPHYRUM; k < QUADRA; k++)
    {
        CREDO_VERUM(motus_acta_addere(&acta, sceletus.quies));
    }
}

/* os cum omnibus liberis in quadro @k movet, spatio figurae */
interior vacuum
_movere (
                   i32 k,
                   i32 os,
    StereometriaMatrix m)
{
       constans Statua* s = sceletus.statua;
    StereometriaMatrix* q = acta.matrices + (memoriae_index)k
        * s->nodorum;
                   i32 n;

    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        s32 p = (s32)n;

        dum (p >= ZEPHYRUM && p != sceletus.nodi[os])
        {
            p = s->nodi[p].parens;
        }
        si (p >= ZEPHYRUM)
        {
            q[n] = stereometria_multiplicare(m, q[n]);
        }
    }
}

interior StereometriaVector
_locus (
    i32 os)
{
    constans f32* e = sceletus.quies[sceletus.nodi[os]].e;

    redde stereometria_vector(e[XII], e[XIII], e[XIV]);
}

/* rotatio circa articulum ipsius ossis */
interior StereometriaMatrix
_circa (
                   i32 os,
    StereometriaMatrix r)
{
    StereometriaVector p = _locus(os);

    redde stereometria_multiplicare(stereometria_translatio(p),
        stereometria_multiplicare(r, stereometria_translatio(
            stereometria_scalare(p, -1.0f))));
}

interior StereometriaMatrix
_via (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_translatio(stereometria_vector(x, y, z));
}

interior vacuum
_ubique (
                   i32 os,
    StereometriaMatrix m)
{
    i32 k;

    per (k = ZEPHYRUM; k < QUADRA; k++)
    {
        _movere(k, os, m);
    }
}

/* primum vitium generis @genus et partis @quid; -1: nullum */
interior s32
_vitium (
    i32 genus,
    i32 quid)
{
    i32 n;
    i32 k;

    CREDO_VERUM(motus_acta_finire(&acta, piscina_suitae));
    n = motus_iudicare(&acta, vitia, VITIA);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (vitia[k].genus == genus && vitia[k].quid == quid)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

interior vacuum
_sectio_sana (
    CredoContextus* ctx)
{
    i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("stans tacet");
    _parare(MOTUS_CIRCULUS | MOTUS_SOLUM);
    CREDO_VERUM(motus_acta_finire(&acta, piscina_suitae));
    CREDO_AEQUALIS_I32(motus_iudicare(&acta, vitia, VITIA), ZEPHYRUM);
    CREDO_VERUM(acta.tactus[I].tangit[ZEPHYRUM]);
    CREDO_VERUM(acta.tactus[I].tangit[I]);
    CREDO_GRADUS("solum currens lapsus non est");
    _parare(MOTUS_SOLUM | MOTUS_ITER);
    per (k = ZEPHYRUM; k < QUADRA; k++)
    {
        _movere(k, SCELETUS_CRUS, _via(0.0f, 0.0f, -0.01f * (f32)k));
        _movere(k, SCELETUS_CRUS_DEXTRUM, _via(0.0f, 0.0f, -0.01f
            * (f32)k));
    }
    CREDO_AEQUALIS_S32(_vitium(MOTUS_VITIUM_LAPSUS, SCELETUS_PES), -I);
    CREDO_F32_PROXIMUS(acta.solum.z, -0.6f, 0.01f);
}

interior vacuum
_sectio_articuli (
    CredoContextus* ctx)
{
    s32 v;

    (vacuum)ctx;
    CREDO_GRADUS("genu sinistrum retro");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_TIBIA, _circa(SCELETUS_TIBIA,
        stereometria_rotatio_x(-0.9f)));
    v = _vitium(MOTUS_VITIUM_FINIS, SCELETUS_GENU_POLUS);
    CREDO_VERUM(v >= ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].latus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].ab, ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].ad, QUADRA - I);
    CREDO_GRADUS("genu ante flexum licet");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_TIBIA, _circa(SCELETUS_TIBIA,
        stereometria_rotatio_x(0.9f)));
    CREDO_AEQUALIS_S32(_vitium(MOTUS_VITIUM_FINIS, SCELETUS_GENU_POLUS),
        -I);
    CREDO_GRADUS("pes dexter aversus");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_PES_DEXTER, _circa(SCELETUS_PES_DEXTER,
        stereometria_rotatio_y(3.0f)));
    v = _vitium(MOTUS_VITIUM_FINIS, SCELETUS_PES_GYRUS);
    CREDO_VERUM(v >= ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].latus, I);
    CREDO_GRADUS("caput nimis versum");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_CAPUT, _circa(SCELETUS_CAPUT,
        stereometria_rotatio_y(2.6f)));
    CREDO_VERUM(_vitium(MOTUS_VITIUM_FINIS, SCELETUS_CAPUT_GYRUS)
        >= ZEPHYRUM);
    CREDO_GRADUS("manus avulsa");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_MANUS, _via(0.0f, -0.2f, 0.0f));
    CREDO_VERUM(_vitium(MOTUS_VITIUM_OS, SCELETUS_ANTEBRACCHIUM)
        >= ZEPHYRUM);
}

interior vacuum
_sectio_pedes (
    CredoContextus* ctx)
{
    s32 v;
    i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("pes stans labitur");
    _parare(MOTUS_SOLUM);
    per (k = ZEPHYRUM; k < QUADRA; k++)
    {
        _movere(k, SCELETUS_CRUS, _via(0.0f, 0.0f, 0.01f * (f32)k));
    }
    CREDO_VERUM(_vitium(MOTUS_VITIUM_LAPSUS, SCELETUS_PES)
        >= ZEPHYRUM);
    CREDO_AEQUALIS_S32(_vitium(MOTUS_VITIUM_LAPSUS,
        SCELETUS_PES_DEXTER), -I);
    CREDO_GRADUS("pes celeriter se tollens non labitur");
    _parare(MOTUS_SOLUM);
    per (k = X; k < QUADRA; k++)
    {
        _movere(k, SCELETUS_CRUS, _via(0.0f, 0.01f * (f32)(k - IX),
            0.05f * (f32)(k - IX)));
    }
    CREDO_AEQUALIS_S32(_vitium(MOTUS_VITIUM_LAPSUS, SCELETUS_PES), -I);
    CREDO_GRADUS("pes mergitur, quadris X ad XIX");
    _parare(MOTUS_SOLUM);
    per (k = X; k < XX; k++)
    {
        _movere(k, SCELETUS_CRUS_DEXTRUM, _via(0.0f, -0.1f, 0.0f));
    }
    v = _vitium(MOTUS_VITIUM_INFRA, SCELETUS_PES_DEXTER);
    CREDO_VERUM(v >= ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].ab, X);
    CREDO_AEQUALIS_I32(vitia[v].ad, XIX);
    CREDO_GRADUS("sine terra pedes non iudicantur");
    _parare(ZEPHYRUM);
    _ubique(SCELETUS_CRUS, _via(0.0f, -0.1f, 0.0f));
    CREDO_AEQUALIS_S32(_vitium(MOTUS_VITIUM_INFRA, SCELETUS_PES), -I);
}

interior vacuum
_sectio_cetera (
    CredoContextus* ctx)
{
    StereometriaVector m;
                   s32 v;
                   i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("manus in corpore");
    _parare(ZEPHYRUM);
    m = stereometria_subtrahere(stereometria_miscere(_locus(
        SCELETUS_CORPUS), _locus(SCELETUS_CAPUT), 0.5f), _locus(
            SCELETUS_MANUS));
    _ubique(SCELETUS_MANUS, stereometria_translatio(m));
    v = _vitium(MOTUS_VITIUM_PERFORAT, SCELETUS_MANUS);
    CREDO_VERUM(v >= ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].in_quo, (i32)SCELETUS_CORPUS);
    CREDO_GRADUS("saltus quadri unius");
    _parare(ZEPHYRUM);
    per (k = XV; k < QUADRA; k++)
    {
        _movere(k, SCELETUS_CAPUT, _via(0.6f, 0.0f, 0.0f));
    }
    v = _vitium(MOTUS_VITIUM_SALTUS, SCELETUS_CAPUT);
    CREDO_VERUM(v >= ZEPHYRUM);
    CREDO_AEQUALIS_I32(vitia[v].pessimum, XIV);
    CREDO_GRADUS("circulus apertus");
    _parare(MOTUS_CIRCULUS);
    _movere(QUADRA - I, SCELETUS_CAPUT, _via(0.0f, 0.2f, 0.0f));
    CREDO_VERUM(_vitium(MOTUS_VITIUM_HIATUS, SCELETUS_CAPUT)
        >= ZEPHYRUM);
    CREDO_GRADUS("tabula plena non rumpitur");
    CREDO_AEQUALIS_I32(motus_iudicare(&acta, vitia, ZEPHYRUM),
        ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sana", _sectio_sana, NIHIL, NIHIL, NIHIL, NIHIL },
    { "articuli", _sectio_articuli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pedes", _sectio_pedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cetera", _sectio_cetera, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_iudex",
        I << XXII);
    exitus          = credo_suitam_currere("motus_iudex", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
