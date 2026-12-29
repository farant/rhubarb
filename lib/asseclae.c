/* asseclae.c - vide asseclae.h */

#include "asseclae.h"
#include <math.h>
#include <string.h>

#define SEMEN           1962       /* indoles comitum */
#define LAPSUS          3.0f       /* tam infra ducem: cecidit */
#define PROFUNDUM       1.6f       /* sequens inde non desilit */
#define PROFUNDUM_OTII  0.5f       /* nec spatians hinc */
#define RADIUS          0.25f
#define ALTITUDO        0.5f
#define CADIT           8.0f       /* deorsum, per secundam */
#define INSILIENDI      2.2f       /* hinc arcus incipit */
#define ARCUS_TEMPUS    0.32f
#define REDITUS_TEMPUS  0.5f
#define ARCUS_ALTITUDO  0.9f
#define REDITUS_ALTUS   1.8f
#define RELICTA         9.0f       /* ultra hanc a duce salit */
#define HAESIT          0.6f
#define HAERENTIS       2.6f       /* haerens propius manet */
#define ALTITUDO_PAR    1.2f
#define SOLI_SUPRA      0.8f       /* solum circa nubem hinc quaeritur, */
#define SOLI_INFRA      1.8f       /* huc usque */

AsseclaeMores
asseclae_mores_ordinarii (vacuum)
{
    AsseclaeMores m;

    m.damnum      = I;
    m.mora        = 2.0f;
    m.celeritas   = 8.0f;
    m.conspectus  = 6.0f;
    m.impulsus    = 1.5f;
    m.spinae_damnum  = II;
    m.spinae_mora    = 0.6f;
    m.boleti_radius  = 2.2f;
    m.floris_mora    = 30.0f;
    m.laxitas        = 0.7f;
    redde m;
}

vacuum
asseclae_incipere (
    Asseclae* asseclae)
{
    memset(asseclae, ZEPHYRUM, magnitudo(*asseclae));
}

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

/* dux comitis @index: athletae alternis; iacentem alter supplet */
interior constans PugnaAthleta*
_dux (
    constans Pugna* pugna,
               i32  index)
{
    i32 k = index % pugna->athletarum;

    si (   pugna->athletarum > I
        && pugna->athletae[k].actus == PUGNA_IACET)
    {
        k = I - k;
    }
    redde &pugna->athletae[k];
}

interior PedisequiDux
_ducem_monstrare (
    constans PugnaAthleta* a)
{
    PedisequiDux d;

    d.x       = a->x;
    d.z       = a->z;
    d.ante_x  = a->ante_x;
    d.ante_z  = a->ante_z;
    redde d;
}

interior b32
_hostis (
    constans PugnaCreatura* b)
{
    redde b->adest && !b->dormit && b->motus != PUGNA_MORITUR
        && b->motus != PUGNA_NASCITUR && b->motus != PUGNA_PARTITUR
        && (b->genus == PUGNA_LIMAX || b->irata);
}

/* hostis comiti proximus, duci propinquus, altitudine pari */
interior i32
_proximus (
           constans Pugna* pugna,
           constans Assecla* c,
    constans PugnaAthleta* dux,
                      f32  conspectus)
{
    i32 proximus  = PUGNA_NEMO;
    f32 minima    = 1.0e9f;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* b = &pugna->creaturae[k];
                           f32  d;

        si (   !_hostis(b)
            || _distantia(b->x - dux->x, b->z - dux->z) > conspectus
            || b->y - c->y > ALTITUDO_PAR || c->y - b->y > ALTITUDO_PAR)
        {
            perge;
        }
        d = _distantia(b->x - c->x, b->z - c->z);
        si (d < minima)
        {
            minima    = d;
            proximus  = k;
        }
    }
    redde proximus;
}

/* murus inter comitem et hostem? corpus iter temptat */
interior b32
_via_patet (
            constans Pugna* pugna,
            constans Assecla* c,
    constans PugnaCreatura* b)
{
    f32 x  = c->x;
    f32 y  = c->y + 0.1f;
    f32 z  = c->z;

    (vacuum)pugna_corpus_movere(pugna, &x, &y, &z, RADIUS, ALTITUDO,
        b->x - c->x, 0.0f, b->z - c->z);
    redde _distantia(b->x - x, b->z - z) < 0.5f;
}

interior vacuum
_actum_ponere (
           Assecla* c,
    AsseclaeActus  actus)
{
    c->actus   = actus;
    c->tempus  = 0.0f;
    c->haeret  = 0.0f;
    c->ab_x    = c->x;
    c->ab_y    = c->y;
    c->ab_z    = c->z;
}

interior vacuum
_vertere (
    Assecla* c,
      f32  x,
      f32  z)
{
    f32 l = _distantia(x, z);

    si (l > 0.01f)
    {
        c->ante_x = x / l;
        c->ante_z = z / l;
    }
}

/* arcus ad (x, y, z), ubi nunc est; VERUM: peractus */
interior b32
_arcu_ferri (
    Assecla* c,
      f32  x,
      f32  y,
      f32  z,
      f32  tempus,
      f32  altitudo)
{
    f32 u = c->tempus / tempus;

    u     = u > 1.0f ? 1.0f : u;
    _vertere(c, x - c->ab_x, z - c->ab_z);
    c->x  = c->ab_x + (x - c->ab_x) * u;
    c->z  = c->ab_z + (z - c->ab_z) * u;
    c->y  = c->ab_y + (y - c->ab_y) * u + altitudo * 4.0f * u
        * (1.0f - u);
    redde u >= 1.0f;
}

/* humi ad (x, z); @sistit: hinc satis prope. Redde: quantum iit */
interior vacuum
_ambulare (
             Assecla* c,
    constans Pugna* pugna,
               f32  x,
               f32  z,
               f32  sistit,
               f32  celeritas,
               f32  dt)
{
    f32 ad_x    = x - c->x;
    f32 ad_z    = z - c->z;
    f32 l       = _distantia(ad_x, ad_z);
    f32 ante_x  = c->x;
    f32 ante_z  = c->z;
    f32 iter    = l > sistit ? l - sistit : 0.0f;
    f32 summum  = celeritas * dt;

    iter       = iter > summum ? summum : iter;
    c->currit  = iter > 0.2f * summum;
    si (iter <= 0.0f || l < 0.001f)
    {
        ad_x  = 0.0f;
        ad_z  = 0.0f;
        l     = 1.0f;
    }
    si (c->currit)
    {
        _vertere(c, ad_x, ad_z);
    }
    (vacuum)pugna_corpus_movere(pugna, &c->x, &c->y, &c->z, RADIUS,
        ALTITUDO, ad_x / l * iter, -CADIT * dt, ad_z / l * iter);
    si (_distantia(c->x - ante_x, c->z - ante_z) < iter * 0.3f)
    {
        c->haeret += dt;
    }
    alioquin
    {
        c->haeret = 0.0f;
    }
}

/* infra (x, y, z) solum propius quam 'altum' non est */
interior b32
_praeceps (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  altum)
{
    f32 imum = y;

    (vacuum)pugna_corpus_movere(pugna, &x, &imum, &z, RADIUS, ALTITUDO,
        0.0f, -altum, 0.0f);
    redde y - imum > altum * 0.95f;
}

/* post ducem, ut pedisequi volunt; terra et muri pugnae */
interior vacuum
_sequi (
                  Asseclae* asseclae,
                       i32  index,
    constans AsseclaeMores* mores,
            constans Pugna* pugna,
                       f32  dt)
{
    Assecla* c = &asseclae->comites[index];
    PedisequiDux dux = _ducem_monstrare(_dux(pugna, index));
    PedisequiMores m;
    f32 vx;
    f32 vz;
    f32 l;
    f32 x = c->x;
    f32 y = c->y;
    f32 z = c->z;

    m.laxitas    = mores->laxitas;
    m.celeritas  = mores->celeritas;
    pedisequi_velle(asseclae->grex, asseclae->numerus, index, &dux,
        index / pugna->athletarum, &m, dt, &vx, &vz);
    l            = _distantia(vx, vz);
    c->currit    = l > (c->currit ? 0.35f : 0.6f);
    c->ante_x    = asseclae->grex[index].ante_x;
    c->ante_z    = asseclae->grex[index].ante_z;
    (vacuum)pugna_corpus_movere(pugna, &x, &y, &z, RADIUS, ALTITUDO,
        vx * dt, -CADIT * dt, vz * dt);
    si (   c->y - y > CADIT * dt * 0.6f
        && _praeceps(pugna, x, y, z, asseclae->grex[index].otiosus
            ? PROFUNDUM_OTII : PROFUNDUM))
    {
        /* in margine haeret: spatians alio it, sequens ad ducem
         * salit */
        x = c->x;
        y = c->y;
        z = c->z;
        (vacuum)pugna_corpus_movere(pugna, &x, &y, &z, RADIUS,
            ALTITUDO, 0.0f, -CADIT * dt, 0.0f);
    }
    c->x      = x;
    c->y      = y;
    c->z      = z;
    c->haeret = asseclae->grex[index].otiosus ? 0.0f
        : pedisequi_haeret(&asseclae->grex[index]);
}

/* locus vetustissimi; NUMQUAM deest */
interior AsseclaeEventus*
_eventum_addere (
                Asseclae* asseclae,
    AsseclaeEventusGenus  genus,
        constans Assecla* c,
                     f32  x,
                     f32  y,
                     f32  z)
{
    AsseclaeEventus* e = &asseclae->eventus[asseclae->eventuum
        % ASSECLAE_EVENTUS_MAXIMI];

    memset(e, ZEPHYRUM, magnitudo(*e));
    e->adest   = VERUM;
    e->genus   = genus;
    e->forma   = c->forma;
    e->signum  = asseclae->eventuum++;
    e->x       = x;
    e->y       = y;
    e->z       = z;
    e->ab_x    = c->x;
    e->ab_y    = c->y;
    e->ab_z    = c->z;
    e->ante_x  = c->ante_x;
    e->ante_z  = c->ante_z;
    redde e;
}

/* ne anulus nubis in clivo lateat */
interior vacuum
_solum_metiri (
    AsseclaeEventus* e,
     constans Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_EVENTUS_PARTES; k++)
    {
        f64 a = (f64)k * 6.2831853 / (f64)ASSECLAE_EVENTUS_PARTES;
        f32 x = e->x + e->radius * (f32)cos(a);
        f32 y = e->y + SOLI_SUPRA;
        f32 z = e->z + e->radius * (f32)sin(a);

        /* nihil infra: hiatus; margo in libra medii manet */
        si (pugna_corpus_movere(pugna, &x, &y, &z, 0.05f, 0.1f, 0.0f,
            -(SOLI_SUPRA + SOLI_INFRA), 0.0f))
        {
            e->solum[k] = y - e->y;
        }
    }
}

/* senescunt; sanatio ducem sequitur */
interior vacuum
_eventus_curare (
          Asseclae* asseclae,
    constans Pugna* pugna,
               f32  dt)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_EVENTUS_MAXIMI; k++)
    {
        AsseclaeEventus* e = &asseclae->eventus[k];

        si (!e->adest)
        {
            perge;
        }
        e->aetas  += dt;
        e->adest  = e->aetas < ASSECLAE_EVENTUS_VITA;
        si (e->genus == ASSECLAE_SANATIO)
        {
            constans PugnaAthleta* dux = &pugna->athletae[e->athleta];

            e->x = dux->x;
            e->y = dux->y;
            e->z = dux->z;
        }
    }
}

/* BOLETUS: nubes ceteros circa petitum tangit */
interior vacuum
_nubem_spargere (
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
     constans AsseclaeMores* mores,
                        i32  petitus,
                        f32  x,
                        f32  z)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* b = &pugna->creaturae[k];
                           f32  ad_x = b->x - x;
                           f32  ad_z = b->z - z;
                           f32  l    = _distantia(ad_x, ad_z);

        si (k == petitus || !_hostis(b) || l > mores->boleti_radius)
        {
            perge;
        }
        l = l > 0.01f ? l : 1.0f;
        (vacuum)pugna_creaturam_percutere(pugna, pugna_mores, k,
            mores->damnum, ad_x / l, ad_z / l, mores->impulsus);
    }
}

/* FLOS: dux laesus vitam unam recipit. VERUM: sanavit */
interior b32
_sanare (
                  Assecla* c,
                      i32  index,
    constans AsseclaeMores* mores,
                      s32  plena,
                    Pugna* pugna,
                      f32  dt)
{
    PugnaAthleta* dux = &pugna->athletae[index % pugna->athletarum];

    si (c->forma != ASSECLA_FLOS)
    {
        redde FALSUM;
    }
    c->sanatio = c->sanatio > dt ? c->sanatio - dt : 0.0f;
    si (   c->sanatio > 0.0f || dux->actus == PUGNA_IACET
        || dux->vita >= plena)
    {
        redde FALSUM;
    }
    dux->vita++;
    c->sanatio = mores->floris_mora;
    redde VERUM;
}

/* VERUM: percussit */
interior b32
_comitem_gradi (
                   Asseclae* asseclae,
                        i32  index,
     constans AsseclaeMores* mores,
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
                        f32  dt)
{
                  Assecla* c   = &asseclae->comites[index];
    constans PugnaAthleta* dux = _dux(pugna, index);
                      f32  a_duce;

    c->tempus  += dt;
    c->mora    = c->mora > dt ? c->mora - dt : 0.0f;
    si (c->actus == ASSECLA_REDIT)
    {
        si (_arcu_ferri(c, dux->x, dux->y, dux->z, REDITUS_TEMPUS,
            REDITUS_ALTUS))
        {
            _actum_ponere(c, ASSECLA_SEQUITUR);
        }
        redde FALSUM;
    }
    si (c->actus == ASSECLA_INSILIT)
    {
        constans PugnaCreatura* b     = &pugna->creaturae[c->meta];
               AsseclaeEventus* eventus;
                           b32  tulit = FALSUM;

        si (!_hostis(b))
        {
            _actum_ponere(c, ASSECLA_SEQUITUR);
            redde FALSUM;
        }
        si (_arcu_ferri(c, b->x, b->y, b->z, ARCUS_TEMPUS,
            ARCUS_ALTITUDO))
        {
            f32 x_petiti = b->x;
            f32 y_petiti = b->y;
            f32 z_petiti = b->z;

            tulit = pugna_creaturam_percutere(pugna, pugna_mores,
                c->meta, c->forma == ASSECLA_SPINA ? mores->damnum
                    * mores->spinae_damnum : mores->damnum, c->ante_x,
                c->ante_z, mores->impulsus);
            si (c->forma == ASSECLA_BOLETUS)
            {
                _nubem_spargere(pugna, pugna_mores, mores, c->meta,
                    x_petiti, z_petiti);
                eventus = _eventum_addere(asseclae, ASSECLAE_NUBES, c,
                    x_petiti, y_petiti, z_petiti);
                eventus->radius = mores->boleti_radius;
                _solum_metiri(eventus, pugna);
            }
            si (tulit)
            {
                (vacuum)_eventum_addere(asseclae, ASSECLAE_ICTUS, c,
                    x_petiti, y_petiti, z_petiti);
            }
            /* unde venit resilit: ibi certe stare potest */
            c->x     = c->ab_x;
            c->y     = c->ab_y;
            c->z     = c->ab_z;
            c->mora  = c->forma == ASSECLA_SPINA ? mores->mora
                * mores->spinae_mora : mores->mora;
            _actum_ponere(c, ASSECLA_SEQUITUR);
        }
        redde tulit;
    }
    a_duce = _distantia(dux->x - c->x, dux->z - c->z);
    si (   dux->in_solo && (a_duce > RELICTA
        || dux->y - c->y > LAPSUS
        || (c->haeret > HAESIT && a_duce > HAERENTIS)))
    {
        _actum_ponere(c, ASSECLA_REDIT);
        redde FALSUM;
    }
    c->meta = _proximus(pugna, c, dux, mores->conspectus);
    si (c->meta != PUGNA_NEMO)
    {
        constans PugnaCreatura* b = &pugna->creaturae[c->meta];

        si (   c->mora <= 0.0f
            && _distantia(b->x - c->x, b->z - c->z) < INSILIENDI
            && _via_patet(pugna, c, b))
        {
            _actum_ponere(c, ASSECLA_INSILIT);
            redde FALSUM;
        }
        _ambulare(c, pugna, b->x, b->z, INSILIENDI * 0.7f,
            mores->celeritas, dt);
        redde FALSUM;
    }
    _sequi(asseclae, index, mores, pugna, dt);
    redde FALSUM;
}

/* comites se non premunt */
interior vacuum
_separare (
         Asseclae* c,
    constans Pugna* pugna)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < c->numerus; j++)
    {
        per (k = j + I; k < c->numerus; k++)
        {
            Assecla* a = &c->comites[j];
            Assecla* b = &c->comites[k];
              f32  x = b->x - a->x;
              f32  z = b->z - a->z;
              f32  l = _distantia(x, z);

            si (   a->actus != ASSECLA_SEQUITUR
                || b->actus != ASSECLA_SEQUITUR || l > RADIUS * 2.0f)
            {
                perge;
            }
            si (l < 0.01f)
            {
                x  = k % II ? 1.0f : -1.0f;
                z  = 0.5f;
                l  = 1.0f;
            }
            (vacuum)pugna_corpus_movere(pugna, &b->x, &b->y, &b->z,
                RADIUS, ALTITUDO, x / l * 0.04f, 0.0f, z / l * 0.04f);
        }
    }
}

i32
asseclae_gradi (
                  Asseclae* asseclae,
    constans AsseclaeMores* mores,
                        i32  numerus,
      constans AsseclaForma* formae,
                        s32  plena,
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
                        f32  dt)
{
    PedisequiDux dux_loci;
    i32 ictus = ZEPHYRUM;
    i32 k;

    numerus = numerus > ASSECLAE_MAXIMUS ? ASSECLAE_MAXIMUS : numerus;
    per (k = asseclae->numerus; k < numerus; k++)
    {
                        Assecla* c   = &asseclae->comites[k];
        constans PugnaAthleta* dux = _dux(pugna, k);

        memset(c, ZEPHYRUM, magnitudo(*c));
        c->adest   = VERUM;
        c->x       = dux->x;
        c->y       = dux->y;
        c->z       = dux->z;
        c->ante_z  = 1.0f;
        c->meta    = PUGNA_NEMO;
        /* non omnes simul insiliunt */
        c->mora = mores->mora * (f32)(k % IV) * 0.25f;
        dux_loci = _ducem_monstrare(dux);
        {
            /* circa ducem nascuntur, non in puncto uno */
            f64 a = (f64)k * 2.3999632;
            f64 r = 0.45 + 0.28 * sqrt((f64)k);

            (vacuum)pugna_corpus_movere(pugna, &c->x, &c->y, &c->z,
                RADIUS, ALTITUDO, (f32)(sin(a) * r), 0.0f,
                (f32)(cos(a) * r));
        }
        pedisequi_incipere(&asseclae->grex[k], SEMEN, k, &dux_loci,
            c->x, c->z);
    }
    per (k = numerus; k < ASSECLAE_MAXIMUS; k++)
    {
        asseclae->comites[k].adest = FALSUM;
    }
    asseclae->numerus  = numerus;
    asseclae->sanati   = ZEPHYRUM;
    _eventus_curare(asseclae, pugna, dt);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Assecla* c     = &asseclae->comites[k];
             f32 ante_x = c->x;
             f32 ante_z = c->z;
             b32 volat  = c->actus != ASSECLA_SEQUITUR;

        dux_loci = _ducem_monstrare(_dux(pugna, k));
        pedisequi_sentire(&asseclae->grex[k], &dux_loci,
            mores->laxitas, dt);
        c->forma = formae ? formae[k] : ASSECLA_SIMPLEX;
        si (_sanare(c, k, mores, plena, pugna, dt))
        {
            i32 dux = k % pugna->athletarum;

            asseclae->sanati++;
            _eventum_addere(asseclae, ASSECLAE_SANATIO, c,
                pugna->athletae[dux].x, pugna->athletae[dux].y,
                pugna->athletae[dux].z)->athleta = dux;
        }
        si (_comitem_gradi(asseclae, k, mores, pugna, pugna_mores,
            dt))
        {
            ictus++;
        }
        pedisequi_renuntiare(&asseclae->grex[k], c->x, c->z, dt);
        si (volat)
        {
            /* arcus impetum non dat: aliter duce stante praetervolat et
             * iterum relicta redit, sine fine */
            asseclae->grex[k].vx = 0.0f;
            asseclae->grex[k].vz = 0.0f;
        }
        asseclae->grex[k].humi    = c->actus == ASSECLA_SEQUITUR;
        asseclae->grex[k].ante_x  = c->ante_x;
        asseclae->grex[k].ante_z  = c->ante_z;
        si (c->currit && dt > 0.0f)
        {
            /* pedes pro celeritate vera, intra modum */
            f32 u = _distantia(c->x - ante_x, c->z - ante_z) / dt
                / mores->celeritas * 1.25f;

            c->passus += dt * (u < 0.38f ? 0.38f : u > 1.35f ? 1.35f
                : u);
        }
    }
    _separare(asseclae, pugna);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        /* pulsus separationis celeritas non est */
        asseclae->grex[k].x = asseclae->comites[k].x;
        asseclae->grex[k].z = asseclae->comites[k].z;
    }
    redde ictus;
}

f32
asseclae_pars (
    constans Assecla* assecla)
{
    f32 u;

    si (assecla->actus == ASSECLA_SEQUITUR)
    {
        redde 0.0f;
    }
    u = assecla->tempus / (assecla->actus == ASSECLA_INSILIT
        ? ARCUS_TEMPUS : REDITUS_TEMPUS);
    redde u > 1.0f ? 1.0f : u;
}
