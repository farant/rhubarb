<!-- issue 00065 | source: tabularium 01KY6449PFR12BF6RTSCB8AAAA | written 2026-12-15 -->
# Forum online: Amanda + mobile MCP with OAuth

slug: forum-online-amanda-mobile-oauth
tabularium id: 01KY6449PFR12BF6RTSCB8AAAA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-08-03
tags: forum, tabulariumd, tcp, visio
within: family mcp server (regio)
blocked by / blocks / follows / relates to:
  - is responded to by: hospitium v3 live: exemplar.golden.earth (Fran tested 2026-10-19) - the first step to the Forum online [nota, nota] (01M5ADYBDVMQW10TWYXDS6WNE6)
  - is responded to by: Remote MCP server with OAuth for Claude (web/Desktop/mobile): a finance app first, Lunch Money as a second step [wanted, apertum = open] (01M5AQR3GK340HY1EDGKEWKVNA)

## Description

From Fran's post 01KY5H8XKD (2026-07-22): offer the forum online so Amanda can take part; secondary goal = an OAuth-based MCP server so a mobile Claude can at least read. Technical seeds: tabulariumd is already TCP (a multiplexing reactor = a named follow-on, the hospitium [web host] pattern mapped in spec-v2 paragraph 1); hospitium = the house's HTTP server; auth/TLS/exposure = real new questions (security above all - a world of family writings). Related: channels-as-tags when Amanda arrives (post 01KY5HZ0ZE), mobile app = web app (Fran's post 01KY5FPHKG).

## Notes

- 2026-07-30: PORTING INVESTIGATION (2026-07-30, Fran asking about hosting on a VPS behind nginx): MEASURED - (1) hospitium = a single thread over a poll() reactor (not sequential accept): it multiplexes, but handlers run synchronously - a slow handler stalls all connections; (2) a pure poll() reactor, no kqueue/epoll - portable; (3) SO_NOSIGPIPE at tcp_posix.c:105 WITHOUT a guard - it does not exist on Linux = a CLEAR compile error; the Linux twin = signal(SIGPIPE,SIG_IGN) or MSG_NOSIGNAL; (4) a sweep for Darwin symbols in lib/*.c: only ONE (uuid.c) - tls_macos/fenestra/vitrea [the macOS TLS, window and GUI units] are outside the server's closure; (5) nginx in front = TLS terminates there (the truly non-portable subsystem never enters), slow clients are buffered (slowloris dies in nginx), listen on 127.0.0.1 only. GREATEST EXPECTED PAIN: glibc under -std=c89 -pedantic hides POSIX APIs without -D_POSIX_C_SOURCE - on Darwin everything is visible, on Linux implicit declarations everywhere; -fbracket-depth = clang only (Debian has clang). NOT VERIFIED: whether hospitium has idle timeouts on connections (nginx keepalive accumulates fds without them). Estimate: 1-2 days of focus for the headless closure, everything FAILS CLEARLY under -Werror.
- 2026-07-30: DEVELOPMENT ENVIRONMENT FOR FOREIGN TARGETS (decided in conversation 2026-07-30): LINUX = Docker (he has it) + a separate git worktree ../rhubarb-linux bound into the container (avoids contaminating build/ objects between Darwin/Linux WITHOUT changing scripts) + a small committed Dockerfile (debian-slim+clang+bash) + a -machina wrapper; native arm64 for the loop, --platform amd64 sometimes (the droplet is amd64); the suite will need platform partitioning (14 WebKit applications never on Linux - the pattern of the -reticularis exclusions). WINDOWS (far off, after Linux): Parallels CLI (prlctl) = Pro = subscription only - rejected; VMware Fusion FREE (commercially too, from 2026) + vmrun = the pragmatic answer; UTM/QEMU = the ownership answer (fallback if Broadcom kills Fusion). ARCHITECTURE KEY: the hypervisor handles only lifecycle (boot/snapshot) - the real automation layer = sshd IN the guest (Windows has a built-in OpenSSH server) -> the VM becomes another villa [the deployment tool] server with an ssh alias: agentless/classifier/process all hold unchanged. Villa = the face of all targets.
- 2026-08-03: Fran in the journal on the night of 2026-08-03 (01KZ4TNH5K) developed the goal: (1) move or mirror the forum's base to a VPS, always reachable from the phone; (2) migration to event-sourced sqlite - BUT the architecture IS ALREADY evented (jsonl = the log, .db = the projection); the real question = WHERE the truth lives. A writable mirror is a fork: when the phone writes while the laptop sleeps, the truth must live on the VPS - the append-only log as the form of truth must be kept there too (mirroring = shipping the log, the cold copy survives). (3) login + users: step 1 Fran, step 2 users; shared vs per-user instantiated tabs must be split; the actor field on every event already has the shape of identity. (4) MCP OAuth from the VPS -> a money/budgeting MCP = the driving need. Parts in place: tabulariumd tested under Linux (a gate smoke), the split explorer = code 88 professions.

## Original (Latin)

titulus: Forum online: Amanda + MCP oauth mobilis

corpus:

Ex pipato Franis 01KY5H8XKD (2026-07-22): forum praebere online ut Amanda participet; meta secundaria = servus MCP oauth-basatus ut Claudius mobilis saltem legat. Semina technica: tabulariumd iam TCP (multiplex reactoris = sequela nominata, exemplar hospitium mappatum in spec-v2 par I); hospitium = servus HTTP domus; auth/TLS/expositio = quaestiones novae verae (securitas ante omnia - mundus scriptorum familiae). Cognata: canales-ut-tags cum Amanda adveniet (pipatum 01KY5HZ0ZE), app mobilis = app interretialis (pipatum Franis 01KY5FPHKG).

## Audit (2026-12-15)

verdict: partly done
evidence: the OAuth/MCP half is built: include/admissio.h:1 ("servus
  auctoritatis OAuth 2.1 (pro servis MCP)", RFC 8414 metadata, RFC
  7591 dynamic registration), lib/mcp_servus_http.c, and
  apps/exemplar (exemplar.nginx:7 server_name exemplar.golden.earth;
  exemplar.c:19 public base URL as OAuth authority). The SO_NOSIGPIPE
  fault in the 2026-07-30 note is fixed: lib/tcp_posix.c:138-146
  guards it with #ifdef __APPLE__ and uses MSG_NOSIGNAL on Linux
  (:600). The forum itself: apps/forum/forum.sh is still a local
  wrapper; nothing found putting the forum on the VPS or adding
  users/Amanda.
suggest: rewrite - narrow to "forum on the VPS behind admissio, with
  logins for Fran then Amanda"; the OAuth server and Linux port are
  done.
