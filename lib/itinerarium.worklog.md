# itinerarium worklog

## 2026-12-31 - why a tour player, and why inside the game

Two faults were found by playing that no suite saw: dungeon doors
blocked by rock, and the new dungeon light not connected to the
walker's caves. A tour plays the real game hidden and names what fails.

- The steps run INSIDE the game, once a frame, on the game's own clock.
  Steering reads the person's true place each frame, so it corrects
  itself; with `-passus` the same frames get the same input.
- The module knows nothing about the game. It asks for values and
  places by name (`ItinerariumLudus`). New things to check are one line
  in the walker's `_valorem_itineri` or `_locum_itineri`.
- Input goes in where the real gamepad and keyboard come in: the ring of
  the real gamepad, then `_moderamina_haurire`; keys through
  `_eventum_tractare`. Before, `-ficta` had a shorter road of its own
  and skipped the flying machine and the workshop, and keys sent through
  the query port skipped bow, fight, surfing and flying.
- A walk ends when it is near its place OR when `scaena` changes: going
  through a door is the usual end of a walk, and the axes of the stick
  change behind it.
- A failed stop skips its own remaining steps only. The next stop must
  therefore begin by waiting for the scene it needs.
