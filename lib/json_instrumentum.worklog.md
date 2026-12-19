# json (bin/json) worklog

## 2026-12-12 - a house tool in place of jq in the hooks

Fran: "it might be worthwhile to make our own version of jq to replace
where it is being used in hooks"; scope agreed as the small version.

jq was the only outside tool the Claude Code hooks needed. macOS ships
it; Ubuntu and Windows do not, so on those machines every hook stopped
at its first line. All 24 calls in `.claude/hooks/` were one of two
things, and the tool does exactly those:

- `bin/json legere <via> [-ordinarium <textus>]` reads JSON on standard
  input and prints the value at a dotted path (`json_via`). A string is
  printed raw; anything else as compact JSON; absent or null prints the
  default, or nothing.
- `bin/json condere clavis=valor ...` builds an object. A dotted key
  nests; every value is a string.

Decisions:

- It does not imitate jq's language. Accepting jq-looking expressions
  would promise the rest of jq.
- Logic lives in `lib/json_instrumentum.c` so the test drives it
  directly; `tools/json.c` only handles arguments, input and output.
- Bytes that are not valid UTF-8 in a value become U+FFFD. The house
  JSON writer emits strings as given, so a stray byte from a tool's
  output would otherwise make the hook's reply invalid JSON.
- Four hook calls joined text inside jq (`"..." + $f + "..."`); the
  joining moved into the shell string, as the other calls already did.
- Output is compact, where `jq -n` pretty-printed. The reader is the
  Claude Code harness, which parses it.
- If `bin/json` is missing, a post-edit hook gets an empty path and
  exits quietly, as it did when jq was missing. So that silence is not
  taken for health, the session-start hook (`fabrica-celer.sh`) says so
  once, with a fixed text that needs no escaping.

Not built: arrays as output, filters, several outputs (the "medium"
size). The path syntax leaves room for them.
