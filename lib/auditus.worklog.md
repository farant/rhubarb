# auditus worklog

## 2026-10-21 — S3b: live output through CoreAudio (sexta)

Spec `project-specs/sonus-spec.md` §IV.1, §VI-a; header approved by Fran
with atomus/circulus (10-21). Pattern = energia: `include/auditus.h`,
`lib/auditus_macos.m` (plain C API, but Apple headers are not C89 ->
.m; system headers BEFORE latina.h), `lib/auditus_posix.c` stub
(aperire FALSUM - silent, never broken), aedilis variants (macos posix),
`aedilis.stml` nexus rule `-framework AudioToolbox -framework CoreAudio`.

**Unit**: `kAudioUnitSubType_DefaultOutput` (follows the system default
device), our input format 48 kHz f32 stereo INTERLEAVED (`IsFloat |
IsPacked`, no NonInterleaved flag) - the unit converts to the device.
`mixtura_reddere` writes straight into `mBuffers[0].mData`.

**Callback** (CoreAudio's real-time thread; we create no thread): drain
command ring -> `mixtura_iubere`; `mixtura_reddere`; reports ->
report ring (ring full: STOP moving and leave the rest in the mixer's
own queue for the next block - never dropped here); publish the clock
(`atomus_publicare`, 32 bits). No allocation, lock, file or stderr.

**Clock** = frames rendered (published AFTER the render = start of the
next block). 32 bits because atomus is i32-only; the main side extends
wraps into s64 (2^32 frames = 24.8 h; call at least every ~12 h).

**Latency** (`auditus_mora`) = device latency + safety offset + buffer
frame size (output scope, device frames) scaled by 48000 / nominal
device rate, + the unit's own `kAudioUnitProperty_Latency`. Measured on
Fran's machine: 731 frames = 15.2 ms.

**Close**: `AudioOutputUnitStop` is synchronous - the running callback
finishes before it returns, so the mixer is the caller's again after
`auditus_claudere`.

**Smoke tool** `tools/auditus_fumus.c` (aedilis-built, nothing
installed): schedules punctum, radius, fragor (left), passus x4
(left/right), crepitus at `momentum + mora + 50 ms` offsets, polls the
clock with nanosleep, feeds reports to the rector, stops crepitus with
a 100 ms fade, asks for a census. First run 2026-10-21: clock 3901 ->
138206 (2.80 s), 8/8 commands, 8/8 voices finished, census tarda 0 /
irrita 0 / amissa 0 / nuntii amissi 0, apex 0.836; 0.04 s user CPU for
2.8 s of audio. No unit test: CoreAudio needs the hardware; the pure
parts (mixtura, circulus, atomus) carry the tests.

**Fran listened 2026-10-21** (auditus_fumus, live): "it works!" - the
first sound the house made LIVE through its own mixer (S1c's audition
went through afplay).

## 2026-12-23 - Windows backend (WASAPI)

Fran, on the plan for ambient sound (Windows output first, then an
ambience library, then the walker): "that sequence makes sense"; on the
thread question: "yes, wasapi sounds good to me as long as as much as
reasonable its behind some kind of platform layer".

`lib/auditus_windows.c`, chosen by the build's `windows` variant; the
interface in `include/auditus.h` is unchanged and no caller knows which
backend it has.

- Shared mode, event-driven, our format (48 kHz float stereo) with
  `AUTOCONVERTPCM` so Windows resamples to the device. Default render
  device at open time.
- **We own the audio thread here** (on the Mac the system does). It is
  created with `stamen` directly: the one agreed exception to "threads
  only through opifices", because an audio thread is not a job - it
  lives as long as the output and cannot queue behind terrain builds.
  It waits on the device's event (200 ms timeout to notice a stop
  request), fills whatever the shared buffer has free, and does the
  same four things as the CoreAudio callback. MMCSS "Pro Audio"
  priority is requested; failure is ignored.
- COM GUIDs are defined in the file under our own names (C has no
  `__uuidof`; no import library reliably carries them).
- Close: stop flag + event, join the thread, then Stop and release.
- Latency reported = shared buffer size + stream latency. Measured on
  the Alienware: 1056 frames = 22.0 ms.
- **Device lost** (unplugged, default changed): the thread exits, the
  clock stops, sound stays silent until close + open. Not handled
  further yet.
- `lib/atomus.c` gained an MSVC branch (Interlocked functions; full
  barrier, stronger than needed). It was on the expected-failures list
  for the Windows compiler and is now removed from it, so `circulus`
  works on Windows too.
- `tools/auditus_fumus.c` now sleeps with `fenestra_dormire` instead of
  `nanosleep`, so the same tool builds on Windows:
  `./tools/windows/instrumentum_struere.sh auditus_fumus`.

Smoke run on the Alienware 2026-12-23, twice: clock 5856 -> 141696
(2.83 s), 8/8 commands, 8/8 voices finished, census tarda 0 / irrita 0
/ amissa 0 / nuntii amissi 0, apex 0.836 (the same apex as the Mac
run). Claude cannot hear: whether it sounds right is Fran's to judge.

## 2026-12-31: sound on the iPhone

- `lib/auditus_ios.m` includes `lib/auditus_macos.m`; differences are
  `TARGET_OS_IPHONE`: RemoteIO unit, AVAudioSession "ambient" (obeys
  the silent switch, does not stop other music), latency from the
  session.
- The unit is stopped when the app goes to the background and started
  again when it is active, and after an interruption such as a call.
- Checked in the simulator with `-sonus 0`: device opens, 485 frames.
