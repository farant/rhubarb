/* probatio_windows_nuntii.c - pars pura fenestrae Windows
 * (windows_nuntii.h): claves, textus scriptus, mensurae. In omni
 * systemate currit; numeri ex documentis Microsoft ('Keyboard Input',
 * 'Virtual-Key Codes'). */
#include "latina.h"
#include "eventus.h"
#include "eventus_stml.h"
#include "claves_physicae.h"
#include "windows_nuntii.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define EXT  0x100   /* crudus extensa in tabula */

nomen structura {
                    s32  crudus;
     constans character* titulus;
} ParWindows;

interior constans ParWindows PARIA[] = {
    {0x01, "Escape"}, {0x02, "Digit1"}, {0x03, "Digit2"},
    {0x04, "Digit3"}, {0x05, "Digit4"}, {0x06, "Digit5"},
    {0x07, "Digit6"}, {0x08, "Digit7"}, {0x09, "Digit8"},
    {0x0A, "Digit9"}, {0x0B, "Digit0"}, {0x0C, "Minus"},
    {0x0D, "Equal"}, {0x0E, "Backspace"}, {0x0F, "Tab"},
    {0x10, "KeyQ"}, {0x11, "KeyW"}, {0x12, "KeyE"}, {0x13, "KeyR"},
    {0x14, "KeyT"}, {0x15, "KeyY"}, {0x16, "KeyU"}, {0x17, "KeyI"},
    {0x18, "KeyO"}, {0x19, "KeyP"}, {0x1A, "BracketLeft"},
    {0x1B, "BracketRight"}, {0x1C, "Enter"}, {0x1D, "ControlLeft"},
    {0x1E, "KeyA"}, {0x1F, "KeyS"}, {0x20, "KeyD"}, {0x21, "KeyF"},
    {0x22, "KeyG"}, {0x23, "KeyH"}, {0x24, "KeyJ"}, {0x25, "KeyK"},
    {0x26, "KeyL"}, {0x27, "Semicolon"}, {0x28, "Quote"},
    {0x29, "Backquote"}, {0x2A, "ShiftLeft"}, {0x2B, "Backslash"},
    {0x2C, "KeyZ"}, {0x2D, "KeyX"}, {0x2E, "KeyC"}, {0x2F, "KeyV"},
    {0x30, "KeyB"}, {0x31, "KeyN"}, {0x32, "KeyM"}, {0x33, "Comma"},
    {0x34, "Period"}, {0x35, "Slash"}, {0x36, "ShiftRight"},
    {0x38, "AltLeft"}, {0x39, "Space"}, {0x3A, "CapsLock"},
    {0x3B, "F1"}, {0x3C, "F2"}, {0x3D, "F3"}, {0x3E, "F4"},
    {0x3F, "F5"}, {0x40, "F6"}, {0x41, "F7"}, {0x42, "F8"},
    {0x43, "F9"}, {0x44, "F10"}, {0x57, "F11"}, {0x58, "F12"},
    {EXT | 0x1D, "ControlRight"}, {EXT | 0x38, "AltRight"},
    {EXT | 0x47, "Home"}, {EXT | 0x48, "ArrowUp"},
    {EXT | 0x49, "PageUp"}, {EXT | 0x4B, "ArrowLeft"},
    {EXT | 0x4D, "ArrowRight"}, {EXT | 0x4F, "End"},
    {EXT | 0x50, "ArrowDown"}, {EXT | 0x51, "PageDown"},
    {EXT | 0x52, "Insert"}, {EXT | 0x53, "Delete"},
    {EXT | 0x5B, "MetaLeft"}, {EXT | 0x5C, "MetaRight"}
};
#define PARIUM_NUMERUS ((i32)(magnitudo(PARIA) / magnitudo(PARIA[0])))

/* omnis codex vocabularii semel attingitur, nec aliunde */
interior vacuum
_sectio_positiones (
    CredoContextus* c)
{
    i32 visum[CXXVIII];
    i32 k;
    i32 noti = ZEPHYRUM;

    (vacuum)c;
    memset(visum, ZEPHYRUM, magnitudo(visum));
    per (k = ZEPHYRUM; k < PARIUM_NUMERUS; k++)
    {
        EventusCodex codex = claves_codex_ex_windows(
            PARIA[k].crudus & 0xFF,
            (PARIA[k].crudus & EXT) != ZEPHYRUM);

        CREDO_CHORDA_AEQUALIS_LITERIS(
            chorda_ex_literis(eventus_codex_titulus(codex), c->piscina),
            PARIA[k].titulus);
        visum[(i32)codex]++;
    }
    per (k = I; k < (i32)EVENTUS_CODICES_NUMERUS; k++)
    {
        CREDO_AEQUALIS_I32(visum[k], I);
    }
    per (k = ZEPHYRUM; k < DXII; k++)
    {
        si (claves_codex_ex_windows((s32)(k & 0xFF), (k & EXT) != 0)
            != EVENTUS_CODEX_IGNOTUS)
        {
            noti++;
        }
    }
    CREDO_AEQUALIS_I32(noti, PARIUM_NUMERUS);
}

interior Eventus
_clavem (
            s32  virtualis,
            s32  crudus,
            i32  vexilla,
            b32  depressa,
    constans i8* status)
{
    Eventus e;

    windows_clavem_implere(&e, virtualis,
        ((i32)(crudus & 0xFF) << XVI)
            | ((crudus & EXT) ? 0x01000000u : 0u) | vexilla | 1u,
        depressa, status, ZEPHYRUM, ZEPHYRUM);
    redde e;
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
         i8 status[WINDOWS_STATUS_MENSURA];
    Eventus e;

    (vacuum)c;
    memset(status, ZEPHYRUM, magnitudo(status));

    CREDO_GRADUS("littera: pressa, iterata, soluta");
    e = _clavem('A', 0x1E, 0u, VERUM, status);
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_CLAVIS_DEPRESSUS);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis, 'A');
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.actio,
        (s32)EVENTUS_ACTIO_PRESSA);
    CREDO_AEQUALIS_I32(e.datum.clavis.modificantes, ZEPHYRUM);
    e = _clavem('A', 0x1E, 0x40000000u, VERUM, status);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.actio,
        (s32)EVENTUS_ACTIO_ITERATA);
    e = _clavem('A', 0x1E, 0xC0000000u, FALSUM, status);
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_CLAVIS_LIBERATUS);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.actio,
        (s32)EVENTUS_ACTIO_SOLUTA);

    CREDO_GRADUS("claves nominatae");
    CREDO_AEQUALIS_S32((s32)_clavem(0x1B, 0x01, 0u, VERUM, status)
        .datum.clavis.clavis, (s32)CLAVIS_EFFUGIUM);
    CREDO_AEQUALIS_S32((s32)_clavem(0x7B, 0x58, 0u, VERUM, status)
        .datum.clavis.clavis, (s32)CLAVIS_F12);
    CREDO_AEQUALIS_S32((s32)_clavem(0x25, EXT | 0x4B, 0u, VERUM, status)
        .datum.clavis.clavis, (s32)CLAVIS_SINISTER);
    CREDO_AEQUALIS_S32((s32)_clavem(0xBF, 0x35, 0u, VERUM, status)
        .datum.clavis.clavis, '/');

    CREDO_GRADUS("tabula numerica: significatio sine positione");
    e = _clavem(0x0D, EXT | 0x1C, 0u, VERUM, status);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis,
        (s32)CLAVIS_REDITUS);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.codex,
        (s32)EVENTUS_CODEX_IGNOTUS);
    e = _clavem(0x24, 0x47, 0u, VERUM, status);   /* sine Num Lock */
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis, (s32)CLAVIS_DOMUS);
    e = _clavem(0x67, 0x47, 0u, VERUM, status);   /* VII */
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis, (s32)(M + 0x47));

    CREDO_GRADUS("modificantes et latera");
    status[0xA1] = 0x80;
    status[0xA2] = 0x81;
    status[0x14] = 0x01;
    CREDO_AEQUALIS_I32(windows_modificantes(status),
        (i32)(MOD_SHIFT | MOD_SHIFT_DEXTER | MOD_IMPERIUM
            | MOD_IMPERIUM_SINISTER | MOD_CAPS_LOCK));
    memset(status, ZEPHYRUM, magnitudo(status));
    status[0xA5] = 0x80;
    status[0x5C] = 0x80;
    status[0x14] = 0x80;   /* Caps tenetur, non commutata */
    CREDO_AEQUALIS_I32(windows_modificantes(status),
        (i32)(MOD_ALT | MOD_ALT_DEXTER | MOD_SUPER | MOD_SUPER_DEXTER));
    CREDO_VERUM(windows_est_modificans(0x10));
    CREDO_VERUM(windows_est_modificans(0xA5));
    CREDO_VERUM(windows_est_modificans(0x5B));
    CREDO_FALSUM(windows_est_modificans('A'));
    CREDO_FALSUM(windows_est_modificans(0x90));

    CREDO_GRADUS("positio extensa");
    CREDO_VERUM(windows_est_extensa(0x21));
    CREDO_VERUM(windows_est_extensa(0x28));
    CREDO_VERUM(windows_est_extensa(0x2E));
    CREDO_VERUM(windows_est_extensa(0xA5));
    CREDO_FALSUM(windows_est_extensa(0x20));
    CREDO_FALSUM(windows_est_extensa(0x29));
    CREDO_FALSUM(windows_est_extensa('A'));
    CREDO_FALSUM(windows_est_extensa(0xA4));
}

interior vacuum
_sectio_scriptum (
    CredoContextus* c)
{
     i8 octeti[WINDOWS_SCRIPTUM_MAXIMUM];
    s32 pendens = ZEPHYRUM;

    (vacuum)c;
    CREDO_AEQUALIS_I32(windows_scriptum('a', &pendens, octeti), I);
    CREDO_AEQUALIS_I32((i32)octeti[0], 'a');
    CREDO_AEQUALIS_I32(windows_scriptum(0xE9, &pendens, octeti), II);
    CREDO_AEQUALIS_I32((i32)octeti[0], 0xC3);
    CREDO_AEQUALIS_I32((i32)octeti[1], 0xA9);
    CREDO_AEQUALIS_I32(windows_scriptum(0x20AC, &pendens, octeti), III);

    CREDO_GRADUS("par surrogatum: U+1F600");
    CREDO_AEQUALIS_I32(windows_scriptum(0xD83D, &pendens, octeti),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(windows_scriptum(0xDE00, &pendens, octeti), IV);
    CREDO_AEQUALIS_I32((i32)octeti[0], 0xF0);
    CREDO_AEQUALIS_I32((i32)octeti[1], 0x9F);
    CREDO_AEQUALIS_I32((i32)octeti[2], 0x98);
    CREDO_AEQUALIS_I32((i32)octeti[3], 0x80);
    CREDO_AEQUALIS_S32(pendens, ZEPHYRUM);

    CREDO_GRADUS("pars sola abicitur, sequens sana est");
    CREDO_AEQUALIS_I32(windows_scriptum(0xDE00, &pendens, octeti),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(windows_scriptum(0xD83D, &pendens, octeti),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(windows_scriptum('b', &pendens, octeti), I);
    CREDO_AEQUALIS_I32((i32)octeti[0], 'b');

    CREDO_GRADUS("regimen textus non est");
    CREDO_AEQUALIS_I32(windows_scriptum(0x0D, &pendens, octeti),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(windows_scriptum(0x03, &pendens, octeti),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(windows_scriptum(0x7F, &pendens, octeti),
        ZEPHYRUM);
}

interior vacuum
_metam_credere (
    i32 area_latitudo,
    i32 area_altitudo,
    i32 tabula_latitudo,
    i32 tabula_altitudo,
    i32 latitudo,
    i32 altitudo)
{
    i32 l;
    i32 a;

    windows_metam_computare(area_latitudo, area_altitudo,
        tabula_latitudo, tabula_altitudo, &l, &a);
    CREDO_AEQUALIS_I32(l, latitudo);
    CREDO_AEQUALIS_I32(a, altitudo);
}

interior vacuum
_sectio_mensurae (
    CredoContextus* c)
{
    i32 fons[II];
    i32 meta[II];

    (vacuum)c;
    CREDO_GRADUS("unitas: deorsum, minimum I");
    CREDO_AEQUALIS_I32(windows_unitas(0u), I);
    CREDO_AEQUALIS_I32(windows_unitas(96u), I);
    CREDO_AEQUALIS_I32(windows_unitas(144u), I);
    CREDO_AEQUALIS_I32(windows_unitas(192u), II);
    CREDO_AEQUALIS_I32(windows_unitas(216u), II);
    CREDO_AEQUALIS_I32(windows_unitas(288u), III);

    CREDO_GRADUS("meta: multiplum integrum aut area tota");
    _metam_credere(2560u, 1920u, 640u, 480u, 2560u, 1920u);
    _metam_credere(2563u, 1921u, 640u, 480u, 2560u, 1920u);
    _metam_credere(2564u, 1920u, 640u, 480u, 2564u, 1920u);
    _metam_credere(2000u, 1920u, 640u, 480u, 2000u, 1920u);
    _metam_credere(300u, 200u, 640u, 480u, 300u, 200u);
    _metam_credere(300u, 200u, 0u, 0u, 300u, 200u);

    CREDO_GRADUS("punctum -> pixelum, floor extra aream");
    CREDO_AEQUALIS_S32(windows_pixelum(0, 640u, 2560u), 0);
    CREDO_AEQUALIS_S32(windows_pixelum(3, 640u, 2560u), 0);
    CREDO_AEQUALIS_S32(windows_pixelum(4, 640u, 2560u), 1);
    CREDO_AEQUALIS_S32(windows_pixelum(-1, 640u, 2560u), -1);
    CREDO_AEQUALIS_S32(windows_pixelum(2560, 640u, 2560u), 640);
    CREDO_AEQUALIS_S32(windows_pixelum(7, 640u, 0u), 7);

    CREDO_GRADUS("RGBA -> BGRX");
    fons[0] = 0xFF0000FFu;   /* ruber */
    fons[1] = 0x80332211u;
    windows_pixela_vertere(fons, meta, II);
    CREDO_AEQUALIS_I32(meta[0], 0xFFFF0000u);
    CREDO_AEQUALIS_I32(meta[1], 0x80112233u);

    CREDO_GRADUS("tempus nuntii, etiam trans reditum horologii");
    CREDO_AEQUALIS_S64(windows_tempus((s64)5000, 1000u, 990u),
        (s64)4990);
    CREDO_AEQUALIS_S64(windows_tempus((s64)5000, 4u, 0xFFFFFFFEu),
        (s64)4994);
    CREDO_AEQUALIS_S64(windows_tempus((s64)5000, 990u, 1000u),
        (s64)5000);
    CREDO_AEQUALIS_S64(windows_tempus((s64)514909860, 514909860u, 0u),
        (s64)514909860);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "positiones", _sectio_positiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scriptum", _sectio_scriptum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensurae", _sectio_mensurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("windows_nuntii", SECTIONES);
}
