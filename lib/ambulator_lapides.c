/* ambulator_lapides.c - vide ambulator_lapides.h */

#include "ambulator_lapides.h"
#include "oppidum_statua.h"
#include <math.h>
#include <string.h>

#define ALVEUS   ((memoriae_index)DXII * MXXIV)

nomen structura {
           constans Oppidum* oppidum;
    constans OppidumMateria* materia;
     constans TexturaGenita* rupes;
                        s32  index;
} Ingressus;

nomen structura {
                Statua* statua;
    StereometriaMatrix* matrices;
         StatuaSphaera* sphaerae;
} Exitus;

interior vacuum*
_crustam_facere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* i = (constans Ingressus*)ingressus;
                Exitus* e = (Exitus*)piscina_conari_allocare(piscina,
                    magnitudo(Exitus));

    (vacuum)contextus;
    si (!e)
    {
        redde NIHIL;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->statua = oppidum_lapides_struere(piscina, i->oppidum, i->materia,
        i->rupes, i->index);
    si (!e->statua)
    {
        redde NIHIL;
    }
    e->sphaerae  = statua_sphaerae_partium(e->statua, piscina);
    e->matrices  = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        ((memoriae_index)e->statua->nodorum + I)
            * magnitudo(StereometriaMatrix));
    si (!e->matrices || !e->sphaerae)
    {
        redde NIHIL;
    }
    statua_positura(e->statua, -I, 0.0f, e->matrices);
    redde e;
}

b32
ambulator_lapides_initiare (
             AmbulatorLapides* a,
                      Piscina* piscina,
    constans AmbulatorOppidum* oppidum,
                          f32  limes)
{
    constans Oppidum* o;
                 s32  k;
                 s32  j;

    si (!a)
    {
        redde FALSUM;
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    si (!piscina || !oppidum || !oppidum->locus)
    {
        redde FALSUM;
    }
    o         = oppidum->locus->oppidum;
    a->domus  = (AmbulatorLapidesDomus*)piscina_allocare(piscina,
        ((memoriae_index)o->aedificiorum + I)
            * magnitudo(AmbulatorLapidesDomus));
    si (!a->domus)
    {
        redde FALSUM;
    }
    memset(a->domus, ZEPHYRUM, ((memoriae_index)o->aedificiorum + I)
        * magnitudo(AmbulatorLapidesDomus));
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* q = &o->aedificia[k];
             AmbulatorLapidesDomus* d = &a->domus[k];
                StereometriaVector  medium;
                               f32  x = 0.0f;
                               f32  z = 0.0f;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            x += (f32)q->x[j] * 0.25f / (f32)OPPIDUM_UNITAS;
            z += (f32)q->z[j] * 0.25f / (f32)OPPIDUM_UNITAS;
        }
        per (j = ZEPHYRUM; j < IV; j++)
        {
            f32 d_x  = (f32)q->x[j] / (f32)OPPIDUM_UNITAS - x;
            f32 d_z  = (f32)q->z[j] / (f32)OPPIDUM_UNITAS - z;
            f32 r    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

            d->radius = r > d->radius ? r : d->radius;
        }
        medium = oppidum_loci_in_mundum(oppidum->locus,
            stereometria_vector(x, (f32)(q->limen_inferum + q->cornix)
                * 0.5f / (f32)OPPIDUM_UNITAS, z));
        d->x = medium.x;
        d->y = medium.y;
        d->z = medium.z;
        d->status  = q->genus == OPPIDUM_DOMUS ? AMBULATOR_LAPIDES_NULLI
            : AMBULATOR_LAPIDES_NEGATI;
    }
    a->oppidum  = oppidum;
    a->numerus  = (i32)o->aedificiorum;
    a->limes    = limes;
    redde VERUM;
}

interior vacuum
_reddere (
         AmbulatorLapides* a,
    AmbulatorLapidesDomus* d)
{
    si (d->piscina)
    {
        si (a->oppidum->dimissio)
        {
            a->oppidum->dimissio(a->oppidum->contextus,
                d->locata.statua);
        }
        piscina_destruere(d->piscina);
        d->piscina  = NIHIL;
        d->status   = AMBULATOR_LAPIDES_NULLI;
    }
    d->prope = FALSUM;
}

interior vacuum
_metere (
    AmbulatorLapides* a,
            Opifices* opifices)
{
    AmbulatorLapidesDomus* d        = &a->domus[a->petita];
                   vacuum* exitus   = NIHIL;
                  Piscina* piscina  = NIHIL;

    si (!a->tessera || !opifices_metere(opifices, a->tessera, &exitus,
        &piscina))
    {
        redde;
    }
    a->tessera = ZEPHYRUM;
    si (!exitus)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        d->status = AMBULATOR_LAPIDES_NEGATI;
        redde;
    }
    {
        constans Exitus* e = (constans Exitus*)exitus;

        memset(&d->locata, ZEPHYRUM, magnitudo(d->locata));
        d->locata.statua    = e->statua;
        d->locata.matrices  = e->matrices;
        d->locata.sphaerae  = e->sphaerae;
        d->locata.locatio   = oppidum_loci_matrix(a->oppidum->locus);
        d->piscina          = piscina;
        d->status           = AMBULATOR_LAPIDES_FACTI;
        a->factae++;
    }
}

interior vacuum
_petere (
    AmbulatorLapides* a,
            Opifices* opifices,
                 i32  k)
{
    Ingressus i;

    memset(&i, ZEPHYRUM, magnitudo(i));
    i.oppidum  = a->oppidum->locus->oppidum;
    i.materia  = a->oppidum->materia;
    i.rupes    = a->oppidum->rupes;
    i.index    = (s32)k;
    a->tessera  = opifices_mittere(opifices, _crustam_facere, &i,
        magnitudo(i), ALVEUS);
    si (a->tessera)
    {
        a->petita           = k;
        a->domus[k].status  = AMBULATOR_LAPIDES_PETITI;
    }
}

vacuum
ambulator_lapides_curare (
      AmbulatorLapides* a,
              Opifices* opifices,
         StatuaPictrix* sp,
    StereometriaVector  oculus)
{
    f32 minima   = 0.0f;
    s32 proxima  = -I;
    b32 tradita  = FALSUM;
    b32 adest;
    i32 k;

    si (!a || !a->domus || a->limes <= 0.0f || !opifices || !sp)
    {
        redde;
    }
    _metere(a, opifices);
    adest     = ambulator_oppidum_adest(a->oppidum);
    a->visae  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        AmbulatorLapidesDomus* d = &a->domus[k];
                          f32  x = oculus.x - d->x;
                          f32  y = oculus.y - d->y;
                          f32  z = oculus.z - d->z;
                          f32  via;

        si (   d->status == AMBULATOR_LAPIDES_NEGATI
            || d->status == AMBULATOR_LAPIDES_PETITI)
        {
            perge;
        }
        via = (f32)sqrt((f64)(x * x + y * y + z * z)) - d->radius;
        si (!adest || via > a->limes + AMBULATOR_LAPIDES_ABEST)
        {
            _reddere(a, d);
            perge;
        }
        si (   d->status == AMBULATOR_LAPIDES_NULLI
            && via < a->limes + AMBULATOR_LAPIDES_PRAEPARATIO
            && (proxima < ZEPHYRUM || via < minima))
        {
            proxima  = (s32)k;
            minima   = via;
        }
        si (d->status == AMBULATOR_LAPIDES_FACTI && !tradita)
        {
            tradita = VERUM;
            si (   !statua_pictrix_texturam_praesumere(sp,
                       d->locata.statua)
                && statua_pictrix_parare(sp, d->locata.statua))
            {
                d->status = AMBULATOR_LAPIDES_PARATI;
            }
        }
        d->prope = d->status == AMBULATOR_LAPIDES_PARATI
            && via < a->limes + (d->prope ? AMBULATOR_LAPIDES_EXITUS
                : 0.0f);
        a->visae += d->prope ? I : ZEPHYRUM;
    }
    si (proxima >= ZEPHYRUM && !a->tessera)
    {
        _petere(a, opifices, (i32)proxima);
    }
}

vacuum
ambulator_lapides_locare (
    AmbulatorLapides* a,
       StatuaLocatae* index)
{
    i32 k;

    si (!a || !index || a->visae == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        si (a->domus[k].prope)
        {
            (vacuum)statua_locatae_seriem_addere(index,
                &a->domus[k].locata, I);
        }
    }
}

vacuum
ambulator_lapides_finire (
    AmbulatorLapides* a,
            Opifices* opifices)
{
    i32 k;

    si (!a)
    {
        redde;
    }
    si (a->tessera && opifices)
    {
        opifices_abicere(opifices, a->tessera);
    }
    per (k = ZEPHYRUM; a->domus && k < a->numerus; k++)
    {
        si (a->domus[k].piscina)
        {
            piscina_destruere(a->domus[k].piscina);
        }
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
}
