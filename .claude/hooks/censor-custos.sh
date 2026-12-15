#!/bin/bash
# censor-custos.sh - PostToolUse (Write|Edit): censor latinae in
# plagulam .c/.h modo scriptam - canalis PUSH (exemplar clangd).
#
# Disciplina silentii: exitus purus = NIHIL in contextum (FP
# censoris = 0.00 mensuratum, corpus 762 plagularum); flagrationes
# solae additionalContext iniciunt (informatio, non obex - turnus
# pergit, ut diagnostica clangd).
#
# Quae plagulae: iudex censor_latinae (unitates.stml) - corpus
# regressionis censoris (silva/probationes/fixa/censoris, flagrationes
# consulto plantatae) fixtura est; alienum, remissum, archivatum,
# amalgama vanilla non iudicantur.

# bin/ferramenta: instrumentum domus (olim jq); absens -> FILE vacuum,
# uncus tacet (fabrica-celer.sh absentiam semel per sessionem nuntiat)
FERRAMENTA="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)/bin/ferramenta"
INPUT=$(cat)
FILE=$(printf '%s' "$INPUT" | "$FERRAMENTA" json legere tool_input.file_path)

case "$FILE" in
    *.c|*.h) ;;
    *) exit 0 ;;
esac
[ -f "$FILE" ] || exit 0
. "$(dirname "${BASH_SOURCE[0]}")/iudex_custodum.sh"
custos_admittere CENSOR censor_latinae "$FILE" || exit 0

RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
OUT=$("$RADIX/silva/censor.sh" "$FILE" 2>/dev/null)
if [ $? -eq 1 ]; then
    ROWS=$(printf '%s\n' "$OUT" | grep '\[CENSURA\]' | head -10)
    "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
        "hookSpecificOutput.additionalContext=CENSOR LATINAE (uncus post-editionem): macrum latinae in positione NOMINIS in plagula modo scripta - identificator alius quam scriptus erit:
$ROWS
Muta nomen (verba in latina.h #definita reservata sunt). Detail: silva/instrumenta/principalia/censor.worklog.md"
fi
exit 0
