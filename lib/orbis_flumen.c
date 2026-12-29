/* orbis_flumen.c - flumina ut cursus leves; vide orbis_flumen.h et
 * lib/orbis_flumen.worklog.md */
#include "orbis_flumen.h"

#define SEMEN_LAPSUS   0x800d
/* puncta inter duas cellas vicinas */
#define PARTES         IV
/* quotiens locus cellae cum vicinis fluminis miscetur */
#define LENITAS        IV

/* nodi: cellae fluminum et cellae lacuum marisque quas tangunt */
nomen structura {
    s32* index;       /* per cellam: numerus nodi aut -I */
    s32* cella;
    s32* infra;       /* nodus in quem fluit; -I nullus */
    s32* supra;       /* influens areae maximae; -I nullus */
    s32* x;
    s32* z;
    s32* libra;       /* computata cum cursu suo */
    s32* cursus;      /* cursus nodi; -I nondum */
    s32  numerus;
} Nodi;

/* punctum cursus antequam lapsus inseruntur */
nomen structura {
    s32 x;
    s32 z;
    s32 solum;        /* aqua impleta: libra summa quae licet */
    s32 latitudo;
    b32 coacta;       /* libra hic solum ipsum est (corpus aquae) */
} Exemplar;

interior s32*
_numeros (
    Piscina* piscina,
        s32  numerus)
{
    redde (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)numerus * magnitudo(s32), VIII);
}

/* cella in quam q fluit; -I exitus */
interior s32
_deorsum (
    constans OrbisAqua* a,
                   s32  q)
{
    s32 g_x;
    s32 g_z;

    si (!orbis_fluxus_vicinus((s32)a->fluxus[q], &g_x, &g_z))
    {
        redde -I;
    }
    redde q + g_x + g_z * a->latus;
}

/* aqua per cellam terrae fluens (non lacus, non mare) */
interior b32
_flumen_est (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
                     s32  q)
{
    redde a->lacus[q] == ZEPHYRUM
        && a->area[q] >= mundus->formula.fluminis_limen;
}

/* cella lacus unde flumen exit */
interior b32
_exitus_lacus (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
                     s32  q)
{
    s32 p;

    si (   a->lacus[q] <= ZEPHYRUM
        || a->area[q] < mundus->formula.fluminis_limen)
    {
        redde FALSUM;
    }
    p = _deorsum(a, q);
    redde p >= ZEPHYRUM && _flumen_est(mundus, a, p);
}

interior b32
_nodos_colligere (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
                    Nodi* n)
{
    s32 cellae = a->latus * a->latus;
    s32 k;

    n->numerus  = ZEPHYRUM;
    n->index    = _numeros(piscina, cellae);
    si (!n->index)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        n->index[k] = -I;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 p;

        si (   !_flumen_est(mundus, a, k)
            && !_exitus_lacus(mundus, a, k))
        {
            perge;
        }
        n->index[k]  = ZEPHYRUM;
        p            = _deorsum(a, k);
        si (p >= ZEPHYRUM)
        {
            n->index[p] = ZEPHYRUM;
        }
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        si (n->index[k] == ZEPHYRUM)
        {
            n->index[k] = n->numerus++;
        }
    }
    si (n->numerus == ZEPHYRUM)
    {
        redde VERUM;
    }
    n->cella   = _numeros(piscina, n->numerus);
    n->infra   = _numeros(piscina, n->numerus);
    n->supra   = _numeros(piscina, n->numerus);
    n->x       = _numeros(piscina, n->numerus);
    n->z       = _numeros(piscina, n->numerus);
    n->libra   = _numeros(piscina, n->numerus);
    n->cursus  = _numeros(piscina, n->numerus);
    si (   !n->cella || !n->infra || !n->supra || !n->x || !n->z
        || !n->libra || !n->cursus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 i = n->index[k];
        s32 p;

        si (i < ZEPHYRUM)
        {
            perge;
        }
        n->cella[i]   = k;
        n->supra[i]   = -I;
        n->infra[i]   = -I;
        n->cursus[i]  = -I;
        n->libra[i]   = a->aqua[k];
        n->x[i]       = ((a->x0 + k % a->latus) * ORBIS_CELLA
            + ORBIS_CELLA / II) * ORBIS_FLUMINIS_UNITAS;
        n->z[i]       = ((a->z0 + k / a->latus) * ORBIS_CELLA
            + ORBIS_CELLA / II) * ORBIS_FLUMINIS_UNITAS;
        p = _deorsum(a, k);
        si (   p >= ZEPHYRUM && (_flumen_est(mundus, a, k)
            || _exitus_lacus(mundus, a, k)))
        {
            n->infra[i] = n->index[p];
        }
    }
    /* influens maximus; pares: cella prior */
    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        s32 p = n->infra[k];

        si (p < ZEPHYRUM || a->lacus[n->cella[p]] != ZEPHYRUM)
        {
            perge;
        }
        si (   n->supra[p] < ZEPHYRUM
            || a->area[n->cella[n->supra[p]]] < a->area[n->cella[k]])
        {
            n->supra[p] = k;
        }
    }
    redde VERUM;
}

/* loci cellarum secundum flumen miscentur: anguli craticulae in
 * flexus solvuntur. Fontes, lacus et mare manent */
interior b32
_lenire (
               Piscina* piscina,
    constans OrbisAqua* a,
                  Nodi* n)
{
    s32* x = _numeros(piscina, n->numerus);
    s32* z = _numeros(piscina, n->numerus);
    s32  gyrus;
    s32  k;

    si (!x || !z)
    {
        redde FALSUM;
    }
    per (gyrus = ZEPHYRUM; gyrus < LENITAS; gyrus++)
    {
        per (k = ZEPHYRUM; k < n->numerus; k++)
        {
            s32 i = n->infra[k];
            s32 s = n->supra[k];

            x[k] = n->x[k];
            z[k] = n->z[k];
            si (   i                     >= ZEPHYRUM && s >= ZEPHYRUM
                && a->lacus[n->cella[k]] == ZEPHYRUM)
            {
                x[k] = (n->x[s] + II * n->x[k] + n->x[i]) / IV;
                z[k] = (n->z[s] + II * n->z[k] + n->z[i]) / IV;
            }
        }
        per (k = ZEPHYRUM; k < n->numerus; k++)
        {
            n->x[k] = x[k];
            n->z[k] = z[k];
        }
    }
    redde VERUM;
}

/* latitudo cum radice areae crescit; flumen vix natum (area prope
 * limen) tenue est et plenum fit ubi area fere duplicata est. Ex area
 * SOLA: influens numquam latior est flumine in quod exit */
interior s32
_latitudo (
    constans OrbisMundus* mundus,
                     s32  area)
{
    constans OrbisFormula* f = &mundus->formula;
    s64 radix = (s64)fixus_radix((i64)((s64)area * FIXUS_UNUM
        / f->fluminis_limen * FIXUS_UNUM));
    s64 l      = radix * f->fluminis_latitudo;
    s64 summa  = (s64)f->fluminis_latissimum * FIXUS_UNUM;

    s64 pars   = ((s64)area - f->fluminis_limen) * FIXUS_UNUM
               / f->fluminis_limen + FIXUS_UNUM / V;

    l = pars < FIXUS_UNUM ? l * (pars < FIXUS_UNUM / V
        ? FIXUS_UNUM / V : pars) / FIXUS_UNUM : l;
    redde (s32)(l > summa ? summa : l);
}

/* quantum aqua lenis inter duo exemplaria descendat */
interior s32
_descensus (
    constans OrbisFormula* f,
        constans Exemplar* a,
        constans Exemplar* b)
{
    s64 d_x = (s64)a->x - b->x;
    s64 d_z = (s64)a->z - b->z;
    s64 via = (s64)fixus_radix((i64)(d_x * d_x + d_z * d_z));

    redde (s32)(via * f->fluminis_clivus * (FIXUS_UNUM
        / ORBIS_FLUMINIS_UNITAS) / 10000);
}

/* curva Catmull-Rom per quattuor numeros ad partem t / PARTES */
interior s32
_curva (
    s32 a,
    s32 b,
    s32 c,
    s32 d,
    s32 t)
{
    hic_manens constans s32 PONDERA[PARTES][IV] = {
        { 0, 128, 0, 0 },
        { -9, 111, 29, -3 },
        { -8, 72, 72, -8 },
        { -3, 29, 111, -9 }
    };
    constans s32* p = PONDERA[t];

    redde (s32)(((s64)a * p[ZEPHYRUM] + (s64)b * p[I]
        + (s64)c * p[II] + (s64)d * p[III]) / CXXVIII);
}

/* via[0 .. nodi_viae): nodi a fonte ad finem. Exemplaria per curvam
 * ponuntur; numerum eorum reddit */
interior s32
_exemplaria_ponere (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
           constans Nodi* n,
            constans s32* via,
                     s32  nodi_viae,
                Exemplar* exemplaria)
{
    b32 fons     = a->lacus[n->cella[via[ZEPHYRUM]]] == ZEPHYRUM;
    s32 ultimus  = via[nodi_viae - I];
    s32 m        = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < nodi_viae; k++)
    {
        s32 b      = via[k];
        s32 c      = k + I < nodi_viae ? via[k + I] : b;
        s32 prior  = k > ZEPHYRUM ? via[k - I] : b;
        s32 post   = k + II < nodi_viae ? via[k + II] : c;
        s32 qb     = n->cella[b];
        s32 qc     = n->cella[c];
        s32 lb     = _latitudo(mundus, a->area[qb]);
        /* finis (flumen maius, lacus) latitudinem suam non dat */
        s32 lc = _latitudo(mundus, a->area[k + II < nodi_viae ? qc
               : qb]);
        s32 partes  = k + I < nodi_viae ? PARTES : I;
        s32 t;

        si (fons && k == ZEPHYRUM)
        {
            lb = _latitudo(mundus, mundus->formula.fluminis_limen);
        }
        si (k + I == nodi_viae && k > ZEPHYRUM)
        {
            lb = lc = _latitudo(mundus,
                a->area[n->cella[via[k - I]]]);
        }
        /* influens ad flumen maius secundum cursum eius vertitur */
        si (   k + II == nodi_viae && n->infra[ultimus] >= ZEPHYRUM
            && a->lacus[n->cella[ultimus]] == ZEPHYRUM)
        {
            post = n->infra[ultimus];
        }
        per (t = ZEPHYRUM; t < partes; t++)
        {
            Exemplar* e = &exemplaria[m];

            e->x = _curva(n->x[prior], n->x[b], n->x[c], n->x[post],
                t);
            e->z = _curva(n->z[prior], n->z[b], n->z[c], n->z[post],
                t);
            e->solum = a->aqua[qb] + (a->aqua[qc] - a->aqua[qb])
                / PARTES * t;
            e->latitudo = lb + (lc - lb) / PARTES * t;
            e->coacta = t == ZEPHYRUM
                && (a->lacus[qb] != ZEPHYRUM
                /* labium lacus: aqua plana usque ad id exit, lapsus
                 * infra id, numquam in lacu ipso */
                || (!fons && k == I)
                || a->aqua[qb] - a->altitudo[qb]
                    > ORBIS_STAGNI_ALTITUDO);
            m++;
        }
    }
    redde m;
}

/* cursum unum a nodo 'imus' sursum usque ad fontem scribere */
interior vacuum
_cursum_scribere (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
                    Nodi* n,
                     s32  imus,
                     s32* via,
                Exemplar* exemplaria,
                     s32* librae,
            OrbisFlumina* f)
{
    constans OrbisFormula* formula  = &mundus->formula;
              OrbisCursus* c        = &f->cursus[f->cursuum];
                      i32  semen = (i32)((i64)mundus->semen
                          * 0x9E3779B1u) + SEMEN_LAPSUS;
                      s32 finis      = n->infra[imus];
                      s32 nodi_viae  = ZEPHYRUM;
                      s32 fluminis;       /* nodi cursus proprii */
                      s32 m;
                      s32 k;

    /* lacus nullum supra habet: ibi cursus oritur */
    per (k = imus; k >= ZEPHYRUM; k = n->supra[k])
    {
        via[nodi_viae++]  = k;
        n->cursus[k]      = f->cursuum;
    }
    fluminis = nodi_viae;
    per (k = ZEPHYRUM; k < nodi_viae / II; k++)
    {
        s32 t = via[k];

        via[k]                  = via[nodi_viae - I - k];
        via[nodi_viae - I - k]  = t;
    }
    si (finis >= ZEPHYRUM)
    {
        via[nodi_viae++] = finis;
    }
    si (nodi_viae < II)
    {
        redde;            /* cella una in margine: linea nulla */
    }
    m = _exemplaria_ponere(mundus, a, n, via, nodi_viae, exemplaria);

    /* LIBRA a fine sursum: leniter, et ubi solum satis supra est
     * lapsus ad solum */
    librae[m - I] = finis >= ZEPHYRUM ? n->libra[finis]
        : exemplaria[m - I].solum;
    per (k = m - II; k >= ZEPHYRUM; k--)
    {
        constans Exemplar* e = &exemplaria[k];
        s32 lenis  = librae[k + I] + _descensus(formula, e,
            &exemplaria[k + I]);
        s32 sors   = fixus_fortuitum((i32)e->x, (i32)e->z, semen);
        s32 limen  = formula->lapsus_minimus * FIXUS_UNUM + sors
            * (formula->lapsus_maximus - formula->lapsus_minimus);
        /* in clivo arduo: aqua per plura intervalla colligitur, ne
         * gradus aequales ut scalae fiant */
        s32 arduum = fixus_duc(e->solum - exemplaria[k + I].solum,
            FIXUS_UNUM + III * sors);

        arduum = arduum > formula->lapsus_summus * FIXUS_UNUM
            ? formula->lapsus_summus * FIXUS_UNUM : arduum;
        limen  = arduum > limen ? arduum : limen;

        librae[k] = lenis;
        si (lenis >= e->solum || e->coacta || e->solum - lenis >= limen)
        {
            librae[k] = e->solum;
        }
    }

    c->primum     = f->punctorum;
    c->origo      = a->lacus[n->cella[via[ZEPHYRUM]]] > ZEPHYRUM
        ? ORBIS_FINIS_LACUS : ORBIS_FINIS_CAPUT;
    c->in_cursum  = -I;
    c->finis      = ORBIS_FINIS_MARGO;
    si (finis >= ZEPHYRUM)
    {
        s32 l = a->lacus[n->cella[finis]];

        c->finis = l == ORBIS_MARE ? ORBIS_FINIS_MARE
            : l > ZEPHYRUM ? ORBIS_FINIS_LACUS : ORBIS_FINIS_FLUMEN;
        si (l == ZEPHYRUM)
        {
            c->in_cursum = n->cursus[finis];
        }
    }
    per (k = ZEPHYRUM; k < m; k++)
    {
           constans Exemplar* e = &exemplaria[k];
        OrbisFluminisPunctum* p = &f->puncta[f->punctorum++];

        p->x         = e->x;
        p->z         = e->z;
        p->libra     = librae[k];
        p->latitudo  = e->latitudo;
        p->lapsus    = ZEPHYRUM;
        si (k % PARTES == ZEPHYRUM && k / PARTES < fluminis)
        {
            n->libra[via[k / PARTES]] = librae[k];
        }
        si (k + I < m)
        {
            constans Exemplar* g     = &exemplaria[k + I];
                          s32  lenis  = _descensus(formula, e,
                              g);

            si (librae[k] - librae[k + I] > lenis)
            {
                /* LAPSUS in quarta parte prima intervalli; reliquum
                 * leniter */
                OrbisFluminisPunctum* q = &f->puncta[f->punctorum++];

                q->x         = e->x + (g->x - e->x) / IV;
                q->z         = e->z + (g->z - e->z) / IV;
                q->libra     = librae[k + I] + lenis / IV * III;
                q->latitudo  = e->latitudo;
                q->lapsus    = ZEPHYRUM;
                p->lapsus    = p->libra - q->libra;
                f->lapsuum++;
            }
        }
    }
    c->numerus = f->punctorum - c->primum;
    f->cursuum++;
}

OrbisFlumina*
orbis_flumina_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
      constans OrbisAqua* a)
{
    OrbisFlumina* f;
        Exemplar* exemplaria;
            Nodi  n;
             s32* via;
             s32* librae;
             s32* agmen;          /* nodi imi cursuum scribendorum */
             s32  caput = ZEPHYRUM;
             s32  cauda = ZEPHYRUM;
             s32  k;

    si (   !piscina || !mundus || !a
        || mundus->formula.fluminis_limen <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    f = (OrbisFlumina*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisFlumina), VIII);
    si (!f || !_nodos_colligere(piscina, mundus, a, &n))
    {
        redde NIHIL;
    }
    f->puncta     = NIHIL;
    f->punctorum  = ZEPHYRUM;
    f->cursus     = NIHIL;
    f->cursuum    = ZEPHYRUM;
    f->lapsuum    = ZEPHYRUM;
    si (n.numerus == ZEPHYRUM)
    {
        redde f;
    }
    si (!_lenire(piscina, a, &n))
    {
        redde NIHIL;
    }
    /* quisque nodus unum intervallum ad infra habet (PARTES
     * exemplaria, quodque cum lapsu) et cursus quisque finem */
    f->puncta = (OrbisFluminisPunctum*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)n.numerus * (II * PARTES + I)
        * magnitudo(OrbisFluminisPunctum), VIII);
    f->cursus = (OrbisCursus*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)n.numerus * magnitudo(OrbisCursus), VIII);
    exemplaria = (Exemplar*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(n.numerus + I) * PARTES
        * magnitudo(Exemplar), VIII);
    librae  = _numeros(piscina, (n.numerus + I) * PARTES);
    via     = _numeros(piscina, n.numerus + I);
    agmen   = _numeros(piscina, n.numerus);
    si (   !f->puncta || !f->cursus || !exemplaria || !librae || !via
        || !agmen)
    {
        redde NIHIL;
    }
    /* OSTIA: flumen quod in lacum, in mare aut in marginem exit */
    per (k = ZEPHYRUM; k < n.numerus; k++)
    {
        s32 i = n.infra[k];

        si (   a->lacus[n.cella[k]] == ZEPHYRUM
            && _flumen_est(mundus, a, n.cella[k])
            && (i < ZEPHYRUM || a->lacus[n.cella[i]] != ZEPHYRUM))
        {
            agmen[cauda++] = k;
        }
    }
    /* cursus maior ante influentes: libra eius iam nota est */
    dum (caput < cauda)
    {
        s32 imus = agmen[caput++];
        s32 q;

        _cursum_scribere(mundus, a, &n, imus, via, exemplaria, librae,
            f);
        per (q = imus; q >= ZEPHYRUM; q = n.supra[q])
        {
            s32 cella = n.cella[q];
            s32 v;

            si (a->lacus[cella] != ZEPHYRUM)
            {
                frange;
            }
            per (v = ZEPHYRUM; v < VIII; v++)
            {
                s32 g_x;
                s32 g_z;
                s32 v_x;
                s32 v_z;
                s32 i;

                (vacuum)orbis_fluxus_vicinus(v, &g_x, &g_z);
                v_x = cella % a->latus + g_x;
                v_z = cella / a->latus + g_z;
                si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM
                    || v_x >= a->latus || v_z >= a->latus)
                {
                    perge;
                }
                i = n.index[v_z * a->latus + v_x];
                si (i >= ZEPHYRUM && n.infra[i] == q && n.supra[q] != i)
                {
                    agmen[cauda++] = i;
                }
            }
        }
    }
    redde f;
}
