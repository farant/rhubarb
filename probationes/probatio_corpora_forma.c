/* probatio_corpora_forma.c - formae et moles (corpora_forma.h)
 *
 * capsae: puncta superflua (duplicia, in latere, intus, fere in plano)
 * octo angulos, sex facies, XII costas dant. recusatio: causa sua
 * cuique. fortuita: omnia puncta intra omnia plana, Euler, costae
 * bis percursae, volumen contra vim brutam (omnia trina punctorum).
 * complanata: puncta fere in planis numquam superficiem apertam dant.
 * moles: capsa, sphaera, capsula, pyramis nota; partes sectae
 * totum reddunt; situs. situs: compositio et relativus. bita:
 * digestum fixum in omni machina.
 */
#include "latina.h"
#include "corpora_forma.h"
#include "credo.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN                0x5AFEu
#define FORTUITA             CCC
#define BITORUM_DIGESTUM     0xC4BF9909u
#define PI_F                 3.14159265f

interior f32
_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(s);
}

/* tria trahit, x y z ordine: argumenta vocationis ordine incerto
 * computantur */
interior StereometriaVector
_vector_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    StereometriaVector v;

    v.x = _inter(s, imum, summum);
    v.y = _inter(s, imum, summum);
    v.z = _inter(s, imum, summum);
    redde v;
}

interior StereometriaVector
_vector_fortuitus (
    Sors* s,
     f32  latus)
{
    redde _vector_inter(s, -latus, latus);
}

interior StereometriaQuaternio
_versio_fortuita (
    Sors* s)
{
    StereometriaQuaternio q;

    q.x = _inter(s, -1.0f, 1.0f);
    q.y = _inter(s, -1.0f, 1.0f);
    q.z = _inter(s, -1.0f, 1.0f);
    q.w = _inter(s, 0.05f, 1.0f);
    redde stereometria_quaternio_normalizare(q);
}

/* structura sana: Euler, orae, costae, anguli in planis suis.
 * Redde: quot vitia */
interior i32
_vitia (
         constans CorporaConvexum* c,
      constans StereometriaVector* puncta,
                              i32  numerus)
{
    i32 vitia = ZEPHYRUM;
    i32 percursae[CORPORA_COSTAE_MAXIMAE];
    i32 i;
    i32 k;

    memset(percursae, ZEPHYRUM, magnitudo(percursae));
    si (   c->angulorum + c->facierum != c->costarum + II
        || c->orarum                  != c->costarum * II)
    {
        vitia++;
    }
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        constans CorporaFacies* f = &c->facies[i];

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            /* praeter rotundationem f32 omnia intus */
            si ((f64)f->normalis.x * (f64)puncta[k].x
                + (f64)f->normalis.y * (f64)puncta[k].y
                + (f64)f->normalis.z * (f64)puncta[k].z
                - (f64)f->distantia > 1.0e-6 * (f64)c->mensura)
            {
                vitia++;
            }
        }
        per (k = ZEPHYRUM; k < (i32)f->numerus; k++)
        {
            StereometriaVector a = c->anguli[c->orae[f->initium + k]];
            StereometriaVector b = c->anguli[c->orae[f->initium
                + (k + I) % (i32)f->numerus]];
            StereometriaVector d = c->anguli[c->orae[f->initium
                + (k + II) % (i32)f->numerus]];

            /* in plano suo, et ad sinistram flectit (altitudo supra
             * latus) */
            si (f->distantia - stereometria_productum(f->normalis, a)
                > 6.0e-4f * c->mensura)
            {
                vitia++;
            }
            si (stereometria_productum(f->normalis, stereometria_crux(
                stereometria_subtrahere(b, a),
                stereometria_subtrahere(d, b)))
                < -2.2e-4f * c->mensura * stereometria_longitudo(
                stereometria_subtrahere(b, a)))
            {
                vitia++;
            }
        }
    }
    per (i = ZEPHYRUM; i < c->costarum; i++)
    {
        constans CorporaCosta* e = &c->costae[i];

        si (   e->a >= e->b || (i32)e->b >= c->angulorum
            || e->facies[ZEPHYRUM] == e->facies[I]
            || (i32)e->facies[ZEPHYRUM] >= c->facierum
            || (i32)e->facies[I] >= c->facierum)
        {
            vitia++;
        }
    }
    redde vitia;
}

interior CorporaConvexumExitus
_capsam_struere (
                 f32  x,
                 f32  y,
                 f32  z,
     CorporaConvexum* c)
{
    redde corpora_convexum_capsa(stereometria_vector(x, y, z), c);
}


/* ==================================================
 * SECTIONES
 * ================================================== */

interior vacuum
_sectio_capsae (
    CredoContextus* c)
{
       CorporaConvexum convexum;
    StereometriaVector puncta[CORPORA_PUNCTA_MAXIMA];
                  Sors s;
                   i32 n;
                   i32 i;
                   i32 k;
                   i32 m;

    (vacuum)c;
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0f, 2.0f, 0.5f,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    CREDO_AEQUALIS_I32 (convexum.angulorum, VIII);
    CREDO_AEQUALIS_I32 (convexum.facierum, VI);
    CREDO_AEQUALIS_I32 (convexum.costarum, XII);
    CREDO_F32_PROXIMUS (convexum.mensura, 4.0f, 1.0e-6f);
    CREDO_AEQUALIS_I32 (corpora_convexum_extremus(&convexum,
        stereometria_vector(1.0f, 1.0f, 1.0f)), VII);
    /* craticula CXXV punctorum: latera, media, interiora */
    n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < V; i++)
    {
        per (k = ZEPHYRUM; k < V; k++)
        {
            per (m = ZEPHYRUM; m < V; m++)
            {
                puncta[n++] = stereometria_vector((f32)i * 0.25f,
                    (f32)k * 0.25f, (f32)m * 0.25f);
            }
        }
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(puncta, n,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    CREDO_AEQUALIS_I32 (convexum.angulorum, VIII);
    CREDO_AEQUALIS_I32 (convexum.facierum, VI);
    CREDO_AEQUALIS_I32 (convexum.costarum, XII);
    CREDO_AEQUALIS_I32 (_vitia(&convexum, puncta, n), ZEPHYRUM);
    /* bis eadem, et tremor infra tolerantiam (1e-4 mensurae) */
    sors_seminare(&s, SEMEN, I);
    per (i = ZEPHYRUM; i < n; i++)
    {
        puncta[n + i] = stereometria_addere(puncta[i],
            _vector_fortuitus(&s, 2.0e-5f));
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(puncta, n * II,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    CREDO_AEQUALIS_I32 (convexum.angulorum, VIII);
    CREDO_AEQUALIS_I32 (convexum.facierum, VI);
    CREDO_AEQUALIS_I32 (_vitia(&convexum, puncta, n * II), ZEPHYRUM);
}

interior vacuum
_sectio_recusatio (
    CredoContextus* c)
{
       CorporaConvexum convexum;
       CorporaConvexum nullum;
    StereometriaVector p[CORPORA_PUNCTA_MAXIMA + I];
                  Sors s;
                   f32 infinitum;
                   i32 i;

    (vacuum)c;
    memset(&nullum, ZEPHYRUM, magnitudo(nullum));
    sors_seminare(&s, SEMEN, II);
    per (i = ZEPHYRUM; i <= CORPORA_PUNCTA_MAXIMA; i++)
    {
        p[i] = _vector_fortuitus(&s, 1.0f);
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(NIHIL, IV,
        &convexum), (s32)CORPORA_CONVEXUM_ARGUMENTUM);
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, ZEPHYRUM,
        &convexum), (s32)CORPORA_CONVEXUM_ARGUMENTUM);
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p,
        CORPORA_PUNCTA_MAXIMA + I, &convexum),
        (s32)CORPORA_CONVEXUM_ARGUMENTUM);
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, IV, NIHIL),
        (s32)CORPORA_CONVEXUM_ARGUMENTUM);
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, III,
        &convexum), (s32)CORPORA_CONVEXUM_TENUE);
    /* planum, linea, punctum */
    per (i = ZEPHYRUM; i < XX; i++)
    {
        p[i].z = p[i].x * 0.5f - p[i].y * 0.25f;
    }
    memset(&convexum, 0x5A, magnitudo(convexum));
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, XX, &convexum),
        (s32)CORPORA_CONVEXUM_TENUE);
    CREDO_AEQUALIS_S32 ((s32)memcmp(&convexum, &nullum,
        magnitudo(nullum)), ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0f, 1.0f, 0.0004f,
        &convexum), (s32)CORPORA_CONVEXUM_TENUE);
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0f, 1.0f, 0.004f,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    per (i = ZEPHYRUM; i < XX; i++)
    {
        p[i] = stereometria_scalare(stereometria_vector(1.0f, 2.0f,
            -3.0f), (f32)i);
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, XX, &convexum),
        (s32)CORPORA_CONVEXUM_TENUE);
    per (i = ZEPHYRUM; i < XX; i++)
    {
        p[i] = p[ZEPHYRUM];
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, XX, &convexum),
        (s32)CORPORA_CONVEXUM_MENSURA);
    /* mensurae */
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0e-5f, 1.0e-5f, 1.0e-5f,
        &convexum), (s32)CORPORA_CONVEXUM_MENSURA);
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0e7f, 1.0f, 1.0f,
        &convexum), (s32)CORPORA_CONVEXUM_MENSURA);
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0e-3f, 1.0e-3f, 1.0e-3f,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0e5f, 1.0e5f, 1.0e5f,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    /* non finita */
    infinitum  = 1.0e30f;
    infinitum  *= infinitum;
    p[III].y   = infinitum;
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, XX, &convexum),
        (s32)CORPORA_CONVEXUM_NON_FINITUM);
    p[III].y = infinitum - infinitum;
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, XX, &convexum),
        (s32)CORPORA_CONVEXUM_NON_FINITUM);
    /* sphaera CC punctorum: anguli nimis multi */
    per (i = ZEPHYRUM; i < CC; i++)
    {
        p[i] = stereometria_normalizare(_vector_fortuitus(&s, 1.0f));
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, CC, &convexum),
        (s32)CORPORA_CONVEXUM_ANGULI);
    per (i = ZEPHYRUM; i <= (i32)CORPORA_CONVEXUM_ANGULI + I; i++)
    {
        CREDO_NON_NIHIL (corpora_convexum_causa(
            (CorporaConvexumExitus)i));
    }
}

/* volumen per omnia trina: trinum cuius omnia cetera uno latere sunt
 * facies est (puncta in positione generali) */
interior f64
_volumen_brutum (
    constans StereometriaVector* p,
                            i32  n)
{
    f64 volumen = 0.0;
    i32 i;
    i32 k;
    i32 m;
    i32 q;

    per (i = ZEPHYRUM; i < n; i++)
    {
        per (k = i + I; k < n; k++)
        {
            per (m = k + I; m < n; m++)
            {
                f64 u[III];
                f64 v[III];
                f64 w[III];
                f64 d;
                i32 supra = ZEPHYRUM;
                i32 infra = ZEPHYRUM;

                u[ZEPHYRUM]  = (f64)p[k].x - (f64)p[i].x;
                u[I]         = (f64)p[k].y - (f64)p[i].y;
                u[II]        = (f64)p[k].z - (f64)p[i].z;
                v[ZEPHYRUM]  = (f64)p[m].x - (f64)p[i].x;
                v[I]         = (f64)p[m].y - (f64)p[i].y;
                v[II]        = (f64)p[m].z - (f64)p[i].z;
                w[ZEPHYRUM]  = u[I] * v[II] - u[II] * v[I];
                w[I] = u[II] * v[ZEPHYRUM]
                    - u[ZEPHYRUM] * v[II];
                w[II] = u[ZEPHYRUM] * v[I] - u[I] * v[ZEPHYRUM];
                d = w[ZEPHYRUM] * (f64)p[i].x + w[I] * (f64)p[i].y
                    + w[II] * (f64)p[i].z;
                per (q = ZEPHYRUM; q < n; q++)
                {
                    f64 h = w[ZEPHYRUM] * (f64)p[q].x
                        + w[I] * (f64)p[q].y + w[II] * (f64)p[q].z - d;

                    si (q == i || q == k || q == m)
                    {
                        perge;
                    }
                    si (h > 0.0)
                    {
                        supra++;
                    }
                    alioquin
                    {
                        infra++;
                    }
                }
                si (supra == ZEPHYRUM)
                {
                    volumen += d / 6.0;
                }
                si (infra == ZEPHYRUM)
                {
                    volumen -= d / 6.0;
                }
            }
        }
    }
    redde volumen;
}

interior vacuum
_sectio_fortuita (
    CredoContextus* c)
{
    Sors s;
     i32 casus_i;
     i32 vitia     = ZEPHYRUM;
     i32 recusata  = ZEPHYRUM;
     i32 volumina  = ZEPHYRUM;
     i32 aliena    = ZEPHYRUM;

    (vacuum)c;
    sors_seminare(&s, SEMEN, III);
    per (casus_i = ZEPHYRUM; casus_i < FORTUITA; casus_i++)
    {
           CorporaConvexum convexum;
              CorporaForma forma;
              CorporaMoles moles;
        StereometriaVector p[XVI];
        StereometriaVector latera;
                       f64 brutum;
                       i32 n = sors_intra(&s, XIII) + IV;
                       i32 i;
                       i32 k;

        latera = _vector_inter(&s, 0.3f, 2.0f);
        per (i = ZEPHYRUM; i < n; i++)
        {
            p[i] = _vector_fortuitus(&s, 1.0f);
            si (casus_i % II == ZEPHYRUM)
            {
                p[i] = stereometria_normalizare(p[i]);
            }
            p[i].x = p[i].x * latera.x + 5.0f;
            p[i].y = p[i].y * latera.y - 3.0f;
            p[i].z = p[i].z * latera.z;
        }
        si (corpora_convexum_struere(p, n, &convexum)
            != CORPORA_CONVEXUM_BONUM)
        {
            recusata++;
            perge;
        }
        vitia += _vitia(&convexum, p, n);
        per (i = ZEPHYRUM; i < convexum.angulorum; i++)
        {
            per (k = ZEPHYRUM; k < n && memcmp(&convexum.anguli[i],
                &p[k], magnitudo(p[k])) != ZEPHYRUM; k++)
            {
            }
            si (k == n)
            {
                aliena++;
            }
        }
        forma = corpora_forma_convexum(&convexum);
        si (!corpora_moles_formae(&forma, 1.0f, &moles))
        {
            vitia++;
        }
        brutum = _volumen_brutum(p, n);
        /* tolerantia superficiem 1e-4 mensurae movere potest */
        si (fabs((f64)moles.moles - brutum) > 2.0e-3 * brutum
            + 2.0e-4 * (f64)convexum.mensura * (f64)convexum.mensura
            * (f64)convexum.mensura)
        {
            imprimere("    fortuita %u: volumen %g, brutum %g\n",
                casus_i, (f64)moles.moles, brutum);
            volumina++;
        }
    }
    imprimere("    fortuita: %u, tenuia recusata %u\n", FORTUITA,
        recusata);
    CREDO_AEQUALIS_I32 (vitia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (aliena, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (volumina, ZEPHYRUM);
    CREDO_MINOR_I32 (recusata, X);
}

/* puncta in paucis planis, tremore variae magnitudinis */
interior vacuum
_sectio_complanata (
    CredoContextus* c)
{
    Sors s;
     i32 casus_i;
     i32 vitia     = ZEPHYRUM;
     i32 recusata  = ZEPHYRUM;
     i32 facierum  = ZEPHYRUM;

    (vacuum)c;
    sors_seminare(&s, SEMEN, IV);
    per (casus_i = ZEPHYRUM; casus_i < M; casus_i++)
    {
          CorporaConvexum convexum;
    CorporaConvexumExitus exitus;
       StereometriaVector p[XXXII];
    StereometriaQuaternio q       = _versio_fortuita(&s);
                      f32 tremor  = 1.0e-5f;
                      i32 i;

        /* 1e-5, 3e-5 .. 1e-2 */
        per (i = ZEPHYRUM; i < casus_i % VII; i++)
        {
            tremor *= 3.0f;
        }
        per (i = ZEPHYRUM; i < XXXII; i++)
        {
            StereometriaVector v      = _vector_fortuitus(&s, 1.0f);
                           i32 latus  = sors_intra(&s, VI);

            /* facies capsae; interdum angulus aut costa eius */
            si (latus < II || sors_casu(&s, I, III))
            {
                v.x = latus % II == ZEPHYRUM ? 1.0f : -1.0f;
            }
            si (latus / II == I || sors_casu(&s, I, III))
            {
                v.y = latus % II == ZEPHYRUM ? 1.0f : -1.0f;
            }
            si (latus / II == II || sors_casu(&s, I, III))
            {
                v.z = latus % II == ZEPHYRUM ? 1.0f : -1.0f;
            }
            si (i < VIII)
            {
                v = stereometria_vector((i & I) ? 1.0f : -1.0f,
                    (i & II) ? 1.0f : -1.0f, (i & IV) ? 1.0f : -1.0f);
            }
            p[i] = stereometria_quaternio_vertere(q,
                stereometria_addere(v, _vector_fortuitus(&s, tremor)));
        }
        exitus = corpora_convexum_struere(p, XXXII, &convexum);
        si (exitus != CORPORA_CONVEXUM_BONUM)
        {
            imprimere("    recusatum %u (tremor %g): %s\n", casus_i,
                (f64)tremor, corpora_convexum_causa(exitus));
            recusata++;
            perge;
        }
        si (_vitia(&convexum, p, XXXII) != ZEPHYRUM)
        {
            imprimere("    complanata %u (tremor %g): vitia %u\n",
                casus_i, (f64)tremor, _vitia(&convexum, p, XXXII));
        }
        vitia    += _vitia(&convexum, p, XXXII);
        facierum += casus_i % VII == ZEPHYRUM ? convexum.facierum
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (recusata, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (vitia, ZEPHYRUM);
    /* tremor minimus: capsa sex facierum, semper */
    CREDO_AEQUALIS_I32 (facierum, 143u * VI);
}

interior vacuum
_sectio_moles (
    CredoContextus* c)
{
       CorporaConvexum convexum;
       CorporaConvexum pars_prima;
       CorporaConvexum pars_altera;
          CorporaForma f;
          CorporaMoles m;
          CorporaMoles partes[II];
          CorporaMoles tota;
          CorporaMoles mota;
          CorporaSitus situs;
    StereometriaVector p[XVI];
                   i32 i;

    (vacuum)c;
    /* capsa 2 x 4 x 1, densitas 3: moles 24 */
    CREDO_AEQUALIS_S32 ((s32)_capsam_struere(1.0f, 2.0f, 0.5f,
        &convexum), (s32)CORPORA_CONVEXUM_BONUM);
    f = corpora_forma_convexum(&convexum);
    CREDO_VERUM (corpora_moles_formae(&f, 3.0f, &m));
    CREDO_F32_PROXIMUS (m.moles, 24.0f, 1.0e-5f);
    CREDO_F32_PROXIMUS (stereometria_longitudo(m.centrum), 0.0f,
        1.0e-6f);
    CREDO_F32_PROXIMUS (m.inertia.e[ZEPHYRUM], 34.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[IV], 10.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[VIII], 40.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[I], 0.0f, 1.0e-5f);
    /* sphaera radii 2: 32/3 pi; inertia 2/5 m r r */
    f = corpora_forma_sphaera(stereometria_vector(1.0f, 2.0f, 3.0f),
        2.0f);
    CREDO_VERUM (corpora_moles_formae(&f, 1.0f, &m));
    CREDO_F32_PROXIMUS (m.moles, 32.0f / 3.0f * PI_F, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.centrum.y, 2.0f, 1.0e-6f);
    CREDO_F32_PROXIMUS (m.inertia.e[IV], m.moles * 1.6f, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[I], 0.0f, 1.0e-6f);
    /* capsula radii 1, altitudinis 2, axis x: moles 10/3 pi;
     * circa axem 2 pi / 2 + 4/3 pi 2/5 = 23/15 pi */
    f = corpora_forma_capsula(stereometria_vector(-1.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, 0.0f, 0.0f), 1.0f);
    CREDO_VERUM (corpora_moles_formae(&f, 1.0f, &m));
    CREDO_F32_PROXIMUS (m.moles, 10.0f / 3.0f * PI_F, 1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[ZEPHYRUM], 23.0f / 15.0f * PI_F,
        1.0e-4f);
    /* 2 pi (4/12 + 1/4) + 4/3 pi (2/5 + 1 + 3/4) = 121/30 pi */
    CREDO_F32_PROXIMUS (m.inertia.e[IV], 121.0f / 30.0f * PI_F,
        1.0e-4f);
    CREDO_F32_PROXIMUS (m.inertia.e[VIII], m.inertia.e[IV], 1.0e-5f);
    /* pyramis recta: volumen 1/6, centrum 1/4, Ixy = -(1/120
     * - 1/96), Ixx = 2 (1/60 - 1/96) */
    memset(p, ZEPHYRUM, magnitudo(p));
    p[I].x    = 1.0f;
    p[II].y   = 1.0f;
    p[III].z  = 1.0f;
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, IV, &convexum),
        (s32)CORPORA_CONVEXUM_BONUM);
    f = corpora_forma_convexum(&convexum);
    CREDO_VERUM (corpora_moles_formae(&f, 1.0f, &m));
    CREDO_F32_PROXIMUS (m.moles, 1.0f / 6.0f, 1.0e-6f);
    CREDO_F32_PROXIMUS (m.centrum.x, 0.25f, 1.0e-6f);
    CREDO_F32_PROXIMUS (m.centrum.z, 0.25f, 1.0e-6f);
    CREDO_F32_PROXIMUS (m.inertia.e[ZEPHYRUM], 0.0125f, 1.0e-6f);
    CREDO_F32_PROXIMUS (m.inertia.e[III], 1.0f / 480.0f, 1.0e-6f);
    /* capsa plano obliquo secta: partes compositae capsam reddunt */
    per (i = ZEPHYRUM; i < IV; i++)
    {
        p[i] = stereometria_vector(-1.0f, i % II == ZEPHYRUM ? -2.0f
            : 2.0f, i / II == ZEPHYRUM ? -0.5f : 0.5f);
        p[IV + i]      = p[i];
        p[IV + i].x    = 0.3f * p[i].y - 0.2f * p[i].z;
        p[VIII + i]    = p[i];
        p[VIII + i].x  = 1.0f;
    }
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p, VIII,
        &pars_prima), (s32)CORPORA_CONVEXUM_BONUM);
    CREDO_AEQUALIS_S32 ((s32)corpora_convexum_struere(p + IV, VIII,
        &pars_altera), (s32)CORPORA_CONVEXUM_BONUM);
    f = corpora_forma_convexum(&pars_prima);
    CREDO_VERUM (corpora_moles_formae(&f, 3.0f, &partes[ZEPHYRUM]));
    f = corpora_forma_convexum(&pars_altera);
    CREDO_VERUM (corpora_moles_formae(&f, 3.0f, &partes[I]));
    CREDO_VERUM (corpora_moles_componere(partes, II, &tota));
    CREDO_F32_PROXIMUS (tota.moles, 24.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (stereometria_longitudo(tota.centrum), 0.0f,
        1.0e-5f);
    CREDO_F32_PROXIMUS (tota.inertia.e[ZEPHYRUM], 34.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tota.inertia.e[IV], 10.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tota.inertia.e[VIII], 40.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (tota.inertia.e[III], 0.0f, 1.0e-3f);
    /* primum locare, deinde componere = componere, deinde locare */
    situs.positio   = stereometria_vector(3.0f, -1.0f, 2.0f);
    situs.versio.x  = 0.2f;
    situs.versio.y  = -0.5f;
    situs.versio.z  = 0.4f;
    situs.versio.w  = 0.7f;
    situs.versio    = stereometria_quaternio_normalizare(situs.versio);
    mota            = corpora_moles_locare(&tota, &situs);
    partes[ZEPHYRUM]    = corpora_moles_locare(&partes[ZEPHYRUM],
        &situs);
    partes[I]           = corpora_moles_locare(&partes[I], &situs);
    CREDO_VERUM (corpora_moles_componere(partes, II, &tota));
    per (i = ZEPHYRUM; i < IX; i++)
    {
        CREDO_F32_PROXIMUS (tota.inertia.e[i], mota.inertia.e[i],
            1.0e-3f);
    }
    CREDO_F32_PROXIMUS (stereometria_longitudo(stereometria_subtrahere(
        tota.centrum, mota.centrum)), 0.0f, 1.0e-4f);
    /* recusationes */
    CREDO_FALSUM (corpora_moles_formae(&f, 0.0f, &m));
    CREDO_FALSUM (corpora_moles_formae(NIHIL, 1.0f, &m));
    f = corpora_forma_sphaera(stereometria_vector(0.0f, 0.0f, 0.0f),
        -1.0f);
    CREDO_FALSUM (corpora_moles_formae(&f, 1.0f, &m));
    CREDO_F32_PROXIMUS (m.moles, 0.0f, 0.0f);
    CREDO_FALSUM (corpora_moles_componere(partes, ZEPHYRUM, &tota));
}

interior vacuum
_sectio_situs (
    CredoContextus* c)
{
    Sors s;
     i32 i;
     i32 vitia = ZEPHYRUM;

    (vacuum)c;
    sors_seminare(&s, SEMEN, V);
    per (i = ZEPHYRUM; i < C; i++)
    {
              CorporaSitus a;
              CorporaSitus b;
              CorporaSitus r;
              CorporaSitus ambo;
              CorporaForma forma;
              CorporaCapsa capsa;
        StereometriaVector p = _vector_fortuitus(&s, 2.0f);
        StereometriaVector q;

        a.positio  = _vector_fortuitus(&s, 5.0f);
        a.versio   = _versio_fortuita(&s);
        b.positio  = _vector_fortuitus(&s, 5.0f);
        b.versio   = _versio_fortuita(&s);
        r          = corpora_situs_relativus(&a, &b);
        ambo       = corpora_situs_componere(&a, &r);
        q          = corpora_situs_punctum(&b, p);
        si (   stereometria_longitudo(stereometria_subtrahere(q,
            corpora_situs_punctum(&ambo, p))) > 1.0e-5f
            || stereometria_longitudo(stereometria_subtrahere(q,
            corpora_situs_punctum(&a, corpora_situs_punctum(&r, p))))
            > 1.0e-5f)
        {
            vitia++;
        }
        /* capsa capsulae: puncta superficiei intus */
        forma = corpora_forma_capsula(p, a.positio, 0.5f);
        capsa = corpora_forma_capsa(&forma, &b, 0.01f);
        q      = stereometria_addere(q, stereometria_scalare(
            stereometria_normalizare(_vector_fortuitus(&s, 1.0f)),
            0.5f));
        si (   q.x < capsa.imum.x || q.y < capsa.imum.y
            || q.z < capsa.imum.z || q.x > capsa.summum.x
            || q.y > capsa.summum.y || q.z > capsa.summum.z)
        {
            vitia++;
        }
    }
    CREDO_AEQUALIS_I32 (vitia, ZEPHYRUM);
}

/* FNV-1a per octetos */
interior i32
_digerere (
                i32  digestum,
    constans vacuum* data,
     memoriae_index  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)data;
                   memoriae_index i;

    per (i = ZEPHYRUM; i < octeti; i++)
    {
        digestum = (digestum ^ (i32)p[i]) * 0x01000193u;
    }
    redde digestum;
}

interior vacuum
_sectio_bita (
    CredoContextus* c)
{
    Sors s;
     i32 digestum = 0x811C9DC5u;
     i32 casus_i;

    (vacuum)c;
    sors_seminare(&s, SEMEN, VI);
    per (casus_i = ZEPHYRUM; casus_i < D; casus_i++)
    {
           CorporaConvexum convexum;
              CorporaForma forma;
              CorporaMoles moles;
              CorporaSitus situs;
        StereometriaVector p[XXIV];
                       i32 i;

        per (i = ZEPHYRUM; i < XXIV; i++)
        {
            p[i] = _vector_fortuitus(&s, 1.0f);
        }
        situs.positio  = _vector_fortuitus(&s, 9.0f);
        situs.versio   = _versio_fortuita(&s);
        corpora_convexum_struere(p, XXIV, &convexum);
        forma = corpora_forma_convexum(&convexum);
        corpora_moles_formae(&forma, 1.5f, &moles);
        moles     = corpora_moles_locare(&moles, &situs);
        digestum  = _digerere(digestum, &convexum, magnitudo(convexum));
        digestum  = _digerere(digestum, &moles, magnitudo(moles));
    }
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "capsae", _sectio_capsae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatio", _sectio_recusatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuita", _sectio_fortuita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "complanata", _sectio_complanata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moles", _sectio_moles, NIHIL, NIHIL, NIHIL, NIHIL },
    { "situs", _sectio_situs, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_forma", SECTIONES);
}
