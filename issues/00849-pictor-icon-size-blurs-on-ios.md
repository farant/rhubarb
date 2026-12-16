<!-- issue 00849 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# pictor's 634 px icon.png does not divide 1024, so the iOS icon is smoothed

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: apps/pictor/icon.png, tools/ios/app.sh
platforms: iOS builds
found by: audits/2026-12-15/inventory/out/D14.md, section pictor (Notes)

## What is wrong

tools/ios/app.sh scales each app's icon.png to 1024 px; it keeps pixel
art sharp only when the icon's side divides 1024, and otherwise
smooths it. pictor's icon is 634 x 634 (checked with `file`), so its
pixel art will be blurred.

## Where

- `apps/pictor/icon.png` (PNG image data, 634 x 634)
- `tools/ios/app.sh:189` `# icon (testa-ios C2 T3): apps/<app>/icon.png (quadratum; latus MXXIV`
- `tools/ios/app.sh:190` `# dividens -> pixel art acuta, aliter lenis) -> MXXIV RGB sine alpha`

## Why it matters

A soft, smeared icon on the phone's home screen for a pixel-art app.

## Suggested fix

Redraw or rescale the icon to a side that divides 1024 (64, 128, 256,
512). Optionally have app.sh warn when the side does not divide 1024.

## How to verify

`file apps/pictor/icon.png` shows a divisor of 1024; the generated
icon_1024.png has hard pixel edges.
