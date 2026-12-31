/* fenestra_windows.c - fenestra super user32 et gdi32 (vide fenestra.h;
 * soror: fenestra_macos.m; consilium:
 * project-specs/fenestra-windows-spec.md)
 *
 * Nuntii Windows in _procedura veniunt et in caudam fenestrae
 * vertuntur; significatio clavium et mensurae in windows_nuntii.c
 * (pars pura, in omni systemate probata).
 *
 * UNITAS: magnitudines in unitatibus dantur et redduntur, ut puncta in
 * macOS. Unitas = pixela vera numero INTEGRO (windows_unitas), ne
 * pixela nostra inaequalia fiant. Positiones originem infra sinistra
 * habent (schirmus principalis), ut fenestra.h promittit.
 *
 * PICTIO: tabula in copiam BGRX vertitur, quam StretchDIBits extendit.
 * Mensuratum 2026-12-17 ad 3840x2160: VI-VII ms; BI_BITFIELDS sine
 * versione triplo aut plus tardius.
 *
 * TRACTUS marginis aut tituli: Windows ansam suam currit, ergo quadra
 * nostra tunc quiescunt; imago ultima extenta manet (WM_PAINT).
 *
 * Functiones textum in UTF-16 petunt (...W): tituli UTF-8 vertuntur.
 * Fenestrae ex uno filo tantum (mos Windows). */

#ifdef _WIN32
#include "systema_windows.h"   /* ANTE latina.h */
#undef RGB                     /* tabula_pixelorum.h suum habet */
#undef MOD_ALT                 /* eventus.h sua habet (winuser.h: */
#undef MOD_SHIFT               /* RegisterHotKey, hic inutilia)  */
#endif
/* inclusiones domus EXTRA bracchium _WIN32: clausura ubique Latina
 * legitur (silva, aedilis) */
#include "fenestra.h"
#include "eventus_cauda.h"
#include "windows_nuntii.h"
#include "utf8.h"

#ifdef _WIN32
#include <string.h>

#pragma comment(lib, "user32")
#pragma comment(lib, "gdi32")
#pragma comment(lib, "winmm")

#define TITULUS_MAXIMUS         CCLVI
/* pixela nostra per lineam rotae (ut fenestra_macos.m) */
#define FENESTRA_GRADUS_ROTULAE XVI
#define LINEAE_ORDINARIAE       III
#define LINEAE_MAXIMAE          C     /* supra: 'pagina per gradum' */

structura Fenestra {
              Piscina* piscina;
                 HWND  ansa;
         EventusCauda  cauda;
                  i32  unitas;          /* pixela vera per unitatem */
                  b32  retro;           /* focum numquam rapit */
                  b32  claudibilis;
                  b32  debet_claudere;
                  b32  plena_visio;
                  b32  cursor_occultus;
                 LONG  stylus;          /* ante plenam visionem */
      WINDOWPLACEMENT  locus;
                  i32  latitudo_nuntiata;
                  i32  altitudo_nuntiata;
                  i32* pixela;          /* BGRX: tabula ultima */
                  i32  capacitas;
                  i32  tabula_latitudo;
                  i32  tabula_altitudo;
                  f64  residuum_x;
                  f64  residuum_y;
                  s32  pendens;         /* pars prior UTF-16 */
         constans i8*  status_fictus;   /* dum claves immittuntur */
};

hic_manens constans wchar_t CLASSIS[] = L"rhubarb_fenestra";


/* ==================================================
 * Adiutoria
 * ================================================== */

/* Claves et mus tempus nuntii ferunt (programma lentum ea sero legit);
 * cetera extra caudam systematis veniunt, ubi GetMessageTime nuntium
 * ALIUM narrat: nunc */
interior s64
_tempus_eventus (
    constans Fenestra* f,
      eventus_genus_t  genus)
{
    s64 nunc = fenestra_tempus_ms();

    si (f->status_fictus)
    {
        redde nunc;
    }
    commutatio (genus)
    {
        casus EVENTUS_CLAVIS_DEPRESSUS:
        casus EVENTUS_CLAVIS_LIBERATUS:
        casus EVENTUS_MUS_DEPRESSUS:
        casus EVENTUS_MUS_LIBERATUS:
        casus EVENTUS_MUS_MOTUS:
        casus EVENTUS_MUS_ROTULA:
            redde windows_tempus(nunc, (i32)GetTickCount(),
                (i32)GetMessageTime());
        ordinarius:
            redde nunc;
    }
}

interior vacuum
_impellere (
            Fenestra* f,
    constans Eventus* eventus)
{
    Eventus e;

    e = *eventus;
    si (e.tempus == ZEPHYRUM)
    {
        e.tempus = _tempus_eventus(f, e.genus);
    }
    si (e.genus == EVENTUS_MUS_MOTUS)
    {
        (vacuum)eventus_caudae_motum_impellere(&f->cauda, &e);
    }
    alioquin
    {
        (vacuum)eventus_caudae_impellere(&f->cauda, &e);
    }
}

interior vacuum
_genus_impellere (
            Fenestra* f,
     eventus_genus_t  genus)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus = genus;
    _impellere(f, &e);
}

interior vacuum
_facultates_impellere (
    Fenestra* f)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus   = EVENTUS_FACULTATES;
    e.tempus  = fenestra_tempus_ms();
    e.datum.facultates.liberationes         = VERUM;
    e.datum.facultates.codex_physicus       = VERUM;
    e.datum.facultates.tabula_distincta     = VERUM;
    e.datum.facultates.latera               = VERUM;
    e.datum.facultates.super                = VERUM;
    e.datum.facultates.praeeditio           = FALSUM;
    e.datum.facultates.scriptura_copiae     = EVENTUS_FACULTAS_NULLA;
    e.datum.facultates.depositio            = EVENTUS_DEPOSITIO_NULLA;
    e.datum.facultates.gradus_rotulae       = FENESTRA_GRADUS_ROTULAE;
    e.datum.facultates.pressio              = FALSUM;
    e.datum.facultates.modificantes_textus  = VERUM;
    _impellere(f, &e);
}

/* status claviaturae in momento nuntii, aut fictus */
interior vacuum
_statum_legere (
    constans Fenestra* f,
                   i8* status)
{
    si (f->status_fictus)
    {
        memcpy(status, f->status_fictus, WINDOWS_STATUS_MENSURA);
        redde;
    }
    si (!GetKeyboardState(status))
    {
        memset(status, ZEPHYRUM, WINDOWS_STATUS_MENSURA);
    }
}

/* Runa quam dispositio pro clave dat. Vexillum IV: status claviaturae
 * nucleo non mutatur, ergo accentus pendentes non perduntur */
interior s32
_runam_quaerere (
             s32  virtualis,
             s32  crudus,
    constans i8* status)
{
    wchar_t unitates[VIII];
        int numerus;

    numerus = ToUnicodeEx((UINT)virtualis, (UINT)crudus, status,
        unitates, VIII, IV, GetKeyboardLayout(ZEPHYRUM));
    si (numerus < I)
    {
        redde ZEPHYRUM;
    }
    si (   numerus > I
        && unitates[ZEPHYRUM] >= 0xD800 && unitates[ZEPHYRUM] <= 0xDBFF
        && unitates[I] >= 0xDC00 && unitates[I] <= 0xDFFF)
    {
        redde 0x10000 + (((s32)unitates[ZEPHYRUM] - 0xD800) << X)
            + ((s32)unitates[I] - 0xDC00);
    }
    redde (s32)unitates[ZEPHYRUM];
}

/* biti parametri (crudus, extensio) pro clave virtuali: clavis
 * immissa, aut programmatis alius sine lustratione missa */
interior i32
_bitos_positionis (
    s32 virtualis)
{
    redde ((i32)(MapVirtualKeyW((UINT)virtualis, MAPVK_VK_TO_VSC)
            & 0xFFu) << XVI)
        | (windows_est_extensa(virtualis) ? 0x01000000u : 0u);
}

/* area contenti in pixelis veris */
interior vacuum
_aream_legere (
    constans Fenestra* f,
                  i32* latitudo,
                  i32* altitudo)
{
    RECT area;

    *latitudo  = ZEPHYRUM;
    *altitudo  = ZEPHYRUM;
    si (GetClientRect(f->ansa, &area))
    {
        *latitudo  = (i32)(area.right - area.left);
        *altitudo  = (i32)(area.bottom - area.top);
    }
}

/* quadrum fenestrae quod aream datam continet */
interior vacuum
_quadrum_ex_area (
    constans Fenestra* f,
                 RECT* area)
{
    (vacuum)AdjustWindowRectExForDpi(area,
        (DWORD)GetWindowLongW(f->ansa, GWL_STYLE), FALSE,
        (DWORD)GetWindowLongW(f->ansa, GWL_EXSTYLE),
        GetDpiForWindow(f->ansa));
}

interior b32
_monitorium_legere (
            HWND  ansa,
    MONITORINFO*  facta)
{
    HMONITOR monitorium;
       POINT origo;

    origo.x     = ZEPHYRUM;
    origo.y     = ZEPHYRUM;
    monitorium  = ansa
        ? MonitorFromWindow(ansa, MONITOR_DEFAULTTONEAREST)
        : MonitorFromPoint(origo, MONITOR_DEFAULTTOPRIMARY);
    memset(facta, ZEPHYRUM, magnitudo(MONITORINFO));
    facta->cbSize = (DWORD)magnitudo(MONITORINFO);
    redde GetMonitorInfoW(monitorium, facta) ? VERUM : FALSUM;
}

interior LONG
_altitudo_principalis (vacuum)
{
    MONITORINFO facta;

    redde _monitorium_legere(NIHIL, &facta)
        ? facta.rcMonitor.bottom : ZEPHYRUM;
}

/* sine hoc Windows fenestram ipsum extenderet et obscuraret; semel per
 * processum valet, iteratio innoxia */
interior vacuum
_dpi_conscium_facere (vacuum)
{
    (vacuum)SetProcessDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
}


/* Granum horologii systematis XV.VI ms est: exspectatio XVI ms
 * petita XXXI durabat, quadra XXXII per secundam (probatio_tempus
 * 2026-12-17). Semel per processum; systema in exitu restituit */
interior vacuum
_granum_minuere (vacuum)
{
    hic_manens b32 minutum = FALSUM;

    si (!minutum)
    {
        minutum = timeBeginPeriod(I) == TIMERR_NOERROR;
    }
}


/* ==================================================
 * Pictio
 * ================================================== */

interior vacuum
_pingere (
    constans Fenestra* f,
                  HDC  contextus)
{
    BITMAPINFO facta;
           i32 latitudo;
           i32 altitudo;
           i32 meta_latitudo;
           i32 meta_altitudo;

    _aream_legere(f, &latitudo, &altitudo);
    si (!f->pixela || f->tabula_latitudo == ZEPHYRUM)
    {
        (vacuum)PatBlt(contextus, ZEPHYRUM, ZEPHYRUM, (int)latitudo,
            (int)altitudo, BLACKNESS);
        redde;
    }
    windows_metam_computare(latitudo, altitudo, f->tabula_latitudo,
        f->tabula_altitudo, &meta_latitudo, &meta_altitudo);
    memset(&facta, ZEPHYRUM, magnitudo(facta));
    facta.bmiHeader.biSize         = (DWORD)magnitudo(BITMAPINFOHEADER);
    facta.bmiHeader.biWidth        = (LONG)f->tabula_latitudo;
    facta.bmiHeader.biHeight       = -(LONG)f->tabula_altitudo;
    facta.bmiHeader.biPlanes       = I;
    facta.bmiHeader.biBitCount     = XXXII;
    facta.bmiHeader.biCompression  = BI_RGB;
    (vacuum)SetStretchBltMode(contextus, COLORONCOLOR);
    (vacuum)StretchDIBits(contextus, ZEPHYRUM, ZEPHYRUM,
        (int)meta_latitudo, (int)meta_altitudo, ZEPHYRUM, ZEPHYRUM,
        (int)f->tabula_latitudo, (int)f->tabula_altitudo, f->pixela,
        &facta, DIB_RGB_COLORS, SRCCOPY);
    /* margines ultra multiplum integrum */
    si (meta_latitudo < latitudo)
    {
        (vacuum)PatBlt(contextus, (int)meta_latitudo, ZEPHYRUM,
            (int)(latitudo - meta_latitudo), (int)altitudo, BLACKNESS);
    }
    si (meta_altitudo < altitudo)
    {
        (vacuum)PatBlt(contextus, ZEPHYRUM, (int)meta_altitudo,
            (int)latitudo, (int)(altitudo - meta_altitudo), BLACKNESS);
    }
}


/* ==================================================
 * Nuntii
 * ================================================== */

/* punctum areae (pixela vera) -> pixela nostra */
interior vacuum
_positionem (
    constans Fenestra* f,
                  s32  x,
                  s32  y,
                  s32* x_ex,
                  s32* y_ex)
{
    i32 latitudo;
    i32 altitudo;
    i32 meta_latitudo;
    i32 meta_altitudo;

    si (f->tabula_latitudo == ZEPHYRUM)
    {
        /* nulla tabula adhuc: unitates */
        *x_ex = windows_pixelum(x, I, f->unitas);
        *y_ex = windows_pixelum(y, I, f->unitas);
        redde;
    }
    _aream_legere(f, &latitudo, &altitudo);
    windows_metam_computare(latitudo, altitudo, f->tabula_latitudo,
        f->tabula_altitudo, &meta_latitudo, &meta_altitudo);
    *x_ex = windows_pixelum(x, f->tabula_latitudo, meta_latitudo);
    *y_ex = windows_pixelum(y, f->tabula_altitudo, meta_altitudo);
}

interior vacuum
_murem_impellere (
           Fenestra* f,
    eventus_genus_t  genus,
       mus_botton_t  botton,
             LPARAM  parametrum)
{
    Eventus e;
         i8 status[WINDOWS_STATUS_MENSURA];

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus = genus;
    _positionem(f, (s32)(short)LOWORD(parametrum),
        (s32)(short)HIWORD(parametrum), &e.datum.mus.x, &e.datum.mus.y);
    _statum_legere(f, status);
    e.datum.mus.botton           = botton;
    e.datum.mus.modificantes     = windows_modificantes(status);
    e.datum.mus.indicator_genus  = EVENTUS_INDICATOR_MUS;
    e.datum.mus.pressio          = EVENTUS_PRESSIO_IGNOTA;
    _impellere(f, &e);
}

/* pressio murem capit, ut tractus extra fenestram perveniat; liberatio
 * ultima dimittit */
interior vacuum
_bottonem_tractare (
          Fenestra* f,
      mus_botton_t  botton,
               b32  depressus,
            WPARAM  bottones,
            LPARAM  parametrum)
{
    si (depressus)
    {
        (vacuum)SetCapture(f->ansa);
    }
    alioquin si ((bottones & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON
        | MK_XBUTTON1 | MK_XBUTTON2)) == ZEPHYRUM)
    {
        (vacuum)ReleaseCapture();
    }
    _murem_impellere(f, depressus ? EVENTUS_MUS_DEPRESSUS
        : EVENTUS_MUS_LIBERATUS, botton, parametrum);
}

interior vacuum
_rotulam_impellere (
    Fenestra* f,
         s32  delta,
         b32  lateralis,
      LPARAM  parametrum)
{
    Eventus e;
         i8 status[WINDOWS_STATUS_MENSURA];
      POINT punctum;
       UINT lineae = LINEAE_ORDINARIAE;
        f64 motus;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus    = EVENTUS_MUS_ROTULA;
    punctum.x  = (short)LOWORD(parametrum);   /* schirmi, non areae */
    punctum.y  = (short)HIWORD(parametrum);
    (vacuum)ScreenToClient(f->ansa, &punctum);
    _positionem(f, (s32)punctum.x, (s32)punctum.y, &e.datum.rotula.x,
        &e.datum.rotula.y);
    _statum_legere(f, status);
    e.datum.rotula.modificantes  = windows_modificantes(status);
    e.datum.rotula.genus         = EVENTUS_ROTULA_GRADATA;
    (vacuum)SystemParametersInfoW(lateralis ? SPI_GETWHEELSCROLLCHARS
        : SPI_GETWHEELSCROLLLINES, ZEPHYRUM, &lineae, ZEPHYRUM);
    si (lineae > LINEAE_MAXIMAE)
    {
        lineae = LINEAE_ORDINARIAE;
    }
    motus = (f64)delta * (f64)lineae / (f64)WHEEL_DELTA;
    si (lateralis)
    {
        /* Windows: dextrorsum positivum; vocabularium: contrarium */
        e.datum.rotula.dx = FENESTRA_GRADUS_ROTULAE
            * eventus_residuum_integrare(&f->residuum_x, -motus);
    }
    alioquin
    {
        e.datum.rotula.dy = FENESTRA_GRADUS_ROTULAE
            * eventus_residuum_integrare(&f->residuum_y, motus);
    }
    si (e.datum.rotula.dx != ZEPHYRUM || e.datum.rotula.dy != ZEPHYRUM)
    {
        _impellere(f, &e);
    }
}

interior vacuum
_clavem_impellere (
    Fenestra* f,
      WPARAM  clavis,
      LPARAM  parametrum,
         b32  depressa)
{
    Eventus e;
         i8 status[WINDOWS_STATUS_MENSURA];
         i8 nudus[WINDOWS_STATUS_MENSURA];
        i32 par;
        s32 crudus;
        s32 runa;

    si (windows_est_modificans((s32)clavis))
    {
        redde;   /* ut macOS: in modificantibus ceterorum apparet */
    }
    par        = (i32)((ULONG_PTR)parametrum & 0xFFFFFFFFu);
    crudus  = (s32)((par >> XVI) & 0xFFu);
    si (crudus == ZEPHYRUM)
    {
        /* claves programmatum aliorum saepe sine lustratione veniunt */
        par       |= _bitos_positionis((s32)clavis);
        crudus  = (s32)((par >> XVI) & 0xFFu);
    }
    _statum_legere(f, status);
    memset(nudus, ZEPHYRUM, magnitudo(nudus));
    nudus[VK_NUMLOCK]  = status[VK_NUMLOCK];
    runa               = _runam_quaerere((s32)clavis, crudus, nudus);
    si (runa < 0x20 || runa == 0x7F)
    {
        runa = ZEPHYRUM;   /* clavis nominata, non runa */
    }
    windows_clavem_implere(&e, (s32)clavis, par, depressa, status, runa,
        _runam_quaerere((s32)clavis, crudus, status));
    _impellere(f, &e);
}

interior vacuum
_textum_impellere (
    Fenestra* f,
      WPARAM  unitas)
{
     i8 octeti[WINDOWS_SCRIPTUM_MAXIMUM];
    i32 mensura;

    mensura = windows_scriptum((s32)(unitas & 0xFFFFu), &f->pendens,
        octeti);
    si (mensura > ZEPHYRUM)
    {
        (vacuum)eventus_caudae_textum_impellere(&f->cauda,
            fenestra_tempus_ms(), octeti, mensura,
            EVENTUS_ORIGO_SCRIPTA);
    }
}

/* monitorium alius densitatis: magnitudo in unitatibus servatur */
interior vacuum
_densitatem_mutare (
            Fenestra* f,
       constans RECT* suasum)
{
     i32 latitudo;
     i32 altitudo;
    RECT area;

    _aream_legere(f, &latitudo, &altitudo);
    latitudo   = latitudo / f->unitas;
    altitudo   = altitudo / f->unitas;
    f->unitas  = windows_unitas((i32)GetDpiForWindow(f->ansa));
    si (f->plena_visio)
    {
        redde;
    }
    area.left    = ZEPHYRUM;
    area.top     = ZEPHYRUM;
    area.right   = (LONG)(latitudo * f->unitas);
    area.bottom  = (LONG)(altitudo * f->unitas);
    _quadrum_ex_area(f, &area);
    (vacuum)SetWindowPos(f->ansa, NIHIL, suasum->left, suasum->top,
        area.right - area.left, area.bottom - area.top,
        SWP_NOZORDER | SWP_NOACTIVATE);
}

interior LRESULT CALLBACK
_procedura (
      HWND ansa,
      UINT nuntius,
    WPARAM w,
    LPARAM l)
{
       Fenestra* f;
    PAINTSTRUCT  pictura;

    si (nuntius == WM_NCCREATE)
    {
        f        = (Fenestra*)((CREATESTRUCTW*)l)->lpCreateParams;
        f->ansa  = ansa;
        (vacuum)SetWindowLongPtrW(ansa, GWLP_USERDATA, (LONG_PTR)f);
        redde DefWindowProcW(ansa, nuntius, w, l);
    }
    f = (Fenestra*)GetWindowLongPtrW(ansa, GWLP_USERDATA);
    si (!f)
    {
        redde DefWindowProcW(ansa, nuntius, w, l);
    }
    commutatio (nuntius)
    {
        casus WM_CLOSE:
            /* non statim claudere: programma decernit (ut macOS) */
            si (f->claudibilis)
            {
                f->debet_claudere = VERUM;
            }
            redde ZEPHYRUM;

        casus WM_PAINT:
            si (BeginPaint(ansa, &pictura))
            {
                _pingere(f, pictura.hdc);
                (vacuum)EndPaint(ansa, &pictura);
            }
            redde ZEPHYRUM;

        casus WM_ERASEBKGND:
            redde I;   /* _pingere totam aream implet */

        casus WM_SETFOCUS:
            _genus_impellere(f, EVENTUS_FOCUS);
            redde ZEPHYRUM;

        casus WM_KILLFOCUS:
            f->pendens = ZEPHYRUM;
            _genus_impellere(f, EVENTUS_DEFOCUS);
            redde ZEPHYRUM;

        casus WM_DPICHANGED:
            _densitatem_mutare(f, (constans RECT*)l);
            redde ZEPHYRUM;

        casus WM_KEYDOWN:
            _clavem_impellere(f, w, l, VERUM);
            redde ZEPHYRUM;

        casus WM_KEYUP:
            _clavem_impellere(f, w, l, FALSUM);
            redde ZEPHYRUM;

        /* Alt depresso: systema quoque videat (Alt+F4) */
        casus WM_SYSKEYDOWN:
            _clavem_impellere(f, w, l, VERUM);
            frange;

        casus WM_SYSKEYUP:
            _clavem_impellere(f, w, l, FALSUM);
            frange;

        casus WM_CHAR:
            _textum_impellere(f, w);
            redde ZEPHYRUM;

        casus WM_SYSCOMMAND:
            /* Alt solum aut F10 menu quaereret, quod nullum est, et
             * claves devoraret; Alt+Spatium (menu systematis) manet */
            si ((w & 0xFFF0u) == SC_KEYMENU && l != ' ')
            {
                redde ZEPHYRUM;
            }
            /* custos schirmi: Windows moderamen motum non sentit, et
             * custos inter ludendum incipit (Mystify machinam
             * graphicam suspendit, 2026-12-10). Fenestra activa sola
             * hoc accipit */
            si ((w & 0xFFF0u) == SC_SCREENSAVE)
            {
                redde ZEPHYRUM;
            }
            frange;

        casus WM_SETCURSOR:
            si (f->cursor_occultus && LOWORD(l) == HTCLIENT)
            {
                (vacuum)SetCursor(NIHIL);
                redde TRUE;
            }
            frange;

        casus WM_LBUTTONDOWN:
            _bottonem_tractare(f, MUS_SINISTER, VERUM, w, l);
            redde ZEPHYRUM;

        casus WM_LBUTTONUP:
            _bottonem_tractare(f, MUS_SINISTER, FALSUM, w, l);
            redde ZEPHYRUM;

        casus WM_RBUTTONDOWN:
            _bottonem_tractare(f, MUS_DEXTER, VERUM, w, l);
            redde ZEPHYRUM;

        casus WM_RBUTTONUP:
            _bottonem_tractare(f, MUS_DEXTER, FALSUM, w, l);
            redde ZEPHYRUM;

        casus WM_MBUTTONDOWN:
            _bottonem_tractare(f, MUS_MEDIUS, VERUM, w, l);
            redde ZEPHYRUM;

        casus WM_MBUTTONUP:
            _bottonem_tractare(f, MUS_MEDIUS, FALSUM, w, l);
            redde ZEPHYRUM;

        casus WM_MOUSEMOVE:
            _murem_impellere(f, EVENTUS_MUS_MOTUS,
                (w & MK_LBUTTON) ? MUS_SINISTER
                    : (w & MK_RBUTTON) ? MUS_DEXTER
                    : (w & MK_MBUTTON) ? MUS_MEDIUS
                    : (mus_botton_t)ZEPHYRUM, l);
            redde ZEPHYRUM;

        casus WM_MOUSEWHEEL:
            _rotulam_impellere(f, (s32)GET_WHEEL_DELTA_WPARAM(w),
                FALSUM, l);
            redde ZEPHYRUM;

        casus WM_MOUSEHWHEEL:
            _rotulam_impellere(f, (s32)GET_WHEEL_DELTA_WPARAM(w),
                VERUM, l);
            redde ZEPHYRUM;

        ordinarius:
            frange;
    }
    redde DefWindowProcW(ansa, nuntius, w, l);
}


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

interior b32
_classem_parare (vacuum)
{
    hic_manens b32 parata = FALSUM;
        WNDCLASSEXW classis;

    si (parata)
    {
        redde VERUM;
    }
    memset(&classis, ZEPHYRUM, magnitudo(classis));
    classis.cbSize         = (UINT)magnitudo(classis);
    classis.style          = CS_HREDRAW | CS_VREDRAW;
    classis.lpfnWndProc    = _procedura;
    classis.hInstance      = GetModuleHandleW(NIHIL);
    classis.hCursor        = LoadCursorW(NIHIL, (LPCWSTR)IDC_ARROW);
    classis.lpszClassName  = CLASSIS;
    parata = RegisterClassExW(&classis) != ZEPHYRUM;
    redde parata;
}

interior vacuum
_titulum_vertere (
    constans character* titulus,
               wchar_t* latus)
{
    latus[ZEPHYRUM] = ZEPHYRUM;
    si (titulus)
    {
        (vacuum)MultiByteToWideChar(CP_UTF8, ZEPHYRUM, titulus, -I,
            latus, TITULUS_MAXIMUS);
        latus[TITULUS_MAXIMUS - I] = ZEPHYRUM;
    }
}

interior DWORD
_stylum_computare (
    i32 vexilla)
{
    DWORD stylus = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU
                 | WS_CLIPCHILDREN;

    si (vexilla & FENESTRA_MUTABILIS)
    {
        stylus |= WS_THICKFRAME;
    }
    si (vexilla & FENESTRA_MINUIBILIS)
    {
        stylus |= WS_MINIMIZEBOX;
    }
    si (vexilla & FENESTRA_MAXIMIZABILIS)
    {
        stylus |= WS_MAXIMIZEBOX;
    }
    redde stylus;
}

Fenestra*
fenestra_creare (
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio)
{
    Fenestra* f;
     wchar_t  titulus[TITULUS_MAXIMUS];
        RECT  area;

    si (!piscina || !configuratio)
    {
        redde NIHIL;
    }
    _dpi_conscium_facere();
    _granum_minuere();
    si (!_classem_parare())
    {
        redde NIHIL;
    }
    f = (Fenestra*)piscina_allocare_ordinatum(piscina,
        magnitudo(Fenestra), VIII);
    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(Fenestra));
    f->piscina      = piscina;
    f->unitas       = I;
    f->retro        = (configuratio->vexilla & FENESTRA_RETRO)
                    ? VERUM : FALSUM;
    f->claudibilis  = (configuratio->vexilla & FENESTRA_CLAUDIBILIS)
                    ? VERUM : FALSUM;
    eventus_caudam_initiare(&f->cauda);
    _facultates_impellere(f);

    _titulum_vertere(configuratio->titulus, titulus);
    (vacuum)CreateWindowExW(ZEPHYRUM, CLASSIS, titulus,
        _stylum_computare(configuratio->vexilla), CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NIHIL, NIHIL,
        GetModuleHandleW(NIHIL), f);
    si (!f->ansa)
    {
        redde NIHIL;
    }
    si (!f->claudibilis)
    {
        (vacuum)EnableMenuItem(GetSystemMenu(f->ansa, FALSE), SC_CLOSE,
            MF_BYCOMMAND | MF_GRAYED);
    }

    /* densitas nunc nota est: area petita in pixelis veris. Origo
     * petita infra sinistra CONTENTI est */
    f->unitas    = windows_unitas((i32)GetDpiForWindow(f->ansa));
    area.left    = (LONG)((s32)configuratio->x * (s32)f->unitas);
    area.right   = area.left
                 + (LONG)(configuratio->latitudo * f->unitas);
    area.bottom  = _altitudo_principalis()
                 - (LONG)((s32)configuratio->y * (s32)f->unitas);
    area.top     = area.bottom
                 - (LONG)(configuratio->altitudo * f->unitas);
    _quadrum_ex_area(f, &area);
    (vacuum)SetWindowPos(f->ansa, NIHIL, area.left, area.top,
        area.right - area.left, area.bottom - area.top,
        SWP_NOZORDER | SWP_NOACTIVATE);

    si (configuratio->vexilla & FENESTRA_CENTRATA)
    {
        fenestra_centrare(f);
    }
    si (configuratio->vexilla & FENESTRA_PLENA_VISIO)
    {
        fenestra_commutare_plenam_visionem(f);
    }
    si (!(configuratio->vexilla & FENESTRA_OCCULTA))
    {
        fenestra_monstrare(f);
    }
    redde f;
}

vacuum
fenestra_destruere (
    Fenestra* fenestra)
{
    si (!fenestra || !fenestra->ansa)
    {
        redde;
    }
    /* nuntii destructionis caudam non iam tangant */
    (vacuum)SetWindowLongPtrW(fenestra->ansa, GWLP_USERDATA, ZEPHYRUM);
    (vacuum)DestroyWindow(fenestra->ansa);
    fenestra->ansa = NIHIL;
}


/* ==================================================
 * Gestio Eventuum
 * ================================================== */

b32
fenestra_debet_claudere (
    constans Fenestra* fenestra)
{
    redde fenestra ? fenestra->debet_claudere : VERUM;
}

interior b32
_nuntios_exhaurire (vacuum)
{
    MSG nuntius;
    b32 exeundum = FALSUM;

    dum (PeekMessageW(&nuntius, NIHIL, ZEPHYRUM, ZEPHYRUM, PM_REMOVE))
    {
        si (nuntius.message == WM_QUIT)
        {
            exeundum = VERUM;
            perge;
        }
        (vacuum)TranslateMessage(&nuntius);
        (vacuum)DispatchMessageW(&nuntius);
    }
    redde exeundum;
}

vacuum
fenestra_perscrutari_eventus (
    Fenestra* fenestra)
{
    Eventus e;
        i32 latitudo;
        i32 altitudo;

    si (!fenestra)
    {
        redde;
    }
    eventus_cauda_lectio_incipit(&fenestra->cauda);
    si (_nuntios_exhaurire())
    {
        fenestra->debet_claudere = VERUM;
    }
    si (fenestra->debet_claudere)
    {
        _genus_impellere(fenestra, EVENTUS_CLAUDERE);
    }
    /* minuta: area ZEPHYRUM, magnitudo prior manet */
    fenestra_obtinere_magnitudinem(fenestra, &latitudo, &altitudo);
    si (   latitudo > ZEPHYRUM && altitudo > ZEPHYRUM
        && (latitudo != fenestra->latitudo_nuntiata
            || altitudo != fenestra->altitudo_nuntiata))
    {
        memset(&e, ZEPHYRUM, magnitudo(Eventus));
        e.genus   = EVENTUS_MUTARE_MAGNITUDINEM;
        e.tempus  = fenestra_tempus_ms();
        e.datum.mutare_magnitudinem.latitudo  = latitudo;
        e.datum.mutare_magnitudinem.altitudo  = altitudo;
        _impellere(fenestra, &e);
        fenestra->latitudo_nuntiata  = latitudo;
        fenestra->altitudo_nuntiata  = altitudo;
    }
}

vacuum
fenestra_expectare_eventus (
    Fenestra* fenestra,
        Mora  ms_maximae)
{
    DWORD mora;

    mora = ms_maximae < ZEPHYRUM ? ZEPHYRUM
         : ms_maximae > (Mora)0x7FFFFFFF ? 0x7FFFFFFFu
         : (DWORD)ms_maximae;
    /* INPUTAVAILABLE: nuntii iam visi, nondum lecti, quoque excitant */
    (vacuum)MsgWaitForMultipleObjectsEx(ZEPHYRUM, NIHIL, mora,
        QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    si (!fenestra)
    {
        (vacuum)_nuntios_exhaurire();
        redde;
    }
    fenestra_perscrutari_eventus(fenestra);
}

/* Fossae nondum: indicem vacuum accipit, ceteros recusat - ansa ludi
 * tunc omni XVI ms expergiscitur (ludus_fenestra.c) */
b32
fenestra_fossas_ponere (
    constans FenestraFossa* fossae,
                       i32  numerus)
{
    (vacuum)fossae;
    redde numerus == ZEPHYRUM;
}

b32
fenestra_obtinere_eventus (
    Fenestra* fenestra,
     Eventus* eventus)
{
    si (!fenestra || !eventus)
    {
        redde FALSUM;
    }
    redde eventus_caudae_extrahere(&fenestra->cauda, eventus);
}


/* ==================================================
 * Proprietates
 * ================================================== */

vacuum
fenestra_ponere_titulum (
              Fenestra* fenestra,
    constans character* titulus)
{
    wchar_t latus[TITULUS_MAXIMUS];

    si (!fenestra || !titulus)
    {
        redde;
    }
    _titulum_vertere(titulus, latus);
    (vacuum)SetWindowTextW(fenestra->ansa, latus);
}

vacuum
fenestra_obtinere_magnitudinem (
    constans Fenestra* fenestra,
                  i32* latitudo,
                  i32* altitudo)
{
    i32 l;
    i32 a;

    si (!fenestra)
    {
        redde;
    }
    _aream_legere(fenestra, &l, &a);
    si (latitudo)
    {
        *latitudo = l / fenestra->unitas;
    }
    si (altitudo)
    {
        *altitudo = a / fenestra->unitas;
    }
}

vacuum
fenestra_ponere_magnitudinem (
    Fenestra* fenestra,
         i32  latitudo,
         i32  altitudo)
{
    RECT area;

    si (!fenestra)
    {
        redde;
    }
    area.left    = ZEPHYRUM;
    area.top     = ZEPHYRUM;
    area.right   = (LONG)(latitudo * fenestra->unitas);
    area.bottom  = (LONG)(altitudo * fenestra->unitas);
    _quadrum_ex_area(fenestra, &area);
    (vacuum)SetWindowPos(fenestra->ansa, NIHIL, ZEPHYRUM, ZEPHYRUM,
        area.right - area.left, area.bottom - area.top,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

/* quadri totius (cum titulo), origo infra sinistra: ut macOS */
vacuum
fenestra_obtinere_positum (
    constans Fenestra* fenestra,
                  i32* x,
                  i32* y)
{
    RECT quadrum;

    si (!fenestra || !GetWindowRect(fenestra->ansa, &quadrum))
    {
        redde;
    }
    si (x)
    {
        *x = (i32)((s32)quadrum.left / (s32)fenestra->unitas);
    }
    si (y)
    {
        *y = (i32)((s32)(_altitudo_principalis() - quadrum.bottom)
            / (s32)fenestra->unitas);
    }
}

vacuum
fenestra_ponere_positum (
    Fenestra* fenestra,
         i32  x,
         i32  y)
{
    RECT quadrum;

    si (!fenestra || !GetWindowRect(fenestra->ansa, &quadrum))
    {
        redde;
    }
    (vacuum)SetWindowPos(fenestra->ansa, NIHIL,
        (int)((s32)x * (s32)fenestra->unitas),
        (int)(_altitudo_principalis()
            - (LONG)((s32)y * (s32)fenestra->unitas)
            - (quadrum.bottom - quadrum.top)),
        ZEPHYRUM, ZEPHYRUM,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}


/* ==================================================
 * Status
 * ================================================== */

vacuum
fenestra_monstrare (
    Fenestra* fenestra)
{
    si (!fenestra)
    {
        redde;
    }
    (vacuum)ShowWindow(fenestra->ansa, fenestra->retro
        ? SW_SHOWNOACTIVATE : SW_SHOW);
    (vacuum)UpdateWindow(fenestra->ansa);
}

vacuum
fenestra_celare (
    Fenestra* fenestra)
{
    si (fenestra)
    {
        (vacuum)ShowWindow(fenestra->ansa, SW_HIDE);
    }
}

vacuum
fenestra_focus (
    Fenestra* fenestra)
{
    si (fenestra && !fenestra->retro)
    {
        (vacuum)SetForegroundWindow(fenestra->ansa);
    }
}

b32
fenestra_est_visibilis (
    constans Fenestra* fenestra)
{
    redde fenestra && IsWindowVisible(fenestra->ansa)
        && !IsIconic(fenestra->ansa);
}

b32
fenestra_habet_focus (
    constans Fenestra* fenestra)
{
    redde fenestra && GetForegroundWindow() == fenestra->ansa;
}

vacuum
fenestra_centrare (
    Fenestra* fenestra)
{
    MONITORINFO facta;
           RECT quadrum;

    si (   !fenestra || !_monitorium_legere(fenestra->ansa, &facta)
        || !GetWindowRect(fenestra->ansa, &quadrum))
    {
        redde;
    }
    (vacuum)SetWindowPos(fenestra->ansa, NIHIL,
        (facta.rcWork.left + facta.rcWork.right
            - (quadrum.right - quadrum.left)) / II,
        (facta.rcWork.top + facta.rcWork.bottom
            - (quadrum.bottom - quadrum.top)) / II,
        ZEPHYRUM, ZEPHYRUM,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

/* ut 'zoom' macOS: maximizata restituitur */
vacuum
fenestra_maximizare (
    Fenestra* fenestra)
{
    si (fenestra)
    {
        (vacuum)ShowWindow(fenestra->ansa, IsZoomed(fenestra->ansa)
            ? SW_RESTORE : SW_MAXIMIZE);
    }
}

b32
fenestra_spatium_utile (
    i32* x,
    i32* y,
    i32* latitudo,
    i32* altitudo)
{
    MONITORINFO facta;
           RECT margo;
            s32 unitas;

    si (!x || !y || !latitudo || !altitudo)
    {
        redde FALSUM;
    }
    _dpi_conscium_facere();
    si (!_monitorium_legere(NIHIL, &facta))
    {
        redde FALSUM;
    }
    unitas        = (s32)windows_unitas((i32)GetDpiForSystem());
    margo.left    = ZEPHYRUM;
    margo.top     = ZEPHYRUM;
    margo.right   = ZEPHYRUM;
    margo.bottom  = ZEPHYRUM;
    (vacuum)AdjustWindowRectExForDpi(&margo,
        _stylum_computare(FENESTRA_ORDINARIA), FALSE, ZEPHYRUM,
        GetDpiForSystem());
    /* margo.left et margo.top negativa sunt */
    *x         = (i32)((s32)(facta.rcWork.left - margo.left) / unitas);
    *y         = (i32)((s32)(facta.rcMonitor.bottom
                     - facta.rcWork.bottom + margo.bottom) / unitas);
    *latitudo  = (i32)((s32)(facta.rcWork.right - facta.rcWork.left
                     - (margo.right - margo.left)) / unitas);
    *altitudo  = (i32)((s32)(facta.rcWork.bottom - facta.rcWork.top
                     - (margo.bottom - margo.top)) / unitas);
    redde *latitudo > ZEPHYRUM && *altitudo > ZEPHYRUM;
}

b32
fenestra_spatium_schirmi (
    i32* latitudo,
    i32* altitudo)
{
    MONITORINFO facta;
            s32 unitas;

    si (!latitudo || !altitudo)
    {
        redde FALSUM;
    }
    _dpi_conscium_facere();
    si (!_monitorium_legere(NIHIL, &facta))
    {
        redde FALSUM;
    }
    unitas     = (s32)windows_unitas((i32)GetDpiForSystem());
    *latitudo  = (i32)((s32)(facta.rcMonitor.right
                     - facta.rcMonitor.left) / unitas);
    *altitudo  = (i32)((s32)(facta.rcMonitor.bottom
                     - facta.rcMonitor.top) / unitas);
    redde *latitudo > ZEPHYRUM && *altitudo > ZEPHYRUM;
}

vacuum
fenestra_minuere (
    Fenestra* fenestra)
{
    si (fenestra)
    {
        (vacuum)ShowWindow(fenestra->ansa, SW_MINIMIZE);
    }
}

vacuum
fenestra_restituere (
    Fenestra* fenestra)
{
    si (fenestra)
    {
        (vacuum)ShowWindow(fenestra->ansa, fenestra->retro
            ? SW_SHOWNOACTIVATE : SW_RESTORE);
    }
}

/* Plena visio: fenestra sine margine super totum monitorium - modus
 * schirmi non mutatur, Alt+Tab valet (spec III.3) */
vacuum
fenestra_commutare_plenam_visionem (
    Fenestra* fenestra)
{
    MONITORINFO facta;

    si (!fenestra)
    {
        redde;
    }
    si (fenestra->plena_visio)
    {
        (vacuum)SetWindowLongW(fenestra->ansa, GWL_STYLE,
            fenestra->stylus
                | (GetWindowLongW(fenestra->ansa, GWL_STYLE)
                    & WS_VISIBLE));
        (vacuum)SetWindowPlacement(fenestra->ansa, &fenestra->locus);
        (vacuum)SetWindowPos(fenestra->ansa, NIHIL, ZEPHYRUM, ZEPHYRUM,
            ZEPHYRUM, ZEPHYRUM, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER
                | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        fenestra->plena_visio = FALSUM;
        fenestra_ostendere_cursorem(fenestra);
        redde;
    }
    fenestra->locus.length = (UINT)magnitudo(WINDOWPLACEMENT);
    si (   !GetWindowPlacement(fenestra->ansa, &fenestra->locus)
        || !_monitorium_legere(fenestra->ansa, &facta))
    {
        redde;
    }
    fenestra->stylus = GetWindowLongW(fenestra->ansa, GWL_STYLE);
    (vacuum)SetWindowLongW(fenestra->ansa, GWL_STYLE,
        (fenestra->stylus & ~(LONG)(WS_CAPTION | WS_THICKFRAME
            | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX))
        | (LONG)WS_POPUP);
    fenestra->plena_visio = VERUM;
    (vacuum)SetWindowPos(fenestra->ansa, HWND_TOP,
        facta.rcMonitor.left, facta.rcMonitor.top,
        facta.rcMonitor.right - facta.rcMonitor.left,
        facta.rcMonitor.bottom - facta.rcMonitor.top,
        SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

b32
fenestra_est_plena_visio (
    constans Fenestra* fenestra)
{
    redde fenestra ? fenestra->plena_visio : FALSUM;
}

/* cursor per WM_SETCURSOR regitur, non per numerum ShowCursor: numerus
 * auctus cursorem PERPETUO celaret (vitium macOS 2026-07-23) */
vacuum
fenestra_occultare_cursorem (
    Fenestra* fenestra)
{
    si (fenestra && !fenestra->cursor_occultus)
    {
        fenestra->cursor_occultus = VERUM;
        si (fenestra_habet_focus(fenestra))
        {
            (vacuum)SetCursor(NIHIL);
        }
    }
}

vacuum
fenestra_ostendere_cursorem (
    Fenestra* fenestra)
{
    si (fenestra && fenestra->cursor_occultus)
    {
        fenestra->cursor_occultus = FALSUM;
        (vacuum)SetCursor(LoadCursorW(NIHIL, (LPCWSTR)IDC_ARROW));
    }
}

/* HWND */
vacuum*
fenestra_obtinere_tractationem_nativam (
    Fenestra* fenestra)
{
    redde fenestra ? (vacuum*)fenestra->ansa : NIHIL;
}

/* HWND: biti imi XXXII sufficiunt (Windows ipse hoc promittit) */
i32
fenestra_numerus_nativus (
    Fenestra* fenestra)
{
    redde fenestra ? (i32)HandleToULong(fenestra->ansa) : ZEPHYRUM;
}


/* ==================================================
 * Agitatio: claves et mus immissi
 * ==================================================
 * Nuntii per SendMessage in _proceduram ipsam eunt, ergo versio eadem
 * est ac pro manu hominis; status claviaturae fictus datur, quia
 * SendMessage verum non mutat. Focus non requiritur. */

interior vacuum
_statum_fingere (
    i32  modi,
     i8* status)
{
    memset(status, ZEPHYRUM, WINDOWS_STATUS_MENSURA);
    si (modi & MOD_SHIFT)
    {
        status[VK_SHIFT]   = 0x80;
        status[VK_LSHIFT]  = 0x80;
    }
    si (modi & MOD_IMPERIUM)
    {
        status[VK_CONTROL]   = 0x80;
        status[VK_LCONTROL]  = 0x80;
    }
    si (modi & MOD_ALT)
    {
        status[VK_MENU]   = 0x80;
        status[VK_LMENU]  = 0x80;
    }
    si (modi & MOD_SUPER)
    {
        status[VK_LWIN] = 0x80;
    }
}

/* codices macOS hic nihil significant: per nomen immittendum
 * (fenestra_claviarius) */
b32
fenestra_clavem_immittere (
              Fenestra* fenestra,
                   i32  codex,
                   i32  modificatores,
    constans character* characteres,
                   b32  depressa)
{
    (vacuum)fenestra;
    (vacuum)codex;
    (vacuum)modificatores;
    (vacuum)characteres;
    (vacuum)depressa;
    redde FALSUM;
}

vacuum
fenestra_clavem_capere (
    Fenestra* fenestra)
{
    si (!fenestra)
    {
        redde;
    }
    (vacuum)ShowWindow(fenestra->ansa, SW_SHOW);
    (vacuum)SetForegroundWindow(fenestra->ansa);
}

nomen structura {
    constans character* titulus;
                   s32  virtualis;
} ClavisNominata;

hic_manens constans ClavisNominata CLAVES[] = {
    { "Enter", VK_RETURN }, { "Tab", VK_TAB }, { "Escape", VK_ESCAPE },
    { "Space", VK_SPACE }, { "Backspace", VK_BACK },
    { "Delete", VK_DELETE }, { "ArrowUp", VK_UP },
    { "ArrowDown", VK_DOWN }, { "ArrowLeft", VK_LEFT },
    { "ArrowRight", VK_RIGHT }, { "Home", VK_HOME }, { "End", VK_END },
    { "PageUp", VK_PRIOR }, { "PageDown", VK_NEXT },
    { "F1", VK_F1 }, { "F2", VK_F2 }, { "F3", VK_F3 }, { "F4", VK_F4 },
    { "F5", VK_F5 }, { "F6", VK_F6 }, { "F7", VK_F7 }, { "F8", VK_F8 },
    { "F9", VK_F9 }, { "F10", VK_F10 }, { "F11", VK_F11 },
    { "F12", VK_F12 }
};

#define CLAVES_NUMERUS ((i32)(magnitudo(CLAVES) / magnitudo(CLAVES[0])))

nomen structura {
    constans character* praefixum;
                   i32  modus;
} PraefixumModi;

hic_manens constans PraefixumModi PRAEFIXA[] = {
    { "Cmd+", MOD_SUPER }, { "Ctrl+", MOD_IMPERIUM },
    { "Shift+", MOD_SHIFT }, { "Alt+", MOD_ALT }, { "Opt+", MOD_ALT }
};

#define PRAEFIXA_NUMERUS \
    ((i32)(magnitudo(PRAEFIXA) / magnitudo(PRAEFIXA[0])))

interior i32
_modificantes_legere (
    constans character** p)
{
    i32 modi = ZEPHYRUM;
    i32 k    = ZEPHYRUM;

    dum (k < PRAEFIXA_NUMERUS)
    {
        memoriae_index mensura = strlen(PRAEFIXA[k].praefixum);

        si (strncmp(*p, PRAEFIXA[k].praefixum, mensura) == ZEPHYRUM)
        {
            modi  |= PRAEFIXA[k].modus;
            *p    += mensura;
            k      = ZEPHYRUM;
            perge;
        }
        k++;
    }
    redde modi;
}

/* clavis virtualis ex nomine; ZEPHYRUM = ignotum */
interior s32
_virtualem_quaerere (
    constans character* p,
                   i32* modi)
{
    i32 k;

    si (p[ZEPHYRUM] != '\0' && p[I] == '\0')
    {
        si (p[ZEPHYRUM] >= 'A' && p[ZEPHYRUM] <= 'Z')
        {
            *modi |= MOD_SHIFT;   /* ut in claviatura vera */
            redde (s32)p[ZEPHYRUM];
        }
        si (p[ZEPHYRUM] >= 'a' && p[ZEPHYRUM] <= 'z')
        {
            redde (s32)p[ZEPHYRUM] - ('a' - 'A');
        }
        si (p[ZEPHYRUM] >= '0' && p[ZEPHYRUM] <= '9')
        {
            redde (s32)p[ZEPHYRUM];
        }
    }
    per (k = ZEPHYRUM; k < CLAVES_NUMERUS; k++)
    {
        si (strcmp(p, CLAVES[k].titulus) == ZEPHYRUM)
        {
            redde CLAVES[k].virtualis;
        }
    }
    redde ZEPHYRUM;
}

b32
fenestra_claviarius (
                vacuum* datum,
    constans character* clavis)
{
              Fenestra* f = (Fenestra*)datum;
    constans character* p = clavis;
                    i8  status[WINDOWS_STATUS_MENSURA];
                   i32  modi;
                   s32  virtualis;
                   s32  producta;
                   i32  positio;
                LPARAM  parametrum;

    si (!f || !clavis)
    {
        redde FALSUM;
    }
    modi       = _modificantes_legere(&p);
    virtualis  = _virtualem_quaerere(p, &modi);
    si (virtualis == ZEPHYRUM)
    {
        redde FALSUM;   /* RECUSATIO, non ictus mutus */
    }
    positio     = _bitos_positionis(virtualis);
    parametrum  = (LPARAM)(1u | positio);
    _statum_fingere(modi, status);
    f->status_fictus = status;
    (vacuum)SendMessageW(f->ansa, WM_KEYDOWN, (WPARAM)virtualis,
        parametrum);
    /* quod TranslateMessage pro clave vera facit */
    producta = _runam_quaerere(virtualis,
        (s32)((positio >> XVI) & 0xFFu), status);
    si (   producta > ZEPHYRUM && producta < 0x10000
        && (modi & (MOD_ALT | MOD_SUPER)) == ZEPHYRUM)
    {
        (vacuum)SendMessageW(f->ansa, WM_CHAR, (WPARAM)producta,
            parametrum);
    }
    (vacuum)SendMessageW(f->ansa, WM_KEYUP, (WPARAM)virtualis,
        parametrum | (LPARAM)0xC0000000u);
    f->status_fictus = NIHIL;
    redde VERUM;
}

/* x, y in unitatibus fenestrae, origo SUMMA sinistra */
b32
fenestra_murem_immittere (
            Fenestra* fenestra,
    FenestraMusGenus  genus,
                 i32  x,
                 i32  y,
                 i32  modificatores)
{
        i8 status[WINDOWS_STATUS_MENSURA];
      UINT nuntius;
    WPARAM bottones = ZEPHYRUM;

    si (!fenestra)
    {
        redde FALSUM;
    }
    commutatio (genus)
    {
        casus FENESTRA_MUS_MOTUS:
            nuntius = WM_MOUSEMOVE;
            frange;
        casus FENESTRA_MUS_DEPRESSIO:
            nuntius   = WM_LBUTTONDOWN;
            bottones  = MK_LBUTTON;
            frange;
        casus FENESTRA_MUS_TRACTUS:
            nuntius   = WM_MOUSEMOVE;
            bottones  = MK_LBUTTON;
            frange;
        casus FENESTRA_MUS_LIBERATIO:
            nuntius = WM_LBUTTONUP;
            frange;
        casus FENESTRA_MUS_DEPRESSIO_DEXTRA:
            nuntius   = WM_RBUTTONDOWN;
            bottones  = MK_RBUTTON;
            frange;
        casus FENESTRA_MUS_LIBERATIO_DEXTRA:
            nuntius = WM_RBUTTONUP;
            frange;
        ordinarius:
            redde FALSUM;
    }
    _statum_fingere(modificatores, status);
    fenestra->status_fictus = status;
    (vacuum)SendMessageW(fenestra->ansa, nuntius, bottones,
        MAKELPARAM(x * fenestra->unitas, y * fenestra->unitas));
    fenestra->status_fictus = NIHIL;
    redde VERUM;
}

b32
fenestra_musarius (
                vacuum* datum,
    constans character* genus,
                   i32  x,
                   i32  y)
{
    interior constans character* constans TITULI[] = {
        "motus", "depressio", "tractus", "liberatio",
        "depressio-dextra", "liberatio-dextra"
    };
    i32 k;

    si (!datum || !genus)
    {
        redde FALSUM;
    }
    /* ordo = FenestraMusGenus */
    per (k = ZEPHYRUM; k < (i32)(magnitudo(TITULI)
             / magnitudo(TITULI[0])); k++)
    {
        si (strcmp(genus, TITULI[k]) == ZEPHYRUM)
        {
            redde fenestra_murem_immittere((Fenestra*)datum,
                (FenestraMusGenus)k, x, y, ZEPHYRUM);
        }
    }
    redde FALSUM;
}

b32
fenestra_magnitudinator (
    vacuum* datum,
       i32  latitudo,
       i32  altitudo,
       i32* latitudo_facta,
       i32* altitudo_facta)
{
    Fenestra* fenestra = (Fenestra*)datum;

    si (!fenestra || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    fenestra_ponere_magnitudinem(fenestra, latitudo, altitudo);
    /* rursus legere: systema minimas suas imponit */
    fenestra_obtinere_magnitudinem(fenestra, latitudo_facta,
        altitudo_facta);
    redde VERUM;
}

/* menu applicationis in Windows non est (spec III.7) */
b32
fenestra_menu_addere (
               Fenestra* fenestra,
     constans character* titulus,
     constans character* clavis,
                    i32  signum)
{
    (vacuum)fenestra;
    (vacuum)titulus;
    (vacuum)clavis;
    (vacuum)signum;
    redde FALSUM;
}


/* ==================================================
 * Tabula pixelorum
 * ================================================== */

TabulaPixelorum*
fenestra_creare_tabulam_pixelorum (
     Piscina* piscina,
    Fenestra* fenestra,
         i32  altitudo_fixa)
{
    TabulaPixelorum* tabula;

    si (!piscina || !fenestra || altitudo_fixa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    tabula = (TabulaPixelorum*)piscina_allocare_ordinatum(piscina,
        magnitudo(TabulaPixelorum), VIII);
    si (!tabula)
    {
        redde NIHIL;
    }
    fenestra_obtinere_magnitudinem(fenestra, &tabula->fenestra_latitudo,
        &tabula->fenestra_altitudo);
    si (   tabula->fenestra_latitudo == ZEPHYRUM
        || tabula->fenestra_altitudo == ZEPHYRUM)
    {
        redde NIHIL;
    }
    tabula->altitudo   = altitudo_fixa;
    tabula->scala      = (f32)tabula->fenestra_altitudo
                       / (f32)altitudo_fixa;
    tabula->latitudo   = (i32)((f32)tabula->fenestra_latitudo
                       / tabula->scala);
    tabula->capacitas  = tabula->latitudo * tabula->altitudo;
    tabula->pixela     = (i32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)tabula->capacitas * magnitudo(i32), VIII);
    redde tabula->pixela ? tabula : NIHIL;
}

vacuum
fenestra_praesentare_pixela (
           Fenestra* fenestra,
    TabulaPixelorum* tabula)
{
    i32 opus;
    HDC contextus;

    si (!fenestra || !tabula || !tabula->pixela)
    {
        redde;
    }
    opus = tabula->latitudo * tabula->altitudo;
    si (opus > fenestra->capacitas)
    {
        /* dimidio amplior: fenestra dum crescit non omni gradu
         * piscinam consumit */
         i32  ampla = opus + opus / II;
         i32* nova  = (i32*)piscina_allocare_ordinatum(
            fenestra->piscina,
            (memoriae_index)ampla * magnitudo(i32), VIII);

        si (!nova)
        {
            redde;
        }
        fenestra->pixela     = nova;
        fenestra->capacitas  = ampla;
    }
    windows_pixela_vertere(tabula->pixela, fenestra->pixela, opus);
    fenestra->tabula_latitudo  = tabula->latitudo;
    fenestra->tabula_altitudo  = tabula->altitudo;
    contextus                  = GetDC(fenestra->ansa);
    si (contextus)
    {
        _pingere(fenestra, contextus);
        (vacuum)ReleaseDC(fenestra->ansa, contextus);
    }
}

vacuum
fenestra_nuntium_monstrare (
    constans character* titulus,
    constans character* textus)
{
    (vacuum)MessageBoxA(NIHIL, textus ? textus : "",
        titulus ? titulus : "", MB_OK | MB_ICONINFORMATION
        | MB_SETFOREGROUND | MB_TASKMODAL);
}

#else

/* extra Windows: unitas translationis non vacua (C89 6.7) */
nomen integer fenestra_windows_vacuum;

#endif /* _WIN32 */
