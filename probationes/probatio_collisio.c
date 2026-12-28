/* probatio_collisio.c - capsa mobilis inter capsas (collisio.h)
 *
 * Sectio 'fortuita' eventus confert cum exemplari tardo et simplici:
 * corpus gradibus minimis procedit et ante primam intersectionem
 * sistit. */

#include "latina.h"
#include "collisio.h"
#include "sors.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define CAPSAE      24u
#define CURSUS      4000u
#define PARTES      2048u

interior CollisioCorpus
_corpus (
    f32 x,
    f32 pes,
    f32 z)
{
    CollisioCorpus c;

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.minimum[COLLISIO_X] = x - 0.5f;
    c.minimum[COLLISIO_Y] = pes;
    c.minimum[COLLISIO_Z] = z - 0.5f;
    c.mensura[COLLISIO_X] = 1.0f;
    c.mensura[COLLISIO_Y] = 2.0f;
    c.mensura[COLLISIO_Z] = 1.0f;
    redde c;
}

interior CollisioEffectus
_move (
            CollisioCorpus* corpus,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       f32  x,
                       f32  y,
                       f32  z,
                       b32  transit)
{
    CollisioEffectus e;
                 f32 motus[COLLISIO_AXES];

    motus[COLLISIO_X] = x;
    motus[COLLISIO_Y] = y;
    motus[COLLISIO_Z] = z;
    collisio_movere(corpus, capsae, numerus, motus, transit, &e);
    redde e;
}

interior i32
_fer (
     CollisioCapsa* capsae,
               i32  numerus,
               i32  index,
               f32  x,
               f32  y,
    CollisioCorpus* corpus)
{
    f32 motus[COLLISIO_AXES];

    motus[COLLISIO_X] = x;
    motus[COLLISIO_Y] = y;
    motus[COLLISIO_Z] = 0.0f;
    redde collisio_capsam_movere(capsae, numerus, index, motus, corpus,
        I);
}

interior vacuum
_sectio_solida (
    CredoContextus* c)
{
       CollisioCapsa capsae[III];
      CollisioCorpus corpus;
    CollisioEffectus e;

    (vacuum)c;
    /* solum (summum 0), tabulatum superius (4 .. 5), paries tenuis */
    capsae[ZEPHYRUM]  = collisio_capsa(X, COLLISIO_SOLIDA, 0.0f, -0.5f,
        0.0f, 40.0f, 1.0f, 4.0f);
    capsae[I]         = collisio_capsa(XI, COLLISIO_SOLIDA, 0.0f, 4.5f,
        0.0f, 4.0f, 1.0f, 4.0f);
    capsae[II]        = collisio_capsa(XII, COLLISIO_SOLIDA, 10.0f,
        5.0f, 0.0f, 0.01f, 10.0f, 4.0f);

    CREDO_GRADUS("cadit et in solo exacte sistit");
    corpus  = _corpus(0.0f, 1.0f, 0.0f);
    e       = _move(&corpus, capsae, III, 0.0f, -3.0f, 0.0f, FALSUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_Y] == 0.0f);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_Y], ZEPHYRUM);
    CREDO_VERUM(e.motus[COLLISIO_Y] == -1.0f);
    CREDO_AEQUALIS_I32(collisio_solum(&corpus, capsae, III), ZEPHYRUM);

    CREDO_GRADUS("in solo stans libere ambulat");
    e = _move(&corpus, capsae, III, 0.25f, -0.1f, 0.0f, FALSUM);
    CREDO_VERUM(e.motus[COLLISIO_X] == 0.25f);
    CREDO_AEQUALIS_I32(e.ante[COLLISIO_X], COLLISIO_NULLA);

    CREDO_GRADUS("tectum sistit salientem");
    e = _move(&corpus, capsae, III, 0.0f, 9.0f, 0.0f, FALSUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_Y] == 2.0f);
    CREDO_AEQUALIS_I32(e.ante[COLLISIO_Y], I);

    CREDO_GRADUS("tabulata duo: in superiore stat");
    corpus  = _corpus(0.0f, 7.0f, 0.0f);
    e       = _move(&corpus, capsae, III, 0.0f, -50.0f, 0.0f, FALSUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_Y] == 5.0f);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_Y], I);

    CREDO_GRADUS("celerrimus parietem tenuem non transit");
    corpus  = _corpus(5.0f, 0.0f, 0.0f);
    e       = _move(&corpus, capsae, III, 9000.0f, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.ante[COLLISIO_X], II);
    CREDO_VERUM(corpus.minimum[COLLISIO_X] < 9.0f);
    corpus  = _corpus(15.0f, 0.0f, 0.0f);
    e       = _move(&corpus, capsae, III, -9000.0f, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_X], II);
    CREDO_VERUM(corpus.minimum[COLLISIO_X] > 10.0f);

    CREDO_GRADUS("extra profunditatem parietis: nihil sistit");
    corpus  = _corpus(5.0f, 0.0f, 3.0f);
    e       = _move(&corpus, capsae, III, 20.0f, 0.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.ante[COLLISIO_X], COLLISIO_NULLA);

    CREDO_GRADUS("iam in capsa: exire potest");
    corpus = _corpus(0.0f, 4.2f, 0.0f);
    CREDO_VERUM(collisio_intersecat(&corpus, &capsae[I]));
    (vacuum)_move(&corpus, capsae, III, 3.0f, 0.0f, 0.0f, FALSUM);
    CREDO_FALSUM(collisio_intersecat(&corpus, &capsae[I]));
}

interior vacuum
_sectio_pervia (
    CredoContextus* c)
{
       CollisioCapsa capsae[III];
      CollisioCorpus corpus = _corpus(0.0f, 0.0f, 0.0f);
    CollisioEffectus e;

    (vacuum)c;
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_SOLIDA, 0.0f, -0.5f,
        0.0f, 40.0f, 1.0f, 4.0f);
    capsae[I]         = collisio_capsa(II, COLLISIO_PERVIA, 0.0f, 2.9f,
        0.0f, 4.0f, 0.2f, 4.0f);
    capsae[II]        = collisio_capsa(III, COLLISIO_TACTUS, 5.0f, 1.0f,
        0.0f, 1.0f, 1.0f, 1.0f);

    CREDO_GRADUS("ab infra transit");
    e = _move(&corpus, capsae, III, 0.0f, 4.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.ante[COLLISIO_Y], COLLISIO_NULLA);

    CREDO_GRADUS("desuper sistit");
    e = _move(&corpus, capsae, III, 0.0f, -4.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_Y], I);
    CREDO_AEQUALIS_I32(collisio_solum(&corpus, capsae, III), I);

    CREDO_GRADUS("transitus petitus: descendit");
    e = _move(&corpus, capsae, III, 0.0f, -0.5f, 0.0f, VERUM);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_Y], COLLISIO_NULLA);
    e = _move(&corpus, capsae, III, 0.0f, -9.0f, 0.0f, FALSUM);
    CREDO_AEQUALIS_I32(e.retro[COLLISIO_Y], ZEPHYRUM);

    CREDO_GRADUS("tactus non sistit sed invenitur");
    CREDO_AEQUALIS_I32(collisio_tactum_quaerere(&corpus, capsae, III,
        COLLISIO_TACTUS, ZEPHYRUM), COLLISIO_NULLA);
    e = _move(&corpus, capsae, III, 5.0f, 0.0f, 0.0f, FALSUM);
    CREDO_VERUM(e.motus[COLLISIO_X] == 5.0f);
    CREDO_AEQUALIS_I32(collisio_tactum_quaerere(&corpus, capsae, III,
        COLLISIO_TACTUS, ZEPHYRUM), II);
    CREDO_AEQUALIS_I32(collisio_tactum_quaerere(&corpus, capsae, III,
        COLLISIO_TACTUS, III), COLLISIO_NULLA);
}

interior vacuum
_sectio_mobilis (
    CredoContextus* c)
{
     CollisioCapsa capsae[III];
    CollisioCorpus corpus;
               i32 k;

    (vacuum)c;
    /* vector (summum 1), paries dextra, tectum */
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_SOLIDA, 0.0f, 0.5f,
        0.0f, 4.0f, 1.0f, 4.0f);
    capsae[I]         = collisio_capsa(II, COLLISIO_SOLIDA, 8.0f, 5.0f,
        0.0f, 2.0f, 6.0f, 4.0f);
    capsae[II]        = collisio_capsa(III, COLLISIO_SOLIDA, 0.0f, 9.0f,
        0.0f, 4.0f, 1.0f, 4.0f);
    corpus = _corpus(0.0f, 1.0f, 0.0f);

    CREDO_GRADUS("vector stantem fert, sine errore accumulato");
    per (k = ZEPHYRUM; k < M; k++)
    {
        f32 signum = (k / C) % II == ZEPHYRUM ? 0.017f : -0.017f;

        CREDO_VERUM(_fer(capsae, III, ZEPHYRUM, signum, signum,
            &corpus) == ZEPHYRUM);
        CREDO_VERUM(collisio_solum(&corpus, capsae, III)
            == ZEPHYRUM);
    }
    CREDO_VERUM(corpus.minimum[COLLISIO_X] > -0.51f
        && corpus.minimum[COLLISIO_X] < -0.49f);

    CREDO_GRADUS("vectus parietem tangit: labitur, non comprimitur");
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 7.5f, 1.5f, &corpus),
        ZEPHYRUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_X] < 6.1f);

    CREDO_GRADUS("vector celer coram stantem propellit");
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_SOLIDA, -9.0f, 1.0f,
        0.0f, 1.0f, 2.0f, 4.0f);
    corpus = _corpus(0.0f, 0.0f, 0.0f);
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 12.0f, 0.0f,
        &corpus), ZEPHYRUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_X] > 3.49f
        && corpus.minimum[COLLISIO_X] < 3.51f);
    CREDO_FALSUM(collisio_intersecat(&corpus, &capsae[ZEPHYRUM]));

    CREDO_GRADUS("inter vectorem et tectum: compressum");
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_SOLIDA, 0.0f, 0.5f,
        0.0f, 4.0f, 1.0f, 4.0f);
    corpus = _corpus(0.0f, 1.0f, 0.0f);
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 0.0f, 5.0f, &corpus),
        ZEPHYRUM);
    CREDO_FALSUM(corpus.compressum);
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 0.0f, 2.0f, &corpus),
        I);
    CREDO_VERUM(corpus.compressum);

    CREDO_GRADUS("pervia surgens tollit, numquam comprimit");
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_PERVIA, 0.0f, 0.5f,
        0.0f, 4.0f, 1.0f, 4.0f);
    corpus = _corpus(0.0f, 1.5f, 0.0f);
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 0.0f, 1.0f, &corpus),
        ZEPHYRUM);
    CREDO_VERUM(corpus.minimum[COLLISIO_Y] == 2.0f);
    CREDO_AEQUALIS_I32(_fer(capsae, III, ZEPHYRUM, 0.0f, 9.0f, &corpus),
        ZEPHYRUM);
    CREDO_FALSUM(corpus.compressum);
}

interior b32
_libera (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsae)
{
    redde collisio_tactum_quaerere(corpus, capsae, CAPSAE,
        COLLISIO_SOLIDA, ZEPHYRUM) == COLLISIO_NULLA;
}

/* exemplar tardum: axes eodem ordine, PARTES gradus in quoque */
interior vacuum
_tarde_movere (
            CollisioCorpus* corpus,
    constans CollisioCapsa* capsae,
              constans f32* motus)
{
    hic_manens constans i32 ordo[COLLISIO_AXES] = {
        COLLISIO_X, COLLISIO_Z, COLLISIO_Y
    };
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
    {
        f32 initium = corpus->minimum[ordo[k]];

        per (j = I; j <= PARTES; j++)
        {
            f32 prius = corpus->minimum[ordo[k]];

            corpus->minimum[ordo[k]] = initium
                + motus[ordo[k]] * (f32)j / (f32)PARTES;
            si (!_libera(corpus, capsae))
            {
                corpus->minimum[ordo[k]] = prius;
                frange;
            }
        }
    }
}

interior f32
_fortuitus (
    Sors* s,
     f32  minimum,
     f32  maximum)
{
    redde minimum + sors_f32(s) * (maximum - minimum);
}

interior vacuum
_sectio_fortuita (
    CredoContextus* c)
{
     CollisioCapsa capsae[CAPSAE];
    CollisioCorpus corpus;
    CollisioCorpus tardus;
    CollisioCorpus iterum;
              Sors s;
               f32 motus[COLLISIO_AXES];
               i32 collati    = ZEPHYRUM;
               i32 discordes  = ZEPHYRUM;
               i32 intus      = ZEPHYRUM;
               i32 dispares   = ZEPHYRUM;
               i32 r;
               i32 k;

    (vacuum)c;
    sors_seminare(&s, 20261227u, ZEPHYRUM);
    per (r = ZEPHYRUM; r < CURSUS; r++)
    {
        per (k = ZEPHYRUM; k < CAPSAE; k++)
        {
            capsae[k] = collisio_capsa(k + I, COLLISIO_SOLIDA,
                _fortuitus(&s, -10.0f, 10.0f),
                _fortuitus(&s, -10.0f, 10.0f),
                _fortuitus(&s, -3.0f, 3.0f),
                _fortuitus(&s, 0.2f, 6.0f), _fortuitus(&s, 0.2f, 3.0f),
                _fortuitus(&s, 0.5f, 6.0f));
        }
        corpus = _corpus(_fortuitus(&s, -9.0f, 9.0f),
            _fortuitus(&s, -9.0f, 9.0f), _fortuitus(&s, -2.0f, 2.0f));
        si (!_libera(&corpus, capsae))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
        {
            motus[k] = _fortuitus(&s, -8.0f, 8.0f);
        }
        tardus = corpus;
        iterum = corpus;
        collisio_movere(&corpus, capsae, CAPSAE, motus, FALSUM, NIHIL);
        collisio_movere(&iterum, capsae, CAPSAE, motus, FALSUM, NIHIL);
        _tarde_movere(&tardus, capsae, motus);
        collati++;
        intus     += _libera(&corpus, capsae) ? ZEPHYRUM : I;
        dispares  += memcmp(&corpus, &iterum, magnitudo(corpus))
            ? I : ZEPHYRUM;
        per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
        {
            f32 d = corpus.minimum[k] - tardus.minimum[k];

            si (d > 0.01f || d < -0.01f)
            {
                discordes++;
                frange;
            }
        }
    }
    CREDO_GRADUS("satis multi cursus collati");
    CREDO_VERUM(collati > M);
    CREDO_GRADUS("numquam in capsa finit");
    CREDO_AEQUALIS_I32(intus, ZEPHYRUM);
    CREDO_GRADUS("cursus iteratus idem ad bitum");
    CREDO_AEQUALIS_I32(dispares, ZEPHYRUM);
    /* exemplar tardum margines intra gradum suum aliter iudicare
     * potest: rarissime, non saepe */
    CREDO_GRADUS("exemplari tardo respondet");
    imprimere("collati %u, discordes %u\n", collati, discordes);
    CREDO_VERUM(discordes * CC <= collati);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "solida", _sectio_solida, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pervia", _sectio_pervia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mobilis", _sectio_mobilis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuita", _sectio_fortuita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("collisio", SECTIONES);
}
