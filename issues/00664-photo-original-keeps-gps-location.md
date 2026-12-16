<!-- issue 00664 | source: audit of 2026-12-15 | written 2026-12-15 -->
# imago_photographica keeps the original photo bytes with the camera's GPS block

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: imago_photographica (phone photo intake), imago_exif
platforms: all
found by: M05-imaging-media.md Facts table ("EXIF location" row); also X6-phone-lane.md F5

## What is wrong

Fran said on 2026-11-30 "best to not keep location data". The photo
pipeline honours that for everything it derives: the EXIF reader never
parses the GPS block and reports only that one is present
(`gps_praesens`), and derived PNG copies carry no EXIF. But design rule
D3 keeps the original exactly as received ("ORIGINALE NUMQUAM MUTATUR
NEC RECODIFICATUR"), and the header itself says the original still
holds the GPS block as the camera wrote it; Safari keeps it, measured
2026-12-02. So the location is stored, in the original, for every
photo whose camera wrote one. The house has no JPEG writer, so it
cannot today make a GPS-free JPEG either.

This is a conflict between two design rules (D3 and D6), not a slip in
code, and it needs Fran's judgement.

## Where

- `include/imago_photographica.h:19` "ORIGINALE NUMQUAM MUTATUR NEC RECODIFICATUR (D3)."
- `include/imago_photographica.h:21-24` "LOCUS NUMQUAM SERVATUR (D6): recordum solum gps_praesens fert; exemplaria PNG recodificata sine EXIF. Originale tamen IFD GPS ut camera scripsit tenet (via Safari eum servat, mensuratum 2026-12-02): quidquid extra domum communicatur exemplar esse debet."
- `include/imago_exif.h:15-17` "lector solum dicit an IFD GPS adsit. Functio nulla coordinatas reddit; IFD GPS numquam legitur."
- `project-specs/imago-photographica-spec.md:45` (D6 row)

## Why it matters

"Location is never kept" is not true of the stored bytes. Anything that
later copies, backs up (arca seals blobs into a bucket) or shares the
original carries the home's coordinates with it; the safeguard is only
the rule that whatever leaves the house must be a derived copy.

## Suggested fix

For Fran to choose:
1. Strip the GPS block from the original on intake without re-encoding:
   rewrite the EXIF APP1 segment with the GPS IFD pointer (tag 0x8825)
   removed and its bytes zeroed, keeping the JPEG scan data byte for
   byte. The SHA-256 key would then be of the stripped bytes; record
   that it was stripped. This bends D3 ("never modified") but keeps
   "never re-encoded".
2. Keep D3 and change D6's wording to "location is never read or
   copied", and mark originals as never leaving the house (including
   backups, or backups only under encryption).

## How to verify

For option 1: intake a photo with a GPS IFD; the stored original has
no tag 0x8825 and its scan data equals the input's; `gps_praesens`
is still recorded from the input.
