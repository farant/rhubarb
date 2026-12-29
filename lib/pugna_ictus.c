/* pugna_ictus.c - vide pugna_ictus.h */

#include "pugna_ictus.h"
#include "iactus.h"
#include <math.h>
#include <string.h>

#define V_(modus)          IACTUS_VEXILLUM(modus)

#define LONGIOR            0.9f
#define LATIOR             40.0f     /* gradus */
#define TOLLIT             9.0f
#define IMPRESSIO          0.7f

/* tertius ictus plenum facit */
#define ONUS               0.5f

#define FALCIS_CELERITAS   15.0f
#define FALCIS_VIA         7.0f
#define FALCIS_LATUS       0.75f     /* dimidium */
#define FALCIS_LONGA       1.35f     /* scala cum ictu longiore */
#define FALCIS_ALTUM       0.7f      /* supra solum */
#define FALCIS_IMPULSUS    4.0f
#define FALCIS_CORPUS      0.2f
#define CLIVUS             1.0f      /* altior gradus murus est */

#define GYRI               III
#define GYRI_TRAHIT        3.5f
#define GYRI_ADDITUM       0.8f      /* ultra ictum: ut trahat */

#define ANULI_RADIUS       5.0f
#define GLACIES_ANTE       1.5f
#define GLACIES_RADIUS     1.9f
#define IGNES              V
#define IGNIS_MORA         III
#define IGNIS_PASSUS       1.1f
#define IGNIS_RADIUS       0.75f
#define FUGAE_PASSUS       III
#define FUGAE_RADIUS       0.7f
#define FULMINIS_DISTANTIA 6.0f
#define TONITRUS_ADDITUM   1.5f
#define ALTITUDO           1.8f      /* supra et infra tangitur */

/* directiones octo: prorsum, dextrorsum */
hic_manens constans f32 ORBIS[VIII][II] = {
    { 1.0f, 0.0f }, { 0.70710678f, 0.70710678f }, { 0.0f, 1.0f },
    { -0.70710678f, 0.70710678f }, { -1.0f, 0.0f },
    { -0.70710678f, -0.70710678f }, { 0.0f, -1.0f },
    { 0.70710678f, -0.70710678f }
};


/* ==================================================
 * Instrumenta
 * ================================================== */

interior b32
_habet (
           i32 modi,
    IctusModus modus)
{
    redde (modi & V_(modus)) != ZEPHYRUM;
}

interior b32
_tangi_potest (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR && c->motus != PUGNA_NASCITUR;
}

interior b32
_in_serie (
    constans i32* vexilla,
             i32  index)
{
    redde (vexilla[index / XXXII] >> (index % XXXII)) & I;
}

interior vacuum
_notare (
    i32* vexilla,
    i32  index)
{
    vexilla[index / XXXII] |= (i32)I << (index % XXXII);
}

interior vacuum
_nuntiare (
                PugnaIctus* i,
    PugnaIctusEventusGenus  genus,
                       i32  lusor,
                       f32  x,
                       f32  y,
                       f32  z)
{
    PugnaIctusEventus* e;

    si (i->eventuum >= PUGNA_ICTUS_EVENTUS)
    {
        redde;
    }
    e         = &i->eventus[i->eventuum++];
    e->genus  = genus;
    e->lusor  = lusor;
    e->x      = x;
    e->y      = y;
    e->z      = z;
}

/* distantia plana et directio a (@x, @z); longe supra aut infra: FALSUM */
interior b32
_prope (
    constans PugnaCreatura* c,
                       f32  x,
                       f32  y,
                       f32  z,
                       f32  radius,
                       f32* ad_x,
                       f32* ad_z)
{
    f32 l;

    *ad_x = c->x - x;
    *ad_z = c->z - z;
    l     = (f32)sqrt((f64)(*ad_x * *ad_x + *ad_z * *ad_z));
    si (   l >= radius + 0.45f * c->scala
        || c->y - y > ALTITUDO || y - c->y > ALTITUDO + c->scala)
    {
        redde FALSUM;
    }
    si (l < 0.001f)
    {
        *ad_x = 0.0f;
        *ad_z = 1.0f;
        redde VERUM;
    }
    *ad_x /= l;
    *ad_z /= l;
    redde VERUM;
}

/* elementa trium ramorum quos lusor habet */
interior vacuum
_elementa_ferre (
    PugnaElementa* e,
   constans Pugna* pugna,
              i32  modi,
              i32  index)
{
    hic_manens constans IctusModus RAMI[PUGNA_ELEMENTA_GENERA] = {
        ICTUS_FRIGIDUS, ICTUS_IGNEUS, ICTUS_FULGENS
    };
    i32 k;

    si (!e)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_ELEMENTA_GENERA; k++)
    {
        si (_habet(modi, RAMI[k]))
        {
            (vacuum)pugna_elementa_tangere(e, pugna, (PugnaElementum)k,
                index, ONUS);
        }
    }
}

/* FALSUM: nullum solum subest */
interior b32
_solum (
    constans Pugna* pugna,
               f32  x,
               f32  z,
               f32* y)
{
    *y = 0.0f;
    redde !pugna->terra || pugna->terra->solum(pugna->terra->contextus,
        x, z, y);
}


/* ==================================================
 * Totum
 * ================================================== */

vacuum
pugna_ictus_incipere (
    PugnaIctus* ictus)
{
    memset(ictus, ZEPHYRUM, magnitudo(*ictus));
}

vacuum
pugna_ictus_purgare (
    PugnaIctus* ictus)
{
    i32 modi[PUGNA_ATHLETAE];
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        modi[k] = ictus->lusores[k].modi;
    }
    pugna_ictus_incipere(ictus);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        ictus->lusores[k].modi = modi[k];
    }
}

vacuum
pugna_ictus_ante (
    constans PugnaIctus* ictus,
                  Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        PugnaAthleta* a     = &pugna->athletae[k];
                 i32  modi  = ictus->lusores[k].modi;

        a->ictus_longior    = _habet(modi, ICTUS_PORRIGE) ? LONGIOR
            : 0.0f;
        a->ictus_latior     = _habet(modi, ICTUS_PANDE) ? LATIOR : 0.0f;
        a->finis_circumit   = _habet(modi, ICTUS_ORBIS);
        a->ictus_additi     = (_habet(modi, ICTUS_ADDE) ? I : ZEPHYRUM)
            + (_habet(modi, ICTUS_CREBER) ? II : ZEPHYRUM);
        a->catena_perpetua  = _habet(modi, ICTUS_PERPETUUS);
        a->finis_tollit     = _habet(modi, ICTUS_TOLLE) ? TOLLIT : 0.0f;
        a->finis_quatit     = _habet(modi, ICTUS_TREMOR);
        a->impressio_aucta  = _habet(modi, ICTUS_QUATE) ? IMPRESSIO
            : 0.0f;
    }
}


/* ==================================================
 * Falces
 * ================================================== */

interior vacuum
_falcem_mittere (
               PugnaIctus* i,
    constans PugnaAthleta* a,
                      i32  lusor,
                      f32  ante_x,
                      f32  ante_z)
{
    PugnaIctusFalx* f      = NIHIL;
               i32  modi   = i->lusores[lusor].modi;
               i32  k;

    per (k = ZEPHYRUM; k < PUGNA_ICTUS_FALCES && !f; k++)
    {
        si (!i->falces[k].adest)
        {
            f = &i->falces[k];
        }
    }
    si (!f)
    {
        redde;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->adest    = VERUM;
    f->lusor    = lusor;
    f->scala    = _habet(modi, ICTUS_PORRIGE) ? FALCIS_LONGA : 1.0f;
    f->x        = a->x + ante_x * 0.7f;
    f->y        = a->y + FALCIS_ALTUM;
    f->z        = a->z + ante_z * 0.7f;
    f->prior_x  = f->x;
    f->prior_y  = f->y;
    f->prior_z  = f->z;
    f->ante_x   = ante_x;
    f->ante_z   = ante_z;
    f->restat   = FALCIS_VIA * f->scala;
    f->modi     = modi;
    /* quas ictus ipse iam percussit falx praeterit */
    f->tactae[ZEPHYRUM]  = a->percussae[ZEPHYRUM];
    f->tactae[I]         = a->percussae[I];
    _nuntiare(i, PUGNA_ICTUS_EVENTUS_FALX, lusor, f->x, f->y, f->z);
}

/* FALSUM: murus viam claudit. Hiatum transvolat */
interior b32
_falcem_movere (
    constans Pugna* pugna,
    PugnaIctusFalx* f,
               f32  dt)
{
    f32 motus_x  = f->ante_x * FALCIS_CELERITAS * dt;
    f32 motus_z  = f->ante_z * FALCIS_CELERITAS * dt;
    f32 x        = f->x;
    f32 y        = f->y;
    f32 z        = f->z;
    f32 solum;

    f->prior_x = f->x;
    f->prior_y = f->y;
    f->prior_z = f->z;
    si (pugna->terra)
    {
        (vacuum)pugna->terra->movere(pugna->terra->contextus, VERUM, &x,
            &y, &z, FALCIS_CORPUS, FALCIS_CORPUS, motus_x, 0.0f,
            motus_z);
    }
    alioquin
    {
        (vacuum)pugna_corpus_movere(pugna, &x, &y, &z, FALCIS_CORPUS,
            FALCIS_CORPUS, motus_x, 0.0f, motus_z);
    }
    f->restat -= FALCIS_CELERITAS * dt;
    si ((x - f->x) * f->ante_x + (z - f->z) * f->ante_z
        < FALCIS_CELERITAS * dt * 0.5f)
    {
        redde FALSUM;
    }
    f->x = x;
    f->z = z;
    si (_solum(pugna, x, z, &solum))
    {
        si (solum > f->y - FALCIS_ALTUM + CLIVUS)
        {
            redde FALSUM;
        }
        /* solum paulum descendens sequitur, praeceps non */
        si (solum > f->y - FALCIS_ALTUM - CLIVUS)
        {
            f->y = solum + FALCIS_ALTUM;
        }
    }
    redde VERUM;
}

interior vacuum
_falces_gradi (
             PugnaIctus* i,
                  Pugna* pugna,
    constans PugnaMores* mores,
          PugnaElementa* elementa,
                    f32  dt)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < PUGNA_ICTUS_FALCES; k++)
    {
        PugnaIctusFalx* f = &i->falces[k];

        si (!f->adest)
        {
            perge;
        }
        si (!_falcem_movere(pugna, f, dt))
        {
            _nuntiare(i, PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR, f->lusor,
                f->x, f->y, f->z);
            f->adest = FALSUM;
            perge;
        }
        per (j = ZEPHYRUM; j < PUGNA_CREATURAE; j++)
        {
            constans PugnaCreatura* c = &pugna->creaturae[j];
                               f32  ad_x;
                               f32  ad_z;

            si (   _in_serie(f->tactae, j) || !_tangi_potest(c)
                || !_prope(c, f->x, f->y - FALCIS_ALTUM, f->z,
                    FALCIS_LATUS * f->scala, &ad_x, &ad_z))
            {
                perge;
            }
            _notare(f->tactae, j);
            _elementa_ferre(elementa, pugna, f->modi, j);
            _nuntiare(i, PUGNA_ICTUS_EVENTUS_FALX_SECAT, f->lusor, c->x,
                f->y, c->z);
            (vacuum)pugna_creaturam_percutere(pugna, mores, j, I,
                f->ante_x, f->ante_z, FALCIS_IMPULSUS);
        }
        si (f->restat <= 0.0f)
        {
            f->adest = FALSUM;
        }
    }
}


/* ==================================================
 * Quod ictus ultimus relinquit
 * ================================================== */

interior vacuum
_turbinem_gradi (
             PugnaIctus* i,
                  Pugna* pugna,
    constans PugnaMores* mores,
          PugnaElementa* elementa,
                    i32  lusor,
                    f32  dt)
{
           PugnaIctusLusor* l = &i->lusores[lusor];
     constans PugnaAthleta* a = &pugna->athletae[lusor];
                       f32  longe;
                       i32  k;

    si (l->gyri == ZEPHYRUM)
    {
        redde;
    }
    si (   a->actus == PUGNA_LAESUS || a->actus == PUGNA_IACET
        || a->actus == PUGNA_FUGIT)
    {
        l->gyri = ZEPHYRUM;
        redde;
    }
    l->gyri_tempus += dt;
    si (l->gyri_tempus < PUGNA_ICTUS_GYRI_TEMPUS)
    {
        redde;
    }
    l->gyri_tempus -= PUGNA_ICTUS_GYRI_TEMPUS;
    l->gyri--;
    longe = mores->ictus[PUGNA_ICTUUM - I].distantia + a->portata
        + a->ictus_longior + GYRI_ADDITUM;
    _nuntiare(i, PUGNA_ICTUS_EVENTUS_GYRUS, lusor, a->x, a->y, a->z);
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  ad_x;
                           f32  ad_z;

        si (   _tangi_potest(c)
            && _prope(c, a->x, a->y, a->z, longe, &ad_x, &ad_z))
        {
            _elementa_ferre(elementa, pugna, l->modi, k);
            (vacuum)pugna_creaturam_percutere(pugna, mores, k, I, -ad_x,
                -ad_z, GYRI_TRAHIT);
        }
    }
}

f32
pugna_ictus_anuli_radius (
    constans PugnaIctusLusor* lusor)
{
    redde lusor->anulus ? ANULI_RADIUS * lusor->anuli_tempus
        / PUGNA_ICTUS_ANULI_TEMPUS : 0.0f;
}

interior vacuum
_anulum_gradi (
    PugnaIctusLusor* l,
     constans Pugna* pugna,
      PugnaElementa* elementa,
                f32  dt)
{
    f32 radius;
    i32 k;

    si (!l->anulus)
    {
        redde;
    }
    l->anuli_tempus += dt;
    si (l->anuli_tempus > PUGNA_ICTUS_ANULI_TEMPUS)
    {
        l->anulus = FALSUM;
        redde;
    }
    radius = pugna_ictus_anuli_radius(l);
    per (k = ZEPHYRUM; elementa && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  ad_x;
                           f32  ad_z;

        si (   !_in_serie(l->anulo_tactae, k) && _tangi_potest(c)
            && _prope(c, l->anulus_x, l->anulus_y, l->anulus_z, radius,
                &ad_x, &ad_z))
        {
            _notare(l->anulo_tactae, k);
            (vacuum)pugna_elementa_tangere(elementa, pugna,
                PUGNA_ELEMENTUM_FRIGUS, k, 1.0f);
        }
    }
}

interior vacuum
_ignes_gradi (
    PugnaIctusLusor* l,
     constans Pugna* pugna,
      PugnaElementa* elementa)
{
    f32 y;

    si (l->ignes == ZEPHYRUM)
    {
        redde;
    }
    si (l->ignis_mora > ZEPHYRUM)
    {
        l->ignis_mora--;
        redde;
    }
    l->ignis_mora = IGNIS_MORA;
    l->ignes--;
    l->ignis_x += l->ignis_ante_x * IGNIS_PASSUS;
    l->ignis_z += l->ignis_ante_z * IGNIS_PASSUS;
    si (elementa && _solum(pugna, l->ignis_x, l->ignis_z, &y))
    {
        pugna_elementa_maculam_ponere(elementa, pugna,
            PUGNA_ELEMENTUM_IGNIS, l->ignis_x, y, l->ignis_z,
            IGNIS_RADIUS);
    }
}

/* in omnes percussos; nemine percusso in proximum */
interior vacuum
_fulmen_vocare (
             constans Pugna* pugna,
              PugnaElementa* elementa,
      constans PugnaAthleta* a)
{
    f32 minima   = FULMINIS_DISTANTIA * FULMINIS_DISTANTIA;
    i32 proxima  = PUGNA_NEMO;
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c    = &pugna->creaturae[k];
                           f32  d_x  = c->x - a->x;
                           f32  d_z  = c->z - a->z;
                           f32  q    = d_x * d_x + d_z * d_z;

        si (_in_serie(a->percussae, k))
        {
            (vacuum)pugna_elementa_tangere(elementa, pugna,
                PUGNA_ELEMENTUM_FULMEN, k, 1.0f);
        }
        si (_tangi_potest(c) && q < minima)
        {
            minima   = q;
            proxima  = k;
        }
    }
    si (!a->percussae[ZEPHYRUM] && !a->percussae[I])
    {
        (vacuum)pugna_elementa_tangere(elementa, pugna,
            PUGNA_ELEMENTUM_FULMEN, proxima, 1.0f);
    }
}

interior vacuum
_finem_curare (
             PugnaIctus* i,
         constans Pugna* pugna,
          PugnaElementa* elementa,
                    i32  lusor)
{
          PugnaIctusLusor* l = &i->lusores[lusor];
    constans PugnaAthleta* a = &pugna->athletae[lusor];
                      f32  y;

    si (_habet(l->modi, ICTUS_TURBO))
    {
        l->gyri         = GYRI;
        l->gyri_tempus  = 0.0f;
    }
    si (_habet(l->modi, ICTUS_ANULUS))
    {
        l->anulus                  = VERUM;
        l->anuli_tempus            = 0.0f;
        l->anulus_x                = a->x;
        l->anulus_y                = a->y;
        l->anulus_z                = a->z;
        l->anulo_tactae[ZEPHYRUM]  = ZEPHYRUM;
        l->anulo_tactae[I]         = ZEPHYRUM;
        _nuntiare(i, PUGNA_ICTUS_EVENTUS_ANULUS, lusor, a->x, a->y,
            a->z);
    }
    si (_habet(l->modi, ICTUS_VIA_IGNIS))
    {
        l->ignes         = IGNES;
        l->ignis_mora    = ZEPHYRUM;
        l->ignis_x       = a->x;
        l->ignis_z       = a->z;
        l->ignis_ante_x  = a->ante_x;
        l->ignis_ante_z  = a->ante_z;
    }
    si (!elementa)
    {
        redde;
    }
    si (   _habet(l->modi, ICTUS_GLACIES) && _solum(pugna,
        a->x + a->ante_x * GLACIES_ANTE,
        a->z + a->ante_z * GLACIES_ANTE, &y))
    {
        pugna_elementa_maculam_ponere(elementa, pugna,
            PUGNA_ELEMENTUM_FRIGUS, a->x + a->ante_x * GLACIES_ANTE, y,
            a->z + a->ante_z * GLACIES_ANTE, GLACIES_RADIUS);
    }
    si (_habet(l->modi, ICTUS_FULMEN))
    {
        _fulmen_vocare(pugna, elementa, a);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_falces_ictus (
               PugnaIctus* i,
    constans PugnaAthleta* a,
                      i32  lusor)
{
    i32 modi    = i->lusores[lusor].modi;
    b32 finis   = pugna_ictus_ultimus(a);
    i32 numerus = finis && _habet(modi, ICTUS_ORBIS) ? VIII : I;
    i32 k;

    si (!_habet(modi, finis ? ICTUS_FALX : ICTUS_FALCES))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 c = ORBIS[k][ZEPHYRUM];
        f32 s = ORBIS[k][I];

        _falcem_mittere(i, a, lusor, a->ante_x * c - a->ante_z * s,
            a->ante_z * c + a->ante_x * s);
    }
}

interior vacuum
_tonitrum_vocare (
             PugnaIctus* i,
         constans Pugna* pugna,
    constans PugnaMores* mores,
          PugnaElementa* elementa,
                    i32  lusor)
{
    constans PugnaAthleta* a      = &pugna->athletae[lusor];
                      f32  longe  = pugna_impressionis_distantia(mores,
                          a) + TONITRUS_ADDITUM;
                      i32 k;

    _nuntiare(i, PUGNA_ICTUS_EVENTUS_TONITRUS, lusor, a->x, a->y, a->z);
    per (k = ZEPHYRUM; elementa && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  ad_x;
                           f32  ad_z;

        si (   _tangi_potest(c)
            && _prope(c, a->x, a->y, a->z, longe, &ad_x, &ad_z))
        {
            (vacuum)pugna_elementa_tangere(elementa, pugna,
                PUGNA_ELEMENTUM_FULMEN, k, 1.0f);
        }
    }
}

/* impressiones suae: tonitrus, et quod pictor de solo quasso scit */
interior vacuum
_impressiones_curare (
             PugnaIctus* i,
         constans Pugna* pugna,
    constans PugnaMores* mores,
          PugnaElementa* elementa,
                    i32  lusor,
                    f32  dt)
{
          PugnaIctusLusor* l = &i->lusores[lusor];
    constans PugnaAthleta* a = &pugna->athletae[lusor];
                      i32  k;

    si (l->concussio)
    {
        l->concussionis_tempus += dt;
        l->concussio = l->concussionis_tempus < PUGNA_ICTUS_CONCUSSIO;
    }
    per (k = ZEPHYRUM; l->modi && k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e    = &pugna->eventus[k];
                          f32  d_x  = e->x - a->x;
                          f32  d_z  = e->z - a->z;

        /* porta quoque IMPRIMIT dat, sed alibi */
        si (   e->genus != PUGNA_EVENTUS_IMPRIMIT || e->index != lusor
            || d_x * d_x + d_z * d_z > 1.0f)
        {
            perge;
        }
        si (   _habet(l->modi, ICTUS_QUATE)
            || _habet(l->modi, ICTUS_TREMOR))
        {
            l->concussio            = VERUM;
            l->concussionis_tempus  = 0.0f;
            l->concussionis_radius  = pugna_impressionis_distantia(
                mores, a);
            l->concussio_x          = a->x;
            l->concussio_y          = a->y;
            l->concussio_z          = a->z;
        }
        si (_habet(l->modi, ICTUS_TONITRUS))
        {
            _tonitrum_vocare(i, pugna, mores, elementa, lusor);
        }
    }
}

interior vacuum
_lusorem_gradi (
             PugnaIctus* i,
                  Pugna* pugna,
    constans PugnaMores* mores,
          PugnaElementa* elementa,
                    i32  lusor,
                    f32  dt)
{
          PugnaIctusLusor* l = &i->lusores[lusor];
    constans PugnaAthleta* a = &pugna->athletae[lusor];
                      b32  percussit = a->actus == PUGNA_FERIT
                          && a->percussit;
                      f32  y;
                      i32  k;

    _turbinem_gradi(i, pugna, mores, elementa, lusor, dt);
    per (k = ZEPHYRUM; l->modi && k < PUGNA_CREATURAE; k++)
    {
        si (_in_serie(a->percussae, k))
        {
            _elementa_ferre(elementa, pugna, l->modi, k);
        }
    }
    si (   l->modi && percussit
        && !(l->percussit && l->ordo == a->ictus_ordo))
    {
        _falces_ictus(i, a, lusor);
        si (pugna_ictus_ultimus(a))
        {
            _finem_curare(i, pugna, elementa, lusor);
        }
    }
    l->percussit  = percussit;
    l->ordo       = a->ictus_ordo;
    _impressiones_curare(i, pugna, mores, elementa, lusor, dt);
    si (a->actus == PUGNA_FERIT)
    {
        l->vibrat  = a->tempus - mores->ictus[a->ictus].tempus;
        l->longe   = pugna_ictus_distantia(mores, a);
    }
    si (a->actus == PUGNA_FUGIT && _habet(l->modi, ICTUS_FUGA_IGNEA))
    {
        si (   elementa && l->fugae_gradus % FUGAE_PASSUS == ZEPHYRUM
            && _solum(pugna, a->x, a->z, &y))
        {
            pugna_elementa_maculam_ponere(elementa, pugna,
                PUGNA_ELEMENTUM_IGNIS, a->x, y, a->z, FUGAE_RADIUS);
        }
        l->fugae_gradus++;
    }
    alioquin
    {
        l->fugae_gradus = ZEPHYRUM;
    }
    _anulum_gradi(l, pugna, elementa, dt);
    _ignes_gradi(l, pugna, elementa);
}

vacuum
pugna_ictus_gradi (
              PugnaIctus* ictus,
                   Pugna* pugna,
     constans PugnaMores* mores,
           PugnaElementa* elementa,
                     f32  dt)
{
    i32 k;

    ictus->eventuum = ZEPHYRUM;
    /* quae iam volant ante novas: nova hoc gradu in manu est */
    _falces_gradi(ictus, pugna, mores, elementa, dt);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        _lusorem_gradi(ictus, pugna, mores, elementa, k, dt);
    }
}

b32
pugna_ictus_vivit (
    constans PugnaIctus* ictus)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        si (   ictus->lusores[k].gyri || ictus->lusores[k].anulus
            || ictus->lusores[k].ignes || ictus->lusores[k].concussio)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_ICTUS_FALCES; k++)
    {
        si (ictus->falces[k].adest)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}
