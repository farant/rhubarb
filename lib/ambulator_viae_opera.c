/* ambulator_viae_opera.c - vide ambulator_viae_opera.h */
#include "ambulator_viae_opera.h"
#include <math.h>
#include <string.h>

#define VIDENTUR      220.0f
#define ORA_LAPIDIS   1.35f      /* a margine viae */
#define INFINITUM     1.0e9f
#define VACUUM_ANTE   8.0f       /* ante caput pontis et post finem */
#define VACUUM_LATUS  1.6f       /* ultra marginem viae */
#define TEMPTAMINA    V

interior b32
_locare (
    AmbulatorViaeOpera* o,
               Piscina* piscina,
              ViaeOpus* opus,
                   f32  x,
                   f32  y,
                   f32  z,
                   f32  angulus,
                   f32  medium)
{
    AmbulatorViaeOpus* q = &o->opera[o->operum];

    q->opus      = *opus;
    q->locatio   = forma_locanda_locatio(&opus->pictura, x, y, z,
        angulus);
    q->sphaerae  = statua_sphaerae_partium(opus->pictura.statua,
        piscina);
    q->x = x + (f32)sin((f64)angulus) * medium;
    q->z = z + (f32)cos((f64)angulus) * medium;
    o->operum++;
    redde q->sphaerae != NIHIL;
}

interior b32
_transitus_struere (
                AmbulatorViaeOpera* o,
                           Piscina* piscina,
    constans TerrenumViaeTransitus* t,
              constans MuriMateria* texturae,
                               i32  semen)
{
    ViaeOpus opus;
         f32 d_x      = t->x1 - t->x0;
         f32 d_z      = t->z1 - t->z0;
         f32 angulus  = viae_operis_angulus(d_x, d_z);
         f32 dimidium   = (f32)sqrt((f64)(d_x * d_x + d_z * d_z))
             * 0.5f;
         b32 pons       = t->genus == ORBIS_TRANSITUS_PONS;

    si (pons ? !viae_pontem_struere(piscina, t, texturae, &opus)
        : !viae_vadum_struere(piscina, t, texturae, semen, &opus))
    {
        redde FALSUM;
    }
    si (pons)
    {
        o->pontium++;
        si (o->aperturarum < AMBULATOR_VIAE_APERTURAE)
        {
            TerrenumApertura* a = &o->aperturae[o->aperturarum++];

            a->x          = t->x0;
            a->z          = t->z0;
            a->foras_x    = d_x / (dimidium * 2.0f);
            a->foras_z    = d_z / (dimidium * 2.0f);
            a->retro      = VACUUM_ANTE;
            a->longitudo  = dimidium * 2.0f + VACUUM_ANTE;
            a->dimidium   = t->dimidium + VACUUM_LATUS;
            a->expansio   = 0.0f;
        }
    }
    alioquin
    {
        o->vadorum++;
    }
    redde _locare(o, piscina, &opus, t->x0, pons ? t->y0 : t->aqua,
        t->z0, angulus, dimidium);
}

/* distantiae biviorum a fine primo per vias plaustrorum */
interior f32*
_distantias_computare (
                   Piscina* piscina,
    constans AmbulatorViae* viae)
{
    constans OrbisViae* v = viae->viae;
                   f32* d = (f32*)piscina_allocare(piscina,
                       (memoriae_index)(v->biviorum + I)
                       * magnitudo(f32));
                   s32 k;
                   b32 mutata  = VERUM;

    si (!d)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < v->biviorum; k++)
    {
        d[k] = v->bivia[k].locus == ZEPHYRUM ? 0.0f : INFINITUM;
    }
    /* pauca bivia: laxatio donec nihil mutatur */
    dum (mutata)
    {
        mutata = FALSUM;
        per (k = ZEPHYRUM; k < v->viarum; k++)
        {
            constans OrbisVia* w = &v->viae[k];
                          f32  l;

            si (w->genus < (i32)ORBIS_VIA_COMMUNIS)
            {
                perge;
            }
            l = terrenum_vias_longitudo(viae->solum, k);
            si (d[w->caput] + l < d[w->finis] - 0.01f)
            {
                d[w->finis]  = d[w->caput] + l;
                mutata       = VERUM;
            }
            si (d[w->finis] + l < d[w->caput] - 0.01f)
            {
                d[w->caput]  = d[w->finis] + l;
                mutata       = VERUM;
            }
        }
    }
    redde d;
}

/* lapis @numerus iuxta viam @k, @iter unitates a capite, paulum moto
 * si ibi pons, aqua aut rupes est */
interior b32
_miliarium_ponere (
      AmbulatorViaeOpera* o,
                 Piscina* piscina,
  constans AmbulatorViae* viae,
  constans TerrenumRegio* regio,
    constans MuriMateria* texturae,
                     s32  k,
                     f32  iter,
                     s32  numerus)
{
    hic_manens constans f32 MOTUS[TEMPTAMINA] = {
        0.0f, 5.0f, -5.0f, 10.0f, -10.0f
    };
    s32 j;
    s32 latus;

    per (j = ZEPHYRUM; j < TEMPTAMINA * II; j++)
    {
        TerrenumViaeLocus via;
                 ViaeOpus opus;
                      f32 x;
                      f32 z;
                      f32 d_x;
                      f32 d_z;
                      f32 y;
                      f32 a;

        latus = (j & I) != ZEPHYRUM ? -I : I;
        si (!terrenum_vias_punctum(viae->solum, k, iter
            + MOTUS[j / II], &x, &z, &d_x, &d_z))
        {
            perge;
        }
        si (!terrenum_vias_quaerere(viae->solum, x, z, &via))
        {
            perge;
        }
        a = (via.dimidium + ORA_LAPIDIS) * (f32)latus;
        x += -d_z * a;
        z += d_x * a;
        y = terrenum_altitudo_nuda(regio, x, z);
        si (   (f32)fabs((f64)(y - via.altitudo)) > 1.0f
            || terrenum_aqua_loci(regio, x, z) > y - 0.3f
            || !terrenum_vias_quaerere(viae->solum, x, z, &via)
            || via.spatium < ORA_LAPIDIS * 0.7f)
        {
            perge;
        }
        si (!viae_miliarium_struere(piscina, numerus, texturae, &opus))
        {
            redde FALSUM;
        }
        o->miliariorum++;
        /* frons ad viam */
        redde _locare(o, piscina, &opus, x, y, z, viae_operis_angulus(
            d_z * (f32)latus, -d_x * (f32)latus), 0.0f);
    }
    redde VERUM;
}

interior b32
_miliaria_ponere (
      AmbulatorViaeOpera* o,
                 Piscina* piscina,
  constans AmbulatorViae* viae,
  constans TerrenumRegio* regio,
    constans MuriMateria* texturae)
{
    f32* d = _distantias_computare(piscina, viae);
    s32  k;

    si (!d)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < viae->viae->viarum; k++)
    {
        constans OrbisVia* w = &viae->viae->viae[k];
                      f32  l = terrenum_vias_longitudo(viae->solum, k);
                      f32  medium;
                      s32  n;
                      s32  e;

        si (   w->genus < (i32)ORBIS_VIA_COMMUNIS
            || d[w->caput] >= INFINITUM || d[w->finis] >= INFINITUM)
        {
            perge;
        }
        /* a capite usque ad punctum ubi via per finem brevior est */
        medium = (d[w->finis] + l - d[w->caput]) * 0.5f;
        per (e = ZEPHYRUM; e < II; e++)
        {
            f32 origo   = d[e == ZEPHYRUM ? w->caput : w->finis];
            f32 longum  = e == ZEPHYRUM ? medium : l - medium;

            per (n = (s32)(origo / AMBULATOR_MILIARIUM) + I;
                (f32)n * AMBULATOR_MILIARIUM < origo + longum
                    && n <= VIAE_MILIARIUM_MAXIMUM; n++)
            {
                f32 iter = (f32)n * AMBULATOR_MILIARIUM - origo;

                si (o->operum >= AMBULATOR_VIAE_OPERUM_MAXIMA)
                {
                    redde VERUM;
                }
                si (!_miliarium_ponere(o, piscina, viae, regio,
                    texturae, k, e == ZEPHYRUM ? iter : l - iter, n))
                {
                    redde FALSUM;
                }
            }
        }
    }
    redde VERUM;
}

b32
ambulator_viae_opera_parare (
      AmbulatorViaeOpera* o,
                 Piscina* piscina,
  constans AmbulatorViae* viae,
  constans TerrenumRegio* regio,
    constans MuriMateria* texturae)
{
    constans TerrenumViaeTransitus* t;
                               s32  numerus;
                               s32  k;

    si (!o)
    {
        redde FALSUM;
    }
    memset(o, ZEPHYRUM, magnitudo(*o));
    si (!piscina || !viae || !viae->viae || !viae->solum || !regio)
    {
        redde FALSUM;
    }
    t = terrenum_vias_transitus(viae->solum, &numerus);
    per (k = ZEPHYRUM; k < numerus
        && o->operum < AMBULATOR_VIAE_OPERUM_MAXIMA; k++)
    {
        /* transitus nimis brevis nihil accipit */
        (vacuum)_transitus_struere(o, piscina, &t[k], texturae,
            (i32)k * XVII + III);
    }
    redde _miliaria_ponere(o, piscina, viae, regio, texturae);
}

b32
ambulator_viae_opera_curare (
    AmbulatorViaeOpera* o,
                   f32  x,
                   f32  z)
{
    i32 novi[AMBULATOR_VIAE_OPERA_PROPE];
    i32 n = ZEPHYRUM;
    i32 k;
    b32 mutata;

    per (k = ZEPHYRUM; k < o->operum
        && n < AMBULATOR_VIAE_OPERA_PROPE; k++)
    {
        f32 d_x = o->opera[k].x - x;
        f32 d_z = o->opera[k].z - z;

        si (d_x * d_x + d_z * d_z < VIDENTUR * VIDENTUR)
        {
            novi[n++] = k;
        }
    }
    mutata = n != o->numerus || (n > ZEPHYRUM && memcmp(novi,
        o->indices, n * magnitudo(i32)) != ZEPHYRUM);
    si (!mutata)
    {
        redde FALSUM;
    }
    o->numerus = n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans AmbulatorViaeOpus* q = &o->opera[novi[k]];
                      StatuaLocata* l = &o->picturae[k];

        o->indices[k] = novi[k];
        memset(l, ZEPHYRUM, magnitudo(*l));
        l->statua      = q->opus.pictura.statua;
        l->matrices    = q->opus.pictura.matrices;
        l->sphaerae    = q->sphaerae;
        l->locatio     = q->locatio;
        o->gressus[k]  = q->opus.gressus;
    }
    redde VERUM;
}
