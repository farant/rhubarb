/* probatio_ambulator_signatura.c - quid ambulatoris signaturam mutet, et
 * in qua parte */
#include "latina.h"
#include "ambulator_signatura.h"
#include "credo.h"
#include <string.h>

#define LUSOR         ZEPHYRUM
#define HORA          I
#define CREATURAE     II
#define POSSESSIONES  III

/* magnae: non in acervo */
hic_manens MundusLusor     L;
hic_manens Pugna           P;
hic_manens Aves            A;
hic_manens AmbulatorCorvi  G;
hic_manens Possessiones    S;

interior vacuum
_fontes (
    AmbulatorSignaturaeFontes* f)
{
    memset(&L, ZEPHYRUM, magnitudo(L));
    memset(&P, ZEPHYRUM, magnitudo(P));
    memset(&A, ZEPHYRUM, magnitudo(A));
    memset(&G, ZEPHYRUM, magnitudo(G));
    possessiones_incipere(&S);
    P.athletarum     = I;
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->lusor         = &L;
    f->hora          = 12.0f;
    f->pugna         = &P;
    f->aves          = &A;
    f->corvi         = &G;
    f->possessiones  = &S;
}

/* bita: quae partes ab @prior differant */
interior i32
_mutatae (
                  constans Signatura* prior,
     constans AmbulatorSignaturaeFontes* f)
{
    Signatura s;
          i32 bita = ZEPHYRUM;
          i32 k;

    ambulator_signaturam_incipere(&s);
    ambulator_signaturam_addere(&s, f);
    per (k = ZEPHYRUM; k < s.partium; k++)
    {
        bita |= (i32)(s.friationes[k] != prior->friationes[k]) << k;
    }
    CREDO_AEQUALIS_I32((i32)(s.summa != prior->summa),
        (i32)(bita != ZEPHYRUM));
    redde bita;
}

interior vacuum
_sectio_partes (
    CredoContextus* c)
{
    AmbulatorSignaturaeFontes f;
    Signatura                 prior;

    (vacuum)c;
    _fontes(&f);
    ambulator_signaturam_incipere(&prior);
    ambulator_signaturam_addere(&prior, &f);
    CREDO_AEQUALIS_I32(prior.quadra, I);
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);

    CREDO_GRADUS("lusor");
    L.corpus.x = 0.001f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    L.corpus.x      = 0.0f;
    L.oculi_gyrus   = 1.0f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    L.oculi_gyrus   = 0.0f;
    P.athletae[ZEPHYRUM].vita = III;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    P.athletae[ZEPHYRUM].vita = ZEPHYRUM;

    CREDO_GRADUS("hora");
    f.dies = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << HORA);
    f.dies = ZEPHYRUM;

    CREDO_GRADUS("creaturae: quae non adsunt tacent");
    P.creaturae[V].x = 1.0f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);
    P.creaturae[V].adest = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    P.creaturae[V].adest = FALSUM;
    A.aves[II].vivit = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    A.aves[II].vivit = FALSUM;
    G.greges[I].corvi.numerus = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);
    G.greges[I].vivit = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    G.greges[I].vivit = FALSUM;

    CREDO_GRADUS("possessiones");
    S.peculium.nummi = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << POSSESSIONES);
}

interior vacuum
_sectio_vacui (
    CredoContextus* c)
{
    AmbulatorSignaturaeFontes f;
    Signatura                 s;

    (vacuum)c;
    memset(&f, ZEPHYRUM, magnitudo(f));
    ambulator_signaturam_incipere(&s);
    ambulator_signaturam_addere(&s, &f);
    CREDO_AEQUALIS_I32(s.quadra, I);
    CREDO_AEQUALIS_I32(s.friationes[LUSOR], s.friationes[CREATURAE]);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacui", _sectio_vacui, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_signatura", SECTIONES);
}
