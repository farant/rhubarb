<!-- issue 00838 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# md_html renders table cells beyond the header count, which GFM says to ignore

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: md/fontes/md_arbor.c, md/html/md-html.stml
platforms: all
found by: inventory/out/D12.md, section md_arbor (Missing, third item)
  and "Five most notable things" item 4

## What is wrong

GFM 0.29 section 4.10: "If there are greater [cells than the header
row], the excess is ignored". The md parser builds a GFM table row
(`_ordo`) with `max(cells in the row, cells in the header)` cell
nodes. Keeping the extra cells in the tree is right (the parser is
byte-faithful, so their bytes must live somewhere), but nothing marks
them as excess, and the HTML template renders every cell of a row, so
a body row with three cells under a two-column header comes out with
three `<td>`.

The GFM spec example right after that sentence (`| bar | baz | boo |`
under `| abc | def |`) expects two `<td>`; this is presumably one of
the oracle's pinned failures (not run).

## Where

- `md/fontes/md_arbor.c:1485` `summa = (n > n_ord) ? n : n_ord;`
  then one `MD_GENUS_CELLA` per k < summa
- `md/html/md-html.stml:63` `<CASUS tag="ordo"><tr><PER de="@n.cellae" voca="#@md-nodus"/></tr></CASUS>`
  (every cell)
- `md/probationes/fixa/gfm/spec.txt:3469-3494` the spec sentence and
  its example

## Why it matters

Markdown tables written with a stray trailing cell render wider than
their header, unlike GitHub and every cmark-gfm renderer.

## Suggested fix

Keep the bytes but mark the cell: for k >= n_ord give the cell an
index value (for example a new `MdOrdinatio` value "superflua", or a
flag slot) and add a template arm that renders nothing for it. The
STML projection and byte law are unchanged.

## How to verify

Run the md oracle with `ORACULUM_OMNIA=1`: the GFM example at spec.txt
line 3471 passes, and the oracle pin rises by at least one.
