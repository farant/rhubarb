/* probatio_moderamen_fons_forma.c - valores platformae in formam
 * lectionis (moderamen_fons_forma.h)
 *
 * axis: fines, rotundatio, coactio, non-numerus, -0. trahens: idem.
 * bullae: limen nostrum, verbum platformae deletum. familia: nomina
 * generum. titulus: mensura, truncatio extra litteram UTF-8.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "moderamen_fons_forma.h"
#include "credo.h"
#include <string.h>

interior i32
_bit (
    i32 bulla)
{
    redde (i32)I << bulla;
}

interior s32
_axis (
    f32 valor)
{
    redde (s32)moderamen_forma_axis(valor);
}

interior i32
_trahens (
    f32 valor)
{
    redde (i32)moderamen_forma_trahens(valor);
}

interior vacuum
_sectio_axis (
    CredoContextus* c)
{
    f32 nihil      = 0.0f;
    f32 non_num    = nihil / nihil;
    f32 infinitus  = 1.0f / nihil;

    (vacuum)c;
    CREDO_AEQUALIS_S32 (_axis(0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_axis(-0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_axis(1.0f), 32767);
    CREDO_AEQUALIS_S32 (_axis(-1.0f), -32767);
    CREDO_AEQUALIS_S32 (_axis(0.5f), 16384);
    CREDO_AEQUALIS_S32 (_axis(-0.5f), -16384);
    CREDO_AEQUALIS_S32 (_axis(0.25f), 8192);
    CREDO_AEQUALIS_S32 (_axis(-0.25f), -8192);
    /* minimi: ad proximum, non ad nihil */
    CREDO_AEQUALIS_S32 (_axis(0.00002f), I);
    CREDO_AEQUALIS_S32 (_axis(-0.00002f), -1);
    CREDO_AEQUALIS_S32 (_axis(0.00001f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_axis(-0.00001f), ZEPHYRUM);
    /* extra fines (diagonales ad 1.26 non hic: axis quisque intra
     * est; sed platforma mendax non nocet) */
    CREDO_AEQUALIS_S32 (_axis(1.26f), 32767);
    CREDO_AEQUALIS_S32 (_axis(-1.26f), -32767);
    CREDO_AEQUALIS_S32 (_axis(1000000.0f), 32767);
    CREDO_AEQUALIS_S32 (_axis(-1000000.0f), -32767);
    CREDO_AEQUALIS_S32 (_axis(infinitus), 32767);
    CREDO_AEQUALIS_S32 (_axis(-infinitus), -32767);
    CREDO_AEQUALIS_S32 (_axis(non_num), ZEPHYRUM);
    /* proxime fines */
    CREDO_AEQUALIS_S32 (_axis(0.99999f), 32767);
    CREDO_AEQUALIS_S32 (_axis(0.9999f), 32764);
    CREDO_AEQUALIS_S32 (_axis(-0.9999f), -32764);
}

interior vacuum
_sectio_trahens (
    CredoContextus* c)
{
    f32 nihil      = 0.0f;
    f32 non_num    = nihil / nihil;
    f32 infinitus  = 1.0f / nihil;

    (vacuum)c;
    CREDO_AEQUALIS_I32 (_trahens(0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_trahens(1.0f), CCLV);
    CREDO_AEQUALIS_I32 (_trahens(0.5f), CXXVIII);
    CREDO_AEQUALIS_I32 (_trahens(0.25f), LXIV);
    CREDO_AEQUALIS_I32 (_trahens(0.005f), I);
    CREDO_AEQUALIS_I32 (_trahens(0.001f), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_trahens(0.998f), CCLIV);
    CREDO_AEQUALIS_I32 (_trahens(0.999f), CCLV);
    CREDO_AEQUALIS_I32 (_trahens(-0.5f), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_trahens(-1000.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_trahens(1.5f), CCLV);
    CREDO_AEQUALIS_I32 (_trahens(infinitus), CCLV);
    CREDO_AEQUALIS_I32 (_trahens(-infinitus), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_trahens(non_num), ZEPHYRUM);
}

interior vacuum
_sectio_bullae (
    CredoContextus* c)
{
    i32 sin = _bit(MODERAMEN_BULLA_TRAHENS_SINISTER);
    i32 dex = _bit(MODERAMEN_BULLA_TRAHENS_DEXTER);
    i32 aliae;

    (vacuum)c;
    aliae = _bit(MODERAMEN_BULLA_INFERA) | _bit(MODERAMEN_BULLA_DOMUS);
    aliae |= _bit(MODERAMEN_BULLA_UMERUS_DEXTER) | _bit(XXXI);
    /* limen: LXIV ponit, LXIII non */
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(ZEPHYRUM, (i8)LXIV, (i8)ZEPHYRUM), sin);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(ZEPHYRUM, (i8)LXIII, (i8)ZEPHYRUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(ZEPHYRUM, (i8)ZEPHYRUM, (i8)LXIV), dex);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(ZEPHYRUM, (i8)ZEPHYRUM, (i8)LXIII),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(ZEPHYRUM, (i8)CCLV, (i8)CCLV),
        sin | dex);
    /* quod platforma dixit deletur (pressus ad 0.005 = valor I) */
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(sin | dex, (i8)I, (i8)I), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(sin, (i8)ZEPHYRUM, (i8)CC), dex);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(dex, (i8)CC, (i8)ZEPHYRUM), sin);
    /* ceterae intactae */
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(aliae, (i8)ZEPHYRUM, (i8)ZEPHYRUM),
        aliae);
    CREDO_AEQUALIS_I32 (
        moderamen_forma_bullae(aliae | sin, (i8)C, (i8)C),
        aliae | sin | dex);
}

interior vacuum
_sectio_familia (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("Xbox One"),
        (i32)MODERAMEN_FAMILIA_XBOX);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("XBOX SERIES"),
        (i32)MODERAMEN_FAMILIA_XBOX);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("my xbox"),
        (i32)MODERAMEN_FAMILIA_XBOX);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("DUALSENSE"),
        (i32)MODERAMEN_FAMILIA_PLAYSTATION);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("DualShock 4"),
        (i32)MODERAMEN_FAMILIA_PLAYSTATION);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("DualSense"),
        (i32)MODERAMEN_FAMILIA_PLAYSTATION);
    CREDO_AEQUALIS_I32 (
        (i32)moderamen_forma_familia("PlayStation Edge"),
        (i32)MODERAMEN_FAMILIA_PLAYSTATION);
    CREDO_AEQUALIS_I32 (
        (i32)moderamen_forma_familia("Switch Pro Controller"),
        (i32)MODERAMEN_FAMILIA_NINTENDO);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("Joy-Con (L)"),
        (i32)MODERAMEN_FAMILIA_NINTENDO);
    CREDO_AEQUALIS_I32 (
        (i32)moderamen_forma_familia("Nintendo 64 Controller"),
        (i32)MODERAMEN_FAMILIA_NINTENDO);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("MFi"),
        (i32)MODERAMEN_FAMILIA_ALIA);
    /* verbum imperfectum non sufficit */
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("xbo"),
        (i32)MODERAMEN_FAMILIA_ALIA);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia("x box"),
        (i32)MODERAMEN_FAMILIA_ALIA);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia(""),
        (i32)MODERAMEN_FAMILIA_IGNOTA);
    CREDO_AEQUALIS_I32 ((i32)moderamen_forma_familia(NIHIL),
        (i32)MODERAMEN_FAMILIA_IGNOTA);
}

/* LXX octeti: LXII 'a', deinde "\xC3\xA9" (e acutum) in LXII-LXIII,
 * deinde sex 'b' */
interior vacuum
_prolixus_cum_littera (
    character* exitus,
          i32  locus_litterae)
{
    memset(exitus, 'a', LXX);
    exitus[locus_litterae]      = (character)0xC3;
    exitus[locus_litterae + I]  = (character)0xA9;
    exitus[LXX]                 = '\0';
}

interior vacuum
_sectio_titulus (
    CredoContextus* c)
{
    character titulus[MODERAMEN_TITULI_MAXIMI + IV];
    character prolixus[LXXX];
          i32 k;

    (vacuum)c;
    /* brevis: totus, reliqui nihil, custos post finem intactus */
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (
        moderamen_forma_titulus("Xbox Wireless Controller", titulus),
        XXIV);
    CREDO_VERUM (
        memcmp(titulus, "Xbox Wireless Controller", XXIV)
        == ZEPHYRUM);
    per (k = XXIV; k < MODERAMEN_TITULI_MAXIMI; k++)
    {
        CREDO_AEQUALIS_S32 ((s32)titulus[k], ZEPHYRUM);
    }
    CREDO_AEQUALIS_S32 ((s32)titulus[MODERAMEN_TITULI_MAXIMI], 0x5A);
    /* vacuus et NIHIL */
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus("", titulus),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], ZEPHYRUM);
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(NIHIL, titulus),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus("abc", NIHIL),
        ZEPHYRUM);
    /* exacte LXIV: totus */
    memset(prolixus, 'q', LXIV);
    prolixus[LXIV] = '\0';
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXIV);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], (s32)'q');
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIV], 0x5A);
    /* LXX litterae ASCII: LXIV primae */
    memset(prolixus, 'q', LXX);
    prolixus[LXX] = '\0';
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXIV);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], (s32)'q');
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIV], 0x5A);
    /* littera duorum octetorum in LXIII-LXIV: finis eam secaret;
     * tota omittitur */
    _prolixus_cum_littera(prolixus, LXIII);
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXIII);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXII], (s32)'a');
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], ZEPHYRUM);
    /* littera in LXII-LXIII: tota intrat */
    _prolixus_cum_littera(prolixus, LXII);
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXIV);
    CREDO_AEQUALIS_S32 ((s32)(i8)titulus[LXII], 0xC3);
    CREDO_AEQUALIS_S32 ((s32)(i8)titulus[LXIII], 0xA9);
    /* littera in LXIV-LXV: finis ante eam cadit, nihil secatur */
    _prolixus_cum_littera(prolixus, LXIV);
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXIV);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], (s32)'a');
    /* littera trium octetorum (E2 82 AC) in LXII-LXIV: duo octeti
     * recedunt */
    memset(prolixus, 'a', LXX);
    prolixus[LXII]   = (character)0xE2;
    prolixus[LXIII]  = (character)0x82;
    prolixus[LXIV]   = (character)0xAC;
    prolixus[LXX]    = '\0';
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        LXII);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXI], (s32)'a');
    CREDO_AEQUALIS_S32 ((s32)titulus[LXII], ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[LXIII], ZEPHYRUM);
    /* continuationes solae (UTF-8 corruptum): ad nihil recedit,
     * numquam infra */
    memset(prolixus, 0x80, LXX);
    prolixus[LXX] = '\0';
    memset(titulus, 0x5A, magnitudo(titulus));
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus(prolixus, titulus),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)titulus[ZEPHYRUM], ZEPHYRUM);
    /* brevis in littera multorum octetorum desinens: non truncatus,
     * nihil recedit */
    CREDO_AEQUALIS_I32 (moderamen_forma_titulus("caf\xC3\xA9", titulus),
        V);
    CREDO_AEQUALIS_S32 ((s32)(i8)titulus[IV], 0xA9);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "axis", _sectio_axis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "trahens", _sectio_trahens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bullae", _sectio_bullae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "familia", _sectio_familia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "titulus", _sectio_titulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_fons_forma", SECTIONES);
}
