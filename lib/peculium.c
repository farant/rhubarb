/* peculium.c - vide peculium.h */

#include "peculium.h"
#include "sors.h"
#include <string.h>

#define SERIES_TABERNAE 0x7ABE12AULL

/* pecunia ludi: hic solum nominatur */
#define NUMMUS "acorn"
#define NUMMI  "acorns"

hic_manens constans structura {
    constans character* titulus;
    constans character* descriptio;
} RES[PECULIUM_RES] = {
    { "Dash crystal", "One more dash, ready right away" },
    { "High jump boots", "You jump half again as high" },
    { "Feather", "One more jump in the air" },
    { "Swift shoes", "You run faster" },
    { "Sproutling", "Follows you and fights for you" },
    { "Thornling", "Changes a pet: it hits much harder" },
    { "Puffling", "Changes a pet: it hits all enemies near" },
    { "Bloomling", "Changes a pet: it heals you now and then" },
    { "Hungry hole", "Once per dungeon floor: become a hole" },
    { "Berry", "Heals you now" }
};

PeculiumMores
peculium_mores_ordinarii (vacuum)
{
    PeculiumMores m;

    m.pretium[PECULIUM_CRYSTALLUS]  = X;
    m.pretium[PECULIUM_CALIGAE]     = XVI;
    m.pretium[PECULIUM_PINNA]       = XII;
    m.pretium[PECULIUM_CALCEI]      = XXIV;
    m.pretium[PECULIUM_ASSECLA]       = X;
    m.pretium[PECULIUM_SPINA]       = XIV;
    m.pretium[PECULIUM_BOLETUS]     = XVI;
    m.pretium[PECULIUM_FLOS]        = XVIII;
    m.pretium[PECULIUM_FAUCES]      = XLV;
    m.pretium[PECULIUM_REMEDIUM]    = IV;
    m.maxima[PECULIUM_CRYSTALLUS]   = V;
    m.maxima[PECULIUM_CALIGAE]      = I;
    m.maxima[PECULIUM_PINNA]        = III;
    m.maxima[PECULIUM_CALCEI]       = III;
    m.maxima[PECULIUM_ASSECLA]        = VIII;
    m.maxima[PECULIUM_SPINA]        = IV;
    m.maxima[PECULIUM_BOLETUS]      = IV;
    m.maxima[PECULIUM_FLOS]         = II;
    /* 0 donec vis ipsa in hypogeo agat; tum II */
    m.maxima[PECULIUM_FAUCES]       = ZEPHYRUM;
    m.maxima[PECULIUM_REMEDIUM]     = I;
    m.pondus[PECULIUM_CRYSTALLUS]   = IV;
    m.pondus[PECULIUM_CALIGAE]      = III;
    m.pondus[PECULIUM_PINNA]        = III;
    m.pondus[PECULIUM_CALCEI]       = I;
    m.pondus[PECULIUM_ASSECLA]        = V;
    m.pondus[PECULIUM_SPINA]        = II;
    m.pondus[PECULIUM_BOLETUS]      = II;
    m.pondus[PECULIUM_FLOS]         = II;
    m.pondus[PECULIUM_FAUCES]       = I;
    m.pondus[PECULIUM_REMEDIUM]     = II;
    m.caligarum_vis                 = 0.5f;
    m.calceorum_vis                 = 0.3f;
    m.remedii_vita                  = II;
    m.casus_pars                    = 0.5f;
    redde m;
}

vacuum
peculium_incipere (
    Peculium* peculium,
         s32  nummi)
{
    memset(peculium, ZEPHYRUM, magnitudo(*peculium));
    peculium_nummos_addere(peculium, nummi);
}

vacuum
peculium_nummos_addere (
    Peculium* peculium,
         s32  nummi)
{
    peculium->nummi += nummi;
    si (peculium->nummi < ZEPHYRUM)
    {
        peculium->nummi = ZEPHYRUM;
    }
    si (peculium->nummi > PECULIUM_SUMMA)
    {
        peculium->nummi = PECULIUM_SUMMA;
    }
}

interior b32
_forma_est (
    i32 res)
{
    redde res >= PECULIUM_SPINA && res <= PECULIUM_FLOS;
}

/* bestiola prima adhuc simplex; ASSECLAE_MAXIMUS: nulla */
interior i32
_simplex (
    constans Peculium* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS
        && (s32)k < p->res[PECULIUM_ASSECLA]; k++)
    {
        si (p->formae[k] == ASSECLA_SIMPLEX)
        {
            redde k;
        }
    }
    redde ASSECLAE_MAXIMUS;
}

interior b32
_plenum (
         constans Peculium* p,
    constans PeculiumMores* m,
                       i32  res)
{
    si (_forma_est(res) && _simplex(p) == ASSECLAE_MAXIMUS)
    {
        redde VERUM;
    }
    redde res != PECULIUM_REMEDIUM && p->res[res] >= m->maxima[res];
}

vacuum
peculium_tabernam_struere (
         constans Peculium* peculium,
    constans PeculiumMores* mores,
                       i64  semen,
                       s32  profunditas,
                   Taberna* taberna)
{
    Sors basis;
    Sors sors;
     s32 pondera[PECULIUM_RES];
     i32 k;
     i32 j;

    memset(taberna, ZEPHYRUM, magnitudo(*taberna));
    sors_seminare(&basis, semen, SERIES_TABERNAE);
    sors = sors_derivare(&basis, (i64)(i32)profunditas);
    per (k = ZEPHYRUM; k < PECULIUM_RES; k++)
    {
        pondera[k] = _plenum(peculium, mores, k)
            || mores->maxima[k] <= ZEPHYRUM ? ZEPHYRUM
            : mores->pondus[k];
    }
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        s32 summa = ZEPHYRUM;
        s32 electum;

        per (j = ZEPHYRUM; j < PECULIUM_RES; j++)
        {
            summa += pondera[j];
        }
        /* nihil superest: remedium iteratur */
        taberna->merx[k] = PECULIUM_REMEDIUM;
        si (summa <= ZEPHYRUM)
        {
            perge;
        }
        electum = (s32)sors_intra(&sors, (i32)summa);
        per (j = ZEPHYRUM; j < PECULIUM_RES; j++)
        {
            electum -= pondera[j];
            si (electum < ZEPHYRUM)
            {
                taberna->merx[k]  = (PeculiumRes)j;
                pondera[j]        = ZEPHYRUM;
                frange;
            }
        }
    }
}

/* res non plena additur; forma bestiolam primam simplicem mutat */
interior vacuum
_addere (
       Peculium* p,
    PeculiumRes  res)
{
    si (_forma_est((i32)res))
    {
        p->formae[_simplex(p)] = (AsseclaForma)(
            (i32)res - PECULIUM_SPINA + ASSECLA_SPINA);
    }
    si (res != PECULIUM_REMEDIUM)
    {
        p->res[res]++;
    }
}

b32
peculium_invenire (
                  Peculium* peculium,
    constans PeculiumMores* mores,
               PeculiumRes  res)
{
    si (   (i32)res >= PECULIUM_RES || res == PECULIUM_REMEDIUM
        || _plenum(peculium, mores, (i32)res))
    {
        redde FALSUM;
    }
    _addere(peculium, res);
    redde VERUM;
}

PeculiumExitus
peculium_emere (
                  Peculium* peculium,
    constans PeculiumMores* mores,
                   Taberna* taberna,
                       i32  index)
{
    PeculiumRes res;

    si (index >= PECULIUM_MERCES || taberna->vendita[index])
    {
        redde PECULIUM_NIHIL_EMPTUM;
    }
    res = taberna->merx[index];
    si (_plenum(peculium, mores, (i32)res))
    {
        redde PECULIUM_PLENUM;
    }
    si (peculium->nummi < mores->pretium[res])
    {
        redde PECULIUM_PAUPER;
    }
    peculium->nummi          -= mores->pretium[res];
    taberna->vendita[index]  = VERUM;
    _addere(peculium, res);
    redde PECULIUM_EMPTUM;
}

s32
peculium_cadere (
                  Peculium* peculium,
    constans PeculiumMores* mores)
{
    s32 amissi = (s32)((f32)peculium->nummi * mores->casus_pars);

    amissi           = amissi > peculium->nummi ? peculium->nummi
        : amissi;
    peculium->nummi  -= amissi;
    redde amissi;
}

vacuum
peculium_augere (
         constans Peculium* peculium,
    constans PeculiumMores* mores,
              PugnaAthleta* athleta)
{
    i32 fugae = (i32)peculium->res[PECULIUM_CRYSTALLUS];

    si (fugae > athleta->fugae_additae)
    {
        athleta->fugae_paratae += fugae - athleta->fugae_additae;
    }
    athleta->fugae_additae  = fugae;
    athleta->saltus_additi  = (i32)peculium->res[PECULIUM_PINNA];
    athleta->saltus_auctus  = (f32)peculium->res[PECULIUM_CALIGAE]
        * mores->caligarum_vis;
    athleta->cursus_auctus  = (f32)peculium->res[PECULIUM_CALCEI]
        * mores->calceorum_vis;
}

constans character*
peculium_titulus (
    PeculiumRes res)
{
    redde (i32)res < PECULIUM_RES ? RES[res].titulus : "";
}

constans character*
peculium_descriptio (
    PeculiumRes res)
{
    redde (i32)res < PECULIUM_RES ? RES[res].descriptio : "";
}

constans character*
peculium_nummi_titulus (
    s32 numerus)
{
    redde numerus == I ? NUMMUS : NUMMI;
}
