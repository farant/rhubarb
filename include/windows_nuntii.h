/* windows_nuntii.h - nuntii fenestrae Windows -> vocabularium eventuum
 * (project-specs/fenestra-windows-spec.md III.5)
 *
 * PARS PURA corporis lib/fenestra_windows.c: numeri intrant (clavis
 * virtualis, parametrum nuntii, status claviaturae, mensurae), numeri
 * exeunt. Nullum caput Windows, ergo in omni systemate probatur. Corpus
 * ipsum fenestram, pumpam et pictionem solas tenet.
 *
 * Codices virtuales et structura parametri clavis (lParam) constantes
 * Windows fixae sunt: hic numeris scribuntur.
 */

#ifndef WINDOWS_NUNTII_H
#define WINDOWS_NUNTII_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */

#include "latina.h"
#include "eventus.h"

/* status claviaturae (GetKeyboardState): octetus per clavem virtualem,
 * bitus summus = depressa, bitus imus = commutata (Caps, Num) */
#define WINDOWS_STATUS_MENSURA  CCLVI

/* octeti UTF-8 runae unius */
#define WINDOWS_SCRIPTUM_MAXIMUM  IV


/* ==================================================
 * Claves
 * ================================================== */

/* MOD_* cum lateribus ex statu claviaturae */
i32
windows_modificantes (
    constans i8* status);

/* Clavis ipsa modificans est (Shift, Ctrl, Alt, Windows, Caps)? Ut in
 * macOS eventum clavis non parit: in modificantibus ceterorum
 * apparet */
b32
windows_est_modificans (
    s32 virtualis);

/* Clavis virtualis in claviatura positionem EXTENSAM habet (sagittae,
 * Home..Delete, latus dextrum, Windows)? MapVirtualKey eam pro sagittis
 * non narrat: positionem tabulae numericae reddit */
b32
windows_est_extensa (
    s32 virtualis);

/* Eventum clavis implere (genus, clavis, codex, modificantes, actio).
 *
 * virtualis:  clavis virtualis (wParam)
 * parametrum: lParam nuntii, XXXII biti imi (codex lustrationis,
 *             extensio, status prior)
 * runa:       runa sine modificantibus, ZEPHYRUM = nulla
 * producta:   runa sub modificantibus, ZEPHYRUM = nulla
 *
 * Tempus non ponitur. */
vacuum
windows_clavem_implere (
        Eventus* eventus,
            s32  virtualis,
            i32  parametrum,
            b32  depressa,
    constans i8* status,
            s32  runa,
            s32  producta);

/* Unitas UTF-16 (WM_CHAR) -> octeti UTF-8 textus scripti. Runa extra
 * planum primum duobus nuntiis venit: pars prior in *pendens manet.
 * Regimen (Enter, Esc, Ctrl+littera) textus non est.
 *
 * Reddit: mensuram octetorum, ZEPHYRUM = nihil scribendum */
i32
windows_scriptum (
     s32  unitas,
     s32* pendens,
      i8* octeti);


/* ==================================================
 * Mensurae
 * ================================================== */

/* Pixela vera per unitatem fenestrae: densitas (puncta per unciam) /
 * XCVI deorsum rotundata, minimum I (spec III.2) - pixela nostra semper
 * aequalia */
i32
windows_unitas (
    i32 densitas);

/* Rectangulum quod tabula in area fenestrae implet. Si multiplum
 * integrum aream fere implet (residuum minus quam multiplum),
 * multiplum; alioquin tota area (fenestra dum trahitur) */
vacuum
windows_metam_computare (
     i32  area_latitudo,
     i32  area_altitudo,
     i32  tabula_latitudo,
     i32  tabula_altitudo,
     i32* meta_latitudo,
     i32* meta_altitudo);

/* Punctum areae -> pixelum tabulae, deorsum rotundatum: extra aream
 * negativum aut ultra tabulam (eventus A3c) */
s32
windows_pixelum (
     s32 punctum,
     i32 tabula,
     i32 meta);

/* Pixela RGBA (R octetus primus) -> BGRX quae GDI legit */
vacuum
windows_pixela_vertere (
    constans i32* fons,
             i32* meta,
             i32  numerus);

/* Tempus nuntii (GetMessageTime, ms XXXII bitorum, post dies XLIX
 * redit) in horologio fenestrae; aetas incredibilis (ultra minutam,
 * aut futura) -> nunc */
s64
windows_tempus (
    s64 nunc,
    i32 pulsus_nunc,
    i32 pulsus_nuntii);

#endif /* WINDOWS_NUNTII_H */
