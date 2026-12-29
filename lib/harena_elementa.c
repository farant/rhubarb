/* harena_elementa.c - vide harena_elementa.h */

#include "harena_elementa.h"
#include "explosio.h"
#include <stddef.h>
#include <string.h>

#define DOLII_ONUS   1.6f      /* in medio; ora radii parum tangit */
#define DOLII_MACULA 0.85f     /* pars radii */
#define IACTUS_ALTUM 1.2f      /* altius rupta solum non attingit */

/* pars areae iactus quam macula tenet */
hic_manens constans f32 IACTUS_MACULAE[PUGNA_ELEMENTA_GENERA] = {
    1.3f, 1.0f, 1.0f
};

hic_manens constans ConstitutioMos MORES[] = {
    { "elementa.dolia", CONSTITUTIO_VERITAS,
      offsetof(HarenaElementaMores, dolia), NIHIL, NIHIL, NIHIL,
      "Frost: every barrel is a frost barrel" },
    { "elementa.dolii_damnum", CONSTITUTIO_NUMERUS,
      offsetof(HarenaElementaMores, dolii_damnum), "0", "10", "1",
      "Frost: damage of a frost barrel's blast" }
};

HarenaElementaMores
harena_elementa_mores_ordinarii (vacuum)
{
    HarenaElementaMores m;

    m.dolia         = FALSUM;
    m.dolii_damnum  = ZEPHYRUM;
    redde m;
}

b32
harena_elementa_mores_instituere (
            Constitutio* tabula,
    HarenaElementaMores* mores,
       ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "elementa", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
harena_elementa_incipere (
    HarenaElementa* elementa)
{
    memset(elementa, ZEPHYRUM, magnitudo(*elementa));
}

HypogeumMores
harena_elementa_incolae (
    constans HarenaElementaMores* mores,
          constans HypogeumMores* incolarum)
{
    HypogeumMores m = *incolarum;

    si (mores && mores->dolia)
    {
        m.dolii_damnum = mores->dolii_damnum;
    }
    redde m;
}

interior vacuum
_frigus_fundere (
             HarenaElementa* elementa,
    constans HarenaHypogeum* h,
                      Pugna* pugna,
                        f32  x,
                        f32  z,
                        f32  radius)
{
    ExplosioTactus tacti[EXPLOSIO_TACTI];
               i32 numerus = explosio_tangere(pugna, x, 0.0f, z, radius,
                   1.0f, tacti);
               i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans ExplosioTactus* t = &tacti[k];

        si (   !t->athleta && harena_hypogeum_linea_patet(h, x, z,
            pugna->creaturae[t->index].x,
            pugna->creaturae[t->index].z))
        {
            (vacuum)pugna_elementa_tangere(&elementa->leges, pugna,
                PUGNA_ELEMENTUM_FRIGUS, t->index, t->vis * DOLII_ONUS);
        }
    }
    pugna_elementa_maculam_ponere(&elementa->leges, pugna,
        PUGNA_ELEMENTUM_FRIGUS, x, 0.0f, z, radius * DOLII_MACULA);
}

interior vacuum
_iactus_curare (
     HarenaElementa* elementa,
  constans Missilia* m,
     constans Pugna* pugna)
{
    i32 k;
    i32 genus;

    per (k = ZEPHYRUM; k < m->tactorum; k++)
    {
        per (genus = ZEPHYRUM; genus < PUGNA_ELEMENTA_GENERA; genus++)
        {
            (vacuum)pugna_elementa_tangere(&elementa->leges, pugna,
                (PugnaElementum)genus, m->tacti[k].index,
                m->tacti[k].forma.campi[IACTUS_ONUS_FRIGORIS + genus]);
        }
    }
    per (k = ZEPHYRUM; k < m->eventuum; k++)
    {
        constans MissiliaEventus* v      = &m->eventus[k];
                             f32  solum  = 0.0f;

        si (   v->genus != MISSILIA_EVENTUS_RUMPITUR
            || (pugna->terra && !pugna->terra->solum(
                pugna->terra->contextus, v->x, v->z, &solum))
            || v->y - solum > IACTUS_ALTUM)
        {
            perge;
        }
        per (genus = ZEPHYRUM; genus < PUGNA_ELEMENTA_GENERA; genus++)
        {
            si (v->forma.campi[IACTUS_ONUS_FRIGORIS + genus] > 0.0f)
            {
                pugna_elementa_maculam_ponere(&elementa->leges, pugna,
                    (PugnaElementum)genus, v->x, solum, v->z,
                    v->vis * IACTUS_MACULAE[genus]);
            }
        }
    }
}

vacuum
harena_elementa_gradi (
                  HarenaElementa* elementa,
    constans HarenaElementaMores* mores,
         constans HarenaHypogeum* h,
               constans Missilia* missilia,
                           Pugna* pugna,
             constans PugnaMores* pugnae,
                             f32  dt)
{
    i32 k;

    pugna_elementa_eventus_vacare(&elementa->leges);
    elementa->dolia = mores->dolia;
    elementa->passus++;
    per (k = ZEPHYRUM; mores->dolia && k < pugna->eventuum; k++)
    {
        si (pugna->eventus[k].genus == PUGNA_EVENTUS_EXPLODIT)
        {
            _frigus_fundere(elementa, h, pugna, pugna->eventus[k].x,
                pugna->eventus[k].z, pugna->eventus[k].vis);
        }
    }
    si (missilia)
    {
        _iactus_curare(elementa, missilia, pugna);
    }
    pugna_elementa_gradi(&elementa->leges, pugna, pugnae, dt);
}
