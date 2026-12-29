/* saltator_lusor.c - vide saltator_lusor.h */

#include "saltator_lusor.h"
#include <string.h>

/* per tabulatum pervium descendentis celeritas prima: gradu uno
 * tolerantiam collisionis superat */
#define DESCENSUS_INITIALIS  2.0f

interior f32
_versus (
    f32 valor,
    f32 meta,
    f32 gradus)
{
    si (valor < meta)
    {
        redde valor + gradus < meta ? valor + gradus : meta;
    }
    redde valor - gradus > meta ? valor - gradus : meta;
}

vacuum
saltator_lusor_ponere (
    SaltatorLusor* lusor,
              f32  x,
              f32  pes)
{
    memset(lusor, ZEPHYRUM, magnitudo(*lusor));
    lusor->corpus.mensura[COLLISIO_X] = SALTATOR_LUSORIS_LATITUDO;
    lusor->corpus.mensura[COLLISIO_Y] = SALTATOR_LUSORIS_ALTITUDO;
    lusor->corpus.mensura[COLLISIO_Z] = SALTATOR_LUSORIS_LATITUDO;
    lusor->corpus.minimum[COLLISIO_X]  = x
        - SALTATOR_LUSORIS_LATITUDO * 0.5f;
    lusor->corpus.minimum[COLLISIO_Y]  = pes;
    lusor->corpus.minimum[COLLISIO_Z]  = SALTATOR_LUSORIS_LATITUDO
        * -0.5f;
    lusor->facies        = 1.0f;
    lusor->saltus_prior  = VERUM;
}

interior vacuum
_currere (
                SaltatorLusor* lusor,
       constans SaltatorMores* mores,
    constans SaltatorVoluntas* voluntas,
                          f32  dt)
{
    f32 meta    = voluntas->x * mores->celeritas;
    /* contra motum: frictio adiuvat, ne conversio labi videatur */
    b32 retinet = voluntas->x == 0.0f || meta * lusor->vx < 0.0f;
    f32 gradus  = lusor->in_solo
        ? (retinet ? mores->frictio : mores->acceleratio)
        : (retinet && voluntas->x == 0.0f ? mores->frictio_aeris
            : mores->acceleratio_aeris);

    lusor->vx = _versus(lusor->vx, meta, gradus * dt);
    si (voluntas->x != 0.0f)
    {
        lusor->facies = voluntas->x > 0.0f ? 1.0f : -1.0f;
    }
}

b32
saltator_lusor_gradi (
                SaltatorLusor* lusor,
       constans SaltatorMores* mores,
    constans SaltatorVoluntas* voluntas,
       constans CollisioCapsa* capsae,
                          i32  numerus,
                          f32  dt)
{
    CollisioEffectus effectus;
                 f32 motus[COLLISIO_AXES];
                 f32 tempus   = mores->saltus_tempus > 0.05f
                     ? mores->saltus_tempus : 0.05f;
                 f32 gravitas = 2.0f * mores->saltus_altitudo
                     / (tempus * tempus);
                 f32 prior;
                 b32 transit  = FALSUM;
                 b32 saluit   = FALSUM;
                 b32 pressus  = voluntas->saltus
                     && !lusor->saltus_prior;

    lusor->saltus_prior = voluntas->saltus;
    lusor->margo    = lusor->in_solo ? mores->mora_marginis
        : lusor->margo - dt;
    lusor->petitus  = pressus ? mores->mora_saltus
        : lusor->petitus - dt;
    _currere(lusor, mores, voluntas, dt);

    si (pressus && voluntas->deorsum && lusor->in_solo)
    {
        i32 solum = collisio_solum(&lusor->corpus, capsae, numerus);

        si (   solum               != COLLISIO_NULLA
            && capsae[solum].genus == COLLISIO_PERVIA)
        {
            transit         = VERUM;
            lusor->vy       = -DESCENSUS_INITIALIS;
            lusor->margo    = 0.0f;
            lusor->petitus  = 0.0f;
        }
    }
    si (   lusor->petitus > 0.0f
        && (lusor->in_solo || lusor->margo > 0.0f) && !transit)
    {
        lusor->vy        = gravitas * tempus;
        lusor->margo     = 0.0f;
        lusor->petitus   = 0.0f;
        lusor->ascendit  = VERUM;
        saluit           = VERUM;
    }
    alioquin si (   pressus && !lusor->in_solo && !transit
                 && lusor->saltus_usi < (i32)mores->saltus_aeris)
    {
        lusor->saltus_usi++;
        lusor->vy        = gravitas * tempus;
        lusor->petitus   = 0.0f;
        lusor->ascendit  = VERUM;
        saluit           = VERUM;
    }
    si (lusor->ascendit && !voluntas->saltus)
    {
        lusor->ascendit = FALSUM;
        si (lusor->vy > 0.0f)
        {
            lusor->vy *= mores->saltus_incisio;
        }
    }
    si (   !lusor->in_solo && voluntas->saltus
        && lusor->vy < mores->summi_celeritas
        && lusor->vy > -mores->summi_celeritas)
    {
        gravitas *= mores->summi_gravitas;
    }
    alioquin si (lusor->vy < 0.0f)
    {
        gravitas *= mores->lapsus_gravitas;
    }
    prior      = lusor->vy;
    lusor->vy  -= gravitas * dt;
    si (lusor->vy < -mores->lapsus_maximus)
    {
        lusor->vy = -mores->lapsus_maximus;
    }
    motus[COLLISIO_X] = lusor->vx * dt;
    motus[COLLISIO_Y] = (prior + lusor->vy) * 0.5f * dt;
    motus[COLLISIO_Z] = 0.0f;
    collisio_movere(&lusor->corpus, capsae, numerus, motus, transit,
        &effectus);
    si (   effectus.ante[COLLISIO_X]  != COLLISIO_NULLA
        || effectus.retro[COLLISIO_X] != COLLISIO_NULLA)
    {
        lusor->vx = 0.0f;
    }
    lusor->in_solo     = effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
    lusor->saltus_usi  = lusor->in_solo ? ZEPHYRUM : lusor->saltus_usi;
    si (lusor->in_solo || effectus.ante[COLLISIO_Y] != COLLISIO_NULLA)
    {
        lusor->vy        = 0.0f;
        lusor->ascendit  = FALSUM;
    }
    redde saluit;
}

f32
saltator_lusor_x (
    constans SaltatorLusor* lusor)
{
    redde lusor->corpus.minimum[COLLISIO_X]
        + lusor->corpus.mensura[COLLISIO_X] * 0.5f;
}

f32
saltator_lusor_pes (
    constans SaltatorLusor* lusor)
{
    redde lusor->corpus.minimum[COLLISIO_Y];
}
