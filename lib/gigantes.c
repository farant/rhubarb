/* gigantes.c - vide gigantes.h */

#include "gigantes.h"
#include <math.h>
#include <string.h>

#define INTERVALLUM  0.85f        /* inter positos, per altitudinem */
#define DIREMPTIO    1.45f        /* inter media, per latitudinem */
#define MORA_VICIS   0.45f        /* inter initia oppugnationum */
#define CORPUS       1.0f         /* radius: clivos non timet */
#define SEDES_BINI   3.4f         /* in conclavi: a muro longius */


/* ==================================================
 * Adiutoria
 * ================================================== */

interior b32
_vivit (
    constans Gigas* g)
{
    redde g->adest && g->actus != GIGAS_MORITUR;
}

/* mores uniuscuiusque: plures minus vitae habent et minus relinquunt */
interior GigasMores
_mores_singulorum (
    constans GigasMores* mores,
                    i32  numerus)
{
    GigasMores m = *mores;

    si (numerus > I)
    {
        m.vita = (s32)((f32)mores->vita * (numerus > II
            ? mores->vita_ternorum : mores->vita_binorum) + 0.5f);
        m.corda = mores->corda > I ? I : mores->corda;
    }
    redde m;
}

/* quot simul oppugnent: duobus unus, donec unus eorum saevire incipit;
 * tribus duo */
interior i32
_vices (
    constans Gigantes* grex)
{
    i32 vivi = gigantes_vivi(grex);
    i32 k;

    si (vivi != II)
    {
        redde vivi > II ? II : I;
    }
    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        si (_vivit(&grex->singuli[k]) && grex->singuli[k].gradus >= II)
        {
            redde II;
        }
    }
    redde I;
}

/* corpora viva, nec volantia nec currentia, inter se pelluntur */
interior vacuum
_dirimere (
               Gigantes* grex,
                  Pugna* p,
    constans GigasMores* m)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < grex->numerus; j++)
    {
        per (k = j + I; k < grex->numerus; k++)
        {
            PugnaCreatura* a    = &p->creaturae[grex->singuli[j].index];
            PugnaCreatura* b    = &p->creaturae[grex->singuli[k].index];
                      f32  x    = b->x - a->x;
                      f32  z    = b->z - a->z;
                      f32  l    = (f32)sqrt((f64)(x * x + z * z));
                      f32  d    = DIREMPTIO * a->scala - l;
                      f32  a_y  = a->y;
                      f32  b_y  = b->y;

            si (   d <= 0.0f || !_vivit(&grex->singuli[j])
                || !_vivit(&grex->singuli[k])
                || grex->singuli[j].altum > 0.0f
                || grex->singuli[k].altum > 0.0f)
            {
                perge;
            }
            si (l < 0.01f)
            {
                x = 1.0f;
                z = 0.0f;
                l = 1.0f;
            }
            d *= 0.16f / l;
            (vacuum)pugna_corpus_movere(p, &a->x, &a_y, &a->z, CORPUS,
                m->altitudo * 0.9f, -x * d, 0.0f, -z * d);
            (vacuum)pugna_corpus_movere(p, &b->x, &b_y, &b->z, CORPUS,
                m->altitudo * 0.9f, x * d, 0.0f, z * d);
        }
    }
}


/* ==================================================
 * Publica
 * ================================================== */

b32
gigantes_ponere (
               Gigantes* grex,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  numerus,
                    f32  x,
                    f32  z,
                    f32  ante_x,
                    f32  ante_z)
{
    GigasMores m;
           i32 k;

    memset(grex, ZEPHYRUM, magnitudo(*grex));
    numerus = numerus < I ? I : (numerus > GIGANTES_MAXIMI
        ? GIGANTES_MAXIMI : numerus);
    m = _mores_singulorum(mores, numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 latus = ((f32)k - 0.5f * (f32)(numerus - I)) * INTERVALLUM
            * m.altitudo;

        si (!gigas_ponere(&grex->singuli[k], pugna, pugnae, &m,
            x + ante_z * latus, z - ante_x * latus, ante_x, ante_z))
        {
            grex->numerus = k;
            gigantes_tollere(grex, pugna);
            redde FALSUM;
        }
        /* alius alium petit, si duo ludunt */
        grex->singuli[k].petitus = k % pugna->athletarum;
    }
    grex->numerus = numerus;
    redde VERUM;
}

vacuum
gigantes_fines_ponere (
    Gigantes* grex,
         f32  minimum_x,
         f32  maximum_x,
         f32  minimum_z,
         f32  maximum_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        gigas_fines_ponere(&grex->singuli[k], minimum_x, maximum_x,
            minimum_z, maximum_z);
    }
}

vacuum
gigantes_visum_ponere (
    Gigantes* grex,
         f32  visus,
         f32  finis)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        grex->singuli[k].visus        = visus;
        grex->singuli[k].visus_finis  = finis;
    }
}

vacuum
gigantes_tollere (
    Gigantes* grex,
       Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        gigas_tollere(&grex->singuli[k], pugna);
    }
    memset(grex, ZEPHYRUM, magnitudo(*grex));
}

vacuum
gigantes_curare (
               Gigantes* grex,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  dt)
{
    GigasMores m          = _mores_singulorum(mores, grex->numerus);
           i32 vices      = _vices(grex);
           i32 oppugnant  = ZEPHYRUM;
           b32 vigilat    = FALSUM;
           i32 j;
           i32 k;

    grex->mora = grex->mora > dt ? grex->mora - dt : 0.0f;
    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        constans Gigas* g = &grex->singuli[k];

        oppugnant  += _vivit(g) && gigas_oppugnat(g) ? I : ZEPHYRUM;
        vigilat    = vigilat || g->actus == GIGAS_SURGIT;
    }
    per (j = ZEPHYRUM; j < grex->numerus; j++)
    {
        Gigas* g;
          b32  prius;

        /* qui primus eligit per gradum mutatur */
        k      = (j + pugna->passus) % grex->numerus;
        g      = &grex->singuli[k];
        prius  = gigas_oppugnat(g);
        si (grex->numerus > I)
        {
            g->cedit = oppugnant >= vices || grex->mora > 0.0f;
            si (vigilat && g->actus == GIGAS_DORMIT)
            {
                g->visus = 0.0f;
            }
        }
        gigas_curare(g, pugna, pugnae, &m, dt);
        si (!prius && gigas_oppugnat(g))
        {
            oppugnant++;
            grex->mora = MORA_VICIS;
        }
    }
    si (grex->numerus > I)
    {
        _dirimere(grex, pugna, &m);
    }
}

b32
gigantes_dormiunt (
    constans Gigantes* grex)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        si (grex->singuli[k].actus != GIGAS_DORMIT)
        {
            redde FALSUM;
        }
    }
    redde grex->numerus > ZEPHYRUM;
}

b32
gigantes_integri (
    constans Gigantes* grex)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        si (grex->singuli[k].vita != grex->singuli[k].vita_summa)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
gigantes_vivi (
    constans Gigantes* grex)
{
    i32 vivi = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        vivi += _vivit(&grex->singuli[k]) ? I : ZEPHYRUM;
    }
    redde vivi;
}

b32
gigantes_victi (
    constans Gigantes* grex)
{
    redde grex->numerus > ZEPHYRUM && gigantes_vivi(grex) == ZEPHYRUM;
}

b32
gigantes_ceciderunt (
    constans Gigantes* grex)
{
    i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        si (!grex->singuli[k].cecidit)
        {
            redde FALSUM;
        }
    }
    redde grex->numerus > ZEPHYRUM;
}


/* ==================================================
 * Conclave proprium
 * ================================================== */

vacuum
gigantes_incipere (
               Gigantes* grex,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  numerus,
                    i32  athletarum,
                    i64  semen)
{
    f32 r = 0.70710678f;

    memset(grex, ZEPHYRUM, magnitudo(*grex));
    gigas_incipere(&grex->singuli[ZEPHYRUM], pugna, pugnae, mores,
        athletarum, semen);
    grex->numerus = I;
    si (numerus < II)
    {
        redde;
    }
    gigantes_tollere(grex, pugna);
    /* series vacua est: locus semper datur */
    (vacuum)gigantes_ponere(grex, pugna, pugnae, mores, numerus,
        SEDES_BINI * GIGAS_SEDES_X, SEDES_BINI * GIGAS_SEDES_Z,
        -r * GIGAS_SEDES_X, -r * GIGAS_SEDES_Z);
    gigantes_fines_ponere(grex, -GIGAS_LATITUDO * 0.5f,
        GIGAS_LATITUDO * 0.5f, -GIGAS_PROFUNDITAS * 0.5f,
        GIGAS_PROFUNDITAS * 0.5f);
}

vacuum
gigantes_socium_ponere (
               Gigantes* grex,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    b32  adest)
{
    GigasMores m           = _mores_singulorum(mores, grex->numerus);
           i32 athletarum  = pugna->athletarum;
           i32 k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
        /* athletam primus addit; ceteris vita sola mutatur */
        pugna->athletarum = athletarum;
        gigas_socium_ponere(&grex->singuli[k], pugna, pugnae, &m, adest);
    }
}

vacuum
gigantes_gradi (
                 Gigantes* grex,
                    Pugna* pugna,
      constans PugnaMores* pugnae,
      constans GigasMores* mores,
   constans PugnaVoluntas* voluntates,
                      f32  dt)
{
    pugna_gradi(pugna, pugnae, voluntates, dt);
    gigantes_curare(grex, pugna, pugnae, mores, dt);
    gigas_exitum_curare(&grex->singuli[ZEPHYRUM], pugna, pugnae,
        gigantes_ceciderunt(grex), dt);
}

i32
gigantes_signatura (
    constans Gigantes* grex)
{
    i32 summa = gigas_signatura(&grex->singuli[ZEPHYRUM]);
    i32 k;

    per (k = I; k < grex->numerus; k++)
    {
        summa = (summa * 16777619u) ^ gigas_signatura(&grex->singuli[k]);
    }
    redde summa;
}

PugnaVoluntas
gigantes_automaton (
      constans Gigantes* grex,
         constans Pugna* pugna,
    constans GigasMores* mores,
                    i32  athleta)
{
     constans PugnaAthleta* a       = &pugna->athletae[athleta];
             PugnaVoluntas  v;
                       f32  optima    = 0.0f;
                       i32  electus   = ZEPHYRUM;
                       b32  inventus  = FALSUM;
                       i32  k;

    per (k = ZEPHYRUM; k < grex->numerus; k++)
    {
                constans Gigas* g = &grex->singuli[k];
        constans PugnaCreatura* c = &pugna->creaturae[g->index];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  d = x * x + z * z;

        si (!_vivit(g))
        {
            perge;
        }
        si (   grex->numerus > I
            && gigas_automaton_vitat(g, pugna, mores, athleta, &v))
        {
            redde v;
        }
        d *= gigas_apertus(g) ? 0.2f : 1.0f;
        si (!inventus || d < optima)
        {
            optima    = d;
            electus   = k;
            inventus  = VERUM;
        }
    }
    redde gigas_automaton(&grex->singuli[electus], pugna, mores, athleta);
}
