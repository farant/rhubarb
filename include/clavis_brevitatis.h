/*
 * clavis_brevitatis.h - quae modificans brevitates applicationis
 * dat (revocare, glutinare)
 *
 * In macOS Cmd (MOD_SUPER) est, in Windows Ctrl: clavem Windows
 * systema ipsum sibi servat (Win+V, Win+L). Eventus VERUM semper
 * narrat, ergo non eventus mutatur sed interrogatio: applicatio
 * "brevitas tenta est?" quaerit, non "Cmd est?"
 * (fenestra-windows-spec VII.1).
 *
 * In Windows MOD_SUPER quoque admittitur (inscripta, claves per nomen
 * immissae). Ctrl+Alt ibi AltGr est: textum scribit, brevitas non est.
 *
 * NON pro terminali et vico: ibi Ctrl programmati interiori pertinet.
 */

#ifndef CLAVIS_BREVITATIS_H
#define CLAVIS_BREVITATIS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */

#include "latina.h"
#include "eventus.h"

nomen enumeratio {
    BREVITAS_PER_SUPER = 0,    /* macOS, terminales */
    BREVITAS_PER_IMPERIUM          /* Windows */
} BrevitasMos;

/* Mos systematis huius */
BrevitasMos
clavis_brevitatis_mos (vacuum);

/* Ex more dato: in omni systemate probatur */
b32
clavis_brevitatis_more (
            i32 modificantes,
    BrevitasMos mos);

b32
clavis_brevitatis_tenta (
    i32 modificantes);

#endif /* CLAVIS_BREVITATIS_H */
