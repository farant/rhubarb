#!/bin/bash
# tools/windows/ambitus.sh - ambitus MSVC SEMEL captus, ut cl.exe recta
# ex bash vocetur (vcvars per vocationem II secundas constat). HAURITUR
# ('source'), non curritur.
#
#   source tools/windows/ambitus.sh
#   msvc_ambitum_capere PLAGULA || exit 2
#
# PLAGULA effusionem 'set' tenet (ad inspiciendum). INCLUDE, LIB,
# LIBPATH, PATH exportantur; defectus nominatur et 1 redditur.

msvc_ambitum_capere () {
    local plagula="$1"
    cmd //c 'tools\windows\ambitus.bat' set > "$plagula" 2> "$plagula.err" \
        || { cat "$plagula.err" >&2
             echo "ambitus.sh: ambitus MSVC defecit (Visual Studio cum onere C++ poscitur)" >&2
             return 1; }
    _msvc_valor () {
        grep -i "^$1=" "$plagula" | head -1 | cut -d= -f2- | tr -d '\r'
    }
    INCLUDE="$(_msvc_valor INCLUDE)"
    LIB="$(_msvc_valor LIB)"
    LIBPATH="$(_msvc_valor LIBPATH)"
    export INCLUDE LIB LIBPATH
    PATH="$(cygpath -u -p "$(_msvc_valor PATH)"):$PATH"
    export PATH
    command -v cl > /dev/null || {
        echo "ambitus.sh: cl non inventum in ambitu capto" >&2
        return 1
    }
}
