/* saltator_via.c - vide saltator_via.h */

#include "saltator_via.h"
#include "saltator_ludus.h"
#include <string.h>

#define STATUS_MAXIMI    200000u
#define GRADUS_IN_RAMO   VI
#define CELLAE           65536u     /* potestas binarii */
#define VISUS_IN_CELLA   III
#define NULLUS           0xFFFFFFFFu

nomen structura {
    SaltatorLusor lusor;
              i32 gradus;
              i32 parens;
              i32 voluntas;
              f32 pretium;
} Status;

nomen structura {
    Status* status;
       i32  numerus;
       i32* acervus;       /* minimum pretium in summo */
       i32  acervi;
        i8* visae;
} Quaesitio;

hic_manens constans SaltatorVoluntas VOLUNTATES[] = {
    { 1.0f, FALSUM, FALSUM }, { 1.0f, FALSUM, VERUM },
    { 0.0f, FALSUM, FALSUM }, { 0.0f, FALSUM, VERUM },
    { -1.0f, FALSUM, FALSUM }, { -1.0f, FALSUM, VERUM }
};

interior vacuum
_acervo_addere (
    Quaesitio* q,
          i32  index)
{
    i32 k = q->acervi++;

    dum (   k > ZEPHYRUM && q->status[q->acervus[(k - I) / II]].pretium
        > q->status[index].pretium)
    {
        q->acervus[k]  = q->acervus[(k - I) / II];
        k              = (k - I) / II;
    }
    q->acervus[k] = index;
}

interior i32
_acervo_tollere (
    Quaesitio* q)
{
    i32 summus  = q->acervus[ZEPHYRUM];
    i32 motus   = q->acervus[--q->acervi];
    i32 k       = ZEPHYRUM;

    per (;;)
    {
        i32 filius = k * II + I;

        si (filius >= q->acervi)
        {
            frange;
        }
        si (   filius + I < q->acervi
            && q->status[q->acervus[filius + I]].pretium
            < q->status[q->acervus[filius]].pretium)
        {
            filius++;
        }
        si (q->status[q->acervus[filius]].pretium
            >= q->status[motus].pretium)
        {
            frange;
        }
        q->acervus[k]  = q->acervus[filius];
        k              = filius;
    }
    q->acervus[k] = motus;
    redde summus;
}

/* status similes saepe iam visi praetermittuntur */
interior b32
_cella_patet (
                 Quaesitio* q,
    constans SaltatorLudus* ludus)
{
    constans SaltatorLusor* l = &ludus->lusor;
                       i32  x = (i32)((saltator_lusor_x(l)
                           + SALTATOR_LOCUS_MAXIMUS) * 2.0f);
                       i32 y = (i32)((saltator_lusor_pes(l)
                           + SALTATOR_LOCUS_MAXIMUS) * 2.0f);
                       i32 v = l->in_solo ? ZEPHYRUM
                           : l->vy > 4.0f ? I : l->vy > -4.0f ? II
                           : III;
                       i32 t = ludus->gradus / XXX;
                       i32 cella;

    v = v * II + (l->saltus_prior ? I : ZEPHYRUM);
    cella = x * 73856093u ^ y * 19349663u ^ v * 83492791u
        ^ t * 2654435761u;
    cella = (cella ^ (cella >> XV)) & (CELLAE * XVI - I);
    si (q->visae[cella] >= VISUS_IN_CELLA)
    {
        redde FALSUM;
    }
    q->visae[cella]++;
    redde VERUM;
}

interior f32
_pretium (
     constans SaltatorLudus* ludus,
    constans SaltatorCampus* campus)
{
    f32 minimum  = 1.0e9f;
    f32 x        = saltator_lusor_x(&ludus->lusor);
    i32 k;

    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        f32 d = campus->res[k].x - x;

        d = d < 0.0f ? -d : d;
        si (campus->res[k].genus == SALTATOR_META && d < minimum)
        {
            minimum = d;
        }
    }
    redde (f32)ludus->gradus + minimum * 1.2f
        * (f32)SALTATOR_GRADUS_PER_SECUNDAM / ludus->mores.celeritas;
}

interior vacuum
_acta_implere (
    constans Quaesitio* q,
                   i32  finis,
          SaltatorActa* acta)
{
    hic_manens constans i32  limes    = STATUS_MAXIMI;
                        i32* ordo     = q->acervus;    /* iam vacat */
                        i32  numerus  = ZEPHYRUM;
                        i32  k;

    acta->numerus  = ZEPHYRUM;
    acta->gradus   = ZEPHYRUM;
    acta->lecta    = ZEPHYRUM;
    acta->peracta  = ZEPHYRUM;
    dum (q->status[finis].parens != NULLUS && numerus < limes)
    {
        ordo[numerus++]  = finis;
        finis            = q->status[finis].parens;
    }
    dum (numerus > ZEPHYRUM)
    {
        numerus--;
        per (k = ZEPHYRUM; k < GRADUS_IN_RAMO; k++)
        {
            (vacuum)saltator_acta_addere(acta,
                &VOLUNTATES[q->status[ordo[numerus]].voluntas]);
        }
    }
}

b32
saltator_via_quaerere (
    constans SaltatorCampus* campus,
     constans SaltatorMores* mores,
                    Piscina* piscina,
               SaltatorActa* acta,
                        i32* status_visi)
{
        Quaesitio  q;
    SaltatorLudus* ludus;
              b32  inventa = FALSUM;
              i32  v;
              i32  k;

    ludus = (SaltatorLudus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*ludus), VIII);
    q.status = (Status*)piscina_allocare_ordinatum(piscina,
        STATUS_MAXIMI * magnitudo(Status), VIII);
    q.acervus = (i32*)piscina_allocare_ordinatum(piscina,
        STATUS_MAXIMI * magnitudo(i32), VIII);
    q.visae = (i8*)piscina_allocare(piscina, CELLAE * XVI);
    si (!ludus || !q.status || !q.acervus || !q.visae)
    {
        redde FALSUM;
    }
    memset(q.visae, ZEPHYRUM, CELLAE * XVI);
    saltator_ludus_incipere(ludus, campus, mores);
    q.status[ZEPHYRUM].lusor     = ludus->lusor;
    q.status[ZEPHYRUM].gradus    = ZEPHYRUM;
    q.status[ZEPHYRUM].parens    = NULLUS;
    q.status[ZEPHYRUM].voluntas  = ZEPHYRUM;
    q.status[ZEPHYRUM].pretium   = 0.0f;
    q.numerus                    = I;
    q.acervi                     = ZEPHYRUM;
    _acervo_addere(&q, ZEPHYRUM);
    dum (q.acervi > ZEPHYRUM && !inventa)
    {
        i32 parens = _acervo_tollere(&q);

        per (v = ZEPHYRUM; v < VI && q.numerus < STATUS_MAXIMI
            && !inventa; v++)
        {
            Status* s        = &q.status[q.numerus];
               i32  vexilla  = ZEPHYRUM;

            ludus->lusor = q.status[parens].lusor;
            saltator_ludus_gradum_ponere(ludus,
                q.status[parens].gradus);
            per (k = ZEPHYRUM; k < GRADUS_IN_RAMO
                && !(vexilla & SALTATOR_MORTUUS); k++)
            {
                vexilla |= saltator_ludus_gradi(ludus, &VOLUNTATES[v],
                    10.0f);
            }
            si (   (vexilla & SALTATOR_MORTUUS) || (!ludus->vicit
                && !_cella_patet(&q, ludus)))
            {
                perge;
            }
            s->lusor     = ludus->lusor;
            s->gradus    = ludus->gradus;
            s->parens    = parens;
            s->voluntas  = v;
            s->pretium   = _pretium(ludus, campus);
            inventa      = ludus->vicit;
            si (!inventa)
            {
                _acervo_addere(&q, q.numerus);
            }
            q.numerus++;
        }
    }
    si (status_visi)
    {
        *status_visi = q.numerus;
    }
    si (inventa)
    {
        _acta_implere(&q, q.numerus - I, acta);
    }
    redde inventa;
}
