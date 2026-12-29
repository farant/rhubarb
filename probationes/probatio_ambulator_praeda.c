/* probatio_ambulator_praeda.c - glandes ex limacibus et gigante in
 * mundo aperto */
#include "latina.h"
#include "ambulator_praeda.h"
#include "constitutio.h"
#include "credo.h"
#include <string.h>

nomen structura {
               Pugna pugna;
          PugnaTerra terra;
      AmbulatorGigas gigas;
     AmbulatorPraeda a;
AmbulatorPraedaMores mores;
} Ludus;

/* solum planum, sed ultra x = 10 aqua */
interior b32
_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    (vacuum)contextus;
    (vacuum)z;
    si (x > 10.0f)
    {
        redde FALSUM;
    }
    *y = 0.0f;
    redde VERUM;
}

interior vacuum
_incipere (
    Ludus* l,
      f32  persona_x)
{
    PugnaMores m = pugna_mores_ordinarii();

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->terra.solum = _solum;
    pugna_in_terra_incipere(&l->pugna, &m, &l->terra, I, VII);
    l->pugna.athletae[ZEPHYRUM].x = persona_x;
    ambulator_praedam_incipere(&l->a, VII);
    l->mores = ambulator_praedae_mores_ordinarii();
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ambulator_praedam_gradui(&l->a, &l->mores, &l->gigas, &l->pugna,
            PUGNA_DT);
        l->pugna.eventuum = ZEPHYRUM;
    }
}

interior vacuum
_limacem_necare (
    Ludus* l,
      f32  x)
{
    PugnaEventus* e = &l->pugna.eventus[ZEPHYRUM];

    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus           = PUGNA_EVENTUS_MORITUR;
    e->x               = x;
    l->pugna.eventuum  = I;
}

interior vacuum
_sectio_limaces (
    CredoContextus* contextus)
{
    Ludus l;
      i32 k;

    (vacuum)contextus;
    CREDO_GRADUS("numeri ex moribus, captae semel traduntur");
    _incipere(&l, 0.0f);
    l.mores.praeda.pars     = 1.0f;
    l.mores.praeda.minimum  = IV;
    l.mores.praeda.maximum  = IV;
    _limacem_necare(&l, 1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), IV);
    _gradus(&l, CXX);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), ZEPHYRUM);
    CREDO_AEQUALIS_S32(ambulator_praedam_tradere(&l.a), (s32)IV);
    CREDO_AEQUALIS_S32(ambulator_praedam_tradere(&l.a), ZEPHYRUM);

    CREDO_GRADUS("pars nulla: nihil");
    _incipere(&l, 0.0f);
    l.mores.praeda.pars = 0.0f;
    _limacem_necare(&l, 1.0f);
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), ZEPHYRUM);

    CREDO_GRADUS("ad ripam: nulla super aquam");
    _incipere(&l, -20.0f);
    l.mores.praeda.pars     = 1.0f;
    l.mores.praeda.minimum  = XX;
    l.mores.praeda.maximum  = XX;
    _limacem_necare(&l, 9.9f);
    _gradus(&l, CXX);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), XX);
    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        si (l.a.praeda.nummi[k].adest)
        {
            CREDO_VERUM(l.a.praeda.nummi[k].x <= 10.0f);
        }
    }

    CREDO_GRADUS("longe relictae pereunt");
    l.pugna.athletae[ZEPHYRUM].x = -90.0f;
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), ZEPHYRUM);
    CREDO_AEQUALIS_S32(ambulator_praedam_tradere(&l.a), ZEPHYRUM);
}

interior vacuum
_sectio_gigas (
    CredoContextus* contextus)
{
    Ludus l;

    (vacuum)contextus;
    CREDO_GRADUS("semel, plures quam limax, ante cadaver");
    _incipere(&l, 0.0f);
    l.gigas.mores.moles                       = 1.0f;
    l.pugna.creaturae[ZEPHYRUM].x             = -30.0f;
    l.pugna.creaturae[ZEPHYRUM].ante_x        = 1.0f;
    _gradus(&l, X);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), ZEPHYRUM);
    l.gigas.victus = VERUM;
    _gradus(&l, X);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda),
        (i32)l.mores.gigantis);
    CREDO_VERUM(l.mores.gigantis > l.mores.praeda.maximum);
    CREDO_VERUM(l.a.praeda.nummi[ZEPHYRUM].x > -29.0f);

    CREDO_GRADUS("alius gigas iterum spargit; purgatio tollit");
    ambulator_praedam_purgare(&l.a);
    l.gigas.victus = FALSUM;
    _gradus(&l, X);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda), ZEPHYRUM);
    l.gigas.victus = VERUM;
    _gradus(&l, I);
    CREDO_AEQUALIS_I32(praeda_numerus(&l.a.praeda),
        (i32)l.mores.gigantis);
}

interior vacuum
_sectio_mores (
    CredoContextus* contextus)
{
    AmbulatorPraedaMores  m = ambulator_praedae_mores_ordinarii();
        ConstitutioCausa  causa;
             Constitutio* t = constitutio_creare(contextus->piscina);

    CREDO_GRADUS("modulus instituitur");
    CREDO_NECESSE(t != NIHIL);
    CREDO_VERUM(ambulator_praedae_constitutio_instituere(t, &m,
        &causa));
    constitutio_destruere(t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "limaces", _sectio_limaces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gigas", _sectio_gigas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_praeda", SECTIONES);
}
