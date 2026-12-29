/* probatio_asseclae_effectus.c - quisque eventus dum recens est
 * pingitur, postea nihil */

#include "latina.h"
#include "credo.h"
#include "asseclae_effectus.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define CAPACITAS  CCLVI

interior i32
_locata (
    constans AsseclaeEffectus* effectus,
                StatuaLocatae* index,
                     Asseclae* a,
         AsseclaeEventusGenus  genus,
                 AsseclaForma  forma,
                          f32  aetas)
{
    AsseclaeEventus* e = &a->eventus[ZEPHYRUM];

    memset(a, ZEPHYRUM, magnitudo(*a));
    e->adest   = VERUM;
    e->genus   = genus;
    e->forma   = forma;
    e->aetas   = aetas;
    e->x       = 3.0f;
    e->ante_x  = 1.0f;
    e->radius  = 2.2f;
    statua_locatae_vacare(index);
    redde asseclae_effectus_locare(effectus, index, a, NIHIL, 1.0f,
        0.0f);
}

/* extremum locatarum a (3, 0) in plano */
interior f32
_latissime (
    constans StatuaLocatae* index)
{
                   i32  numerus;
    constans StatuaLocata* s = statua_locatae_omnes(index, &numerus);
                   f32  summum = 0.0f;
                   i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x = s[k].locatio.e[XII] - 3.0f;
        f32 z = s[k].locatio.e[XIV];
        f32 q = x * x + z * z;

        summum = q > summum ? q : summum;
    }
    redde summum;
}

interior vacuum
_sectio_effectus (
    CredoContextus* c)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "effectus", M * M);
       StatuaLocatae* index   = statua_locatae_creare(piscina, CAPACITAS);
    AsseclaeEffectus  e;
            Asseclae  a;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE(index != NIHIL);
    CREDO_NECESSE(asseclae_effectus_struere(&e, piscina));

    CREDO_GRADUS("ictus cuiusque formae statim apparet et cito perit");
    per (k = ZEPHYRUM; k < (i32)ASSECLAE_FORMAE; k++)
    {
        CREDO_VERUM(_locata(&e, index, &a, ASSECLAE_ICTUS,
            (AsseclaForma)k, 0.05f) >= VIII);
        CREDO_AEQUALIS_I32(_locata(&e, index, &a, ASSECLAE_ICTUS,
            (AsseclaForma)k, 0.5f), ZEPHYRUM);
    }

    CREDO_GRADUS("nubes ad radium suum pervenit nec ultra");
    CREDO_VERUM(_locata(&e, index, &a, ASSECLAE_NUBES, ASSECLA_BOLETUS,
        0.3f) > XX);
    CREDO_VERUM(_latissime(index) > 2.1f * 2.1f);
    CREDO_VERUM(_latissime(index) < 2.35f * 2.35f);
    CREDO_AEQUALIS_I32(_locata(&e, index, &a, ASSECLAE_NUBES,
        ASSECLA_BOLETUS, 1.3f), ZEPHYRUM);

    CREDO_GRADUS("sanatio volat, deinde circa ducem lucet, tum finitur");
    CREDO_VERUM(_locata(&e, index, &a, ASSECLAE_SANATIO, ASSECLA_FLOS,
        0.25f) > IV);
    CREDO_VERUM(_locata(&e, index, &a, ASSECLAE_SANATIO, ASSECLA_FLOS,
        0.8f) > XX);
    CREDO_VERUM(_latissime(index) < 1.5f * 1.5f);
    CREDO_AEQUALIS_I32(_locata(&e, index, &a, ASSECLAE_SANATIO,
        ASSECLA_FLOS, 1.95f), ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "effectus", _sectio_effectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("asseclae_effectus", SECTIONES);
}
