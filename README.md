## first time setup

you need git, bash and clang (on a mac: the xcode command line tools).
then, from the root of the clone:

```sh
$> ./tools/ferramenta_struere.sh
```

that builds `bin/ferramenta` (small tools our scripts use: json,
timing, checksums, file facts) and, if they are missing, the two
programs it needs first: `bin/aedilis` and `bin/fabrica`. run it again
after pulling if a script says "ferramentum ignotum" (unknown tool):
that means your copy is older than the scripts.

## running something

the tests:

```sh
$> ./compile_tests.sh piscina    # tests with "piscina" in the name
$> ./compile_tests.sh            # all the root tests
```

a windowed demo (mac only):

```sh
$> ./compile_tests.sh combinado
$> ./bin/probatio_combinado
```

## where it works

- macos: everything. this is where it is developed
- linux (ubuntu 24.04): the libraries, the command line tools and most
  of the tests. no windowed apps yet
- windows: most libraries compile. `./porta_windows.sh` (from git bash,
  with visual studio installed) checks which. of the tools,
  `bin/ferramenta` builds with the same setup command as above;
  `bin/fabrica` doesn't build there yet

<img width="726" height="960" alt="image" src="https://github.com/user-attachments/assets/6d96896a-9a2f-4875-8de6-9e45c8c94547" />
<img width="2000" height="1250" alt="image" src="https://github.com/user-attachments/assets/9cfbd509-5f8f-4d67-a7df-b5538359ce68" />

aspirational 😅
<img width="918" height="914" alt="image" src="https://github.com/user-attachments/assets/442cd859-fff3-4282-82fa-2d2e9372407f" />
<img width="728" height="562" alt="image" src="https://github.com/user-attachments/assets/05f8207b-f1da-4356-9cfb-6f9cf293675f" />
<img width="1200" height="750" alt="image" src="https://github.com/user-attachments/assets/9038d011-c067-4b44-a412-b9ef07eabc30" />
