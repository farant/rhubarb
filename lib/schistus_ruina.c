/* schistus_ruina.c - vide schistus_ruina.h */
#include "schistus_ruina.h"
#include "fixus.h"
#include "mathematica.h"
#include <string.h>

#define DUO_PI            6.283185307179586
/* tangens declivitatis: XXXIII gradus fere */
#define DECLIVITAS        0.65f
#define TABULAE_MAXIMAE   1500
#define ANGULI_TABULAE    VII
#define CELLAE_MAXIMAE    LXIV

#define RIVUS_LUMBI       I
#define RIVUS_LOCI        II
#define RIVUS_MENSURAE    III
#define RIVUS_SITUS       IV
#define RIVUS_FORMAE      V
#define RIVUS_SCRUPORUM   VI

interior f32
_fortuna (
    constans SchistusRuina* r,
                       s32  a,
                       s32  b,
                       i32  rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b,
        fixus_dispersio(rivus, r->semen, 571u)) / (f32)FIXUS_UNUM;
}

/* strepitus lenis unius axis, [0, 1) */
interior f32
_unda (
    constans SchistusRuina* r,
                       f32  locus)
{
    s32 cella  = (s32)locus - (locus < 0.0f ? I : ZEPHYRUM);
    f32 pars   = locus - (f32)cella;
    f32 a      = _fortuna(r, cella, ZEPHYRUM, RIVUS_LUMBI);
    f32 b      = _fortuna(r, cella + I, ZEPHYRUM, RIVUS_LUMBI);

    pars = pars * pars * (3.0f - 2.0f * pars);
    redde a + (b - a) * pars;
}

/* altitudo declivitatis: coni per murum inaequales, ad fines nihil */
interior f32
_declivitas (
    constans SchistusRuina* r,
                       f32  per_murum,
                       f32  a_muro)
{
    f32 finis  = per_murum / r->longa;
    f32 alta   = r->alta * (0.35f + 0.65f * _unda(r, per_murum
        / (r->alta * 1.3f + 1.0f)));

    finis  *= finis;
    alta   *= 1.0f - finis * finis;
    redde alta - (a_muro > 0.0f ? a_muro : 0.0f) * DECLIVITAS;
}

interior StereometriaVector
_locus (
    constans SchistusRuina* r,
                       f32  per_murum,
                       f32  a_muro,
                       f32  altitudo)
{
    StereometriaVector p = stereometria_addere(r->pes,
        stereometria_addere(
            stereometria_scalare(r->secundum, per_murum),
            stereometria_scalare(r->foras, a_muro)));

    p.y += altitudo;
    redde p;
}

/* triangulum cum normali versus 'extra' */
interior vacuum
_triangulum (
                 StatuaStructor* structor,
                            s32  materia,
                            b32  plana,
    constans StereometriaVector* p,
                   constans f32* coordinatae,
             StereometriaVector  intus)
{
    (vacuum)statua_structor_triangulum(structor, materia, p[ZEPHYRUM],
        p[I], p[II], intus, plana ? NIHIL : coordinatae);
}

/* tabula una: polygonum inaequale, facies duae parallelae */
interior vacuum
_tabulam_ponere (
     constans SchistusRuina* r,
    constans SchistusVestis* vestis,
             StatuaStructor* structor,
         StereometriaVector  centrum,
         StereometriaVector  normalis,
                        s32  k,
                        f32  longa)
{
    StereometriaVector imus[ANGULI_TABULAE];
    StereometriaVector summus[ANGULI_TABULAE];
    StereometriaVector axis_u;
    StereometriaVector axis_v;
                   f32 locus_u[ANGULI_TABULAE];
                   f32 locus_v[ANGULI_TABULAE];
                   f32 tegula = SCHISTUS_SUPERFICIES_TEGULA
                       / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
                   f32 lata = longa * (0.5f + 0.3f * _fortuna(r, k, I,
                       RIVUS_MENSURAE));
                   f32 crassa = longa * (0.09f + 0.11f * _fortuna(r, k,
                       II, RIVUS_MENSURAE));
                   f32 motus = _fortuna(r, k, III, RIVUS_MENSURAE);
                   s32 tonus = (s32)(_fortuna(r, k, IV,
                       RIVUS_MENSURAE) * (f32)SCHISTUS_PETRAE_TONI);
                   f64 sinus;
                   f64 cosinus;
                   s32 a;

    mathematica_sinus_cosinus(DUO_PI * (f64)_fortuna(r, k, V,
        RIVUS_MENSURAE), &sinus, &cosinus);
    axis_u = stereometria_vector((f32)cosinus, 0.0f, (f32)sinus);
    axis_u = stereometria_normalizare(stereometria_subtrahere(axis_u,
        stereometria_scalare(normalis, stereometria_productum(axis_u,
            normalis))));
    axis_v = stereometria_crux(normalis, axis_u);
    per (a = ZEPHYRUM; a < ANGULI_TABULAE; a++)
    {
        f64 angulus = DUO_PI * ((f64)a + 0.7 * ((f64)_fortuna(r, k,
            a, RIVUS_FORMAE) - 0.5)) / (f64)ANGULI_TABULAE;
        f32 radius = 0.82f + 0.3f * _fortuna(r, k, a + XVI,
            RIVUS_FORMAE);

        StereometriaVector p;

        mathematica_sinus_cosinus(angulus, &sinus, &cosinus);
        locus_u[a] = (f32)cosinus * radius * longa * 0.5f;
        locus_v[a] = (f32)sinus * radius * lata * 0.5f;
        p = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(axis_u, locus_u[a]),
            stereometria_scalare(axis_v, locus_v[a])));
        summus[a] = stereometria_addere(p, stereometria_scalare(
            normalis, crassa * 0.5f));
        /* facies ima paulum alia: margo non murus rectus est */
        imus[a] = stereometria_subtrahere(stereometria_addere(p,
            stereometria_scalare(stereometria_subtrahere(p, centrum),
                0.16f * (_fortuna(r, k, a + XXXII, RIVUS_FORMAE)
                    - 0.5f))),
            stereometria_scalare(normalis, crassa * 0.5f));
    }
    per (a = ZEPHYRUM; a < ANGULI_TABULAE; a++)
    {
                       s32 b = (a + I) % ANGULI_TABULAE;
        StereometriaVector p[III];
                       f32 c[VI];
                       f32 latus = stereometria_longitudo(
                           stereometria_subtrahere(summus[b],
                               summus[a])) / tegula;
                       s32 margo = vestis->indices[
                           SCHISTUS_FACIES_FRACTURA][tonus];
                       s32 facies = vestis->indices[
                           SCHISTUS_FACIES_LAMINA][tonus];

        c[ZEPHYRUM]  = motus;
        c[I]         = motus;
        c[II]        = motus + latus;
        c[III]       = motus;
        c[IV]        = motus + latus;
        c[V]         = motus + crassa / tegula;
        p[ZEPHYRUM]  = imus[a];
        p[I]         = imus[b];
        p[II]        = summus[b];
        _triangulum(structor, margo, vestis->plana, p, c, centrum);
        c[II]   = motus + latus;
        c[III]  = motus + crassa / tegula;
        c[IV]   = motus;
        c[V]    = motus + crassa / tegula;
        p[I]    = summus[b];
        p[II]   = summus[a];
        _triangulum(structor, margo, vestis->plana, p, c, centrum);
        si (a > ZEPHYRUM && b > ZEPHYRUM)
        {
            c[ZEPHYRUM]  = motus + locus_u[ZEPHYRUM] / tegula;
            c[I]         = motus + locus_v[ZEPHYRUM] / tegula;
            c[II]        = motus + locus_u[a] / tegula;
            c[III]       = motus + locus_v[a] / tegula;
            c[IV]        = motus + locus_u[b] / tegula;
            c[V]         = motus + locus_v[b] / tegula;
            p[ZEPHYRUM]  = summus[ZEPHYRUM];
            p[I]         = summus[a];
            p[II]        = summus[b];
            _triangulum(structor, facies, vestis->plana, p, c,
                centrum);
            p[ZEPHYRUM]  = imus[ZEPHYRUM];
            p[I]         = imus[a];
            p[II]        = imus[b];
            _triangulum(structor, facies, vestis->plana, p, c,
                centrum);
        }
    }
}

/* scrupi minuti sub tabulis: superficies aspera, paulum infra */
interior vacuum
_scrupos_struere (
     constans SchistusRuina* r,
    constans SchistusVestis* vestis,
             StatuaStructor* structor)
{
    f32 cella  = r->tabula * 0.3f;
    f32 lata   = r->alta / DECLIVITAS + cella;
    s32 per_l;
    s32 per_w;
    s32 i;
    s32 j;
    s32 q;

    si (2.0f * r->longa / cella > (f32)(CELLAE_MAXIMAE * II))
    {
        cella = 2.0f * r->longa / (f32)(CELLAE_MAXIMAE * II);
    }
    per_l = (s32)(2.0f * r->longa / cella) + I;
    per_w = (s32)(lata / cella) + II;
    per_w = per_w > CELLAE_MAXIMAE ? CELLAE_MAXIMAE : per_w;
    per (i = ZEPHYRUM; i < per_l; i++)
    {
        per (j = -II; j < per_w; j++)
        {
            StereometriaVector p[IV];
                           b32 supra = FALSUM;

            per (q = ZEPHYRUM; q < IV; q++)
            {
                s32 a = i + (q & I);
                s32 b = j + (q >> I);
                f32 l = (f32)a * cella - r->longa + cella * 0.6f
                    * (_fortuna(r, a, b, RIVUS_SCRUPORUM) - 0.5f);
                f32 w = (f32)b * cella;
                f32 y = _declivitas(r, l, w) - r->tabula * 0.12f
                    + cella * 0.6f * (_fortuna(r, a, b,
                        RIVUS_SCRUPORUM + I) - 0.5f);

                supra  = supra || y > 0.0f;
                p[q]   = _locus(r, l, w, y);
            }
            si (supra)
            {
                StereometriaVector t[III];
                StereometriaVector intus = p[ZEPHYRUM];
                               f32 c[VI];

                intus.y -= 10.0f;
                per (q = ZEPHYRUM; q < VI; q++)
                {
                    c[q] = _fortuna(r, i * VI + q, j, RIVUS_FORMAE);
                }
                t[ZEPHYRUM]  = p[ZEPHYRUM];
                t[I]         = p[I];
                t[II]        = p[III];
                _triangulum(structor, vestis->indices[
                    SCHISTUS_FACIES_FRACTURA][II], vestis->plana, t, c,
                    intus);
                t[I]   = p[III];
                t[II]  = p[II];
                _triangulum(structor, vestis->indices[
                    SCHISTUS_FACIES_FRACTURA][II], vestis->plana, t, c,
                    intus);
            }
        }
    }
}

i32
schistus_ruinam_struere (
     constans SchistusRuina* ruina,
    constans SchistusVestis* vestis,
             StatuaStructor* structor)
{
    f32 passus;
    f32 lata;
    s32 per_l;
    s32 per_w;
    s32 i;
    s32 j;
    i32 n = ZEPHYRUM;

    si (   !ruina || !vestis || !structor || !(ruina->longa > 0.0f)
        || !(ruina->alta > 0.0f) || !(ruina->tabula > 0.0f))
    {
        redde ZEPHYRUM;
    }
    _scrupos_struere(ruina, vestis, structor);
    passus = ruina->tabula * 0.36f;
    /* ultra acervum: tabulae paucae in humo sparsae */
    lata   = ruina->alta / DECLIVITAS + ruina->tabula * 2.0f;
    dum (2.0f * ruina->longa * lata / (passus * passus)
        > (f32)TABULAE_MAXIMAE)
    {
        passus *= 1.1f;
    }
    per_l = (s32)(2.0f * ruina->longa / passus);
    per_w = (s32)(lata / passus) + I;
    per (i = ZEPHYRUM; i < per_l; i++)
    {
        per (j = ZEPHYRUM; j < per_w; j++)
        {
            s32 k = i * CCLVI + j;
            f32 l = ((f32)i + _fortuna(ruina, k, ZEPHYRUM,
                RIVUS_LOCI)) * passus - ruina->longa;
            f32 w = ((f32)j + _fortuna(ruina, k, I, RIVUS_LOCI))
                * passus;
            f32 y      = _declivitas(ruina, l, w);
            f32 magna  = _fortuna(ruina, k, ZEPHYRUM, RIVUS_MENSURAE);
            f32 longa   = ruina->tabula * (0.28f + 0.72f * magna
                * magna * magna);
            f32 obliqua = _fortuna(ruina, k, ZEPHYRUM, RIVUS_SITUS)
                > 0.9f ? 0.75f : 0.3f;
            StereometriaVector normalis;

            si (y < 0.0f)
            {
                /* extra pedem: quo longius eo rarior */
                si (_fortuna(ruina, k, II, RIVUS_LOCI)
                    > 0.35f + y * 0.35f)
                {
                    perge;
                }
                y         = longa * 0.03f;
                normalis  = stereometria_vector(0.0f, 1.0f, 0.0f);
                obliqua   = 0.12f;
            }
            alioquin
            {
                normalis = stereometria_addere(stereometria_vector(
                    0.0f, 1.0f, 0.0f), stereometria_scalare(
                    ruina->foras, DECLIVITAS * 0.8f));
            }
            normalis = stereometria_normalizare(stereometria_addere(
                stereometria_normalizare(normalis),
                stereometria_addere(
                    stereometria_scalare(ruina->secundum, II * obliqua
                        * (_fortuna(ruina, k, I, RIVUS_SITUS)
                            - 0.5f)),
                    stereometria_scalare(ruina->foras, II * obliqua
                        * (_fortuna(ruina, k, II, RIVUS_SITUS)
                            - 0.5f)))));
            _tabulam_ponere(ruina, vestis, structor, _locus(ruina, l,
                w, y), normalis, k, longa);
            n++;
        }
    }
    redde n;
}

i32
schistus_tabulas_struere (
    constans SchistusVestis* vestis,
             StatuaStructor* structor,
                        i32  semen,
                        f32  longa,
                        i32  numerus)
{
    SchistusRuina r;
              f32 y = 0.03f * longa;
              i32 k;

    si (!vestis || !structor || !(longa > 0.0f))
    {
        redde ZEPHYRUM;
    }
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.semen = semen;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 brevior = longa * (k ? 0.72f - 0.12f * (f32)(k - I) : 1.0f);
        f32 motus_x = _fortuna(&r, (s32)k, ZEPHYRUM, RIVUS_LOCI)
            - 0.5f;
        f32 motus_z = _fortuna(&r, (s32)k, I, RIVUS_LOCI) - 0.5f;
        f32 nutus_x = _fortuna(&r, (s32)k, ZEPHYRUM, RIVUS_SITUS)
            - 0.5f;
        f32 nutus_z  = _fortuna(&r, (s32)k, I, RIVUS_SITUS) - 0.5f;
        f32 vis      = k ? 0.4f : 0.0f;

        _tabulam_ponere(&r, vestis, structor,
            stereometria_vector(motus_x * longa * vis, y,
                motus_z * longa * vis),
            stereometria_normalizare(stereometria_vector(
                nutus_x * 0.3f, 1.0f, nutus_z * 0.3f)),
            (s32)k, brevior);
        y += 0.13f * longa;
    }
    redde numerus;
}
