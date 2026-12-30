/* aspergo.c - aspergo lapsuum; caput include/aspergo.h */

#include "aspergo.h"

#include <math.h>
#include <string.h>

/* ventus scaenae (flexio herbae) in celeritatem particularum */
#define VENTUS_ASPERGINIS  12.0f

/* receptum idem saepe redire debet (PARTICULAE_RECEPTA_MAXIMA):
 * vis lapsus in tres classes cogitur */
#define CLASSES            III

/* particulae per secundam et per unitatem latitudinis, vis I */
hic_manens constans f32 COPIAE[ASPERGO_GENERA] = { 5.0f, 12.0f, 6.0f };

/* vita media (secundae), qua particulae vivae praevidentur */
hic_manens constans f32 VITAE[ASPERGO_GENERA] = { 2.0f, 0.65f, 0.9f };

/* quantum genus tegat */
hic_manens constans f32 CANDORES[ASPERGO_GENERA] = {
    0.21f, 0.80f, 0.60f
};

hic_manens constans f32 VIRES[CLASSES]     = { 0.65f, 1.1f, 1.8f };
/* secundae casus ab altitudine classis */
hic_manens constans f32 CASUS_TEMPUS[CLASSES] = { 0.5f, 0.85f, 1.3f };

interior i32
_classis (
    f32 altitudo)
{
    redde altitudo < 1.8f ? ZEPHYRUM : altitudo < 5.0f ? I : II;
}

interior ParticulaeRecepta
_receptum (
    s32 genus,
    i32 classis)
{
    ParticulaeRecepta r    = particulae_recepta_ordinaria();
                  f32 vis  = VIRES[classis];

    r.genus              = genus;
    r.radius             = 0.25f;
    r.mensurae_varietas  = 0.4f;
    r.mensura_fine       = 0.0f;
    commutatio (genus)
    {
        casus ASPERGO_NEBULA:
            r.vita_minima       = 1.3f;
            r.vita_maxima       = 2.7f;
            r.dispersio         = 0.9f;
            r.celeritas_minima  = 0.5f * vis;
            r.celeritas_maxima  = 2.2f * vis;
            r.gravitas          = -0.12f;
            r.resistentia       = 1.1f;
            r.venti_pondus      = 0.9f;
            r.mensura_initio    = 0.5f;
            r.mensura_summa     = 1.2f + 1.1f * vis;
            r.mensura_fine      = 1.4f + 1.3f * vis;
            r.summum            = 0.7f;
            r.gyrus             = 40.0f;
            frange;
        casus ASPERGO_GUTTAE:
            r.vita_minima       = 0.4f;
            r.vita_maxima       = 0.9f;
            r.dispersio         = 0.7f;
            r.celeritas_minima  = 1.4f + 0.8f * vis;
            r.celeritas_maxima  = 2.4f + 1.6f * vis;
            r.gravitas          = 11.0f;
            r.resistentia       = 0.4f;
            r.mensura_initio    = 0.08f;
            r.mensura_summa     = 0.13f + 0.04f * vis;
            r.summum            = 0.3f;
            frange;
        ordinarius:
            r.vita_minima       = 0.8f * CASUS_TEMPUS[classis];
            r.vita_maxima       = CASUS_TEMPUS[classis];
            r.dispersio         = 0.5f;
            r.celeritas_minima  = 0.2f;
            r.celeritas_maxima  = 0.9f;
            r.gravitas          = 10.0f;
            r.resistentia       = 0.1f;
            r.mensura_initio    = 0.10f;
            r.mensura_summa     = 0.16f;
            r.summum            = 0.2f;
            frange;
    }
    redde r;
}

/* sors in [0, 1) */
interior f32
_sors (
    Aspergo* a)
{
    a->sors = a->sors * 1664525u + 1013904223u;
    redde (f32)(a->sors >> VIII) / 16777216.0f;
}

/* pars copiae quam fons ad spectatorem edit: 0 procul */
interior f32
_propinquitas (
    constans AspergoFons* f,
                     f32  x,
                     f32  z)
{
    f32 d_x  = f->x - x;
    f32 d_z  = f->z - z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

    si (   f->altitudo < ASPERGO_ALTITUDO_MINIMA
        || !(f->latitudo > 0.0f) || d >= ASPERGO_PROCUL)
    {
        redde 0.0f;
    }
    /* plena usque ad dimidium, deinde ad nihil */
    d = 2.0f * (1.0f - d / ASPERGO_PROCUL);
    redde d > 1.0f ? 1.0f : d;
}

/* particulae per secundam ex fonte pleno */
interior f32
_copia (
    constans AspergoFons* f,
                     s32  genus)
{
    redde COPIAE[genus] * f->latitudo * VIRES[_classis(f->altitudo)]
        * (genus == ASPERGO_NEBULA ? 1.0f - f->raritas : 1.0f);
}

b32
aspergo_initiare (
    Aspergo* a,
    Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    si (!piscina)
    {
        redde FALSUM;
    }
    a->sors = MMXXVII;
    a->particulae = particulae_creare(piscina, ASPERGO_MAXIMA,
        (i64)MMXXVIII);
    redde a->particulae != NIHIL;
}

vacuum
aspergo_fontes_ponere (
                 Aspergo* a,
    constans AspergoFons* fontes,
                     i32  numerus)
{
    a->fontes   = fontes;
    a->fontium  = fontes ? numerus : ZEPHYRUM;
}

/* particulam unam generis ex fonte edere */
interior vacuum
_edere (
                       Aspergo* a,
          constans AspergoFons* f,
                           s32  genus,
    constans ParticulaeRecepta* r)
{
    f32 trans   = (_sors(a) - 0.5f) * f->latitudo;
    f32 x       = f->x - f->fluxus_z * trans;
    f32 y       = f->y;
    f32 z       = f->z + f->fluxus_x * trans;
    f32 cursus  = 0.4f;
    f32 impetus[III];

    si (genus == ASPERGO_LABRUM)
    {
        x       -= f->fluxus_x * f->proiectum;
        z       -= f->fluxus_z * f->proiectum;
        y       += f->altitudo;
        cursus  = 1.1f;
    }
    alioquin si (genus == ASPERGO_NEBULA)
    {
        /* nebula a pede paulum foras et supra oritur */
        y       += 0.15f;
        cursus  = 1.6f;
    }
    impetus[ZEPHYRUM]  = f->fluxus_x * cursus;
    impetus[I]         = 0.0f;
    impetus[II]        = f->fluxus_z * cursus;
    (vacuum)particulae_emittere(a->particulae, r, x, y, z, I,
        impetus);
}

b32
aspergo_curare (
    Aspergo* a,
        f32  x,
        f32  z,
        f32  ventus,
        s64  ms)
{
    f32 secundae  = (f32)ms / 1000.0f;
    f32 vivae     = 0.0f;
    f32 pars      = 1.0f;
    f32 flatus[II];
    i32 k;
    s32 genus;

    si (!a->particulae || ms <= ZEPHYRUM)
    {
        redde a->particulae
            && particulae_numerus(a->particulae) > ZEPHYRUM;
    }
    si (secundae > PARTICULAE_GRADUS_MAXIMUS)
    {
        secundae = PARTICULAE_GRADUS_MAXIMUS;
    }
    per (k = ZEPHYRUM; k < a->fontium; k++)
    {
        f32 prope = _propinquitas(&a->fontes[k], x, z);

        per (genus = ZEPHYRUM; genus < ASPERGO_GENERA; genus++)
        {
            vivae += prope * _copia(&a->fontes[k], genus)
                * VITAE[genus];
        }
    }
    /* decima pars libera manet: numerus vivarum circa medium errat */
    si (vivae > 0.9f * (f32)ASPERGO_MAXIMA)
    {
        pars = 0.9f * (f32)ASPERGO_MAXIMA / vivae;
    }
    per (k = ZEPHYRUM; k < a->fontium; k++)
    {
        constans AspergoFons* f = &a->fontes[k];
                         f32  prope = pars * secundae
                             * _propinquitas(f, x, z);

        si (!(prope > 0.0f))
        {
            perge;
        }
        per (genus = ZEPHYRUM; genus < ASPERGO_GENERA; genus++)
        {
            /* pars numeri fracta sorte solvitur */
                          i32 n = (i32)(prope * _copia(f, genus)
                              + _sors(a));
            ParticulaeRecepta r;

            si (n == ZEPHYRUM)
            {
                perge;
            }
            r = _receptum(genus, _classis(f->altitudo));
            dum (n > ZEPHYRUM)
            {
                _edere(a, f, genus, &r);
                n--;
            }
        }
    }
    flatus[ZEPHYRUM]  = 0.8f * ventus * VENTUS_ASPERGINIS;
    flatus[I]         = 0.6f * ventus * VENTUS_ASPERGINIS;
    particulae_gradi(a->particulae, secundae, flatus, NIHIL, NIHIL);
    redde particulae_numerus(a->particulae) > ZEPHYRUM;
}

i32
aspergo_vapores (
        Aspergo* a,
    StatuaVapor* vapores,
            i32  capacitas)
{
    i32 numerus;
    i32 n        = ZEPHYRUM;
    i32 k;

    si (!a->particulae || !vapores)
    {
        redde ZEPHYRUM;
    }
    numerus = particulae_numerus(a->particulae);
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
        ParticulaVisa v;
                  f32 candor;

        si (   !particulae_legere(a->particulae, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= ASPERGO_GENERA
            || v.mensura <= 0.004f)
        {
            perge;
        }
        candor = CANDORES[v.genus];
        si (v.genus == ASPERGO_NEBULA)
        {
            /* nebula nascitur et perit paulatim, dum crescit */
            candor *= v.aetas < 0.2f ? v.aetas * 5.0f
                : (1.0f - v.aetas) * 1.25f;
        }
        vapores[n].x       = v.x;
        vapores[n].y       = v.y;
        vapores[n].z       = v.z;
        vapores[n].radius  = 0.5f * v.mensura;
        vapores[n].candor  = candor;
        n++;
    }
    a->picta = n;
    si (n > a->maxima)
    {
        a->maxima = n;
    }
    redde n;
}
