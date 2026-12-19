#!/bin/bash
# canon-custos.sh - PostToolUse (Write|Edit): iudicium canonicum in
# plagulam .canon aut .stml modo scriptam, AUT documentum cuius
# extensio in canones.registrum registrata est (.planta,
# .individua, ...) - canalis PUSH (exemplar natura-custos.sh).
#
# .genera NON hic: natura-custos eas fert, et natura_examen post
# migrationem (2026-08-06) canonem IPSUM intus adhibet (regula
# VIII per lib/canon.c) - iudex unus, uncus unus, iudicium unum.
#
# Disciplina silentii: sanum = NIHIL in contextum; inventa et
# absentiae solae loquuntur. Dialectus sine linea registri notitiam
# unam lineam accipit (decretum Fran 2026-08-06): linea absens =
# dialectus nondum descriptus, NON dialectus sanus.

# bin/ferramenta: instrumentum domus (olim jq); absens -> FILE vacuum,
# uncus tacet (fabrica-celer.sh absentiam semel per sessionem nuntiat)
FERRAMENTA="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)/bin/ferramenta"
INPUT=$(cat)
FILE=$(printf '%s' "$INPUT" | "$FERRAMENTA" json legere tool_input.file_path)

case "$FILE" in
    *.genera) exit 0 ;;
    *.canon|*.stml) ;;
    *)
        # documenta registrata: registrum extensionum auctoritas
        # UNA - extensio nova registrata uncum SPONTE accipit.
        # (Lacuna nata 2026-08-07: .planta/.individua registratae,
        # matcher non extensus - genus lacunae hic occiditur, non
        # instantia.)
        RADIX0="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
        TAB="$(printf '\t')"
        grep -q "^\.${FILE##*.}${TAB}" "$RADIX0/canones.registrum" \
            2>/dev/null || exit 0
        ;;
esac
[ -f "$FILE" ] || exit 0
# quae plagulae: iudex canon_custos (unitates.stml) - fixturae
# (probationes/: STML consulto malum) non iudicantur; declaratio
# unitatis continentis est (vendor/unitas.stml domestica)
. "$(dirname "${BASH_SOURCE[0]}")/iudex_custodum.sh"
custos_admittere CANON canon_custos "$FILE" || exit 0

RADIX="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PORTA="$RADIX/bin/canon_examen"

# porta absens = silentium non est successus tacitus
if [ ! -x "$PORTA" ]; then
    "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
        "hookSpecificOutput.additionalContext=CANON: bin/canon_examen abest - porta .canon/.stml TACET. Strue: ./tools/canon_struere.sh"
    exit 0
fi

# porta stala = iudicium vetus se recens fingens (lex -o /dev/null)
for f in lib/canon.c include/canon.h tools/canon_examen.c lib/stml.c; do
    if ! [ "$PORTA" -nt "$RADIX/$f" ]; then
        "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
            "hookSpecificOutput.additionalContext=CANON: bin/canon_examen STALUS (fontes recentiores binario) - iudicium non currit. Strue: ./tools/canon_struere.sh"
        exit 0
    fi
done

OUT=$(cd "$RADIX" && "$PORTA" "$FILE" 2>&1)
STATUS=$?

# lectores cocti: canon mutatus sine regeneratione = lector
# generatus mendax de fonte suo. Exitus I (rancidi) ET II
# (instrumentum fractum) ambo loquuntur - porta muta vetita.
COCTA_NUNTIUS=""
case "$FILE" in
    *.canon)
        if [ -f "$RADIX/cocta.registrum" ]; then
            if ! COCTA_OUT=$(cd "$RADIX" && ./tools/canon_coquere.sh -probare 2>&1); then
                COCTA_NUNTIUS="$COCTA_OUT"
            fi
        fi ;;
esac

# exitus II = NIHIL iudicatum: aut dialectus sine canone (notitia)
# aut defectus portae (loquere totum)
if [ "$STATUS" -eq 2 ]; then
    if printf '%s' "$OUT" | grep -q "canonem in"; then
        "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
            "hookSpecificOutput.additionalContext=CANON: dialectus nondum descriptus - $FILE canonem in canones.registrum non habet. Absentia non est sanitas; canon scribendus cum dialectus stabilis erit."
    else
        "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
            "hookSpecificOutput.additionalContext=CANON: porta NIHIL iudicavit (exitus II) - defectus portae, non sanitas:
$OUT"
    fi
    exit 0
fi

if [ "$STATUS" -eq 1 ]; then
    ROWS=$(printf '%s\n' "$OUT" | head -12)
    if [ -n "$COCTA_NUNTIUS" ]; then
        ROWS="$ROWS
$COCTA_NUNTIUS"
    fi
    "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
        "hookSpecificOutput.additionalContext=CANON (uncus post-editionem): contractus violatus in plagula modo scripta:
$ROWS
Canones: canones.registrum; totum: bin/canon_examen <via>"
    exit 0
fi

if [ -n "$COCTA_NUNTIUS" ]; then
    "$FERRAMENTA" json condere "hookSpecificOutput.hookEventName=PostToolUse" \
        "hookSpecificOutput.additionalContext=CANON: canon sanus, sed lectores cocti eius RANCIDI:
$COCTA_NUNTIUS"
fi
exit 0
