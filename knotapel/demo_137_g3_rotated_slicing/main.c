/*
 * KNOTAPEL DEMO 137: the mechanism of the G3 answer
 * =================================================
 *
 * Plan: plan.md (v3, after two design reviews before any data). This
 * file is T0: the generators of the four families (A, B, C, R3) and of
 * the positive-control search grid, and the costs that decide nothing
 * alone: M0 (OPTIMUS, conatus 16, limen 0, default semen), M0* (best of
 * OPTIMUS at conatus 1000 over 4 semen values and the partition trees)
 * and the spread of M0 over 8 semen values, which fixes tau per family.
 * No M1, M1w, M2 or M2w is computed here.
 *
 * Costs are log2 of exact multiplications. Every cost is recomputed by
 * the demo's own order evaluator (eval_order): it takes a sequence of
 * pairwise steps and adds 2^|open(a) u open(b)| per step into an exact
 * binary integer (Cost, 768 bits), so no sum saturates. Where
 * contractio's own sumptus is not saturated, the two must agree
 * exactly (checked on every order).
 *
 * Exact choice above 2^64 (found at T0): contractio's OPTIMUS compares
 * saturated sums, so when every candidate costs >= 2^64 - 1 it keeps
 * the first one, not the cheapest. optimus_steps keeps the library's
 * winner when it is below 2^64 - 1 (then it is the exact optimum) and
 * otherwise builds each candidate alone and picks by exact cost - the
 * plan's definition ("cheapest by exact multiplications"), implemented
 * past the library's saturation. The forced path is cross-checked
 * against the library on every unsaturated conatus-16 family call.
 *
 * Partition tree (review II M3): for the rows cut ({TL, TR} | {BL, BR})
 * and the columns cut ({TL, BL} | {TR, BR}), each half is ordered by
 * OPTIMUS (M0's options) as a closed network of its internal edges only
 * (cut legs fixed = removed), the order is re-costed by eval_order with
 * the cut legs open, and the two half results are joined in one last
 * step. M0* takes the cheaper cut. (Reading of "the tree induced by the
 * quadrant partition": both cuts, cheaper one.)
 *
 * Registered here (T0 amendments to plan.md):
 *   streams   sors_seminare(semen 137, series = FNV-1a 64 of the int
 *             tuple (family, parameters..., seed index)); structure
 *             draws from sors_derivare(base, 1); values (T1) will use
 *             sors_derivare(base, 2), so values never move structure.
 *   M0        semen 2026 (CONTRACTIO_SEMEN_ORDINARIUM), conatus 16.
 *   spread    conatus 16, semen 2026 .. 2033 (M0 is the first).
 *   M0*       conatus 1000, semen 2026 .. 2029; plus both partition
 *             trees.
 *   tau       per (family, size): max(1 bit, 2 x the largest spread
 *             over that size's 3 seeds) (Fran 2026-11-06, option 1;
 *             was per family).
 *   B, C      diagonal edges created all TL-BR first (k ascending),
 *             then all TR-BL; tensors TL_1..TL_m, TR_.., BL_.., BR_...
 *   search    c = 1: side edge j uses pair (j mod lambda); the leg cap
 *             of 16 cannot bind (max legs = lambda + s_tb + s_lr +
 *             2 intra <= 6 + 4 + 4 + 2), resamples are counted anyway.
 *   R3        top half = the first-level part holding vertex 0; TL = the
 *             top part holding the lowest top vertex; orientation O1 =
 *             BL holds the lowest bottom vertex, O2 the other; choose
 *             max lambda, then smaller columns cut, then O1.
 *
 * House libraries: piscina, sors, contractio, hence latina.h: Roman
 * numerals and Latin keywords are macros (never name a variable I, V,
 * X, L, C, D, M, or per, si, dum, ...). i32/i64 are UNSIGNED.
 * Build and run from the repo root:
 *   ./bin/aedilis knotapel/demo_137_g3_rotated_slicing/main.c &&
 *   bash build/aedilis/main/struere.sh && ./build/aedilis/main/main
 * D137_TEMPORA=1 prints times; D137_LINEAE=1 prints every search
 * network; D137_PARS=families|search runs one part.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "latina.h"
#include "piscina.h"
#include "sors.h"
#include "contractio.h"

#define MAXT 200            /* tensors */
#define MAXE 512            /* edges (indices) */
#define BW 8                /* bitset words: MAXE / 64 */
#define CW 12               /* cost words: exponents < 768 */
#define MAXP 32             /* crossing pairs */

#define Q_TL 0
#define Q_TR 1
#define Q_BL 2
#define Q_BR 3

#define SEMEN_D137 137
#define CONATUS_M0 16
#define CONATUS_STAR 1000
#define SEMEN_BASE 2026
#define NUM_SPREAD 8
#define NUM_STAR 4
#define LEG_CAP 16

#define FAM_A 1
#define FAM_B 2
#define FAM_C 3
#define FAM_R3 4
#define FAM_SEARCH 5

static int show_times = 0;
static int show_lines = 0;

static void
fatal (
    const char *msg)
{
    printf("  FATAL: %s\n", msg);
    exit(1);
}

static double
seconds_since (
    clock_t start)
{
    return (double)(clock() - start) / (double)CLOCKS_PER_SEC;
}

/* ---------- networks ---------- */

typedef struct {
    int nt;                     /* tensors */
    int ne;                     /* edges = binary indices */
    int quad[MAXT];
    int ea[MAXE];
    int eb[MAXE];
    int npair;                  /* lambda */
    int pair_d1[MAXP];          /* TL-BR edge of pair k */
    int pair_d2[MAXP];          /* TR-BL edge of pair k */
    int n_d1;                   /* all TL-BR edges */
    int n_d2;                   /* all TR-BL edges */
} Net;

static void
net_clear (
    Net *n)
{
    memset(n, 0, sizeof(*n));
}

static int
add_tensor (
    Net *n,
    int  quad)
{
    if (n->nt >= MAXT) fatal("too many tensors");
    n->quad[n->nt] = quad;
    return n->nt++;
}

static int
add_edge (
    Net *n,
    int  a,
    int  b)
{
    if (a == b) fatal("self-loop");
    if (n->ne >= MAXE) fatal("too many edges");
    n->ea[n->ne] = a;
    n->eb[n->ne] = b;
    return n->ne++;
}

static int
quad_top (int q) { return q == Q_TL || q == Q_TR; }

static int
quad_left (int q) { return q == Q_TL || q == Q_BL; }

static int
is_d1 (const Net *n, int e)
{
    int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
    return (qa == Q_TL && qb == Q_BR) || (qa == Q_BR && qb == Q_TL);
}

static int
is_d2 (const Net *n, int e)
{
    int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
    return (qa == Q_TR && qb == Q_BL) || (qa == Q_BL && qb == Q_TR);
}

static int
cut_rows (
    const Net *n)
{
    int e, c = 0;

    for (e = 0; e < n->ne; e++)
        if (quad_top(n->quad[n->ea[e]]) != quad_top(n->quad[n->eb[e]])) c++;
    return c;
}

static int
cut_cols (
    const Net *n)
{
    int e, c = 0;

    for (e = 0; e < n->ne; e++)
        if (quad_left(n->quad[n->ea[e]]) != quad_left(n->quad[n->eb[e]])) c++;
    return c;
}

static void
count_diagonals (
    Net *n)
{
    int e;

    n->n_d1 = n->n_d2 = 0;
    for (e = 0; e < n->ne; e++) {
        if (is_d1(n, e)) n->n_d1++;
        if (is_d2(n, e)) n->n_d2++;
    }
}

static int
max_legs (
    const Net *n)
{
    int deg[MAXT];
    int e, t, mx = 0;

    memset(deg, 0, sizeof(deg));
    for (e = 0; e < n->ne; e++) {
        deg[n->ea[e]]++;
        deg[n->eb[e]]++;
    }
    for (t = 0; t < n->nt; t++) if (deg[t] > mx) mx = deg[t];
    return mx;
}

/* every pair really is (TL-BR, TR-BL), no edge used twice */
static void
check_pairs (
    const Net *n)
{
    int used[MAXE];
    int k;

    memset(used, 0, sizeof(used));
    for (k = 0; k < n->npair; k++) {
        if (!is_d1(n, n->pair_d1[k])) fatal("pair: first edge not TL-BR");
        if (!is_d2(n, n->pair_d2[k])) fatal("pair: second edge not TR-BL");
        if (used[n->pair_d1[k]]++ || used[n->pair_d2[k]]++)
            fatal("pair: edge used twice");
    }
}

/* ---------- exact costs ---------- */

typedef struct {
    unsigned long w[CW];
} Cost;

typedef struct {
    unsigned long w[BW];
} Bits;

static void
cost_zero (Cost *c) { memset(c, 0, sizeof(*c)); }

static void
cost_add_pow2 (
    Cost *c,
    int   k)
{
    int i = k / 64;
    unsigned long add = 1UL << (k % 64);

    if (k < 0 || i >= CW) fatal("cost exponent out of range");
    while (i < CW) {
        unsigned long old = c->w[i];
        c->w[i] = old + add;
        if (c->w[i] >= old) return;
        add = 1UL;
        i++;
    }
    fatal("cost overflow");
}

static int
cost_cmp (
    const Cost *a,
    const Cost *b)
{
    int i;

    for (i = CW - 1; i >= 0; i--) {
        if (a->w[i] < b->w[i]) return -1;
        if (a->w[i] > b->w[i]) return 1;
    }
    return 0;
}

static double
cost_log2 (
    const Cost *c)
{
    int i;
    double v;

    for (i = CW - 1; i >= 0 && c->w[i] == 0; i--) {}
    if (i < 0) return -1.0;     /* zero cost (no steps) */
    v = (double)c->w[i];
    if (i > 0) v += (double)c->w[i - 1] / 18446744073709551616.0;
    return log2(v) + 64.0 * (double)i;
}

/* the cost fits one word: return it in *out */
static int
cost_word (
    const Cost    *c,
    unsigned long *out)
{
    int i;

    for (i = 1; i < CW; i++) if (c->w[i] != 0) return 0;
    *out = c->w[0];
    return 1;
}

static int
bits_count (
    const Bits *b)
{
    int i, n = 0;

    for (i = 0; i < BW; i++) {
        unsigned long w = b->w[i];
        while (w != 0) {
            w &= w - 1;
            n++;
        }
    }
    return n;
}

/*
 * The order evaluator. Steps j = 0 .. nsteps-1 join nodes sa[j], sb[j];
 * node t < nt is tensor t (open legs = its incident edges), node nt + j
 * is the result of step j (open = symmetric difference). Cost adds
 * 2^|open(a) u open(b)| per step. Every node may be consumed once.
 * sel != NIHIL: only edges with both endpoints selected are legs (the
 * closed subnetwork of a half, cut legs fixed); NIHIL = every edge.
 */
static void
eval_order_sel (
    const Net *n,
    const int *sel,
    int        nsteps,
    const int *sa,
    const int *sb,
    Cost      *out)
{
    static Bits open[2 * MAXT];
    static char used[2 * MAXT];
    int e, j, i;

    if (n->nt + nsteps > 2 * MAXT) fatal("eval_order: too many nodes");
    memset(open, 0, sizeof(Bits) * (size_t)(n->nt + nsteps));
    memset(used, 0, (size_t)(n->nt + nsteps));
    for (e = 0; e < n->ne; e++) {
        if (sel != NIHIL && !(sel[n->ea[e]] && sel[n->eb[e]])) continue;
        open[n->ea[e]].w[e / 64] |= 1UL << (e % 64);
        open[n->eb[e]].w[e / 64] |= 1UL << (e % 64);
    }
    cost_zero(out);
    for (j = 0; j < nsteps; j++) {
        Bits u;
        int a = sa[j], b = sb[j];

        if (a < 0 || b < 0 || a >= n->nt + j || b >= n->nt + j || a == b)
            fatal("eval_order: bad step");
        if (used[a] || used[b]) fatal("eval_order: node used twice");
        used[a] = used[b] = 1;
        for (i = 0; i < BW; i++) {
            u.w[i] = open[a].w[i] | open[b].w[i];
            open[n->nt + j].w[i] = open[a].w[i] ^ open[b].w[i];
        }
        cost_add_pow2(out, bits_count(&u));
    }
}

static void
eval_order (
    const Net *n,
    int        nsteps,
    const int *sa,
    const int *sb,
    Cost      *out)
{
    eval_order_sel(n, NIHIL, nsteps, sa, sb, out);
}

/* ---------- contractio orders ---------- */

static int sat_calls = 0;       /* OPTIMUS winners saturated (>= 2^64 - 1) */
static double sat_gain_max = 0; /* bits the exact choice saved there */
static int verify_calls = 0;    /* unsaturated calls checked by forced candidates */

/* steps of an ordo in global tensor numbering; results n->nt + j */
static int
ordo_steps (
    const Net            *n,
    const ContractioOrdo *ordo,
    const int            *tens_map,
    int                   nl,
    int                  *sa,
    int                  *sb)
{
    int g = (int)contractio_ordo_gradus_numerus(ordo), k, j;

    if (g != nl - 1) fatal("step count");
    for (k = 0; k < g; k++) {
        i32 l, rr, ef;
        int x[2];
        if (!contractio_ordo_gradus(ordo, (i32)k, &l, &rr, &ef))
            fatal("ordo_gradus");
        if ((int)ef != nl + k) fatal("intermediate numbering");
        x[0] = (int)l;
        x[1] = (int)rr;
        for (j = 0; j < 2; j++)
            x[j] = x[j] < nl ? tens_map[x[j]] : n->nt + (x[j] - nl);
        sa[k] = x[0];
        sb[k] = x[1];
    }
    return g;
}

static ContractioOrdo *
order_once (
    ContractioRete *r,
    int             conatus,
    unsigned long   semen,
    int             candidatus,
    Piscina        *pool)
{
    ContractioOptiones o = contractio_optiones_ordinariae();
    ContractioOrdo *ordo;

    o.methodus = CONTRACTIO_OPTIMUS;
    o.conatus = (i32)conatus;
    o.semen = (i64)semen;
    o.limen = 0;
    o.candidatus = (i32)candidatus;
    ordo = contractio_ordinare(r, &o, pool);
    if (ordo == NIHIL) fatal("contractio_ordinare refused");
    return ordo;
}

/*
 * OPTIMUS's cheapest candidate by EXACT multiplications, on the tensors
 * with sel[t] != 0 and the edges with both endpoints selected (index per
 * edge in edge order, tensors in global order). Appends the steps to
 * sa/sb in global numbering (first new node = n->nt + *nsteps) and
 * returns the root node (a tensor if only one is selected).
 *
 * contractio compares saturated i64 sums: at or above 2^64 - 1 its
 * winner is a tie-break (the first saturating candidate). If the
 * library winner is below that, it is already the exact optimum (every
 * saturated candidate costs more) and is kept. Otherwise each candidate
 * k = 1 .. 3 + conatus is built alone (candidatus = k gives the same
 * order as inside the full run: candidate k depends only on semen and
 * k), costed by eval_order_sel, and the least by (exact multiplications,
 * octeti, k) wins - _melior's key with the first term exact. verify:
 * run the forced loop on unsaturated calls too and require the same
 * exact cost (checks the forced path itself).
 */
static int
optimus_steps (
    const Net          *n,
    const int          *sel,
    int                 conatus,
    unsigned long       semen,
    int                 verify,
    Piscina            *pool,
    int                *sa,
    int                *sb,
    int                *nsteps,
    ContractioSumptus  *sum_out)
{
    static int la[2 * MAXT], lb[2 * MAXT], ta[2 * MAXT], tb[2 * MAXT];
    static int fa[2 * MAXT], fb[2 * MAXT];
    ContractioRete *r = contractio_rete_creare(pool);
    ContractioOrdo *ordo;
    ContractioSumptus s;
    Cost lib_cost;
    int edge_index[MAXE];
    int tens_map[MAXT];
    int nl = 0, e, t, k, g, base, saturated;
    unsigned long w;
    i32 idx[MAXE];

    for (e = 0; e < n->ne; e++) {
        edge_index[e] = -1;
        if (sel[n->ea[e]] && sel[n->eb[e]]) {
            i32 id;
            if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
            edge_index[e] = (int)id;
        }
    }
    for (t = 0; t < n->nt; t++) {
        i32 id;
        int cnt = 0;
        if (!sel[t]) continue;
        for (e = 0; e < n->ne; e++)
            if (edge_index[e] >= 0 && (n->ea[e] == t || n->eb[e] == t))
                idx[cnt++] = (i32)edge_index[e];
        if (!contractio_tensor_addere(r, cnt ? idx : NIHIL, (i32)cnt, &id))
            fatal("tensor_addere");
        if ((int)id != nl) fatal("tensor id order");
        tens_map[nl++] = t;
    }
    if (nl == 0) fatal("optimus_steps: empty selection");
    if (!contractio_rete_clausum(r)) fatal("network not closed");

    ordo = order_once(r, conatus, semen, CONTRACTIO_CANDIDATUS_OMNES, pool);
    s = contractio_sumptus(ordo);
    if (sum_out != NIHIL) *sum_out = s;
    g = ordo_steps(n, ordo, tens_map, nl, la, lb);
    eval_order_sel(n, sel, g, la, lb, &lib_cost);
    saturated = s.multiplicationes == CONTRACTIO_SATURATUM;
    if (!saturated) {
        if (!cost_word(&lib_cost, &w) || w != (unsigned long)s.multiplicationes)
            fatal("eval_order disagrees with contractio_sumptus");
    } else if (cost_word(&lib_cost, &w) && w != (unsigned long)CONTRACTIO_SATURATUM) {
        fatal("sumptus saturated but evaluator below 2^64 - 1");
    }
    if (saturated || verify) {
        Cost best, ck;
        ContractioSumptus bs, sk;
        int have = 0;

        cost_zero(&best);
        memset(&bs, 0, sizeof(bs));
        for (k = 1; k <= 3 + conatus; k++) {
            PiscinaNotatio nota = piscina_notare(pool);
            int cmp;
            ContractioOrdo *ok = order_once(r, conatus, semen, k, pool);
            sk = contractio_sumptus(ok);
            ordo_steps(n, ok, tens_map, nl, ta, tb);
            eval_order_sel(n, sel, g, ta, tb, &ck);
            cmp = have ? cost_cmp(&ck, &best) : -1;
            if (cmp < 0 || (cmp == 0 && sk.octeti_officinae < bs.octeti_officinae)) {
                best = ck;
                bs = sk;
                memcpy(fa, ta, sizeof(int) * (size_t)g);
                memcpy(fb, tb, sizeof(int) * (size_t)g);
                have = 1;
            }
            piscina_reficere(pool, nota);
        }
        if (!saturated) {
            if (cost_cmp(&best, &lib_cost) != 0)
                fatal("forced candidates disagree with OPTIMUS");
            verify_calls++;
        } else {
            double gain = cost_log2(&lib_cost) - cost_log2(&best);
            sat_calls++;
            if (gain > sat_gain_max) sat_gain_max = gain;
            memcpy(la, fa, sizeof(int) * (size_t)g);
            memcpy(lb, fb, sizeof(int) * (size_t)g);
        }
    }
    base = *nsteps;
    for (k = 0; k < g; k++) {
        sa[base + k] = la[k] < n->nt ? la[k] : la[k] + base;
        sb[base + k] = lb[k] < n->nt ? lb[k] : lb[k] + base;
    }
    *nsteps = base + g;
    return g == 0 ? tens_map[0] : n->nt + *nsteps - 1;
}

/* whole network: exact OPTIMUS choice, exact cost */
static void
whole_cost (
    const Net     *n,
    int            conatus,
    unsigned long  semen,
    int            verify,
    Piscina       *pool,
    Cost          *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT];
    int sel[MAXT];
    int ns = 0, t;

    for (t = 0; t < n->nt; t++) sel[t] = 1;
    optimus_steps(n, sel, conatus, semen, verify, pool, sa, sb, &ns, NIHIL);
    eval_order(n, ns, sa, sb, out);
}

/* partition tree for one cut: rows (cols == 0) or columns */
static void
partition_cost (
    const Net *n,
    int        cols,
    Piscina   *pool,
    Cost      *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT];
    int sel[MAXT];
    int ns = 0, t, h, root[2];

    for (h = 0; h < 2; h++) {
        for (t = 0; t < n->nt; t++) {
            int side = cols ? quad_left(n->quad[t]) : quad_top(n->quad[t]);
            sel[t] = (side == (h == 0));
        }
        root[h] = optimus_steps(n, sel, CONATUS_M0,
                                (unsigned long)CONTRACTIO_SEMEN_ORDINARIUM, 0,
                                pool, sa, sb, &ns, NIHIL);
    }
    sa[ns] = root[0];
    sb[ns] = root[1];
    ns++;
    if (ns != n->nt - 1) fatal("partition tree step count");
    eval_order(n, ns, sa, sb, out);
}

/* ---------- streams ---------- */

static unsigned long
fnv_tuple (
    const int *v,
    int        k)
{
    unsigned long h = 1469598103934665603UL;
    int i, b;

    for (i = 0; i < k; i++) {
        unsigned long x = (unsigned long)(unsigned int)v[i];
        for (b = 0; b < 4; b++) {
            h ^= (x >> (8 * b)) & 0xffUL;
            h *= 1099511628211UL;
        }
    }
    return h;
}

/* structure stream of a tuple */
static Sors
structure_stream (
    const int *v,
    int        k)
{
    Sors base;

    sors_seminare(&base, (i64)SEMEN_D137, (i64)fnv_tuple(v, k));
    return sors_derivare(&base, (i64)1);
}

static int
draw (
    Sors *s,
    int   limit)
{
    return (int)sors_intra(s, (i32)limit);
}

static void
shuffle (
    Sors *s,
    int  *a,
    int   m)
{
    int i;

    for (i = 0; i < m; i++) a[i] = i;
    sors_miscere(s, a, (i32)m, (i32)sizeof(int));
}

/* ---------- family A ---------- */

static void
gen_A (
    Net *n,
    int  m)
{
    int k, d1 = 0, d2 = 0;

    net_clear(n);
    add_tensor(n, Q_TL);
    add_tensor(n, Q_TR);
    add_tensor(n, Q_BL);
    add_tensor(n, Q_BR);
    for (k = 0; k < m; k++) add_edge(n, 0, 1);    /* top */
    for (k = 0; k < m; k++) add_edge(n, 2, 3);    /* bottom */
    for (k = 0; k < m; k++) add_edge(n, 0, 2);    /* left */
    for (k = 0; k < m; k++) add_edge(n, 1, 3);    /* right */
    for (k = 0; k < m; k++) {
        int e = add_edge(n, 0, 3);
        if (k == 0) d1 = e;
    }
    for (k = 0; k < m; k++) {
        int e = add_edge(n, 1, 2);
        if (k == 0) d2 = e;
    }
    n->npair = m;
    for (k = 0; k < m; k++) {
        n->pair_d1[k] = d1 + k;
        n->pair_d2[k] = d2 + k;
    }
}

/* ---------- families B and C ---------- */

static void
gen_BC (
    Net  *n,
    int   m,
    int   random_sides,
    Sors *s)
{
    int perm[6][MAXP];
    int qd, k, j, d1 = 0, d2 = 0;

    if (m > MAXP) fatal("B/C: m too large");
    net_clear(n);
    for (qd = 0; qd < 4; qd++)
        for (k = 0; k < m; k++) add_tensor(n, qd);
    for (j = 0; j < 4; j++) {
        if (random_sides) shuffle(s, perm[j], m);
        else for (k = 0; k < m; k++) perm[j][k] = k;
    }
    shuffle(s, perm[4], m);     /* pi: TL_k - BR_pi(k) */
    shuffle(s, perm[5], m);     /* sigma: TR_k - BL_sigma(k) */
    for (qd = 0; qd < 4; qd++)
        for (k = 0; k + 1 < m; k++) add_edge(n, qd * m + k, qd * m + k + 1);
    for (k = 0; k < m; k++) add_edge(n, Q_TL * m + k, Q_TR * m + perm[0][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_BL * m + k, Q_BR * m + perm[1][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_TL * m + k, Q_BL * m + perm[2][k]);
    for (k = 0; k < m; k++) add_edge(n, Q_TR * m + k, Q_BR * m + perm[3][k]);
    for (k = 0; k < m; k++) {
        int e = add_edge(n, Q_TL * m + k, Q_BR * m + perm[4][k]);
        if (k == 0) d1 = e;
    }
    for (k = 0; k < m; k++) {
        int e = add_edge(n, Q_TR * m + k, Q_BL * m + perm[5][k]);
        if (k == 0) d2 = e;
    }
    n->npair = m;
    for (k = 0; k < m; k++) {
        n->pair_d1[k] = d1 + k;
        n->pair_d2[k] = d2 + k;
    }
}

/* ---------- family R3 ---------- */

typedef struct {
    int tries;                  /* pairing-model draws until simple+connected */
    int kl_passes[3];           /* first level, top, bottom */
    int orient;                 /* 1 = O1, 2 = O2 (chosen) */
    int lam_other;              /* lambda of the other orientation */
    int cols_other;             /* columns cut of the other orientation */
    int match_cost;             /* minimum matching cost */
} R3Info;

static int adj3[MAXT][3];

static int
nb_count (
    int a,
    int b)
{
    int i, c = 0;

    for (i = 0; i < 3; i++) if (adj3[a][i] == b) c++;
    return c;
}

static int
cmp_edge (
    const void *p,
    const void *q)
{
    const int *a = (const int *)p, *b = (const int *)q;

    if (a[0] != b[0]) return a[0] < b[0] ? -1 : 1;
    if (a[1] != b[1]) return a[1] < b[1] ? -1 : 1;
    return 0;
}

/*
 * Kernighan-Lin bisection of the vertex set S (ascending ids) on the
 * induced subgraph: seeded balanced start (first floor(ns/2) of a
 * shuffle -> part 0), passes until the best prefix gains nothing; best
 * swap ties to the lower a, then the lower b; best prefix ties to the
 * shortest. part[v] in {0, 1} for v in S. Returns the number of passes.
 */
static int
kl_bisect (
    const int *S,
    int        ns,
    Sors      *s,
    int       *part)
{
    int perm[MAXT], inS[MAXT], dval[MAXT], locked[MAXT];
    int swa[MAXT], swb[MAXT], gain[MAXT];
    int i, j, step, na, passes = 0;

    memset(inS, 0, sizeof(inS));
    for (i = 0; i < ns; i++) inS[S[i]] = 1;
    shuffle(s, perm, ns);
    na = ns / 2;
    for (i = 0; i < ns; i++) part[S[perm[i]]] = i < na ? 0 : 1;
    for (;;) {
        int best_k = 0, cum = 0, best_cum = 0;

        if (++passes > 1000) fatal("KL: no convergence");
        for (i = 0; i < ns; i++) {
            int v = S[i], ext = 0, in = 0, a;
            for (a = 0; a < 3; a++) {
                int w = adj3[v][a];
                if (!inS[w]) continue;
                if (part[w] == part[v]) in++;
                else ext++;
            }
            dval[v] = ext - in;
            locked[v] = 0;
        }
        for (step = 0; step < na; step++) {
            int ba = -1, bb = -1, bg = 0;
            for (i = 0; i < ns; i++) {
                int a = S[i];
                if (locked[a] || part[a] != 0) continue;
                for (j = 0; j < ns; j++) {
                    int b = S[j], g;
                    if (locked[b] || part[b] != 1) continue;
                    g = dval[a] + dval[b] - 2 * nb_count(a, b);
                    if (ba < 0 || g > bg) {
                        ba = a;
                        bb = b;
                        bg = g;
                    }
                }
            }
            if (ba < 0) fatal("KL: no swap");
            swa[step] = ba;
            swb[step] = bb;
            gain[step] = bg;
            locked[ba] = locked[bb] = 1;
            for (i = 0; i < ns; i++) {
                int x = S[i];
                if (locked[x]) continue;
                if (part[x] == 0)
                    dval[x] += 2 * nb_count(x, ba) - 2 * nb_count(x, bb);
                else
                    dval[x] += 2 * nb_count(x, bb) - 2 * nb_count(x, ba);
            }
        }
        for (step = 0; step < na; step++) {
            cum += gain[step];
            if (cum > best_cum) {
                best_cum = cum;
                best_k = step + 1;
            }
        }
        if (best_cum <= 0) break;
        for (step = 0; step < best_k; step++) {
            part[swa[step]] = 1;
            part[swb[step]] = 0;
        }
    }
    return passes;
}

static void
bfs_within (
    int        nv,
    const int *member,          /* member[v] != 0: inside the half */
    int        src,
    int       *dist)
{
    int queue[MAXT];
    int head = 0, tail = 0, v, a;

    for (v = 0; v < nv; v++) dist[v] = -1;
    dist[src] = 0;
    queue[tail++] = src;
    while (head < tail) {
        v = queue[head++];
        for (a = 0; a < 3; a++) {
            int w = adj3[v][a];
            if (!member[w] || dist[w] >= 0) continue;
            dist[w] = dist[v] + 1;
            queue[tail++] = w;
        }
    }
}

static void
gen_R3 (
    Net    *n,
    int     nv,
    Sors   *s,
    R3Info *info)
{
    static int dist[MAXT][MAXT];
    int edges[3 * MAXT / 2][2];
    int pts[3 * MAXT];
    int part0[MAXT], part1[MAXT], quadv[2][MAXT];
    int S[MAXT], top[MAXT], bot[MAXT];
    int ne = 3 * nv / 2, i, j, v, ntop = 0, nbot = 0, o;
    int lam_o[2], cols_o[2], chosen;
    int tl_low, bl_low;

    if (nv > MAXT || nv % 2) fatal("R3: bad n");
    memset(info, 0, sizeof(*info));
    /* pairing model, rejection until simple and connected */
    for (;;) {
        int ok = 1, deg[MAXT], seen[MAXT], queue[MAXT], head = 0, tail = 0;

        info->tries++;
        if (info->tries > 100000) fatal("R3: no simple connected graph");
        for (i = 0; i < 3 * nv; i++) pts[i] = i;
        sors_miscere(s, pts, (i32)(3 * nv), (i32)sizeof(int));
        memset(deg, 0, sizeof(deg));
        for (i = 0; i < ne && ok; i++) {
            int a = pts[2 * i] / 3, b = pts[2 * i + 1] / 3;
            if (a == b) ok = 0;
            for (j = 0; j < deg[a] && ok; j++) if (adj3[a][j] == b) ok = 0;
            if (!ok) break;
            adj3[a][deg[a]++] = b;
            adj3[b][deg[b]++] = a;
            edges[i][0] = a < b ? a : b;
            edges[i][1] = a < b ? b : a;
        }
        if (!ok) continue;
        memset(seen, 0, sizeof(seen));
        seen[0] = 1;
        queue[tail++] = 0;
        while (head < tail) {
            int x = queue[head++], a;
            for (a = 0; a < 3; a++)
                if (!seen[adj3[x][a]]) {
                    seen[adj3[x][a]] = 1;
                    queue[tail++] = adj3[x][a];
                }
        }
        if (tail == nv) break;
    }
    qsort(edges, (size_t)ne, sizeof(edges[0]), cmp_edge);

    /* first level */
    for (v = 0; v < nv; v++) S[v] = v;
    info->kl_passes[0] = kl_bisect(S, nv, s, part0);
    for (v = 0; v < nv; v++) {
        if (part0[v] == part0[0]) top[ntop++] = v;
        else bot[nbot++] = v;
    }
    info->kl_passes[1] = kl_bisect(top, ntop, s, part1);
    info->kl_passes[2] = kl_bisect(bot, nbot, s, part1);
    tl_low = part1[top[0]];
    bl_low = part1[bot[0]];

    /* both orientations: quadv[o][v] */
    for (o = 0; o < 2; o++) {
        int nd1 = 0, nd2 = 0, cc = 0, e;
        for (i = 0; i < ntop; i++)
            quadv[o][top[i]] = part1[top[i]] == tl_low ? Q_TL : Q_TR;
        for (i = 0; i < nbot; i++) {
            int low = part1[bot[i]] == bl_low;
            quadv[o][bot[i]] = (low == (o == 0)) ? Q_BL : Q_BR;
        }
        for (e = 0; e < ne; e++) {
            int qa = quadv[o][edges[e][0]], qb = quadv[o][edges[e][1]];
            if ((qa == Q_TL && qb == Q_BR) || (qa == Q_BR && qb == Q_TL)) nd1++;
            if ((qa == Q_TR && qb == Q_BL) || (qa == Q_BL && qb == Q_TR)) nd2++;
            if (quad_left(qa) != quad_left(qb)) cc++;
        }
        lam_o[o] = nd1 < nd2 ? nd1 : nd2;
        cols_o[o] = cc;
    }
    if (lam_o[0] != lam_o[1]) chosen = lam_o[0] > lam_o[1] ? 0 : 1;
    else if (cols_o[0] != cols_o[1]) chosen = cols_o[0] < cols_o[1] ? 0 : 1;
    else chosen = 0;
    info->orient = chosen + 1;
    info->lam_other = lam_o[1 - chosen];
    info->cols_other = cols_o[1 - chosen];

    net_clear(n);
    for (v = 0; v < nv; v++) add_tensor(n, quadv[chosen][v]);
    for (i = 0; i < ne; i++) add_edge(n, edges[i][0], edges[i][1]);

    /* BFS distances inside each half */
    {
        int member_top[MAXT], member_bot[MAXT];
        memset(member_top, 0, sizeof(member_top));
        memset(member_bot, 0, sizeof(member_bot));
        for (i = 0; i < ntop; i++) member_top[top[i]] = 1;
        for (i = 0; i < nbot; i++) member_bot[bot[i]] = 1;
        for (v = 0; v < nv; v++)
            bfs_within(nv, member_top[v] ? member_top : member_bot, v, dist[v]);
    }

    /* minimum-cost matching of TL-BR (x, v) with TR-BL (u, y) edges */
    {
        int d1[MAXE], d2[MAXE], n1 = 0, n2 = 0, e;
        int big_is_1, nb, nsm, full, mask, b, k;
        int *dp, *choice;
        int inf = 4 * nv;

        for (e = 0; e < n->ne; e++) {
            if (is_d1(n, e)) d1[n1++] = e;
            if (is_d2(n, e)) d2[n2++] = e;
        }
        big_is_1 = n1 > n2;
        nb = big_is_1 ? n1 : n2;
        nsm = big_is_1 ? n2 : n1;
        if (nsm > 14 || nsm > MAXP) fatal("R3: lambda too large for exact matching");
        full = (1 << nsm) - 1;
        dp = (int *)malloc(sizeof(int) * (size_t)(nb + 1) * (size_t)(full + 1));
        choice = (int *)malloc(sizeof(int) * (size_t)(nb + 1) * (size_t)(full + 1));
        if (dp == NIHIL || choice == NIHIL) fatal("R3: matching memory");
        for (mask = 0; mask <= full; mask++) dp[mask] = mask == 0 ? 0 : -1;
        for (b = 0; b < nb; b++) {
            int *cur = dp + (size_t)b * (size_t)(full + 1);
            int *nxt = cur + (full + 1);
            int *ch = choice + (size_t)(b + 1) * (size_t)(full + 1);
            for (mask = 0; mask <= full; mask++) nxt[mask] = -1;
            for (mask = 0; mask <= full; mask++) {
                if (cur[mask] < 0) continue;
                if (nxt[mask] < 0 || cur[mask] < nxt[mask]) {
                    nxt[mask] = cur[mask];
                    ch[mask] = -1;
                }
                for (k = 0; k < nsm; k++) {
                    int e1, e2, x, vv, u, y, c, dx, dy, nm;
                    if (mask & (1 << k)) continue;
                    e1 = big_is_1 ? d1[b] : d1[k];
                    e2 = big_is_1 ? d2[k] : d2[b];
                    x = n->quad[n->ea[e1]] == Q_TL ? n->ea[e1] : n->eb[e1];
                    vv = n->quad[n->ea[e1]] == Q_TL ? n->eb[e1] : n->ea[e1];
                    u = n->quad[n->ea[e2]] == Q_TR ? n->ea[e2] : n->eb[e2];
                    y = n->quad[n->ea[e2]] == Q_TR ? n->eb[e2] : n->ea[e2];
                    dx = dist[x][u] < 0 ? inf : dist[x][u];
                    dy = dist[y][vv] < 0 ? inf : dist[y][vv];
                    c = cur[mask] + dx + dy;
                    nm = mask | (1 << k);
                    if (nxt[nm] < 0 || c < nxt[nm]) {
                        nxt[nm] = c;
                        ch[nm] = k;
                    }
                }
            }
        }
        info->match_cost = dp[(size_t)nb * (size_t)(full + 1) + (size_t)full];
        if (info->match_cost < 0) fatal("R3: matching infeasible");
        /* reconstruct, then order pairs by TL-BR edge id */
        {
            int pb[MAXP], ps[MAXP], np = 0;
            mask = full;
            for (b = nb; b > 0; b--) {
                int c = choice[(size_t)b * (size_t)(full + 1) + (size_t)mask];
                if (c < 0) continue;
                pb[np] = b - 1;
                ps[np] = c;
                np++;
                mask &= ~(1 << c);
            }
            if (mask != 0 || np != nsm) fatal("R3: matching reconstruction");
            n->npair = np;
            for (k = 0; k < np; k++) {
                n->pair_d1[k] = big_is_1 ? d1[pb[k]] : d1[ps[k]];
                n->pair_d2[k] = big_is_1 ? d2[ps[k]] : d2[pb[k]];
            }
            for (k = 1; k < np; k++)    /* insertion sort by d1 */
                for (j = k; j > 0 && n->pair_d1[j - 1] > n->pair_d1[j]; j--) {
                    int t1 = n->pair_d1[j], t2 = n->pair_d2[j];
                    n->pair_d1[j] = n->pair_d1[j - 1];
                    n->pair_d2[j] = n->pair_d2[j - 1];
                    n->pair_d1[j - 1] = t1;
                    n->pair_d2[j - 1] = t2;
                }
        }
        free(dp);
        free(choice);
    }
}

/* ---------- search grid ---------- */

typedef struct {
    int q, lam, stb, slr, p_half, c, rep;
} Cell;

static int resamples = 0;

static void
gen_search (
    Net        *n,
    const Cell *cl,
    Sors       *s)
{
    for (;;) {
        int x[MAXP], u[MAXP], y[MAXP], v[MAXP];
        int ia[64], ib[64], ni = 0;
        int qd, k, j, d1 = 0, d2 = 0, q = cl->q;

        net_clear(n);
        for (qd = 0; qd < 4; qd++)
            for (k = 0; k < q; k++) add_tensor(n, qd);
        for (qd = 0; qd < 4; qd++) {
            int b = qd * q;
            if (q == 2) {
                ia[ni] = b;
                ib[ni++] = b + 1;
            } else if (q == 3) {
                int r = draw(s, 3);
                int l1 = (r + 1) % 3, l2 = (r + 2) % 3;
                int lo = l1 < l2 ? l1 : l2, hi = l1 < l2 ? l2 : l1;
                ia[ni] = b + (r < lo ? r : lo);
                ib[ni++] = b + (r < lo ? lo : r);
                ia[ni] = b + (r < hi ? r : hi);
                ib[ni++] = b + (r < hi ? hi : r);
                if (cl->p_half && sors_casu(s, 1, 2)) {
                    ia[ni] = b + lo;
                    ib[ni++] = b + hi;
                }
            }
        }
        for (k = 0; k < cl->lam; k++) {
            x[k] = Q_TL * q + draw(s, q);
            v[k] = Q_BR * q + draw(s, q);
            u[k] = Q_TR * q + draw(s, q);
            y[k] = Q_BL * q + draw(s, q);
        }
        for (j = 0; j < ni; j++) add_edge(n, ia[j], ib[j]);
        for (j = 0; j < cl->stb; j++)       /* top */
            if (cl->c) add_edge(n, x[j % cl->lam], u[j % cl->lam]);
            else add_edge(n, Q_TL * q + draw(s, q), Q_TR * q + draw(s, q));
        for (j = 0; j < cl->stb; j++)       /* bottom */
            if (cl->c) add_edge(n, y[j % cl->lam], v[j % cl->lam]);
            else add_edge(n, Q_BL * q + draw(s, q), Q_BR * q + draw(s, q));
        for (j = 0; j < cl->slr; j++)       /* left */
            if (cl->c) add_edge(n, x[j % cl->lam], y[j % cl->lam]);
            else add_edge(n, Q_TL * q + draw(s, q), Q_BL * q + draw(s, q));
        for (j = 0; j < cl->slr; j++)       /* right */
            if (cl->c) add_edge(n, u[j % cl->lam], v[j % cl->lam]);
            else add_edge(n, Q_TR * q + draw(s, q), Q_BR * q + draw(s, q));
        for (k = 0; k < cl->lam; k++) {
            int e = add_edge(n, x[k], v[k]);
            if (k == 0) d1 = e;
        }
        for (k = 0; k < cl->lam; k++) {
            int e = add_edge(n, u[k], y[k]);
            if (k == 0) d2 = e;
        }
        n->npair = cl->lam;
        for (k = 0; k < cl->lam; k++) {
            n->pair_d1[k] = d1 + k;
            n->pair_d2[k] = d2 + k;
        }
        if (max_legs(n) <= LEG_CAP) return;
        resamples++;
    }
}

/* ---------- per-instance costs ---------- */

typedef struct {
    double m0;
    double spread;              /* families only */
    double star;
    double part_r, part_c;
    double best_c1000;
    int star_src;               /* 0 = conatus 1000, 1 = rows partition, 2 = columns */
} Costs;

static void
instance_costs (
    const Net *n,
    int        do_spread,
    Piscina   *pool,
    Costs     *out)
{
    Cost c, best, pr, pc;
    double lo = 0.0, hi = 0.0;
    int k;

    cost_zero(&best);
    whole_cost(n, CONATUS_M0, (unsigned long)SEMEN_BASE, do_spread, pool, &c);
    out->m0 = cost_log2(&c);
    out->spread = 0.0;
    if (do_spread) {
        lo = hi = out->m0;
        for (k = 1; k < NUM_SPREAD; k++) {
            double l;
            whole_cost(n, CONATUS_M0, (unsigned long)(SEMEN_BASE + k), do_spread, pool, &c);
            l = cost_log2(&c);
            if (l < lo) lo = l;
            if (l > hi) hi = l;
        }
        out->spread = hi - lo;
    }
    for (k = 0; k < NUM_STAR; k++) {
        whole_cost(n, CONATUS_STAR, (unsigned long)(SEMEN_BASE + k), 0, pool, &c);
        if (k == 0 || cost_cmp(&c, &best) < 0) best = c;
    }
    out->best_c1000 = cost_log2(&best);
    partition_cost(n, 0, pool, &pr);
    partition_cost(n, 1, pool, &pc);
    out->part_r = cost_log2(&pr);
    out->part_c = cost_log2(&pc);
    out->star_src = 0;
    if (cost_cmp(&pr, &best) < 0) {
        best = pr;
        out->star_src = 1;
    }
    if (cost_cmp(&pc, &best) < 0) {
        best = pc;
        out->star_src = 2;
    }
    out->star = cost_log2(&best);
}

static const char *star_src_name[3] = { "c1000", "part-rows", "part-cols" };

static void
check_net (
    const Net *n)
{
    int e;

    for (e = 0; e < n->ne; e++)
        if (n->ea[e] < 0 || n->eb[e] < 0 || n->ea[e] >= n->nt || n->eb[e] >= n->nt)
            fatal("edge endpoint out of range");
    check_pairs(n);
}

/* ---------- families ---------- */

static void
family_line (
    const char *fam,
    int         size,
    int         seed,
    const Net  *n,
    const Costs *cs)
{
    printf("%-3s %4d s%d  T %3d  E %3d  legs %2d  lam %2d (d1 %2d d2 %2d)  "
           "rows %3d  cols %3d | M0 %7.2f  spread %5.2f | M0* %7.2f %-9s "
           "(c1000 %7.2f  part r %7.2f c %7.2f)\n",
           fam, size, seed, n->nt, n->ne, max_legs(n), n->npair, n->n_d1,
           n->n_d2, cut_rows(n), cut_cols(n), cs->m0, cs->spread, cs->star,
           star_src_name[cs->star_src], cs->best_c1000, cs->part_r, cs->part_c);
}

static void
run_families (
    Piscina *pool)
{
    static const int sizes_A[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const int sizes_BC[] = { 2, 3, 8, 12, 16, 24, 32 };
    static const int sizes_R3[] = { 16, 20, 24, 30, 40, 60, 100, 160 };
    static Net net;
    int fam;

    printf("\n=== Families (T0: sizes, lambda, cuts, M0, M0*; spread over 8 semen values) ===\n");
    printf("legs = max legs per tensor; d1/d2 = all TL-BR / TR-BL edges; costs log2 multiplications\n\n");
    for (fam = FAM_A; fam <= FAM_R3; fam++) {
        const int *sizes;
        int nsizes, ix, seed;
        double fam_spread = 0.0;
        const char *fname = fam == FAM_A ? "A" : fam == FAM_B ? "B" : fam == FAM_C ? "C" : "R3";
        clock_t t0 = clock();

        sat_calls = 0;
        sat_gain_max = 0.0;
        verify_calls = 0;
        if (fam == FAM_A) { sizes = sizes_A; nsizes = 11; }
        else if (fam == FAM_R3) { sizes = sizes_R3; nsizes = 8; }
        else { sizes = sizes_BC; nsizes = 7; }
        for (ix = 0; ix < nsizes; ix++) {
            double size_spread = 0.0;
            for (seed = 0; seed < 3; seed++) {
                int tup[3];
                Sors s;
                Costs cs;
                R3Info info;

                tup[0] = fam;
                tup[1] = sizes[ix];
                tup[2] = seed;
                s = structure_stream(tup, 3);
                if (fam == FAM_A) gen_A(&net, sizes[ix]);
                else if (fam == FAM_B) gen_BC(&net, sizes[ix], 0, &s);
                else if (fam == FAM_C) gen_BC(&net, sizes[ix], 1, &s);
                else gen_R3(&net, sizes[ix], &s, &info);
                count_diagonals(&net);
                check_net(&net);
                instance_costs(&net, 1, pool, &cs);
                family_line(fname, sizes[ix], seed, &net, &cs);
                if (fam == FAM_R3)
                    printf("        R3: tries %d  KL passes %d/%d/%d  orientation O%d "
                           "(other: lam %d cols %d)  matching cost %d  unpaired %d\n",
                           info.tries, info.kl_passes[0], info.kl_passes[1],
                           info.kl_passes[2], info.orient, info.lam_other,
                           info.cols_other, info.match_cost,
                           net.n_d1 + net.n_d2 - 2 * net.npair);
                if (cs.spread > size_spread) size_spread = cs.spread;
                piscina_vacare(pool);
            }
            printf("  tau %s %d = max(1, 2 x %.2f) = %.2f bits (largest M0 spread "
                   "of the size's 3 seeds)\n", fname, sizes[ix], size_spread,
                   2.0 * size_spread > 1.0 ? 2.0 * size_spread : 1.0);
            if (size_spread > fam_spread) fam_spread = size_spread;
        }
        printf("  family %s: largest M0 spread over 8 semen values %.2f bits "
               "(descriptive; tau is per size, plan T0)\n", fname, fam_spread);
        printf("  family %s: OPTIMUS winners saturated at 2^64 - 1: %d calls, re-chosen "
               "exactly (largest saving %.2f bits); unsaturated calls cross-checked by "
               "forced candidates: %d, all equal\n",
               fname, sat_calls, sat_gain_max, verify_calls);
        if (show_times) printf("  [time %s: %.1f s]\n", fname, seconds_since(t0));
        printf("\n");
    }
}

/* ---------- search ---------- */

#define NUM_Q 3
#define NUM_LAM 5

typedef struct {
    int count;
    long sum_rows, sum_cols, sum_edges;
    double m0_min, m0_max, m0_sum;
    int star_better;            /* M0* below M0 by >= 0.005 bit */
    double star_gain_max;
} Summary;

static void
run_search (
    Piscina *pool)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    static Summary sum[NUM_Q][NUM_LAM];
    static Net net;
    int q, lam, a, b, pi, c, rep, total = 0;
    clock_t t0 = clock();

    memset(sum, 0, sizeof(sum));
    sat_calls = 0;
    printf("\n=== Search grid (T0: structure, M0, M0*) ===\n");
    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++)
            for (a = 0; a < 4; a++)
                for (b = 0; b < 4; b++) {
                    if (a == 0 && b == 0) continue;
                    for (pi = 0; pi < (q == 3 ? 2 : 1); pi++)
                        for (c = 0; c < 2; c++)
                            for (rep = 0; rep < 6; rep++) {
                                Cell cl;
                                int tup[8];
                                Sors s;
                                Costs cs;
                                Summary *sm = &sum[q - 1][lam - 2];

                                cl.q = q;
                                cl.lam = lam;
                                cl.stb = bundle[a];
                                cl.slr = bundle[b];
                                cl.p_half = pi;
                                cl.c = c;
                                cl.rep = rep;
                                tup[0] = FAM_SEARCH;
                                tup[1] = q;
                                tup[2] = lam;
                                tup[3] = cl.stb;
                                tup[4] = cl.slr;
                                tup[5] = pi;
                                tup[6] = c;
                                tup[7] = rep;
                                s = structure_stream(tup, 8);
                                gen_search(&net, &cl, &s);
                                count_diagonals(&net);
                                check_net(&net);
                                instance_costs(&net, 0, pool, &cs);
                                if (show_lines)
                                    printf("q%d lam%d tb%d lr%d p%s c%d r%d  T %2d E %2d "
                                           "legs %2d rows %2d cols %2d | M0 %6.2f | M0* %6.2f %s\n",
                                           q, lam, cl.stb, cl.slr, pi ? ".5" : "0", c, rep,
                                           net.nt, net.ne, max_legs(&net), cut_rows(&net),
                                           cut_cols(&net), cs.m0, cs.star,
                                           star_src_name[cs.star_src]);
                                if (sm->count == 0 || cs.m0 < sm->m0_min) sm->m0_min = cs.m0;
                                if (sm->count == 0 || cs.m0 > sm->m0_max) sm->m0_max = cs.m0;
                                sm->m0_sum += cs.m0;
                                sm->sum_rows += cut_rows(&net);
                                sm->sum_cols += cut_cols(&net);
                                sm->sum_edges += net.ne;
                                if (cs.m0 - cs.star >= 0.005) {
                                    sm->star_better++;
                                    if (cs.m0 - cs.star > sm->star_gain_max)
                                        sm->star_gain_max = cs.m0 - cs.star;
                                }
                                sm->count++;
                                total++;
                                piscina_vacare(pool);
                            }
                }
    printf("q lam  nets  mean E  mean rows  mean cols |  M0 min   mean    max | M0*<M0  max gain\n");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            Summary *sm = &sum[q][lam];
            printf("%d  %d  %5d  %6.2f  %9.2f  %9.2f | %6.2f %6.2f %6.2f | %6d  %8.2f\n",
                   q + 1, lam + 2, sm->count, (double)sm->sum_edges / sm->count,
                   (double)sm->sum_rows / sm->count, (double)sm->sum_cols / sm->count,
                   sm->m0_min, sm->m0_sum / sm->count, sm->m0_max, sm->star_better,
                   sm->star_gain_max);
        }
    printf("search networks: %d (registered 3,600); leg-cap resamples: %d; "
           "saturated OPTIMUS winners: %d\n", total, resamples, sat_calls);
    if (total != 3600) fatal("search grid size is not 3,600");
    if (show_times) printf("  [time search: %.1f s]\n", seconds_since(t0));
}

int
main (void)
{
    Piscina *pool = piscina_generare_dynamicum("d137", (memoriae_index)1 << 24);
    const char *pars = getenv("D137_PARS");

    show_times = getenv("D137_TEMPORA") != NIHIL;
    show_lines = getenv("D137_LINEAE") != NIHIL;
    printf("KNOTAPEL DEMO 137 - T0: generators, sizes, M0, M0*, tau\n");
    printf("M0: OPTIMUS conatus %d semen %d limen 0; spread: semen %d..%d; "
           "M0*: conatus %d semen %d..%d + partition trees\n",
           CONATUS_M0, SEMEN_BASE, SEMEN_BASE, SEMEN_BASE + NUM_SPREAD - 1,
           CONATUS_STAR, SEMEN_BASE, SEMEN_BASE + NUM_STAR - 1);
    if (pars == NIHIL || strcmp(pars, "families") == 0) run_families(pool);
    if (pars == NIHIL || strcmp(pars, "search") == 0) run_search(pool);
    piscina_destruere(pool);
    return 0;
}
