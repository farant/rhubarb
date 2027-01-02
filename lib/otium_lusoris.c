/* otium_lusoris.c - vide otium_lusoris.h */

#include "otium_lusoris.h"
#include "heros_mores.h"
#include "stereometria.h"
#include <string.h>

#define MORA_QUADRI     250       /* ms */
#define OTIA_MAXIMA     XVI

structura OtiumLusoris {
               Piscina* piscina;     /* figurae; cum ea vacatur */
       constans Statua* figura;      /* NIHIL: nulla adhuc iudicata */
                   s32  otia[OTIA_MAXIMA];
                   i32  otiorum;
                   i32  spontanea;   /* prima in otiis; cetera iussu */
    StereometriaMatrix* matrices;    /* quae redduntur */
                   s64  prius;
                   i32  sors;
                   f32  exspectatio; /* secundae ad otium proximum */
                   s32  cyclus;      /* -1: nullus */
                   i32  ultimum;     /* in otiis; otiorum: nullum */
                   f32  tempus;
                   f32  pondus;      /* 0 .. 1, recte mutatum */
                   b32  desinit;     /* interruptum */
};

OtiumLusoris*
otium_lusoris_creare (
    Piscina* piscina)
{
    OtiumLusoris* o =
        (OtiumLusoris*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(OtiumLusoris), VIII);

    si (o)
    {
        memset(o, ZEPHYRUM, magnitudo(*o));
        o->piscina  = piscina_generare_dynamicum("otium_lusoris",
            I << XIV);
        o->cyclus  = -I;
        o->sors    = 0x2545F491;
    }
    redde o && o->piscina ? o : NIHIL;
}

vacuum
otium_lusoris_exuere (
    OtiumLusoris* o)
{
    si (o && o->piscina)
    {
        piscina_vacare(o->piscina);
        o->figura     = NIHIL;
        o->matrices   = NIHIL;
        o->otiorum    = ZEPHYRUM;
        o->spontanea  = ZEPHYRUM;
        o->cyclus     = -I;
        o->pondus     = 0.0f;
    }
}

vacuum
otium_lusoris_destruere (
    OtiumLusoris* o)
{
    si (o && o->piscina)
    {
        otium_lusoris_exuere(o);
        piscina_destruere(o->piscina);
        o->piscina = NIHIL;
    }
}

s32
otium_lusoris_cyclus (
    constans OtiumLusoris* o)
{
    redde o ? o->cyclus : -I;
}

f32
otium_lusoris_tempus (
    constans OtiumLusoris* o)
{
    redde o && o->cyclus >= ZEPHYRUM ? o->tempus : 0.0f;
}

interior b32
_est_otium (
    constans StatuaCyclus* c,
       constans character* praefixum)
{
    i32 longitudo = (i32)strlen(praefixum);

    redde c->titulus.mensura > longitudo && c->duratio > 0.0f
        && memcmp(c->titulus.datum, praefixum,
            (memoriae_index)longitudo) == ZEPHYRUM;
}

interior vacuum
_induere (
       OtiumLusoris* o,
    constans Statua* figura)
{
    i32 iussu;
    i32 k;

    otium_lusoris_exuere(o);
    o->figura = figura;
    /* spontanea prius, iussu sola deinde */
    per (iussu = ZEPHYRUM; iussu < II; iussu++)
    {
        per (k = ZEPHYRUM; k < figura->cyclorum
            && o->otiorum < OTIA_MAXIMA; k++)
        {
            constans StatuaCyclus* c = &figura->cycli[k];

            si (   _est_otium(c, HEROIS_OTIUM_PRAEFIXUM)
                && _est_otium(c, HEROIS_OTIUM_PRAEFIXUM
                    HEROIS_IUSSU_PRAEFIXUM) == (b32)iussu)
            {
                o->otia[o->otiorum++] = (s32)k;
            }
        }
        o->spontanea = iussu ? o->spontanea : o->otiorum;
    }
    o->ultimum      = o->otiorum;
    o->exspectatio  = OTIUM_MORA_PRIMA;
    si (o->otiorum)
    {
        o->matrices =
            (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
            o->piscina, (memoriae_index)figura->nodorum
                * magnitudo(StereometriaMatrix), VIII);
    }
}

interior vacuum
_agere (
    OtiumLusoris* o,
             i32  k)
{
    o->ultimum  = k;
    o->cyclus   = o->otia[k];
    o->tempus   = 0.0f;
    o->pondus   = 0.0f;
    o->desinit  = FALSUM;
}

b32
otium_lusoris_iubere (
          OtiumLusoris* o,
    constans character* titulus)
{
    i32 longitudo = (i32)strlen(HEROIS_OTIUM_PRAEFIXUM);
    i32 k;

    per (k = ZEPHYRUM; o && o->figura && k < o->otiorum; k++)
    {
        constans chorda* t = &o->figura->cycli[o->otia[k]].titulus;

        si (   t->mensura - longitudo == (i32)strlen(titulus)
            && memcmp(t->datum + longitudo, titulus,
                strlen(titulus)) == ZEPHYRUM)
        {
            _agere(o, k);
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior i32
_sortiri (
    OtiumLusoris* o,
             i32  quot)
{
    o->sors ^= (o->sors << XIII) & 0xFFFFFFFF;
    o->sors ^= o->sors >> XVII;
    o->sors ^= (o->sors << V) & 0xFFFFFFFF;
    redde (o->sors >> IV) % quot;
}

interior vacuum
_incipere (
    OtiumLusoris* o)
{
    i32 k;

    si (o->ultimum < o->spontanea && o->spontanea > I)
    {
        /* ceterorum unum */
        k = (o->ultimum + I + _sortiri(o, o->spontanea - I))
            % o->spontanea;
    }
    alioquin
    {
        k = _sortiri(o, o->spontanea);
    }
    _agere(o, k);
}

b32
otium_lusoris_aptare (
    OtiumLusoris* o,
             s64  ms,
             b32  vacat,
    StatuaLocata* l)
{
    s64 mora;
    f32 dt;
    f32 restat;
    f32 p;
    i32 n;
    i32 k;

    si (!o || !o->piscina || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    si (o->figura != l->statua)
    {
        _induere(o, l->statua);
        o->prius = ms;
    }
    mora      = ms - o->prius;
    mora      = mora < 0 ? 0 : mora > MORA_QUADRI ? MORA_QUADRI : mora;
    o->prius  = ms;
    dt        = (f32)mora / 1000.0f;
    si (!o->matrices)
    {
        redde FALSUM;
    }
    si (!vacat)
    {
        o->exspectatio  = OTIUM_MORA_PRIMA;
        o->desinit      = VERUM;
    }
    si (o->cyclus < ZEPHYRUM)
    {
        o->exspectatio -= vacat ? dt : 0.0f;
        si (!vacat || o->exspectatio > 0.0f || !o->spontanea)
        {
            redde FALSUM;
        }
        _incipere(o);
        redde FALSUM;
    }
    o->tempus  += dt;
    restat     = l->statua->cycli[o->cyclus].duratio - o->tempus;
    si (o->desinit)
    {
        o->pondus -= dt / OTIUM_DESINENDI;
    }
    alioquin
    {
        o->pondus  += dt / OTIUM_INCIPIENDI;
        o->pondus   = o->pondus > restat / OTIUM_INCIPIENDI
            ? restat / OTIUM_INCIPIENDI : o->pondus;
    }
    o->pondus = o->pondus > 1.0f ? 1.0f : o->pondus;
    si (o->pondus <= 0.0f)
    {
        o->pondus = 0.0f;
        si (o->desinit || restat <= 0.0f)
        {
            o->exspectatio  = o->desinit ? OTIUM_MORA_PRIMA
                : OTIUM_MORA_MINIMA + (OTIUM_MORA_MAXIMA
                    - OTIUM_MORA_MINIMA) * (f32)_sortiri(o, M) / 999.0f;
            o->cyclus       = -I;
        }
        redde FALSUM;
    }
    statua_positura(l->statua, o->cyclus, o->tempus < 0.0f ? 0.0f
        : restat > 0.0f ? o->tempus : o->tempus + restat * 1.001f,
        o->matrices);
    p = o->pondus * o->pondus * (3.0f - 2.0f * o->pondus);
    /* posituris prope similibus, aut brevissime: lineae satis sunt */
    per (n = ZEPHYRUM; p < 1.0f && n < l->statua->nodorum; n++)
    {
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            o->matrices[n].e[k] = l->matrices[n].e[k]
                + (o->matrices[n].e[k] - l->matrices[n].e[k]) * p;
        }
    }
    l->matrices = o->matrices;
    l->sphaerae = NIHIL;
    redde VERUM;
}
