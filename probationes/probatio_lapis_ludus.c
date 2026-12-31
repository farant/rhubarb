/* probatio_lapis_ludus.c - ludus lapidis totus: manus ficta litteras
 * discit; ictus brevis; baculus; error evanescit; otium */
#include "latina.h"
#include "credo.h"
#include "ductus.h"
#include "lapis_ludus.h"
#include "piscina.h"
#include <string.h>

#define PASSUS  (1.0f / 60.0f)

hic_manens     Piscina* piscina;
hic_manens LapisFacies* facies;
hic_manens  LapisLudus  l;
hic_manens         i32  numeri[XVI];

interior vacuum
_parare (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    piscina  = piscina_generare_dynamicum("probatio_ludus", 1u << 20);
    facies   = lapis_faciem_creare(piscina, V);
}

interior vacuum
_purgare (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    piscina_destruere(piscina);
}

interior vacuum
_haurire (vacuum)
{
    i32 k;

    per (k = ZEPHYRUM; k < l.eventuum; k++)
    {
        numeri[l.eventus[k].genus]++;
    }
    l.eventuum = ZEPHYRUM;
}

interior vacuum
_gradi (
    f32 secundae)
{
    f32 t;

    per (t = 0.0f; t < secundae; t += PASSUS)
    {
        lapis_ludum_gradi(&l, PASSUS);
        _haurire();
    }
}

/* usque ad ductum: muscus tersus, monstratio finita */
interior vacuum
_ad_ductum (
    i32 runa)
{
    i32 k;

    (vacuum)lapis_ludum_incipere(&l, facies, runa);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        lapis_ludi_indicator(&l, k % II == ZEPHYRUM ? 0.0f : 109.0f,
            (f32)k * 10.0f, FALSUM, FALSUM);
        lapis_ludi_indicator(&l, k % II == ZEPHYRUM ? 109.0f : 0.0f,
            (f32)k * 10.0f, FALSUM, FALSUM);
    }
    per (k = ZEPHYRUM; k < 3000u && l.gradus != LAPIS_DUCITUR; k++)
    {
        lapis_ludum_gradi(&l, PASSUS);
        _haurire();
    }
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
}

interior vacuum
_manus (
    CredoContextus* ctx)
{
    hic_manens constans i32 RUNAE[] = { 0x304Bu, 0x306Eu, 0x3066u,
        0x3042u, 0x306Cu, 0x30ABu };
    i32 j;
    i32 k;

    (vacuum)ctx;
    per (j = ZEPHYRUM; j < VI; j++)
    {
        LapisManus m;

        memset(&m, ZEPHYRUM, magnitudo(m));
        memset(numeri, ZEPHYRUM, magnitudo(numeri));
        CREDO_VERUM(lapis_ludum_incipere(&l, facies, RUNAE[j]));
        per (k = ZEPHYRUM; k < 3600u && l.gradus != LAPIS_DISCITUR; k++)
        {
            lapis_manum_gradi(&m, &l, PASSUS);
            lapis_ludum_gradi(&l, PASSUS);
            _haurire();
        }
        CREDO_AEQUALIS_S32((s32)l.gradus, (s32)LAPIS_DISCITUR);
        CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_NUDUS], I);
        CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_TRACTUS],
            l.littera->numerus);
        CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_MONSTRAT],
            l.littera->numerus);
        CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_LITTERA], I);
        CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_ERRAVIT], ZEPHYRUM);
        CREDO_VERUM(numeri[LAPIS_EVENTUS_CADIT] > ZEPHYRUM);
    }
    CREDO_FALSUM(lapis_ludum_incipere(&l, facies, 'x'));
}

/* の: pressum, solutum statim, deinde motum sine pressione */
interior vacuum
_ictus_brevis (
    CredoContextus* ctx)
{
    f32 x;
    f32 y;
    f32 via;

    (vacuum)ctx;
    _ad_ductum(0x306Eu);
    scalprum_viae_punctum(l.littera, ZEPHYRUM, 0.0f, &x, &y);
    lapis_ludi_indicator(&l, x, y, VERUM, FALSUM);
    _gradi(0.1f);
    lapis_ludi_indicator(&l, x, y, FALSUM, VERUM);
    CREDO_VERUM(l.scalprum.incidit && l.suspensa);
    _gradi(1.0f);
    per (via = 0.0f; via < 400.0f && l.gradus == LAPIS_DUCITUR;
        via += 1.5f)
    {
        scalprum_viae_punctum(l.littera, ZEPHYRUM, via, &x, &y);
        lapis_ludi_indicator(&l, x, y, FALSUM, FALSUM);
        _gradi(PASSUS * 0.5f);
    }
    CREDO_AEQUALIS_S32((s32)l.gradus, (s32)LAPIS_DISCITUR);
    CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_ERRAVIT], ZEPHYRUM);

    /* ictus intra quadrum unum idem est */
    _ad_ductum(0x306Eu);
    scalprum_viae_punctum(l.littera, ZEPHYRUM, 0.0f, &x, &y);
    lapis_ludi_indicator(&l, x, y, VERUM, FALSUM);
    lapis_ludi_indicator(&l, x, y, FALSUM, VERUM);
    CREDO_VERUM(l.scalprum.incidit && l.suspensa);
}

interior vacuum
_error (
    CredoContextus* ctx)
{
    f32 x;
    f32 y;

    (vacuum)ctx;
    _ad_ductum(0x3057u);
    /* procul: nihil incipit, initium admonet */
    lapis_ludi_indicator(&l, 100.0f, 100.0f, VERUM, FALSUM);
    _gradi(PASSUS * 0.5f);
    CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_LONGE], I);
    CREDO_VERUM(l.admonitio > 0.5f && !l.scalprum.incidit);
    lapis_ludi_indicator(&l, 100.0f, 100.0f, FALSUM, VERUM);
    /* via relicta: sulcus evanescit, tractus manet */
    scalprum_viae_punctum(l.littera, ZEPHYRUM, 0.0f, &x, &y);
    lapis_ludi_indicator(&l, x, y, VERUM, FALSUM);
    _gradi(0.4f);
    lapis_ludi_indicator(&l, x, y + 25.0f, FALSUM, FALSUM);
    lapis_ludi_indicator(&l, x + 50.0f, y + 25.0f, FALSUM, FALSUM);
    _gradi(PASSUS * 0.5f);
    CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_ERRAVIT], I);
    CREDO_VERUM(l.evanescit > 0.0f);
    _gradi(0.6f);
    CREDO_VERUM(l.evanescit <= 0.0f);
    CREDO_AEQUALIS_I32(l.scalprum.tractus, ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)l.gradus, (s32)LAPIS_DUCITUR);
    /* otioso iterum monstratur */
    CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_MONSTRAT], ZEPHYRUM);
    _gradi(5.0f);
    CREDO_VERUM(numeri[LAPIS_EVENTUS_MONSTRAT] >= I);
}

interior vacuum
_baculus (
    CredoContextus* ctx)
{
    i32 k;

    (vacuum)ctx;
    (vacuum)lapis_ludum_incipere(&l, facies, 0x3057u);
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    /* muscus baculo: huc illuc, donec cadat */
    per (k = ZEPHYRUM; k < 6000u && l.gradus == LAPIS_MUSCUS; k++)
    {
        lapis_ludi_baculus(&l, (k / 70u) % II == ZEPHYRUM ? 1.0f
            : -1.0f, (k / 70u) % XVI < VIII ? 0.12f : -0.12f, FALSUM,
            PASSUS);
        lapis_ludum_gradi(&l, PASSUS);
        _haurire();
    }
    CREDO_AEQUALIS_S32((s32)l.gradus, (s32)LAPIS_MONSTRATUR);
    CREDO_VERUM(l.baculo);
    /* し: directio viae ipsius; bulla soluta mucro exspectat */
    per (k = ZEPHYRUM; k < 3000u && l.gradus != LAPIS_DISCITUR; k++)
    {
        f32 ax;
        f32 ay;
        f32 bx;
        f32 by;

        scalprum_viae_punctum(l.littera, ZEPHYRUM, l.scalprum.via, &ax,
            &ay);
        scalprum_viae_punctum(l.littera, ZEPHYRUM, l.scalprum.via
            + 4.0f, &bx, &by);
        lapis_ludi_baculus(&l, (bx - ax) * 0.25f, (by - ay) * 0.25f,
            k % XX > III, PASSUS);
        lapis_ludum_gradi(&l, PASSUS);
        _haurire();
    }
    CREDO_AEQUALIS_S32((s32)l.gradus, (s32)LAPIS_DISCITUR);
    CREDO_AEQUALIS_I32(numeri[LAPIS_EVENTUS_ERRAVIT], ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "manus", _manus, _parare, _purgare, NIHIL, NIHIL },
    { "ictus_brevis", _ictus_brevis, _parare, _purgare, NIHIL, NIHIL },
    { "error", _error, _parare, _purgare, NIHIL, NIHIL },
    { "baculus", _baculus, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lapis_ludus", SECTIONES);
}
