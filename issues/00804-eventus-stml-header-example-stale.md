<!-- issue 00804 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# eventus_stml.h's format example shows typus and delta_x, which are no longer written

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/eventus_stml.h
platforms: all
found by: inventory/out/L06.md, section eventus_stml, Notes

## What is wrong

The format example at the head of eventus_stml.h shows a key event
with `typus="112"` and a wheel event with `delta_x="0.000"`
`delta_y="-1.500"`, and says "typus scribitur ut numerus" (typus is
written as a number). Since eventus S3a the writer emits `producta`,
`runa`, `codex`, `actio` for keys and integer `dx`/`dy` for the wheel;
`typus` and `delta_x/delta_y` are only read, for old files.

## Where

- `include/eventus_stml.h:7-10` `typus="112" modificantes="0"/>` / `<eventus genus="mus_rotula" tempus="1100" delta_x="0.000"`
- `include/eventus_stml.h:14` `typus scribitur ut numerus (codex characteris).`

## Why it matters

The header is the format's only description; a reader writing a
replay file by hand from it writes the legacy form.

## Suggested fix

Replace the example with the current written form and add one line
saying that `typus` and `delta_x/delta_y` are still accepted on read
for files made before S3a.

## How to verify

Write a few events with eventus_scribere_stml and compare the output
with the header example.
