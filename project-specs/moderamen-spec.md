# MODERAMEN — lectio moderaminum lusus (game pads)

*Born 2026-11-30, from the plan session's brief
`../rhubarb-plan/briefs/gamepad-initial-spec.md` (plan addresses LIB
8.3.1, MAP 21.4, SEQ 7.5.1 and 7.12.4, VIS 8) and the conversation
with Fran that day about what the brief left open.*

**Status: DRAFT, not approved.** No code exists. Section VII lists
what is not verified.

## I. Intent

A library that says what every connected pad is doing, and which pad
it is, with no knowledge of any game. The television console is
driven by pads, two or more at once. This slice reads them. Putting
readings into `eventus` and mapping them to intents is the next slice
and is not done here.

Goals: Fran's Xbox pads over Bluetooth are read on the Mac mini, two
at once, each keeping its seat; every test runs from recordings with
no pad attached; a polled platform (Windows) fits the interface
without changing it.

Non-goals (this slice): pad events in `eventus` and device or player
fields on events; the table of intents; focus per player; rumble and
trigger effects; battery; the phone as a pad; Windows, Linux, Android
and iOS bodies; steering `mundus_latus` by stick.

Anti-goals: a report layout table per pad family that can only be
tested against the one family in the house; any dependence on the
system telling identical pads apart.

## II. What exists (checked against main 53ff2ab64, 2026-11-30)

- Nothing reads a pad: `git grep` for GCController, IOHIDManager,
  GameController, gamepad, evdev, joystick outside `vendor/` finds
  only Unicode data files.
- `include/eventus.h:32-67`: window, key, mouse, wheel, text, drop,
  drag kinds; no pad kind and no device or player on any event.
- Nine Objective-C bodies already sit in `lib/` behind C headers
  (`fenestra_macos.m`, `auditus_macos.m`, `energia_macos.m` ...). A
  pad body follows that pattern.
- `include/fenestra.h:160`: `fenestra_perscrutari_eventus`, the
  drain-each-frame pattern this library copies.
- `include/fenestra_tempus.h:45`: `fenestra_tempus_ms`, declared the
  one clock for events.
- `eventus_stml`: events round-trip through STML; the pattern for
  recordings.

## III. Decisions

1. **(Fran)** Reference pad: the current Xbox Wireless Controller
   over Bluetooth. It is the only family in the house. No test or
   done-criterion needs a second family.
2. **(Fran)** Two pads at once is the tested requirement; four is
   the fixed design limit (`MODERAMEN_SEDES_MAXIMAE`).
3. **(Fran)** Recordings of Fran's pads may be committed as test
   fixtures. Serial numbers and Bluetooth addresses are never
   written to a recording.
4. **(Fran)** Windows will come later; the interface is shaped for
   it now (decisions 6, 8, 9, 10).
5. **Name (my call):** `moderamen`, "a means of steering". Files
   `include/moderamen.h`, `lib/moderamen.c` (pure C89: seats, ring,
   dead zone, replay), `lib/moderamen_macos.m` (the source),
   `include/moderamen_stml.h` with `lib/moderamen_stml.c`
   (recordings), `tools/moderamen.c` (the probe tool).
6. **The ring carries full readings, not deltas (my call).** Each
   entry is a time, a seat, a kind (connected, disconnected,
   changed) and the pad's whole reading at that time. The current
   state of a seat is the last entry for it. A press and release
   inside one frame are two entries, so a tap is never lost to a
   caller that only looks once a frame.
7. **Overflow rule (my call).** The ring is fixed, 256 entries. When
   it is full, a new entry that differs from the newest entry of the
   same seat only in axes or trigger values replaces that entry. An
   entry that changes a button, or connects or disconnects, is never
   merged or dropped: if no axis-only entry can give way, the oldest
   axis-only entry in the ring is removed. A counter reports how
   many entries were merged or removed. As built (task 1): if the
   ring holds 256 button or connect entries and no axis-only entry
   at all, the new entry cannot be kept; it is lost and counted in
   a third counter (`amissae`), and the seat's current reading
   still follows it. Three counters: merged (`confusae`), removed
   (`remotae`), lost (`amissae`).
8. **One "collect" call per body (my call).** `moderamen_colligere`
   moves whatever the platform has into the ring. On macOS it lets
   the run loop deliver and drains what was pushed; on a polled
   platform it asks each seat and writes an entry per change. The
   caller never knows which. It works beside a fenestra window and
   in a program with no window.
9. **Time is ours (my call).** Entries are stamped in milliseconds
   from `fenestra_tempus_ms` when the body receives them, not with a
   platform timestamp.
10. **Ranges and directions (my call).** Sticks: signed 16-bit,
    -32767 .. 32767, right and UP positive (the W3C layout has down
    positive; we do not follow it there). Triggers: 0 .. 255.
    Buttons: one bit each. These are XInput's ranges, so a Windows
    body copies and the macOS body converts from floats.
11. **Layout.** The 17 buttons of the W3C "standard" layout BY
    POSITION (four face, two shoulders, two triggers as buttons,
    select, start, two stick presses, four d-pad, home) and four
    axes, plus the two trigger values. A trigger's button bit is set
    at a value of 64 or more.
12. **Extra buttons (my call).** Fifteen spare bits follow the 17
    (share, paddles, touchpad press ...), filled in the order the
    platform lists them and otherwise zero. Nothing in the library
    gives them meaning.
13. **Home button.** Carried only if the system delivers it. Nothing
    may depend on it. The probe records what happens.
14. **Identity (my call).** A pad's identity is: a family (unknown,
    Xbox, PlayStation, Nintendo, other), the product name as the
    system reports it, and an optional stable id. The stable id is a
    hash of whatever unique value the platform offers; it is absent
    when the platform offers none. The family exists so that a later
    screen can show the right button labels.
15. **Seats (my call).** Seats are ours, numbered from 0, and work
    with no stable id:
    - a new pad takes the lowest seat that has never been used, or
      if none, the lowest vacant seat;
    - a pad that disconnects leaves its seat vacant but remembered
      (family, name, stable id);
    - a pad that connects with a stable id equal to a remembered
      seat's takes that seat;
    - a pad that connects with no stable id takes the vacant
      remembered seat with the same family and name that was vacated
      MOST RECENTLY;
    - a fifth pad is ignored and counted.
    Consequence, accepted: when two identical pads with no stable id
    are both disconnected, the first one back takes the seat vacated
    last, which may be the other pad's seat. A player-facing "press
    a button to join" step in a later slice is the cure, not this
    library.
16. **Dead zone is a pure function (my call).** It maps a reading to
    a reading and is not applied by the source. Radial per stick:
    inside the radius the stick reads exactly 0 0; outside, the
    length is rescaled so that it rises from 0 at the edge to full
    at full, with no jump. Default radius 4096 of 32767; a setting
    per seat. Recordings hold values before the dead zone.
17. **Silence is not disconnection.** A pad that sends nothing stays
    connected until the platform says it left.
18. **Reading in the background** is a setting the caller chooses,
    default on (a console wants pads whatever window is in front).
19. **Recordings are STML**, one element per ring entry, in the
    manner of `eventus_stml`. A recording holds what the source
    delivered AFTER conversion to readings and BEFORE seats are
    assigned (connect entries carry the identity, without the stable
    id's source value), so that replay exercises seats, the ring and
    the dead zone. If the probe chooses the raw road, this decision
    is reopened: raw reports would be recorded instead.
20. **No allocation per entry**; no game or world code; C89 for
    everything but the macOS body; no new dependency.

## IV. The first task is a probe, not a design

Two roads read pads on macOS and neither is verified on Fran's Mac
mini.

- **GameController.framework.** Apple's supported road for Xbox,
  PlayStation and Switch pads; already normalised; the same
  framework on iOS. I believe it gives no serial number. My lean.
- **IOHIDManager.** Raw reports; may give a serial; needs a report
  layout per pad family, and some families need a handshake.

The probe is one small throwaway program per road. Fran runs each
with his pads; its printed output is pasted into this spec and
decides the road. It must answer:

1. Is the pad seen over Bluetooth? Over a USB cable?
2. Two pads at once: are both seen, and can they be told apart
   (any unique value at all, and is it the same after reconnect and
   after a restart)?
3. With no window and with another application in front: do
   readings still arrive?
4. What does a stick at rest read: exact zero or small noise?
5. How many reports a second does a moving stick produce?
6. What happens on the home button and the share button?
7. Does a program with no window need anything more than a run loop
   to receive?

Decisions 14, 15, 16 and 19 are written to hold for either answer.

### Probe results (2026-11-30, Fran's laptop, ONE Xbox pad, Bluetooth)

Programs: `build/iactura/moderamen/proba_gc.m` and `proba_hid.c`
(throwaway, not committed). Each ran 30 s with no window, the
terminal in front, while Fran pressed A, Share, the Xbox button,
squeezed the left trigger and circled the left stick.

| Question | GameController | IOHIDManager |
|---|---|---|
| Seen over Bluetooth | yes: vendor "Xbox Wireless Controller", category "Xbox One" | yes: Microsoft 0x045e / 0x0b13, "Bluetooth Low Energy" |
| Any unique value | none | serial number (14 chars) and a physical unique id (36 chars) |
| No window, plain run loop, not in front | readings arrive (`shouldMonitorBackgroundEvents` on) | readings arrive; no permission asked |
| Stick at rest | silent; after release reads exactly 0 (once as -0.0) | no value changes; reports continue ~33/s for a few seconds, then stop |
| Reports per second, moving stick | 24 - 34 callbacks | 32 - 35 reports |
| A, Share | delivered | delivered (button 1; consumer usage 0xb2) |
| Xbox (home) button | listed as an element, NOT delivered | delivered (button 13) |
| Layout | 35 named elements | 16 buttons, 6 axes (sticks 0..65535, triggers 0..1023), 1 hat |

Also seen on the GameController road: stick length reaches 1.26 on
the diagonals (the two axes are each clamped, not the length);
`isPressed` on a trigger turns true at value 0.005; the system
timestamp gave the same value for a Share press and its release
0.22 s apart.

Not probed: two pads at once; a USB cable; whether the HID serial is
the same after a restart; what the system did with the Xbox button.

**Road chosen: GameController** for readings. Reasons: the anti-goal
(no per-family layout table) and the same framework on iOS. Its
costs, accepted: no stable id on macOS in this slice (no public link
ties a GCController to its HID device, so with two identical pads the
HID serial cannot be attached to the right one), and no home button.
Seats therefore run by the no-id lines of decision 15. Consequences
for other decisions: the 256-entry ring is ample at ~35 entries a
second per pad; decision 9 (our clock) and the trigger threshold of
decision 11 are confirmed needed; the dead zone must clamp the stick
length to full before rescaling; the source maps -0.0 to 0.

## V. Units (after the probe)

1. **Reading, identity, ring** (`moderamen.h`): the structures of
   decisions 6, 10, 11, 12, 14 and the ring with the overflow rule.
   Done when: tests fill the ring past its size with mixed entries
   and no button, connect or disconnect entry is lost.
2. **Seats.** Done when: tests cover every line of decision 15,
   including two pads each disconnected and reconnected in either
   order, with and without stable ids.
3. **Dead zone.** Done when: a drifting stick at rest yields exactly
   zero, and a slow push from rest rises continuously with no jump
   at the edge.
4. **Recorder and replayer** (`moderamen_stml`). Done when: a
   recording written and read back gives the same entries, and
   replay goes through the same path the source uses.
5. **The source on macOS** (`moderamen_macos.m`) behind the one
   small source interface (start, collect, stop). Done when: the
   tool below shows live readings.
6. **The tool** (`bin/moderamen`): prints live readings for every
   seat; `-inscribere <via>` records. The thing Fran runs on the
   mini to see that a pad works.
7. **Fixtures.** Fran records, with the tool: buttons one by one; a
   stick at rest; a slow push; two pads with one dropping and
   returning. Done when: the tests of units 2 to 4 also pass on
   these recordings.

Done for the slice when: Fran's recordings replay to the expected
readings in tests with no pad attached; the tool shows two pads at
once on the Mac mini with stable seats; nothing in `eventus.h`,
`fenestra.h` or `mundus_latus.h` has changed.

## VI. Left to the builder

The exact names of fields and functions; the hash for the stable id;
the STML attribute names; how the macOS body is kept off other
threads (the ring is written and read on the caller's thread only).

## VII. AUDIENDA — not verified

- Everything in section IV: what either road sees on this Mac.
- That GameController gives no serial number, and that it applies a
  dead zone of its own on some pads (I believe both).
- That a current Xbox pad on a USB cable is read by this macOS.
- That GameController delivers in a program with no window, and to
  a program that is not in front when asked to.
- Windows: only XInput was considered (polled, four pads, no
  identity, no home button). The newer Windows roads and how usable
  they are from plain C were not examined.
- Whether `moderamen` and the other new words pass the Latin lint.
- The plan addresses quoted from the brief were not checked against
  the plan documents.
