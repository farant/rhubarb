#!/bin/bash
# fabrica-celer.sh - SessionStart: bin/fabrica iudicare (celer, ~I,IV s)
# nominat quae artificia ex fontibus hodiernis NON facta sunt - binaria
# installata stala ("rebake post lib/"), generata commissa stala - cum
# ordine sanationis (fabrica plan 1a T8, gradus II).
#
# Disciplina silentii: omnia recentia = NIHIL. Lineae semper praesentes
# (ORPHANUM, 'IGNOTUM: N binaria in bin/ sine declaratione') non
# referuntur - aliter uncus numquam taceret. bin/fabrica deest =
# monitum unum (iudex ipse deest, id sciendum est).

RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$RADIX" || exit 0

# bin/ferramenta: instrumentum domus quo unci JSON legunt et scribunt (olim
# jq). Absens = OMNES unci post-editionem tacent; id semel hic dicitur,
# textu fixo (sine effugiis, quia instrumentum ipsum deest).
FERRAMENTA="$RADIX/bin/ferramenta"
if [ ! -x "$FERRAMENTA" ]; then
    printf '%s\n' '{"hookSpecificOutput":{"hookEventName":"SessionStart","additionalContext":"UNCI: bin/ferramenta deest - unci post-editionem (examen, formator, censor, canon, natura, generata) TACENT. Strue: ./tools/ferramenta_struere.sh"}}'
    exit 0
fi

if [ ! -x bin/fabrica ]; then
    "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=SessionStart" \
        "hookSpecificOutput.additionalContext=FABRICA (uncus sessionis): bin/fabrica deest - iudex aedificationis non currit. Strue: ./tools/fabrica_struere.sh"
    exit 0
fi

EFFUSIO="$(bin/fabrica iudicare 2>&1)"
# verdicta non-recentia (non 'IGNOTUM:' numeri Q36) + ordo sanationis
LINEAE="$(printf '%s\n' "$EFFUSIO" \
    | grep -E '^(STALUM|IGNOTUM) [^:]|^SANATIO:|^  ')"
[ -z "$LINEAE" ] && exit 0

"$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=SessionStart" \
        "hookSpecificOutput.additionalContext=FABRICA (uncus sessionis, bin/fabrica iudicare celer): artificia NON ex fontibus hodiernis facta - sana ante laborem aut dic Frano:
$LINEAE"
exit 0
