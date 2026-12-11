# tcp_windows worklog

## 2026-12-11 - created (step 2 of the Windows network stack)

The Winsock variant of tcp_posix.c, function for function. It was
derived from the POSIX file by a script of checked substitutions, so
the two files line up and can be compared side by side.

Differences from POSIX, all listed at the top of the file:
- A socket is a 64-bit handle; it is kept in the same `integer fd`
  field and cast at each call.
- Errors come from the Winsock last-error call, not errno. There is
  no interrupted-call case, so those retry loops are gone.
- A pending non-blocking connect reports "would block" where POSIX
  reports "in progress".
- Socket timeouts take milliseconds. An expired timeout is its own
  error code on Windows; it is returned as "try again", which is what
  POSIX gives.
- No broken-pipe signal exists, so those guards are gone.
- "Reuse address" maps to the exclusive-address option. On Windows
  the POSIX-named option lets ANOTHER program bind the same port and
  take the traffic; a closed port can be bound again at once without
  any option.

tcp_redintegrare (Fran chose option 1, 12-11): Windows cannot place
a new socket on an old handle number, so the connection object stays
the same but its descriptor number CHANGES. A caller that registered
the old number in a reactor must remove it and register the new one.
tcp.h says the same-number promise is POSIX only. The blocking TLS
path needs nothing; the step-by-step TLS path must re-register, to
be done when tls.c is ported.

Tests: probatio_tcp unchanged and green. probatio_tcp_redintegrare
converted to fossa.h; it re-registers when the number changes and
asserts the same number on POSIX only. New section "recusata": a
non-blocking connect to a closed port must WAKE the wait and report a
named error. Old Windows versions never woke here. On Windows the
refusal takes about two seconds (the system retries first).
probatio_tcp_incipere is not converted yet: it needs nomina, the next
step. probatio_tcp_servus needs tls.

Not done: a read timeout leaves a Windows socket in a state the
documentation calls undefined. Reads after it worked in the tests;
no caller has been audited for it.

Tried and dropped: reporting an invalid descriptor as an error in
fossa_posix.c. The static checker rejects that poll bit because it is
not in the certified POSIX surface yet. Since the reactor moved onto
fossa, a descriptor closed while still registered gets no callback
(before, it got one with no event bits). Either way the loop spins;
worth a proper fix with the surface extended.
