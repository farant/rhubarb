/* probatio_fossa.c - fossae systematis sub ansa (lib/fossa_posix.c,
 * lib/fossa_windows.c): par, exspectatio, mora sine fossis, par
 * clausum, limites, signa. Probatio EADEM sub omni systemate. */
#include "postulata_posix.h"
#include "latina.h"
#include "fossa.h"
#include "fenestra_tempus.h"
#include "credo.h"
#include <signal.h>
#include <string.h>

/* Signum probationis: USR1 sub Windows non est - CRT SIGINT capit */
#ifdef _WIN32
#define SIGNUM_PROBAE  SIGINT
#else
#define SIGNUM_PROBAE  SIGUSR1
#endif

hic_manens volatilis sig_atomic_t _signa_visa = 0;

interior vacuum
_signa_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    fossa_signum_dimittere(SIGNUM_PROBAE);
    _signa_visa = 0;
}

interior vacuum
_signum_numerare (
    integer signum)
{
    (vacuum)signum;
    _signa_visa++;
}

/* fossa una, eventus petiti; reddita in *reddita */
interior s32
_exspectare_unam (
    integer  fossa,
        i32  petita,
        s32  mora_ms,
        i32* reddita)
{
    FossaExspectata f;
                s32 n;

    f.fossa    = fossa;
    f.petita   = petita;
    f.reddita  = ZEPHYRUM;
    n          = fossa_exspectare(&f, I, mora_ms);
    *reddita   = f.reddita;
    redde n;
}

interior vacuum
_sectio_par (
    CredoContextus* c)
{
    integer fines[II];
         i8 alveus[VIII];
        i32 reddita;

    (vacuum)c;
    CREDO_NECESSE(fossa_par_creare(fines));
    CREDO_VERUM(fines[ZEPHYRUM] >= ZEPHYRUM && fines[I] >= ZEPHYRUM);

    CREDO_GRADUS("nihil scriptum: non legenda, lectio non obstat");
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[ZEPHYRUM],
        (i32)FOSSA_LEGERE, ZEPHYRUM, &reddita), ZEPHYRUM);
    CREDO_AEQUALIS_I32(reddita, ZEPHYRUM);
    CREDO_AEQUALIS_S32(fossa_legere(fines[ZEPHYRUM], alveus, VIII), -I);

    CREDO_GRADUS("finis scribendus: paratus ad scribendum");
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[I], (i32)FOSSA_SCRIBERE,
        C, &reddita), I);
    CREDO_VERUM((reddita & (i32)FOSSA_SCRIBERE) != ZEPHYRUM);

    CREDO_GRADUS("tres octeti scripti: legenda, tres leguntur");
    CREDO_AEQUALIS_S32(fossa_scribere(fines[I], "abc", III), III);
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[ZEPHYRUM],
        (i32)FOSSA_LEGERE, CC, &reddita), I);
    CREDO_VERUM((reddita & (i32)FOSSA_LEGERE) != ZEPHYRUM);
    memset(alveus, ZEPHYRUM, magnitudo(alveus));
    CREDO_AEQUALIS_S32(fossa_legere(fines[ZEPHYRUM], alveus, VIII),
        III);
    CREDO_VERUM(memcmp(alveus, "abc", III) == ZEPHYRUM);

    CREDO_GRADUS("exhausta: iterum quieta");
    CREDO_AEQUALIS_S32(fossa_legere(fines[ZEPHYRUM], alveus, VIII), -I);
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[ZEPHYRUM],
        (i32)FOSSA_LEGERE, ZEPHYRUM, &reddita), ZEPHYRUM);

    fossa_claudere(fines[ZEPHYRUM]);
    fossa_claudere(fines[I]);
    fossa_claudere(-I);   /* negativa: nihil */
}

interior vacuum
_sectio_duae (
    CredoContextus* c)
{
            integer a[II];
            integer b[II];
    FossaExspectata f[II];

    (vacuum)c;
    CREDO_NECESSE(fossa_par_creare(a));
    CREDO_NECESSE(fossa_par_creare(b));

    CREDO_GRADUS("duae exspectatae, altera sola scripta");
    f[ZEPHYRUM].fossa    = a[ZEPHYRUM];
    f[ZEPHYRUM].petita   = (i32)FOSSA_LEGERE;
    f[ZEPHYRUM].reddita  = (i32)FOSSA_ERROR;   /* purgari debet */
    f[I].fossa           = b[ZEPHYRUM];
    f[I].petita          = (i32)FOSSA_LEGERE;
    f[I].reddita         = ZEPHYRUM;
    CREDO_AEQUALIS_S32(fossa_scribere(b[I], "x", I), I);
    CREDO_AEQUALIS_S32(fossa_exspectare(f, II, CC), I);
    CREDO_AEQUALIS_I32(f[ZEPHYRUM].reddita, ZEPHYRUM);
    CREDO_VERUM((f[I].reddita & (i32)FOSSA_LEGERE) != ZEPHYRUM);

    fossa_claudere(a[ZEPHYRUM]);
    fossa_claudere(a[I]);
    fossa_claudere(b[ZEPHYRUM]);
    fossa_claudere(b[I]);
}

interior vacuum
_sectio_mora (
    CredoContextus* c)
{
    integer fines[II];
        s64 initium;
        s64 duratio;
        i32 reddita;

    (vacuum)c;
    CREDO_GRADUS("sine fossis: mora sola dormitur (WSAPoll recusaret)");
    initium = (s64)fenestra_tempus_parietis_ms();
    CREDO_AEQUALIS_S32(fossa_exspectare(NIHIL, ZEPHYRUM, LX), ZEPHYRUM);
    duratio = (s64)fenestra_tempus_parietis_ms() - initium;
    CREDO_VERUM(duratio >= XL && duratio < M);

    CREDO_GRADUS("sine fossis, mora nulla: statim");
    CREDO_AEQUALIS_S32(fossa_exspectare(NIHIL, ZEPHYRUM, ZEPHYRUM),
        ZEPHYRUM);

    CREDO_GRADUS("fossa quieta: mora tota transit");
    CREDO_NECESSE(fossa_par_creare(fines));
    initium = (s64)fenestra_tempus_parietis_ms();
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[ZEPHYRUM],
        (i32)FOSSA_LEGERE, LX, &reddita), ZEPHYRUM);
    duratio = (s64)fenestra_tempus_parietis_ms() - initium;
    CREDO_VERUM(duratio >= XL && duratio < M);
    fossa_claudere(fines[ZEPHYRUM]);
    fossa_claudere(fines[I]);
}

interior vacuum
_sectio_clausum (
    CredoContextus* c)
{
    integer fines[II];
         i8 alveus[IV];
        i32 reddita;

    (vacuum)c;
    CREDO_NECESSE(fossa_par_creare(fines));

    CREDO_GRADUS("scriptor clausus: lector excitatur, finis legitur");
    fossa_claudere(fines[I]);
    CREDO_AEQUALIS_S32(_exspectare_unam(fines[ZEPHYRUM],
        (i32)FOSSA_LEGERE, CC, &reddita), I);
    CREDO_VERUM((reddita & (i32)(FOSSA_LEGERE | FOSSA_CLAUSUM))
        != ZEPHYRUM);
    CREDO_AEQUALIS_S32(fossa_legere(fines[ZEPHYRUM], alveus, IV),
        ZEPHYRUM);
    fossa_claudere(fines[ZEPHYRUM]);
}

interior vacuum
_sectio_limites (
    CredoContextus* c)
{
    FossaExspectata f;

    (vacuum)c;
    f.fossa    = ZEPHYRUM;
    f.petita   = (i32)FOSSA_LEGERE;
    f.reddita  = ZEPHYRUM;
    CREDO_AEQUALIS_S32(fossa_exspectare(&f,
        FOSSA_EXSPECTATAE_MAXIMAE + I, ZEPHYRUM),
        FOSSA_EXSPECTATIO_ERROR);
    CREDO_AEQUALIS_S32(fossa_exspectare(NIHIL, I, ZEPHYRUM),
        FOSSA_EXSPECTATIO_ERROR);
    CREDO_FALSUM(fossa_par_creare(NIHIL));
    CREDO_FALSUM(fossa_signum_capere(SIGNUM_PROBAE, NIHIL));
}

interior vacuum
_sectio_signum (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NECESSE(fossa_signum_capere(SIGNUM_PROBAE, _signum_numerare));

    CREDO_GRADUS("signum bis: tractator bis (CRT eum tollit)");
    CREDO_AEQUALIS_S32((s32)raise(SIGNUM_PROBAE), ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)_signa_visa, I);
    CREDO_AEQUALIS_S32((s32)raise(SIGNUM_PROBAE), ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)_signa_visa, II);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "par", _sectio_par, NIHIL, NIHIL, NIHIL, NIHIL },
    { "duae", _sectio_duae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mora", _sectio_mora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clausum", _sectio_clausum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limites", _sectio_limites, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signum", _sectio_signum, NIHIL, _signa_purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fossa", SECTIONES);
}
