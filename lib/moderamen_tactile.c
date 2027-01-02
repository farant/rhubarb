/* moderamen_tactile.c - vide moderamen_tactile.h */

#include "moderamen_tactile.h"
#include "moderamen_zona.h"
#include <math.h>
#include <string.h>

/* digitus bullam paulum extra marginem quoque invenit */
#define TACTUS_MARGO   8.0f
/* pars fenestrae ubi baculus sinister nasci potest */
#define PARS_BACULI    0.45f

vacuum
moderamen_tactile_liberare (
    ModeramenTactile* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_TACTILE_BULLAE; k++)
    {
        m->tenentes[k] = MODERAMEN_TACTILE_LIBER;
    }
    baculus_digiti_initiare(&m->sinister);
    baculus_digiti_initiare(&m->dexter);
    baculus_digiti_initiare(&m->otiosus);
    m->ictus           = FALSUM;
    m->pulsus          = ZEPHYRUM;
    m->intenta         = FALSUM;
    m->intentio_finis  = ZEPHYRUM;
}

vacuum
moderamen_tactile_initiare (
    ModeramenTactile* m)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    moderamen_tactile_liberare(m);
}

interior vacuum
_bullam_liberare (
    ModeramenTactile* m,
                 i32  index)
{
    si (m->bullae[index].intendit && m->intendens == index)
    {
        baculus_digiti_initiare(&m->dexter);
        m->intenta = FALSUM;
    }
    m->tenentes[index] = MODERAMEN_TACTILE_LIBER;
}

vacuum
moderamen_tactile_bullas_ponere (
                         ModeramenTactile* m,
           constans ModeramenTactileBulla* bullae,
                                      i32  numerus,
                                      i32  latentes)
{
    i32 k;

    numerus = numerus < MODERAMEN_TACTILE_BULLAE ? numerus
        : MODERAMEN_TACTILE_BULLAE;
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        si (   m->tenentes[k] != MODERAMEN_TACTILE_LIBER
            && (bullae != m->bullae || (latentes & ((i32)I << k))))
        {
            _bullam_liberare(m, k);
        }
    }
    si (bullae != m->bullae)
    {
        /* tabella ictu aperta bullas priores tentas putat donec lectio
         * venit: sine hac ictus primus periret */
        m->nova   = m->digito;
        m->ictus  = FALSUM;
        m->vetus  = m->sinister.tentus;
        baculus_digiti_initiare(&m->otiosus);
    }
    m->bullae    = bullae;
    m->numerus   = numerus;
    m->latentes  = latentes;
}

vacuum
moderamen_tactile_cedere (
    ModeramenTactile* m)
{
    m->digito  = FALSUM;
    m->nova    = FALSUM;
}

vacuum
moderamen_tactile_locus (
    constans ModeramenTactileBulla* bulla,
                               i32  latitudo,
                               i32  altitudo,
                               f32* x,
                               f32* y)
{
    *x = bulla->x + (bulla->ancora == TACTILE_ANCORA_DEXTRA
        ? (f32)latitudo : bulla->ancora == TACTILE_ANCORA_MEDIA
        ? (f32)latitudo * 0.5f : 0.0f);
    *y = bulla->y + (bulla->y < 0.0f ? (f32)altitudo : 0.0f);
}

/* bulla proxima cuius margo digitum capit; numerus si nulla */
interior i32
_bullam_invenire (
    constans ModeramenTactile* m,
                          f32  x,
                          f32  y,
                          i32  latitudo,
                          i32  altitudo)
{
    i32 inventa  = m->numerus;
    f32 minima   = TACTUS_MARGO;
    i32 k;

    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        constans ModeramenTactileBulla* b = &m->bullae[k];
                                   f32  bx;
                                   f32  by;
                                   f32  extra;

        si (m->latentes & ((i32)I << k))
        {
            perge;
        }
        moderamen_tactile_locus(b, latitudo, altitudo, &bx, &by);
        bx     = (f32)fabs((f64)(x - bx)) - b->latus;
        bx     = bx > 0.0f ? bx : 0.0f;
        by     = y - by;
        extra  = (f32)sqrt((f64)(bx * bx + by * by)) - b->radius;
        si (extra < minima)
        {
            minima   = extra;
            inventa  = k;
        }
    }
    redde inventa;
}

interior vacuum
_deprimere (
    ModeramenTactile* m,
                 s32  indicator,
                 f32  x,
                 f32  y,
                 s64  tempus,
                 i32  latitudo,
                 i32  altitudo)
{
    i32 k = _bullam_invenire(m, x, y, latitudo, altitudo);

    si (k == m->numerus)
    {
        si (   x < (f32)latitudo * PARS_BACULI
            && baculus_digiti_deprimere(&m->sinister, indicator, x, y,
                tempus))
        {
            m->vetus = FALSUM;
        }
        alioquin    /* aut baculus alium digitum habet */
        {
            (vacuum)baculus_digiti_deprimere(&m->otiosus, indicator,
                x, y, tempus);
        }
        redde;
    }
    si (m->tenentes[k] != MODERAMEN_TACTILE_LIBER)
    {
        redde;
    }
    si (m->bullae[k].intendit)
    {
        si (!baculus_digiti_deprimere(&m->dexter, indicator, x, y,
            tempus))
        {
            redde;
        }
        m->intendens       = k;
        m->intenta         = FALSUM;
        m->intentio_finis  = ZEPHYRUM;
    }
    alioquin
    {
        m->pulsus |= (i32)I << m->bullae[k].bulla;
    }
    m->tenentes[k] = indicator;
}

interior vacuum
_solvere (
    ModeramenTactile* m,
                 s32  indicator,
                 f32  x,
                 f32  y,
                 s64  tempus)
{
    b32 sinister  = baculus_digiti_solvere(&m->sinister, indicator, x,
        y, tempus);
    b32 otiosus   = baculus_digiti_solvere(&m->otiosus, indicator, x,
        y, tempus);
    i32 k;

    si ((sinister && !m->vetus) || otiosus)
    {
        m->ictus    = VERUM;
        m->ictus_x  = x;
        m->ictus_y  = y;
    }
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        si (m->tenentes[k] != indicator)
        {
            perge;
        }
        si (m->bullae[k].intendit)
        {
            /* directio ante solutionem: tactus abruptus longe movet */
            baculus_digiti_legere(&m->dexter, &m->intentio_x,
                &m->intentio_y);
            si (m->intenta)
            {
                m->intentio_finis = tempus
                    + (s64)MODERAMEN_TACTILE_INTENTIO_MS;
            }
            si (baculus_digiti_solvere(&m->dexter, indicator, x, y,
                tempus))
            {
                m->pulsus |= (i32)I << m->bullae[k].bulla;
            }
        }
        _bullam_liberare(m, k);
    }
}

interior b32
_digiti_eventus (
    constans Eventus* e)
{
    redde (e->genus == EVENTUS_MUS_MOTUS
            || e->genus == EVENTUS_MUS_DEPRESSUS
            || e->genus == EVENTUS_MUS_LIBERATUS)
        && e->datum.mus.indicator_genus == EVENTUS_INDICATOR_TACTUS;
}

b32
moderamen_tactile_tangit (
    constans ModeramenTactile* m,
             constans Eventus* eventus,
                          i32  latitudo,
                          i32  altitudo)
{
    i32 k;

    si (!_digiti_eventus(eventus))
    {
        redde FALSUM;
    }
    si (eventus->genus == EVENTUS_MUS_DEPRESSUS)
    {
        redde _bullam_invenire(m, (f32)eventus->datum.mus.x,
            (f32)eventus->datum.mus.y, latitudo, altitudo)
            != m->numerus;
    }
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        si (m->tenentes[k] == eventus->datum.mus.indicator)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
moderamen_tactile_eventum_accipere (
    ModeramenTactile* m,
    constans Eventus* eventus,
                 i32  latitudo,
                 i32  altitudo)
{
    s32 indicator;
    f32 x;
    f32 y;

    si (!_digiti_eventus(eventus))
    {
        redde FALSUM;
    }
    m->digito  = VERUM;
    indicator  = eventus->datum.mus.indicator;
    x          = (f32)eventus->datum.mus.x;
    y          = (f32)eventus->datum.mus.y;
    si (eventus->genus == EVENTUS_MUS_DEPRESSUS)
    {
        _deprimere(m, indicator, x, y, eventus->tempus, latitudo,
            altitudo);
    }
    alioquin si (eventus->genus == EVENTUS_MUS_MOTUS)
    {
        baculus_digiti_movere(&m->sinister, indicator, x, y);
        baculus_digiti_movere(&m->dexter, indicator, x, y);
        baculus_digiti_movere(&m->otiosus, indicator, x, y);
    }
    alioquin
    {
        _solvere(m, indicator, x, y, eventus->tempus);
    }
    m->tempus = eventus->tempus;
    redde VERUM;
}

/* bulla intendens tenetur cum tracta est aut ictus brevis non iam est */
interior b32
_intendens_tenetur (
    constans ModeramenTactile* m,
                          s64  tempus)
{
    redde m->dexter.tentus && (m->dexter.tractus
        || tempus - m->dexter.initium
            > (s64)BACULUS_DIGITI_PULSUS_MS);
}

/* vis 0 .. 1 -> axis, ut moderamen_zona eam ipsam reddat */
interior vacuum
_axes_scribere (
     f32  dextrorsum,
     f32  deorsum,
     s16* axis_x,
     s16* axis_y)
{
    f32 vis      = (f32)sqrt((f64)(dextrorsum * dextrorsum
        + deorsum * deorsum));
    f32 maximus  = (f32)MODERAMEN_AXIS_MAXIMUS;
    f32 zona     = (f32)MODERAMEN_ZONA_ORDINARIA;
    f32 factor;

    *axis_x  = ZEPHYRUM;
    *axis_y  = ZEPHYRUM;
    si (vis <= 0.0f)
    {
        redde;
    }
    factor   = (zona + vis * (maximus - zona)) / vis;
    *axis_x  = (s16)(dextrorsum * factor);
    *axis_y  = (s16)(-deorsum * factor);
}

interior vacuum
_lectionem_struere (
     ModeramenTactile* m,
                  s64  tempus,
      ModeramenLectio* lectio)
{
    f32 x;
    f32 y;
    i32 k;

    memset(lectio, ZEPHYRUM, magnitudo(*lectio));
    lectio->bullae = m->pulsus;
    per (k = ZEPHYRUM; k < m->numerus; k++)
    {
        si (   m->tenentes[k] != MODERAMEN_TACTILE_LIBER
            && (!m->bullae[k].intendit || _intendens_tenetur(m,
                tempus)))
        {
            lectio->bullae |= (i32)I << m->bullae[k].bulla;
        }
    }
    lectio->trahens_sinister = (i8)(lectio->bullae
        & ((i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER)
        ? MODERAMEN_TRAHENS_MAXIMUS : ZEPHYRUM);
    lectio->trahens_dexter   = (i8)(lectio->bullae
        & ((i32)I << MODERAMEN_BULLA_TRAHENS_DEXTER)
        ? MODERAMEN_TRAHENS_MAXIMUS : ZEPHYRUM);
    baculus_digiti_legere(&m->sinister, &x, &y);
    _axes_scribere(x, y, &lectio->sinister_x, &lectio->sinister_y);
    x = 0.0f;
    y = 0.0f;
    si (m->dexter.tentus && m->dexter.tractus)
    {
        m->intenta = VERUM;
        baculus_digiti_legere(&m->dexter, &x, &y);
    }
    alioquin si (m->intentio_finis > tempus)
    {
        x = m->intentio_x;
        y = m->intentio_y;
    }
    _axes_scribere(x, y, &lectio->dexter_x, &lectio->dexter_y);
}

b32
moderamen_tactile_haurire (
     ModeramenTactile* m,
                  s64  tempus,
    ModeramenNotitia* notitia)
{
    ModeramenLectio lectio;

    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    notitia->tempus_ms  = tempus;
    notitia->sedes      = MODERAMEN_TACTILE_SEDES;
    si (!m->conexum)
    {
        /* conexio vacua: bulla prima iam ictus est */
        m->conexum       = VERUM;
        notitia->genus   = MODERAMEN_NOTITIA_CONEXA;
        memset(&m->lectio, ZEPHYRUM, magnitudo(m->lectio));
        redde VERUM;
    }
    _lectionem_struere(m, tempus, &lectio);
    m->pulsus = ZEPHYRUM;            /* vocatio proxima solvit */
    si (   !m->nova
        && lectio.bullae     == m->lectio.bullae
        && lectio.sinister_x == m->lectio.sinister_x
        && lectio.sinister_y == m->lectio.sinister_y
        && lectio.dexter_x   == m->lectio.dexter_x
        && lectio.dexter_y   == m->lectio.dexter_y)
    {
        redde FALSUM;
    }
    m->nova          = FALSUM;
    m->lectio        = lectio;
    notitia->genus   = MODERAMEN_NOTITIA_MUTATA;
    notitia->lectio  = lectio;
    redde VERUM;
}

b32
moderamen_tactile_ictum (
    ModeramenTactile* m,
                 f32* x,
                 f32* y)
{
    b32 ictus = m->ictus;

    *x        = m->ictus_x;
    *y        = m->ictus_y;
    m->ictus  = FALSUM;
    redde ictus;
}

b32
moderamen_tactile_tractum (
    constans ModeramenTactile* m,
                          f32* ab_x,
                          f32* ab_y,
                          f32* x,
                          f32* y)
{
    *ab_x  = m->otiosus.origo_x;
    *ab_y  = m->otiosus.origo_y;
    *x     = m->otiosus.x;
    *y     = m->otiosus.y;
    redde m->otiosus.tentus && m->otiosus.tractus;
}

b32
moderamen_tactile_pressa (
    constans ModeramenTactile* m,
                          i32  index)
{
    redde index < m->numerus
        && m->tenentes[index] != MODERAMEN_TACTILE_LIBER;
}
