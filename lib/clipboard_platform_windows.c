/* clipboard_platform_windows.c - clipboard super user32 (vide
 * clipboard_platform.h; soror: clipboard_platform_macos.m)
 *
 * IMAGO: forma "PNG" (navigatra, editores: cum translucentia) ante
 * CF_DIB, quam Windows ex omni imagine ipsum parat. DIB per
 * windows_imago.c legitur, parte pura.
 *
 * Clipboard programma UNUM simul aperit: alio tenente paulum
 * exspectamus. */

#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#undef RGB
#undef MOD_ALT
#undef MOD_SHIFT
#endif
/* inclusiones domus EXTRA bracchium _WIN32: clausura ubique Latina
 * legitur (silva, aedilis) */
#include "clipboard_platform.h"
#include "windows_imago.h"

#ifdef _WIN32
#include <string.h>

#pragma comment(lib, "user32")

#define CONATUS           X
#define MORA_CONATUS      X        /* ms */
#define MENSURA_MAXIMA    0x40000000u

interior UINT
_formam_png (vacuum)
{
    redde RegisterClipboardFormatW(L"PNG");
}

interior b32
_aperire (vacuum)
{
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        si (OpenClipboard(NULL))
        {
            redde VERUM;
        }
        Sleep(MORA_CONATUS);
    }
    redde FALSUM;
}

interior ImagoFructus
_fractum (
    constans character* causa,
               Piscina* piscina)
{
    ImagoFructus fructus;

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    fructus.error = chorda_ex_literis(causa, piscina);
    redde fructus;
}

/* Clipboard apertum est; datum systematis est, non nostrum */
interior ImagoFructus
_formam_capere (
       UINT  forma,
        b32  png,
    Piscina* piscina)
{
    ImagoFructus  fructus;
          HANDLE  ansa = GetClipboardData(forma);
    constans i8* datum;
          SIZE_T  mensura;

    datum = ansa ? (constans i8*)GlobalLock(ansa) : NIHIL;
    si (!datum)
    {
        redde _fractum("Nulla imago in clipboard", piscina);
    }
    mensura = GlobalSize(ansa);
    si (mensura == ZEPHYRUM || mensura > MENSURA_MAXIMA)
    {
        fructus = _fractum("Imago in clipboard mensuram pravam habet",
            piscina);
    }
    alioquin
    {
        fructus = png
            ? imago_caricare_ex_memoria(datum, (i32)mensura, piscina)
            : windows_imaginem_legere(datum, (i32)mensura, piscina);
    }
    (vacuum)GlobalUnlock(ansa);
    redde fructus;
}

b32
clipboard_habet_imaginem (vacuum)
{
    redde IsClipboardFormatAvailable(_formam_png())
        || IsClipboardFormatAvailable(CF_DIB);
}

ImagoFructus
clipboard_capere_imaginem (
    Piscina* piscina)
{
    ImagoFructus fructus;

    si (!clipboard_habet_imaginem())
    {
        redde _fractum("Nulla imago in clipboard", piscina);
    }
    si (!_aperire())
    {
        redde _fractum("Clipboard ab alio programmate tenetur",
            piscina);
    }
    fructus = _formam_capere(_formam_png(), VERUM, piscina);
    si (!fructus.successus)
    {
        fructus = _formam_capere(CF_DIB, FALSUM, piscina);
    }
    (vacuum)CloseClipboard();
    redde fructus;
}

/* UTF-8 -> UTF-16 cum NUL; finis lineae nudus fit CR LF, ut
 * programmata Windows exspectant. meta NIHIL: numerus solus */
interior SIZE_T
_lineas_vertere (
    constans wchar_t* fons,
             integer  numerus,
             wchar_t* meta)
{
     SIZE_T n = ZEPHYRUM;
    integer k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (fons[k] == L'\n' && (k == ZEPHYRUM
            || fons[k - I] != L'\r'))
        {
            si (meta)
            {
                meta[n] = L'\r';
            }
            n++;
        }
        si (meta)
        {
            meta[n] = fons[k];
        }
        n++;
    }
    si (meta)
    {
        meta[n] = L'\0';
    }
    redde n + I;
}

/* Redde: memoria globalis clipboard tradenda, aut NULL */
interior HGLOBAL
_textum_parare (
    constans character* textus,
               integer  mensura)
{
    HGLOBAL  cruda;
    HGLOBAL  ansa = NULL;
    wchar_t* unitates;
    wchar_t* meta;
    integer  numerus = ZEPHYRUM;

    si (mensura > ZEPHYRUM)
    {
        /* UTF-8 malum: ZEPHYRUM */
        numerus = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
            textus, mensura, NULL, ZEPHYRUM);
        si (numerus == ZEPHYRUM)
        {
            redde NULL;
        }
    }
    cruda = GlobalAlloc(GMEM_FIXED,
        ((SIZE_T)numerus + I) * magnitudo(wchar_t));
    si (!cruda)
    {
        redde NULL;
    }
    unitates = (wchar_t*)cruda;
    si (numerus > ZEPHYRUM)
    {
        (vacuum)MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
            textus, mensura, unitates, numerus);
    }
    ansa = GlobalAlloc(GMEM_MOVEABLE,
        _lineas_vertere(unitates, numerus, NIHIL) * magnitudo(wchar_t));
    meta = ansa ? (wchar_t*)GlobalLock(ansa) : NIHIL;
    si (meta)
    {
        (vacuum)_lineas_vertere(unitates, numerus, meta);
        (vacuum)GlobalUnlock(ansa);
    }
    alioquin si (ansa)
    {
        (vacuum)GlobalFree(ansa);
        ansa = NULL;
    }
    (vacuum)GlobalFree(cruda);
    redde ansa;
}

b32
clipboard_textum_ponere (
    constans character* textus,
                   i32  mensura)
{
    HGLOBAL ansa;
        b32 positus;

    si (!textus || mensura > MENSURA_MAXIMA)
    {
        redde FALSUM;
    }
    ansa = _textum_parare(textus, (integer)mensura);
    si (!ansa)
    {
        redde FALSUM;
    }
    positus = FALSUM;
    si (_aperire())
    {
        /* post SetClipboardData memoria systematis est */
        positus = EmptyClipboard()
            && SetClipboardData(CF_UNICODETEXT, ansa) != NULL;
        (vacuum)CloseClipboard();
    }
    si (!positus)
    {
        (vacuum)GlobalFree(ansa);
    }
    redde positus;
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer clipboard_platform_windows_vacuum;

#endif /* _WIN32 */
