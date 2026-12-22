/* probatio_polyhedrum.c - solidum convexum ex planis: facies cubi,
 * anguli abscisi, plana quae solidum non tangunt, basis plani. */

#include "latina.h"
#include "credo.h"
#include "polyhedrum.h"

interior f32
_absolutus (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

/* cubus latere II circa originem */
interior vacuum
_cubus (
    PolyhedrumPlanum* plana)
{
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 s = (k & I) ? 1.0f : -1.0f;

        plana[k].normalis = stereometria_vector(
            k / II == ZEPHYRUM ? s : 0.0f, k / II == I ? s : 0.0f,
            k / II == II ? s : 0.0f);
        plana[k].distantia = 1.0f;
    }
}

/* area faciei et normalis ex ordine angulorum */
interior f32
_area (
    constans PolyhedrumFacies* f,
           StereometriaVector* normalis)
{
    StereometriaVector summa = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = I; k + I < f->angulorum; k++)
    {
        summa = stereometria_addere(summa, stereometria_crux(
            stereometria_subtrahere(f->anguli[k],
                f->anguli[ZEPHYRUM]),
            stereometria_subtrahere(f->anguli[k + I],
                f->anguli[ZEPHYRUM])));
    }
    *normalis = stereometria_normalizare(summa);
    redde stereometria_longitudo(summa) * 0.5f;
}

interior vacuum
_sectio_cubus (
    CredoContextus* c)
{
      PolyhedrumPlanum plana[POLYHEDRUM_PLANA_MAXIMA];
      PolyhedrumFacies facies[POLYHEDRUM_PLANA_MAXIMA];
    StereometriaVector normalis;
    StereometriaVector centrum;
                   f32 summa = 0.0f;
                   i32 n;
                   i32 k;
                   i32 j;

    (vacuum)c;
    _cubus(plana);
    n = polyhedrum_facies(plana, VI, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, VI);
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 area = _area(&facies[k], &normalis);

        CREDO_AEQUALIS_I32 (facies[k].planum, k);
        CREDO_AEQUALIS_I32 (facies[k].angulorum, IV);
        CREDO_F32_PROXIMUS (area, 4.0f, 0.001f);
        summa += area;
        /* sinistrorsum ab extra: normalis ordinis = normalis plani */
        CREDO_F32_PROXIMUS (stereometria_productum(normalis,
            plana[k].normalis), 1.0f, 0.0001f);
        per (j = ZEPHYRUM; j < IV; j++)
        {
            /* quisque angulus angulus cubi est */
            CREDO_F32_PROXIMUS (_absolutus(facies[k].anguli[j].x),
                1.0f, 0.0001f);
            CREDO_F32_PROXIMUS (_absolutus(facies[k].anguli[j].y),
                1.0f, 0.0001f);
            CREDO_F32_PROXIMUS (_absolutus(facies[k].anguli[j].z),
                1.0f, 0.0001f);
        }
        centrum = polyhedrum_faciei_centrum(&facies[k]);
        CREDO_F32_PROXIMUS (stereometria_productum(centrum,
            plana[k].normalis), 1.0f, 0.0001f);
        CREDO_F32_PROXIMUS (stereometria_longitudo(centrum), 1.0f,
            0.0001f);
    }
    CREDO_F32_PROXIMUS (summa, 24.0f, 0.001f);
    /* ambitus minor quam solidum: facies truncatae (area minor) */
    n = polyhedrum_facies(plana, VI, 0.5f, facies);
    CREDO_AEQUALIS_I32 (n, VI);
    CREDO_F32_PROXIMUS (_area(&facies[ZEPHYRUM], &normalis), 1.0f,
        0.001f);
}

interior vacuum
_sectio_sectiones (
    CredoContextus* c)
{
      PolyhedrumPlanum plana[POLYHEDRUM_PLANA_MAXIMA];
      PolyhedrumFacies facies[POLYHEDRUM_PLANA_MAXIMA];
    StereometriaVector normalis;
                   f32 summa = 0.0f;
                   i32 n;
                   i32 k;

    (vacuum)c;
    /* angulus (1, 1, 1) abscisus: x + y + z <= 2 */
    _cubus(plana);
    plana[VI].normalis = stereometria_normalizare(
        stereometria_vector(1.0f, 1.0f, 1.0f));
    plana[VI].distantia  = 2.0f / 1.7320508f;
    n                    = polyhedrum_facies(plana, VII, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, VII);
    CREDO_AEQUALIS_I32 (facies[VI].planum, VI);
    CREDO_AEQUALIS_I32 (facies[VI].angulorum, III);
    /* triangulum latere radix II: area radix III per II */
    CREDO_F32_PROXIMUS (_area(&facies[VI], &normalis), 0.8660254f,
        0.001f);
    CREDO_F32_PROXIMUS (stereometria_productum(normalis,
        plana[VI].normalis), 1.0f, 0.0001f);
    /* tres facies quas tangit quinque angulos habent, tres quattuor */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_AEQUALIS_I32 (facies[k].angulorum, (k & I) ? V : IV);
        summa += _area(&facies[k], &normalis);
    }
    /* XXIV minus tria triangula dimidia */
    CREDO_F32_PROXIMUS (summa, 22.5f, 0.001f);
    /* planum quod solidum non tangit omittitur */
    plana[VI].distantia  = 5.0f;
    n                    = polyhedrum_facies(plana, VII, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, VI);
    /* planum quod angulum solum tangit omittitur */
    plana[VI].distantia  = 3.0f / 1.7320508f;
    n                    = polyhedrum_facies(plana, VII, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, VI);
    /* planum quod costam solam tangit (x + y <= 2) omittitur */
    plana[VI].normalis = stereometria_normalizare(
        stereometria_vector(1.0f, 1.0f, 0.0f));
    plana[VI].distantia  = 2.0f / 1.4142135f;
    n                    = polyhedrum_facies(plana, VII, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, VI);
    /* cuneus: x + y <= 0 duas facies tollit, tres angulos duabus */
    plana[VI].normalis = stereometria_normalizare(
        stereometria_vector(1.0f, 1.0f, 0.0f));
    plana[VI].distantia  = 0.0f;
    n                    = polyhedrum_facies(plana, VII, 50.0f, facies);
    CREDO_AEQUALIS_I32 (n, V);
    CREDO_AEQUALIS_I32 (facies[ZEPHYRUM].planum, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (facies[I].planum, II);
    CREDO_AEQUALIS_I32 (facies[II].planum, IV);
    CREDO_AEQUALIS_I32 (facies[II].angulorum, III);
    CREDO_AEQUALIS_I32 (facies[IV].planum, VI);
    CREDO_F32_PROXIMUS (_area(&facies[IV], &normalis),
        2.0f * 2.8284271f, 0.001f);
    /* solidum vacuum */
    plana[VI].distantia = -5.0f;
    CREDO_AEQUALIS_I32 (polyhedrum_facies(plana, VII, 50.0f, facies),
        ZEPHYRUM);
    /* argumenta prava */
    CREDO_AEQUALIS_I32 (polyhedrum_facies(NIHIL, VI, 50.0f, facies),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (polyhedrum_facies(plana, VI, 50.0f, NIHIL),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (polyhedrum_facies(plana, ZEPHYRUM, 50.0f,
        facies), ZEPHYRUM);
    {
        /* plana nimia, omnia valida: recusantur, non leguntur */
        PolyhedrumPlanum nimia[POLYHEDRUM_PLANA_MAXIMA + I];
        PolyhedrumFacies exitus[POLYHEDRUM_PLANA_MAXIMA + I];

        per (k = ZEPHYRUM; k <= POLYHEDRUM_PLANA_MAXIMA; k++)
        {
            nimia[k] = plana[k % VI];
        }
        CREDO_AEQUALIS_I32 (polyhedrum_facies(nimia,
            POLYHEDRUM_PLANA_MAXIMA + I, 50.0f, exitus), ZEPHYRUM);
        CREDO_VERUM (polyhedrum_facies(nimia, POLYHEDRUM_PLANA_MAXIMA,
            50.0f, exitus) > ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32 (polyhedrum_facies(plana, VI, 0.0f, facies),
        ZEPHYRUM);
}

interior vacuum
_sectio_basis (
    CredoContextus* c)
{
    hic_manens constans f32 NORMALES[V][III] = {
        { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, -1.0f }, { 0.6f, 0.0f, 0.8f },
        { 0.57735f, 0.57735f, 0.57735f }
    };
    StereometriaVector prima;
    StereometriaVector secunda;
    StereometriaVector n;
    StereometriaVector crux;
                   i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < V; k++)
    {
        n = stereometria_vector(NORMALES[k][ZEPHYRUM], NORMALES[k][I],
            NORMALES[k][II]);
        polyhedrum_basis(n, &prima, &secunda);
        CREDO_F32_PROXIMUS (stereometria_longitudo(prima), 1.0f,
            0.0001f);
        CREDO_F32_PROXIMUS (stereometria_longitudo(secunda), 1.0f,
            0.0001f);
        CREDO_F32_PROXIMUS (stereometria_productum(prima, n), 0.0f,
            0.0001f);
        CREDO_F32_PROXIMUS (stereometria_productum(secunda, n), 0.0f,
            0.0001f);
        CREDO_F32_PROXIMUS (stereometria_productum(prima, secunda),
            0.0f, 0.0001f);
        crux = stereometria_crux(prima, secunda);
        CREDO_F32_PROXIMUS (stereometria_productum(crux, n), 1.0f,
            0.0001f);
    }
    /* NIHIL non ruit */
    polyhedrum_basis(n, NIHIL, &secunda);
    polyhedrum_basis(n, &prima, NIHIL);
    n = polyhedrum_faciei_centrum(NIHIL);
    CREDO_F32_PROXIMUS (stereometria_longitudo(n), 0.0f, 0.0001f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cubus", _sectio_cubus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sectiones", _sectio_sectiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "basis", _sectio_basis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("polyhedrum", SECTIONES);
}
