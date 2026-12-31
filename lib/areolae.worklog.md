# areolae / pampinus worklog

## 2026-12-31

Asked for by Fran after seeing Lingdong Huang's "Non-overlapping floral patterns"
(https://www.media.mit.edu/projects/non-overlapping-floral-patterns/overview/).
Written from the description on that page; no code was copied (the page names no licence).

- The cells know nothing of vines on purpose: villages may use the same net for lanes and plots.
- A corner is one corner: cells are clipped one by one, then matching edges are joined by the
  neighbour number each edge carries, so `limites` is one graph.
- Relaxed cells can become slightly concave. A test that assumes convex cells reports false leaks.
- Vine curves run through the MIDDLE of the borders with the corner as control point, so a curve
  never passes a corner. Leaves and flowers are measured by rays against cell edges and stems.
- `graves` is 0 by default: without it there are no flowers, only berries at the ends of stems.
- The letter outline goes in with UT_EST / INVERSUS; "inside" is winding sum 1, so overlapping
  strokes on the stone may simply be taken away one by one.
- `lapis_faciem_caelare` must come after `lapis_faciei_perficere`, which clears all grooves.
- The map border: the finished map is moved to a larger sheet by the RATIO of its pixels to its
  own blank paper, so the paper stays one piece without a seam.
- Same bits on every machine needs -ffp-contract=off on clang (tools/vexilla.sh has it).
