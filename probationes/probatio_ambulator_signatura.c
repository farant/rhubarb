/* probatio_ambulator_signatura.c - quid ambulatoris signaturam mutet,
 * et in qua parte */
#include "latina.h"
#include "ambulator_signatura.h"
#include "credo.h"
#include <string.h>

#define LUSOR         ZEPHYRUM
#define HORA          I
#define CREATURAE     II
#define POSSESSIONES  III

/* magnae: non in acervo */
hic_manens MundusLusor     PERSONA;
hic_manens Pugna           CERTAMEN;
hic_manens Aves            ALITES;
hic_manens AmbulatorCorvi  GREGES;
hic_manens Possessiones    RES;

interior vacuum
_fontes (
    AmbulatorSignaturaeFontes* f)
{
    memset(&PERSONA, ZEPHYRUM, magnitudo(PERSONA));
    memset(&CERTAMEN, ZEPHYRUM, magnitudo(CERTAMEN));
    memset(&ALITES, ZEPHYRUM, magnitudo(ALITES));
    memset(&GREGES, ZEPHYRUM, magnitudo(GREGES));
    possessiones_incipere(&RES);
    CERTAMEN.athletarum     = I;
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->lusor         = &PERSONA;
    f->hora          = 12.0f;
    f->pugna         = &CERTAMEN;
    f->aves          = &ALITES;
    f->corvi         = &GREGES;
    f->possessiones  = &RES;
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
                    Signatura prior;

    (vacuum)c;
    _fontes(&f);
    ambulator_signaturam_incipere(&prior);
    ambulator_signaturam_addere(&prior, &f);
    CREDO_AEQUALIS_I32(prior.quadra, I);
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);

    CREDO_GRADUS("lusor");
    PERSONA.corpus.x = 0.001f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    PERSONA.corpus.x     = 0.0f;
    PERSONA.oculi_gyrus  = 1.0f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    PERSONA.oculi_gyrus               = 0.0f;
    CERTAMEN.athletae[ZEPHYRUM].vita  = III;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << LUSOR);
    CERTAMEN.athletae[ZEPHYRUM].vita = ZEPHYRUM;

    CREDO_GRADUS("hora");
    f.dies = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << HORA);
    f.dies = ZEPHYRUM;

    CREDO_GRADUS("creaturae: quae non adsunt tacent");
    CERTAMEN.creaturae[V].x = 1.0f;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);
    CERTAMEN.creaturae[V].adest = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    CERTAMEN.creaturae[V].adest  = FALSUM;
    ALITES.aves[II].vivit        = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    ALITES.aves[II].vivit           = FALSUM;
    GREGES.greges[I].corvi.numerus  = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), ZEPHYRUM);
    GREGES.greges[I].vivit = VERUM;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << CREATURAE);
    GREGES.greges[I].vivit = FALSUM;

    CREDO_GRADUS("possessiones");
    RES.peculium.nummi = I;
    CREDO_AEQUALIS_I32(_mutatae(&prior, &f), I << POSSESSIONES);
}

interior vacuum
_sectio_vacui (
    CredoContextus* c)
{
    AmbulatorSignaturaeFontes f;
                    Signatura s;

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
