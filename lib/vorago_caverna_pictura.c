/* vorago_caverna_pictura.c - vide vorago_caverna_pictura.h */

#include "vorago_caverna_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "vorago_oculus.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define TONI          IV
#define ORDINES       V           /* parietis picti */
#define PARIES_PICTUS 1.15f       /* altitudo per radium */
#define FUNDI_CIRCULI VI
#define SAXA_ORAE     XXXIV
#define UMBRARUM_FINIS 5.9f     /* per radium */
#define AURORA            40.0f   /* gradus: tenebrae -> lux */

structura VoragoCavernaPictura {
         VoragoPictura* campi;
                Statua* antrum;
    StereometriaMatrix* matrices;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior vacuum
_quadrum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}

/* paries intus videtur; foris nihil est, ergo oculus per eum spectat */
interior vacuum
_parietes_addere (
            StatuaStructor* s,
    constans VoragoCaverna* c,
                       s32  toni[ORDINES][TONI],
                      Sors* sors)
{
    f32 altitudo = c->radius * PARIES_PICTUS;
    i32 k;
    i32 o;

    per (k = ZEPHYRUM; k < VORAGO_CAVERNAE_LATERA; k++)
    {
        per (o = ZEPHYRUM; o < ORDINES; o++)
        {
            f32 y0 = altitudo * (f32)o / (f32)ORDINES;
            f32 y1 = altitudo * (f32)(o + I) / (f32)ORDINES;

            StereometriaVector a = vorago_cavernae_angulus(c, k, y0);
            StereometriaVector b = vorago_cavernae_angulus(c, k + I,
                y0);
            StereometriaVector d = vorago_cavernae_angulus(c, k + I,
                y1);
            StereometriaVector e = vorago_cavernae_angulus(c, k, y1);
            StereometriaVector m = stereometria_miscere(a, b, 0.5f);
            StereometriaVector n = stereometria_miscere(e, d, 0.5f);

            _quadrum_addere(s, toni[o][sors_f32(sors) > 0.5f],
                a, m, n, e, stereometria_scalare(m, 3.0f));
            _quadrum_addere(s, toni[o][II + (sors_f32(sors) > 0.5f)],
                m, b, d, n, stereometria_scalare(m, 3.0f));
        }
    }
}

interior vacuum
_fundum_addere (
            StatuaStructor* s,
    constans VoragoCaverna* c)
{
                   s32 materiae[FUNDI_CIRCULI];
    StereometriaVector infra = _v(0.0f, -10.0f, 0.0f);
                   i32 k;
                   i32 o;

    per (o = ZEPHYRUM; o < FUNDI_CIRCULI; o++)
    {
        f32 lux = 1.0f - 0.55f * (f32)o / (f32)(FUNDI_CIRCULI - I);

        materiae[o] = statua_structor_materia(s, 150.0f * lux,
            132.0f * lux, 112.0f * lux, FALSUM);
    }
    per (k = ZEPHYRUM; k < VORAGO_CAVERNAE_LATERA; k++)
    {
        StereometriaVector a = vorago_cavernae_angulus(c, k, 0.0f);
        StereometriaVector b = vorago_cavernae_angulus(c, k + I, 0.0f);

        per (o = ZEPHYRUM; o < FUNDI_CIRCULI; o++)
        {
            f32 r0 = (f32)o / (f32)FUNDI_CIRCULI;
            f32 r1 = (f32)(o + I) / (f32)FUNDI_CIRCULI;

            statua_structor_triangulum(s, materiae[o],
                stereometria_scalare(a, r0), stereometria_scalare(a,
                r1), stereometria_scalare(b, r1), infra, NIHIL);
            si (o > ZEPHYRUM)
            {
                statua_structor_triangulum(s, materiae[o],
                    stereometria_scalare(a, r0),
                    stereometria_scalare(b, r1),
                    stereometria_scalare(b, r0), infra, NIHIL);
            }
        }
    }
}

interior Statua*
_antrum_struere (
                   Piscina* piscina,
    constans VoragoCaverna* c)
{
    StatuaStructor* s  = statua_structor_creare(piscina);
               s32  toni[ORDINES][TONI];
               s32  saxum;
              Sors  sors;
            Statua* statua;
               i32  k;
               i32  o;

    si (!s)
    {
        redde NIHIL;
    }
    sors_seminare(&sors, XLI, ZEPHYRUM);
    per (o = ZEPHYRUM; o < ORDINES; o++)
    {
        per (k = ZEPHYRUM; k < TONI; k++)
        {
            f32 lux = (0.78f - 0.14f * (f32)o) * (0.88f
                + 0.08f * (f32)k);

            toni[o][k] = statua_structor_materia(s, 122.0f * lux,
                108.0f * lux, 104.0f * lux, FALSUM);
        }
    }
    saxum = statua_structor_materia(s, 34.0f, 30.0f, 32.0f, FALSUM);
    _parietes_addere(s, c, toni, &sors);
    _fundum_addere(s, c);
    per (k = ZEPHYRUM; k < SAXA_ORAE; k++)
    {
        f32 a        = (f32)k * 2.0f * PI / (f32)SAXA_ORAE;
        f32 mensura  = c->radius * (0.14f + 0.12f * sors_f32(&sors));
        f32 y        = c->radius * PARIES_PICTUS;
        f32 r        = c->radius + y * 0.6f + mensura * 0.55f;

        /* ante oculum nulla: acervum celarent */
        si (sin((f64)a) > 0.3)
        {
            perge;
        }

        statua_structor_gleba(s, saxum, _v((f32)cos((f64)a) * r, y,
            (f32)sin((f64)a) * r), _v(mensura, mensura * 0.8f, mensura),
            0.3f, k);
    }
    statua = statua_structor_finire(s);
    per (k = ZEPHYRUM; statua && k < statua->materiarum; k++)
    {
        statua->materiae[k].sine_umbra = VERUM;
    }
    redde statua;
}

VoragoCavernaPictura*
vorago_caverna_pictura_creare (
                   Piscina* piscina,
    constans VoragoCaverna* caverna,
             VoragoPictura* campi)
{
    VoragoCavernaPictura* p;

    p = (VoragoCavernaPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    p->campi   = campi;
    p->antrum  = _antrum_struere(piscina, caverna);
    si (!p->antrum)
    {
        redde NIHIL;
    }
    p->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, p->antrum->nodorum * magnitudo(StereometriaMatrix),
        VIII);
    si (!p->matrices)
    {
        redde NIHIL;
    }
    statua_positura(p->antrum, -I, 0.0f, p->matrices);
    redde p;
}

vacuum
vorago_caverna_pictura_dimittere (
    VoragoCavernaPictura* p,
           StatuaPictrix* sp)
{
    statua_pictrix_dimittere(sp, p->antrum);
}

vacuum
vorago_cavernae_visus_capere (
    constans VoragoCaverna* c,
        VoragoCavernaVisus* visus)
{
    i32 k;

    visus->missa = c->missa;
    per (k = ZEPHYRUM; k < c->missa; k++)
    {
        visus->situs[c->ordo[k]] = corpora_situs(c->mundus,
            c->corpora[c->ordo[k]]);
    }
}

interior StatuaPictrixLux
_lux (
    constans VoragoCaverna* c,
                       f32  tempus)
{
    StatuaPictrixLux lux   = statua_pictrix_lux_ordinaria();
                 f32 pars  = tempus < AURORA ? tempus / AURORA : 1.0f;
                 i32 k;

    lux.sol[ZEPHYRUM]  = 3.4f * pars;
    lux.sol[I]         = 2.9f * pars;
    lux.sol[II]        = 2.2f * pars;
    per (k = ZEPHYRUM; k < III; k++)
    {
        lux.zenith[k]   = 0.0f;
        lux.horizon[k]  = 0.0f;
        lux.nebula[k]   = 0.0f;
        lux.caelum[k]   *= 0.35f * pars;
        lux.humus[k]    *= 0.35f * pars;
    }
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = c->radius * UMBRARUM_FINIS;
    lux.marginum_umbra      = 0.45f;
    redde lux;
}

b32
vorago_caverna_pingere (
           VoragoCavernaPictura* p,
                  StatuaLocatae* index,
                  StatuaPictrix* sp,
         constans VoragoCaverna* c,
    constans VoragoCavernaVisus* prior,
                            f32  pars,
                            i32  latitudo,
                            i32  altitudo,
            StatuaPictrixNumeri* numeri)
{
        StatuaOculus oculus;
    StatuaPictrixLux lux;
        StatuaLocata antrum;
                 f32 tempus = c->gradus > ZEPHYRUM
                     ? (f32)(c->gradus - I) + pars : 0.0f;
                 i32 k;

    statua_locatae_vacare(index);
    memset(&antrum, ZEPHYRUM, magnitudo(antrum));
    antrum.statua    = p->antrum;
    antrum.matrices  = p->matrices;
    antrum.locatio   = stereometria_identitas();
    (vacuum)statua_locatae_addere(index, &antrum);
    per (k = ZEPHYRUM; k < c->missa; k++)
    {
        CorporaSitus nunc = corpora_situs(c->mundus,
            c->corpora[c->ordo[k]]);

        vorago_pictura_rem_locare(p->campi, index, c->ordo[k],
            k < prior->missa ? &prior->situs[c->ordo[k]] : &nunc, &nunc,
            pars);
    }
    oculus  = vorago_oculus_cavernae(c->radius, tempus);
    lux     = _lux(c, tempus);
    redde statua_locatae_parare(index, sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
            ZEPHYRUM, latitudo, altitudo, &lux, numeri);
}
