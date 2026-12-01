# sonus_wav worklog

## 2026-10-20 — S1c: WAV writer + audition tool (sexta)

Spec `project-specs/sonus-spec.md` (S1). Fran approved the shape
("excellent! yes lets go ahead"): imago_png's split - pure
`sonus_wav_codificare` (bytes in a piscina, testable without disk) +
`sonus_wav_scribere` (encode + `filum_scribere`, examen 96). Separate
file so `lib/sonus.c` stays free of I/O.

**Bytes are laid out by hand**, little-endian explicit, never by writing
a C struct: host byte order and struct padding cannot change the file.

**Rounding is half-away-from-zero, after clamping**: 0.5 x 32767 =
16383.5 -> 16384 and -0.5 -> -16384 (plain `floor(v + 0.5)` gives
-16383 - the "rotundatio asymmetrica" plant). Out of range clamps;
wrapping would turn a slight overload into a full-scale click. Scale is
symmetric (-1 -> -32767, -32768 unused).

**Golden bytes were computed by hand from the RIFF layout**, not copied
from the encoder's output (48000 = 0xBB80; byte rate = rate x channels
x 2; block align = channels x 2). Mono, stereo, and a zero-frame header.

**Plants 2026-10-20** (silva.planta, 5/5 red then green, source
byte-identical): asymmetric rounding, missing clamp, byte rate without
channels, swapped byte order, write error ignored.

**Glossary**: `wav` added to oratio/glossarium.stml as ignotum-permissum
(like `utf`); `png` lives in the tolerated-unknown copy instead.

**Audition tool** `tools/auditio.c` (aedilis-built, nothing installed):
lists presets, renders one to /tmp/auditio_<name>.wav and plays it with
afplay, `-via` writes only, `-omnes` plays all. macOS `afinfo` reads
the output as "1 ch, 48000 Hz, Int16" with the expected duration;
punctum = 0.135 s, the same as solarium's blip.wav.

**Fran listened 2026-10-20** (auditio, all eight presets + solarium's
blip.wav for comparison): "those all sound good!" - first time the
house made a sound of its own.

## 2026-11-16 — reader (auris plan T3)

`sonus_wav_decodificare` / `_legere` (header in T1, 184fea2ce). Chunk
walk from byte 12: each chunk's size is checked against the bytes
left BEFORE it is used (`mensura > n - corpus`, no overflow on a huge
size), odd sizes skip their pad byte, `fmt ` is read (extensible: the
real code is the first two bytes of the SubFormat GUID at fmt+24),
the walk stops at `data`. The output struct is written only after
every check passed (test fills it with 777 sentinels and checks them
after each refusal).

16-bit reads code/32767 - the writer's own scale - so writer → reader
is exact sample for sample; 0x8000 gives -32768/32767 and is kept.
24-bit: code/8388607. Float: raw bits through memcpy, so NaN, inf and
values above 1.0 survive (auris counts them; D11).

Refusal reasons print the value found in Arabic digits ("bits 8",
"canales 3", "forma 85") - they quote the file, not house prose.

Tests: 5 new sections in probatio_sonus_wav (the writer's suite, plan
"extend if one exists"), 8/8 sections, 63 checks, first run green
after the link failure. Plants red, restored: /32768 (:342), pad byte
ignored (:424), float clamped (:390), data length unchecked (:442).
