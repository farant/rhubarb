# Issues by severity and type

A second index beside [README.md](README.md), for finding what is serious. It covers the 248 defects found by reading the code on 2026-12-15 (issues 00634 onward) and the tabularium tickets recorded as defects. The other tabularium tickets are wanted features, parked work and questions; they are in the README with their audit verdicts.

**Severity** is the judgement written in each issue file. **Type** is sorted here by rule from the title and file name, so some are misfiled; the issue file is the authority. **Evidence** is `reproduced`, `read` or `reported`, as the README explains; across all 883 issues: read 840, reported 42, reproduced 1 (00650, closed). Nothing else has been reproduced yet, so the high and medium tables below are the queue for it.

| Type | High | Medium | Low | All |
|---|---|---|---|---|
| bug or hazard | 2 | 24 | 64 | 90 |
| stale docs | 0 | 0 | 68 | 68 |
| portability | 5 | 18 | 16 | 39 |
| test gap | 3 | 12 | 20 | 35 |
| duplicate or dead code | 0 | 2 | 14 | 16 |
| **all** | 10 | 56 | 182 | 248 |

## High severity (10)

| No. | Title | Type | Evidence |
|---|---|---|---|
| [00636](00636-arca-locked-bucket-409-not-already-there.md) | arca treats only 412, not a locked bucket's 409, as "already there", so a re-put fails the sealing run | bug or hazard | read |
| [00637](00637-daemon-started-with-shell-syntax.md) | The tabulariumd daemon is started through system() with POSIX shell syntax and polled with `sleep 0.2` | portability | read |
| [00638](00638-long-is-32-bit-on-windows.md) | Values of time, size and id pass through 'long', which is 32 bits on Windows | portability | read |
| [00639](00639-materia-silva-oracle-assumes-macos-nm.md) | materia's silva oracle parses nm output in macOS form and cannot pass on Linux | test gap | read |
| [00640](00640-native-fault-uncaught-on-linux-arm64.md) | On Linux arm64 a fault in native code kills the process instead of halting the program | portability | read |
| [00641](00641-native-stack-arguments-assume-apple-abi.md) | The native backend lays out stack arguments by Apple's rule on every host | bug or hazard | read |
| [00642](00642-silva-type-sizes-fixed-to-apple-arm64.md) | silva sizes and lays out C types for Apple arm64 only | portability | read |
| [00643](00643-tabulariumd-wraps-socket-with-fdopen.md) | tabulariumd turns each accepted socket into stdio streams with dup and fdopen, which Windows cannot do | portability | read |
| [00644](00644-tests-pass-after-judging-nothing.md) | A test or oracle reports success when the program or corpus it needs is absent | test gap | read |
| [00645](00645-tree-walking-tests-pull-every-producer.md) | Two silva tests that walk the tree make every producer script a test prerequisite | test gap | read |

## Medium severity (56)

| No. | Title | Type | Evidence |
|---|---|---|---|
| [00646](00646-arca-sealing-has-no-schedule.md) | Nothing runs arca on a schedule: no timer, unit or deploy script seals the volumen | bug or hazard | read |
| [00647](00647-exact-compared-output-depends-on-system-libm.md) | Tests digest or byte-compare output that passes through the system math library | test gap | read |
| [00648](00648-flatura-compressed-size-bound-too-small.md) | flatura_maxima_magnitudo_compressa can be smaller than the real compressed output | bug or hazard | read |
| [00649](00649-flatura-growing-mode-unchecked-distance.md) | flatura's growing inflate does not reject a distance before output start and reads uninitialised window bytes | bug or hazard | read |
| [00650](00650-fp-contract-unset-for-gcc-and-msvc.md) | The gcc and MSVC test builds do not forbid fused multiply-add by flag (closed 2026-12-28) | test gap | reproduced |
| [00651](00651-genera-biblia-links-system-sqlite.md) | tools/genera_biblia.c builds against the system sqlite, not the vendored one | bug or hazard | read |
| [00652](00652-gesta-oratio-tests-outside-portability-gates.md) | gesta and oratio tests run on macOS only; no Linux or Windows gate runs them, and oratio's library is never compiled off the Mac | test gap | read |
| [00653](00653-home-and-tmp-assumed-posix.md) | HOME, TMPDIR and /tmp are assumed, and no Windows equivalent is looked up | portability | read |
| [00654](00654-hospes-puts-windows-on-posix-arm.md) | tools/hospes.sh detects Windows but gives it the POSIX variant and -lm | portability | read |
| [00655](00655-knotapel-commits-compiled-macos-binaries.md) | 159 compiled macOS arm64 binaries are committed inside knotapel | portability | read |
| [00656](00656-knotapel-demos-lack-posix-feature-macro.md) | Seven house-library knotapel demos use C99 library calls that glibc hides under -std=c89 | portability | read |
| [00657](00657-knotapel-snapshots-d125-d127-macos-only.md) | The frozen snapshots of knotapel demos 125 and 127 compile only on macOS | portability | read |
| [00658](00658-lectiones-append-not-atomic-on-windows.md) | lectiones relies on atomic O_APPEND, which Windows does not give across processes | portability | read |
| [00659](00659-machine-assumptions-undeclared.md) | Type sizes, byte order and float format are assumed and nowhere declared or checked | bug or hazard | read |
| [00660](00660-macho-fat-header-read-wrong-byte-order.md) | macho refuses real fat (universal) binaries because it reads the big-endian fat header in host order | portability | read |
| [00661](00661-macho-library-calls-exit-on-error.md) | macho library prints and calls exit(1) instead of returning an error | bug or hazard | read |
| [00662](00662-mensura-contextus-has-no-test.md) | mensura_contextus has no test, and its new Windows branch behaves differently | test gap | read |
| [00663](00663-officina-test-runner-macos-only.md) | officina's test runner and native-output capture build only on macOS | test gap | read |
| [00664](00664-photo-original-keeps-gps-location.md) | imago_photographica keeps the original photo bytes with the camera's GPS block | bug or hazard | read |
| [00665](00665-port-gates-skip-parser-folders.md) | Linux and Windows port gates never compile md, css, html, xml, toml or half of materia | test gap | read |
| [00666](00666-posix-certifier-asserts-darwin-layouts.md) | auspex_posix.sh asserts Darwin structure layouts and cannot pass on Linux | portability | read |
| [00667](00667-praeconium-path-buffer-short-when-env-empty.md) | praeconium_via sizes its buffer by an empty RHUBARB_COLLOQUIA, then writes HOME into it | bug or hazard | read |
| [00668](00668-processus-header-names-only-posix-variant.md) | processus.h states POSIX behaviour as the contract; the Windows variant differs on four points | portability | read |
| [00669](00669-r2-instrumentum-posix-only-and-eintr.md) | r2_instrumentum.c is portable-named but POSIX-only, and its token read stops on EINTR | portability | read |
| [00670](00670-rete-has-no-windows-body.md) | rete (the local-address lister) has no Windows body, so nothing that pairs a phone by QR can link on Windows | portability | read |
| [00671](00671-shell-script-triage-reduce-outside-dependence.md) | Shell-script triage: 466 scripts, the Windows test path, and ten to replace first | test gap | read |
| [00672](00672-silva-forma-test-needs-clang-undeclared.md) | The silva_forma test needs clang on PATH and nothing says so | test gap | read |
| [00673](00673-silva-popen-aedilis-bypasses-platform-layer.md) | silva runs bin/aedilis through popen and a POSIX shell line instead of the house process layer | portability | read |
| [00674](00674-stack-crash-pins-unguarded-off-macos.md) | css and toml pin a macOS stack-overflow crash on every platform | portability | read |
| [00675](00675-string-library-negative-char-to-ctype.md) | chorda passes possibly negative char values to the ctype functions | bug or hazard | read |
| [00676](00676-suite-runners-name-clang-directly.md) | Suite runners call clang by name, so none can run under MSVC | portability | read |
| [00677](00677-tabularium-launchers-link-sqlite-without-libm.md) | gesta/tabularium.sh and gesta/frigida.sh link sqlite (FTS5 calls log) without -lm | portability | read |
| [00678](00678-tests-exec-bin-bash-and-shell-scripts.md) | Test binaries run /bin/bash and shell scripts, which native Windows cannot | test gap | read |
| [00679](00679-toml-xml-suites-need-python3.md) | The toml and xml test suites run python3 through their post actions | test gap | read |
| [00680](00680-unused-unistd-include-pins-windows.md) | manus.c and nundinae_apple.c are kept off Windows by unistd.h includes they do not use | duplicate or dead code | read |
| [00681](00681-vitrea-servus-cannot-take-photo-uploads.md) | vitrea_servus fixes requests at 1 MB and gives no way to add a route, so it cannot take a phone photo | bug or hazard | read |
| [00682](00682-windows-calls-ansi-api-without-utf8-manifest.md) | Windows code calls only the ANSI (…A) Win32 functions and sets no UTF-8 code page, so non-ASCII paths are mangled | portability | read |
| [00683](00683-windows-crt-linkage-left-to-default.md) | Windows builds take the C runtime linkage from cl's default; no script decides it | portability | read |
| [00684](00684-windows-gate-checks-syntax-only.md) | The Windows gate checks only syntax, and the variant rule never falls back to a _posix file, so missing Windows bodies go unseen | test gap | read |
| [00754](00754-base64-decoder-accepts-padding-mid-input.md) | base64_decodificare accepts '=' inside the input and decodes it as zero bits | bug or hazard | read |
| [00755](00755-crusta-effectus-tool-unbounded-sprintf.md) | crusta's effectus tool formats census rows and paths with unbounded sprintf into fixed stack buffers | bug or hazard | read |
| [00756](00756-css-parser-recurses-without-depth-limit.md) | The css parser recurses on the C stack with no depth limit and crashes on deep nesting | bug or hazard | read |
| [00757](00757-entity-delete-leaves-relations-behind.md) | Deleting an entity in entitas_repositorium_impl leaves its relations and back-references in place | bug or hazard | read |
| [00758](00758-eventus-stml-drops-menu-item-number.md) | eventus_stml neither writes nor reads the menu item number, so replayed menu events lose their item | bug or hazard | read |
| [00759](00759-exemplar-tail-buffer-overflows.md) | exemplar's NFA compiler writes past its 256-entry static tail buffer when a pattern has many '?' atoms | bug or hazard | read |
| [00760](00760-fasti-local-time-written-as-utc.md) | fasti_nunc returns local time, but callers write it out as UTC | bug or hazard | read |
| [00761](00761-http-redirect-follower-leaks-credentials-cross-origin.md) | http_exsequi_cum_redirectionibus sends Authorization and Cookie to whatever host a redirect names | bug or hazard | read |
| [00762](00762-knotapel-ring-headers-unchecked-long-overflow.md) | knotapel's raqiya, gauss and eisenstein headers multiply in unchecked long | bug or hazard | read |
| [00763](00763-materia-writer-recursion-crashes-deep-trees.md) | materia's byte writer and STML projection recurse and crash (SIGSEGV) on deep trees | bug or hazard | read |
| [00764](00764-nota-frigida-legacy-forms-skip-json-escaping.md) | nota_frigida's legacy note and -crea forms paste text into JSON without escaping | bug or hazard | read |
| [00765](00765-nuntium-length-check-wraps-on-hostile-input.md) | nuntium's reader and persistentia_nuntium's log reader check lengths with a sum that wraps | bug or hazard | read |
| [00766](00766-pictor-actiones-test-crashes-intermittently.md) | probatio_pictor_actiones segfaults intermittently (open since 2026-10-07) | test gap | reported |
| [00767](00767-processus-windows-ignores-stdin-and-inherit-options.md) | processus on Windows silently ignores the introitus (stdin data) and effusio_hereditata options | portability | read |
| [00768](00768-router-ignores-path-segments-beyond-sixteen.md) | router drops request path segments beyond sixteen, so a longer path can match a shorter route | bug or hazard | read |
| [00769](00769-sentence-splitter-abbreviations-swallow-common-words.md) | sententia_fissio treats may, no, am, ad, every single letter and more as abbreviations, also before ? and ! | bug or hazard | read |
| [00770](00770-silva-hospes-leaves-public-functions-uncalled.md) | hospes leaves about 52 silva.h functions uncalled despite its every-declaration-called rule | duplicate or dead code | read |

## Defects recorded in tabularium (5)

| No. | Title | Audit verdict | Evidence |
|---|---|---|---|
| [00263](00263-natura-tests-break-cold-tree-manifests.md) | natura: the canones/glossae/quaesitor tests break in a COLD tree - natura_struere demands the aedilis manifests of all 4 tools before the first binary | already done | read |
| [00264](00264-formator-r5-ignores-nesting-depth.md) | formator rule R5 (four-space indentation) does not judge nesting depth: a whole 'si' block one level too deep is called CONFORMING | still valid | read |
| [00265](00265-effectus-census-single-pool-memory-growth.md) | effectus -census: peak memory ~4.6 GB (RSS) for 306 scripts - one pool for the whole census, nothing returned between files | still valid | read |
| [00266](00266-crusta-colonless-parameter-operators-not-tokenized.md) | crusta: ${H-d} and ${H=d} (without ':') do not tokenize the operator - '-'/'=' is left in the argument ('-d'); ${H:-d} is right | still valid | read |
| [00267](00267-effectus-summary-attributes-not-escaped.md) | effectus summaries on disk were UNREADABLE where a site's text held '"' (via=""$X""): raw STML attributes emitted, effectus did not escape | already done | read |

## Low severity, by type (182)

### bug or hazard (64)

- [00685](00685-aedilis-popen-exit-status-never-checked.md) Callers that read bin/aedilis through popen never check its exit status
- [00686](00686-arca-spec-status-says-not-built.md) arca-spec.md's status line still says "Not built"
- [00687](00687-arena-aligns-offset-not-address.md) The arena aligns the offset inside a block, not the address, so alignments above malloc's are not honoured
- [00688](00688-arx-caeli-portal-not-replaced.md) arx_caeli keeps the old portal relation when a card's destination changes
- [00689](00689-audit-probes-kept-after-fixes.md) Audit probes are kept after their defect is fixed, so the probe folder no longer says what is open
- [00692](00692-briar-fabrica-mode-t-cast-needs-sys-stat.md) briar_fabrica.c includes sys/stat.h only to cast a constant to mode_t
- [00693](00693-briar-fragment-id-accepts-reserved-at-sign.md) briar fragment ids accept `@`, the reserved template spelling, and the spec's rule differs from the code
- [00696](00696-color-and-thema-depend-on-each-other.md) The colour library and the theme depend on each other
- [00697](00697-concha-layout-stub-reports-success.md) concha_ponere_layout ignores its arguments and reports success
- [00698](00698-constant-time-compare-private-copies.md) Five private constant-time compares exist beside the public sigillum_aequale
- [00706](00706-knotapel-claims-index-misses-d135-d136.md) knotapel claims.md has no entry for demos 135 and 136
- [00708](00708-knotapel-float-rule-unclear-for-reporting.md) knotapel's no-floating-point guidance has no stated exemption and is not followed by the exact audits
- [00709](00709-manus-deadlines-use-wall-clock.md) manus measures its waits on the wall clock, which can jump
- [00714](00714-mundus-idle-time-grows-unbounded.md) mundus idle time grows without bound as f32 and is cast to int for the frame key
- [00716](00716-musl-pin-list-lacks-glibc-pins.md) The musl lane's pin list is empty though the glibc list pins six Mac/Android-only files
- [00725](00725-pinacotheca-delete-key-does-nothing.md) pinacotheca_visus: the d key reports handled and does nothing (undated TODO)
- [00730](00730-reactor-header-still-says-poll.md) reactor.h says it uses poll(); it goes through fossa_exspectare
- [00731](00731-registrum-commandi-header-pulls-in-editor.md) registrum_commandi.h includes pagina.h only for one pointer member
- [00739](00739-sqlite-vendored-without-provenance-record.md) Vendored sqlite has no checksum or provenance record, unlike bearssl
- [00743](00743-tabularium-header-lists-five-tools.md) tabularium.h says the server has five tools; it now lists fifteen
- [00745](00745-tessera-amalgam-differs-by-generating-host.md) The committed tessera amalgam is a Mac build, and regenerating it on Ubuntu rewrites it
- [00749](00749-toml-floats-need-c99-strtod.md) toml reads inf and nan through strtod, which C89 does not require
- [00753](00753-zlib-wrapper-private-copies-git-imago-png.md) git.c and imago_png.c keep private zlib/Adler-32 code that flatura now provides
- [00771](00771-actor-header-says-mailboxes-lazy.md) actor.h says mailboxes are allocated lazily, which actor does not do; capsa_tollere shifts the whole queue on every pop
- [00772](00772-admonitiones-arena-grows-on-every-add.md) admonitiones copies every notification into a session-long arena and never reclaims it
- [00775](00775-aetherophonum-manifest-lists-three-instruments.md) aetherophonum's manifest names three instruments; the pane cycles five
- [00776](00776-applicationes-page-covers-four-apps.md) applicationes.html describes 'the four applications in apps/'; apps/ has 9 programs and 17 manifest apps
- [00787](00787-briar-unreleased-breaking-changes-version-unchanged.md) briar has shipped breaking corpus changes since v4 while -versio still reports v4
- [00789](00789-canon-date-accepts-impossible-days.md) canon's date value kind accepts impossible dates such as 2026-02-31
- [00791](00791-capsula-caudae-adiungere-lags-capsula-generare.md) capsula_caudae_adiungere silently ignores sections outside a fixed list and globs one level only
- [00792](00792-chorda-bytes-legibilis-decimal-not-binary.md) chorda_ex_bytes_legibilis divides by 1000 though its header examples are 1024-based
- [00796](00796-color-ex-palette-index-unchecked.md) color_ex_palette reads the palette table with an unchecked index
- [00799](00799-delineare-gradients-grow-arena-every-call.md) delineare's dithered gradients allocate error rows from the context arena on every call
- [00801](00801-elementa-text-field-relies-on-producta.md) elementa's text field reads typed characters from producta, which eventus.h says is set only under modifiers
- [00807](00807-figura-pingere-unprefixed-global-function.md) figura exports a public function named plain "pingere", with no library prefix
- [00811](00811-forum-capsule-committed-uncompressed.md) forum's generated capsule (1.9 MB C file) is committed uncompressed, unlike villa and mensor
- [00813](00813-functio-header-says-augmented-sixths-not-yet.md) functio.h says augmented sixths are "not yet"; the same header and the body implement them
- [00814](00814-genera-biblia-emits-accessors-now-in-lib.md) tools/genera_biblia.c still emits the accessor functions that now live in lib/biblia.c
- [00815](00815-generare-builds-shell-line-unquoted.md) generare joins directive arguments and file path unquoted into a system() line
- [00820](00820-imago-opus-header-pulls-in-decoders.md) imago_opus.h includes imago.h, so code that only scales drags in the image decoders
- [00823](00823-internamentum-vacare-breaks-pointer-equality.md) internamentum_vacare leaves earlier interned pointers non-canonical without saying so
- [00824](00824-kalendarium-year-view-renders-month-grid.md) kalendarium accepts the year view (annus) but draws the month grid under a year title
- [00825](00825-knotapel-kill-caffeinate-script-hazard.md) knotapel/kill_caffeinate.sh kills every caffeinate process forever and has nothing to do with knotapel
- [00828](00828-lapifex-still-labelled-glr-after-archiving.md) lapifex_generare and lapifex_parsere still call themselves GLR after the GLR engine was archived
- [00829](00829-legacy-tools-eventus-inspector-fons-merge.md) Legacy tools still built: eventus_inspector defaults to an absent log; fons_merge overwrites its own input
- [00831](00831-librarium-collector-writes-stml-unescaped.md) librarium_collector writes STML by concatenation with no escaping
- [00835](00835-ludus-tessera-leans-on-tessera-internals.md) ludus_tessera restates tessera's width-policy mapping and compiles a source out of tessera/instrumenta
- [00836](00836-macho-dyld-info-only-macro-unparenthesised.md) MACHO_LC_DYLD_INFO_ONLY lacks parentheses, so comparing with it is always true
- [00838](00838-md-html-renders-excess-table-cells.md) md_html renders table cells beyond the header count, which GFM says to ignore
- [00839](00839-md-line-prefix-overflow-drops-bytes-silently.md) md_arbor silently drops a line's prefix tokens beyond 160, which would break the byte law
- [00840](00840-multipart-builder-unescaped-headers-weak-boundary.md) multipart builder pastes names unescaped into headers, uses a time-seeded boundary and drops fields silently
- [00841](00841-natura-canones-reserved-underscore-external-names.md) natura_canones.h exports six functions whose names begin with an underscore
- [00843](00843-nuntium-schema-generare-mangled-indentation.md) nuntium_schema_generare.c has expressions broken by about 100 spaces of indentation
- [00847](00847-pictor-canvas-starts-offset-first-frame.md) pictor's canvas starts with its top-left off-screen on the first frame
- [00848](00848-pictor-figurae-exports-figura-prefixed-names.md) pictor_figurae exports figura_* functions into the figura library's prefix
- [00849](00849-pictor-icon-size-blurs-on-ios.md) pictor's 634 px icon.png does not divide 1024, so the iOS icon is smoothed
- [00857](00857-silva-preprocessor-ignores-error-and-defined-file.md) silva's preprocessor passes #error through silently and answers defined(__FILE__) false
- [00863](00863-sputnik-syntaxis-card-untested-hand-kept.md) sputnik_syntaxis reference card is untested and a hand-kept copy of the language and entity API
- [00865](00865-statua-glb-header-claims-sole-gltf-knowledge.md) statua_glb.h says no module outside it knows glTF; statua_glb_scriptor writes glTF too
- [00866](00866-stml-macros-header-says-six-errors.md) stml_macros.h says expansion has six named errors; the enum has 31
- [00873](00873-two-fuzzy-matchers-quaerere-similitudo.md) Two fzf-style fuzzy matchers exist side by side: quaerere and similitudo
- [00876](00876-uuid-header-example-names-undefined-namespace.md) uuid.h's example names UUID_NAMESPACE_DNS, which is defined nowhere
- [00877](00877-verificatio-sigilli-built-by-nothing.md) gesta's verificatio_sigilli is built and run by nothing
- [00878](00878-vicipaedia-fetches-deprecated-rest-v1-endpoint.md) vicipaedia fetches articles from Wikimedia's deprecated rest_v1 endpoint

### stale docs (68)

- [00691](00691-briar-crusta-tessera-claude-md-stale.md) briar, crusta and tessera CLAUDE.md give a stale spec version, gate count and dependency list
- [00695](00695-briar-transclusion-scan-ignores-comments-unused-fragments.md) briar treats a `<<#` line inside a C comment or string as a transclusion, and never checks unused fragments
- [00700](00700-eigenflower-claude-md-stale-demo-count.md) eigenflower/CLAUDE.md still says knotapel has 109 demos
- [00701](00701-fabrica-header-omits-aedilis-dependency.md) fabrica.h omits that the judge depends on aedilis_hospes
- [00704](00704-historia-comment-denies-chorda-ex-s64.md) historia says the house has no chorda_ex_s64 and loses exactness through f64
- [00707](00707-knotapel-explorers-log-stale.md) knotapel/CLAUDE.md asks for explorers-log.md updates but the log stops at 2026-10-13
- [00713](00713-moderamen-docs-name-old-file-and-windows-later.md) The pad library's spec and comments still say "no code exists", name a source file that was never made, and treat Windows as future
- [00717](00717-nomina-header-omits-blocking-windows-body.md) nomina.h promises non-blocking resolution and omits the Windows body, which blocks
- [00718](00718-officina-claude-md-corpus-state-stale.md) officina/CLAUDE.md gives the corpus state of 2026-11-30 and does not mention M6
- [00722](00722-oratio-claude-md-status-stale.md) oratio/CLAUDE.md status stops at 2026-10-17 under a heading dated 2026-09-08
- [00724](00724-oratio-notes-cite-uncommitted-census-scripts.md) oratio/CLAUDE.md cites six census scripts that were never committed
- [00728](00728-processus-comments-call-poll-loop-select.md) processus file head and header call the poll() loop a select() loop
- [00732](00732-rhubarb-map-txt-stale.md) rhubarb's MAP.txt heads "Last updated 2026-08-17" with counts a third of today's
- [00733](00733-silva-claude-md-orientation-gaps.md) silva/CLAUDE.md misplaces history, omits two generators, misplaces a path and undersells silva_arbor.c
- [00734](00734-silva-claude-md-stale-piscina-example.md) silva/CLAUDE.md's origo fallback example points at the wrong line
- [00735](00735-silva-claude-md-unexplained-rules.md) silva/CLAUDE.md states three accidents as conventions and ten choices without their reasons
- [00740](00740-stale-comments-md-css-materia.md) Stale comments in md_decoctum.h, css_arbor.c and materia/CLAUDE.md
- [00747](00747-testa-header-omits-ios-shell.md) testa.h lists the macOS and Android shells but not testa_ios.m
- [00748](00748-tls13-header-omits-bearssl-and-entropy.md) tls13.h does not say it rests on BearSSL, and it seeds from a second entropy source
- [00752](00752-vexilla-usage-comment-stale-benchmark-flag.md) vexilla.sh's usage comment still adds -O2 for benchmarks though the table carries it
- [00773](00773-aedilis-doc-page-omits-cli-flags.md) aedilis.html names none of bin/aedilis's flags; the tool's header still says 'Phasis A'
- [00777](00777-apps-stale-comments-vicus-villa-exemplar.md) Stale comments in vicus.c, villa.c, villa.sh and exemplar.sh (a nonexistent -invitatio option)
- [00778](00778-archivum-arbor2-map-and-validator-stale.md) archivum's ARBOR2_MAP.txt gives counts from January, and validate_glr_counts.sh checks a table layout that no longer exists and so passes vacuously
- [00779](00779-archivum-doc-pages-stale-and-silent-on-defects.md) Doc pages for the archived parser libraries are stale or silent on their stubs and known defects
- [00780](00780-arx-caeli-header-example-wrong-signature.md) arx_caeli.h's usage example calls arx_caeli_creare with three arguments; it takes one
- [00782](00782-base64-doc-page-omits-base64url.md) docs/bibliothecae/base64.html omits base64url, half the library
- [00783](00783-biblia-doc-page-says-header-only.md) docs/bibliothecae/biblia.html says biblia is header-only; lib/biblia.c holds the accessors
- [00784](00784-bitmap-font-tables-copied-per-includer.md) The 6x8 and 8x16 bitmap font tables are static in headers, so every including file gets its own copy
- [00785](00785-briar-docs-stale-roots-helpers-computus.md) briar's doc page, CLAUDE.md and computus.sh say things that are no longer true
- [00788](00788-calendarium-doc-page-stale-count-and-users.md) calendarium_liturgicum doc page gives 24 functions (there are 25) and names calendario_visus as its only user
- [00790](00790-canon-header-dialect-counts-stale.md) canon.h counts the house's STML dialects as five and the .stml dialects as four; both counts are dated
- [00793](00793-clipboard-platform-doc-page-stale.md) clipboard_platform's doc page and header say images only; text writing was added 2026-10-22
- [00794](00794-clonatio-doc-page-stale.md) clonatio's doc page says only the macOS variant exists and that different volumes fail
- [00797](00797-coloratio-multiline-states-never-set.md) coloratio declares comment, string and STML line states it never sets; its doc page says multi-line strings and comments work
- [00800](00800-doc-pages-predate-later-library-features.md) Generated doc pages for organum, pictor, piscina, portae, norma and partitio_aestimatio predate features added since
- [00804](00804-eventus-stml-header-example-stale.md) eventus_stml.h's format example shows typus and delta_x, which are no longer written
- [00805](00805-fabrica-doc-pages-omit-four-verbs.md) fabrica doc pages never mention the quid, consilium, legentes or clavis-thesauri verbs
- [00810](00810-fons-header-mapping-table-stale.md) fons.h's codepoint mapping table no longer matches fons.c
- [00818](00818-header-comments-stale-six-libraries.md) Stale header comments in indagatio_genera, layout, mensa, memoria_processus, moderamen_fons_forma, librarium_visus
- [00819](00819-hpack-html-lexema-headers-stale-stage-wording.md) hpack.h and html_lexema.h opening comments describe finished work as future
- [00821](00821-importatio-visus-zoom-comment-and-vestigial-debounce.md) importatio_visus.h gives a zoom range the code does not use, and keeps debounce fields that debounce nothing
- [00822](00822-instrumenta-page-omits-most-tools.md) instrumenta.html, the tools catalogue, omits 52 of the 94 programs in tools/
- [00827](00827-knotapel-public-docs-predate-exact-audits.md) docs/knotapel.html and knotapel/research/README.md state results that claims.md marks fallen
- [00830](00830-libraries-without-doc-pages.md) Libraries and tools in use have no page in docs/bibliothecae (CLASS)
- [00833](00833-library-doc-stubs-contradict-code.md) Doc pages for insula, layout and mensa contradict the code; iussum, mensura, moneta, motus, iter_directoria lag it
- [00834](00834-library-doc-stubs-stale-f-to-i.md) Doc stubs for libraries fabrica to importatio_visus name a wrong function or say things no longer true
- [00844](00844-officina-interpretare-usage-and-plugin-readme-stale.md) officina: the usage comment of interpretare.sh describes cursor.sh, and the legatus plugin README lists only the v0 methods
- [00845](00845-oratio-resolutio-header-stale-stml-path.md) oratio_resolutio.h still describes a per-sentence write-STML-then-read path removed in September; the census README's file and treebank counts disagree
- [00846](00846-persistentia-memoria-copies-events-shallowly.md) persistentia_memoria copies events shallowly though its comment says the event may be temporary
- [00850](00850-plist-doc-page-misstates-writer-escaping.md) plist.html says escaping is the XML layer's job, but the plist writer escapes text itself
- [00851](00851-qr-mask-penalty-omits-finder-pattern-rule.md) qr mask choice skips penalty rule 3 entirely, and QRModus declares modes never used
- [00852](00852-quaerere-doc-page-says-no-users.md) quaerere doc page says only its own tests use it; sancti does
- [00853](00853-registrum-commandi-executare-return-contradicts-header.md) registrum_commandi_executare returns the command's result, not found-and-run as its header says
- [00855](00855-silex-doc-page-describes-only-new.md) silex doc page describes only version 0 "new", not its version-control half
- [00856](00856-silva-header-and-usage-comments-stale.md) Stale header and usage comments across silva modules and tools
- [00860](00860-sonitus-header-example-names-missing-preset.md) sonitus.h usage example asks for preset "laser", which does not exist
- [00861](00861-specula-doc-page-says-no-inotify.md) specula doc page says Linux inotify is not written; it is
- [00862](00862-sputnik-lexema-stale-comment-empty-error.md) sputnik_lexema says template strings are deferred (they are built) and sputnik_lexicare never fills its error message
- [00864](00864-stale-comments-natura-negotia-nomenclator-partitura.md) Stale header comments in natura, negotia, neumae_ductae, nomenclator, partitura and persistentia
- [00868](00868-tcp-doc-page-misses-windows-and-functions.md) tcp doc page names only tcp_posix.c and omits tcp_incipere, tcp_redintegrare and tcp_ex_fossa
- [00869](00869-terminalis-comment-says-pty-unavailable.md) terminalis_posix.c says pty testing waits because posix_openpt is unknown; pseudoterminale exists
- [00871](00871-tls-doc-page-and-header-comments-stale.md) tls doc page describes SecureTransport in a deleted tls_macos.m; tls.h comments sit above the wrong functions
- [00872](00872-tool-usage-comments-drift-from-code.md) Tool header comments and usage texts omit verbs and flags the code has (CLASS)
- [00874](00874-uri-url-doc-pages-stale.md) uri doc page says only its tests use it; url doc page omits url_viam_decodificare and most users
- [00879](00879-vicus-applicatio-header-doc-say-three-kinds.md) vicus_applicatio.h and its doc page say it registers scriba, pictor and terminale; it registers twenty kinds
- [00880](00880-vigilia-header-says-macos-only.md) vigilia.h says 'macOS ex decreto'; the body has Linux and Windows branches, and the doc page omits the silence policy
- [00881](00881-vim-doc-page-clipboard-size-stale.md) vim doc page says the clipboard holds 32 lines; it holds 128 lines of 256 bytes since 2026-10-22
- [00883](00883-xml-doc-page-describes-deleted-library.md) docs/bibliothecae/xml.html documents the deleted lib/xml.c and is wrong on every point

### portability (16)

- [00690](00690-bible-text-one-oversized-string-literal.md) biblia_dr.c is one 4.6 MB string literal, perhaps beyond MSVC's limit
- [00694](00694-briar-run-needs-bin-sh-and-exec.md) briar builds through /bin/sh and becomes the program through exec, which does nothing on Windows
- [00702](00702-fenestra-header-names-missing-platform-files.md) The window header names fenestra.m and fenestra_linux.c, and neither file exists
- [00703](00703-fenestra-imports-carbon-it-avoids.md) fenestra_macos.m imports Carbon though it says it avoids Carbon
- [00711](00711-memoria-exsecutabilis-windows-absent-undocumented.md) memoria_exsecutabilis has no Windows body and its header does not say so
- [00715](00715-musica-generators-unchecked-write-crlf.md) musica generators promise byte-for-byte output but nothing checks it, and they write in text mode (CRLF on Windows)
- [00726](00726-portable-units-fail-msvc-needlessly.md) atomus, aerarium and compilator fail MSVC though they are not platform files by name
- [00729](00729-processus-vivus-reports-dead-without-ps.md) processus_vivus on POSIX reports every pid dead when /bin/ps is absent
- [00736](00736-specula-ios-gets-posix-stub-silently.md) specula_macos.c says it serves iOS, but iOS builds take specula_posix.c, a stub there
- [00741](00741-strict-aliasing-stance-unrecorded.md) Strict aliasing is live at -O2 on gcc/clang and the choice not to disable it is recorded nowhere in the flag table
- [00744](00744-tabularium-renewal-needs-exec-and-bash.md) tabularium's self-renewal needs exec and a bash launcher; on Windows it silently does not renew
- [00746](00746-tessera-amalgam-posix-headers-no-windows-bridge.md) tessera's amalgam includes POSIX headers unconditionally, and no terminal unit has a Windows bridge
- [00786](00786-briar-symbolum-finds-only-lib-c-twins.md) briar's symbol lookup finds definitions only in lib/x.c, so client-root and platform symbols answer not-found
- [00795](00795-clonatio-posix-root-in-static-globals.md) clonatio_posix keeps the destination root in file-static globals, so concurrent clones interfere
- [00806](00806-fiducia-header-calls-windows-body-future.md) fiducia.h says the Windows body is still to come; it exists
- [00808](00808-filum-header-denies-windows-append-and-lock.md) filum.h says durable append and the file lock do not work on Windows; both do

### test gap (20)

- [00699](00699-crusta-oracle-bash-path-hardcoded-homebrew.md) crusta's bash oracle hard-codes /opt/homebrew/bin/bash
- [00710](00710-materia-test-makes-directory-through-shell.md) A materia test makes a directory with system("mkdir -p")
- [00712](00712-missing-tmux-or-openssl-fails-unnamed.md) Tests needing tmux or openssl fail as ordinary failures instead of a named not-run
- [00719](00719-officina-runner-uses-bsd-stat-form.md) officina/compile_probationes.sh calls BSD-only stat -f
- [00720](00720-oracle-fixtures-compare-printed-floats.md) The Clay layout oracle compares float results printed with %g as exact text
- [00721](00721-oracle-scripts-ignore-declared-interpreters.md) xml and toml gold scripts run python3 and xmllint from PATH, not the declared paths
- [00723](00723-oratio-environment-switches-undocumented.md) The oratio library reads 25 ORATIO_* environment variables; 12 are undocumented and the test runner does not clear them
- [00727](00727-probatio-navigator-tests-other-unit.md) probatio_navigator.c tests navigator_entitatum, not navigator.c
- [00737](00737-speculum-test-asserts-mac-sources-unguarded.md) probatio_speculum_fontium asserts a Mac-only source file without a Mac guard
- [00742](00742-tabula-characterum-header-includes-test-framework.md) tabula_characterum.h includes the test framework credo.h for a test helper
- [00751](00751-unit-tests-use-shell-and-mkstemp.md) saltuarius and ludus_tessera tests make fixtures through a POSIX shell and redirect stdout with mkstemp and dup
- [00774](00774-aedilis-silva-has-no-unit-test.md) aedilis_silva, the real include extractor behind the build, has no test of its own
- [00781](00781-audio-and-clipboard-adapters-untested.md) clipboard_platform and concentus_auditus are in use and have no test at all
- [00798](00798-copia-terminalis-has-no-callers.md) copia_terminalis (OSC 52) is called by nothing but its own test
- [00809](00809-first-generation-widgets-have-no-tests.md) arx_caeli, biblia_visus and calendario_visus have no tests
- [00812](00812-frigida-smoke-gate-asserts-live-record.md) frigida_fumus.sh asserts on the live record's content, so it reddens when the record changes
- [00854](00854-sententia-paginarium-has-no-test.md) sententia_paginarium (730 lines, used by librarium_lector) has no test
- [00867](00867-symbola-tempestivum-have-no-callers.md) symbola and tempestivum are called by nothing but their own tests
- [00870](00870-tessera-terminal-loops-lack-automated-test.md) tessera's posix pons and ludus_tessera_currere have no automated test
- [00882](00882-vindex-breakpoint-in-section-function-unresolved.md) vindex cannot set a breakpoint inside a test suite's section functions (reported)

### duplicate or dead code (14)

- [00705](00705-interval-arithmetic-only-private-copies.md) Interval arithmetic exists only as private copies, and the natural name collides with fasti.h
- [00738](00738-sqlite-flags-copied-in-six-places.md) The vendored sqlite compile flags are copied by hand into six build files
- [00750](00750-two-raw-terminal-implementations-duplicate-signals.md) tessera's POSIX bridge and lib/terminalis each implement raw mode and signal handling separately
- [00802](00802-embedding-generator-scripts-duplicated.md) Three near-identical scripts embed a file as a C byte array (norma_canon, organum_canon, organa_infixa)
- [00803](00803-entitas-definitions-cache-field-unused.md) entitas.h's proprietas_definitiones cache field is set to NULL and never used
- [00816](00816-git-private-sha1-duplicates-friatio.md) lib/git.c keeps its own SHA-1 instead of using friatio's
- [00817](00817-gutenberg-tools-duplicate-helpers-disagree-paths.md) Gutenberg tools copy helpers between files and disagree where the mirror lives
- [00826](00826-knotapel-legacy-ring-headers-duplicate-partitio.md) knotapel's scrutinium.h, gauss.h and eisenstein.h are unused copies superseded by include/partitio.h
- [00832](00832-librarium-reader-untested-duplicates-lector.md) First-generation librarium reader is untested, truncates paths silently, and duplicates lector
- [00837](00837-mcp-framing-copied-in-legatus-and-tabularium.md) legatus and tabularium keep private copies of the MCP server core that lib/mcp_servus was extracted from
- [00842](00842-norma-cycle-walker-copied-three-times.md) The named-schema cycle walk is copied between norma_stml and norma_ad_c
- [00858](00858-silva-tools-copy-judging-and-loader-code.md) silva tools carry private copies of examen's judging recipe and the header/file loaders
- [00859](00859-silva-unused-lr1-builder-and-dormant-lustrum.md) silva keeps an uncalled canonical LR(1) builder and the dormant lustrum tool
- [00875](00875-utf8-coding-duplicated-outside-utf8-library.md) entitates_html.c and quaestio.c hand-code UTF-8 encoding and decoding instead of using utf8

