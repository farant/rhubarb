# Granite asset generation

Dec 21, 2026 · @Fran Arant

## 1. Scope and model

The generator produces granite terrain, outcrops, loose rock and surface materials from one shared parameter set. A granite scene is a rock body, a fracture set and an ordered history, evaluated at five scales.

### 1.1. Pipeline

1. Define the rock body (section 2) and its inclusions (section 4).
2. Define the fractures (section 3).
3. Set the environment and the stage list (section 5).
4. Apply the operators in stage order (section 6).
5. Read off landforms (section 7), outcrop features (section 8) and props (section 9).
6. Derive surface weathering (section 10) and growth (section 11) from masks.
7. Validate against the gating rules (section 12).

### 1.2. Conventions

- 1.2.1. Every parameter has a stable ID of the form section.group.item.
- 1.2.2. A dial is a value from 0 to 1 unless a unit is given.
- 1.2.3. Lengths are in feet and inches.
- 1.2.4. A free parameter is chosen by the user or a preset. A derived parameter is computed from others and is not set directly.
- 1.2.5. Ranges are design values chosen to span the reference sites in section 13. They are starting points to tune against photographs, not field measurements.

### 1.3. Scale tiers

| ID | Tier | Size | Examples |
| --- | --- | --- | --- |
| 1.3.1 | Landform | 300 ft to miles | Dome, notch, ridge, cirque |
| 1.3.2 | Outcrop | 3 to 300 ft | Cliff face, tor, sheet overhang, ledge |
| 1.3.3 | Boulder | 1 to 80 ft | Talus block, erratic, corestone |
| 1.3.4 | Cobble and gravel | Under 1 ft | Scree, stream bed, grus |
| 1.3.5 | Surface | Under 1 in | Crystal grain, polish, grooves, lichen, staining |

### 1.4. Core principle

A loose rock is a piece of the bedrock that went through the same history. The same rock body, fractures and operators therefore drive every tier, and props are cut from the bedrock’s own joint grid.

## 2. Rock body

The rock body sets base color and texture, and is independent of weathering history except through the derived rates in 2.4. All parameters here are free.

### 2.1. Mineral mix

Fractions sum to 1.

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 2.1.1 | Quartz fraction | 0.20 to 0.40 | Gray glassy grains. More quartz gives a harder, paler rock. |
| 2.1.2 | Potassium feldspar fraction | 0.20 to 0.50 | Carries most of the color (see 2.2.1). |
| 2.1.3 | Plagioclase feldspar fraction | 0.15 to 0.40 | White to gray grains. |
| 2.1.4 | Dark mineral fraction | 0.02 to 0.20 | Black flecks of biotite or hornblende. Higher values give a salt-and-pepper look. |
| 2.1.5 | Muscovite fraction | 0 to 0.05 | Silvery flakes that glint in sun. |

### 2.2. Color

| ID | Parameter | Values | Effect |
| --- | --- | --- | --- |
| 2.2.1 | Potassium feldspar hue | White, cream, salmon, pink, brick red | Pink and red come from fine iron oxide inside the crystals. |
| 2.2.2 | Plagioclase tone | White to mid gray | Shifts the overall value of the rock. |
| 2.2.3 | Quartz tone | Clear gray to smoky | Smoky quartz darkens the rock slightly. |
| 2.2.4 | Dark mineral type | Biotite, hornblende, both | Biotite forms flakes; hornblende forms stubby prisms. |

### 2.3. Texture

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 2.3.1 | Grain size | Fine (under 0.04 in), medium (0.04 to 0.2 in), coarse (0.2 to 1 in) | Sets the scale of the speckle and the surface roughness. |
| 2.3.2 | Grain uniformity | 0 to 1 | Low values mix sizes. |
| 2.3.3 | Large-crystal fraction | 0 to 0.4 | Share of the rock made of oversized blocky feldspars in a finer background. |
| 2.3.4 | Large-crystal size | 0.5 to 4 in | Visible from a distance at the upper end. |
| 2.3.5 | Large-crystal alignment | 0 to 1 | High values line the crystals up in one direction. |
| 2.3.6 | Rimmed round feldspars | On or off | Round pink feldspars with pale rims, as in the Baltic red granites. |

### 2.4. Derived rates

- 2.4.1. Rounding susceptibility rises with grain size and dark mineral fraction. Coarse granite crumbles to sand faster and rounds sooner.
- 2.4.2. Rust potential rises with dark mineral fraction.
- 2.4.3. Edge sharpness retention falls as grain size rises. Fine granite keeps crisp edges.

### 2.5. Body geometry

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 2.5.1 | Body footprint | Hundreds of feet to tens of miles | The extent of granite before a different rock takes over. |
| 2.5.2 | Contact sharpness | 0 to 1 | High values give a knife-edge boundary with the surrounding rock. |
| 2.5.3 | Roof remnants | 0 to 1 | Patches of the surrounding rock left sitting on top of the granite. |
| 2.5.4 | Internal phases | 1 to 3 | Separate granite varieties inside one body, each with its own 2.1 to 2.3 values and a visible boundary. |

### 2.6. Named examples

- 2.6.1. Barre, Vermont: gray, fine to medium, uniform.
- 2.6.2. Conway, New Hampshire: pink, coarse, with smoky quartz.
- 2.6.3. Kinsman, New Hampshire: gray with large blocky white feldspars.

## 3. Fractures

Fractures control form more than any other input, because granite has no internal layering. Joint spacing decides which landform branch a body falls into.

### 3.1. Vertical joint sets

A body normally has two near-vertical sets at about right angles, with an optional third. Each set has its own values.

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 3.1.1 | Strike | 0 to 360 degrees | Compass direction of the set. Sets the grain of cliffs, gullies and clefts. |
| 3.1.2 | Dip | 70 to 90 degrees | Tilt from horizontal. Values under 90 make leaning towers and overhanging walls. |
| 3.1.3 | Mean spacing | 0.5 to 300 ft | Distance between neighboring joints. The most important single parameter. |
| 3.1.4 | Spacing variance | 0 to 1 | High values cluster joints into belts with massive rock between. |
| 3.1.5 | Persistence | 0 to 1 | How far each joint runs before it ends. Low values give stepped, interrupted cracks. |
| 3.1.6 | Angle between sets | 60 to 90 degrees | 90 gives rectangular blocks; lower values give rhombic blocks and wedge-shaped corners. |

### 3.2. Sheeting

Sheeting joints run parallel to the surface and split the outer rock into curved shells.

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 3.2.1 | Sheeting strength | 0 to 1 | 0 gives none. 1 gives well-developed shells everywhere. |
| 3.2.2 | Outer shell thickness | 0.3 to 30 ft | Thickness of the shell at the surface. |
| 3.2.3 | Thickening rate | 1.2 to 2 times per shell | Each deeper shell is thicker than the one above. |
| 3.2.4 | Shell count | 1 to 12 | Number of shells modeled before the rock is treated as solid. |
| 3.2.5 | Maximum depth | Up to about 300 ft | Depth at which sheeting stops. |
| 3.2.6 | Surface conformity | 0 to 1 | How closely shells follow the present surface. Lower values make shells cut across small features. |

### 3.3. Joint regime (derived)

The regime is derived from vertical spacing (3.1.3) and selects a landform branch in section 7.

| ID | Regime | Vertical spacing | Branch |
| --- | --- | --- | --- |
| 3.3.1 | Wide | Over about 60 ft | Dome (7.1). Sheeting dominates. |
| 3.3.2 | Medium | About 5 to 60 ft | Block (7.2). |
| 3.3.3 | Close | Under about 5 ft, with tall relief | Pinnacle (7.3). |

### 3.4. Fracture zones

A fracture zone is a narrow belt where spacing drops to inches. It erodes fast and becomes a gully, notch or straight valley.

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 3.4.1 | Zone count | 0 to several per square mile | How many cross the body. |
| 3.4.2 | Zone width | 3 to 300 ft | Width of the weak belt. |
| 3.4.3 | Zone orientation | Usually parallel to a joint set | Direction of the resulting cleft or valley. |

### 3.5. Spatial variation

- 3.5.1. Spacing field: joint spacing varies across the body by a low-frequency field. This lets domes and blocky ground sit side by side in one granite.
- 3.5.2. Field scale: 300 ft to several miles between changes of regime.

### 3.6. Small-scale flaking

- 3.6.1. Flake thickness: 0.25 to 4 in. Thin surface plates that lift and fall away, separate from true sheeting.

## 4. Inclusions

Inclusions are bodies of different material inside the granite. They are placed in world space, so one dike stays continuous across every cliff and boulder it crosses.

### 4.1. Types

| ID | Type | Shape and size | Appearance | Weathers to |
| --- | --- | --- | --- | --- |
| 4.1.1 | Aplite dike | Straight sheet, 1 in to 10 ft thick | Pale, fine, sugary | A raised rib; more resistant than the host |
| 4.1.2 | Pegmatite | Sheet or pod, inches to tens of feet | Very coarse crystals, with mica sheets, black tourmaline or beryl | Variable; often a rough knobby band |
| 4.1.3 | Quartz vein | Sheet, hairline to 3 ft | White, glassy | A raised white rib |
| 4.1.4 | Basalt dike | Steep sheet, 1 to 30 ft thick | Black, fine | A slot or gorge, most strongly in wet climates |
| 4.1.5 | Dark inclusion | Rounded blob, 1 in to 10 ft | Darker and finer than the host | A low knob or shallow pit |
| 4.1.6 | Flow streak | Wispy band, feet to tens of feet long | Smeared concentrations of dark minerals | No relief; color only |
| 4.1.7 | Crystal pocket | Cavity, 1 in to 3 ft | Lined with smoky quartz and feldspar crystals | A small hole |
| 4.1.8 | Foreign block | Angular block, inches to 100 ft, near contacts | A piece of the surrounding rock caught in the granite | Depends on the block’s own rock type |

### 4.2. Parameters per type

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 4.2.1 | Density | 0 to 1 | How many per unit volume. |
| 4.2.2 | Orientation | Strike and dip | Direction of sheets. |
| 4.2.3 | Swarm parallelism | 0 to 1 | High values make all dikes of a type run the same way. |
| 4.2.4 | Thickness distribution | Within the type’s size range | Mix of thin and thick members. |
| 4.2.5 | Continuity | 0 to 1 | Low values make dikes pinch out and restart. |
| 4.2.6 | Relative resistance | -1 to 1 | Negative values erode into slots; positive values stand as ribs. |
| 4.2.7 | Joint following | 0 to 1 | High values place sheets along existing joints. |

### 4.3. Rules

- 4.3.1. A dike cuts across grain, large crystals and earlier dikes without deflection.
- 4.3.2. Relative resistance feeds the rot, incise and shatter operators in section 6.
- 4.3.3. Wet climates lower the effective resistance of basalt dikes further.

## 5. Environment and history

History is an ordered list of stages, and each stage has one ice mode and one dominant weathering type. This removes most apparent conflicts, because a place can rot in one stage and freeze in the next.

### 5.1. Present climate

| ID | Parameter | Values | Effect |
| --- | --- | --- | --- |
| 5.1.1 | Temperature band | Tropical, temperate, cool, alpine, polar | Selects weathering type, lichen palette and plant cover. |
| 5.1.2 | Moisture | 0 to 1 | Drives chemical weathering, rust, streaks and growth. |
| 5.1.3 | Freeze-thaw cycles | 0 to over 100 per year | Drives frost shattering. Needs moisture above zero. |
| 5.1.4 | Salt exposure | None, coastal, arid | Enables honeycomb hollows and coastal banding. |
| 5.1.5 | Snow persistence | 0 to 1 | Keeps lichen off bases and gullies. |
| 5.1.6 | Wind exposure | 0 to 1 | Strips fine material and limits plant cover. |

### 5.2. Ice mode

One value per location per stage.

| ID | Mode | Action |
| --- | --- | --- |
| 5.2.1 | None | Weathered material stays unless another agent strips it. |
| 5.2.2 | Sheet | Ice overrides from above. It removes loose rock, smooths, and streamlines along its flow. |
| 5.2.3 | Valley | Ice works from valley sides and heads. It steepens instead of smoothing. |
| 5.2.4 | Above ice | The summit stood out of the ice. Frost only, no scraping. |

### 5.3. Sheet ice parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 5.3.1 | Flow direction | 0 to 360 degrees | Sets the asymmetry of every knob and the trend of grooves, drumlins and boulder trains. |
| 5.3.2 | Abrasion intensity | 0 to 1 | Depth of smoothing on up-ice faces. |
| 5.3.3 | Plucking intensity | 0 to 1 | How many joint blocks are pulled from down-ice faces. |
| 5.3.4 | Debris load | 0 to 1 | Amount of till and number of erratics left behind. |

### 5.4. Valley ice parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 5.4.1 | Trough depth | 300 to 4,000 ft | Depth of the U-shaped valley. |
| 5.4.2 | Trough width | 0.25 to 2 miles | Width of the valley floor and walls. |
| 5.4.3 | Cirque count | 0 to many | Number of bowls cut into the heads of valleys. |
| 5.4.4 | Cirque aspect preference | Compass direction, with a strength from 0 to 1 | Bowls favor the shaded, snow-collecting side. |
| 5.4.5 | Ice surface height | Elevation | Below it, rock is smoothed. Above it, rock is frost-shattered (mode 5.2.4). |

### 5.5. Stage

| ID | Field | Values |
| --- | --- | --- |
| 5.5.1 | Weathering type | Chemical, frost, minimal |
| 5.5.2 | Weathering intensity | 0 to 1 |
| 5.5.3 | Ice mode | From 5.2 |
| 5.5.4 | Stripping amount | 0 to 1 |
| 5.5.5 | Stripping agent | Water, wind, gravity, ice |

### 5.6. Stage list

- 5.6.1. A history holds one to four stages, applied in order.
- 5.6.2. A later stage overprints an earlier one. Rounding applied before sheet ice is mostly erased; rounding applied after it remains.
- 5.6.3. The last stage should agree with the present climate in 5.1.

### 5.7. Relief

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 5.7.1 | Relief | 50 to 5,000 ft | Height between valley floors and summits. |
| 5.7.2 | Slope distribution | Gentle to steep | Steep ground sheds debris; flat ground keeps it. |
| 5.7.3 | Coast | On or off | Adds wave-washed zones, beach boulders and banding. |
| 5.7.4 | Drainage density | 0 to 1 | Number of stream lines available to the incise operator. |

### 5.8. Accumulated dials (derived)

These summarize the stage list and are read by later sections.

- 5.8.1. Rounding: surviving chemical weathering.
- 5.8.2. Shattering: surviving frost breakage.
- 5.8.3. Stripping: fraction of loose material removed.
- 5.8.4. Surface age: how long each face has been exposed since it was last scraped, broken or peeled.

## 6. Operators

Eight operators act on the fractured rock body, and a landscape is the result of applying them in stage order. Each stage in 5.5 maps to one or more of them.

### 6.1. Operator list

| ID | Operator | Triggered by | Action | Leaves behind |
| --- | --- | --- | --- | --- |
| 6.1.1 | Rot | Chemical weathering | Advances a weathering front inward from the surface and from every joint. | Rounded cores of sound rock in a sandy mass |
| 6.1.2 | Strip | Stripping amount above 0 | Removes rotted and loose material. | Exposed tors and boulders; grus in low ground |
| 6.1.3 | Scrape | Sheet ice | Removes all loose rock, abrades up-ice faces, plucks joint blocks from down-ice faces. | Polished asymmetric knobs, till, erratics |
| 6.1.4 | Carve | Valley ice | Cuts troughs and cirques and sharpens the divides between them. | U-shaped valleys, bowls, knife ridges, horns |
| 6.1.5 | Shatter | Frost | Breaks rock along joints and at exposed edges. | Angular blocks, talus, summit block fields |
| 6.1.6 | Peel | Sheeting strength above 0 | Detaches patches of the outer shells. | Scars, arches, overhangs, slab debris |
| 6.1.7 | Incise | Running water | Cuts along joints, fracture zones and weak dikes. | Potholes, chutes, slots, gorges |
| 6.1.8 | Transport | Any loose block | Moves blocks by gravity, ice or water. | Sorted, rounded or scattered deposits |

### 6.2. Rot parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 6.2.1 | Front depth | 0 to over 100 ft | How far weathering reaches below the surface. |
| 6.2.2 | Joint preference | 0 to 1 | High values make the front run far down joints and little into solid rock. |
| 6.2.3 | Corner rounding radius | Up to half the block size | At the maximum, blocks become spheres. |

### 6.3. Strip parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 6.3.1 | Fraction removed | 0 to 1 | From soil-covered hill at 0 to bare boulders at 1. |
| 6.3.2 | Agent | Water, wind, gravity, ice | Water leaves grus fans; wind leaves a clean sandy floor. |
| 6.3.3 | Slope bias | 0 to 1 | High values strip summits and slopes first and leave fill in hollows. |

### 6.4. Scrape and carve parameters

These use 5.3 and 5.4 directly.

- 6.4.1. Plucking removes whole joint-bounded blocks, so the down-ice face is stepped at the joint spacing.
- 6.4.2. Abrasion depth falls off in the lee of obstacles.

### 6.5. Shatter parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 6.5.1 | Intensity | 0 to 1 | From freeze-thaw cycles times moisture. |
| 6.5.2 | Edge preference | 0 to 1 | High values attack cliff edges and ridge crests first. |
| 6.5.3 | New fracture rate | 0 to 1 | Breaks beyond existing joints, giving irregular angular pieces. |

### 6.6. Peel parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 6.6.1 | Fraction removed | 0 to 1 | Share of each shell that has fallen away. |
| 6.6.2 | Patch size | 10 to 1,000 ft | Size of each missing piece. |
| 6.6.3 | Steepness bias | 0 to 1 | High values peel cliffs and leave gentle domes intact. |
| 6.6.4 | Undercut bias | 0 to 1 | High values remove the lower part of a shell first, leaving arches and roofs. |

### 6.7. Incise parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 6.7.1 | Depth | 0 to 300 ft | Depth of slots and gorges. |
| 6.7.2 | Weak-line following | 0 to 1 | High values lock streams onto joints and dikes, giving straight reaches and right-angle bends. |
| 6.7.3 | Pothole density | 0 to 1 | Round drilled basins in stream beds. |

### 6.8. Transport parameters

| ID | Mode | Distance | Effect on the block |
| --- | --- | --- | --- |
| 6.8.1 | None | 0 | Block stays in its joint-grid position. |
| 6.8.2 | Gravity | To the slope base | Stays angular; largest blocks travel farthest. |
| 6.8.3 | Ice | Feet to many miles, along flow direction | Edges blunted, some faces flattened and scratched. |
| 6.8.4 | Water | Along channels | Rounded and sorted by size. |

### 6.9. Example orderings

- 6.9.1. New Hampshire: rot, scrape, peel, shatter, gravity transport.
- 6.9.2. Dartmoor: rot, shatter, strip.
- 6.9.3. Matobo Hills: rot, strip.
- 6.9.4. Patagonia: carve, shatter, gravity transport.

## 7. Landform branches

The joint regime in 3.3 selects one of three positive branches: dome, block or pinnacle. Ice-carved forms, linear clefts and low-relief surfaces are added on top of whichever branch applies.

### 7.1. Dome branch (wide joints)

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 7.1.1 | Footprint diameter | 300 ft to 2 miles | Overall size. |
| 7.1.2 | Height | 50 to 3,000 ft | Low values give flush rock pavements; high values give sugarloaf towers. |
| 7.1.3 | Elongation | 1 to 4 | Ratio of length to width. Above 2 gives a whaleback. |
| 7.1.4 | Convexity | 0 to 1 | From a low arch to a steep-sided bell. |
| 7.1.5 | Summit flatness | 0 to 1 | Size of the level top. |
| 7.1.6 | Shell removal | From 6.6.1 | Stepped slab edges and scars. |
| 7.1.7 | Base type | Flared, talus apron, soil-buried, slab apron | How the dome meets the ground. |
| 7.1.8 | Ice asymmetry | 0 to 1, sheet ice only | A smooth ramp up-ice and a plucked cliff down-ice. |
| 7.1.9 | Cut face | On or off, valley ice only | One side sheared off along a vertical joint, giving a half-dome. |

### 7.2. Block branch (medium joints)

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 7.2.1 | Block dimensions | From 3.1.3 on each axis | Size and proportion of each unit. |
| 7.2.2 | Stack height | 1 to 10 blocks, 10 to 100 ft | Height of the outcrop. |
| 7.2.3 | Footprint | 20 to 1,000 ft | Extent of the outcrop. |
| 7.2.4 | Collapse fraction | 0 to 1 | Share of blocks that have toppled and lie around the base. |
| 7.2.5 | Rounding | From 5.8.1 | See 7.2.7. |
| 7.2.6 | Stripping | From 5.8.3 | See 7.2.7. |

7.2.7. Rounding and stripping together decide the form:

| Rounding | Stripping | Result |
| --- | --- | --- |
| Low | High | Castle: square-edged stacked blocks with open clefts |
| Medium | Medium to high | Tor: rounded stacked blocks on a hilltop |
| High | High | Boulder pile: a heap of separate rounded boulders, some balanced |
| Any | Low | Soil-covered hill with a few rounded tops showing |

7.2.8. With sheet ice, the block branch becomes low scoured knobs with rock basins and ponds between them, each knob smooth up-ice and stepped down-ice.

### 7.3. Pinnacle branch (close vertical joints)

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 7.3.1 | Column spacing | 3 to 30 ft | Width of each spire or fin. |
| 7.3.2 | Height | 30 to 3,000 ft | Height of the cluster. |
| 7.3.3 | Taper | 0 to 1 | From parallel-sided columns to pointed needles. |
| 7.3.4 | Fin ratio | 0 to 1 | High values join columns into thin walls along one joint set. |
| 7.3.5 | Summit shape | Rounded, blocky, pointed | Rounded with high rounding; pointed with high shattering. |
| 7.3.6 | Gully depth | 0 to 1 | Depth of the clefts between columns. |
| 7.3.7 | Clustering | 0 to 1 | From scattered single spires to a dense massif. |

7.3.8. High rounding with no ice gives the humid pinnacle look of Huangshan. High shattering with valley ice gives the alpine spire look of Patagonia.

### 7.4. Ice-carved forms

These apply in ice modes 5.2.3 and, more weakly, 5.2.2.

| ID | Form | Key parameters |
| --- | --- | --- |
| 7.4.1 | Trough or notch | Depth, width, wall steepness, floor flatness |
| 7.4.2 | Cirque | Diameter, headwall height, lip height, aspect |
| 7.4.3 | Knife ridge | Length, crest sharpness, notch count |
| 7.4.4 | Horn | Number of faces (3 or 4), height |
| 7.4.5 | Hanging valley | Height of the step above the main floor |
| 7.4.6 | Rock step | Height and count of steps along a valley floor |

### 7.5. Linear clefts

| ID | Form | Source |
| --- | --- | --- |
| 7.5.1 | Joint-controlled valley | Fracture zone (3.4) |
| 7.5.2 | Slot gorge | Eroded basalt dike (4.1.4) or single master joint |
| 7.5.3 | Rectangular drainage | Streams following two joint sets, with right-angle bends |

### 7.6. Low-relief surfaces

| ID | Form | Conditions |
| --- | --- | --- |
| 7.6.1 | Rock pavement | Wide joints, low relief, full stripping |
| 7.6.2 | Grus flat | Rounding above 0, partial stripping; sandy level floor between outcrops |
| 7.6.3 | Block field | High shattering on a flat summit |

## 8. Outcrop-scale features

Outcrop features are the 3 to 300 ft details that sit on a landform, and most need true 3D geometry because they overhang. Each is produced by a named operator acting on the fractures.

### 8.1. Features from sheeting and peeling

| ID | Feature | Description | Key parameters |
| --- | --- | --- | --- |
| 8.1.1 | Slab | Smooth inclined face of one shell | Angle, extent |
| 8.1.2 | Scar | Pale patch where a shell fell away | Size, surface age |
| 8.1.3 | Step | Edge of a shell, a few inches to 30 ft high | Height, from shell thickness |
| 8.1.4 | Roof | Overhang under a remaining shell | Depth, length |
| 8.1.5 | Arch | Shell with its lower part gone, still attached at both ends | Span, rise |
| 8.1.6 | Flake | Partly detached plate standing off the face | Thickness, gap width |

### 8.2. Features from vertical joints

| ID | Feature | Description | Key parameters |
| --- | --- | --- | --- |
| 8.2.1 | Crack | Joint opened from hairline to a few feet | Width, length, straightness |
| 8.2.2 | Chimney | Joint widened enough to enter | Width 2 to 10 ft, depth |
| 8.2.3 | Gully | Eroded joint or fracture zone running down a face | Width, debris fill |
| 8.2.4 | Inside corner | Two joint faces meeting inward | Angle |
| 8.2.5 | Outside edge | Two joint faces meeting outward | Sharpness |
| 8.2.6 | Ledge | Horizontal bench at a joint or shell edge | Width, continuity |
| 8.2.7 | Plucked step | Blocky stair on a down-ice face | Step size, from joint spacing |

### 8.3. Features from rot and stripping

| ID | Feature | Description | Key parameters |
| --- | --- | --- | --- |
| 8.3.1 | Balanced rock | Rounded block resting on a small contact | Block size, contact area |
| 8.3.2 | Perched block | Block left on a pedestal or ledge | Size, overhang |
| 8.3.3 | Split boulder | Boulder parted along one joint | Gap width |
| 8.3.4 | Weathering pit | Flat-floored basin on a level surface, 0.5 to 15 ft across, up to 3 ft deep | Diameter, depth, overflow notch |
| 8.3.5 | Runnel | Smooth channel down a slope, often leading from a pit | Width, depth, spacing |
| 8.3.6 | Flared slope | Concave, overhanging base of a dome or boulder, 3 to 40 ft high | Height, overhang |
| 8.3.7 | Honeycomb hollows | Clustered cavities from inches to several feet | Cell size, depth; needs salt |
| 8.3.8 | Boulder cave | Space between and under stacked boulders | Passage size |

### 8.4. Features from ice

| ID | Feature | Description | Key parameters |
| --- | --- | --- | --- |
| 8.4.1 | Polish patch | Glossy, reflective surface remnant | Coverage, gloss |
| 8.4.2 | Grooves and scratches | Parallel lines along the flow direction | Depth, spacing |
| 8.4.3 | Crescent marks | Rows of curved chips across the flow direction | Size, spacing |
| 8.4.4 | Streamlined knob | Smooth up-ice ramp and plucked down-ice step | Length, height |
| 8.4.5 | Rock basin | Scoured hollow, often holding a pond | Diameter, depth |

### 8.5. Features from water and frost

| ID | Feature | Description | Key parameters |
| --- | --- | --- | --- |
| 8.5.1 | Pothole | Round drilled basin in a stream bed | Diameter, depth |
| 8.5.2 | Chute | Smooth water-worn channel on a slab | Width, length |
| 8.5.3 | Waterfall step | Drop at a joint or shell edge | Height |
| 8.5.4 | Frost-wedged block | Block pried partly out of a face | Displacement |
| 8.5.5 | Talus cave | Space under fallen blocks at a cliff base | Passage size |

## 9. Props and debris

Every loose rock is cut from the bedrock’s joint grid and then run through the same operators plus a transport step. This keeps props matched to the cliffs they sit under.

### 9.1. Block source

| ID | Source | Resulting shape |
| --- | --- | --- |
| 9.1.1 | Joint-grid cell | Rough cube or rectangular prism |
| 9.1.2 | Sheet fragment | Flat slab or plate |
| 9.1.3 | Vertical-joint column | Long prism |
| 9.1.4 | Frost fragment | Irregular angular piece, including wedges |
| 9.1.5 | Corestone | Rounded block, near-spherical at high rounding |

### 9.2. Parameters per prop

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 9.2.1 | Size | By class (9.3) | Capped by joint spacing; a block cannot exceed the gap between fractures. |
| 9.2.2 | Proportions | Three axis lengths | From the source in 9.1. |
| 9.2.3 | Roundness | 0 to 1 | 0 is freshly broken; 1 is a smooth ellipsoid. |
| 9.2.4 | Face count | 4 to 12 | Number of flat fracture faces before rounding. |
| 9.2.5 | Surface type | Fresh, weathered, polished, water-worn | From the last operator applied. |
| 9.2.6 | Cracked | 0 to 1 | Chance of a visible split. |
| 9.2.7 | Burial depth | 0 to 0.8 of height | How far the block sits in the ground. |
| 9.2.8 | Inclusion carry-over | On or off | The block shows whatever dikes or veins crossed its source position. |

### 9.3. Size classes

| ID | Class | Size |
| --- | --- | --- |
| 9.3.1 | Grus | Coarse sand to fine gravel; loose angular crystal grains |
| 9.3.2 | Gravel | Under 2.5 in |
| 9.3.3 | Cobble | 2.5 to 10 in |
| 9.3.4 | Boulder | 10 in to 13 ft |
| 9.3.5 | Large block | Over 13 ft, up to about 80 ft |

### 9.4. Deposit types

| ID | Deposit | Placement | Block character |
| --- | --- | --- | --- |
| 9.4.1 | Talus | Against cliff bases at about 33 to 38 degrees, as sheets or as cones below gullies | Angular; largest at the bottom |
| 9.4.2 | Slab debris | Directly below a sheeting scar | Flat plates, often stacked or leaning |
| 9.4.3 | Corestones | In their original joint-grid positions, aligned with the bedrock joints | Rounded |
| 9.4.4 | Erratic | Anywhere, including hilltops and ledges | Blunted edges; may be a rock type foreign to the site |
| 9.4.5 | Boulder train | A fan of erratics spreading down-ice from one source | As erratics, shrinking with distance |
| 9.4.6 | Till | A blanket over low ground | All sizes mixed in a fine matrix; partly rounded |
| 9.4.7 | Block field | Continuous cover on flat high summits | Angular; little fine material |
| 9.4.8 | Stream boulders | In channels | Rounded; sorted by size along the flow |
| 9.4.9 | Grus fan or flat | Below weathered outcrops and in basins | Coarse sand |
| 9.4.10 | Beach boulders | Wave zone, with the coast toggle on | Well rounded and clean |
| 9.4.11 | Toppled blocks | Around tors and castles | Same shape as the standing blocks |

### 9.5. Scatter parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 9.5.1 | Density | 0 to 1 | Ground coverage. |
| 9.5.2 | Size distribution | Exponent | Steeper values give many small pieces and few large. |
| 9.5.3 | Clustering | 0 to 1 | From even spread to tight groups. |
| 9.5.4 | Slope alignment | 0 to 1 | Long axes turned down-slope or along flow. |
| 9.5.5 | Source distance falloff | 0 to 1 | How quickly density drops away from the source cliff or outcrop. |

### 9.6. Volume rule

9.6.1. Talus and slab debris volume is derived from the rock removed by the peel and shatter operators above that spot, less whatever ice or water carried away.

## 10. Surface weathering and staining

Surface effects are derived from masks computed on the finished geometry, not chosen directly. The climate in 5.1 and the last operators applied decide which effects are available.

### 10.1. Masks

| ID | Mask | Meaning |
| --- | --- | --- |
| 10.1.1 | Surface age | 0 for a fresh break, 1 for a long-exposed face. Reset by peel, shatter, scrape and transport. |
| 10.1.2 | Moisture | Runoff accumulation down the geometry, plus seep lines at joints and shell edges. |
| 10.1.3 | Exposure | Sun and wind by facing direction and openness. |
| 10.1.4 | Shelter | Under roofs and overhangs, away from rain. |
| 10.1.5 | Abrasion | Where ice, water or moving debris has scoured. |
| 10.1.6 | Ground and snow line | Height above present soil and above late-lying snow. |

### 10.2. Effects

| ID | Effect | Appearance | Driven by | Parameters |
| --- | --- | --- | --- | --- |
| 10.2.1 | Fresh fracture | Bright, sparkly, sharp-edged; true rock color | Low surface age | Brightness |
| 10.2.2 | Aged dulling | Flatter and darker; edges softened | High surface age | Amount |
| 10.2.3 | Granular surface | Rough, with hard grains standing proud and feldspar gone chalky | Rounding; coarse grain | Roughness, chalkiness |
| 10.2.4 | Rust stain | Orange to brown, strongest along joints and below seeps | Moisture; dark mineral fraction | Intensity, spread |
| 10.2.5 | Dark water streak | Near-black vertical stripes down faces | Moisture mask on steep rock | Width, darkness, length |
| 10.2.6 | Pale washed streak | Light stripes where runoff keeps growth off | Moisture mask with high lichen cover | Width, contrast |
| 10.2.7 | Desert varnish | Dark brown to black glossy coating | Arid climate; high surface age | Coverage, darkness |
| 10.2.8 | Glacial polish | Glossy, reflective, in remnant patches | Abrasion mask from ice; low later weathering | Coverage, gloss |
| 10.2.9 | Hard rind | A tougher, darker skin that breaks to show paler, softer rock | Arid or seasonally dry climate | Thickness, breach fraction |
| 10.2.10 | Flaking | Thin plates lifting and leaving shallow pale scars | 3.6.1; heating and wetting cycles | Flake size, coverage |
| 10.2.11 | Soil line | A paler or stained band at the base where soil has been lowered | Stripping after rot | Band height |
| 10.2.12 | Salt bleaching | Whitish crust and powder in sheltered spots | Salt exposure; shelter mask | Coverage |
| 10.2.13 | Wet darkening | The whole rock darker and more saturated when wet | Current weather | Amount |

### 10.3. Rules

- 10.3.1. Fresh scars always read paler than the face around them, and fade as surface age rises.
- 10.3.2. Rust and dark streaks both follow the moisture mask but start at different points. Rust starts at joints; dark streaks start at the top edge of a face.
- 10.3.3. Polish survives longest on fine-grained rock and under former soil or till cover.

## 11. Lichen, moss and plants

Growth needs a stable surface and some moisture, so its cover tracks surface age. Climate selects the palette.

### 11.1. Lichen types

| ID | Type | Appearance | Climate | Placement |
| --- | --- | --- | --- | --- |
| 11.1.1 | Map lichen | Yellow-green patches with black outlines | Cool, alpine | Open, exposed faces |
| 11.1.2 | Gray crust | Gray to gray-green film, patchy to continuous | Cool to temperate | Almost any stable face |
| 11.1.3 | Orange lichen | Bright orange patches | Any | Bird perches, summits, coastal rock |
| 11.1.4 | Rock tripe | Leathery brown-black flaps attached at one point | Cool, humid | Cliffs and boulder sides |
| 11.1.5 | Green rosette | Pale green leafy circles, flat to the rock | Temperate, sunny | Sunlit slabs and boulder tops |
| 11.1.6 | Black crust | Thin black film | Coastal, or wet seeps | Tide line; runoff margins |

### 11.2. Lichen parameters

| ID | Parameter | Range | Effect |
| --- | --- | --- | --- |
| 11.2.1 | Total cover | 0 to 1; derived from surface age, moisture and stability | At 1 the true rock color is mostly hidden. |
| 11.2.2 | Type mix | Weights per type in 11.1 | Set by the temperature band, then adjustable. |
| 11.2.3 | Patch size | 0.5 in to 3 ft | Small separate dots up to merged sheets. |
| 11.2.4 | Patch merging | 0 to 1 | High values join patches into a mosaic. |
| 11.2.5 | Facing preference | Direction and strength per type | Some types favor shade, others sun. |

### 11.3. Exclusion rules

- 11.3.1. No lichen on surfaces with surface age near 0.
- 11.3.2. No lichen in active runoff channels.
- 11.3.3. No lichen on moving talus or scree.
- 11.3.4. No lichen below the late snow line.
- 11.3.5. Little lichen in very arid settings, where varnish takes its place.
- 11.3.6. In tropical settings, dark algae and bacterial films replace most lichen.

### 11.4. Coastal banding

With the coast toggle on, bands stack upward from the water:

1. Black band at the tide line.
2. Orange band in the spray zone.
3. Gray band above.

### 11.5. Moss and films

| ID | Type | Placement | Parameters |
| --- | --- | --- | --- |
| 11.5.1 | Moss | Joints, seeps, shaded bases, ledges | Cover, thickness |
| 11.5.2 | Algae film | Wet faces; dominant in the tropics | Cover, darkness |

### 11.6. Plants

| ID | Feature | Description | Parameters |
| --- | --- | --- | --- |
| 11.6.1 | Joint-line growth | Grass, shrubs and trees rooted in cracks, forming lines along the joint grid | Soil depth in joints, plant size |
| 11.6.2 | Ledge garden | Soil and plants on benches | Ledge width threshold |
| 11.6.3 | Soil mat | Islands of turf or shrubs on a bare dome, often around weathering pits | Mat count, size |
| 11.6.4 | Stunted summit trees | Low wind-shaped conifers near tree line | Tree line elevation |
| 11.6.5 | Slab plants | Succulents or bromeliads rooted directly on rock | Tropical and arid only |

### 11.7. Seasonal cover (optional)

- 11.7.1. Snow patches persist in gullies and at shaded bases.
- 11.7.2. Ice flows form below seep lines in winter.

## 12. Gating rules and invalid combinations

Rock body and inclusion parameters are free under any history, while surface effects and many features are gated by ice mode and climate. A generator should reject or correct the combinations in 12.4.

### 12.1. Exclusive choices

- 12.1.1. Ice mode: one value per location per stage (5.2).
- 12.1.2. Dominant weathering type: one value per stage (5.5.1).
- 12.1.3. Joint regime: one value per location (3.3), varying across a body through 3.5.

### 12.2. Gates

| ID | Condition | Forces | Enables | Disables |
| --- | --- | --- | --- | --- |
| 12.2.1 | Sheet ice | Stripping to 1; flow direction required | Polish, grooves, plucked steps, erratics, till, rock basins | Tors, balanced rocks from rot, deep pits, flared slopes, grus flats |
| 12.2.2 | Valley ice | High relief; valley network required | Troughs, cirques, knife ridges, horns, half-dome cuts | The same features as 12.2.1 below the ice surface |
| 12.2.3 | No ice | Nothing | Tors, corestones, flared slopes, grus flats, deep pits | Polish, grooves, erratics, till |
| 12.2.4 | Rounding and stripping both above 0 | Nothing | Tors, boulder piles, balanced rocks | Nothing |
| 12.2.5 | Frost | Freeze-thaw cycles and moisture above 0 | Talus, block fields, frost-wedged blocks | Unavailable in the tropical band |
| 12.2.6 | Salt exposure | Nothing | Honeycomb hollows, salt bleaching, coastal banding | Nothing |
| 12.2.7 | Arid | Low moisture | Desert varnish, hard rind | Heavy lichen, moss, strong rust |
| 12.2.8 | Close vertical joints | Nothing | Pinnacles, fins | Large domes and continuous sheeting |

### 12.3. Soft couplings

- 12.3.1. Coarse grain raises the rounding rate and grus volume.
- 12.3.2. High dark mineral fraction raises rust intensity.
- 12.3.3. Wet climate lowers the resistance of basalt dikes.
- 12.3.4. Wide joint spacing raises the visible effect of sheeting.
- 12.3.5. High relief raises talus volume and lowers soil cover.

### 12.4. Combinations to reject

- 12.4.1. Glacial polish on a tor or rounded boulder pile.
- 12.4.2. Desert varnish alongside thick moss.
- 12.4.3. Map lichen on a tropical dome.
- 12.4.4. Heavy lichen on a fresh scar or on loose scree.
- 12.4.5. Deep grus on ice-scraped bedrock.
- 12.4.6. Angular fresh talus in a frost-free climate with no active peeling.
- 12.4.7. Erratics of foreign rock with ice mode none.
- 12.4.8. A loose block larger than the joint spacing of its source.
- 12.4.9. A dike that changes position or direction between a cliff and the boulders below it.

### 12.5. Order dependence

- 12.5.1. Rot then scrape gives clean, fresh bedrock with no rounding.
- 12.5.2. Scrape then rot gives ice-shaped forms with softened edges and thin grus.
- 12.5.3. Rot then shatter then strip gives rounded tors surrounded by angular fallen blocks.

## 13. Presets from reference sites

Ten presets span the parameter space, each tied to a real place that can be checked against photographs. Dial values are starting points for tuning.

### 13.1. Preset table

R is rounding (5.8.1), S is shattering (5.8.2), St is stripping (5.8.3).

| ID | Site | Joint regime | Stage list | R | S | St | Rock | Surface and growth |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 13.1.1 | Franconia Notch, New Hampshire | Wide to medium | Rot, sheet ice, frost | 0.1 | 0.6 | 1.0 | Pink, coarse | Gray crust and rock tripe; pale scars; large talus |
| 13.1.2 | Acadia, Maine | Medium to wide | Rot, sheet ice; coast on | 0.1 | 0.3 | 1.0 | Pink, coarse | Polish remnants; coastal banding |
| 13.1.3 | Yosemite, California | Wide | Valley ice, light frost | 0.1 | 0.4 | 1.0 | Light gray, medium | Dark water streaks; polish; half-dome cuts |
| 13.1.4 | Stone Mountain, Georgia | Wide | Rot, strip | 0.6 | 0 | 0.8 | Light gray, fine to medium | Weathering pits, runnels, soil mats |
| 13.1.5 | Rio de Janeiro domes | Wide, tall | Rot, strip; tropical | 0.6 | 0 | 0.9 | Gray, banded (granitic gneiss) | Black algae streaks; slab plants |
| 13.1.6 | Dartmoor, England | Medium | Rot, frost with strip | 0.6 | 0.4 | 0.6 | Gray, coarse, large feldspars | Heavy lichen; toppled blocks around tors |
| 13.1.7 | Matobo Hills, Zimbabwe | Medium to wide | Rot, strip | 0.9 | 0 | 0.8 | Gray to pink, coarse | Balanced rocks; colorful lichen |
| 13.1.8 | Joshua Tree, California | Medium | Rot, strip; arid | 0.8 | 0.1 | 0.8 | Tan, coarse | Light varnish; granular surface; grus flats |
| 13.1.9 | Huangshan, China | Close vertical | Rot, strip; humid | 0.6 | 0.2 | 0.9 | Pale pink-gray | Joint-line pines; moss; rounded summits |
| 13.1.10 | Torres del Paine, Patagonia | Close vertical | Valley ice, frost | 0 | 1.0 | 1.0 | Pale gray | Fresh faces; little growth; heavy talus |

### 13.2. Coverage

- 13.2.1. Sheeting with ice: 13.1.1, 13.1.3.
- 13.2.2. Sheeting without ice: 13.1.4, 13.1.5.
- 13.2.3. Deep weathering on medium joints: 13.1.6, 13.1.7, 13.1.8.
- 13.2.4. Close joints without ice: 13.1.9.
- 13.2.5. Close joints with ice and frost: 13.1.10.
- 13.2.6. Coast: 13.1.2.

## 14. Outputs by scale

Each scale tier gets its own representation, and all of them sample the same world-space fields so they agree where they meet.

### 14.1. Outputs per tier

| ID | Tier | Representation | Reads | Produces |
| --- | --- | --- | --- | --- |
| 14.1.1 | Landform | Heightfield or coarse volume | Sections 3, 5, 6, 7 | Base terrain, rock-type map, ice-flow map |
| 14.1.2 | Outcrop | Mesh or voxels with overhangs | Sections 3, 4, 6, 8 | Cliffs, tors, roofs, arches, clefts |
| 14.1.3 | Boulder | Individual meshes | Sections 3, 4, 6, 9 | Prop library and placements |
| 14.1.4 | Cobble and gravel | Instanced scatter or ground material | Section 9 | Scree, stream beds, grus |
| 14.1.5 | Surface | Texture and fine relief | Sections 2, 10, 11 | Rock material, stain and growth layers |

### 14.2. Shared fields

- 14.2.1. Joint field: positions and orientations of all joints, sampled by every tier.
- 14.2.2. Inclusion field: dikes, veins and blobs in world space (section 4).
- 14.2.3. Mineral field: grain and large-crystal placement in world space, so a boulder’s texture continues the cliff’s.
- 14.2.4. History masks: weathered depth, surface age, moisture, abrasion.

### 14.3. Consistency rules

- 14.3.1. One seed plus the parameter set reproduces the same result at every tier.
- 14.3.2. A prop records the world position it was cut from, and takes its texture and inclusions from that position.
- 14.3.3. Material removed at one tier appears as debris at another (9.6.1).
- 14.3.4. Flow direction, joint strike and slope are passed down to the surface tier so grooves, streaks and cracks line up with the large forms.

### 14.4. Exported masks

| ID | Mask | Use |
| --- | --- | --- |
| 14.4.1 | Rock type | Material selection where granite meets other rock |
| 14.4.2 | Surface age | Scar brightness, lichen cover |
| 14.4.3 | Moisture | Streaks, rust, moss, plant placement |
| 14.4.4 | Debris | Talus, till and grus placement |
| 14.4.5 | Soil depth | Plant placement and joint-line growth |

### 14.5. Outside this document

- 14.5.1. Layered rock (schist, gneiss, slate, sedimentary rock), which needs a tilted-layer parameter granite lacks.
- 14.5.2. Contacts between granite and other rock beyond the simple boundary in 2.5.
- 14.5.3. Full vegetation and soil systems beyond the rock-related placement in 11.6.
