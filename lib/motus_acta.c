/* motus_acta.c - vide motus_acta.h */

#include "motus_acta.h"
#include <math.h>
#include <string.h>

#define TACTUS_ALTITUDO  0.012f   /* pars altitudinis figurae */
#define LAPSUS_ALTITUDO  0.007f   /* altius pes iam volat */
#define IACET_ALTITUDO   0.55f    /* pelvis infra: figura iacet */
#define CURSUS_MINIMUS   0.4f     /* pes stans cum solo saltem ita it */
#define PUNCTUM_IUXTA    0.006f   /* puncta quae una tangunt */

nomen structura {
    constans character* fragmentum;
                   i32  natura;
} NaturaTituli;

/* primum fragmentum quod in titulo est valet */
hic_manens constans NaturaTituli NATURAE[] = {
    { "takeoff", ZEPHYRUM },
    { "land", MOTUS_SOLUM },
    { "somersault", ZEPHYRUM },
    { "air_dash", ZEPHYRUM },
    { "tread", MOTUS_CIRCULUS },
    { "breast", MOTUS_CIRCULUS },
    { "swim", MOTUS_CIRCULUS },
    { "ledge", ZEPHYRUM },
    { "grab", ZEPHYRUM },
    { "lunge", ZEPHYRUM },
    { "hang", MOTUS_CIRCULUS },
    { "climb", MOTUS_CIRCULUS },
    { "shuffle", MOTUS_CIRCULUS },
    { "fall", MOTUS_CIRCULUS },
    { "stomp_drop", MOTUS_CIRCULUS },
    { "stomp_windup", ZEPHYRUM },
    { "leap", ZEPHYRUM },
    { "carry", MOTUS_CIRCULUS | MOTUS_SOLUM | MOTUS_ITER },
    { "hold", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "idle", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "walk", MOTUS_CIRCULUS | MOTUS_SOLUM | MOTUS_ITER },
    { "run", MOTUS_CIRCULUS | MOTUS_SOLUM | MOTUS_ITER },
    { "hug", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "bake", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "knead", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "sell", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "buy", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "draw", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "talk", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "dizzy", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "tired", MOTUS_CIRCULUS | MOTUS_SOLUM },
    { "whirl", MOTUS_CIRCULUS | MOTUS_SOLUM }
};

interior b32
_continet (
                chorda  titulus,
    constans character* f)
{
    memoriae_index l = strlen(f);
    memoriae_index k;

    per (k = ZEPHYRUM; k + l <= (memoriae_index)titulus.mensura; k++)
    {
        si (memcmp(titulus.datum + k, f, l) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

i32
motus_naturam_coniicere (
    chorda titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(NATURAE)
        / magnitudo(NATURAE[ZEPHYRUM])); k++)
    {
        si (_continet(titulus, NATURAE[k].fragmentum))
        {
            redde NATURAE[k].natura;
        }
    }
    redde MOTUS_SOLUM;
}

b32
motus_acta_parare (
              MotusActa* a,
      constans Sceletus* sceletus,
     constans character* titulus,
                    i32  natura,
                    f32  intervallum,
                    i32  capacitas,
                Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->sceletus     = sceletus;
    a->titulus      = titulus;
    a->natura       = natura;
    a->intervallum  = intervallum;
    a->capacitas    = capacitas;
    a->matrices = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        (memoriae_index)capacitas * sceletus->statua->nodorum
            * magnitudo(StereometriaMatrix));
    redde a->matrices != NIHIL && capacitas > ZEPHYRUM
        && intervallum > 0.0f;
}

b32
motus_acta_addere (
                      MotusActa* a,
    constans StereometriaMatrix* matrices)
{
    memoriae_index n = a->sceletus->statua->nodorum;

    si (a->quadra >= a->capacitas)
    {
        redde FALSUM;
    }
    memcpy(a->matrices + (memoriae_index)a->quadra * n, matrices, n
        * magnitudo(StereometriaMatrix));
    a->quadra++;
    redde VERUM;
}

constans StereometriaMatrix*
motus_acta_quadrum (
    constans MotusActa* a,
                   i32  quadrum)
{
    redde a->matrices + (memoriae_index)quadrum
        * a->sceletus->statua->nodorum;
}

/* motus plantae a quadro @k ad proximum: medium punctorum quae in
 * ambobus imae sunt. Pes qui a calce ad digitos volvitur sic non
 * labitur, quamquam locus tactus procedit */
interior vacuum
_plantam_sequi (
    MotusActa* a,
          i32  k,
          i32  latus)
{
              constans Sceletus* s = a->sceletus;
    constans StereometriaMatrix* m = motus_acta_quadrum(a, k);
    constans StereometriaMatrix* p = motus_acta_quadrum(a, k + I
        < a->quadra ? k + I : k);
                    MotusTactus* t      = &a->tactus[k];
                            f32  finis  = PUNCTUM_IUXTA * s->altitudo;
                            f32  imum   = a->habitus[k].imum[latus];
                            f32  imum_p = a->habitus[k + I < a->quadra
                                ? k + I : k].imum[latus];
             StereometriaVector v = stereometria_vector(0.0f, 0.0f,
                 0.0f);
             StereometriaVector l = v;
                            f32 n = 0.0f;
                            f32 j = 0.0f;
                            i32 q;

    per (q = ZEPHYRUM; q < s->solearum[latus]; q++)
    {
        StereometriaVector x = sceletus_soleam_locare(s, m, latus, q);
        StereometriaVector y;

        si (x.y > imum + finis)
        {
            perge;
        }
        l = stereometria_addere(l, x);
        n += 1.0f;
        y = sceletus_soleam_locare(s, p, latus, q);
        si (y.y <= imum_p + finis)
        {
            v = stereometria_addere(v, stereometria_subtrahere(y, x));
            j += 1.0f;
        }
    }
    t->soleae[latus] = n > 0.0f ? stereometria_scalare(l, 1.0f / n) : l;
    t->velocitas[latus] = j > 0.0f ? stereometria_scalare(v, 1.0f / (j
        * a->intervallum)) : stereometria_vector(0.0f, 0.0f, 0.0f);
    t->velocitas[latus].y = 0.0f;
}

/* k-tus ordine valor; @v miscetur */
interior f32
_medianum (
    f32* v,
    i32  n)
{
    i32 a;
    i32 b;

    per (a = I; a < n; a++)
    {
        f32 x = v[a];

        per (b = a; b > ZEPHYRUM && v[b - I] > x; b--)
        {
            v[b] = v[b - I];
        }
        v[b] = x;
    }
    redde n ? v[n / II] : 0.0f;
}

/* velocitas soli ex pedibus tangentibus; @x, @z: loci miscendi */
interior vacuum
_solum_aestimare (
    MotusActa* a,
          f32* x,
          f32* z)
{
    i32 n = ZEPHYRUM;
    i32 k;
    i32 l;

    a->solum = stereometria_vector(0.0f, 0.0f, 0.0f);
    si (!(a->natura & MOTUS_ITER))
    {
        redde;
    }
    per (k = ZEPHYRUM; k + I < a->quadra; k++)
    {
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            si (a->tactus[k].tangit[l] && a->tactus[k + I].tangit[l])
            {
                x[n] = a->tactus[k].velocitas[l].x;
                z[n] = a->tactus[k].velocitas[l].z;
                n++;
            }
        }
    }
    a->solum.x = _medianum(x, n);
    a->solum.z = _medianum(z, n);
}

/* in gressu pes qui prope solum PROCEDIT volat, non stat: tactus
 * tollitur, si alter pes interim stat */
interior vacuum
_volantes_demere (
    MotusActa* a)
{
    f32 q = stereometria_productum(a->solum, a->solum);
    i32 k;
    i32 l;

    per (k = ZEPHYRUM; k + I < a->quadra; k++)
    {
        b32 volat[SCELETUS_LATERA];

        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            volat[l] = stereometria_productum(a->tactus[k].velocitas[l],
                a->solum) < CURSUS_MINIMUS * q;
        }
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            si (   volat[l] && !volat[I - l]
                && a->tactus[k].tangit[I - l])
            {
                a->tactus[k].tangit[l] = FALSUM;
            }
        }
    }
}

interior b32
_iacet (
    constans MotusActa* a,
                   i32  k)
{
    s32 n = a->sceletus->nodi[SCELETUS_CRUS];

    redde n >= ZEPHYRUM && a->habitus[k].loci[SCELETUS_CRUS].y
        < IACET_ALTITUDO * a->sceletus->quies[n].e[XIII];
}

b32
motus_acta_finire (
    MotusActa* a,
      Piscina* piscina)
{
    constans Sceletus* s      = a->sceletus;
                  f32  finis  = TACTUS_ALTITUDO * s->altitudo;
                  f32* x;
                  f32* z;
                  i32  k;
                  i32  l;

    a->habitus = (SceletusHabitus*)piscina_conari_allocare(piscina,
        (memoriae_index)a->capacitas * magnitudo(SceletusHabitus));
    a->tactus = (MotusTactus*)piscina_conari_allocare(piscina,
        (memoriae_index)a->capacitas * magnitudo(MotusTactus));
    x = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)a->capacitas * IV * magnitudo(f32));
    si (!a->habitus || !a->tactus || !x || a->quadra == ZEPHYRUM)
    {
        redde FALSUM;
    }
    z = x + (memoriae_index)II * a->capacitas;
    memset(a->tactus, ZEPHYRUM, (memoriae_index)a->capacitas
        * magnitudo(MotusTactus));
    per (k = ZEPHYRUM; k < a->quadra; k++)
    {
        sceletus_habitum_metiri(s, motus_acta_quadrum(a, k),
            &a->habitus[k]);
    }
    per (k = ZEPHYRUM; k < a->quadra; k++)
    {
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            _plantam_sequi(a, k, l);
            a->tactus[k].tangit[l] = (a->natura & MOTUS_SOLUM)
                && s->solearum[l] > ZEPHYRUM
                && a->habitus[k].imum[l] < finis;
        }
    }
    _solum_aestimare(a, x, z);
    si (a->natura & MOTUS_ITER)
    {
        _volantes_demere(a);
        _solum_aestimare(a, x, z);
    }
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        StereometriaVector via = stereometria_vector(0.0f, 0.0f, 0.0f);

        per (k = I; k < a->quadra; k++)
        {
            si (   !a->tactus[k].tangit[l]
                || !a->tactus[k - I].tangit[l]
                || a->habitus[k].imum[l] > LAPSUS_ALTITUDO * s->altitudo
                || _iacet(a, k))
            {
                via = stereometria_vector(0.0f, 0.0f, 0.0f);
                perge;
            }
            via = stereometria_addere(via, stereometria_scalare(
                stereometria_subtrahere(a->tactus[k - I].velocitas[l],
                    a->solum), a->intervallum));
            a->tactus[k].lapsus[l] = stereometria_longitudo(via);
        }
    }
    redde VERUM;
}

b32
motus_acta_ex_cyclo (
              MotusActa* a,
      constans Sceletus* sceletus,
                    s32  cyclus,
     constans character* titulus,
                    i32  natura,
                Piscina* piscina)
{
        constans Statua* statua = sceletus->statua;
     StereometriaMatrix* m;
                    f32  duratio;
                    i32  gradus;
                    i32  k;

    si (cyclus < ZEPHYRUM || (i32)cyclus >= statua->cyclorum)
    {
        redde FALSUM;
    }
    duratio  = statua->cycli[cyclus].duratio;
    gradus   = (i32)(duratio * MOTUS_FREQUENTIA + 0.5f);
    gradus   = gradus ? gradus : I;
    m = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        (memoriae_index)statua->nodorum
            * magnitudo(StereometriaMatrix));
    si (!m || !motus_acta_parare(a, sceletus, titulus, natura, duratio
        > 0.0f ? duratio / (f32)gradus : 1.0f / MOTUS_FREQUENTIA,
        gradus + I, piscina))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k <= gradus; k++)
    {
        /* statua_positura tempus per durationem involvit: quadrum
         * ultimum paulo ante finem sumitur, ne initium redeat */
        statua_positura(statua, cyclus, k < gradus ? a->intervallum
            * (f32)k : duratio * 0.99999f, m);
        (vacuum)motus_acta_addere(a, m);
    }
    redde motus_acta_finire(a, piscina);
}
