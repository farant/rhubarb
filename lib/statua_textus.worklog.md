# statua_textus - worklog

## 2026-12-30 - joining and hashing off the main thread

Uploading a model cost more on the processor than the copy itself:
joining equal vertices and hashing the texture pixels (about 2.8 ms per
model with nine textures, mostly for textures the renderer already
had). `statua_texere` does both on the worker that builds the model and
leaves the result in `statua->textus`; the renderer uses it if it is
there and computes it itself otherwise. The renderer also no longer
hashes pixels it already holds from a living model with the same
pointer.
