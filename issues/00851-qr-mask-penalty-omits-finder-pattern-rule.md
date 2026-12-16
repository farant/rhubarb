<!-- issue 00851 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# qr mask choice skips penalty rule 3 entirely, and QRModus declares modes never used

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/qr.c, include/qr.h (QR code generation)
platforms: all
found by: inventory/out/L16.md, qr Notes and Unit summary finding 2

## What is wrong
1. The QR standard picks one of eight data masks by summing four
   penalty rules. `_calculare_poena` implements rules 1, 2 and 4;
   rule 3 (finder-like 1:1:3:1:1 runs) is a comment saying
   "(simplified)" with no code at all. The comment overstates what
   is there.
2. `QRModus` (the encoding mode enum) declares numeric and
   alphanumeric modes, but the encoder writes byte mode only and no
   code anywhere uses the enum.

## Where
- `lib/qr.c:745` `    /* Rule 3: Finder-like patterns (simplified) */`
- `lib/qr.c:746` `    /* Full implementation would check for 1:1:3:1:1 patterns */`
- `lib/qr.c:895` `    /* Mode indicator (4 bits): 0100 = byte mode */`
- `include/qr.h:48` `    QR_MODUS_NUMERICUS      = 1,  /* 0-9 tantum (3 digiti → 10 bits) */`
- `include/qr.h:51` `} QRModus;` (no use outside the header)

## Why it matters
Without rule 3 the chosen mask can leave patterns that look like
finder marks inside the data, which some scanners misread; the code
is still decodable by good readers, so this is low. The unused enum
suggests to callers that they can choose a mode.

## Suggested fix
Implement rule 3 (40 points per 1:1:3:1:1 dark-light run with four
light modules on either side, rows and columns) and fix the comment.
Either remove `QRModus` or mark it "declared, only OCTETUS used".

## How to verify
Compare the mask chosen for a few fixed inputs against a reference
encoder (the macOS CoreImage round trip already used by
probatio_qr_gyrus.sh, or a standard's worked example) and add the
expected mask numbers to probatio_qr.c.
