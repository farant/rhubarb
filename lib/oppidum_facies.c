/* oppidum_facies.c - vide oppidum_facies.h */
#include "oppidum_facies.h"
#include "oppidum_rete.h"
#include "fixus.h"

#define U                 OPPIDUM_UNITAS
#define TABULATUM         (U * XXI / V)      /* 4.2 */
#define RIVUS_FENESTRARUM 67u
#define RIVUS_VALVARUM    79u

interior b32
_occupata (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
                           s32  t,
                           s32  supra)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
        constans OppidumOccupatum* q = &o->occupata[k];

        si (   &o->aedificia[q->aedificium] == a
            && !q->superior == !superior && t > q->t0 - U && t < q->t1
                + U && supra < q->altitudo + U / IV)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

s32
oppidum_fenestras_legere (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
               OppidumFenestra* fenestrae)
{
                  s32 i        = superior ? ZEPHYRUM : III;
                  s32 j        = superior ? I : II;
                  i32 facies   = superior ? II : I;
                  s32 numerus  = ZEPHYRUM;
    OppidumIanuaSitus situs;
                  b32 ianua;
                  b32 habet_valvas;
                  s32 limen;
                  s32 lata;
                  s32 columnae;
                  s32 tabulata;
                  s32 copia;
                  s32 k;
                  s32 c;

    si (!o || !a || !fenestrae || a->genus != OPPIDUM_DOMUS)
    {
        redde ZEPHYRUM;
    }
    limen  = superior ? a->limen_superum : a->limen_inferum;
    lata   = (s32)fixus_radix((i64)((s64)(a->x[j] - a->x[i]) * (a->x[j]
        - a->x[i]) + (s64)(a->z[j] - a->z[i]) * (a->z[j] - a->z[i])));
    columnae  = lata * X / (XXIX * U);
    tabulata  = (a->cornix - limen + U * IV / V) / TABULATUM;
    ianua     = oppidum_ianuam_locare(o, a, superior, &situs);
    columnae  = ianua ? situs.columnae : columnae < I ? I : columnae;
    tabulata  = tabulata < I ? I : tabulata;
    /* alia domus multas fenestras habet, alia paucas */
    copia = FIXUS_UNUM * XXI / L + fixus_fortuitum(9000u,
        RIVUS_FENESTRARUM, a->semen) * II / V;
    /* valvae: dimidia fere pars domuum */
    habet_valvas = fixus_fortuitum(ZEPHYRUM, RIVUS_VALVARUM, a->semen)
        < FIXUS_UNUM * XI / XX;
    per (k = ZEPHYRUM; k < tabulata; k++)
    {
        s32 y = limen + (a->cornix - limen) * k / tabulata;

        per (c = ZEPHYRUM; c < columnae; c++)
        {
                        i32 n   = facies * C + (i32)(k * X
                            + c) + I;
            OppidumFenestra* f  = &fenestrae[numerus];

            si (   (k == ZEPHYRUM && ianua && c == situs.columna)
                || fixus_fortuitum(n, RIVUS_FENESTRARUM, a->semen)
                       >= (k == ZEPHYRUM ? copia * II / V : copia)
                || numerus >= OPPIDUM_FENESTRAE_MAXIMAE)
            {
                perge;
            }
            f->pars = (c * FIXUS_UNUM + FIXUS_DIMIDIUM
                + (fixus_fortuitum(n + 1000u, RIVUS_FENESTRARUM,
                    a->semen) - FIXUS_DIMIDIUM) * XXI / L) / columnae;
            f->x         = a->x[i] + fixus_duc(a->x[j] - a->x[i],
                f->pars);
            f->z         = a->z[i] + fixus_duc(a->z[j] - a->z[i],
                f->pars);
            /* tabulatum summum sub cornice fenestras humiles habet */
            f->altitudo  = k == tabulata - I && tabulata > I ? U * IX
                / X : U * XXIX / XX;
            f->imum      = y + U * III / II + fixus_duc(U / II,
                fixus_fortuitum(n + 2000u, RIVUS_FENESTRARUM,
                    a->semen));
            f->valvae    = habet_valvas && f->altitudo > U
                && fixus_fortuitum(n + C, RIVUS_VALVARUM, a->semen)
                       < FIXUS_UNUM * VII / X;
            si (   oppidum_sub_arcu(o, f->x, f->z, habet_valvas ? U * VI
                       / V : U * VII / X, f->imum, f->imum
                       + f->altitudo)
                || _occupata(o, a, superior, fixus_duc(lata, f->pars),
                       f->imum - limen))
            {
                perge;
            }
            numerus++;
        }
    }
    redde numerus;
}
