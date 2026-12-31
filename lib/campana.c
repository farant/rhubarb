/* campana.c - vide campana.h */

#include "campana.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define BIS_PI            6.283185307179586
#define EVANESCIT         6.907755      /* ln 1000: -60 dB */
#define SUMMA_FREQUENTIA  16000.0
#define SILENTIUM         1.0e-5        /* modus infra hoc tacet */
#define MALLEUS_MOLLIS    450.0         /* Hz, diametro 0.7 */
#define MALLEI_AMBITUS    12.0          /* durus / mollis */
#define MALLEI_DIAMETRUM  0.7
#define COMPRESSIO        0.06          /* partes acutae campanae crassae
                                         * paulum descendunt */
#define TACTUS_VIS        0.10          /* strepitus ictus */
#define TACTUS_MORA       0.004
#define STRIDOR_VIS       2.2

CampanaMores
campanae_mores_ordinarii (vacuum)
{
    CampanaMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.tonus         = 440.0f;
    m.crassitudo    = 1.0f;
    m.duritia       = 0.7f;
    m.inaequalitas  = 0.5f;
    m.resonantia    = 1.0f;
    m.semen         = I;
    redde m;
}

interior f64
_cogere (
    f64 v,
    f64 imum,
    f64 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

/* sors in [-1, 1] */
interior f64
_fors (
    Sors* s)
{
    redde 2.0 * (f64)sors_f32(s) - 1.0;
}

interior vacuum
_modum_addere (
    Campana* c,
        i32  pars,
        f64  frequentia,
        f64  vis,
        f64  mora,
        f64  signum)
{
    CampanaModus* m;

    si (   frequentia >= SUMMA_FREQUENTIA || vis <= 0.0
        || c->numerus >= CAMPANAE_MODI)
    {
        redde;
    }
    m              = &c->modi[c->numerus];
    m->frequentia  = (f32)frequentia;
    m->vis         = (f32)vis;
    m->mora        = (f32)mora;
    m->signum      = (f32)signum;
    m->pars        = pars;
    c->numerus++;
}

b32
campana_parare (
                  Campana* c,
    constans CampanaForma* forma,
    constans CampanaMores* mores)
{
    Sors sors;
     f64 crassitudo  = _cogere((f64)mores->crassitudo, 0.2, 5.0);
     f64 fissura     = _cogere((f64)mores->fissura, 0.0, 1.0);
     f64 tonus       = (f64)mores->tonus;
     f64 diametrum   = (f64)mores->diametrum;
     f64 summa       = 0.0;
     i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    si (   forma->numerus == ZEPHYRUM
        || forma->numerus > CAMPANAE_PARTES
        || !(forma->tonus > 0.0f) || !(forma->diametrum > 0.0f)
        || !(tonus > 0.0 || diametrum > 0.0))
    {
        redde FALSUM;
    }
    si (!(tonus > 0.0))
    {
        tonus = (f64)forma->tonus * crassitudo / diametrum;
    }
    alioquin si (!(diametrum > 0.0))
    {
        diametrum = (f64)forma->tonus * crassitudo / tonus;
    }
    c->mores             = *mores;
    c->mores.tonus       = (f32)tonus;
    c->mores.diametrum   = (f32)diametrum;
    c->mores.crassitudo  = (f32)crassitudo;
    c->mores.fissura     = (f32)fissura;
    c->pondus            = (f32)((f64)forma->pondus * diametrum
        * diametrum * diametrum * crassitudo);
    c->malleus = (f32)(MALLEUS_MOLLIS * pow(MALLEI_AMBITUS,
        _cogere((f64)mores->duritia, 0.0, 1.0))
        * sqrt(MALLEI_DIAMETRUM / diametrum));

    sors_seminare(&sors, mores->semen, 0xCA3B);
    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        constans CampanaPars* p = &forma->partes[k];

        f64 ratio      = (f64)p->ratio;
        f64 mora       = (f64)p->mora * (f64)mores->resonantia
            * diametrum / (f64)forma->diametrum;
        f64 divisio    = (f64)mores->inaequalitas
            * (0.6 + 0.4 * _fors(&sors));
        f64 partitio  = 0.5 + 0.22 * _fors(&sors);
        f64 deviatio  = _fors(&sors);
        f64 signum    = _fors(&sors) < 0.0 ? -1.0 : 1.0;
        f64 f;

        si (ratio > 1.0)
        {
            ratio = 1.0 + (ratio - 1.0)
                * (1.0 - COMPRESSIO * (crassitudo - 1.0));
        }
        f        = tonus * ratio;
        /* partes acutae plus scinduntur, sed non proportione tota */
        divisio  *= sqrt(ratio);
        si (fissura > 0.0)
        {
            f        *= 1.0 + fissura * (0.035 * deviatio - 0.02);
            divisio  += fissura * f * 0.018;
            mora     *= pow(0.07, fissura);
        }
        _modum_addere(c, k, f - divisio * 0.5, (f64)p->vis * partitio,
            mora, signum);
        _modum_addere(c, k, f + divisio * 0.5, (f64)p->vis
            * (1.0 - partitio), mora * 0.93, signum);
    }
    /* malleus, deinde summa I */
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        f64 r = (f64)c->modi[k].frequentia / (f64)c->malleus;

        c->modi[k].vis  = (f32)((f64)c->modi[k].vis / (1.0 + r * r));
        summa           += (f64)c->modi[k].vis;
    }
    per (k = ZEPHYRUM; k < c->numerus && summa > 0.0; k++)
    {
        c->modi[k].vis = (f32)((f64)c->modi[k].vis / summa);
    }
    redde c->numerus > ZEPHYRUM && summa > 0.0;
}

vacuum
campana_ictum_parare (
    CampanaIctus* ictus)
{
    memset(ictus, ZEPHYRUM, magnitudo(*ictus));
    ictus->vis = 1.0f;
}

interior b32
_in_fascia (
    constans CampanaIctus* ictus,
    constans CampanaModus* m)
{
    redde m->frequentia >= ictus->frequentia_ab
        && (   !(ictus->frequentia_ad > 0.0f)
            || m->frequentia < ictus->frequentia_ad);
}

/* ictus levis diutius tangit: acuta minus excitat */
interior f64
_modi_vis (
         constans Campana* c,
    constans CampanaIctus* ictus,
                      i32  k)
{
    constans CampanaModus* m = &c->modi[k];

    f64 vis    = _cogere((f64)ictus->vis, 0.0, 1.0);
    f64 plena  = (f64)m->frequentia / (f64)c->malleus;
    f64 levis  = plena / (0.55 + 0.45 * vis);
    /* malleus latus alterum pulsat: alter modus paris praevalet */
    f64 latus  = ((ictus->ordo + k) & I) ? 1.12 : 0.88;

    redde (f64)m->vis * vis * latus / 1.12 * (1.0 + plena * plena)
        / (1.0 + levis * levis)
        * (f64)campana_aeris_pars(m->frequentia, ictus->distantia);
}

f32
campana_mora (
         constans Campana* c,
    constans CampanaIctus* ictus,
                      f32  decibella)
{
    f64 limen = pow(10.0, (f64)decibella / 20.0);
    f64 longa = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        f64 v = _modi_vis(c, ictus, k);

        si (_in_fascia(ictus, &c->modi[k]) && v > limen)
        {
            f64 t = log(v / limen) / EVANESCIT * (f64)c->modi[k].mora;

            longa = t > longa ? t : longa;
        }
    }
    redde (f32)longa;
}

/* sinus evanescens per rotationem: nullus sinus, nulla potentia per
 * exemplum */
interior vacuum
_modum_reddere (
    f64  frequentia,
    f64  vis,
    f64  mora,
    f64  signum,
    f32* exempla,
    i32  n)
{
    f64 cadit    = exp(-EVANESCIT / (mora * (f64)SONUS_FREQUENTIA));
    f64 angulus  = BIS_PI * frequentia / (f64)SONUS_FREQUENTIA;
    f64 a        = cos(angulus) * cadit;
    f64 b        = sin(angulus) * cadit;
    f64 x        = vis * signum;
    f64 y        = 0.0;
    f64 longa;
    i32 k;

    si (vis <= SILENTIUM)
    {
        redde;
    }
    longa = log(vis / SILENTIUM) / EVANESCIT * mora
        * (f64)SONUS_FREQUENTIA;
    si (longa < (f64)n)
    {
        n = (i32)longa;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f64 x_novum = x * a - y * b;

        exempla[k]  += (f32)y;
        y           = x * b + y * a;
        x           = x_novum;
    }
}

/* labra fissurae inter se tundunt dum aes movetur: stridor tam diu
 * durat quam motus */
interior vacuum
_stridorem_addere (
         constans Campana* c,
                     Sors* sors,
                      f64  vis,
                     f32* exempla,
                      i32  n)
{
    SonusResonans colum;
              f64 phasis   = 0.0;
              f64 passus   = (f64)c->mores.tonus * 0.5
                  / (f64)SONUS_FREQUENTIA;
              f64 cadit    = exp(-1.0 / (0.16 * (f64)c->mores.resonantia
                  * (f64)SONUS_FREQUENTIA));
              i32 k;

    sonus_resonans_parare(&colum, SONUS_RESONANS_MEDIA,
        (f32)_cogere((f64)c->mores.tonus * 5.0, 900.0, 5000.0), 0.9f);
    per (k = ZEPHYRUM; k < n && vis > SILENTIUM; k++)
    {
        f64 s = (f64)sonus_resonans_proximum(&colum,
            (f32)_fors(sors));

        phasis += passus;
        phasis -= floor(phasis);
        si (phasis < 0.18)
        {
            exempla[k] += (f32)(s * vis);
        }
        vis *= cadit;
    }
}

vacuum
campana_ictum_addere (
         constans Campana* c,
    constans CampanaIctus* ictus,
                      f32* exempla,
                      i32  longitudo)
{
              f64 initium =
                  (f64)ictus->initium * (f64)SONUS_FREQUENTIA;
              f64 vis = _cogere((f64)ictus->vis, 0.0, 1.0);
             Sors sors;
    SonusResonans colum;
              f64 tactus;
              f64 cadit;
              i32 primum;
              i32 n;
              i32 k;

    si (!(initium >= 0.0) || initium >= (f64)longitudo)
    {
        redde;
    }
    primum   = (i32)initium;
    exempla  = exempla + primum;
    n        = longitudo - primum;
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        si (_in_fascia(ictus, &c->modi[k]))
        {
            _modum_reddere((f64)c->modi[k].frequentia,
                _modi_vis(c, ictus, k), (f64)c->modi[k].mora,
                (f64)c->modi[k].signum, exempla, n);
        }
    }
    /* strepitus ad fasciam summam pertinet */
    si (ictus->frequentia_ad > 0.0f)
    {
        redde;
    }
    sors_seminare(&sors, c->mores.semen + (i64)ictus->ordo, 0x1C75);
    tactus = vis * TACTUS_VIS * (f64)campana_aeris_pars(c->malleus,
        ictus->distantia);
    sonus_resonans_parare(&colum, SONUS_RESONANS_MEDIA,
        (f32)_cogere((f64)c->malleus, 200.0, 8000.0), 0.7f);
    cadit = exp(-1.0 / (TACTUS_MORA * (f64)SONUS_FREQUENTIA));
    si (c->mores.fissura > 0.0f)
    {
        _stridorem_addere(c, &sors, tactus * STRIDOR_VIS
            * (f64)c->mores.fissura, exempla, n);
    }
    per (k = ZEPHYRUM; k < n && tactus > SILENTIUM; k++)
    {
        exempla[k] += (f32)((f64)sonus_resonans_proximum(&colum,
            (f32)_fors(&sors)) * tactus);
        tactus *= cadit;
    }
}

f32
campana_aeris_pars (
    f32 frequentia,
    f32 distantia)
{
    f64 milia     = (f64)frequentia / 1000.0;
    f64 decibella;

    si (!(distantia > 0.0f) || !(frequentia > 0.0f))
    {
        redde 1.0f;
    }
    /* aer ipse et obstacula: circa 0.5 dB per C metra ad I kHz, V ad
     * V kHz */
    decibella = 0.005 * pow(milia, 1.45) * (f64)distantia;
    redde (f32)pow(10.0, -decibella / 20.0);
}

vacuum
campanae_echo_addere (
    f32* exempla,
    i32  longitudo,
    f32  mora,
    f32  vis)
{
    SonusColum colum;
           i32 passus;
           i32 k;

    si (!(mora > 0.0f) || !(vis > 0.0f))
    {
        redde;
    }
    vis     = vis > 0.8f ? 0.8f : vis;
    passus  = (i32)((f64)mora * (f64)SONUS_FREQUENTIA) + I;
    sonus_colum_parare(&colum, SONUS_COLUM_GRAVIA, 1400.0f);
    per (k = passus; k < longitudo; k++)
    {
        exempla[k] += sonus_colum_proximum(&colum, exempla[k - passus])
            * vis;
    }
}

vacuum
campanae_finem_lenire (
    f32* exempla,
    i32  longitudo,
    f32  secundae)
{
    i32 n = (i32)((f64)secundae * (f64)SONUS_FREQUENTIA);
    i32 k;

    n = n > longitudo ? longitudo : n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 u = (f32)k / (f32)n;

        exempla[longitudo - I - k] *= u * u * (3.0f - 2.0f * u);
    }
}
