/* probatio_orbis_terrenum.c - mundus latus terram regit */

#include "latina.h"
#include "credo.h"
#include "orbis_terrenum.h"

#define LATUS_INSULAE  64

interior vacuum
_sectio_iunctura (
    CredoContextus* c)
{
           OrbisMundus mundus    = orbis_mundus(VII);
         TerrenumRegio regio     = terrenum_regio(VII,
             TERRENUM_PLAGA_PINETUM);
         TerrenumRegio  sola    = regio;
    constans character* vitium  = "nondum";
                   s32  mali    = ZEPHYRUM;
                   s32  lacus   = ZEPHYRUM;
                   s32  terra   = ZEPHYRUM;
                   s32  mare    = ZEPHYRUM;
                   s32  mutata  = ZEPHYRUM;
         OrbisTerrenum* o;
                   s32  j;
                   s32  k;

    mundus.formula.insulae_latus  = LATUS_INSULAE;
    regio.aqua                    = 1.5f;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, &vitium);
    CREDO_NECESSE (o != NIHIL);
    CREDO_NIHIL (vitium);
    CREDO_NECESSE (o->solum != NIHIL);

    CREDO_GRADUS ("regio fundamentum, aquam, loca ex orbe habet");
    CREDO_AEQUALIS_PTR (regio.fundamentum.datum, o);
    CREDO_AEQUALIS_PTR (regio.loca.datum, o->solum);
    CREDO_VERUM (regio.fundamentum.libra == 1.5f);
    CREDO_VERUM (regio.aqua == 0.0f);
    CREDO_AEQUALIS_I32 (regio.minorum_numerus,
        sola.minorum_numerus + VII);

    CREDO_GRADUS ("puncta: eadem quae orbis ipse dicit");
    per (j = -XV; j <= XV; j++)
    {
        per (k = -XV; k <= XV; k++)
        {
            f32 x      = (f32)k * 31.0f;
            f32 z      = (f32)j * 31.0f;
            f32 plana  = orbis_aquae_planae_in(o->libra, x, z);
            f32 w[ORBIS_PLAGAE_NUMERUS];
            f32 v[ORBIS_PLAGAE_NUMERUS];
            s32 p;

            si (   regio.fundamentum.altitudo(regio.fundamentum.datum,
                       x, z) != orbis_aquae_solum_in(o->aqua, x, z)
                || regio.fundamentum.libra_lenis(
                       regio.fundamentum.datum, x, z)
                    != orbis_librae_in(o->libra, x, z)
                || terrenum_aqua_loci(&regio, x, z) != plana)
            {
                mali++;
            }
            regio.loca.pondera(regio.loca.datum, x, z, w);
            orbis_soli_pondera_in(o->solum, x, z, v);
            per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
            {
                mali += w[p] != v[p] ? I : ZEPHYRUM;
            }
            mutata += terrenum_altitudo(&regio, x, z)
                != terrenum_altitudo(&sola, x, z) ? I : ZEPHYRUM;
            lacus  += plana > 0.5f ? I : ZEPHYRUM;
            mare   += plana == 0.0f ? I : ZEPHYRUM;
            terra  += plana < -100.0f ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_MAIOR_S32 (mutata, D);
    CREDO_MAIOR_S32 (mare, ZEPHYRUM);
    CREDO_MAIOR_S32 (terra, ZEPHYRUM);
    CREDO_MAIOR_AUT_AEQUALIS_S32 (lacus, ZEPHYRUM);
}

interior vacuum
_sectio_plagae (
    CredoContextus* c)
{
      OrbisMundus mundus     = orbis_mundus(VII);
    TerrenumRegio regio      = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
              s32  inventae   = ZEPHYRUM;
    OrbisTerrenum* o;
              s32  p;

    mundus.formula.insulae_latus = LATUS_INSULAE;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, NIHIL);
    CREDO_NECESSE (o != NIHIL && o->solum != NIHIL);

    CREDO_GRADUS ("plaga latissima: medium cellae eiusdem plagae");
    per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
    {
        f32 x        = -1.0f;
        f32 z        = -1.0f;
        s32 numerus  = orbis_terrenum_plagam_quaerere(o, p, &x, &z);
        s32 c_x;
        s32 c_z;

        CREDO_MINOR_S32 (numerus, 50);
        si (numerus == ZEPHYRUM)
        {
            CREDO_VERUM (x == -1.0f && z == -1.0f);
            perge;
        }
        inventae++;
        c_x = (s32)((x - 0.5f * (f32)ORBIS_CELLA) / (f32)ORBIS_CELLA)
            - o->solum->x0;
        c_z = (s32)((z - 0.5f * (f32)ORBIS_CELLA) / (f32)ORBIS_CELLA)
            - o->solum->z0;
        CREDO_AEQUALIS_S32 ((s32)o->solum->plaga[c_z
            * o->solum->latus + c_x], p);
    }
    CREDO_MAIOR_S32 (inventae, II);

    CREDO_GRADUS ("argumenta prava: nihil");
    {
        f32 x = 0.0f;

        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(NIHIL,
            ORBIS_PLAGA_SILVA, &x, &x), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(o,
            ORBIS_PLAGA_SILVA, NIHIL, &x), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(o,
            ORBIS_PLAGAE_NUMERUS, &x, &x), ZEPHYRUM);
    }
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
           OrbisMundus mundus = orbis_mundus(VII);
         TerrenumRegio regio  = terrenum_regio(VII,
             TERRENUM_PLAGA_PINETUM);
    constans character* vitium = NIHIL;

    CREDO_GRADUS ("vitium: causa dicitur, regio intacta manet");
    /* fenestra nimis parva: aqua computari non potest */
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, &mundus, II, &regio,
        &vitium));
    CREDO_NON_NIHIL (vitium);
    CREDO_VERUM (regio.fundamentum.altitudo == NIHIL);
    CREDO_VERUM (regio.loca.pondera == NIHIL);
    vitium = NIHIL;
    CREDO_NIHIL (orbis_terrenum_parare(NIHIL, &mundus, LATUS_INSULAE,
        &regio,
        &vitium));
    CREDO_NON_NIHIL (vitium);
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, NIHIL, LXIV,
        &regio, NIHIL));
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, &mundus,
        LATUS_INSULAE,
        NIHIL, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iuncturam", _sectio_iunctura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagas", _sectio_plagae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_terrenum", SECTIONES);
}
