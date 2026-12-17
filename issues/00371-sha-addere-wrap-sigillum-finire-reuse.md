<!-- issue 00371 | source: tabularium 01M56KRPVQ4A905KVKW74EB5QE | written 2026-12-15 -->
# friatio SHA-1/SHA-256 addere: (j + mensura) wraps to a 0xFFFFFFFF memcpy; NIHIL+0 UB; sigillum_finire leaves massa_mensura at 64 so a second addere/finire writes past the block

slug: sha-addere-wrap-sigillum-finire-reuse
tabularium id: 01M56KRPVQ4A905KVKW74EB5QE
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, friatio, sigillum, sha256, alta
anchored to: lib/friatio.c, lib/sigillum.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[high] sha1_addere / sha256_addere [add data to the hash]: (j +
mensura) wraps around as unsigned to 0, the other branch is taken,
memcpy(&ctx->buffer[1], data, 0xFFFFFFFF) -> ASan WRITE 4294967295
(lib/friatio.c:241, :464). build/sonda/friatio_sha1_involutio.c,
friatio_sha_involutio.c.

[high] sha1/sha256_addere with data NIHIL [NULL] and size 0: &data[i] =
NIHIL + 0 (UB) and memcpy(dst, NULL, 0) (friatio.c:258, :481).

[high] sigillum_finire [finish the seal/HMAC]: the first finire leaves
massa_mensura [block size used] = 64 (171-177 do not reset it); a
second finire or addere writes massa[64] -> UBSan index 64 out of
i8[64], and the 'Z' overwrites the low byte of massa_mensura
(lib/sigillum.c:136). The context is not reusable after finire, but
nothing forbids or tests that.

## Notes
(none)

## Original (Latin)
titulus: friatio SHA-1/SHA-256 addere: (j + mensura) involvitur -> memcpy 0xFFFFFFFF; NIHIL+0 UB; sigillum_finire massa_mensura LXIV relinquit -> addere/finire secundus ultra massam scribit

corpus: [high] sha1_addere / sha256_addere: (j + mensura) unsigned involvitur ad 0, ramus alioquin, memcpy(&ctx->buffer[1], data, 0xFFFFFFFF) -> ASan WRITE 4294967295 (lib/friatio.c:241, :464). build/sonda/friatio_sha1_involutio.c, friatio_sha_involutio.c.
[high] sha1/sha256_addere cum data NIHIL et mensura 0: &data[i] = NIHIL + 0 (UB) et memcpy(dst, NULL, 0) (friatio.c:258, :481).
[high] sigillum_finire: finire primus massa_mensura = LXIV relinquit (171-177 non reponit); finire aut addere secundus massa[LXIV] scribit -> UBSan index LXIV extra i8[LXIV], 'Z' octetum infimum massa_mensura obruit (lib/sigillum.c:136). Contextus post finire reutilis non est, sed nihil id vetat aut probat.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/friatio.c:246 and :489 (and :691, a third hash) still
  test `si ((j + mensura) > LXIII)` in unsigned arithmetic with no
  overflow guard. lib/sigillum.c finire (about :255-282) ends with
  massa_mensura = 64 after writing the length bytes and never resets
  it. The NIHIL+0 item was not re-read. Not run.
suggest: keep
