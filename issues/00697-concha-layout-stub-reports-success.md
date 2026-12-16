<!-- issue 00697 | source: audit of 2026-12-15 | written 2026-12-15 -->
# concha_ponere_layout ignores its arguments and reports success

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/concha.c, include/concha.h (the widget shell)
platforms: all
found by: R07-lib-a-c.md F6

## What is wrong

include/concha.h documents concha_ponere_layout as setting the layout
of one screen from an STML string and returning VERUM (true) on
success, FALSUM (false) on error. The body is a TODO: it checks its
pointers, ignores the screen index and the STML, and returns VERUM. A
caller is told the layout was set when nothing happened. The header
says nothing about it being unimplemented.

## Where

- `include/concha.h:151-158` "Ponere layout pro schirma specifica" (set
  the layout for a specific screen) ... "Redde: VERUM si successus,
  FALSUM si error"
- `lib/concha.c:349` `/* TODO: Implementare per-screen layout customization */`
- `lib/concha.c:350-353` `/* Pro nunc, schirmata creat layouts
  automatice */` (for now the screens create layouts automatically),
  `(vacuum)schirma_index;`, `(vacuum)stml;`
- `lib/concha.c:355` `redde VERUM;`

## Why it matters

No caller exists today outside concha.c (grep of lib, gesta, apps,
probationes, tools and include at dd41b2c2e finds only the header), so
nothing is broken yet. But the first caller will believe its layout
took effect. It is also stale documentation beside the code.

## Suggested fix

Return FALSUM until it is implemented, and say "nondum implementatum"
(not yet implemented) in the header comment.

## How to verify

Read the header and body after the change; a small test calling
concha_ponere_layout should see FALSUM until the feature exists.

## Further instances

### From J02 (inventory/out/L04.md, concha, Notes)

- The doc page does not say the function is a stub:
  `docs/bibliothecae/concha.html` describes concha as the legacy shell
  whose only caller is probatio_combinado, but says nothing of
  `concha_ponere_layout` doing nothing (`lib/concha.c:350`
  `/* TODO: Implementare per-screen layout customization */`). Fix in
  the ledger inventory entry along with the code.
