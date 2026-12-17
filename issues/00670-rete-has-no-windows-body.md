<!-- issue 00670 | source: audit of 2026-12-15 | written 2026-12-15 -->
# rete (the local-address lister) has no Windows body, so nothing that pairs a phone by QR can link on Windows

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: rete (include/rete.h, lib/rete_posix.c)
platforms: Windows (MSVC and MinGW alike)
found by: X6-phone-lane.md F6; also porta_windows.worklog.md:331-333

## What is wrong

`rete` has one function, `rete_addressus_locales` ("the local
network addresses"): it lists every live, non-loopback IPv4 address
with its interface name, so a program can put a concrete address
into a QR code for a phone to open. Its only body is
`lib/rete_posix.c`, built on `getifaddrs`, which Windows does not
have. There is no `lib/rete_windows.c`, so under the variant rule
(`aedilis.stml:69`, `windows="windows"`) aedilis finds no body on
Windows and every program whose closure includes `rete.h` fails to
link. `rete_posix.c` is also pinned in the MSVC sweep as expected
to fail (`caput abest: sys/socket.h`).

The callers that need it are the ones that pair a phone:
`apps/forum/forum.c` (one QR per candidate address, built from
`http://<addr>:<port>/?clavis=<token>`), its test
`probationes/probatio_rete.c`, and the planned phone page of the
game, which must run on the Windows PC by the television. The
porting log already lists rete among the units with no Windows
variant.

The rest of the phone server's stack does have Windows bodies:
`tcp_windows.c`, `fossa_windows.c` (WSAPoll), `processus_windows.c`;
filum has `#ifdef _WIN32`. rete is the gap.

## Where

- `include/rete.h:3`
  ` * Implementatio: rete_posix.c (macOS, Linux - getifaddrs).`
- `ls lib/*_windows.c`: eleven files, no `rete_windows.c`.
- `tools/windows/exspectata_msvc.txt`
  `lib/rete_posix.c	caput abest: sys/socket.h`
- `porta_windows.worklog.md:331-333`
  `- link: no Windows variant exists for machina_identitas (54 tests),`
  `  fenestra (window, about 30), processus (10), tcp (about 8),`
  `  clipboard, pseudoterminale, rete.`
  (processus and tcp have since been given Windows bodies; rete has
  not.)
- `apps/forum/forum.c:1758`
  `numerus = rete_addressus_locales(tabulatum, VIII);`

## Why it matters

The phone lane (sending a sentence and photos from a phone to the
game on the television) cannot show its pairing QR on the PC, and
forum cannot be built there at all. The function is small and the
header's contract (return candidates, never guess) carries over
unchanged.

## Suggested fix

Add `lib/rete_windows.c` with the same contract, using
`GetAdaptersAddresses(AF_INET, GAA_FLAG_SKIP_ANYCAST |
GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER, ...)` from
iphlpapi (`#pragma comment(lib, "iphlpapi")` and `"ws2_32"`, as the
house's other Windows bodies pull their own libraries). Skip
adapters whose `OperStatus` is not `IfOperStatusUp`, loopback
(`IF_TYPE_SOFTWARE_LOOPBACK`) and 169.254.x.x; use the adapter's
`FriendlyName` (wide string: convert to UTF-8, or use `AdapterName`)
as `titulus`, truncated to `RETE_TITULUS_MENSURA`. Format the
address with `inet_ntop` or by hand. Update the header's
`Implementatio` line to name both bodies. The MSVC pin on
`rete_posix.c` stays: that file is POSIX by name and is not
compiled on Windows once the Windows variant exists.

## How to verify

On the PC: build and run `probatio_rete` under MSVC; it lists at
least the Wi-Fi or Ethernet address shown by `ipconfig`, and none
of 127.0.0.1 or 169.254.x.x. Then build forum and scan its QR from
a phone on the same network.
