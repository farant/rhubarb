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
    constans Gigantes* gg)
{
    i32 vivi = gigantes_vivi(gg);
    i32 k;

    si (vivi != II)
    {
        redde vivi > II ? II : I;
    }
    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        si (_vivit(&gg->singuli[k]) && gg->singuli[k].gradus >= II)
        {
            redde II;
        }
    }
    redde I;
}

/* corpora viva, nec volantia nec currentia, inter se pelluntur */
interior vacuum
_dirimere (
               Gigantes* gg,
                  Pugna* p,
    constans GigasMores* m)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < gg->numerus; j++)
    {
        per (k = j + I; k < gg->numerus; k++)
        {
            PugnaCreatura* a    = &p->creaturae[gg->singuli[j].index];
            PugnaCreatura* b    = &p->creaturae[gg->singuli[k].index];
                      f32  x    = b->x - a->x;
                      f32  z    = b->z - a->z;
                      f32  l    = (f32)sqrt((f64)(x * x + z * z));
                      f32  d    = DIREMPTIO * a->scala - l;
                      f32  a_y  = a->y;
                      f32  b_y  = b->y;

            si (   d <= 0.0f || !_vivit(&gg->singuli[j])
                || !_vivit(&gg->singuli[k])
                || gg->singuli[j].altum > 0.0f
                || gg->singuli[k].altum > 0.0f)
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
               Gigantes* gg,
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

    memset(gg, ZEPHYRUM, magnitudo(*gg));
    numerus = numerus < I ? I : (numerus > GIGANTES_MAXIMI
        ? GIGANTES_MAXIMI : numerus);
    m = _mores_singulorum(mores, numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 latus = ((f32)k - 0.5f * (f32)(numerus - I)) * INTERVALLUM
            * m.altitudo;

        si (!gigas_ponere(&gg->singuli[k], pugna, pugnae, &m,
            x + ante_z * latus, z - ante_x * latus, ante_x, ante_z))
        {
            gg->numerus = k;
            gigantes_tollere(gg, pugna);
            redde FALSUM;
        }
        /* alius alium petit, si duo ludunt */
        gg->singuli[k].petitus = k % pugna->athletarum;
    }
    gg->numerus = numerus;
    redde VERUM;
}

vacuum
gigantes_fines_ponere (
    Gigantes* gg,
         f32  minimum_x,
         f32  maximum_x,
         f32  minimum_z,
         f32  maximum_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        gigas_fines_ponere(&gg->singuli[k], minimum_x, maximum_x,
            minimum_z, maximum_z);
    }
}

vacuum
gigantes_visum_ponere (
    Gigantes* gg,
         f32  visus,
         f32  finis)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        gg->singuli[k].visus        = visus;
        gg->singuli[k].visus_finis  = finis;
    }
}

vacuum
gigantes_tollere (
    Gigantes* gg,
       Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        gigas_tollere(&gg->singuli[k], pugna);
    }
    memset(gg, ZEPHYRUM, magnitudo(*gg));
}

vacuum
gigantes_curare (
               Gigantes* gg,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  dt)
{
    GigasMores m          = _mores_singulorum(mores, gg->numerus);
           i32 vices      = _vices(gg);
           i32 oppugnant  = ZEPHYRUM;
           b32 vigilat    = FALSUM;
           i32 j;
           i32 k;

    gg->mora = gg->mora > dt ? gg->mora - dt : 0.0f;
    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        constans Gigas* g = &gg->singuli[k];

        oppugnant  += _vivit(g) && gigas_oppugnat(g) ? I : ZEPHYRUM;
        vigilat    = vigilat || g->actus == GIGAS_SURGIT;
    }
    per (j = ZEPHYRUM; j < gg->numerus; j++)
    {
        Gigas* g;
          b32  prius;

        /* qui primus eligit per gradum mutatur */
        k      = (j + pugna->passus) % gg->numerus;
        g      = &gg->singuli[k];
        prius  = gigas_oppugnat(g);
        si (gg->numerus > I)
        {
            g->cedit = oppugnant >= vices || gg->mora > 0.0f;
            si (vigilat && g->actus == GIGAS_DORMIT)
            {
                g->visus = 0.0f;
            }
        }
        gigas_curare(g, pugna, pugnae, &m, dt);
        si (!prius && gigas_oppugnat(g))
        {
            oppugnant++;
            gg->mora = MORA_VICIS;
        }
    }
    si (gg->numerus > I)
    {
        _dirimere(gg, pugna, &m);
    }
}

b32
gigantes_dormiunt (
    constans Gigantes* gg)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        si (gg->singuli[k].actus != GIGAS_DORMIT)
        {
            redde FALSUM;
        }
    }
    redde gg->numerus > ZEPHYRUM;
}

b32
gigantes_integri (
    constans Gigantes* gg)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        si (gg->singuli[k].vita != gg->singuli[k].vita_summa)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
gigantes_vivi (
    constans Gigantes* gg)
{
    i32 vivi = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        vivi += _vivit(&gg->singuli[k]) ? I : ZEPHYRUM;
    }
    redde vivi;
}

b32
gigantes_victi (
    constans Gigantes* gg)
{
    redde gg->numerus > ZEPHYRUM && gigantes_vivi(gg) == ZEPHYRUM;
}

b32
gigantes_ceciderunt (
    constans Gigantes* gg)
{
    i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        si (!gg->singuli[k].cecidit)
        {
            redde FALSUM;
        }
    }
    redde gg->numerus > ZEPHYRUM;
}


/* ==================================================
 * Conclave proprium
 * ================================================== */

vacuum
gigantes_incipere (
               Gigantes* gg,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  numerus,
                    i32  athletarum,
                    i64  semen)
{
    f32 r = 0.70710678f;

    memset(gg, ZEPHYRUM, magnitudo(*gg));
    gigas_incipere(&gg->singuli[ZEPHYRUM], pugna, pugnae, mores,
        athletarum, semen);
    gg->numerus = I;
    si (numerus < II)
    {
        redde;
    }
    gigantes_tollere(gg, pugna);
    /* series vacua est: locus semper datur */
    (vacuum)gigantes_ponere(gg, pugna, pugnae, mores, numerus,
        SEDES_BINI * GIGAS_SEDES_X, SEDES_BINI * GIGAS_SEDES_Z,
        -r * GIGAS_SEDES_X, -r * GIGAS_SEDES_Z);
    gigantes_fines_ponere(gg, -GIGAS_LATITUDO * 0.5f,
        GIGAS_LATITUDO * 0.5f, -GIGAS_PROFUNDITAS * 0.5f,
        GIGAS_PROFUNDITAS * 0.5f);
}

vacuum
gigantes_socium_ponere (
               Gigantes* gg,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    b32  adest)
{
    GigasMores m           = _mores_singulorum(mores, gg->numerus);
           i32 athletarum  = pugna->athletarum;
           i32 k;

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
        /* athletam primus addit; ceteris vita sola mutatur */
        pugna->athletarum = athletarum;
        gigas_socium_ponere(&gg->singuli[k], pugna, pugnae, &m, adest);
    }
}

vacuum
gigantes_gradi (
                 Gigantes* gg,
                    Pugna* pugna,
      constans PugnaMores* pugnae,
      constans GigasMores* mores,
   constans PugnaVoluntas* voluntates,
                      f32  dt)
{
    pugna_gradi(pugna, pugnae, voluntates, dt);
    gigantes_curare(gg, pugna, pugnae, mores, dt);
    gigas_exitum_curare(&gg->singuli[ZEPHYRUM], pugna, pugnae,
        gigantes_ceciderunt(gg), dt);
}

i32
gigantes_signatura (
    constans Gigantes* gg)
{
    i32 summa = gigas_signatura(&gg->singuli[ZEPHYRUM]);
    i32 k;

    per (k = I; k < gg->numerus; k++)
    {
        summa = (summa * 16777619u) ^ gigas_signatura(&gg->singuli[k]);
    }
    redde summa;
}

PugnaVoluntas
gigantes_automaton (
      constans Gigantes* gg,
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

    per (k = ZEPHYRUM; k < gg->numerus; k++)
    {
                constans Gigas* g = &gg->singuli[k];
        constans PugnaCreatura* c = &pugna->creaturae[g->index];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  d = x * x + z * z;

        si (!_vivit(g))
        {
            perge;
        }
        si (   gg->numerus > I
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
    redde gigas_automaton(&gg->singuli[electus], pugna, mores, athleta);
}
