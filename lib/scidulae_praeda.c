/* scidulae_praeda.c - vide scidulae_praeda.h */

#include "scidulae_praeda.h"
#include "constitutio_mores.h"
#include <stddef.h>
#include <string.h>

#define SERIES_SCIDULARUM  0x5C1D01AULL
#define TRAHIT             5.0f
#define TRAHIT_UNDIQUE     100000.0f
#define DATUR              9.0f       /* secundae post moram */

hic_manens constans ConstitutioMos MORES[] = {
    { "scidulae.hostis", CONSTITUTIO_FRACTUS,
      offsetof(ScidulaePraedaMores, hostis), "0", "1", "0.01",
      "How often an ordinary monster drops a word card; 0 is never" },
    { "scidulae.gigantis", CONSTITUTIO_FRACTUS,
      offsetof(ScidulaePraedaMores, gigantis), "0", "1", "0.05",
      "How often a boss drops a word card; 1 is always" },
    { "scidulae.mora", CONSTITUTIO_FRACTUS,
      offsetof(ScidulaePraedaMores, mora), "0.5", "20", "0.5",
      "Seconds a word card lies before it flies to you from anywhere" }
};

ScidulaePraedaMores
scidulae_praedae_mores_ordinarii (vacuum)
{
    ScidulaePraedaMores m;

    m.hostis    = 0.02f;
    m.gigantis  = 0.9f;
    m.mora      = 3.0f;
    redde m;
}

b32
scidulae_praedae_constitutio_instituere (
            Constitutio* tabula,
    ScidulaePraedaMores* mores,
       ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "scidulae", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
scidulae_praedam_incipere (
    ScidulaePraeda* s,
               i64  semen)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    praeda_incipere(&s->praeda, semen ^ SERIES_SCIDULARUM);
    sors_seminare(&s->sors, semen, SERIES_SCIDULARUM);
    s->prior = s->praeda;
}

/* sors iacitur etiam cum nihil deest: series eadem manet */
interior vacuum
_tentare (
    ScidulaePraeda* s,
               f32  pars,
               b32  licet,
               i32  desunt,
               f32  x,
               f32  y,
               f32  z)
{
    b32 cadit    = sors_f32(&s->sors) < pars;
    i32 sparsae  = praeda_numerus(&s->praeda) + (i32)s->tradendae;

    si (cadit && licet && sparsae < desunt && sparsae < PRAEDA_NUMMI)
    {
        praeda_spargere(&s->praeda, x, y, z, I);
    }
}

vacuum
scidulae_praedam_gradui (
                  ScidulaePraeda* s,
    constans ScidulaePraedaMores* mores,
                  constans Pugna* pugna,
                    constans f32* gigas,
                             b32  cadunt,
                             i32  desunt,
                             f32  dt)
{
    PraedaMores motus;
            i32 k;

    s->prior = s->praeda;
    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e = &pugna->eventus[k];

        si (e->genus == PUGNA_EVENTUS_MORITUR)
        {
            _tentare(s, mores->hostis, cadunt, desunt, e->x, e->y,
                e->z);
        }
    }
    si (gigas && !s->gigas)
    {
        _tentare(s, mores->gigantis, cadunt, desunt, gigas[ZEPHYRUM],
            gigas[I], gigas[II]);
    }
    s->gigas       = gigas != NIHIL;
    motus.pars     = 0.0f;          /* praeda ipsa nihil spargit */
    motus.minimum  = I;
    motus.maximum  = I;
    motus.trahit   = TRAHIT;
    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        PraedaNummus* n = &s->praeda.nummi[k];

        si (n->adest && n->tempus > mores->mora + DATUR)
        {
            n->adest = FALSUM;
            s->tradendae++;
        }
        alioquin si (n->adest && n->tempus > mores->mora)
        {
            motus.trahit = TRAHIT_UNDIQUE;
        }
    }
    s->tradendae += praeda_gradi(&s->praeda, &motus, pugna, dt);
}

vacuum
scidulae_praedam_colligere (
    ScidulaePraeda* s)
{
    s->tradendae += (s32)praeda_numerus(&s->praeda);
    memset(s->praeda.nummi, ZEPHYRUM, magnitudo(s->praeda.nummi));
    s->prior = s->praeda;
    s->gigas = FALSUM;
}

s32
scidulae_praedam_tradere (
    ScidulaePraeda* s)
{
    s32 numerus = s->tradendae;

    s->tradendae = ZEPHYRUM;
    redde numerus;
}
