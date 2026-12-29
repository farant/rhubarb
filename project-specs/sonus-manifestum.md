# Sound manifest

Ambient sounds for the granite / white pine / red spruce / sugar maple environment, by season.

Status: DRAFT, 2026-12-23. Freesound pages checked 2026-12-23 (licence, format, length); 14 files downloaded by Fran the same day, originals kept unedited outside git. The National Park Service pages on home.nps.gov did not load that day and are unverified. Nothing here has been judged by ear yet.

## Format

- One sound per `### id` heading, followed by one `- key: value` line per field.
- Every entry has every field, in the same order. `unknown` means not established; `none` means does not apply.
- Lists are separated by a comma and a space.
- `season`, `time`, `trees` and `weather` say when the game should play the sound, not when it was recorded. They are design choices, open to revision.

Fields and allowed values:

- `layer`: `bed` (continuous), `call` (one-shot, triggered at intervals), `chorus` (continuous animal bed)
- `season`: `spring`, `summer`, `fall`, `winter`
- `time`: `dawn`, `day`, `dusk`, `night`, `any`; set by the height of the sun, not the clock, so that winter nights run long
- `trees`: `white pine`, `red spruce`, `sugar maple`, `any`, `none` (open ground or water)
- `weather`: `calm`, `breeze`, `strong wind`, `storm`, `ice`, `any`
- `source`: page the file is downloaded from
- `author`: person or body to credit
- `license`: `public domain`, `CC0`, `CC BY 4.0`
- `credit`: `required`, `requested`, `optional`
- `license checked`: `sound page` (license read for this exact file) or `library page` (the library states it for all its files; check the sound's own page when downloading)
- `length`: minutes:seconds
- `recorded in`: place of recording
- `notes`: known problems and editing needs
- `status`: `candidate`, `downloaded`, `accepted`, `rejected`
- `downloaded`: date as YYYY-MM-DD, or `none`
- `sha256`: hash of the original download, or `none`

Keep the original download unedited, and save a copy of the license page with it.

## Season and time of day

Derived from the entries below; if they disagree, the entries are right. Sounds marked `any` for time play around the clock and are listed once per season.

**spring**

- any: bed_pine_wind_strong, bed_stream, call_thunder
- dawn: chorus_dawn_wetland, chorus_dawn_forest, call_hermit_thrush, call_wood_thrush, call_ruffed_grouse
- day: call_ruffed_grouse, call_canada_geese, call_red_squirrel, call_crow, call_chickadee, call_golden_crowned_kinglet, call_red_breasted_nuthatch, call_raven
- dusk: chorus_peepers, chorus_evening, call_hermit_thrush, call_wood_thrush, call_snipe, call_loon, call_canada_geese, call_coyotes
- night: chorus_peepers, call_snipe, call_loon, call_barred_owl, call_coyotes

**summer**

- any: bed_pine_wind_strong, bed_maple_leaves_summer, bed_stream, call_thunder
- dawn: chorus_dawn_forest, call_hermit_thrush, call_wood_thrush
- day: bed_forest_day, call_red_squirrel, call_crow, call_chickadee, call_golden_crowned_kinglet, call_red_breasted_nuthatch, call_raven
- dusk: chorus_evening, chorus_crickets, call_hermit_thrush, call_wood_thrush, call_loon, call_coyotes
- night: bed_night_air_summer, chorus_crickets, chorus_crickets_loop, chorus_crickets_katydids, call_loon, call_barred_owl, call_coyotes

**fall**

- any: bed_pine_wind_strong, bed_leaves_falling_fall, bed_dry_leaves_wind_fall, bed_stream
- dawn: nothing yet
- day: call_canada_geese, call_red_squirrel, call_crow, call_chickadee, call_golden_crowned_kinglet, call_red_breasted_nuthatch, call_raven
- dusk: chorus_crickets, call_canada_geese, call_coyotes
- night: chorus_crickets, chorus_crickets_loop, call_barred_owl, call_coyotes, call_great_horned_owl

**winter**

- any: bed_conifer_wind_winter, bed_pine_wind_strong, bed_ice_branches_winter
- dawn: nothing yet
- day: call_red_squirrel, call_crow, call_chickadee, call_golden_crowned_kinglet, call_red_breasted_nuthatch, call_raven
- dusk: call_coyotes
- night: bed_forest_night_winter, call_coyotes, call_great_horned_owl

How the day should move:

- Dawn is the busiest time from spring to midsummer, and nearly empty in winter.
- Day thins out to single calls over wind.
- Dusk belongs to the thrushes, then hands over to frogs in spring and crickets from late summer.
- Night drops the songbirds entirely. Lower the wind too, since it often dies after sunset, and let owls and coyotes carry from far off.
- Crossfade between times over several minutes instead of switching.

## Beds

### bed_conifer_wind_winter
- layer: bed
- season: winter
- time: any
- trees: white pine, red spruce
- weather: breeze
- source: https://freesound.org/people/lwdickens/sounds/259968/
- author: lwdickens
- license: CC0
- credit: optional
- license checked: sound page
- length: 1:23
- recorded in: Banff, Alberta
- notes: mainly conifers, recorded from a porch near a playground and parking lot; check for human noise
- status: downloaded
- downloaded: 2026-12-23
- sha256: 534abc0ff6571bcfc5f29a92794b586ce9e781692d6d316877d35c6b678210aa

### bed_pine_wind_strong
- layer: bed
- season: spring, summer, fall, winter
- time: any
- trees: white pine, red spruce
- weather: strong wind
- source: https://freesound.org/people/FunWithSound/sounds/390740/
- author: FunWithSound
- license: CC0
- credit: optional
- license checked: sound page
- length: 1:25
- recorded in: unknown
- notes: MP3 from a voice recorder, with some wind on the microphone; wind eases near the end; MP3, 116 kbps, 44.1 kHz: needs an MP3 decoder we do not have
- status: candidate
- downloaded: none
- sha256: none

### bed_maple_leaves_summer
- layer: bed
- season: summer
- time: any
- trees: sugar maple
- weather: breeze
- source: https://freesound.org/people/Borgory/sounds/751473/
- author: Borgory
- license: CC0
- credit: optional
- license checked: sound page
- length: 2:27
- recorded in: unknown
- notes: page describes it as two-channel mono; species of tree not stated; 48 kHz 24-bit
- status: downloaded
- downloaded: 2026-12-23
- sha256: d7613e71941a2b94b80fa5db3883cf263b7e23d48090773d31552bad5065dc95

### bed_leaves_falling_fall
- layer: bed
- season: fall
- time: any
- trees: sugar maple
- weather: calm
- source: https://freesound.org/people/Mjeno/sounds/405134/
- author: Mjeno
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:20
- recorded in: Germany
- notes: author says it loops seamlessly; short, so repetition may show
- status: downloaded
- downloaded: 2026-12-23
- sha256: 131caabb692ce91e1a4500f3f52ba447d5b670e1580b30f01af9fa53edd37411

### bed_dry_leaves_wind_fall
- layer: bed
- season: fall
- time: any
- trees: sugar maple
- weather: strong wind
- source: https://freesound.org/people/Stek59/sounds/457318/
- author: Stek59
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:43
- recorded in: unknown
- notes: leaves blowing over a sidewalk, so it may sound hard underneath; possible rain in background
- status: downloaded
- downloaded: 2026-12-23
- sha256: 72e74a590971bfd087130a309564e0715fdebbc3076f7e525d1621bcacaf8ef7

### bed_ice_branches_winter
- layer: bed
- season: winter
- time: any
- trees: sugar maple
- weather: ice
- source: https://freesound.org/people/daveincamas/sounds/65247/
- author: daveincamas
- license: CC BY 4.0
- credit: required
- license checked: sound page
- length: 2:29
- recorded in: unknown
- notes: ice-covered branches crackling in wind with light snow, winter solstice 2008
- status: downloaded
- downloaded: 2026-12-23
- sha256: 9fac52795ae8ee5046daf0e9e70b66f35f21fa61e9fa6a14fe0b5ae309b5d339

### bed_stream
- layer: bed
- season: spring, summer, fall
- time: any
- trees: none
- weather: any
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#environmental
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Black Canyon Trail, Rocky Mountain National Park
- notes: listed as "Stream Soundscape"; place it at the water rather than mixing it everywhere
- status: candidate
- downloaded: none
- sha256: none

### bed_forest_day
- layer: bed
- season: summer
- time: day
- trees: red spruce, white pine
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#environmental
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Lawn Lake, Rocky Mountain National Park
- notes: listed as "Forest Soundscape"; listen for western birds
- status: candidate
- downloaded: none
- sha256: none

### bed_night_air_summer
- layer: bed
- season: summer
- time: night
- trees: any
- weather: calm
- source: https://freesound.org/people/leonelmail/sounds/578274/
- author: leonelmail
- license: CC0
- credit: optional
- license checked: sound page
- length: 5:00
- recorded in: upstate New York
- notes: midsummer night with no insects; quiet base to put frogs, owls and crickets on; MP3, 128 kbps, 44.1 kHz: needs an MP3 decoder we do not have
- status: candidate
- downloaded: none
- sha256: none

### bed_forest_night_winter
- layer: bed
- season: winter
- time: night
- trees: any
- weather: calm
- source: https://freesound.org/s/378048/
- author: bajko
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:51
- recorded in: Svaty Jur, Slovakia
- notes: near silence; one commenter doubted it sounds like a forest
- status: downloaded
- downloaded: 2026-12-23
- sha256: 1a74f77df4d6594e44e84d7394153cab5dab21378872088c04c5730237b6ad48

## Choruses

### chorus_dawn_wetland
- layer: chorus
- season: spring
- time: dawn
- trees: none
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#temporal
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Moraine Park, Rocky Mountain National Park
- notes: listed as "Dawn Wetland Soundscape"; listen for western birds
- status: candidate
- downloaded: none
- sha256: none

### chorus_peepers
- layer: chorus
- season: spring
- time: dusk, night
- trees: none
- weather: calm
- source: https://freesound.org/people/BudJillett/sounds/184950/
- author: BudJillett
- license: CC BY 4.0
- credit: required
- license checked: sound page
- length: 2:35
- recorded in: South Berwick, Maine
- notes: vernal pool, with a few wood frogs; place it near ponds and wet hollows; 44.1 kHz; a page comment says sound is only in the left channel
- status: downloaded
- downloaded: 2026-12-23
- sha256: 193f6b69f54400c6e3e15e447c8a5d55d4e16d6a2bd9412eae9754600bb77764

### chorus_dawn_forest
- layer: chorus
- season: spring, summer
- time: dawn
- trees: any
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#temporal
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Sun Valley Trail, Rocky Mountain National Park
- notes: listed as "Dawn Soundscape"; stand-in until a local dawn chorus is recorded; listen for western birds
- status: candidate
- downloaded: none
- sha256: none

### chorus_evening
- layer: chorus
- season: spring, summer
- time: dusk
- trees: any
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#temporal
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Moraine Park, Rocky Mountain National Park
- notes: listed as "Evening Soundscape"; listen for western birds
- status: candidate
- downloaded: none
- sha256: none

### chorus_crickets
- layer: chorus
- season: summer, fall
- time: dusk, night
- trees: any
- weather: calm
- source: https://freesound.org/people/yfjesse/sounds/424151/
- author: yfjesse
- license: CC0
- credit: optional
- license checked: sound page
- length: 5:03
- recorded in: South Portland, Maine
- notes: main cricket bed for late summer and early fall; stop it at the first hard frost
- status: downloaded
- downloaded: 2026-12-23
- sha256: 41d1395e43c3cf4dd536bf34bab4f43a6f3c9850975b99b470b9c65ef34a2140

### chorus_crickets_loop
- layer: chorus
- season: summer, fall
- time: night
- trees: any
- weather: calm
- source: https://freesound.org/people/Sclolex/sounds/210540/
- author: Sclolex
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:38
- recorded in: Northport, New York
- notes: author says it loops; alternate with chorus_crickets
- status: downloaded
- downloaded: 2026-12-23
- sha256: cfba00fcf5b764e33e8fa846cf5f8182e846800ad99fb7bd14b3426e309177b3

### chorus_crickets_katydids
- layer: chorus
- season: summer
- time: night
- trees: sugar maple
- weather: calm
- source: https://freesound.org/people/widgetstudios/sounds/532301/
- author: widgetstudios
- license: CC0
- credit: optional
- license checked: sound page
- length: 3:28
- recorded in: French Creek State Park, Pennsylvania
- notes: dense woods recording, but loud katydid choruses are more southern than northern Vermont; use for warm nights or low valleys
- status: downloaded
- downloaded: 2026-12-23
- sha256: 477f16418fcedede2b69b69e368d3f48d3f211cc760b0d25ad7e0012c2cf7e17

## Calls

### call_hermit_thrush
- layer: call
- season: spring, summer
- time: dawn, dusk
- trees: red spruce, white pine
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-hermitthrush.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: Vermont's state bird; western recording, compare with a local one
- status: candidate
- downloaded: none
- sha256: none

### call_wood_thrush
- layer: call
- season: spring, summer
- time: dawn, dusk
- trees: sugar maple
- weather: calm
- source: https://freesound.org/people/kvgarlic/sounds/811136/
- author: kvgarlic
- license: CC0
- credit: optional
- license checked: sound page
- length: 7:45
- recorded in: Ava, Illinois
- notes: one bird staying in one place; long enough to cut many separate phrases
- status: downloaded
- downloaded: 2026-12-23
- sha256: a17856afa69d095f1eb274c624db89c3e16fc395a76bbb862584fdc1d266cca4

### call_ruffed_grouse
- layer: call
- season: spring
- time: dawn, day
- trees: sugar maple, white pine
- weather: calm
- source: https://home.nps.gov/yell/learn/photosmultimedia/sounds-ruffedgrouse.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Yellowstone National Park
- notes: confirm it is the drumming; if so it needs good low-frequency playback
- status: candidate
- downloaded: none
- sha256: none

### call_snipe
- layer: call
- season: spring
- time: dusk, night
- trees: none
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-wilsonssnipe.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: wet meadows only
- status: candidate
- downloaded: none
- sha256: none

### call_loon
- layer: call
- season: spring, summer
- time: dusk, night
- trees: none
- weather: calm
- source: https://home.nps.gov/yell/learn/photosmultimedia/sounds-commonloon.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Yellowstone National Park
- notes: lakes only, but can carry a long way; use rarely
- status: candidate
- downloaded: none
- sha256: none

### call_barred_owl
- layer: call
- season: spring, summer, fall
- time: night
- trees: any
- weather: calm
- source: https://freesound.org/people/danielmcadams/sounds/486390/
- author: danielmcadams
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:44
- recorded in: Jefferson City, Missouri
- notes: crickets, planes and distant highway in background; the crickets rule out winter unless cleaned
- status: downloaded
- downloaded: 2026-12-23
- sha256: 8d0bf6640b66f17268e77c31c56f89b49fb486c49e8782315de987a961c475d6

### call_canada_geese
- layer: call
- season: spring, fall
- time: day, dusk
- trees: any
- weather: any
- source: https://www.nps.gov/subjects/sound/sounds-canada-geese.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: unknown
- notes: use as a migrating flock moving overhead
- status: candidate
- downloaded: none
- sha256: none

### call_red_squirrel
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: red spruce, white pine
- weather: calm
- source: https://home.nps.gov/yell/learn/photosmultimedia/sounds-redsquirrel.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Yellowstone National Park
- notes: could be triggered by the player coming near; most frequent in fall
- status: candidate
- downloaded: none
- sha256: none

### call_crow
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: any
- weather: any
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-americancrow.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: works well at a distance
- status: candidate
- downloaded: none
- sha256: none

### call_chickadee
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: any
- weather: calm
- source: https://freesound.org/people/nfrae/sounds/703254/
- author: nfrae
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:01
- recorded in: unknown
- notes: a single 1.4-second call; needs more variants or it will sound repetitive
- status: downloaded
- downloaded: 2026-12-23
- sha256: 9a662d829b5153d6310177933df5e84662a9e5d5b44ea288b5d7923eb7399112

### call_golden_crowned_kinglet
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: red spruce
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-goldencrownedkinglet.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: very high-pitched; do not low-pass or downsample
- status: candidate
- downloaded: none
- sha256: none

### call_red_breasted_nuthatch
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: red spruce, white pine
- weather: calm
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-redbreastednuthatch.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: none
- status: candidate
- downloaded: none
- sha256: none

### call_raven
- layer: call
- season: spring, summer, fall, winter
- time: day
- trees: any
- weather: any
- source: https://home.nps.gov/romo/learn/photosmultimedia/sounds-commonraven.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: Rocky Mountain National Park
- notes: good near granite cliffs, with echo
- status: candidate
- downloaded: none
- sha256: none

### call_thunder
- layer: call
- season: spring, summer
- time: any
- trees: any
- weather: storm
- source: https://www.nps.gov/subjects/sound/sounds-thunder.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: unknown
- notes: longer storms are at https://home.nps.gov/romo/learn/photosmultimedia/sounds-ambient-soundscapes.htm#weather
- status: candidate
- downloaded: none
- sha256: none

### call_coyotes
- layer: call
- season: spring, summer, fall, winter
- time: dusk, night
- trees: any
- weather: calm
- source: https://home.nps.gov/yell/learn/photosmultimedia/sounds-coyote.htm
- author: National Park Service
- license: public domain
- credit: requested
- license checked: library page
- length: unknown
- recorded in: near Blacktail Pond, Yellowstone National Park
- notes: use the 03/15/2015 group howl, recorded at night; credit NPS & MSU Acoustic Atlas/Jennifer Jerrett; keep it distant and rare
- status: candidate
- downloaded: none
- sha256: none

### call_great_horned_owl
- layer: call
- season: fall, winter
- time: night
- trees: white pine, red spruce
- weather: calm
- source: https://freesound.org/people/felix.blume/sounds/612651/
- author: felix.blume
- license: CC0
- credit: optional
- license checked: sound page
- length: 4:30
- recorded in: New Smyrna Beach, Florida
- notes: a duet; the main winter night voice, since they court in midwinter; listen for southern insects behind it
- status: downloaded
- downloaded: 2026-12-23
- sha256: 23cfdec6a3a4bd2156a853c7863c67aa6d7e194a04d3ecc59ae549a9dfedf0a5

## Gaps to record locally

No CC0 or public domain file has been found for the first four. The rest would improve on what is listed above. Dates are approximate for northern Vermont.

- White-throated sparrow: May to July, dawn, spruce. Highest priority.
- Winter wren: May to July, dawn, damp spruce woods.
- Ovenbird: mid-May to early July, morning, sugar maple.
- Blue jay: any season, day.
- Chickadee variants: any season; the two-note song begins in late winter.
- Winter wind, separately in pine, spruce and bare maple: now to March.
- Spring peepers, to replace the CC BY file: mid-April to May, after dark.
- Night in each season, at least 10 minutes: midnight on a still night. Winter matters most, since true quiet is hard to find in others' recordings.
- Full dawn chorus: late May to mid-June, starting an hour before sunrise.
- Dry maple leaves in wind, to replace the sidewalk recording: October.

For each: 48 kHz, 24-bit WAV, at least 5 minutes, with place, date, time and weather noted.

## Do not use

These turn up in searches but do not have free commercial terms.

- https://freesound.org/s/259969 : winter conifer wind by lwdickens, CC BY-NC 4.0. Easily confused with 259968 above, which is CC0.
- https://freesound.org/people/tim.kahn/sounds/253899 : wind, trees and snow, CC BY-NC 4.0.
- https://freesound.org/people/daveincamas/sounds/558664 : forest blizzard; the author asks to be contacted about commercial use.

In the park libraries, also skip species that do not belong in New England, such as mountain chickadee, Steller's jay, Clark's nutcracker, black-billed magpie and Townsend's solitaire.

## Credits text

Required if the CC BY files ship. Note any edits made.

- "Spring Peepers | Clean Recording | South Berwick, Maine 2013" by BudJillett, https://freesound.org/people/BudJillett/sounds/184950/, CC BY 4.0, https://creativecommons.org/licenses/by/4.0/
- "WinterSolsticeNight.wav" by daveincamas, https://freesound.org/people/daveincamas/sounds/65247/, CC BY 4.0, https://creativecommons.org/licenses/by/4.0/

Requested by the source:

- Natural sound recordings courtesy of the National Park Service.

## Added 2026-12-23 (found by search, to replace generated sounds)

### bed_wind_open_hill
- layer: bed
- season: any
- time: any
- trees: none
- weather: wind
- source: https://freesound.org/people/Sandy-Ogilvie/sounds/847257/
- author: Sandy-Ogilvie
- license: CC0
- credit: optional
- license checked: sound page
- length: 3:20
- recorded in: Holehead Hill, Campsie Fells, Scotland
- notes: wind across grass on a hilltop; 44.1 kHz 16-bit; in use as the open wind
- status: downloaded
- downloaded: 2026-12-23
- sha256: 72729785541961b11eac74d637171c70f5e2c6d088b7c47842a786ee171203d0

### bed_wind_open_field
- layer: bed
- season: any
- time: any
- trees: none
- weather: wind
- source: https://freesound.org/people/szelestamas/sounds/620099/
- author: szelestamas
- license: CC0
- credit: optional
- license checked: sound page
- length: 1:54
- recorded in: not given
- notes: open ploughed field, wind in dry grass; 44.1 kHz 16-bit; spare, not in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: b9dd814e5cafaa912dfde416e0c4620fe4a84d8a1e7034804d28f721e796f4e8

### bed_wind_trees
- layer: bed
- season: spring, summer, fall
- time: any
- trees: broad-leaf
- weather: wind
- source: https://freesound.org/people/Martin.Sadoux/sounds/422579/
- author: Martin.Sadoux
- license: CC0
- credit: optional
- license checked: sound page
- length: 6:45
- recorded in: Larzac plateau, France
- notes: medium wind in one tree; a bird at the start (working copy starts one minute in); in use as the forest wind
- status: downloaded
- downloaded: 2026-12-23
- sha256: 2ea28bd437b87373b35538443a8aa47595326069c2e942859aac641e16526001

### bed_wind_tree_garden
- layer: bed
- season: fall
- time: evening
- trees: broad-leaf
- weather: wind
- source: https://freesound.org/people/gsparrysound/sounds/848978/
- author: gsparrysound
- license: CC0
- credit: optional
- license checked: sound page
- length: 2:21
- recorded in: Cardiff, Wales
- notes: one garden tree on a windy autumn evening; spare, not in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: 5ab4ad335280416458d01ef2b299fe729122f493d5bc0c17de0f7540ca9ba3e5

### bed_stream_close
- layer: bed
- season: spring, summer, fall
- time: any
- trees: any
- weather: any
- source: https://freesound.org/people/Sclolex/sounds/324207/
- author: Sclolex
- license: CC0
- credit: optional
- license checked: sound page
- length: 2:30
- recorded in: Taos, New Mexico
- notes: small stream recorded close; in use as the brook, in place of the Park Service bed_stream
- status: downloaded
- downloaded: 2026-12-23
- sha256: 68eeaef83a68065bbb1b2998abd69bf8cb848d25ade5f16f7da00fcb7f0d1b52

### bed_stream_close_2
- layer: bed
- season: spring, summer, fall
- time: any
- trees: any
- weather: any
- source: https://freesound.org/people/Funky_Audio/sounds/703167/
- author: Funky_Audio
- license: CC0
- credit: optional
- license checked: sound page
- length: 1:42
- recorded in: Golden Ears park, British Columbia
- notes: small brook, close; 96 kHz 24-bit; spare, not in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: 9890ac3e712e32738e535547008b0b008cfeee56a378fa93f83bd15aa491e891

### chorus_morning_deep_forest
- layer: chorus
- season: spring
- time: dawn, morning
- trees: broad-leaf
- weather: calm
- source: https://freesound.org/people/kvgarlic/sounds/388425/
- author: kvgarlic
- license: CC0
- credit: optional
- license checked: sound page
- length: 3:01
- recorded in: Shawnee Forest, Illinois
- notes: mid-April morning in deep woods; Illinois birds, not Vermont's: a stand-in; 44.1 kHz 16-bit; in use as the dawn birds
- status: downloaded
- downloaded: 2026-12-23
- sha256: 06072e99876710f961bc68bcf10a1c1c0a0e77e675c0a2defc3b9a6c65f7e0d9

### chorus_morning_creek
- layer: chorus
- season: spring
- time: morning
- trees: broad-leaf
- weather: calm
- source: https://freesound.org/people/kvgarlic/sounds/151598/
- author: kvgarlic
- license: CC0
- credit: optional
- license checked: sound page
- length: 2:42
- recorded in: Ava, Illinois
- notes: spring birds in deep woods, recorded on a creek sandbar (water in it); spare, not in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: f1474bbc791155e3c12d518a2cd05e85eb0c45e6e2bfd2ec3255e9a0cee1b5ab

### call_crow
- layer: call
- season: any
- time: day
- trees: any
- weather: any
- source: https://freesound.org/people/TRP/sounds/616975/
- author: TRP
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:25
- recorded in: Toronto, Ontario
- notes: American crows; sparrows and a residential street behind; the walker cuts 5 caws; in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: 4d97cfcdfd92df344c7c5ed7859f08a2c4e233c8650c1f96a911ac65876219e1

### call_crow_overhead
- layer: call
- season: any
- time: day
- trees: any
- weather: any
- source: https://freesound.org/people/deadrobotmusic/sounds/673545/
- author: deadrobotmusic
- license: CC0
- credit: optional
- license checked: sound page
- length: 0:13
- recorded in: not given
- notes: crows flying overhead, lightly processed by the author; 32-bit float; spare, not in use
- status: downloaded
- downloaded: 2026-12-23
- sha256: 5ac7646f440873504498acaa21336752742db0ed6b74fddc4a4355e74399eced

### bed_rain_forest
- layer: bed
- season: spring, summer, fall
- time: any
- trees: any
- weather: rain
- source: https://freesound.org/people/Garuda1982/sounds/536843/
- author: Garuda1982
- license: CC0
- credit: optional
- license checked: sound page (by Fran when downloading, 2026-12-25)
- length: 10:03
- notes: steady quiet rain on leaves with single loud drips (peaks up to 0.2 against an average of 0.003); the working copy is the minute with the lowest peaks; the walker amplifies it about 42 times, so its noise floor may be audible; in use as the rain bed
- status: downloaded
- downloaded: 2026-12-25 (by Fran, on the laptop; copied to the Windows originals folder)
- sha256: fb24efbf9a80de84a9a41c0b6dbfd68d97d922b74d9aef9c67f2783e2a0f5505

### bed_rain_heavy
- layer: bed
- season: spring, summer, fall
- time: any
- trees: any
- weather: heavy rain
- source: https://freesound.org/people/KaleidacousticsAudio/sounds/630424/
- author: KaleidacousticsAudio
- license: CC0
- credit: optional
- license checked: sound page (by Fran when downloading, 2026-12-25)
- length: 1:18
- notes: pouring rain recorded from an open window; level rises slowly over the take; a loud click in the last second (not in the working copy); in use as the heavy rain bed, on top of the rain bed
- status: downloaded
- downloaded: 2026-12-25 (by Fran, on the laptop; copied to the Windows originals folder)
- sha256: 62b969909aa4e6bd79d55d124b4640b66dee8fcd6f4c1b2125d865ff4a4d8acd

## Working copies

The walker (`bin/ambulator`) loads `<name>.wav` from `build/soni` (option `-soni`), where the name is the `fons` of a layer in `lib/sonus_loci.c`. These are plain copies of the originals; the walker folds them to mono, converts to 48 kHz, keeps the first 45 seconds of a bed and cuts calls out of the first 120 seconds of a call file.

- `ventus_coniferarum.wav`: bed_conifer_wind_winter
- `frondes.wav`: bed_maple_leaves_summer
- `folia_cadentia.wav`: bed_leaves_falling_fall
- `folia_arida.wav`: bed_dry_leaves_wind_fall
- `glacies_ramorum.wav`: bed_ice_branches_winter
- `nox_hiemis.wav`: bed_forest_night_winter
- `ranae.wav`: chorus_peepers
- `grylli.wav`: chorus_crickets_loop
- `grylli_vesperi.wav`: chorus_crickets
- `locustae.wav`: chorus_crickets_katydids
- `turdus.wav`: call_wood_thrush
- `bubo.wav`: call_barred_owl
- `bubo_magnus.wav`: call_great_horned_owl
- `avis.wav`: call_chickadee
- `ventus.wav`: bed_wind_open_hill, one minute from 0:20
- `ventus_silvae.wav`: bed_wind_trees, one minute from 1:00
- `rivus.wav`: bed_stream_close, one minute from 0:10
- `aves_mane.wav`: chorus_morning_deep_forest, one minute from 0:10
- `corvus.wav`: call_crow, whole
- `pluvia.wav`: bed_rain_forest, one minute from 7:00
- `imber.wav`: bed_rain_heavy, one minute from 0:08
- `ovis.wav`: the six "Sheep bleating" takes (Zoom H6 versions) of the purchased pack below, joined end to end

Not downloaded: bed_pine_wind_strong and bed_night_air_summer (both MP3), and every National Park Service entry.

## Purchased packs

### The Animal Symphony - Goat And Sheep (Khron Studio)

- bought by Fran on itch.io, 2026-12-23
- file: `The Animal Symphony - Goat And Sheep.zip`, 327191430 bytes
- sha256: 4c9a99544b25229b757368465e81f4229d608a399af883ad028bc1dc793c0314
- kept outside git, with the Freesound originals
- license (the PDF inside the zip, read 2026-12-23): royalty-free; commercial use in video games allowed without further permission; not transferable, for the buyer and their team; resale and redistribution in any format prohibited. So the files are never committed and never shipped as loose files.
- contents: 7 sheep recordings (4.5 - 12.2 s) and 17 goat recordings, each from two or three microphones (EM258 and MKH 8050 at 192 kHz, Zoom H6 at 96 kHz), 24-bit stereo
- used: the six "Sheep bleating" takes, Zoom H6 versions; the walker cuts 13 bleats from them
- not used: the goat recordings; the single "Sheep bleat" take (192 kHz only)
