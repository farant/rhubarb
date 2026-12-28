#!/bin/bash
# tools/ordo_struere.sh - binarium ordinis (tools/ordo.c) struit et
# BINARIUM nominat. HAURITUR ab ordo.sh; solum quoque currit.
#
# Nomen digestum fontium fert: fons mutatus = binarium novum, vetus quod
# forte adhuc currit numquam superscribitur (custos horas vivere potest).
# Sine bin/aedilis: arbor frigida quoque ordinem habet.
_ordo_radix="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

_ordo_struere () {
    local radix="$1" hospes suffixum="" f digestum opus rc
    local -a fontes=() capita=()
    case "$(uname -s)" in
        MINGW*|MSYS*|CYGWIN*) hospes=windows; suffixum=.exe ;;
        Darwin) hospes=macos ;;
        *)      hospes=linux ;;
    esac
    FONTES_HOSPES="$hospes" source "$radix/tools/ordo_fontes_generata.sh"
    for f in "${RADIX_FONTES[@]}"; do fontes+=("lib/$f.c"); done
    capita=(include/latina.h include/postulata_posix.h
        include/ordo_cursuum.h include/ordo_hospes.h include/filum.h
        include/chorda.h include/piscina.h include/iter_directoria.h
        include/fenestra_tempus.h include/lectiones.h include/via.h
        include/chorda_aedificator.h lib/systema_windows.h
        tools/ordo_struere.sh)
    digestum="$(cd "$radix" && cat tools/ordo.c "${fontes[@]}" "${capita[@]}" | cksum)" || return 1
    digestum="${digestum// /-}"
    BINARIUM="$radix/build/ordo/ordo-$digestum$suffixum"
    [ -x "$BINARIUM" ] && return 0
    opus="build/ordo/opus.$$"
    (
        cd "$radix" && mkdir -p "$opus" || exit 1
        if [ "$hospes" = windows ]; then
            source tools/windows/ambitus.sh
            msvc_ambitum_capere "$opus/ambitus.txt" || exit 1
            {
                echo "/nologo /MP4 /TC /W3 /we4013 /O2 /fp:precise /D_CRT_SECURE_NO_WARNINGS"
                echo "/Iinclude /Ilib /Fo$opus/ /Fe$opus/ordo.exe tools/ordo.c"
                printf '%s\n' "${fontes[@]}"
                echo "/link /MANIFEST:EMBED /MANIFESTINPUT:tools/windows/utf8.manifest"
            } > "$opus/ordo.rsp"
            cl "@$opus/ordo.rsp" < /dev/null > "$opus/cl.txt" 2>&1
        else
            source tools/vexilla.sh
            # CPATH, non vexilla radicum: vexilla_radices bin/aedilis
            # poscit, quod ovum hoc nondum habet
            CPATH=include:lib "${CC:-cc}" "${VEXILLA_C89[@]}" -o "$opus/ordo" \
                tools/ordo.c "${fontes[@]}" > "$opus/cl.txt" 2>&1
        fi
    ) < /dev/null
    rc=$?
    if [ "$rc" -ne 0 ]; then
        echo "ordo: structura fracta:" >&2
        grep -E "error|warning" "$radix/$opus/cl.txt" | sort -u | head -20 >&2
        return 1
    fi
    mv -f "$radix/$opus/ordo$suffixum" "$BINARIUM" || return 1
    rm -rf "${radix:?}/$opus"
}
_ordo_struere "$_ordo_radix" || return 2 2>/dev/null || exit 2
if [ "${BASH_SOURCE[0]}" = "$0" ]; then echo "ORDO STRUCTUM: $BINARIUM"; fi
