/* probatio_scidulae_praeda.c - scidulae ex hostibus: quotiens, numquam
 * plures quam desunt, numquam pereunt */
#include "latina.h"
#include "credo.h"
#include "constitutio.h"
#include "scidulae_praeda.h"
#include <string.h>

nomen structura {
                  Pugna pugna;
         ScidulaePraeda s;
    ScidulaePraedaMores mores;
} Ludus;

interior vacuum
_incipere (
    Ludus* l)
{
    PugnaMores m = pugna_mores_ordinarii();

    memset(l, ZEPHYRUM, magnitudo(*l));
    pugna_incipere(&l->pugna, &m, 16.0f, 12.0f, I, VII);
    l->pugna.eventuum = ZEPHYRUM;
    scidulae_praedam_incipere(&l->s, VII);
    l->mores = scidulae_praedae_mores_ordinarii();
}

interior vacuum
_necare (
    Ludus* l,
      f32  x,
      b32  cadunt,
      i32  desunt)
{
    PugnaEventus* e = &l->pugna.eventus[ZEPHYRUM];

    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus           = PUGNA_EVENTUS_MORITUR;
    e->x               = l->pugna.athletae[ZEPHYRUM].x + x;
    e->z               = l->pugna.athletae[ZEPHYRUM].z;
    l->pugna.eventuum  = I;
    scidulae_praedam_gradui(&l->s, &l->mores, &l->pugna, NIHIL, cadunt,
        desunt, PUGNA_DT);
    l->pugna.eventuum  = ZEPHYRUM;
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    per (; numerus > ZEPHYRUM; numerus--)
    {
        scidulae_praedam_gradui(&l->s, &l->mores, &l->pugna, NIHIL,
            VERUM, C, PUGNA_DT);
    }
}

interior vacuum
_sectio_sors (
    CredoContextus* contextus)
{
    Ludus l;
      i32 k;
      s32 captae = ZEPHYRUM;

    (vacuum)contextus;
    CREDO_GRADUS("hostis solitus raro: circa I ex L");
    _incipere(&l);
    per (k = ZEPHYRUM; k < 5000u; k++)
    {
        _necare(&l, 1.0f, VERUM, M);
        scidulae_praedam_colligere(&l.s);
        captae += scidulae_praedam_tradere(&l.s);
    }
    CREDO_VERUM(captae > 60 && captae < 140);

    CREDO_GRADUS("numquam, si pars nulla est aut ludus a latere");
    _incipere(&l);
    l.mores.hostis = 1.0f;
    _necare(&l, 1.0f, FALSUM, X);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
    l.mores.hostis = 0.0f;
    _necare(&l, 1.0f, VERUM, X);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
}

interior vacuum
_sectio_desunt (
    CredoContextus* contextus)
{
    Ludus l;
      i32 k;

    (vacuum)contextus;
    CREDO_GRADUS("numquam plures quam desunt, captis inclusis");
    _incipere(&l);
    l.mores.hostis = 1.0f;
    per (k = ZEPHYRUM; k < X; k++)
    {
        _necare(&l, 1.0f, VERUM, III);
    }
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), III);
    _gradus(&l, CCC);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
    _necare(&l, 1.0f, VERUM, III);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
    CREDO_AEQUALIS_S32(scidulae_praedam_tradere(&l.s), III);
    CREDO_AEQUALIS_S32(scidulae_praedam_tradere(&l.s), ZEPHYRUM);
}

interior vacuum
_sectio_gigas (
    CredoContextus* contextus)
{
    Ludus l;
      f32 locus[III];
      i32 k;

    (vacuum)contextus;
    CREDO_GRADUS("gigas semel, quamdiu victus iacet; deinde alius");
    _incipere(&l);
    memset(locus, ZEPHYRUM, magnitudo(locus));
    l.mores.gigantis = 1.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        scidulae_praedam_gradui(&l.s, &l.mores, &l.pugna, locus, VERUM,
            X, 0.0f);
    }
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), I);
    scidulae_praedam_gradui(&l.s, &l.mores, &l.pugna, NIHIL, VERUM, X,
        0.0f);
    scidulae_praedam_gradui(&l.s, &l.mores, &l.pugna, locus, VERUM, X,
        0.0f);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), II);
}

interior vacuum
_sectio_non_perit (
    CredoContextus* contextus)
{
    Ludus l;

    (vacuum)contextus;
    CREDO_GRADUS("longe relicta tamen venit");
    _incipere(&l);
    l.mores.hostis = 1.0f;
    _necare(&l, 500.0f, VERUM, X);
    _gradus(&l, LX);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), I);
    _gradus(&l, XIII * LX);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
    CREDO_AEQUALIS_S32(scidulae_praedam_tradere(&l.s), I);

    CREDO_GRADUS("locus mutatur: volans data est");
    _necare(&l, 20.0f, VERUM, X);
    scidulae_praedam_colligere(&l.s);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.s.praeda), ZEPHYRUM);
    CREDO_AEQUALIS_S32(scidulae_praedam_tradere(&l.s), I);
}

interior vacuum
_sectio_mores (
    CredoContextus* contextus)
{
    ScidulaePraedaMores  m = scidulae_praedae_mores_ordinarii();
       ConstitutioCausa  causa;
            Constitutio* t = constitutio_creare(contextus->piscina);

    CREDO_GRADUS("modulus instituitur");
    CREDO_NECESSE(t != NIHIL);
    CREDO_VERUM(scidulae_praedae_constitutio_instituere(t, &m, &causa));
    constitutio_destruere(t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sors", _sectio_sors, NIHIL, NIHIL, NIHIL, NIHIL },
    { "desunt", _sectio_desunt, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gigas", _sectio_gigas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "non perit", _sectio_non_perit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scidulae_praeda", SECTIONES);
}
