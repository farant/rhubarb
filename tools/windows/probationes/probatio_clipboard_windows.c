/* probatio_clipboard_windows.c - clipboard verum in Windows
 * (lib/clipboard_platform_windows.c). Processus in STATIONEM FENESTRAE
 * propriam transit, quae clipboard suum habet: copia hominis intacta
 * manet. Si statio creari non potest, probatio cadit - numquam in
 * clipboard commune scribit. */
#ifdef _WIN32
#include "../../../lib/systema_windows.h"   /* ANTE latina.h */
#undef RGB
#undef MOD_ALT
#undef MOD_SHIFT
#endif
#include "latina.h"
#include "piscina.h"
#include "imago.h"
#include "imago_png.h"
#include "clipboard_platform.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32

/* litterae latae extra macros CREDO: MSVC ibi "L" numerum Romanum
 * legit */
hic_manens constans wchar_t TEXTUS_VERSUS[] = L"a\x00E9\r\nb\r\nc";
hic_manens constans wchar_t FORMA_PNG[] = L"PNG";

/* memoriam globalem cum forma in clipboard ponere */
interior b32
_ponere (
             UINT  forma,
    constans i8*   datum,
             i32   mensura,
             b32   vacare)
{
    HGLOBAL ansa = GlobalAlloc(GMEM_MOVEABLE, mensura);
        b32 bene;

    si (!ansa || !OpenClipboard(NULL))
    {
        redde FALSUM;
    }
    memcpy(GlobalLock(ansa), datum, mensura);
    (vacuum)GlobalUnlock(ansa);
    si (vacare)
    {
        (vacuum)EmptyClipboard();
    }
    bene = SetClipboardData(forma, ansa) != NULL;
    (vacuum)CloseClipboard();
    redde bene;
}

/* textus clipboard ut UTF-16 in exitum; numerus unitatum */
interior i32
_textum_legere (
    wchar_t* exitus,
        i32  capacitas)
{
      HANDLE ansa;
         i32 n = ZEPHYRUM;

    si (!OpenClipboard(NULL))
    {
        redde ZEPHYRUM;
    }
    ansa = GetClipboardData(CF_UNICODETEXT);
    si (ansa)
    {
        constans wchar_t* fons = (constans wchar_t*)GlobalLock(ansa);

        dum (fons[n] != L'\0' && n + I < capacitas)
        {
            exitus[n] = fons[n];
            n++;
        }
        (vacuum)GlobalUnlock(ansa);
    }
    exitus[n] = L'\0';
    (vacuum)CloseClipboard();
    redde n;
}

interior vacuum
_sectio_textus (
    CredoContextus* c)
{
    wchar_t unitates[LXIV];

    (vacuum)c;
    CREDO_VERUM(clipboard_textum_ponere("a\xC3\xA9\nb\r\nc!", VIII));
    CREDO_AEQUALIS_I32(_textum_legere(unitates, LXIV), VIII);
    CREDO_VERUM(wcscmp(unitates, TEXTUS_VERSUS) == ZEPHYRUM);
    CREDO_FALSUM(clipboard_habet_imaginem());

    CREDO_GRADUS("UTF-8 malum recusatur, prius manet");
    CREDO_FALSUM(clipboard_textum_ponere("\xFF\xFE", II));
    CREDO_FALSUM(clipboard_textum_ponere(NIHIL, II));
    CREDO_AEQUALIS_I32(_textum_legere(unitates, LXIV), VIII);

    CREDO_GRADUS("textus vacuus");
    CREDO_VERUM(clipboard_textum_ponere("", ZEPHYRUM));
    CREDO_AEQUALIS_I32(_textum_legere(unitates, LXIV), ZEPHYRUM);
}

interior vacuum
_sectio_imago (
    CredoContextus* c)
{
    /* DIB 1 x 1, XXIV biti, ruber */
    hic_manens constans i8 RUBRA[] = {
        40, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 24, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, 0
    };
              i8 pixela[VIII];
    ImagoFructus f;
      PngFructus png;
           Imago imago;

    f = clipboard_capere_imaginem(c->piscina);
    CREDO_FALSUM(f.successus);

    CREDO_GRADUS("CF_DIB: imago opaca");
    CREDO_VERUM(_ponere(CF_DIB, RUBRA, (i32)magnitudo(RUBRA), VERUM));
    CREDO_VERUM(clipboard_habet_imaginem());
    f = clipboard_capere_imaginem(c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(f.imago.latitudo, I);
    CREDO_AEQUALIS_I32((i32)f.imago.pixela[0], CCLV);
    CREDO_AEQUALIS_I32((i32)f.imago.pixela[2], ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)f.imago.pixela[3], CCLV);

    CREDO_GRADUS("PNG vincit DIB et translucentiam servat");
    memset(pixela, 0x80, magnitudo(pixela));
    imago.pixela    = pixela;
    imago.latitudo  = II;
    imago.altitudo  = I;
    png = imago_png_codificare(&imago, c->piscina);
    CREDO_NECESSE(png.successus);
    CREDO_VERUM(_ponere(RegisterClipboardFormatW(FORMA_PNG), png.datum,
        png.mensura, FALSUM));
    f = clipboard_capere_imaginem(c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(f.imago.latitudo, II);
    CREDO_AEQUALIS_I32((i32)f.imago.pixela[3], 0x80u);

    CREDO_GRADUS("PNG corruptum: DIB manet");
    CREDO_VERUM(_ponere(CF_DIB, RUBRA, (i32)magnitudo(RUBRA), VERUM));
    CREDO_VERUM(_ponere(RegisterClipboardFormatW(FORMA_PNG), RUBRA, XX,
        FALSUM));
    f = clipboard_capere_imaginem(c->piscina);
    CREDO_VERUM(f.successus);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "textus", _sectio_textus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "imago", _sectio_imago, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    HWINSTA statio = CreateWindowStationW(NULL, ZEPHYRUM,
        WINSTA_ALL_ACCESS, NULL);

    si (!statio || !SetProcessWindowStation(statio))
    {
        imprimere("statio fenestrae propria creari non potest: %lu\n",
            GetLastError());
        redde I;
    }
    redde credo_suitam_currere("clipboard_windows", SECTIONES);
}

#else

s32
principale (vacuum)
{
    imprimere("clipboard_windows: hic nihil (Windows solum)\n");
    redde ZEPHYRUM;
}

#endif /* _WIN32 */
