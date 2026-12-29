/*
 * corpora_articuli_exacti.c - articuli coniuncti simul soluti (vide
 * corpora_articuli_exacti_interna.h)
 */

#include "corpora_articuli_exacti_interna.h"

#include <math.h>
#include <string.h>

#define LENITAS              1.0e-5
/* infra hanc partem diagonalis ordo superfluus est */
#define PARS_SUPERFLUA       1.0e-12
#define NULLUS               0xFFFFFFFFu

structura ExactaMassa {
    f64 e[EXACTI_ORDINES * EXACTI_ORDINES];    /* ordo, columna */
};

/* index per @sequens; in columnis sine eo, continue */
structura ExactusVicinus {
    i32 nodus;
    i32 massa;
    i32 sequens;
};

structura ExactusStatus {
            f64 vis[EXACTI_ORDINES][III];
            f64 gyrus[II][EXACTI_ORDINES][III];      /* r x vis + m */
            f64 responsum[II][EXACTI_ORDINES][III];  /* inversa . gyrus */
            f64 diagonalis[EXACTI_ORDINES];
    ExactaMassa massa;                               /* diagonalis */
            i32 primus;                              /* vicinus */
            i32 gradus;                              /* vicini restantes */
            i32 sedes;                               /* in ordine;
                                                        NULLUS: restat */
            i32 columna;                             /* prima */
            i32 columnarum;
            i32 visus;
            i32 loci[II];                            /* in paribus */
};


/* ==================================================
 * COMPLEXUS ET ORDO
 * ================================================== */

memoriae_index
corpora_exacti_magnitudo (
    i32 articulorum)
{
    redde (memoriae_index)articulorum * (magnitudo(ExactusNodus)
        + magnitudo(ExactusStatus) + EXACTI_MASSAE
        * (magnitudo(ExactaMassa) + III * magnitudo(ExactusVicinus))
        + VI * magnitudo(i32)) + XVI;
}

ExactiOpus
corpora_exacti_creare (
    vacuum* memoria,
       i32  articulorum)
{
    ExactiOpus o;
           i32 massae = articulorum * EXACTI_MASSAE;

    o.numerus   = articulorum;
    o.nodi      = (ExactusNodus*)memoria;
    o.status    = (ExactusStatus*)(vacuum*)(o.nodi + articulorum);
    o.massae    = (ExactaMassa*)(vacuum*)(o.status + articulorum);
    o.vicini    = (ExactusVicinus*)(vacuum*)(o.massae + massae);
    o.columnae  = o.vicini + II * massae;
    o.sedes     = (i32*)(vacuum*)(o.columnae + massae);
    redde o;
}

/* massa paris; si deest et @massarum datur, nova. Redde: NULLUS si
 * locus deest */
interior i32
_par_quaerere (
    ExactiOpus* o,
           i32  x,
           i32  y,
           i32* massarum,
           i32  finis)
{
    i32 i;
    i32 k;

    per (i = o->status[x].primus; i != NULLUS; i = o->vicini[i].sequens)
    {
        si (o->vicini[i].nodus == y)
        {
            redde o->vicini[i].massa;
        }
    }
    si (*massarum >= finis)
    {
        redde NULLUS;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        i32 a = k == ZEPHYRUM ? x : y;

        i                     = II * *massarum + k;
        o->vicini[i].nodus    = k == ZEPHYRUM ? y : x;
        o->vicini[i].massa    = *massarum;
        o->vicini[i].sequens  = o->status[a].primus;
        o->status[a].primus   = i;
        o->status[a].gradus++;
    }
    redde (*massarum)++;
}

/* paria (corpus, nodus) secundum corpus, deinde nodum ordinare.
 * @paria: corpus mobile ut locus Mobile relativus */
interior i32
_corpora_colligere (
    constans ExactiOpus* o,
                    i32* paria)
{
    constans Mobile* basis    = NIHIL;
                i32  numerus  = ZEPHYRUM;
                i32  spatium;
                i32  i;
                i32  k;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            constans Mobile* q = k == ZEPHYRUM ? o->nodi[i].a
                : o->nodi[i].b;

            si (q->moles_inversa > 0.0f && (!basis || q < basis))
            {
                basis = q;
            }
        }
    }
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        per (k = ZEPHYRUM; k < II; k++)
        {
            constans Mobile* q = k == ZEPHYRUM ? o->nodi[i].a
                : o->nodi[i].b;

            si (   q->moles_inversa > 0.0f
                && o->nodi[i].ordines > ZEPHYRUM)
            {
                paria[II * numerus]      = (i32)(q - basis);
                paria[II * numerus + I]  = II * i + k;
                numerus++;
            }
        }
    }
    per (spatium = numerus / II; spatium > ZEPHYRUM; spatium /= II)
    {
        per (i = spatium; i < numerus; i++)
        {
            i32 corpus  = paria[II * i];
            i32 nodus   = paria[II * i + I];

            per (k = i; k >= spatium; k -= spatium)
            {
                i32 j = II * (k - spatium);

                si (   paria[j] < corpus
                    || (paria[j] == corpus && paria[j + I] <= nodus))
                {
                    frange;
                }
                paria[II * k]      = paria[j];
                paria[II * k + I]  = paria[j + I];
            }
            paria[II * k]      = corpus;
            paria[II * k + I]  = nodus;
        }
    }
    redde numerus;
}

/* complexum @membra eliminare; massae usque ad @finem. Redde: FALSUM si
 * locus deest */
interior b32
_eliminare (
    ExactiOpus* o,
           i32* membra,
           i32  numerus,
           i32* massarum,
           i32  finis,
           i32* columnarum)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        ExactusStatus* s;
                  i32  optimus = i;
                  i32  v;
                  i32  p;
                  i32  q;

        per (k = i + I; k < numerus; k++)
        {
            i32 a = o->status[membra[k]].gradus;
            i32 b = o->status[membra[optimus]].gradus;

            si (a < b || (a == b && membra[k] < membra[optimus]))
            {
                optimus = k;
            }
        }
        v                = membra[optimus];
        membra[optimus]  = membra[i];
        membra[i]        = v;
        s                = &o->status[v];
        s->sedes         = i;
        s->columna       = *columnarum;
        s->columnarum    = ZEPHYRUM;
        per (p = s->primus; p != NULLUS; p = o->vicini[p].sequens)
        {
            si (o->status[o->vicini[p].nodus].sedes == NULLUS)
            {
                o->columnae[*columnarum] = o->vicini[p];
                (*columnarum)++;
                s->columnarum++;
                o->status[o->vicini[p].nodus].gradus--;
            }
        }
        /* vicini restantes inter se iunguntur */
        per (p = ZEPHYRUM; p < s->columnarum; p++)
        {
            per (q = p + I; q < s->columnarum; q++)
            {
                si (_par_quaerere(o, o->columnae[s->columna + p].nodus,
                    o->columnae[s->columna + q].nodus, massarum, finis)
                    == NULLUS)
                {
                    redde FALSUM;
                }
            }
        }
    }
    redde VERUM;
}

vacuum
corpora_exacti_ordinare (
    ExactiOpus* o)
{
    i32* membra      = o->sedes;
    i32* paria       = o->sedes + o->numerus;
    i32  parium      = _corpora_colligere(o, paria);
    i32  massarum    = ZEPHYRUM;
    i32  columnarum  = ZEPHYRUM;
    i32  positi      = ZEPHYRUM;
    i32  i;
    i32  k;
    i32  l;

    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        o->status[i].loci[ZEPHYRUM]  = NULLUS;
        o->status[i].loci[I]         = NULLUS;
        o->status[i].primus          = NULLUS;
        o->status[i].gradus          = ZEPHYRUM;
        o->status[i].sedes           = NULLUS;
        o->status[i].visus           = ZEPHYRUM;
        o->nodi[i].exclusus          = ZEPHYRUM;
    }
    per (i = ZEPHYRUM; i < parium; i++)
    {
        k                               = paria[II * i + I];
        o->status[k / II].loci[k % II]  = i;
    }
    per (i = ZEPHYRUM; i < o->numerus; i++)
    {
        i32 initium    = positi;
        i32 finis;
        i32 lecti;
        i32 massa    = massarum;
        i32 columna  = columnarum;
        b32 bene     = VERUM;

        si (   o->status[i].visus != ZEPHYRUM
            || o->nodi[i].ordines == ZEPHYRUM)
        {
            perge;
        }
        /* complexus: nodi per corpora communia */
        membra[positi++]    = i;
        o->status[i].visus  = I;
        per (lecti = initium; lecti < positi; lecti++)
        {
            per (l = ZEPHYRUM; l < II; l++)
            {
                i32 p;

                k = o->status[membra[lecti]].loci[l];
                si (k == NULLUS)
                {
                    perge;
                }
                per (p = k; p > ZEPHYRUM && paria[II * (p - I)]
                    == paria[II * k]; p--)
                {
                }
                per (; p < parium && paria[II * p] == paria[II * k];
                    p++)
                {
                    i32 n = paria[II * p + I] / II;

                    si (o->status[n].visus == ZEPHYRUM)
                    {
                        o->status[n].visus  = I;
                        membra[positi++]    = n;
                    }
                }
            }
        }
        finis = massa + (positi - initium) * EXACTI_MASSAE;
        /* paria prima */
        per (lecti = initium; lecti < positi && bene; lecti++)
        {
            per (l = ZEPHYRUM; l < II && bene; l++)
            {
                i32 p;

                k = o->status[membra[lecti]].loci[l];
                si (k == NULLUS)
                {
                    perge;
                }
                per (p = k + I; p < parium && paria[II * p]
                    == paria[II * k] && bene; p++)
                {
                    si (paria[II * p + I] / II != membra[lecti])
                    {
                        bene = _par_quaerere(o, membra[lecti],
                            paria[II * p + I] / II, &massarum, finis)
                            != NULLUS;
                    }
                }
            }
        }
        bene = bene && _eliminare(o, membra + initium, positi - initium,
            &massarum, finis, &columnarum);
        si (!bene)
        {
            per (k = initium; k < positi; k++)
            {
                o->nodi[membra[k]].exclusus  = I;
                o->nodi[membra[k]].ordines   = ZEPHYRUM;
            }
            massarum    = massa;
            columnarum  = columna;
            positi      = initium;
        }
        alioquin
        {
            per (k = initium; k < positi; k++)
            {
                o->status[membra[k]].sedes  = k;
                o->nodi[membra[k]].initium  = initium;
                o->nodi[membra[k]].finis    = positi;
            }
        }
    }
    o->massarum  = massarum;
    o->soluti    = positi;
    o->parium    = parium;
}


/* ==================================================
 * FACTORES
 * ================================================== */

interior f64
_ternum (
    constans f64* a,
    constans f64* b)
{
    redde a[ZEPHYRUM] * b[ZEPHYRUM] + a[I] * b[I] + a[II] * b[II];
}

/* massa ubi posterior ordines, prior columnas dat */
interior ExactaMassa*
_massa (
    constans ExactiOpus* o,
                    i32  prior,
                    i32  posterior)
{
    constans ExactusStatus* s = &o->status[prior];
                       i32  i;

    per (i = s->columna; i < s->columna + s->columnarum; i++)
    {
        si (o->columnae[i].nodus == posterior)
        {
            redde &o->massae[o->columnae[i].massa];
        }
    }
    redde NIHIL;
}

interior vacuum
_nodum_parare (
     constans ExactusNodus* n,
             ExactusStatus* s)
{
    i32 i;
    i32 j;
    i32 k;

    per (i = ZEPHYRUM; i < n->ordines; i++)
    {
        s->vis[i][ZEPHYRUM]  = (f64)n->vis[i].x;
        s->vis[i][I]         = (f64)n->vis[i].y;
        s->vis[i][II]        = (f64)n->vis[i].z;
        per (k = ZEPHYRUM; k < II; k++)
        {
              constans Mobile* q = k == ZEPHYRUM ? n->a : n->b;
           StereometriaVector  r = k == ZEPHYRUM ? n->brachium_a
               : n->brachium_b;
                          f64* g = s->gyrus[k][i];

            g[ZEPHYRUM]  = (f64)r.y * (f64)n->vis[i].z - (f64)r.z
                * (f64)n->vis[i].y + (f64)n->momentum[i].x;
            g[I]         = (f64)r.z * (f64)n->vis[i].x - (f64)r.x
                * (f64)n->vis[i].z + (f64)n->momentum[i].y;
            g[II]        = (f64)r.x * (f64)n->vis[i].y - (f64)r.y
                * (f64)n->vis[i].x + (f64)n->momentum[i].z;
            per (j = ZEPHYRUM; j < III; j++)
            {
                /* media duarum: inversa in f32 paene symmetrica est */
                s->responsum[k][i][j] = 0.5 * (
                    ((f64)q->inversa.e[j] + (f64)q->inversa.e[III * j])
                    * g[ZEPHYRUM]
                    + ((f64)q->inversa.e[III + j]
                    + (f64)q->inversa.e[III * j + I]) * g[I]
                    + ((f64)q->inversa.e[VI + j]
                    + (f64)q->inversa.e[III * j + II]) * g[II]);
            }
        }
    }
}

/* A[x][y] += responsum corporis communis; @latus_x, @latus_y latera */
interior vacuum
_massam_addere (
      constans ExactiOpus* o,
                      i32  x,
                      i32  latus_x,
                      i32  y,
                      i32  latus_y,
                      f64* e)
{
     constans ExactusNodus* n = &o->nodi[x];
    constans ExactusStatus* s = &o->status[x];
    constans ExactusStatus* t = &o->status[y];
                       f64  m = (f64)(latus_x == ZEPHYRUM ? n->a : n->b)
                           ->moles_inversa;
                       f64 signum = latus_x == latus_y ? 1.0 : -1.0;
                       i32 i;
                       i32 j;

    per (i = ZEPHYRUM; i < n->ordines; i++)
    {
        per (j = ZEPHYRUM; j < o->nodi[y].ordines; j++)
        {
            e[i * EXACTI_ORDINES + j] += signum * (m
                * _ternum(s->vis[i], t->vis[j])
                + _ternum(s->gyrus[latus_x][i],
                t->responsum[latus_y][j]));
        }
    }
}

/* e = G G^T, G infra; in diagonali 1 / G. */
interior vacuum
_diagonalem_resolvere (
              f64* e,
    constans  f64* diagonalis,
              i32  n)
{
    i32 i;
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < n; j++)
    {
        per (i = j; i < n; i++)
        {
            f64 x = e[i * EXACTI_ORDINES + j];

            per (k = ZEPHYRUM; k < j; k++)
            {
                x -= e[i * EXACTI_ORDINES + k]
                    * e[j * EXACTI_ORDINES + k];
            }
            si (i == j)
            {
                /* superfluus: impulsum nullum accipit */
                x = x > PARS_SUPERFLUA * diagonalis[j] ? 1.0 / sqrt(x)
                    : 0.0;
                e[j * EXACTI_ORDINES + j] = x;
            }
            alioquin
            {
                e[i * EXACTI_ORDINES + j] = x
                    * e[j * EXACTI_ORDINES + j];
            }
        }
    }
}

vacuum
corpora_exacti_resolvere (
    ExactiOpus* o)
{
    constans i32* paria = o->sedes + o->numerus;
             i32  i;
             i32  j;
             i32  k;
             i32  p;
             i32  q;

    memset(o->massae, ZEPHYRUM, o->massarum * magnitudo(ExactaMassa));
    per (i = ZEPHYRUM; i < o->soluti; i++)
    {
        i32 v = o->sedes[i];

        _nodum_parare(&o->nodi[v], &o->status[v]);
        memset(&o->status[v].massa, ZEPHYRUM, magnitudo(ExactaMassa));
    }
    per (i = ZEPHYRUM; i < o->parium; i++)
    {
        i32 x        = paria[II * i + I] / II;
        i32 latus_x  = paria[II * i + I] % II;

        si (o->nodi[x].ordines == ZEPHYRUM)
        {
            perge;
        }
        _massam_addere(o, x, latus_x, x, latus_x, o->status[x].massa.e);
        per (j = i + I; j < o->parium && paria[II * j] == paria[II * i];
            j++)
        {
            i32 y        = paria[II * j + I] / II;
            i32 latus_y  = paria[II * j + I] % II;

            si (x == y)
            {
                perge;
            }
            si (o->status[x].sedes < o->status[y].sedes)
            {
                _massam_addere(o, y, latus_y, x, latus_x, _massa(o, x,
                    y)->e);
            }
            alioquin
            {
                _massam_addere(o, x, latus_x, y, latus_y, _massa(o, y,
                    x)->e);
            }
        }
    }
    per (i = ZEPHYRUM; i < o->soluti; i++)
    {
                i32  v = o->sedes[i];
      ExactusStatus* s = &o->status[v];
                i32  n = o->nodi[v].ordines;

        per (k = ZEPHYRUM; k < n; k++)
        {
            s->diagonalis[k] = s->massa.e[k * (EXACTI_ORDINES + I)];
            s->massa.e[k * (EXACTI_ORDINES + I)] *= 1.0 + LENITAS;
        }
    }
    per (i = ZEPHYRUM; i < o->soluti; i++)
    {
                i32  v = o->sedes[i];
      ExactusStatus* s = &o->status[v];
                i32  n = o->nodi[v].ordines;
                f64* g = s->massa.e;

        _diagonalem_resolvere(g, s->diagonalis, n);
        per (p = s->columna; p < s->columna + s->columnarum; p++)
        {
            f64* e = o->massae[o->columnae[p].massa].e;
            i32  r;

            per (r = ZEPHYRUM; r
                < o->nodi[o->columnae[p].nodus].ordines;
                r++)
            {
                per (j = ZEPHYRUM; j < n; j++)
                {
                    f64 x = e[r * EXACTI_ORDINES + j];

                    per (k = ZEPHYRUM; k < j; k++)
                    {
                        x -= e[r * EXACTI_ORDINES + k]
                            * g[j * EXACTI_ORDINES + k];
                    }
                    e[r * EXACTI_ORDINES + j] = x
                        * g[j * (EXACTI_ORDINES + I)];
                }
            }
        }
        per (p = s->columna; p < s->columna + s->columnarum; p++)
        {
            per (q = p; q < s->columna + s->columnarum; q++)
            {
                i32  a = p;
                i32  b = q;
                f64* t;
       constans f64* ea;
       constans f64* eb;
                i32  r;
                i32  c;

                /* b posterior */
                si (o->status[o->columnae[a].nodus].sedes
                    > o->status[o->columnae[b].nodus].sedes)
                {
                    a = q;
                    b = p;
                }
                ea = o->massae[o->columnae[a].massa].e;
                eb = o->massae[o->columnae[b].massa].e;
                t  = a == b ? o->status[o->columnae[a].nodus].massa.e
                    : _massa(o, o->columnae[a].nodus,
                    o->columnae[b].nodus)->e;
                per (r = ZEPHYRUM; r < o->nodi[o->columnae[b].nodus]
                    .ordines; r++)
                {
                    per (c = ZEPHYRUM; c < o->nodi[o->columnae[a].nodus]
                        .ordines; c++)
                    {
                        per (k = ZEPHYRUM; k < n; k++)
                        {
                            t[r * EXACTI_ORDINES + c]
                                -= eb[r * EXACTI_ORDINES + k]
                                * ea[c * EXACTI_ORDINES + k];
                        }
                    }
                }
            }
        }
    }
}

vacuum
corpora_exacti_solvere (
    ExactiOpus* o,
           i32  initium,
           i32  finis)
{
    i32 i;
    i32 j;
    i32 k;
    i32 p;

    per (i = initium; i < finis; i++)
    {
                     i32  v = o->sedes[i];
            ExactusNodus* n = &o->nodi[v];
  constans ExactusStatus* s = &o->status[v];

        per (j = ZEPHYRUM; j < n->ordines; j++)
        {
            n->dextra[j] = -n->dextra[j] - LENITAS * s->diagonalis[j]
                * n->summa[j];
        }
    }
    per (i = initium; i < finis; i++)
    {
                     i32  v = o->sedes[i];
            ExactusNodus* n = &o->nodi[v];
  constans ExactusStatus* s = &o->status[v];
            constans f64* g = s->massa.e;

        per (j = ZEPHYRUM; j < n->ordines; j++)
        {
            per (k = ZEPHYRUM; k < j; k++)
            {
                n->dextra[j] -= g[j * EXACTI_ORDINES + k]
                    * n->dextra[k];
            }
            n->dextra[j] *= g[j * (EXACTI_ORDINES + I)];
        }
        per (p = s->columna; p < s->columna + s->columnarum; p++)
        {
              constans f64* e = o->massae[o->columnae[p].massa].e;
              ExactusNodus* m = &o->nodi[o->columnae[p].nodus];

            per (j = ZEPHYRUM; j < m->ordines; j++)
            {
                per (k = ZEPHYRUM; k < n->ordines; k++)
                {
                    m->dextra[j] -= e[j * EXACTI_ORDINES + k]
                        * n->dextra[k];
                }
            }
        }
    }
    per (i = finis; i > initium; i--)
    {
                     i32  v = o->sedes[i - I];
            ExactusNodus* n = &o->nodi[v];
  constans ExactusStatus* s = &o->status[v];
            constans f64* g = s->massa.e;

        per (p = s->columna; p < s->columna + s->columnarum; p++)
        {
              constans f64* e = o->massae[o->columnae[p].massa].e;
     constans ExactusNodus* m = &o->nodi[o->columnae[p].nodus];

            per (j = ZEPHYRUM; j < m->ordines; j++)
            {
                per (k = ZEPHYRUM; k < n->ordines; k++)
                {
                    n->dextra[k] -= e[j * EXACTI_ORDINES + k]
                        * m->dextra[j];
                }
            }
        }
        per (j = n->ordines; j > ZEPHYRUM; j--)
        {
            per (k = j; k < n->ordines; k++)
            {
                n->dextra[j - I] -= g[k * EXACTI_ORDINES + j - I]
                    * n->dextra[k];
            }
            n->dextra[j - I] *= g[(j - I) * (EXACTI_ORDINES + I)];
        }
    }
}
