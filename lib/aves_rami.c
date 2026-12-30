/* aves_rami.c - vide aves_rami.h */

#include "aves_rami.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define PARTES_GYRI         V
#define TABULATA         (AVIUM_RAMI_PER / PARTES_GYRI)
#define ALTITUDO_MINIMA  3.0f    /* humilior frutex est */
#define INFIMA_SEDES     2.4f    /* supra radicem: infra nemo sedet */
#define SUMMA_SEDES      9.5f    /* altius oculus aves non videt */
#define SUMMA_PARS       0.94f   /* altitudinis: cacumen vacat */
#define FORIS            0.88f   /* pars radii quam petimus: foris,
                                  * ne frondes avem celent */
#define TRUNCUS          0.18f   /* pars radii: intra truncus est */
#define SURSUM           0.55f   /* normalis y */
#define PI               3.14159265f

vacuum
aves_ramos_initiare (
    AvesRami* r)
{
    memset(r, ZEPHYRUM, magnitudo(*r));
}

interior StereometriaVector
_vertex (
                constans Statua* s,
    constans StereometriaMatrix* m,
                            i32  index)
{
    constans f32* p = &s->positiones[s->indices[index] * III];

    redde stereometria_punctum_transformare(*m,
        stereometria_vector(p[ZEPHYRUM], p[I], p[II]), NIHIL);
}

/* triangulum in sectorem suum, si melius est quam quod ibi iam est */
interior vacuum
_eligere (
         AvesRamiForma* forma,
                   f32  errores[AVIUM_RAMI_PER],
                   f32  infima,
                   f32  summa,
                   f32  radius,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c)
{
    StereometriaVector n = stereometria_crux(
        stereometria_subtrahere(b, a), stereometria_subtrahere(c, a));
    StereometriaVector m;
                   f32 l      = stereometria_longitudo(n);
                   f32 finis  = infima + (summa - infima) * SUMMA_PARS;
                   f32 pars;
                   f32 r;
                   f32 error;
                   i32 sector;
                   i32 k;

    m     = stereometria_vector((a.x + b.x + c.x) / 3.0f,
        (a.y + b.y + c.y) / 3.0f, (a.z + b.z + c.z) / 3.0f);
    finis  = finis > infima + SUMMA_SEDES ? infima + SUMMA_SEDES
        : finis;
    pars   = (m.y - infima - INFIMA_SEDES)
        / (finis - infima - INFIMA_SEDES);
    r      = (f32)sqrt((f64)(m.x * m.x + m.z * m.z)) / radius;
    si (   l < 1.0e-7f || n.y / l < SURSUM || pars < 0.0f
        || pars > 1.0f || r < TRUNCUS)
    {
        redde;
    }
    sector = (i32)(((f32)mathematica_arcus_tangens((f64)m.x, (f64)m.z)
        / (2.0f * PI) + 0.5f) * (f32)PARTES_GYRI) % PARTES_GYRI;
    k = sector + (pars > 0.5f
        ? PARTES_GYRI : ZEPHYRUM);
    error = (f32)fabs((f64)(r - FORIS));
    si (error < errores[k])
    {
        errores[k]      = error;
        forma->loca[k]  = m;
    }
}

b32
aves_ramos_metiri (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                  AvesRamiForma* forma)
{
    f32 errores[AVIUM_RAMI_PER];
    f32 infima     = 1.0e9f;
    f32 summa   = -1.0e9f;
    f32 radius  = 0.0f;
    i32 transitus;
    i32 n;
    i32 k;
    i32 j;

    memset(forma, ZEPHYRUM, magnitudo(*forma));
    forma->statua = statua;
    si (!statua || !matrices)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < AVIUM_RAMI_PER; k++)
    {
        errores[k] = 1.0e9f;
    }
    /* transitus 0: fines totius arboris; 1: facies */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        si (   transitus == I && (summa - infima < ALTITUDO_MINIMA
            || radius < 0.4f))
        {
            redde FALSUM;
        }
        per (n = ZEPHYRUM; n < statua->nodorum; n++)
        {
            constans StatuaRete* rete;

            si (statua->nodi[n].rete < ZEPHYRUM)
            {
                perge;
            }
            rete = &statua->retia[statua->nodi[n].rete];
            per (k = ZEPHYRUM; k < rete->partium; k++)
            {
                constans StatuaPars* p
                    = &statua->partes[rete->pars_prima + k];

                per (j = ZEPHYRUM; j + II < p->indicum; j += III)
                {
                    StereometriaVector a = _vertex(statua,
                        &matrices[n], p->index_primus + j);
                    f32 r;

                    si (transitus == I)
                    {
                        _eligere(forma, errores, infima, summa,
                            radius, a,
                            _vertex(statua, &matrices[n],
                                p->index_primus + j + I),
                            _vertex(statua, &matrices[n],
                                p->index_primus + j + II));
                        perge;
                    }
                    /* vertex primus sufficit */
                    r       = (f32)sqrt((f64)(a.x * a.x + a.z * a.z));
                    infima     = a.y < infima ? a.y : infima;
                    summa   = a.y > summa ? a.y : summa;
                    radius  = r > radius ? r : radius;
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < AVIUM_RAMI_PER; k++)
    {
        si (errores[k] < 1.0e8f)
        {
            forma->loca[forma->numerus] = forma->loca[k];
            forma->numerus++;
        }
    }
    redde forma->numerus > ZEPHYRUM;
}

/* NIHIL: nondum mensurata, et hoc vocatu iam una mensurata est */
interior constans AvesRamiForma*
_forma (
                 AvesRami* r,
    constans StatuaLocata* l,
                      b32* mensurata)
{
    i32 k;

    per (k = ZEPHYRUM; k < r->formarum; k++)
    {
        si (r->formae[k].statua == l->statua)
        {
            redde &r->formae[k];
        }
    }
    si (*mensurata)
    {
        r->deest = VERUM;
        redde NIHIL;
    }
    *mensurata = VERUM;
    si (r->formarum < AVIUM_RAMI_FORMAE)
    {
        k = r->formarum++;
    }
    alioquin
    {
        k           = r->proxima;
        r->proxima  = (k + I) % AVIUM_RAMI_FORMAE;
    }
    (vacuum)aves_ramos_metiri(l->statua, l->matrices, &r->formae[k]);
    redde &r->formae[k];
}

vacuum
aves_ramos_colligere (
                 AvesRami* r,
    constans StatuaLocata* arbores,
                      i32  numerus,
                      f32  x,
                      f32  z,
                      f32  radius)
{
    b32 mensurata = FALSUM;
    i32 k;
    i32 j;

    r->numerus  = ZEPHYRUM;
    r->deest    = FALSUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
         constans StatuaLocata* l    = &arbores[k];
                           f32  d_x  = l->locatio.e[XII] - x;
                           f32  d_z  = l->locatio.e[XIV] - z;
        constans AvesRamiForma* forma;

        si (   !l->statua || !l->matrices
            || d_x * d_x + d_z * d_z > radius * radius)
        {
            perge;
        }
        forma = _forma(r, l, &mensurata);
        per (j = ZEPHYRUM; forma && j < forma->numerus
            && r->numerus < AVIUM_RAMI_MAXIMI; j++)
        {
            StereometriaVector p = stereometria_punctum_transformare(
                l->locatio, forma->loca[j], NIHIL);

            r->rami[r->numerus].x = p.x;
            r->rami[r->numerus].y = p.y;
            r->rami[r->numerus].z = p.z;
            r->numerus++;
        }
    }
}
