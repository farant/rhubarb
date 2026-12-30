/* saltator_lusor.c - vide saltator_lusor.h */

#include "saltator_lusor.h"
#include <string.h>

/* per tabulatum pervium descendentis celeritas prima: gradu uno
 * tolerantiam collisionis superat */
#define DESCENSUS_INITIALIS  2.0f
#define ANGULI_PARTES        VII
#define MARGINIS_VY          3.0f    /* celerius ascendens per se venit */
#define ULTRA_TARDATIO       0.25f   /* in aere supra celeritatem suam */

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

    si (   !lusor->in_solo && meta * lusor->vx > 0.0f
        && meta * meta < lusor->vx * lusor->vx)
    {
        gradus = mores->frictio_aeris * ULTRA_TARDATIO;
    }
    lusor->vx = _versus(lusor->vx, meta, gradus * dt);
    si (voluntas->x != 0.0f)
    {
        lusor->facies = voluntas->x > 0.0f ? 1.0f : -1.0f;
    }
}

/* solum intra @tempus tangetur, nullo TACTU (spinis) interposito */
interior b32
_solum_prope (
    constans SaltatorLusor* lusor,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       f32  tempus)
{
      CollisioCorpus corpus = lusor->corpus;
    CollisioEffectus effectus;
                 f32 motus[COLLISIO_AXES];

    si (tempus <= 0.0f || lusor->vy >= 0.0f)
    {
        redde FALSUM;
    }
    motus[COLLISIO_X] = lusor->vx * tempus;
    motus[COLLISIO_Y] = lusor->vy * tempus;
    motus[COLLISIO_Z] = 0.0f;
    collisio_movere(&corpus, capsae, numerus, motus, FALSUM, &effectus);
    redde effectus.retro[COLLISIO_Y] != COLLISIO_NULLA
        && collisio_tactum_quaerere(&corpus, capsae, numerus,
            COLLISIO_TACTUS, ZEPHYRUM) == COLLISIO_NULLA;
}

/* caput angulum tacturum: corpus in latus quo it cedit, si paulum
 * sufficit */
interior vacuum
_angulum_vitare (
             SaltatorLusor* lusor,
    constans SaltatorMores* mores,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       f32  sursum)
{
    CollisioEffectus effectus;
      CollisioCorpus corpus = lusor->corpus;
                 f32 motus[COLLISIO_AXES];
                 i32 k;

    si (mores->venia_anguli <= 0.0f || sursum <= 0.0f)
    {
        redde;
    }
    motus[COLLISIO_X] = 0.0f;
    motus[COLLISIO_Y] = sursum;
    motus[COLLISIO_Z] = 0.0f;
    collisio_movere(&corpus, capsae, numerus, motus, FALSUM, &effectus);
    si (effectus.ante[COLLISIO_Y] == COLLISIO_NULLA)
    {
        redde;
    }
    per (k = II; k < (ANGULI_PARTES + I) * II; k++)
    {
        f32 latus = mores->venia_anguli * (f32)(k / II)
            / (f32)ANGULI_PARTES * (k % II ? -1.0f : 1.0f);

        si (latus * lusor->vx < 0.0f)
        {
            perge;
        }
        corpus                      = lusor->corpus;
        corpus.minimum[COLLISIO_X]  += latus;
        si (collisio_tactum_quaerere(&corpus, capsae, numerus,
            COLLISIO_SOLIDA, ZEPHYRUM) != COLLISIO_NULLA)
        {
            perge;
        }
        collisio_movere(&corpus, capsae, numerus, motus, FALSUM,
            &effectus);
        si (effectus.ante[COLLISIO_Y] == COLLISIO_NULLA)
        {
            lusor->corpus.minimum[COLLISIO_X] += latus;
            redde;
        }
    }
}

/* paries tactus est sed summum eius vix supra pedem: ascendit */
interior b32
_marginem_ascendere (
             SaltatorLusor* lusor,
    constans SaltatorMores* mores,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       i32  paries,
                       f32  directio)
{
    CollisioCorpus corpus = lusor->corpus;
               f32 d;

    si (   paries == COLLISIO_NULLA || directio * lusor->vx <= 0.0f
        || lusor->vy > MARGINIS_VY)
    {
        redde FALSUM;
    }
    d = capsae[paries].maximum[COLLISIO_Y] - corpus.minimum[COLLISIO_Y];
    si (d <= 0.0f || d > mores->venia_marginis)
    {
        redde FALSUM;
    }
    corpus.minimum[COLLISIO_Y] = capsae[paries].maximum[COLLISIO_Y];
    corpus.minimum[COLLISIO_X] += directio > 0.0f ? 0.05f : -0.05f;
    si (collisio_tactum_quaerere(&corpus, capsae, numerus,
        COLLISIO_SOLIDA, ZEPHYRUM) != COLLISIO_NULLA)
    {
        redde FALSUM;
    }
    lusor->corpus = corpus;
    redde VERUM;
}

vacuum
saltator_lusor_fugere (
    SaltatorLusor* lusor,
              f32  x,
              f32  celeritas,
              f32  tempus)
{
    lusor->facies    = x > 0.0f ? 1.0f : x < 0.0f ? -1.0f
        : lusor->facies;
    lusor->fuga      = tempus;
    lusor->fugae_vx  = lusor->facies * celeritas;
    lusor->vy        = 0.0f;
    lusor->ascendit  = FALSUM;
}

/* fuga finita: celeritas eius non manet, ne saltus immensus fiat */
interior vacuum
_fugam_finire (
             SaltatorLusor* lusor,
    constans SaltatorMores* mores)
{
    lusor->fuga  = 0.0f;
    lusor->vx    = lusor->fugae_vx > 0.0f ? mores->celeritas
        : -mores->celeritas;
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
                 b32 transit   = FALSUM;
                 b32 saluit    = FALSUM;
                 b32 ascensus  = FALSUM;
                 b32 pressus  = voluntas->saltus
                     && !lusor->saltus_prior;

    lusor->saltus_prior = voluntas->saltus;
    lusor->margo    = lusor->in_solo ? mores->mora_marginis
        : lusor->margo - dt;
    lusor->petitus  = pressus ? mores->mora_saltus
        : lusor->petitus - dt;
    lusor->despicit = lusor->in_solo && voluntas->deorsum
        && voluntas->x == 0.0f ? lusor->despicit + dt : 0.0f;
    si (lusor->fuga > 0.0f)
    {
        lusor->fuga  -= dt;
        lusor->vx    = lusor->fugae_vx;
        si (lusor->fuga <= dt * 0.5f)
        {
            _fugam_finire(lusor, mores);
        }
    }
    alioquin
    {
        _currere(lusor, mores, voluntas, dt);
    }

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
        lusor->vy        = gravitas * tempus
            + (lusor->vectoris_vy > 0.0f ? lusor->vectoris_vy
            * mores->vectoris_impetus : 0.0f);
        lusor->vx        += lusor->vectoris_vx
            * mores->vectoris_impetus;
        lusor->margo     = 0.0f;
        lusor->petitus   = 0.0f;
        lusor->ascendit  = VERUM;
        saluit           = VERUM;
    }
    alioquin si (   pressus && !lusor->in_solo && !transit
                 && lusor->saltus_usi < (i32)mores->saltus_aeris
                 && !_solum_prope(lusor, capsae, numerus,
                     mores->venia_soli))
    {
        lusor->saltus_usi++;
        lusor->vy        = gravitas * tempus;
        lusor->petitus   = 0.0f;
        lusor->ascendit  = VERUM;
        saluit           = VERUM;
    }
    si ((saluit || transit) && lusor->fuga > 0.0f)
    {
        _fugam_finire(lusor, mores);
    }
    si (lusor->fuga > 0.0f && !lusor->in_solo)
    {
        gravitas = 0.0f;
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
    _angulum_vitare(lusor, mores, capsae, numerus, motus[COLLISIO_Y]);
    collisio_movere(&lusor->corpus, capsae, numerus, motus, transit,
        &effectus);
    si (   effectus.ante[COLLISIO_X]  != COLLISIO_NULLA
        || effectus.retro[COLLISIO_X] != COLLISIO_NULLA)
    {
        ascensus = !lusor->in_solo && _marginem_ascendere(lusor, mores,
            capsae, numerus, effectus.ante[COLLISIO_X] != COLLISIO_NULLA
            ? effectus.ante[COLLISIO_X] : effectus.retro[COLLISIO_X],
            voluntas->x);
        lusor->vx    = ascensus ? lusor->vx : 0.0f;
        lusor->fuga  = ascensus ? lusor->fuga : 0.0f;
    }
    lusor->in_solo     = ascensus
        || effectus.retro[COLLISIO_Y] != COLLISIO_NULLA;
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
