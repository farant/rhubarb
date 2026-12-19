/* probatio_fenestra_windows.c - fenestra vera in Windows
 * (lib/fenestra_windows.c). Extra probationes/ sedet, ne scripta
 * ceterorum systematum eam legant; tools/windows/probationes.sh eam
 * invenit. Fenestrae RETRO aperiuntur: brevissime apparent, focum non
 * rapiunt. Pixela ex fenestra ipsa releguntur (GetPixel). */
#ifdef _WIN32
#include "../../../lib/systema_windows.h"   /* ANTE latina.h */
#undef RGB
#undef MOD_ALT
#undef MOD_SHIFT
#endif
#include "latina.h"
#include "piscina.h"
#include "fenestra.h"
#include "clavis_brevitatis.h"
#include "windows_nuntii.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32

#define LATITUDO  DC
#define ALTITUDO  CD

#define RUBER     0xFF0000FFu   /* RGBA: R octetus primus */
#define VIRIDIS   0xFF00FF00u
#define CAERULEUS 0xFFFF0000u

interior Fenestra*
_aperire (
    CredoContextus* c,
               i32  vexilla)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "probatio \xC3\xA9";
    configuratio.x         = C;
    configuratio.y         = C;
    configuratio.latitudo  = LATITUDO;
    configuratio.altitudo  = ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_RETRO
                           | vexilla;
    redde fenestra_creare(c->piscina, &configuratio);
}

interior HWND
_ansam (
    Fenestra* f)
{
    redde (HWND)fenestra_obtinere_tractationem_nativam(f);
}

interior i32
_unitatem (
    Fenestra* f)
{
    redde windows_unitas((i32)GetDpiForWindow(_ansam(f)));
}

/* eventum proximum generis dati; cetera praetermittuntur */
interior b32
_quaerere (
           Fenestra* f,
    eventus_genus_t  genus,
            Eventus* e)
{
    dum (fenestra_obtinere_eventus(f, e))
    {
        si (e->genus == genus)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_exhaurire (
    Fenestra* f)
{
    Eventus e;

    dum (fenestra_obtinere_eventus(f, &e))
    {
    }
}

/* pixelum verum areae ut RGBA nostrum */
interior i32
_pixelum (
    Fenestra* f,
         int  x,
         int  y)
{
         HDC contextus  = GetDC(_ansam(f));
    COLORREF color      = GetPixel(contextus, x, y);

    (vacuum)ReleaseDC(_ansam(f), contextus);
    redde (i32)color | 0xFF000000u;   /* COLORREF: R octetus imus */
}

interior vacuum
_sectio_magnitudo (
    CredoContextus* c)
{
          HWND  ante = GetForegroundWindow();
       wchar_t  titulus[XXXII];
      Fenestra* f    = _aperire(c, ZEPHYRUM);
       Eventus  e;
          RECT  area;
           i32  l;
           i32  a;
           i32  x;
           i32  y;

    CREDO_NECESSE_NON_NIHIL(f);
    imprimere("  unitas: %u pixela vera\n",
        (insignatus integer)_unitatem(f));
    CREDO_VERUM(fenestra_est_visibilis(f));

    CREDO_GRADUS("RETRO focum non rapit");
    CREDO_FALSUM(fenestra_habet_focus(f));
    CREDO_AEQUALIS_PTR(GetForegroundWindow(), ante);

    CREDO_GRADUS("magnitudo in unitatibus, area in pixelis veris");
    fenestra_obtinere_magnitudinem(f, &l, &a);
    CREDO_AEQUALIS_I32(l, LATITUDO);
    CREDO_AEQUALIS_I32(a, ALTITUDO);
    CREDO_VERUM(GetClientRect(_ansam(f), &area));
    CREDO_AEQUALIS_I32((i32)area.right, LATITUDO * _unitatem(f));

    CREDO_GRADUS("eventa prima: facultates, magnitudo semel");
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_FACULTATES);
    CREDO_MINOR_S64(fenestra_tempus_ms() - e.tempus, (s64)60000);
    CREDO_VERUM(_quaerere(f, EVENTUS_MUTARE_MAGNITUDINEM, &e));
    CREDO_AEQUALIS_I32(e.datum.mutare_magnitudinem.latitudo, LATITUDO);
    fenestra_perscrutari_eventus(f);
    CREDO_FALSUM(_quaerere(f, EVENTUS_MUTARE_MAGNITUDINEM, &e));

    CREDO_GRADUS("magnitudo mutata nuntiatur");
    CREDO_VERUM(fenestra_magnitudinator(f, 500u, 300u, &l, &a));
    CREDO_AEQUALIS_I32(l, 500u);
    CREDO_AEQUALIS_I32(a, 300u);
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(_quaerere(f, EVENTUS_MUTARE_MAGNITUDINEM, &e));
    CREDO_AEQUALIS_I32(e.datum.mutare_magnitudinem.altitudo, 300u);

    CREDO_GRADUS("positus: datus et relectus");
    fenestra_ponere_positum(f, CC, CL);
    fenestra_obtinere_positum(f, &x, &y);
    CREDO_AEQUALIS_I32(x, CC);
    CREDO_AEQUALIS_I32(y, CL);

    CREDO_GRADUS("titulus UTF-8");
    CREDO_AEQUALIS_S32(GetWindowTextW(_ansam(f), titulus, XXXII), X);
    CREDO_AEQUALIS_S32((s32)titulus[IX], 0xE9);

    CREDO_GRADUS("plena visio et reditus");
    fenestra_commutare_plenam_visionem(f);
    CREDO_VERUM(fenestra_est_plena_visio(f));
    fenestra_obtinere_magnitudinem(f, &l, &a);
    CREDO_VERUM(fenestra_spatium_schirmi(&x, &y));
    CREDO_AEQUALIS_I32(l, x);
    CREDO_AEQUALIS_I32(a, y);
    fenestra_commutare_plenam_visionem(f);
    CREDO_FALSUM(fenestra_est_plena_visio(f));
    fenestra_obtinere_magnitudinem(f, &l, &a);
    CREDO_AEQUALIS_I32(l, 500u);
    CREDO_AEQUALIS_I32(a, 300u);
    fenestra_destruere(f);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
           Fenestra* f = _aperire(c, ZEPHYRUM);
    TabulaPixelorum* t;
                i32  k;
                int  scala;
                HDC  contextus;

    CREDO_NECESSE_NON_NIHIL(f);
    fenestra_perscrutari_eventus(f);
    t = fenestra_creare_tabulam_pixelorum(c->piscina, f,
        ALTITUDO / II);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_I32(t->latitudo, LATITUDO / II);
    scala = (int)(II * _unitatem(f));   /* pixela vera per nostrum */
    per (k = ZEPHYRUM; k < t->latitudo * t->altitudo; k++)
    {
        t->pixela[k] = RUBER;
    }
    t->pixela[ZEPHYRUM]                       = VIRIDIS;
    t->pixela[t->latitudo * t->altitudo - I]  = CAERULEUS;
    fenestra_praesentare_pixela(f, t);

    CREDO_GRADUS("colores recti, pixelum nostrum quadratum plenum");
    CREDO_AEQUALIS_I32(_pixelum(f, (int)LATITUDO / II, (int)ALTITUDO
        / II), RUBER);
    CREDO_AEQUALIS_I32(_pixelum(f, 0, 0), VIRIDIS);
    CREDO_AEQUALIS_I32(_pixelum(f, scala - I, scala - I), VIRIDIS);
    CREDO_AEQUALIS_I32(_pixelum(f, scala, scala - I), RUBER);
    CREDO_AEQUALIS_I32(_pixelum(f, scala - I, scala), RUBER);
    CREDO_AEQUALIS_I32(_pixelum(f, (int)(t->latitudo) * scala - I,
        (int)(t->altitudo) * scala - I), CAERULEUS);
    CREDO_AEQUALIS_I32(_pixelum(f, (int)(t->latitudo) * scala - scala,
        (int)(t->altitudo) * scala - scala), CAERULEUS);

    CREDO_GRADUS("WM_PAINT imaginem ultimam restituit");
    contextus = GetDC(_ansam(f));
    (vacuum)PatBlt(contextus, 0, 0, M, M, WHITENESS);
    (vacuum)ReleaseDC(_ansam(f), contextus);
    CREDO_AEQUALIS_I32(_pixelum(f, (int)C, (int)C), 0xFFFFFFFFu);
    (vacuum)InvalidateRect(_ansam(f), NIHIL, FALSE);
    (vacuum)UpdateWindow(_ansam(f));
    CREDO_AEQUALIS_I32(_pixelum(f, (int)C, (int)C), RUBER);
    fenestra_destruere(f);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    Fenestra* f = _aperire(c, ZEPHYRUM);
     Eventus  e;

    CREDO_NECESSE_NON_NIHIL(f);
    fenestra_perscrutari_eventus(f);
    _exhaurire(f);

    CREDO_GRADUS("'a': depressus, textus, liberatus");
    CREDO_VERUM(fenestra_claviarius(f, "a"));
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_CLAVIS_DEPRESSUS);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis, 'A');
    CREDO_AEQUALIS_S32(e.datum.clavis.runa, 'a');
    CREDO_AEQUALIS_S32(e.datum.clavis.producta, 'a');
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.codex,
        (s32)EVENTUS_CODEX_LITTERAE);
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_TEXTUS);
    CREDO_CHORDA_AEQUALIS_LITERIS(e.datum.textus.contentum, "a");
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32((s32)e.genus, (s32)EVENTUS_CLAVIS_LIBERATUS);
    CREDO_FALSUM(fenestra_obtinere_eventus(f, &e));

    CREDO_GRADUS("'A': maiuscula");
    CREDO_VERUM(fenestra_claviarius(f, "A"));
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32(e.datum.clavis.runa, 'a');
    CREDO_AEQUALIS_S32(e.datum.clavis.producta, 'A');
    CREDO_VERUM(e.datum.clavis.modificantes & MOD_SHIFT);
    CREDO_VERUM(_quaerere(f, EVENTUS_TEXTUS, &e));
    CREDO_CHORDA_AEQUALIS_LITERIS(e.datum.textus.contentum, "A");
    _exhaurire(f);

    CREDO_GRADUS("Ctrl+c: iussum sine textu");
    CREDO_VERUM(fenestra_claviarius(f, "Ctrl+c"));
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32(e.datum.clavis.runa, 'c');
    CREDO_VERUM(e.datum.clavis.modificantes & MOD_IMPERIUM);
    CREDO_VERUM(clavis_brevitatis_tenta(e.datum.clavis.modificantes));
    CREDO_FALSUM(_quaerere(f, EVENTUS_TEXTUS, &e));
    _exhaurire(f);
    CREDO_VERUM(fenestra_claviarius(f, "Ctrl+Shift+z"));
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32(e.datum.clavis.runa, 'z');
    CREDO_VERUM(clavis_brevitatis_tenta(e.datum.clavis.modificantes));
    _exhaurire(f);

    CREDO_GRADUS("nuntii in cauda systematis: via manus hominis");
    (vacuum)PostMessageW(_ansam(f), WM_KEYDOWN, 'Q', 0x00100001);
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(_quaerere(f, EVENTUS_CLAVIS_DEPRESSUS, &e));
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis, 'Q');
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.actio,
        (s32)EVENTUS_ACTIO_PRESSA);
    CREDO_VERUM(_quaerere(f, EVENTUS_TEXTUS, &e));
    CREDO_AEQUALIS_I32((i32)e.datum.textus.contentum.mensura, I);
    (vacuum)PostMessageW(_ansam(f), WM_KEYDOWN, 'Q', 0x40100001);
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(_quaerere(f, EVENTUS_CLAVIS_DEPRESSUS, &e));
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.actio,
        (s32)EVENTUS_ACTIO_ITERATA);
    CREDO_VERUM(_quaerere(f, EVENTUS_TEXTUS, &e));
    (vacuum)PostMessageW(_ansam(f), WM_KEYUP, 'Q', (LPARAM)0xC0100001);
    (vacuum)PostMessageW(_ansam(f), WM_CHAR, 0xE9, I);
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(_quaerere(f, EVENTUS_CLAVIS_LIBERATUS, &e));
    CREDO_VERUM(_quaerere(f, EVENTUS_TEXTUS, &e));
    CREDO_CHORDA_AEQUALIS_LITERIS(e.datum.textus.contentum,
        "\xC3\xA9");

    CREDO_GRADUS("sagitta; nomen ignotum recusatur");
    CREDO_VERUM(fenestra_claviarius(f, "ArrowLeft"));
    CREDO_VERUM(fenestra_obtinere_eventus(f, &e));
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.clavis,
        (s32)CLAVIS_SINISTER);
    CREDO_AEQUALIS_S32((s32)e.datum.clavis.codex,
        (s32)EVENTUS_CODEX_SAGITTA_SINISTRA);
    CREDO_AEQUALIS_S32(e.datum.clavis.runa, ZEPHYRUM);
    _exhaurire(f);
    CREDO_FALSUM(fenestra_claviarius(f, "Nihil"));
    CREDO_FALSUM(fenestra_obtinere_eventus(f, &e));
    fenestra_destruere(f);
}

interior vacuum
_sectio_mus (
    CredoContextus* c)
{
           Fenestra* f = _aperire(c, ZEPHYRUM);
    TabulaPixelorum* t;
            Eventus  e;
               UINT  lineae = III;
              POINT  punctum;

    CREDO_NECESSE_NON_NIHIL(f);
    fenestra_perscrutari_eventus(f);
    t = fenestra_creare_tabulam_pixelorum(c->piscina, f,
        ALTITUDO / II);
    CREDO_NECESSE_NON_NIHIL(t);
    fenestra_praesentare_pixela(f, t);
    _exhaurire(f);

    CREDO_GRADUS("positio in pixelis nostris");
    CREDO_VERUM(fenestra_musarius(f, "depressio", C, L));
    CREDO_VERUM(_quaerere(f, EVENTUS_MUS_DEPRESSUS, &e));
    CREDO_AEQUALIS_S32(e.datum.mus.x, L);
    CREDO_AEQUALIS_S32(e.datum.mus.y, XXV);
    CREDO_AEQUALIS_S32((s32)e.datum.mus.botton, (s32)MUS_SINISTER);
    CREDO_VERUM(fenestra_musarius(f, "tractus", C, LX));
    CREDO_VERUM(_quaerere(f, EVENTUS_MUS_MOTUS, &e));
    CREDO_AEQUALIS_S32((s32)e.datum.mus.botton, (s32)MUS_SINISTER);
    CREDO_VERUM(fenestra_musarius(f, "liberatio", C, LX));
    CREDO_VERUM(_quaerere(f, EVENTUS_MUS_LIBERATUS, &e));
    CREDO_FALSUM(fenestra_musarius(f, "saltus", C, LX));

    CREDO_GRADUS("rota: gradus unus, dimidia servantur");
    (vacuum)SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, ZEPHYRUM,
        &lineae, ZEPHYRUM);
    punctum.x = (LONG)(XL * _unitatem(f));
    punctum.y = (LONG)(XX * _unitatem(f));
    (vacuum)ClientToScreen(_ansam(f), &punctum);
    (vacuum)SendMessageW(_ansam(f), WM_MOUSEWHEEL,
        MAKEWPARAM(ZEPHYRUM, WHEEL_DELTA),
        MAKELPARAM(punctum.x, punctum.y));
    CREDO_VERUM(_quaerere(f, EVENTUS_MUS_ROTULA, &e));
    CREDO_AEQUALIS_S32(e.datum.rotula.dy, (s32)(XVI * lineae));
    CREDO_AEQUALIS_S32(e.datum.rotula.x, XX);
    CREDO_AEQUALIS_S32(e.datum.rotula.y, X);
    fenestra_destruere(f);
}

interior vacuum
_sectio_ansa (
    CredoContextus* c)
{
    Fenestra* f = _aperire(c, ZEPHYRUM);
    Fenestra* g;
     Eventus  e;
         s64  initium;

    CREDO_NECESSE_NON_NIHIL(f);
    fenestra_perscrutari_eventus(f);
    _exhaurire(f);

    CREDO_GRADUS("exspectatio: terminus, et nuntius eam rumpit");
    (vacuum)PostMessageW(_ansam(f), WM_NULL, ZEPHYRUM, ZEPHYRUM);
    initium = fenestra_tempus_ms();
    fenestra_expectare_eventus(f, (Mora)5000);
    CREDO_MINOR_S64(fenestra_tempus_ms() - initium, (s64)1000);

    CREDO_GRADUS("clausura petita: vexillum, fenestra manet");
    CREDO_FALSUM(fenestra_debet_claudere(f));
    (vacuum)PostMessageW(_ansam(f), WM_CLOSE, ZEPHYRUM, ZEPHYRUM);
    fenestra_perscrutari_eventus(f);
    CREDO_VERUM(fenestra_debet_claudere(f));
    CREDO_VERUM(_quaerere(f, EVENTUS_CLAUDERE, &e));
    CREDO_VERUM(IsWindow(_ansam(f)));

    CREDO_GRADUS("fenestrae duae non miscentur");
    g = _aperire(c, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(g);
    CREDO_FALSUM(fenestra_debet_claudere(g));
    fenestra_perscrutari_eventus(g);
    CREDO_VERUM(_quaerere(g, EVENTUS_MUTARE_MAGNITUDINEM, &e));

    CREDO_GRADUS("recusationes honestae");
    CREDO_VERUM(fenestra_fossas_ponere(NIHIL, ZEPHYRUM));
    CREDO_FALSUM(fenestra_clavem_immittere(f, ZEPHYRUM, ZEPHYRUM, "a",
        VERUM));
    CREDO_FALSUM(fenestra_menu_addere(f, "Titulus", "t", I));
    fenestra_destruere(g);
    fenestra_destruere(f);
    fenestra_destruere(f);   /* bis: innoxium */
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "magnitudo", _sectio_magnitudo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mus", _sectio_mus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ansa", _sectio_ansa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fenestra_windows", SECTIONES);
}

#else

s32
principale (vacuum)
{
    imprimere("fenestra_windows: hic nihil (Windows solum)\n");
    redde ZEPHYRUM;
}

#endif /* _WIN32 */
