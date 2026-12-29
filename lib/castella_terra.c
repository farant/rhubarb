/* castella_terra.c - castellum in terra positum; vide caput */

#include "castella_terra.h"
#include "castella_statua.h"
#include "muri.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

CastellaTerraPraecepta
castella_terra_praecepta_ordinaria (
    vacuum)
{
    CastellaTerraPraecepta p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.praecepta  = castella_praecepta_ordinaria();
    p.aetas      = X;
    p.rudera     = LV;
    p.lapis      = CASTELLA_LAPIS_GRANITUM;
    redde p;
}

f32
castella_terra_spatium (
    constans Castellum* castellum,
                   f32  x,
                   f32  z)
{
    f64 optimum = 1.0e18;
    s32 i;
    s32 k;

    si (!castellum)
    {
        redde 1.0e9f;
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
        constans Murus* m = castellum->opera[i].murus;

        si (!m || !m->via)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* p = &m->locus[ZEPHYRUM][k];
                           f64  dimidium
                               =
                               m->via->segmenta[p->segmentum].crassitudo * 0.5;
            /* medium muri in loco: a facie exteriore intro */
            f64 d_x = (f64)x - (p->x + p->n_x * dimidium);
            f64 d_z = (f64)z - (p->z + p->n_z * dimidium);
            f64 d   = sqrt(d_x * d_x + d_z * d_z) - dimidium
                - m->passus * 0.5;

            si (d < optimum)
            {
                optimum = d;
            }
        }
    }
    redde optimum > 1.0e9 ? 1.0e9f : (f32)optimum;
}

/* vocationes formae positae: datum est Castellum */
interior f32
_formae_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans Castellum* c = (constans Castellum*)datum;
    /* castella_altitudo solum legit; forma MuriAltitudo non constans */
         CastellaSolum solum = c->solum;

    redde (f32)castella_altitudo(&solum, (f64)x, (f64)z);
}

interior f32
_formae_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    redde castella_terra_spatium((constans Castellum*)datum, x, z);
}

/* murus longissime a centro (facies exterior) */
interior f32
_extremum (
    constans Castellum* c)
{
    f64 maximum = 0.0;
    s32 i;
    s32 k;

    per (i = ZEPHYRUM; i < c->opera_numerus; i++)
    {
        constans Murus* m = c->opera[i].murus;

        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* p = &m->locus[ZEPHYRUM][k];
                           f64  d = sqrt(p->x * p->x + p->z * p->z);

            si (d > maximum)
            {
                maximum = d;
            }
        }
    }
    redde (f32)maximum;
}

/* murum unum in statuam: pictura aut superficies ambulanda */
interior Statua*
_statua (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                          Castellum* c,
                                s32  opus,
                                b32  gressus)
{
            StatuaStructor* s = statua_structor_creare(piscina);
    CastellaStatuaMateriae  materiae;
     constans CastellaOpus* o = &c->opera[opus];

    si (!s)
    {
        redde NIHIL;
    }
    si (gressus
        ? !castella_statua_materias_gressus(s, &materiae)
        : !castella_statua_materias_parare(s, praecepta->lapis,
            o->praecepta.fasciae && o->praecepta.lateres,
            praecepta->texturae, &materiae))
    {
        redde NIHIL;
    }
    si (!castella_statua_murum_addere(piscina, s, &materiae, o->murus,
        praecepta->rudera, o->praecepta.turris, castella_altitudo,
        &c->solum, NIHIL))
    {
        redde NIHIL;
    }
    /* murus totus lapsus sine ruderibus: statua nulla, non error */
    redde statua_structor_finire(s);
}

/* forma longinqua: muri omnes in statua una, materia una longinqua.
 * NIHIL si nihil stat (non error) */
interior Statua*
_statua_longinqua (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                          Castellum* c)
{
    StatuaStructor* s = statua_structor_creare(piscina);
            Statua* statua;
               s32  materia;
               s32  i;
               i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    materia = castella_statua_materia_longinqua(s, praecepta->lapis,
        praecepta->texturae);
    si (materia < ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < c->opera_numerus; i++)
    {
        si (!castella_statua_murum_longinquum_addere(s, materia,
            c->opera[i].murus, NIHIL))
        {
            redde NIHIL;
        }
    }
    statua = statua_structor_finire(s);
    per (k = ZEPHYRUM; statua && k < statua->materiarum; k++)
    {
        statua->materiae[k].longinqua = VERUM;
    }
    redde statua;
}

f32
castella_terra_extremum (
    constans Castellum* castellum)
{
    redde castellum ? _extremum(castellum) : 0.0f;
}

vacuum
castella_terra_formam_parare (
    constans Castellum* castellum,
                   f32  x,
                   f32  z,
                   f32  basis,
         TerrenumForma* forma)
{
    f32 extremum;

    si (!castellum || !forma)
    {
        redde;
    }
    extremum = _extremum(castellum);
    memset(forma, ZEPHYRUM, magnitudo(*forma));
    forma->altitudo          = _formae_altitudo;
    forma->spatium           = _formae_spatium;
    forma->datum             = castellum;
    forma->x                 = x;
    forma->z                 = z;
    forma->radius            = extremum + CASTELLA_TERRA_ULTRA;
    forma->margo             = CASTELLA_TERRA_MARGO;
    forma->basis             = basis;
    forma->spatium_rerum     = CASTELLA_TERRA_SPATIUM_RERUM;
    forma->spatium_graminis  = CASTELLA_TERRA_SPATIUM_GRAMINIS;
    forma->spatium_rupis     = CASTELLA_TERRA_SPATIUM_RUPIS;
    /* area intra muros: arbores aetate redeunt (gradus VII) */
    forma->area_rerum     = extremum;
    forma->spatium_areae  = CASTELLA_TERRA_SPATIUM_AREAE;
    forma->luxuria        = CASTELLA_TERRA_LUXURIA;
    si (castellum->porta)
    {
        forma->via_x       = (f32)castellum->porta_x;
        forma->via_z       = (f32)castellum->porta_z;
        forma->via_radius  = CASTELLA_TERRA_VIA_PORTAE;
    }
}

CastellaTerra*
castella_terra_struere (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                                f32  x,
                                f32  z,
                                f32  basis)
{
    CastellaTerra* t;
              s32  i;
              s32  aetas;

    si (   !piscina || !praecepta
        || praecepta->aetas < ZEPHYRUM
        || praecepta->aetas > MURI_AETATES
        || praecepta->lapis < ZEPHYRUM
        || praecepta->lapis >= CASTELLA_LAPIDES
        || praecepta->rudera < ZEPHYRUM || praecepta->rudera > C)
    {
        redde NIHIL;
    }
    t = (CastellaTerra*)piscina_conari_allocare(piscina,
        magnitudo(CastellaTerra));
    si (!t)
    {
        redde NIHIL;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->castellum = castella_struere(piscina, &praecepta->praecepta);
    si (!t->castellum)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < t->castellum->opera_numerus; i++)
    {
        Murus* m = t->castellum->opera[i].murus;

        si (!muri_incipere(m))
        {
            redde NIHIL;
        }
        per (aetas = I; aetas <= praecepta->aetas; aetas++)
        {
            si (!muri_aetatem_agere(m))
            {
                redde NIHIL;
            }
        }
    }
    t->numerus   = t->castellum->opera_numerus;
    t->x         = x;
    t->z         = z;
    t->extremum  = _extremum(t->castellum);
    t->radius    = t->extremum + CASTELLA_TERRA_ULTRA;
    t->margo     = CASTELLA_TERRA_MARGO;
    t->basis     = basis;
    t->locatio = stereometria_translatio(stereometria_vector(x,
        t->basis, z));
    si (praecepta->longinqua)
    {
        t->numerus              = I;
        t->picturae[ZEPHYRUM]   = _statua_longinqua(piscina, praecepta,
            t->castellum);
        redde t;
    }
    per (i = ZEPHYRUM; i < t->numerus; i++)
    {
        t->picturae[i]  = _statua(piscina, praecepta, t->castellum, i,
            FALSUM);
        t->gressus[i]   = _statua(piscina, praecepta, t->castellum, i,
            VERUM);
    }
    redde t;
}

CastellaTerra*
castella_terra_ponere (
                            Piscina* piscina,
    constans CastellaTerraPraecepta* praecepta,
                      TerrenumRegio* regio,
                                f32  x,
                                f32  z)
{
    CastellaTerra* t;
    TerrenumRegio  nuda;
              f32  basis;

    si (!regio)
    {
        redde NIHIL;
    }
    /* basis ex terra NUDA: forma prior regionis non valet */
    nuda = *regio;
    memset(nuda.formae, ZEPHYRUM, magnitudo(nuda.formae));
    basis = terrenum_altitudo_nuda(&nuda, x, z);
    si (basis < regio->aqua + CASTELLA_TERRA_SUPRA_AQUAM)
    {
        basis = regio->aqua + CASTELLA_TERRA_SUPRA_AQUAM;
    }
    t = castella_terra_struere(piscina, praecepta, x, z, basis);
    si (!t)
    {
        redde NIHIL;
    }
    castella_terra_formam_parare(t->castellum, x, z, t->basis,
        &regio->formae[ZEPHYRUM]);
    regio->formae[ZEPHYRUM].aetas_areae = (f32)praecepta->aetas;
    redde t;
}
