<!-- issue 00801 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# elementa's text field reads typed characters from producta, which eventus.h says is set only under modifiers

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/elementa.c (first-generation immediate-mode controls), include/eventus.h
platforms: all; works today only because the macOS window sets producta for every key
found by: inventory/out/L06.md, section elementa, Notes (hazard); unit finding 1

## What is wrong

`elementa_campus_textus` (the text field of the image-import dialog)
takes each typed character from `eventus->datum.clavis.producta` on a
key-down. eventus.h documents `producta` as the character produced
"solus sub Alt/Ctrl/Cmd, ubi TEXTUS deest" (only under Alt/Ctrl/Cmd,
where no text event is sent); plain typing is meant to arrive as
`EVENTUS_TEXTUS`, which elementa does not handle.

The inventory feared typing was therefore broken. Reading
lib/fenestra_macos.m shows it is not, today: the macOS window sets
`producta` from `[NSEvent characters]` on every key event, beyond the
documented contract. So the field works only by that accident, and
the header and the source disagree.

## Where

- `lib/elementa.c:584-585` `character typus   = (eventus->datum.clavis.producta < 0x80)` / `? (character)eventus->datum.clavis.producta : '\0';`
- `include/eventus.h:312-316` `s32 producta;      /* character a clave PRODUCTUS sub` ... `solus sub Alt/Ctrl/Cmd,` / `ubi TEXTUS deest (S3a; ...`
- `lib/fenestra_macos.m:865-866` `characteres = [eventus_ns characters];` / `eventus.datum.clavis.producta = _productam(characteres);` (set for every key)

## Why it matters

Any event source that follows the header (a Linux or Windows window,
or a change to fenestra_macos.m to match its own contract) silently
stops typing in the import dialog, with no test to notice: elementa's
test feeds key events directly.

## Suggested fix

Either make elementa's text field consume `EVENTUS_TEXTUS` (committed
text) for printable input, keeping key-down for Backspace and arrows,
or correct eventus.h to say producta is filled for every key on macOS.
The first is what the S3a split intended.

## How to verify

Add a test section that types into the field with EVENTUS_TEXTUS
events only (producta 0) and checks the text changes.
