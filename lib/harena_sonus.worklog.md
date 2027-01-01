# harena_sonus

## 2026-12-31 - fire, ice and lightning made softer

Fran: with many element attacks bouncing around, most of all on the swarm
floor, the sounds get overwhelming; "a little less harsh". Fran had not said
which part is harsh, so both causes below are treated.

Measured by building the game against an output that writes a WAV file and
letting the robot play the same 70 seconds of the swarm floor (seed 7) before
and after. Same run signature, so only the sound differs.

- Each sound was bright: noise low-passed at 7 to 9.5 kHz (one pole, so
  hardly at all), an instant start, a strong punch. Now the low-pass is at
  1.2 to 3.2 kHz, the start takes 3 to 50 ms, the punch is small. Alone they
  are 0 to 4 dB quieter, but 5 to 12 dB quieter above 3 kHz.
- They piled up without limit: only "once per kind per step", so up to about
  20 per second of one kind, and the ice sound lasts 0.9 s. The output
  limiter was hit in 31 to 55 of 70 seconds.
- Now all acorn and element sounds share one `SonusConcursus`
  (sonus_brevis.h): a hit alone is full, each further one in a crowd is
  quieter, the same sound waits an eighth of a second. The limiter is hit in
  4 to 12 of 70 seconds; above 3 kHz the busy part is about 11 dB quieter.
- Each of these sounds has three generated versions, used in turn, so a
  repeated hit does not buzz. A recorded file (soni/harena_<name>.wav), if
  there is one, replaces all three with itself.

The clock is `auditus_momentum`, not the step count: the walker and the
dungeon call the sounds from different loops.
