# tls worklog

## 2026-12-11 - waits moved onto fossa (Windows port)

tls.c was the only TLS file that did not compile under the Microsoft
compiler, and only for two waits and one sleep. The "is the new
connection writable" check and the one millisecond sleep in
tls_mittere_omnia now go through fossa_exspectare; the file has no
system header of its own left. Behaviour on macOS and Linux should
not change.

The downgrade to TLS 1.2 on the step-by-step path: on Windows the
descriptor number changes after tcp_redintegrare. No caller change
was needed. http_vocatio and http2_nexus both ask tcp_obtinere_fd
again each time they set their reactor interest and register again
when the number differs. A third caller would have to do the same;
the comment above _descendere_gradatim says so.

Not reached yet on Windows: no TLS test builds there. The next
layer is missing: certificate trust has no Windows variant, the
SecureTransport stub has none, and the test server helper
(probationes/servus_tls.h) uses POSIX headers.
