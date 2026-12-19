<!-- issue 00764 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# nota_frigida's legacy note and -crea forms paste text into JSON without escaping

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: gesta/instrumenta/nota_frigida.c
platforms: all
found by: inventory/out/D08.md, section "nota_frigida", Notes

## What is wrong

`nota_frigida` is the cold command-line writer behind
`gesta/frigida.sh` (used by commit hooks and `pythonica/silva.py`).
Its two legacy forms build the event's JSON datum with `sprintf`,
pasting the user's text between quotes as is:

- `-crea <genus> <titulus> [textus]` (create an item) writes
  `{"genus":"%s","titulus":"%s","corpus":"%s"}`;
- `<res|titulus> <textus...>` (add a note) writes
  `{"textus":"%s"}`.

Nothing escapes `"`, `\` or control characters (newline, tab). The
code says so in a comment and calls this acceptable for simple notes.

## Where

- `gesta/instrumenta/nota_frigida.c:339-341`
  `/* NB tituli/corpora cum '"' hic non effugiuntur - via frigida est pro notis simplicibus; JSON plenum per MCP */`
- `gesta/instrumenta/nota_frigida.c:344-346` (and `:350`, the form without corpus)
  `sprintf(datum, "{\"genus\":\"%s\",\"titulus\":" "\"%s\",\"corpus\":\"%s\"}", argv[II], argv[III], corpus);`
- `gesta/instrumenta/nota_frigida.c:400` `sprintf(datum, "{\"textus\":\"%s\"}", textus);`

## Why it matters

- A note or title with a quote, a backslash or a newline (ordinary in
  commit-hook text) gives malformed JSON; gesta refuses it and the
  note is lost, or the hook fails.
- Worse, crafted text such as `x","status":"clausa` produces valid
  JSON with an extra key, so the cold path can write fields its caller
  never meant to set, bypassing the checks the frigida machine and MCP
  apply. The journal keeps it forever (append-only).

## Suggested fix

Escape the strings with the json library's string writer (the
tabularium machine already builds JSON safely), or route both legacy
forms through `frigida_currere` as the newer verbs are. Keep the
emergency direct door, but make it escape.

## How to verify

On a scratch seat (`RHUBARB_ANNALES` pointing at a copy), run
`nota_frigida <res> 'he said "hi"'` and a note holding a newline: both
should be written and read back verbatim; `x","status":"y` must land
as text in `textus`, not as a status.
