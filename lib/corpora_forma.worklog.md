# corpora_forma - worklog

## 2026-12-28 - shapes, convex solids from points, mass

- Written from general knowledge of the method (start tetrahedron, add
  the farthest point, replace the faces it sees). No outside code was
  read or copied.
- The hull is built in f64 and stored in f32. Two tolerances: points
  within 1e-4 of the size count as in the plane, but a face is
  *visible* from a point already at 1e-10. With one tolerance for both,
  slightly raised points left dents that added up until an older corner
  looked outside, and nearly every noisy cube was refused.
- Merging nearly coplanar triangles can give a concave polygon (6 to 8
  of 1000 noisy cases). `_facies_convexa` finds it and the first
  triangle of that group then stands alone.
- More than 32 corners is a refusal, not a simplification.
- A random cloud of points very close to a plane is refused as TENUE:
  9 of 30000 in a long run, none of the 300 in the test.
