/* collisio.c - vide collisio.h */

#include "collisio.h"

/* horizontales primum: qui in margine cadit prius parietem tangit */
hic_manens constans i32 ORDO[COLLISIO_AXES] = {
    COLLISIO_X, COLLISIO_Z, COLLISIO_Y
};

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

/* pars communis in axe; <= 0 si nulla */
interior f32
_communis (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa,
                        i32  axis)
{
    redde _minor(corpus->minimum[axis] + corpus->mensura[axis],
               capsa->maximum[axis])
        - _maior(corpus->minimum[axis], capsa->minimum[axis]);
}

/* in axibus praeter @axis se intersecant: motus in @axis conflictum
 * dare potest */
interior b32
_in_via (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa,
                        i32  axis)
{
    i32 k;

    per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
    {
        si (   k != axis
            && !(_communis(corpus, capsa, k) > COLLISIO_TOLERANTIA))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* intervallum corporis a capsa versus @signum axis; negativum si
 * capsa retro est aut corpus iam in ea */
interior f32
_intervallum (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa,
                        i32  axis,
                        b32  ante)
{
    redde ante
        ? capsa->minimum[axis]
            - (corpus->minimum[axis] + corpus->mensura[axis])
        : corpus->minimum[axis] - capsa->maximum[axis];
}

/* corpus in axe uno movere donec capsa sistat. Redde: index sistentis
 * aut COLLISIO_NULLA */
interior i32
_axem_percurrere (
            CollisioCorpus* corpus,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       i32  praeter,
                       i32  axis,
                       f32  motus,
                       b32  transit)
{
    b32 ante       = motus > 0.0f;
    f32 longitudo  = ante ? motus : -motus;
    i32 sistens    = COLLISIO_NULLA;
    i32 k;

    si (!(longitudo > 0.0f))
    {
        redde COLLISIO_NULLA;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans CollisioCapsa* capsa = &capsae[k];
                           f32  intervallum;

        si (   k == praeter || capsa->genus == COLLISIO_TACTUS
            || (capsa->genus == COLLISIO_PERVIA
                && (axis != COLLISIO_Y || ante || transit))
            || !_in_via(corpus, capsa, axis))
        {
            perge;
        }
        intervallum = _intervallum(corpus, capsa, axis, ante);
        si (intervallum < -COLLISIO_TOLERANTIA)
        {
            perge;
        }
        intervallum = _maior(intervallum, 0.0f);
        si (   intervallum < longitudo
            || (sistens == COLLISIO_NULLA && intervallum <= longitudo))
        {
            longitudo  = intervallum;
            sistens    = k;
        }
    }
    si (sistens == COLLISIO_NULLA)
    {
        corpus->minimum[axis] += motus;
    }
    alioquin si (ante)
    {
        corpus->minimum[axis] = capsae[sistens].minimum[axis]
            - corpus->mensura[axis];
    }
    alioquin
    {
        corpus->minimum[axis] = capsae[sistens].maximum[axis];
    }
    redde sistens;
}

/* pedes corporis in summo capsae sunt? */
interior b32
_insistit (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa)
{
    f32 intervallum;

    si (   capsa->genus == COLLISIO_TACTUS
        || !_in_via(corpus, capsa, COLLISIO_Y))
    {
        redde FALSUM;
    }
    intervallum = _intervallum(corpus, capsa, COLLISIO_Y, FALSUM);
    redde intervallum >= -COLLISIO_TOLERANTIA
        && intervallum <= COLLISIO_TOLERANTIA;
}

CollisioCapsa
collisio_capsa (
              i32 id,
    CollisioGenus genus,
              f32 x,
              f32 y,
              f32 z,
              f32 latitudo,
              f32 altitudo,
              f32 profunditas)
{
    CollisioCapsa capsa;

    capsa.id                   = id;
    capsa.genus                = genus;
    capsa.minimum[COLLISIO_X]  = x - latitudo * 0.5f;
    capsa.minimum[COLLISIO_Y]  = y - altitudo * 0.5f;
    capsa.minimum[COLLISIO_Z]  = z - profunditas * 0.5f;
    capsa.maximum[COLLISIO_X]  = x + latitudo * 0.5f;
    capsa.maximum[COLLISIO_Y]  = y + altitudo * 0.5f;
    capsa.maximum[COLLISIO_Z]  = z + profunditas * 0.5f;
    redde capsa;
}

vacuum
collisio_movere (
            CollisioCorpus* corpus,
    constans CollisioCapsa* capsae,
                       i32  numerus,
              constans f32* motus,
                       b32  transit,
          CollisioEffectus* effectus)
{
    i32 k;

    per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
    {
        i32 axis   = ORDO[k];
        f32 prius  = corpus->minimum[axis];
        i32 sistens = _axem_percurrere(corpus, capsae, numerus,
            COLLISIO_NULLA, axis, motus[axis], transit);

        si (effectus)
        {
            effectus->motus[axis] = corpus->minimum[axis] - prius;
            effectus->ante[axis]  = motus[axis] > 0.0f ? sistens
                : COLLISIO_NULLA;
            effectus->retro[axis] = motus[axis] > 0.0f ? COLLISIO_NULLA
                : sistens;
        }
    }
}

/* quantum corpus moveri debeat, cum capsa in axe @motus peragit. 0 si
 * capsa corpus non attingit */
interior f32
_impulsus (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa,
                        i32  axis,
                        f32  motus)
{
    b32 ante = motus > 0.0f;
    f32 intervallum;

    si (   capsa->genus == COLLISIO_TACTUS
        || (capsa->genus == COLLISIO_PERVIA
            && (axis != COLLISIO_Y || !ante))
        || !_in_via(corpus, capsa, axis))
    {
        redde 0.0f;
    }
    /* corpus coram capsa: intervallum a parte opposita */
    intervallum = _intervallum(corpus, capsa, axis, !ante);
    si (intervallum < -COLLISIO_TOLERANTIA)
    {
        redde 0.0f;
    }
    intervallum = _maior(intervallum, 0.0f);
    redde ante ? _maior(motus - intervallum, 0.0f)
        : _minor(motus + intervallum, 0.0f);
}

i32
collisio_capsam_movere (
     CollisioCapsa* capsae,
               i32  numerus,
               i32  index,
      constans f32* motus,
    CollisioCorpus* corpora,
               i32  corporum)
{
    CollisioCapsa* capsa;
              i32  compressa = ZEPHYRUM;
              i32  k;
              i32  j;

    si (index >= numerus)
    {
        redde ZEPHYRUM;
    }
    capsa = &capsae[index];
    per (k = ZEPHYRUM; k < COLLISIO_AXES; k++)
    {
        i32 axis    = ORDO[k];
        f32 d       = motus[axis];
        b32 surgit  = axis == COLLISIO_Y && d > 0.0f;

        si (!(d > 0.0f) && !(d < 0.0f))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < corporum; j++)
        {
            CollisioCorpus* corpus   = &corpora[j];
                       b32  vehitur  = _insistit(corpus, capsa);
                       f32  petitus = vehitur ? d
                           : _impulsus(corpus, capsa, axis, d);
                       i32 sistens;

            sistens = _axem_percurrere(corpus, capsae, numerus, index,
                axis, petitus, VERUM);
            si (sistens == COLLISIO_NULLA)
            {
                /* summum capsae ipsum: errores rotundationis non
                 * accumulantur */
                si (vehitur && axis == COLLISIO_Y)
                {
                    corpus->minimum[axis] = capsa->maximum[axis] + d;
                }
            }
            alioquin si (   capsa->genus == COLLISIO_SOLIDA
                         && (!vehitur || surgit)
                         && !corpus->compressum)
            {
                corpus->compressum = VERUM;
                compressa++;
            }
        }
        capsa->minimum[axis] += d;
        capsa->maximum[axis] += d;
    }
    redde compressa;
}

i32
collisio_solum (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsae,
                        i32  numerus)
{
    i32 optima  = COLLISIO_NULLA;
    f32 pars    = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 area;

        si (!_insistit(corpus, &capsae[k]))
        {
            perge;
        }
        area = _communis(corpus, &capsae[k], COLLISIO_X)
            * _communis(corpus, &capsae[k], COLLISIO_Z);
        si (area > pars)
        {
            pars    = area;
            optima  = k;
        }
    }
    redde optima;
}

b32
collisio_intersecat (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa)
{
    redde _in_via(corpus, capsa, COLLISIO_AXES);
}

i32
collisio_tactum_quaerere (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsae,
                        i32  numerus,
              CollisioGenus  genus,
                        i32  ab)
{
    i32 k;

    per (k = ab; k < numerus; k++)
    {
        si (   capsae[k].genus == genus
            && collisio_intersecat(corpus, &capsae[k]))
        {
            redde k;
        }
    }
    redde COLLISIO_NULLA;
}
