# mundus_lusor - worklog

## 2026-12-27: settings changeable from the shared table

`mundus_lusor_constitutio` and `tormentum_lusor_constitutio` bind the
two settings structs to the registry (`lusor.oculus.*`,
`tormentum.*`). The walker copies the registry's structs into the
character every step: nothing else holds a copy, so no change flag is
needed. The ranges of lowest and highest tilt do not touch, so the
lowest can never pass the highest.

See `lib/mundus_latus.worklog.md` of the same date for the split.
