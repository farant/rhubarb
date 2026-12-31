
## 2026-12-30 - a limit on cliff models in progress (Potato mode)

Since cliff models are built whole on worker threads, as many are in
progress as there are workers, and each job holds its own memory while
it runs. On the PC the peak was 2 to 66 MB higher than before (two
pairs of 60 s runs, new island, about 2.05 GB); nothing is kept
afterwards. `terrenum_tesserae_molium_limitem_ponere` caps the number
of cliff jobs alone (ground and grass jobs are not touched); Potato
mode sets it to one. The world is the same to the bit, only cliffs get
dressed later.
