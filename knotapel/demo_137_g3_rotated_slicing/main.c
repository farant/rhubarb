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
 * network; D137_PARS=families|search runs one part of T0.
 *
 * T1 (D137_PARS=t1; plan.md "T1 conventions" C1-C6): the machinery and
 * its checks - state tables and eigenvalues, survivors and shape counts
 * (A2), the network of a slice, cost tables by OPTIMUS or by the subset
 * DP, join slicing, the sums of C3, an executor that builds every slice
 * from its own basis tuple and runs it on a counting ring (P1, P2), DP
 * checks, the oracle dump (D137_ORACULUM=path) and grid timing on shadow
 * networks. D137_T1=a2|dp|gadgets|fixtures|timing runs one section. Without
 * D137_PARS the output is T0's, unchanged. No M1, M1w, M2 or M2w of a
 * registered family instance or search network is computed.
 *
 * T2 (D137_PARS=t2; plan.md "T2 conventions" C7-C11): the registered
 * search grid, every contraction by the subset DP; P3, P6, P7.
 * D137_T2_PARS="w W" with D137_T2_ACTA=path computes the networks with
 * idx mod W = w and writes their records; D137_T2_ACTA alone prints the
 * report from the records; neither computes and reports in one process
 * (about an hour). D137_ORACULUM=path adds the oracle dump (C11).
 *
 * T3 (D137_PARS=t3; plan.md "T3 conventions" C12-C21): the families -
 * M1, M1w, the floor, join prices, all-join bounds, exact M2 and greedy
 * M2w where the plan asks, apex and slab, and P1 / P2 on the executed
 * instances. D137_T3_FAM=A|B|C|R3 runs one family;
 * D137_T3_SINE_EXSECUTIONE=1 skips the executions.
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
static ContractioSumptus last_sum;  /* sumptus of the last winner (T3: apex, slab) */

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
            s = bs;
        }
    }
    last_sum = s;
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

/* ====================================================================
 * T1: machinery (plan.md "T1 conventions", C1-C6)
 * ==================================================================== */

#define FAM_GADGET 6
#define FAM_DPCHECK 7
#define LS 6                    /* largest lambda with full tables */
#define NSUB 64                 /* 2^LS */
#define NTER 729                /* 3^LS */
#define PRIME_A 4294967291UL    /* 2^32 - 5 */
#define PRIME_B 2147483647UL    /* 2^31 - 1 */

#define TYPE_ROWS 0
#define TYPE_COLS 1

/* state of a pair: also the ternary digit of an assignment */
#define PS_REMOVED 0            /* plain (sliced) or a fixing: edges deleted */
#define PS_KEPT 1
#define PS_JOIN 2               /* in an assignment: rotated */

static const int pow3[LS + 1] = { 1, 3, 9, 27, 81, 243, 729 };

static int
popcount_int (
    int v)
{
    int c = 0;

    while (v != 0) {
        v &= v - 1;
        c++;
    }
    return c;
}

/* ---------- more exact arithmetic ---------- */

static void
cost_from_ul (
    Cost          *c,
    unsigned long  v)
{
    cost_zero(c);
    c->w[0] = v;
}

static void
cost_add (
    Cost       *a,
    const Cost *b)
{
    unsigned long carry = 0;
    int i;

    for (i = 0; i < CW; i++) {
        unsigned long s = a->w[i] + b->w[i];
        unsigned long c1 = s < a->w[i] ? 1UL : 0UL;
        unsigned long s2 = s + carry;
        unsigned long c2 = s2 < s ? 1UL : 0UL;
        a->w[i] = s2;
        carry = c1 | c2;
    }
    if (carry != 0) fatal("cost overflow (add)");
}

/* a *= 2^k */
static void
cost_shl (
    Cost *a,
    int   k)
{
    Cost r;
    int ws = k / 64, bs = k % 64, i;

    if (k < 0) fatal("cost shift negative");
    cost_zero(&r);
    for (i = 0; i < CW; i++) {
        if (a->w[i] == 0) continue;
        if (i + ws >= CW) fatal("cost overflow (shift)");
        r.w[i + ws] |= a->w[i] << bs;
        if (bs != 0 && (a->w[i] >> (64 - bs)) != 0) {
            if (i + ws + 1 >= CW) fatal("cost overflow (shift)");
            r.w[i + ws + 1] |= a->w[i] >> (64 - bs);
        }
    }
    *a = r;
}

/* a *= m, by 32-bit digits */
static void
cost_mul_ul (
    Cost          *a,
    unsigned long  m)
{
    unsigned long lo = m & 0xffffffffUL, hi = m >> 32;
    unsigned long digit[2 * CW + 2], acc[2 * CW + 2];
    unsigned long carry = 0;
    int i;

    for (i = 0; i < 2 * CW; i++)
        digit[i] = (a->w[i / 2] >> (32 * (i % 2))) & 0xffffffffUL;
    digit[2 * CW] = digit[2 * CW + 1] = 0;
    for (i = 0; i < 2 * CW + 2; i++) {
        unsigned long p1 = digit[i] * lo;
        unsigned long p2 = i >= 1 ? digit[i - 1] * hi : 0UL;
        unsigned long s_lo = (carry & 0xffffffffUL) + (p1 & 0xffffffffUL) + (p2 & 0xffffffffUL);
        unsigned long s_hi = (carry >> 32) + (p1 >> 32) + (p2 >> 32) + (s_lo >> 32);
        acc[i] = s_lo & 0xffffffffUL;
        carry = s_hi;
    }
    if (carry != 0 || acc[2 * CW] != 0 || acc[2 * CW + 1] != 0)
        fatal("cost overflow (multiply)");
    for (i = 0; i < CW; i++) a->w[i] = acc[2 * i] | (acc[2 * i + 1] << 32);
}

/* ---------- state tables, eigenvalues, counts ---------- */

/*
 * Per-bit states (plan "Definitions"), vectors indexed 2 * first +
 * second. Rows: bottom state on (y, v), top state = (s x s) of it on
 * (x, u). Columns: the same state on (x, y) and on (u, v). Index 0 is
 * the special direction (a, sigma); d counts the other positions.
 */
static const int rows_basis[4][4] = {
    { 1, 0, 0, 1 },             /* a = |00> + |11>: join */
    { 1, 0, 0, -1 },            /* Z = |00> - |11>: join */
    { 0, 1, 0, 0 },             /* |01>: fixing */
    { 0, 0, 1, 0 }              /* |10>: fixing */
};

static const int cols_basis[4][4] = {
    { 0, 1, -1, 0 },            /* sigma = |01> - |10>: join, y = not x */
    { 1, 0, 0, 0 },             /* |00>: fixing */
    { 0, 0, 0, 1 },             /* |11>: fixing */
    { 0, 1, 1, 0 }              /* X = |01> + |10>: join, y = not x */
};

/* (s x s) v with s = [0 1; -1 0] */
static void
apply_ss (
    const int *in,
    int       *out)
{
    out[0] = in[3];
    out[3] = in[0];
    out[1] = -in[2];
    out[2] = -in[1];
}

static int
is_fixing (
    int type,
    int b)
{
    return type == TYPE_ROWS ? b >= 2 : (b == 1 || b == 2);
}

static unsigned long binom[MAXP + 1][MAXP + 1];
static unsigned long shape_cnt[2][LS + 1][LS + 2][LS + 1];  /* [type][r][h + 1][f] */

/* mu_h(d) = sum_{i = d..h} (-1)^i C(lam - d, i - d) 2^(lam - i) */
static long
mu_rows (
    int lam,
    int h,
    int d)
{
    long s = 0;
    int i;

    for (i = d; i <= h; i++) {
        long term = (long)(binom[lam - d][i - d] << (lam - i));
        s += (i % 2) ? -term : term;
    }
    return s;
}

/* mu'_h(d) = sum_{i = h+1..lam, d <= lam - i} (-1)^i C(lam - d, i) 2^i */
static long
mu_cols (
    int lam,
    int h,
    int d)
{
    long s = 0;
    int i;

    for (i = h + 1; i <= lam; i++) {
        long term;
        if (d > lam - i) continue;
        term = (long)(binom[lam - d][i] << i);
        s += (i % 2) ? -term : term;
    }
    return s;
}

static long
mu_of (
    int type,
    int lam,
    int h,
    int d)
{
    return type == TYPE_ROWS ? mu_rows(lam, h, d) : mu_cols(lam, h, d);
}

/* slices of ONE shape with f fixings among r rotated pairs (C3) */
static unsigned long
shape_count (
    int type,
    int r,
    int h,
    int f)
{
    unsigned long s = 0;
    int d;

    if (r > 30) fatal("shape_count: r too large for one word");
    for (d = f; d <= r; d++)
        if (mu_of(type, r, h, d) != 0) s += binom[r - f][d - f];
    return s << f;
}

/* all surviving slices of one type: sum_d [mu != 0] C(lam, d) 3^d */
static double
surv_total (
    int type,
    int lam,
    int h)
{
    double s = 0.0, p3 = 1.0;
    int d;

    for (d = 0; d <= lam; d++) {
        if (mu_of(type, lam, h, d) != 0) s += (double)binom[lam][d] * p3;
        p3 *= 3.0;
    }
    return s;
}

/* min over h of N_rows(h) + N_cols(h) */
static double
surv_min (
    int  lam,
    int *best_h)
{
    double best = 0.0;
    int h;

    for (h = -1; h <= lam; h++) {
        double v = surv_total(TYPE_ROWS, lam, h) + surv_total(TYPE_COLS, lam, h);
        if (h == -1 || v < best) {
            best = v;
            if (best_h != NIHIL) *best_h = h;
        }
    }
    return best;
}

static double
delta_s (
    int lam)
{
    return 2.0 * (double)lam - log2(surv_min(lam, NIHIL));
}

static void
init_counts (void)
{
    int a, b, type, r, h, f;

    for (a = 0; a <= MAXP; a++) {
        binom[a][0] = 1;
        for (b = 1; b <= a; b++)
            binom[a][b] = binom[a - 1][b - 1] + (b <= a - 1 ? binom[a - 1][b] : 0UL);
    }
    for (type = 0; type < 2; type++)
        for (r = 0; r <= LS; r++)
            for (h = -1; h <= r; h++)
                for (f = 0; f <= r; f++)
                    shape_cnt[type][r][h + 1][f] = shape_count(type, r, h, f);
}

/* ---------- the network of a slice (C1) ---------- */

static void
pair_ends (
    const Net *n,
    int        k,
    int       *x,
    int       *v,
    int       *u,
    int       *y)
{
    int e1 = n->pair_d1[k], e2 = n->pair_d2[k];
    int a_tl = n->quad[n->ea[e1]] == Q_TL, a_tr = n->quad[n->ea[e2]] == Q_TR;

    *x = a_tl ? n->ea[e1] : n->eb[e1];
    *v = a_tl ? n->eb[e1] : n->ea[e1];
    *u = a_tr ? n->ea[e2] : n->eb[e2];
    *y = a_tr ? n->eb[e2] : n->ea[e2];
}

/*
 * ps[k]: PS_REMOVED (both edges deleted), PS_KEPT, PS_JOIN (edges
 * reconnected: rows x-u and y-v, columns x-y and u-v). drop: 0 keeps
 * every non-pair edge (whole form), 1 deletes the non-pair edges that
 * cross the rows cut, 2 those that cross the columns cut (halves).
 */
static void
slice_net (
    const Net  *b,
    int         type,
    const char *ps,
    int         drop,
    Net        *out)
{
    static int pair_of[MAXE];
    int e, k;

    for (e = 0; e < b->ne; e++) pair_of[e] = -1;
    for (k = 0; k < b->npair; k++)
        pair_of[b->pair_d1[k]] = pair_of[b->pair_d2[k]] = k;
    net_clear(out);
    out->nt = b->nt;
    memcpy(out->quad, b->quad, sizeof(int) * (size_t)b->nt);
    for (e = 0; e < b->ne; e++) {
        int qa = b->quad[b->ea[e]], qb = b->quad[b->eb[e]];
        if (pair_of[e] >= 0) {
            if (ps[pair_of[e]] != PS_KEPT) continue;
        } else if (drop == 1 && quad_top(qa) != quad_top(qb)) {
            continue;
        } else if (drop == 2 && quad_left(qa) != quad_left(qb)) {
            continue;
        }
        add_edge(out, b->ea[e], b->eb[e]);
    }
    for (k = 0; k < b->npair; k++) {
        int x, v, u, y;
        if (ps[k] != PS_JOIN) continue;
        pair_ends(b, k, &x, &v, &u, &y);
        if (type == TYPE_ROWS) {
            add_edge(out, x, u);
            add_edge(out, y, v);
        } else {
            add_edge(out, x, y);
            add_edge(out, u, v);
        }
    }
}

/* ---------- costs of a network: OPTIMUS or the subset DP ---------- */

typedef void (*NetCostFn) (const Net *n, const int *sel, Piscina *pool, Cost *out);

static void
cost_optimus (
    const Net *n,
    const int *sel,
    Piscina   *pool,
    Cost      *out)
{
    static int sa[2 * MAXT], sb[2 * MAXT], every[MAXT];
    PiscinaNotatio nota = piscina_notare(pool);
    int ns = 0, t;

    if (sel == NIHIL) {
        for (t = 0; t < n->nt; t++) every[t] = 1;
        sel = every;
    }
    optimus_steps(n, sel, CONATUS_M0, (unsigned long)SEMEN_BASE, 0, pool, sa, sb, &ns, NIHIL);
    eval_order_sel(n, sel, ns, sa, sb, out);
    piscina_reficere(pool, nota);
}

#define DP_MAXT 12

/*
 * The optimal pairwise tree (M0opt's definition): best[S] = min over
 * splits S = A + B of best[A] + best[B] + 2^|open(A) u open(B)|, outer
 * products allowed. open(S) = XOR of the leg masks; the union's size is
 * (|open(A)| + |open(B)| + |open(S)|) / 2 (an edge between A and B is in
 * both, an edge leaving S in exactly one). Guard: every best < 2^62.
 */
static unsigned long
dp_cost (
    const Net *n,
    const int *sel)
{
    static unsigned long best[1 << DP_MAXT], open[1 << DP_MAXT];
    static unsigned char pc[1 << DP_MAXT];
    unsigned long leg[DP_MAXT];
    int pos[MAXT];
    int m = 0, t, e, nbit = 0;
    unsigned long s, full;

    for (t = 0; t < n->nt; t++) {
        pos[t] = -1;
        if (sel != NIHIL && !sel[t]) continue;
        if (m >= DP_MAXT) fatal("dp_cost: too many tensors");
        leg[m] = 0;
        pos[t] = m++;
    }
    if (m == 0) fatal("dp_cost: empty selection");
    for (e = 0; e < n->ne; e++) {
        int a = pos[n->ea[e]], b = pos[n->eb[e]];
        if (a < 0 || b < 0) continue;
        if (nbit >= 64) fatal("dp_cost: more than 64 edges");
        leg[a] |= 1UL << nbit;
        leg[b] |= 1UL << nbit;
        nbit++;
    }
    full = (1UL << m) - 1;
    open[0] = 0;
    pc[0] = 0;
    for (s = 1; s <= full; s++) {
        unsigned long low = s & (~s + 1), rest = s ^ low, w, sub, bst;
        int i = 0, c = 0;

        while (((low >> i) & 1UL) == 0) i++;
        open[s] = open[rest] ^ leg[i];
        for (w = open[s]; w != 0; w &= w - 1) c++;
        pc[s] = (unsigned char)c;
        if (rest == 0) {
            best[s] = 0;
            continue;
        }
        bst = ~0UL;
        for (sub = rest; sub != 0; sub = (sub - 1) & rest) {
            unsigned long other = s ^ sub, v;
            int ex = ((int)pc[sub] + (int)pc[other] + c) / 2;
            if (ex > 61) continue;
            v = best[sub] + best[other] + (1UL << ex);
            if (v < bst) bst = v;
        }
        if (bst >= (1UL << 62)) fatal("dp_cost: cost at or above 2^62");
        best[s] = bst;
    }
    return best[full];
}

static void
cost_dp (
    const Net *n,
    const int *sel,
    Piscina   *pool,
    Cost      *out)
{
    (void)pool;
    cost_from_ul(out, dp_cost(n, sel));
}

/* ---------- cost tables of one network and one pairing ---------- */

typedef struct {
    int lam;
    int o_rows;                 /* non-pair edges crossing the rows cut */
    int o_cols;
    Cost half[4][NSUB];         /* top, bottom, left, right by joined set */
    Cost whole[2][NTER];        /* rows, columns by ternary code (K = 1, J = 2) */
} Tables;

/*
 * No cache across pairings: which edges a kept pair keeps depends on
 * the pairing (a first version cached the join-free networks by kept
 * set and was wrong for every pairing but the first; the "joins never
 * sliced" check of floor_checks caught it).
 */
static void
build_tables (
    const Net *n,
    NetCostFn  fn,
    Piscina   *pool,
    Tables    *t)
{
    static Net tmp;
    static int sel[4][MAXT];
    char ps[LS];
    int lam = n->npair, e, k, i, code, jm;

    if (lam > LS) fatal("build_tables: lambda above LS");
    t->lam = lam;
    t->o_rows = t->o_cols = 0;
    {
        static int pair_of[MAXE];
        for (e = 0; e < n->ne; e++) pair_of[e] = -1;
        for (k = 0; k < lam; k++)
            pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
        for (e = 0; e < n->ne; e++) {
            int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
            if (pair_of[e] >= 0) continue;
            if (quad_top(qa) != quad_top(qb)) t->o_rows++;
            if (quad_left(qa) != quad_left(qb)) t->o_cols++;
        }
    }
    for (i = 0; i < n->nt; i++) {
        sel[0][i] = quad_top(n->quad[i]);
        sel[1][i] = !sel[0][i];
        sel[2][i] = quad_left(n->quad[i]);
        sel[3][i] = !sel[2][i];
    }
    for (jm = 0; jm < (1 << lam); jm++) {
        for (k = 0; k < lam; k++) ps[k] = (char)(((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        slice_net(n, TYPE_ROWS, ps, 1, &tmp);
        fn(&tmp, sel[0], pool, &t->half[0][jm]);
        fn(&tmp, sel[1], pool, &t->half[1][jm]);
        slice_net(n, TYPE_COLS, ps, 2, &tmp);
        fn(&tmp, sel[2], pool, &t->half[2][jm]);
        fn(&tmp, sel[3], pool, &t->half[3][jm]);
    }
    for (code = 0; code < pow3[lam]; code++) {
        int has_join = 0, c = code;
        for (k = 0; k < lam; k++) {
            ps[k] = (char)(c % 3);
            if (ps[k] == PS_JOIN) has_join = 1;
            c /= 3;
        }
        if (!has_join) {
            slice_net(n, TYPE_ROWS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[0][code]);
            t->whole[1][code] = t->whole[0][code];
        } else {
            slice_net(n, TYPE_ROWS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[0][code]);
            slice_net(n, TYPE_COLS, ps, 0, &tmp);
            fn(&tmp, NIHIL, pool, &t->whole[1][code]);
        }
    }
}

/* ---------- join slicing and the sums of C3 ---------- */

#define MODE_BEST 0
#define MODE_KEEP 1             /* every join kept (G = F) */
#define MODE_SLICE 2            /* every join sliced (G = R) */

/*
 * c[J] for J in R (indexed by the mask). For every shape F in R:
 * val[F] = min over F in G in R of 2^(lg |G - F|) c[R - G], arg[F] = G.
 * Ties: fewest sliced joins, then the smallest G.
 */
static void
join_choice (
    const Cost *c,
    int         rm,
    int         lg,
    int         mode,
    Cost       *val,
    int        *arg)
{
    int fm = rm;

    for (;;) {
        int rest = rm ^ fm, sub = rest, have = 0, best_n = 0;

        for (;;) {
            int gm = fm | sub, ns = popcount_int(sub);
            if (mode == MODE_BEST || (mode == MODE_KEEP && sub == 0)
                || (mode == MODE_SLICE && sub == rest)) {
                Cost v = c[rm ^ gm];
                int cmp;
                cost_shl(&v, lg * ns);
                cmp = have ? cost_cmp(&v, &val[fm]) : -1;
                if (cmp < 0 || (cmp == 0 && (ns < best_n || (ns == best_n && gm < arg[fm])))) {
                    val[fm] = v;
                    arg[fm] = gm;
                    best_n = ns;
                    have = 1;
                }
            }
            if (sub == 0) break;
            sub = (sub - 1) & rest;
        }
        if (fm == 0) break;
        fm = (fm - 1) & rm;
    }
}

/* halves: val[side][F], arg[side][F] for the four sides */
static void
m2_prepare (
    const Tables *t,
    int           rm,
    int           mode,
    Cost          val[][NSUB],
    int           arg[][NSUB])
{
    int side;

    for (side = 0; side < 4; side++)
        join_choice(t->half[side], rm, 1, mode, val[side], arg[side]);
}

/* M2(R, h) of C3 */
static void
m2_sum (
    const Tables *t,
    int           rm,
    int           h,
    Cost          val[][NSUB],
    Cost         *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        Cost s;
        int fm = rm;

        cost_zero(&s);
        for (;;) {
            unsigned long cnt = shape_cnt[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = val[2 * type][fm];
                cost_add(&v, &val[2 * type + 1][fm]);
                cost_add_pow2(&v, 0);
                cost_mul_ul(&v, cnt);
                cost_add(&s, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
        cost_shl(&s, (type == TYPE_ROWS ? t->o_rows : t->o_cols) + 2 * (t->lam - r));
        cost_add(out, &s);
    }
}

/* whole form, kept set km, rotated set rm: val[type][F], arg[type][F] */
static void
m2w_prepare (
    const Tables *t,
    int           km,
    int           rm,
    int           mode,
    Cost          val[][NSUB],
    int           arg[][NSUB])
{
    static Cost c[NSUB];
    int type, jm, k;

    for (type = 0; type < 2; type++) {
        jm = rm;
        for (;;) {
            int code = 0;
            for (k = 0; k < t->lam; k++) {
                if ((km >> k) & 1) code += PS_KEPT * pow3[k];
                else if ((jm >> k) & 1) code += PS_JOIN * pow3[k];
            }
            c[jm] = t->whole[type][code];
            if (jm == 0) break;
            jm = (jm - 1) & rm;
        }
        join_choice(c, rm, 2, mode, val[type], arg[type]);
    }
}

/* M2w(K, P, R, h) of C3; np = |P| */
static void
m2w_sum (
    int   np,
    int   rm,
    int   h,
    Cost  val[][NSUB],
    Cost *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        int fm = rm;

        for (;;) {
            unsigned long cnt = shape_cnt[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = val[type][fm];
                cost_mul_ul(&v, cnt);
                cost_add(out, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
    }
    cost_shl(out, 2 * np);
}

/* ---------- every method of one network and one pairing ---------- */

typedef struct {
    Cost m0opt, m1, m1w, m2, m2w, m2w_nokept;
    int join_sliced;            /* shapes whose best choice slices a join */
    /* where the minima sit (first found): pairing, rotated set or
     * assignment code (base 3, digit k = pair k's PS_ state), h */
    int a2_pair, a2_rm, a2_h;
    int aw_pair, aw_code, aw_h;
} Eval;

/* shapes F in rm whose chosen G is not F itself */
static int
count_sliced (
    int        rm,
    const int *arg)
{
    int fm = rm, c = 0;

    for (;;) {
        if (arg[fm] != fm) c++;
        if (fm == 0) break;
        fm = (fm - 1) & rm;
    }
    return c;
}

static void
eval_tables (
    const Tables *t,
    Eval         *ev)
{
    static Cost val[4][NSUB];
    static int arg[4][NSUB];
    int lam = t->lam, full = (1 << lam) - 1, rm, h, code, k;
    int have_m1 = 0, have_m2 = 0, have_w = 0, have_nk = 0;
    Cost c;

    ev->m0opt = t->whole[0][(pow3[lam] - 1) / 2];
    ev->m1w = t->whole[0][0];
    cost_shl(&ev->m1w, 2 * lam);
    ev->join_sliced = 0;
    ev->a2_pair = ev->a2_rm = ev->a2_h = 0;
    ev->aw_pair = ev->aw_code = ev->aw_h = 0;
    for (rm = 0; rm <= full; rm++) {
        m2_prepare(t, rm, MODE_BEST, val, arg);
        for (k = 0; k < 4; k++) ev->join_sliced += count_sliced(rm, arg[k]);
        for (h = -1; h <= popcount_int(rm); h++) {
            m2_sum(t, rm, h, val, &c);
            if (rm == 0 && (!have_m1 || cost_cmp(&c, &ev->m1) < 0)) {
                ev->m1 = c;
                have_m1 = 1;
            }
            if (!have_m2 || cost_cmp(&c, &ev->m2) < 0) {
                ev->m2 = c;
                ev->a2_rm = rm;
                ev->a2_h = h;
                have_m2 = 1;
            }
        }
    }
    for (code = 0; code < pow3[lam]; code++) {
        int km = 0, np = 0, cc = code;

        rm = 0;
        for (k = 0; k < lam; k++) {
            int dg = cc % 3;
            if (dg == PS_KEPT) km |= 1 << k;
            else if (dg == PS_JOIN) rm |= 1 << k;
            else np++;
            cc /= 3;
        }
        m2w_prepare(t, km, rm, MODE_BEST, val, arg);
        ev->join_sliced += count_sliced(rm, arg[0]) + count_sliced(rm, arg[1]);
        for (h = -1; h <= popcount_int(rm); h++) {
            m2w_sum(np, rm, h, val, &c);
            if (!have_w || cost_cmp(&c, &ev->m2w) < 0) {
                ev->m2w = c;
                ev->aw_code = code;
                ev->aw_h = h;
                have_w = 1;
            }
            if (km == 0 && (!have_nk || cost_cmp(&c, &ev->m2w_nokept) < 0)) {
                ev->m2w_nokept = c;
                have_nk = 1;
            }
        }
    }
}

/* exact N_min(lam) = min_h (N_rows + N_cols), lam <= LS */
static unsigned long
surv_min_exact (
    int lam)
{
    unsigned long best = 0;
    int h, f;

    for (h = -1; h <= lam; h++) {
        unsigned long v = 0;
        for (f = 0; f <= lam; f++)
            v += binom[lam][f] * (shape_cnt[0][lam][h + 1][f] + shape_cnt[1][lam][h + 1][f]);
        if (h == -1 || v < best) best = v;
    }
    return best;
}

/*
 * The implementation checks of P3 (A3, A3b) and the containments: 0 if
 * all hold. With DP trees these are theorems; a failure is a bug.
 *   A3   M2 4^lam >= M1 Nmin; M2w(no kept) 4^lam >= M1w Nmin;
 *        M2w 4^lam >= M0opt Nmin
 *   A3b  M0opt <= M1, M0opt <= M1w
 *   containment  M2 <= M1; M2w <= M0opt; M2w <= M1w
 *   joins  with optimal trees slicing a join never strictly wins (a
 *        join index at most doubles every step of a side's tree, and
 *        ties keep the join), so the best choice never slices one
 */
static int
floor_checks (
    const Eval *ev,
    int         lam,
    int         with_a3b)
{
    unsigned long nmin = surv_min_exact(lam);
    Cost l, r;
    int bad = 0;

    l = ev->m2; cost_shl(&l, 2 * lam);
    r = ev->m1; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 1;
    l = ev->m2w_nokept; cost_shl(&l, 2 * lam);
    r = ev->m1w; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 2;
    l = ev->m2w; cost_shl(&l, 2 * lam);
    r = ev->m0opt; cost_mul_ul(&r, nmin);
    if (cost_cmp(&l, &r) < 0) bad |= 4;
    if (with_a3b) {
        if (cost_cmp(&ev->m0opt, &ev->m1) > 0) bad |= 8;
        if (cost_cmp(&ev->m0opt, &ev->m1w) > 0) bad |= 16;
        if (ev->join_sliced != 0) bad |= 256;
    }
    if (cost_cmp(&ev->m2, &ev->m1) > 0) bad |= 32;
    if (cost_cmp(&ev->m2w, &ev->m0opt) > 0) bad |= 64;
    if (cost_cmp(&ev->m2w, &ev->m1w) > 0) bad |= 128;
    return bad;
}

/* ---------- pairings ---------- */

static Sors
tuple_stream (
    const int *v,
    int        k,
    int        which)
{
    Sors base;

    sors_seminare(&base, (i64)SEMEN_D137, (i64)fnv_tuple(v, k));
    return sors_derivare(&base, (i64)which);
}

static int
next_perm (
    int *a,
    int  m)
{
    int i = m - 2, j, t;

    while (i >= 0 && a[i] > a[i + 1]) i--;
    if (i < 0) return 0;
    j = m - 1;
    while (a[j] < a[i]) j--;
    t = a[i]; a[i] = a[j]; a[j] = t;
    for (i = i + 1, j = m - 1; i < j; i++, j--) {
        t = a[i]; a[i] = a[j]; a[j] = t;
    }
    return 1;
}

/*
 * The registered pairings (C4): every permutation at lambda <= 4; the
 * index order plus 7 seeded shuffles at lambda = 5, 6, each redrawn
 * while it equals the index order or an earlier one. Returns the count.
 */
static int
registered_pairings (
    int   lam,
    Sors *ps,
    int   perms[][LS])
{
    int np = 0, k, i;

    for (k = 0; k < lam; k++) perms[0][k] = k;
    np = 1;
    if (lam <= 4) {
        int cur[LS];
        for (k = 0; k < lam; k++) cur[k] = k;
        while (next_perm(cur, lam)) {
            for (k = 0; k < lam; k++) perms[np][k] = cur[k];
            np++;
        }
        return np;
    }
    while (np < 8) {
        int cand[LS], dup = 0, tries = 0;
        do {
            if (++tries > 10000) fatal("pairings: no new shuffle");
            shuffle(ps, cand, lam);
            dup = 0;
            for (i = 0; i < np && !dup; i++) {
                int same = 1;
                for (k = 0; k < lam; k++) if (perms[i][k] != cand[k]) same = 0;
                if (same) dup = 1;
            }
        } while (dup);
        for (k = 0; k < lam; k++) perms[np][k] = cand[k];
        np++;
    }
    return np;
}

/*
 * The search evaluation of one network (T2 runs this on the registered
 * grid): DP trees, min over the registered pairings. The base network's
 * pairs must be in index order (pair k = d1 + k, d2 + k).
 */
static void dump_block (FILE *dump, const char *stem, int a, int b, int c,
                        const Net *net, int with_values, const unsigned long *brute,
                        const Tables *tab, const Eval *ev);

static int
search_eval (
    const Net *base,
    Sors      *ps,
    Piscina   *pool,
    Eval      *out,
    int       *bad,
    FILE      *dump,
    int        dump_id)
{
    static Net net;
    static Tables tab;
    static int perms[24][LS];
    int lam = base->npair, np, i, k, d2 = base->pair_d2[0];

    np = registered_pairings(lam, ps, perms);
    *bad = 0;
    for (i = 0; i < np; i++) {
        Eval ev;

        net = *base;
        for (k = 0; k < lam; k++) net.pair_d2[k] = d2 + perms[i][k];
        check_pairs(&net);
        build_tables(&net, cost_dp, pool, &tab);
        eval_tables(&tab, &ev);
        *bad |= floor_checks(&ev, lam, 1);
        if (dump != NIHIL) dump_block(dump, "f", dump_id, lam, i, &net, 0, NIHIL, &tab, &ev);
        if (i == 0) {
            *out = ev;
        } else {
            if (cost_cmp(&ev.m0opt, &out->m0opt) != 0 || cost_cmp(&ev.m1, &out->m1) != 0
                || cost_cmp(&ev.m1w, &out->m1w) != 0)
                fatal("search_eval: M0opt, M1 or M1w depends on the pairing");
            if (cost_cmp(&ev.m2, &out->m2) < 0) {
                out->m2 = ev.m2;
                out->a2_pair = i;
                out->a2_rm = ev.a2_rm;
                out->a2_h = ev.a2_h;
            }
            if (cost_cmp(&ev.m2w, &out->m2w) < 0) {
                out->m2w = ev.m2w;
                out->aw_pair = i;
                out->aw_code = ev.aw_code;
                out->aw_h = ev.aw_h;
            }
            if (cost_cmp(&ev.m2w_nokept, &out->m2w_nokept) < 0) out->m2w_nokept = ev.m2w_nokept;
        }
    }
    return np;
}

/* ---------- values, brute force, the counting ring ---------- */

#define LEGMAX 24
#define AT_FREE 0
#define AT_FIX 1
#define AT_JOIN 2

typedef struct {
    int kind;
    int val;                    /* AT_FIX: the leg's value */
    int join;                   /* AT_JOIN: join number 2 k + side */
    int neg;                    /* AT_JOIN: leg value = not the join index */
    long coef[2];               /* AT_JOIN: factor by LEG value (prepared entry) */
} Attach;

static Attach att[MAXE][2];     /* [edge][0 = ea end, 1 = eb end] */
static i32 *gvals[MAXT];        /* entries of the current instance */
static int gdeg[MAXT];
static int gleg_e[MAXT][LEGMAX];    /* legs = incident edges ascending */
static int gleg_end[MAXT][LEGMAX];
static unsigned long mult_count;    /* ring multiplications (P2) */
static unsigned long prepared_count;    /* entries prepared: not multiplications */
static unsigned long runs_count;
static const Anulus *ring_base = NIHIL;
static Anulus ring_count;

static b32
mul_counting (
    const Anulus *anulus,
    const void   *a,
    const void   *b,
    Piscina      *piscina,
    void         *exitus)
{
    (void)anulus;
    mult_count++;
    return ring_base->multiplica(ring_base, a, b, piscina, exitus);
}

static void
ring_set (
    unsigned long  p,
    Piscina       *ring_pool)
{
    static const Anulus *cache[2] = { NIHIL, NIHIL };
    int slot = p == PRIME_A ? 0 : 1;

    if (p != PRIME_A && p != PRIME_B) fatal("ring_set: unregistered prime");
    if (cache[slot] == NIHIL) cache[slot] = anulus_residuorum((i32)p, ring_pool);
    ring_base = cache[slot];
    if (ring_base == NIHIL) fatal("anulus_residuorum");
    ring_count = *ring_base;
    ring_count.multiplica = mul_counting;
}

/* entries in [0, 2^16), tensors in order, entries in order (C4) */
static void
instance_values (
    const Net *n,
    Sors      *vs)
{
    int t, e;
    unsigned long a;

    for (t = 0; t < n->nt; t++) gdeg[t] = 0;
    for (e = 0; e < n->ne; e++) {
        int end;
        for (end = 0; end < 2; end++) {
            t = end == 0 ? n->ea[e] : n->eb[e];
            if (gdeg[t] >= LEGMAX) fatal("instance: too many legs to execute");
            gleg_e[t][gdeg[t]] = e;
            gleg_end[t][gdeg[t]] = end;
            gdeg[t]++;
        }
    }
    for (t = 0; t < n->nt; t++) {
        unsigned long size = 1UL << gdeg[t];
        gvals[t] = (i32 *)malloc(sizeof(i32) * (size_t)size);
        if (gvals[t] == NIHIL) fatal("instance: memory");
        for (a = 0; a < size; a++) gvals[t][a] = sors_intra(vs, (i32)65536);
    }
}

static void
instance_free (
    const Net *n)
{
    int t;

    for (t = 0; t < n->nt; t++) {
        free(gvals[t]);
        gvals[t] = NIHIL;
    }
}

/* sum over all edge assignments of the product of entries, mod p */
static unsigned long
brute_value (
    const Net     *n,
    unsigned long  p)
{
    unsigned long total = 0, a, lim;
    int t, q;

    if (n->ne > 26) fatal("brute force: more than 26 edges");
    lim = 1UL << n->ne;
    for (a = 0; a < lim; a++) {
        unsigned long prod = 1;
        for (t = 0; t < n->nt; t++) {
            unsigned long idx = 0;
            for (q = 0; q < gdeg[t]; q++)
                idx = (idx << 1) | ((a >> gleg_e[t][q]) & 1UL);
            prod = prod * ((unsigned long)gvals[t][idx] % p) % p;
        }
        total += prod;
        if (total >= p) total -= p;
    }
    return total;
}

/* ---------- executing one fixed network of a slice ---------- */

/*
 * The network described by att[][] on the tensors of sel (NIHIL: all):
 * built here from the attachments, never from a shape network (P2).
 * Indices: free edges in edge order, then joins by number; tensor legs
 * in that order; entries prepared from the instance (sub-table at the
 * fixed values, join relabel and factor). Ordered with M0's options,
 * executed through contractio_exsequi_anulo on the counting ring.
 */
static unsigned long
run_slice (
    const Net     *n,
    const int     *sel,
    unsigned long  p,
    Piscina       *pool)
{
    static int eidx[MAXE];
    static int jidx[2 * MAXP], jseen[2 * MAXP];
    PiscinaNotatio nota = piscina_notare(pool);
    ContractioRete *r = contractio_rete_creare(pool);
    ContractioOrdo *ordo;
    const void **vp;
    i32 out = 0, id;
    int e, t, q, j, nsel = 0, k = 0;

    for (e = 0; e < n->ne; e++) {
        int in_a = sel == NIHIL || sel[n->ea[e]], in_b = sel == NIHIL || sel[n->eb[e]];
        eidx[e] = -1;
        if (att[e][0].kind != AT_FREE && att[e][1].kind != AT_FREE) continue;
        if (att[e][0].kind != att[e][1].kind) fatal("run_slice: edge free at one end");
        if (in_a != in_b) fatal("run_slice: free edge leaves the selection");
        if (!in_a) continue;
        if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
        eidx[e] = (int)id;
    }
    memset(jseen, 0, sizeof(jseen));
    for (e = 0; e < n->ne; e++)
        for (q = 0; q < 2; q++) {
            t = q == 0 ? n->ea[e] : n->eb[e];
            if (att[e][q].kind != AT_JOIN) continue;
            if (sel != NIHIL && !sel[t]) continue;
            jseen[att[e][q].join]++;
        }
    for (j = 0; j < 2 * MAXP; j++) {
        jidx[j] = -1;
        if (jseen[j] == 0) continue;
        if (jseen[j] != 2) fatal("run_slice: join without two ends");
        if (!contractio_index_addere(r, 2, &id)) fatal("index_addere");
        jidx[j] = (int)id;
    }
    for (t = 0; t < n->nt; t++) if (sel == NIHIL || sel[t]) nsel++;
    vp = (const void **)piscina_allocare(pool, (memoriae_index)nsel * sizeof(void *));
    for (t = 0; t < n->nt; t++) {
        i32 legs[LEGMAX];
        int src[LEGMAX], val[LEGMAX];
        int nl = 0, i;
        unsigned long a, size;
        i32 *tab;

        if (sel != NIHIL && !sel[t]) continue;
        for (q = 0; q < gdeg[t]; q++) {
            const Attach *at = &att[gleg_e[t][q]][gleg_end[t][q]];
            if (at->kind == AT_FREE) {
                legs[nl] = (i32)eidx[gleg_e[t][q]];
                src[nl++] = q;
            } else if (at->kind == AT_FIX) {
                val[q] = at->val;
            }
        }
        for (j = 0; j < 2 * MAXP; j++) {
            if (jidx[j] < 0) continue;
            for (q = 0; q < gdeg[t]; q++) {
                const Attach *at = &att[gleg_e[t][q]][gleg_end[t][q]];
                if (at->kind == AT_JOIN && at->join == j) {
                    legs[nl] = (i32)jidx[j];
                    src[nl++] = q;
                }
            }
        }
        size = 1UL << nl;
        tab = (i32 *)piscina_allocare(pool, (memoriae_index)size * sizeof(i32));
        for (a = 0; a < size; a++) {
            unsigned long idx = 0, entry;
            long cf = 1;

            for (i = 0; i < nl; i++) {
                const Attach *at = &att[gleg_e[t][src[i]]][gleg_end[t][src[i]]];
                int bit = (int)((a >> (nl - 1 - i)) & 1UL);
                if (at->kind == AT_JOIN) {
                    bit ^= at->neg;
                    cf *= at->coef[bit];
                }
                val[src[i]] = bit;
            }
            for (q = 0; q < gdeg[t]; q++) idx = (idx << 1) | (unsigned long)val[q];
            entry = (unsigned long)gvals[t][idx] % p;
            if (cf != 1) {
                unsigned long cm = (unsigned long)(((cf % (long)p) + (long)p) % (long)p);
                entry = entry * cm % p;
            }
            tab[a] = (i32)entry;
        }
        prepared_count += size;
        if (!contractio_tensor_addere(r, nl ? legs : NIHIL, (i32)nl, &id))
            fatal("tensor_addere");
        vp[k++] = tab;
    }
    if (!contractio_rete_clausum(r)) fatal("run_slice: network not closed");
    ordo = order_once(r, CONATUS_M0, (unsigned long)SEMEN_BASE,
                      CONTRACTIO_CANDIDATUS_OMNES, pool);
    if (!contractio_exsequi_anulo(r, ordo, (const void *const *)vp, &ring_count, pool, &out))
        fatal("contractio_exsequi_anulo refused");
    runs_count++;
    piscina_reficere(pool, nota);
    return (unsigned long)out;
}

/*
 * One side of one rotated pair. vec: the state on (first, second),
 * indexed 2 first + second. A fixing (one entry) fixes both legs. A
 * join (two entries, first = 0 and first = 1) either stays - one index,
 * the second leg equal or opposite to it, the entries' values folded
 * into the first tensor - or is sliced (keep == 0): entry `pick`, both
 * legs fixed. Returns the scalar left over (1 for a kept join).
 */
static long
attach_side (
    int        fe,
    int        fend,
    int        se,
    int        send,
    const int *vec,
    int        keep,
    int        joinno,
    int        pick)
{
    int nz[2], cnt = 0, i;

    for (i = 0; i < 4; i++)
        if (vec[i] != 0) {
            if (cnt == 2) fatal("state with more than two entries");
            nz[cnt++] = i;
        }
    if (cnt == 0) fatal("zero state");
    if (cnt == 1 || !keep) {
        int i0 = nz[cnt == 1 ? 0 : pick];
        att[fe][fend].kind = AT_FIX;
        att[fe][fend].val = i0 >> 1;
        att[se][send].kind = AT_FIX;
        att[se][send].val = i0 & 1;
        return (long)vec[i0];
    }
    if ((nz[0] >> 1) != 0 || (nz[1] >> 1) != 1 || ((nz[0] ^ nz[1]) & 1) != 1)
        fatal("join state is not a matching of the two legs");
    att[fe][fend].kind = AT_JOIN;
    att[fe][fend].join = joinno;
    att[fe][fend].neg = 0;
    att[fe][fend].coef[0] = (long)vec[nz[0]];
    att[fe][fend].coef[1] = (long)vec[nz[1]];
    att[se][send].kind = AT_JOIN;
    att[se][send].join = joinno;
    att[se][send].neg = nz[0] & 1;
    att[se][send].coef[0] = 1;
    att[se][send].coef[1] = 1;
    return 1;
}

/* pair k in basis state b: side 0 = top / left, side 1 = bottom / right */
static long
attach_pair_side (
    const Net *n,
    int        k,
    int        type,
    int        side,
    int        b,
    int        keep,
    int        pick)
{
    int e1 = n->pair_d1[k], e2 = n->pair_d2[k];
    int x_end = n->quad[n->ea[e1]] == Q_TL ? 0 : 1, v_end = 1 - x_end;
    int u_end = n->quad[n->ea[e2]] == Q_TR ? 0 : 1, y_end = 1 - u_end;
    int vec[4];

    if (type == TYPE_ROWS) {
        if (side == 0) {
            apply_ss(rows_basis[b], vec);
            return attach_side(e1, x_end, e2, u_end, vec, keep, 2 * k, pick);
        }
        return attach_side(e2, y_end, e1, v_end, rows_basis[b], keep, 2 * k + 1, pick);
    }
    if (side == 0)
        return attach_side(e1, x_end, e2, y_end, cols_basis[b], keep, 2 * k, pick);
    return attach_side(e2, u_end, e1, v_end, cols_basis[b], keep, 2 * k + 1, pick);
}

static unsigned long
signed_mod (
    unsigned long v,
    long          scal,
    unsigned long p)
{
    if (scal != 1 && scal != -1) fatal("slice scalar is not a sign");
    return scal == 1 ? v : (p - v) % p;
}

/*
 * One configuration, every slice from its own basis tuple. state[k] =
 * PS_REMOVED (plain), PS_KEPT (whole form only) or PS_JOIN (rotated).
 * garg: the G of every shape (halves: rows top, rows bottom, columns
 * left, columns right; whole: rows, columns), from the cost side.
 * Returns the value mod p; multiplications are in mult_count.
 */
static unsigned long
exec_config (
    const Net     *n,
    int            halves,
    const char    *state,
    int            h,
    int            garg[][NSUB],
    unsigned long  p,
    Piscina       *pool)
{
    static int sel[2][MAXT];
    static int pair_of[MAXE], plain_e[MAXE];
    int rpos[LS];
    unsigned long total = 0, inv2 = (p + 1) / 2;
    int r = 0, k, e, t, type;

    for (k = 0; k < n->npair; k++)
        if (state[k] == PS_JOIN) {
            if (r >= LS) fatal("exec_config: too many rotated pairs");
            rpos[r++] = k;
        }
    for (e = 0; e < n->ne; e++) pair_of[e] = -1;
    for (k = 0; k < n->npair; k++)
        pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
    for (type = 0; type < 2; type++) {
        unsigned long ntup = 1UL << (2 * r), code;
        int npe = 0;

        for (t = 0; t < n->nt; t++) {
            sel[0][t] = type == TYPE_ROWS ? quad_top(n->quad[t]) : quad_left(n->quad[t]);
            sel[1][t] = !sel[0][t];
        }
        for (e = 0; e < n->ne; e++) {
            int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
            int crosses = type == TYPE_ROWS ? quad_top(qa) != quad_top(qb)
                                            : quad_left(qa) != quad_left(qb);
            att[e][0].kind = att[e][1].kind = AT_FREE;
            if (pair_of[e] >= 0) {
                if (state[pair_of[e]] == PS_REMOVED) plain_e[npe++] = e;
                else if (state[pair_of[e]] == PS_KEPT && halves)
                    fatal("exec_config: kept pair in the halves form");
            } else if (halves && crosses) {
                plain_e[npe++] = e;
            }
        }
        if (npe > 24) fatal("exec_config: too many plain edges");
        for (code = 0; code < ntup; code++) {
            int b[LS], slpos[LS];
            int d = 0, fm = 0, njoin, i;
            long w;
            unsigned long wmod, slice_sum = 0, pa;

            for (i = 0; i < r; i++) {
                b[i] = (int)((code >> (2 * i)) & 3UL);
                if (b[i] != 0) d++;
                if (is_fixing(type, b[i])) fm |= 1 << rpos[i];
            }
            w = mu_of(type, r, h, d);
            if (w == 0) continue;
            /* rotated pair ends are never free; each side sets its own two */
            for (i = 0; i < r; i++) {
                int e1 = n->pair_d1[rpos[i]], e2 = n->pair_d2[rpos[i]];
                att[e1][0].kind = att[e1][1].kind = AT_FIX;
                att[e2][0].kind = att[e2][1].kind = AT_FIX;
                att[e1][0].val = att[e1][1].val = 0;
                att[e2][0].val = att[e2][1].val = 0;
            }
            njoin = r - popcount_int(fm);
            wmod = (unsigned long)(((w % (long)p) + (long)p) % (long)p);
            for (i = 0; i < njoin; i++) wmod = wmod * inv2 % p;
            for (pa = 0; pa < (1UL << npe); pa++) {
                for (i = 0; i < npe; i++) {
                    int bit = (int)((pa >> i) & 1UL);
                    att[plain_e[i]][0].kind = att[plain_e[i]][1].kind = AT_FIX;
                    att[plain_e[i]][0].val = att[plain_e[i]][1].val = bit;
                }
                if (halves) {
                    i32 sv[2], prod = 0;
                    int side;

                    for (side = 0; side < 2; side++) {
                        int gm = garg[2 * type + side][fm], ns = 0;
                        unsigned long pk, acc = 0;

                        for (i = 0; i < r; i++) {
                            slpos[i] = -1;
                            if (!((fm >> rpos[i]) & 1) && ((gm >> rpos[i]) & 1)) slpos[i] = ns++;
                        }
                        for (pk = 0; pk < (1UL << ns); pk++) {
                            long scal = 1;
                            for (i = 0; i < r; i++)
                                scal *= attach_pair_side(n, rpos[i], type, side, b[i],
                                    !((gm >> rpos[i]) & 1),
                                    slpos[i] >= 0 ? (int)((pk >> slpos[i]) & 1UL) : 0);
                            acc = (acc + signed_mod(run_slice(n, sel[side], p, pool), scal, p)) % p;
                        }
                        sv[side] = (i32)acc;
                    }
                    if (!ring_count.multiplica(&ring_count, &sv[0], &sv[1], pool, &prod))
                        fatal("ring multiply");
                    slice_sum = (slice_sum + (unsigned long)prod) % p;
                } else {
                    int gm = garg[type][fm], ns = 0;
                    unsigned long pk;

                    for (i = 0; i < r; i++) {
                        slpos[i] = -1;
                        if (!((fm >> rpos[i]) & 1) && ((gm >> rpos[i]) & 1)) slpos[i] = ns++;
                    }
                    for (pk = 0; pk < (1UL << (2 * ns)); pk++) {
                        long scal = 1;
                        int side;
                        for (side = 0; side < 2; side++)
                            for (i = 0; i < r; i++)
                                scal *= attach_pair_side(n, rpos[i], type, side, b[i],
                                    !((gm >> rpos[i]) & 1),
                                    slpos[i] >= 0
                                        ? (int)((pk >> (2 * slpos[i] + side)) & 1UL) : 0);
                        slice_sum = (slice_sum
                            + signed_mod(run_slice(n, NIHIL, p, pool), scal, p)) % p;
                    }
                }
            }
            total = (total + wmod * slice_sum % p) % p;
        }
    }
    return total;
}

/* the aggregated cost of the same configuration (C3), and its G's */
static void
cost_config (
    const Tables *t,
    int           halves,
    const char   *state,
    int           h,
    int           mode,
    int           garg[][NSUB],
    Cost         *out)
{
    static Cost val[4][NSUB];
    int km = 0, rm = 0, np = 0, k;

    for (k = 0; k < t->lam; k++) {
        if (state[k] == PS_KEPT) km |= 1 << k;
        else if (state[k] == PS_JOIN) rm |= 1 << k;
        else np++;
    }
    if (halves) {
        if (km != 0) fatal("cost_config: kept pair in the halves form");
        m2_prepare(t, rm, mode, val, garg);
        m2_sum(t, rm, h, val, out);
    } else {
        m2w_prepare(t, km, rm, mode, val, garg);
        m2w_sum(np, rm, h, val, out);
    }
}

/* ---------- T1 checks ---------- */

static int t1_fail = 0;

static void
t1_check (
    int         ok,
    const char *what)
{
    if (!ok) {
        t1_fail++;
        printf("  RED: %s\n", what);
    }
}

/*
 * A2: the closed-form counts against direct enumeration of all 4^lam
 * basis tuples, lam <= 12: per shape and h, and the totals. Then the
 * Delta_s table.
 */
static void
t1_survivors (
    FILE *dump)
{
    static unsigned long tally[2][1 << 12][13];
    static const double plan_delta[5][2] = {
        { 2, 1.19 }, { 4, 1.68 }, { 6, 2.27 }, { 10, 3.35 }, { 32, 8.59 }
    };
    int lam, h, type, fm, d, j, i;
    long shapes = 0, totals = 0, bad_shape = 0, bad_total = 0;

    printf("\n=== A2: survivors and shape counts, lambda 1..12 (4^lambda tuples enumerated) ===\n");
    for (lam = 1; lam <= 12; lam++) {
        unsigned long code, ntup = 1UL << (2 * lam);

        memset(tally, 0, sizeof(tally));
        for (code = 0; code < ntup; code++) {
            int fr = 0, fc = 0;
            d = 0;
            for (j = 0; j < lam; j++) {
                int b = (int)((code >> (2 * j)) & 3UL);
                if (b != 0) d++;
                if (is_fixing(TYPE_ROWS, b)) fr |= 1 << j;
                if (is_fixing(TYPE_COLS, b)) fc |= 1 << j;
            }
            tally[0][fr][d]++;
            tally[1][fc][d]++;
        }
        for (h = -1; h <= lam; h++)
            for (type = 0; type < 2; type++) {
                unsigned long total = 0;
                double closed = surv_total(type, lam, h);
                for (fm = 0; fm < (1 << lam); fm++) {
                    unsigned long cnt = 0;
                    for (d = 0; d <= lam; d++)
                        if (mu_of(type, lam, h, d) != 0) cnt += tally[type][fm][d];
                    shapes++;
                    if (cnt != shape_count(type, lam, h, popcount_int(fm))) bad_shape++;
                    total += cnt;
                }
                totals++;
                if ((double)total != closed) bad_total++;
                if (dump != NIHIL && lam <= 6 && type == 1)
                    fprintf(dump, "SURV %d %d %.0f %lu\n", lam, h,
                            surv_total(TYPE_ROWS, lam, h), total);
            }
    }
    printf("shape counts compared: %ld, mismatches %ld; totals compared: %ld, mismatches %ld\n",
           shapes, bad_shape, totals, bad_total);
    t1_check(bad_shape == 0, "A2 per-shape counts differ from enumeration");
    t1_check(bad_total == 0, "A2 survivor totals differ from enumeration");
    printf("lambda  best h  N_min = min_h(N_rows + N_cols)   4^lambda        Delta_s (bits)\n");
    for (lam = 1; lam <= MAXP; lam++) {
        int bh = 0;
        double nmin;
        if (lam > 12 && lam != 14 && lam != 16 && lam != 24 && lam != 32) continue;
        nmin = surv_min(lam, &bh);
        printf("%4d    %4d    %24.0f   %-14.6g  %6.2f\n", lam, bh, nmin,
               pow(4.0, (double)lam), delta_s(lam));
    }
    for (i = 0; i < 5; i++) {
        double got = delta_s((int)plan_delta[i][0]);
        t1_check(fabs(got - plan_delta[i][1]) < 0.006, "Delta_s differs from the plan's table");
    }
    for (lam = 1; lam <= LS; lam++)
        t1_check((double)surv_min_exact(lam) == surv_min(lam, NIHIL),
                 "N_min: per-shape sum differs from the total formula");
}

/* ---------- DP checks ---------- */

static unsigned long seq_best;
static unsigned long seq_keys[4096];
static int seq_nkeys;

/* every merge sequence; records the cheapest and the tree (its clusters) */
static void
seq_rec (
    const unsigned long *open,
    const int           *leaves,
    int                  cnt,
    unsigned long        acc,
    const int           *clusters,
    int                  ncl)
{
    int i, j, k;

    if (cnt == 1) {
        int sorted[8];
        unsigned long key = 0;
        if (acc < seq_best) seq_best = acc;
        for (i = 0; i < ncl - 1; i++) sorted[i] = clusters[i];
        for (i = 1; i < ncl - 1; i++)
            for (j = i; j > 0 && sorted[j - 1] > sorted[j]; j--) {
                k = sorted[j]; sorted[j] = sorted[j - 1]; sorted[j - 1] = k;
            }
        for (i = 0; i < ncl - 1; i++) key = (key << 6) | (unsigned long)sorted[i];
        if (seq_nkeys >= 4096) fatal("seq_rec: too many sequences");
        seq_keys[seq_nkeys++] = key;
        return;
    }
    for (i = 0; i < cnt; i++)
        for (j = i + 1; j < cnt; j++) {
            unsigned long no[8], w;
            int nl[8], ncs[8];
            int c = 0, m = 0;

            for (w = open[i] | open[j]; w != 0; w &= w - 1) c++;
            for (k = 0; k < cnt; k++)
                if (k != i && k != j) {
                    no[m] = open[k];
                    nl[m++] = leaves[k];
                }
            no[m] = open[i] ^ open[j];
            nl[m++] = leaves[i] | leaves[j];
            for (k = 0; k < ncl; k++) ncs[k] = clusters[k];
            ncs[ncl] = leaves[i] | leaves[j];
            seq_rec(no, nl, m, acc + (1UL << c), ncs, ncl + 1);
        }
}

static int
cmp_ul (
    const void *a,
    const void *b)
{
    unsigned long x = *(const unsigned long *)a, y = *(const unsigned long *)b;

    return x < y ? -1 : x > y;
}

/* cell number idx of the registered grid, in run_search's order */
static int
cell_at (
    int   idx,
    Cell *cl)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    int q, lam, a, b, pi, c, rep, at = 0;

    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++)
            for (a = 0; a < 4; a++)
                for (b = 0; b < 4; b++) {
                    if (a == 0 && b == 0) continue;
                    for (pi = 0; pi < (q == 3 ? 2 : 1); pi++)
                        for (c = 0; c < 2; c++)
                            for (rep = 0; rep < 6; rep++) {
                                if (at++ != idx) continue;
                                cl->q = q;
                                cl->lam = lam;
                                cl->stb = bundle[a];
                                cl->slr = bundle[b];
                                cl->p_half = pi;
                                cl->c = c;
                                cl->rep = rep;
                                return 1;
                            }
                }
    return 0;
}

static void
cell_tuple (
    const Cell *cl,
    int        *tup)
{
    tup[0] = FAM_SEARCH;
    tup[1] = cl->q;
    tup[2] = cl->lam;
    tup[3] = cl->stb;
    tup[4] = cl->slr;
    tup[5] = cl->p_half;
    tup[6] = cl->c;
    tup[7] = cl->rep;
}

static void
t1_dp (
    Piscina *pool)
{
    static Net net;
    static const int trees[7] = { 0, 0, 1, 3, 15, 105, 945 };
    int nt, rep, i, compared = 0, bad = 0, bad_trees = 0;
    int idx, below = 0, above = 0;
    double gain_max = 0.0;
    Cell cl;

    printf("\n=== DP checks (Method 3) ===\n");
    for (nt = 3; nt <= 6; nt++)
        for (rep = 0; rep < 100; rep++) {
            unsigned long open[8], dpv;
            int leaves[8], clusters[8], tup[3], ne, e, uniq = 0;
            Sors s;

            memset(clusters, 0, sizeof(clusters));

            tup[0] = FAM_DPCHECK;
            tup[1] = nt;
            tup[2] = rep;
            s = tuple_stream(tup, 3, 1);
            net_clear(&net);
            for (i = 0; i < nt; i++) add_tensor(&net, Q_TL);
            ne = nt - 1 + draw(&s, 2 * nt + 1);
            for (e = 0; e < ne; e++) {
                int a = draw(&s, nt), b = draw(&s, nt - 1);
                if (b >= a) b++;
                add_edge(&net, a, b);
            }
            for (i = 0; i < nt; i++) {
                open[i] = 0;
                leaves[i] = 1 << i;
            }
            for (e = 0; e < net.ne; e++) {
                open[net.ea[e]] |= 1UL << e;
                open[net.eb[e]] |= 1UL << e;
            }
            seq_best = ~0UL;
            seq_nkeys = 0;
            seq_rec(open, leaves, nt, 0UL, clusters, 0);
            qsort(seq_keys, (size_t)seq_nkeys, sizeof(seq_keys[0]), cmp_ul);
            for (i = 0; i < seq_nkeys; i++)
                if (i == 0 || seq_keys[i] != seq_keys[i - 1]) uniq++;
            if (uniq != trees[nt]) bad_trees++;
            dpv = dp_cost(&net, NIHIL);
            compared++;
            if (dpv != seq_best) bad++;
        }
    printf("DP against every pairwise tree, 3..6 tensors (3, 15, 105, 945 trees): "
           "%d networks, mismatches %d, wrong tree counts %d\n", compared, bad, bad_trees);
    t1_check(bad == 0, "DP differs from brute force over all trees");
    t1_check(bad_trees == 0, "tree enumeration did not visit (2n - 3)!! trees");

    for (idx = 0; cell_at(idx, &cl); idx++) {
        int tup[8];
        Sors s;
        Cost m0, opt;

        cell_tuple(&cl, tup);
        s = structure_stream(tup, 8);
        gen_search(&net, &cl, &s);
        whole_cost(&net, CONATUS_M0, (unsigned long)SEMEN_BASE, 0, pool, &m0);
        cost_from_ul(&opt, dp_cost(&net, NIHIL));
        i = cost_cmp(&opt, &m0);
        if (i > 0) above++;
        if (i < 0) {
            double g = cost_log2(&m0) - cost_log2(&opt);
            below++;
            if (g > gain_max) gain_max = g;
        }
        piscina_vacare(pool);
    }
    printf("DP <= OPTIMUS (M0, conatus %d) on the %d search networks: DP above on %d, "
           "equal on %d, below on %d (largest gap %.2f bits)\n",
           CONATUS_M0, idx, above, idx - above - below, below, gain_max);
    t1_check(idx == 3600, "search grid is not 3,600 networks");
    t1_check(above == 0, "DP above OPTIMUS on a search network");
}

/* ---------- gadgets: A1, P1, P2 and the oracle dump ---------- */

/*
 * kind 1: 2x2, only the lambda pairs. kind 2: 2x2 with one side edge of
 * each kind. kind 3: two tensors per quadrant, one side edge of each
 * kind, one unpaired TL-BR diagonal. kind 4: three tensors per
 * quadrant (12 tensors). The pairing is a seeded shuffle.
 */
static void
gen_gadget (
    Net  *n,
    int   kind,
    int   lam,
    Sors *s)
{
    Cell cl;
    int perm[MAXP];
    int k, d2;

    cl.q = kind == 3 ? 2 : kind == 4 ? 3 : 1;
    cl.lam = lam;
    cl.stb = kind == 1 ? 0 : 1;
    cl.slr = kind == 1 ? 0 : 1;
    cl.p_half = kind == 4;
    cl.c = 0;
    cl.rep = 0;
    gen_search(n, &cl, s);
    if (kind == 3) add_edge(n, Q_TL * cl.q + draw(s, cl.q), Q_BR * cl.q + draw(s, cl.q));
    shuffle(s, perm, lam);
    d2 = n->pair_d2[0];
    for (k = 0; k < lam; k++) n->pair_d2[k] = d2 + perm[k];
}

static void
dump_cost (
    FILE       *dump,
    const char *key,
    int         h,
    int         with_h,
    const Cost *c)
{
    unsigned long w;

    if (dump == NIHIL) return;
    if (!cost_word(c, &w)) fatal("oracle dump: cost above one word");
    if (with_h) fprintf(dump, "EXPECT %s %d %lu\n", key, h, w);
    else fprintf(dump, "EXPECT %s %lu\n", key, w);
}

/* one oracle block (C6): the network, its pairing, the DP costs */
static void
dump_block (
    FILE                *dump,
    const char          *stem,
    int                  a,
    int                  b,
    int                  c,
    const Net           *net,
    int                  with_values,
    const unsigned long *brute,
    const Tables        *tab,
    const Eval          *ev)
{
    static Cost val[4][NSUB];
    static int garg[4][NSUB];
    int lam = net->npair, e, t, k, h;
    unsigned long i;
    Cost cst;

    if (dump == NIHIL) return;
    fprintf(dump, "NET %s%d_l%d_s%d\nT %d\nQ", stem, a, b, c, net->nt);
    for (t = 0; t < net->nt; t++) fprintf(dump, " %d", net->quad[t]);
    fprintf(dump, "\nE %d\n", net->ne);
    for (e = 0; e < net->ne; e++) fprintf(dump, "%d %d\n", net->ea[e], net->eb[e]);
    fprintf(dump, "PAIRS %d\n", lam);
    for (k = 0; k < lam; k++) fprintf(dump, "%d %d\n", net->pair_d1[k], net->pair_d2[k]);
    if (with_values) {
        for (t = 0; t < net->nt; t++) {
            fprintf(dump, "V %d %lu", t, 1UL << gdeg[t]);
            for (i = 0; i < (1UL << gdeg[t]); i++) fprintf(dump, " %u", gvals[t][i]);
            fprintf(dump, "\n");
        }
        fprintf(dump, "EXPECT BRUTE %lu %lu\n", PRIME_A, brute[0]);
        fprintf(dump, "EXPECT BRUTE %lu %lu\n", PRIME_B, brute[1]);
    }
    dump_cost(dump, "M0OPT", 0, 0, &ev->m0opt);
    dump_cost(dump, "M1", 0, 0, &ev->m1);
    dump_cost(dump, "M1W", 0, 0, &ev->m1w);
    dump_cost(dump, "M2", 0, 0, &ev->m2);
    dump_cost(dump, "M2W", 0, 0, &ev->m2w);
    m2_prepare(tab, (1 << lam) - 1, MODE_BEST, val, garg);
    for (h = -1; h <= lam; h++) {
        m2_sum(tab, (1 << lam) - 1, h, val, &cst);
        dump_cost(dump, "M2ALL", h, 1, &cst);
    }
    m2w_prepare(tab, 0, (1 << lam) - 1, MODE_BEST, val, garg);
    for (h = -1; h <= lam; h++) {
        m2w_sum(0, (1 << lam) - 1, h, val, &cst);
        dump_cost(dump, "M2WALL", h, 1, &cst);
    }
    fprintf(dump, "END\n");
}

/*
 * The search path itself (every registered pairing of a network, the
 * minimum over them) on fixtures: search-style networks from the gadget
 * stream. Each pairing's costs go to the oracle as its own block; here
 * the minimum search_eval returns must equal the minimum over
 * single-pairing evaluations done one at a time.
 */
static void
t1_search_fixtures (
    Piscina *pool,
    FILE    *dump)
{
    static const int spec[6][5] = {     /* q, lambda, stb, slr, c */
        { 2, 3, 1, 1, 0 }, { 2, 2, 2, 1, 1 }, { 1, 4, 1, 1, 0 },
        { 1, 5, 1, 0, 0 }, { 3, 2, 1, 1, 0 }, { 2, 3, 2, 2, 1 }
    };
    static Net net, one;
    static Tables tab;
    static int perms[24][LS];
    int fi, bad_min = 0, bad_floor = 0, total_pairings = 0;

    printf("\n=== Search path on fixtures (every registered pairing; per-pairing blocks to the oracle) ===\n");
    for (fi = 0; fi < 6; fi++) {
        Cell cl;
        int tup[4], bad = 0, np, i, k, d2;
        Sors s, ps, ps2;
        Eval ev, ref, cur;

        cl.q = spec[fi][0];
        cl.lam = spec[fi][1];
        cl.stb = spec[fi][2];
        cl.slr = spec[fi][3];
        cl.p_half = cl.q == 3;
        cl.c = spec[fi][4];
        cl.rep = 0;
        tup[0] = FAM_GADGET;
        tup[1] = 5;
        tup[2] = fi;
        tup[3] = 0;
        s = tuple_stream(tup, 4, 1);
        ps = tuple_stream(tup, 4, 3);
        ps2 = ps;
        gen_search(&net, &cl, &s);
        check_net(&net);
        np = search_eval(&net, &ps, pool, &ev, &bad, dump, fi);
        if (bad) bad_floor++;
        /* the same pairings one at a time */
        if (registered_pairings(cl.lam, &ps2, perms) != np) fatal("fixtures: pairing count");
        d2 = net.pair_d2[0];
        for (i = 0; i < np; i++) {
            one = net;
            for (k = 0; k < cl.lam; k++) one.pair_d2[k] = d2 + perms[i][k];
            build_tables(&one, cost_dp, pool, &tab);
            eval_tables(&tab, &cur);
            if (i == 0) {
                ref = cur;
            } else {
                if (cost_cmp(&cur.m2, &ref.m2) < 0) ref.m2 = cur.m2;
                if (cost_cmp(&cur.m2w, &ref.m2w) < 0) ref.m2w = cur.m2w;
            }
        }
        if (cost_cmp(&ref.m2, &ev.m2) != 0 || cost_cmp(&ref.m2w, &ev.m2w) != 0) bad_min++;
        total_pairings += np;
        printf("f%d  q%d lam%d tb%d lr%d c%d  T %2d E %2d  pairings %2d | M0opt %6.2f M1 %6.2f "
               "M1w %6.2f  min M2 %6.2f  min M2w %6.2f | checks %s\n",
               fi, cl.q, cl.lam, cl.stb, cl.slr, cl.c, net.nt, net.ne, np,
               cost_log2(&ev.m0opt), cost_log2(&ev.m1), cost_log2(&ev.m1w),
               cost_log2(&ev.m2), cost_log2(&ev.m2w), bad ? "RED" : "ok");
        piscina_vacare(pool);
    }
    printf("fixtures 6, pairings %d; minimum over pairings wrong on %d; floor / join checks red on %d\n",
           total_pairings, bad_min, bad_floor);
    t1_check(bad_min == 0, "search_eval's minimum over pairings differs from single-pairing runs");
    t1_check(bad_floor == 0, "A3 / A3b / containment / joins fail on a search fixture");
}

static long g_p1 = 0, g_p2 = 0, g_p1_bad = 0, g_p2_bad = 0;

/* one configuration at every h and the given join mode: P1 and P2 */
static void
gadget_config (
    const Net           *n,
    const Tables        *tab,
    int                  halves,
    const char          *state,
    int                  mode,
    const unsigned long *brute,
    Piscina             *pool,
    Piscina             *ring_pool)
{
    static int garg[4][NSUB];
    int r = 0, k, h, ip;

    for (k = 0; k < n->npair; k++) if (state[k] == PS_JOIN) r++;
    for (h = -1; h <= r; h++) {
        Cost c;
        unsigned long w;

        cost_config(tab, halves, state, h, mode, garg, &c);
        for (ip = 0; ip < (mode == MODE_BEST ? 2 : 1); ip++) {
            unsigned long p = ip == 0 ? PRIME_A : PRIME_B, v;

            ring_set(p, ring_pool);
            mult_count = 0;
            v = exec_config(n, halves, state, h, garg, p, pool);
            g_p1++;
            if (v != brute[ip]) g_p1_bad++;
            g_p2++;
            if (!cost_word(&c, &w) || w != mult_count) g_p2_bad++;
        }
    }
}

static void
t1_gadgets (
    Piscina *pool,
    Piscina *ring_pool,
    FILE    *dump)
{
    static const int kinds[10][2] = {
        { 1, 1 }, { 1, 2 }, { 1, 3 }, { 1, 4 }, { 2, 1 }, { 2, 2 }, { 2, 3 },
        { 3, 2 }, { 3, 3 }, { 4, 2 }
    };
    static Net net;
    static Tables tab_o, tab_d;
    int gi, seed;

    printf("\n=== Gadgets: A1 / P1 (values), P2 (counted multiplications), DP costs ===\n");
    printf("P1: sliced value == brute force mod %lu and mod %lu, every h; "
           "P2: counting ring == aggregated cost (OPTIMUS orders)\n", PRIME_A, PRIME_B);
    for (gi = 0; gi < 10; gi++)
        for (seed = 0; seed < 2; seed++) {
            int kind = kinds[gi][0], lam = kinds[gi][1];
            int tup[4], k, mode, bad;
            unsigned long brute[2];
            long p1_before = g_p1, p2_before = g_p2, b1 = g_p1_bad, b2 = g_p2_bad;
            unsigned long runs_before = runs_count;
            char state[LS];
            Sors s, vs;
            Eval ev;
            clock_t t0 = clock();

            tup[0] = FAM_GADGET;
            tup[1] = kind;
            tup[2] = lam;
            tup[3] = seed;
            s = tuple_stream(tup, 4, 1);
            vs = tuple_stream(tup, 4, 2);
            gen_gadget(&net, kind, lam, &s);
            count_diagonals(&net);
            check_net(&net);
            instance_values(&net, &vs);
            brute[0] = brute_value(&net, PRIME_A);
            brute[1] = brute_value(&net, PRIME_B);
            build_tables(&net, cost_optimus, pool, &tab_o);
            build_tables(&net, cost_dp, pool, &tab_d);
            for (mode = MODE_BEST; mode <= MODE_SLICE; mode++) {
                if (mode == MODE_SLICE && lam > 3) continue;
                /* halves: every pair rotated; then pair 0 plain */
                for (k = 0; k < lam; k++) state[k] = PS_JOIN;
                gadget_config(&net, &tab_o, 1, state, mode, brute, pool, ring_pool);
                gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                if (lam >= 2) {
                    state[0] = PS_REMOVED;
                    gadget_config(&net, &tab_o, 1, state, mode, brute, pool, ring_pool);
                    gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                    state[0] = PS_KEPT;
                    gadget_config(&net, &tab_o, 0, state, mode, brute, pool, ring_pool);
                }
            }
            /* plain slicing and the unsliced tree as configurations */
            for (k = 0; k < lam; k++) state[k] = PS_REMOVED;
            gadget_config(&net, &tab_o, 1, state, MODE_BEST, brute, pool, ring_pool);
            gadget_config(&net, &tab_o, 0, state, MODE_BEST, brute, pool, ring_pool);
            for (k = 0; k < lam; k++) state[k] = PS_KEPT;
            gadget_config(&net, &tab_o, 0, state, MODE_BEST, brute, pool, ring_pool);

            eval_tables(&tab_d, &ev);
            bad = floor_checks(&ev, lam, 1);
            printf("g%d_l%d_s%d   T %2d E %2d lam %d unpaired %d | brute %10lu %10lu | "
                   "P1 %4ld (red %ld)  P2 %4ld (red %ld)  runs %7lu | DP: M0opt %6.2f "
                   "M1 %6.2f M1w %6.2f M2 %6.2f M2w %6.2f | floor checks %s",
                   kind, lam, seed, net.nt, net.ne, lam, net.n_d1 + net.n_d2 - 2 * lam,
                   brute[0], brute[1], g_p1 - p1_before, g_p1_bad - b1,
                   g_p2 - p2_before, g_p2_bad - b2, runs_count - runs_before,
                   cost_log2(&ev.m0opt), cost_log2(&ev.m1), cost_log2(&ev.m1w),
                   cost_log2(&ev.m2), cost_log2(&ev.m2w), bad ? "RED" : "ok");
            if (show_times) printf("  [%.1f s]", seconds_since(t0));
            printf("\n");
            t1_check(bad == 0, "A3 / A3b / containment / joins fail on a gadget");
            dump_block(dump, "g", kind, lam, seed, &net, 1, brute, &tab_d, &ev);
            instance_free(&net);
            piscina_vacare(pool);
        }
    printf("P1 checks %ld, red %ld; P2 checks %ld, red %ld; slice networks executed %lu; "
           "entries prepared %lu (not multiplications)\n",
           g_p1, g_p1_bad, g_p2, g_p2_bad, runs_count, prepared_count);
    t1_check(g_p1_bad == 0, "P1 / A1: a sliced value differs from brute force");
    t1_check(g_p2_bad == 0, "P2: counted multiplications differ from the aggregated cost");
}

/* ---------- grid timing on shadow networks (C5) ---------- */

static void
t1_timing (
    Piscina *pool)
{
    static Net net;
    static const int bund[2][2] = { { 4, 4 }, { 0, 1 } };
    double total = 0.0;
    int q, lam, v, bad_any = 0;

    printf("\n=== Grid timing on shadow networks (rep = 6; seconds and checks only) ===\n");
    printf("q lam  pairings  seconds per network (2 shadow cells)  grid networks  estimate (s)\n");
    for (q = 1; q <= 3; q++)
        for (lam = 2; lam <= 6; lam++) {
            double sec[2];
            int np = 0, count = 15 * (q == 3 ? 2 : 1) * 2 * 6;

            for (v = 0; v < 2; v++) {
                Cell cl;
                int tup[8], bad = 0;
                Sors s, ps;
                Eval ev;
                clock_t t0 = clock();

                cl.q = q;
                cl.lam = lam;
                cl.stb = bund[v][0];
                cl.slr = bund[v][1];
                cl.p_half = q == 3 ? 1 - v : 0;
                cl.c = v;
                cl.rep = 6;
                cell_tuple(&cl, tup);
                s = tuple_stream(tup, 8, 1);
                ps = tuple_stream(tup, 8, 3);
                gen_search(&net, &cl, &s);
                check_net(&net);
                np = search_eval(&net, &ps, pool, &ev, &bad, NIHIL, 0);
                sec[v] = seconds_since(t0);
                if (bad) {
                    bad_any = 1;
                    printf("  RED: shadow q%d lam%d tb%d lr%d p%d c%d: check mask %d\n",
                           q, lam, cl.stb, cl.slr, cl.p_half, cl.c, bad);
                }
                piscina_vacare(pool);
            }
            total += 0.5 * (sec[0] + sec[1]) * (double)count;
            printf("%d  %d   %6d    %8.3f %8.3f                      %6d      %10.1f\n",
                   q, lam, np, sec[0], sec[1], count,
                   0.5 * (sec[0] + sec[1]) * (double)count);
        }
    printf("estimated registered grid (3,600 networks): %.0f s = %.2f h (budget 4 h); "
           "A3 / A3b / containment / joins on the 30 shadow networks: %s\n",
           total, total / 3600.0, bad_any ? "RED" : "ok");
    t1_check(!bad_any, "A3 / A3b / containment / joins fail on a shadow network");
}

static void
run_t1 (
    Piscina *pool)
{
    Piscina *ring_pool = piscina_generare_dynamicum("d137-anuli", (memoriae_index)1 << 16);
    const char *path = getenv("D137_ORACULUM");
    const char *sub = getenv("D137_T1");
    FILE *dump = NIHIL;

    if (path != NIHIL) {
        dump = fopen(path, "w");
        if (dump == NIHIL) fatal("cannot open the oracle dump");
    }
    init_counts();
    if (sub == NIHIL || strcmp(sub, "a2") == 0) t1_survivors(dump);
    if (sub == NIHIL || strcmp(sub, "dp") == 0) t1_dp(pool);
    if (sub == NIHIL || strcmp(sub, "gadgets") == 0) t1_gadgets(pool, ring_pool, dump);
    if (sub == NIHIL || strcmp(sub, "fixtures") == 0) t1_search_fixtures(pool, dump);
    if (sub == NIHIL || strcmp(sub, "timing") == 0) t1_timing(pool);
    if (dump != NIHIL) fclose(dump);
    printf("\nT1: %s (%d red)\n", t1_fail == 0 ? "ALL GREEN" : "RED", t1_fail);
    piscina_destruere(ring_pool);
    if (t1_fail != 0) exit(1);
}

/* ====================================================================
 * T2: the positive-control search (plan.md "T2 conventions", C7-C11)
 * ==================================================================== */

#define GRID 3600
#define NBIN 6

typedef struct {
    int have, np, bad;
    unsigned long m0opt, m1, m1w, m2, m2w, m2wnk;
    int p2, rm2, h2;            /* where min M2 sits */
    int pw, codew, hw;          /* where min M2w sits */
} Rec;

typedef struct {
    int nets, wins, wins_halves, p6, bad, lit, litw;
    long pairings;
    double max_margin, sum_margin, max_lit, max_litw, sum_m1, sum_m1w;
    int hist[NBIN];
} Tally;

static Rec t2_rec[GRID];

static unsigned long
t2_word (
    const Cost *c)
{
    unsigned long w;

    if (!cost_word(c, &w)) fatal("T2: a cost above one word");
    return w;
}

static double
lg (
    unsigned long v)
{
    return log2((double)v);
}

/* the registered network idx and its pairing stream */
static void
t2_network (
    int   idx,
    Cell *cl,
    Net  *net,
    Sors *ps)
{
    int tup[8];
    Sors s;

    if (!cell_at(idx, cl)) fatal("T2: no such network");
    cell_tuple(cl, tup);
    s = structure_stream(tup, 8);
    *ps = tuple_stream(tup, 8, 3);
    gen_search(net, cl, &s);
    count_diagonals(net);
    check_net(net);
}

static void
t2_compute (
    int      idx,
    Piscina *pool,
    Rec     *r)
{
    static Net net;
    Cell cl;
    Sors ps;
    Eval ev;
    int bad = 0;

    t2_network(idx, &cl, &net, &ps);
    r->np = search_eval(&net, &ps, pool, &ev, &bad, NIHIL, 0);
    r->bad = bad;
    r->m0opt = t2_word(&ev.m0opt);
    r->m1 = t2_word(&ev.m1);
    r->m1w = t2_word(&ev.m1w);
    r->m2 = t2_word(&ev.m2);
    r->m2w = t2_word(&ev.m2w);
    r->m2wnk = t2_word(&ev.m2w_nokept);
    r->p2 = ev.a2_pair;
    r->rm2 = ev.a2_rm;
    r->h2 = ev.a2_h;
    r->pw = ev.aw_pair;
    r->codew = ev.aw_code;
    r->hw = ev.aw_h;
    r->have = 1;
    piscina_vacare(pool);
}

static void
t2_write (
    FILE      *f,
    int        idx,
    const Rec *r)
{
    fprintf(f, "R %d %d %d %lu %lu %lu %lu %lu %lu %d %d %d %d %d %d\n",
            idx, r->np, r->bad, r->m0opt, r->m1, r->m1w, r->m2, r->m2w, r->m2wnk,
            r->p2, r->rm2, r->h2, r->pw, r->codew, r->hw);
    fflush(f);
}

static void
t2_read (
    const char *path)
{
    FILE *f = fopen(path, "r");
    Rec r;
    int idx, got;

    if (f == NIHIL) fatal("T2: cannot open the records");
    for (;;) {
        got = fscanf(f, " R %d %d %d %lu %lu %lu %lu %lu %lu %d %d %d %d %d %d",
                     &idx, &r.np, &r.bad, &r.m0opt, &r.m1, &r.m1w, &r.m2, &r.m2w, &r.m2wnk,
                     &r.p2, &r.rm2, &r.h2, &r.pw, &r.codew, &r.hw);
        if (got == EOF) break;
        if (got != 15) fatal("T2: malformed record");
        if (idx < 0 || idx >= GRID) fatal("T2: record index out of the grid");
        if (t2_rec[idx].have) fatal("T2: a network has two records");
        r.have = 1;
        t2_rec[idx] = r;
    }
    fclose(f);
}

static unsigned long
t2_min (
    const Rec *r)
{
    return r->m2 < r->m2w ? r->m2 : r->m2w;
}

static double
t2_margin (
    const Rec *r)
{
    unsigned long mn = t2_min(r);

    return mn == r->m0opt ? 0.0 : lg(r->m0opt) - lg(mn);
}

static int
t2_bin (
    const Rec *r)
{
    double m = t2_margin(r);

    if (t2_min(r) >= r->m0opt) return 0;
    if (m <= 0.1) return 1;
    if (m <= 0.25) return 2;
    if (m <= 0.5) return 3;
    if (m < 1.0) return 4;
    return 5;
}

/* P6 / POSITIVE on the exact integers */
static int
t2_positive (
    const Rec *r)
{
    unsigned long base = r->m0opt;

    if (r->m1 < base) base = r->m1;
    if (r->m1w < base) base = r->m1w;
    return 2UL * t2_min(r) <= base;
}

static void
tally_add (
    Tally     *t,
    const Rec *r)
{
    double m = t2_margin(r);

    t->nets++;
    t->pairings += r->np;
    if (r->bad) t->bad++;
    if (t2_min(r) < r->m0opt) t->wins++;
    if (r->m2 < r->m0opt) t->wins_halves++;
    if (t2_positive(r)) t->p6++;
    t->hist[t2_bin(r)]++;
    t->sum_margin += m;
    if (m > t->max_margin) t->max_margin = m;
    if (r->m2 < r->m1) {
        double g = lg(r->m1) - lg(r->m2);
        t->lit++;
        if (g > t->max_lit) t->max_lit = g;
    }
    if (r->m2wnk < r->m1w) {
        double g = lg(r->m1w) - lg(r->m2wnk);
        t->litw++;
        if (g > t->max_litw) t->max_litw = g;
    }
    t->sum_m1 += lg(r->m1) - lg(r->m0opt);
    t->sum_m1w += lg(r->m1w) - lg(r->m0opt);
}

static void
tally_head (
    const char *label)
{
    printf("%-12s  nets  wins  M2<M0opt | margin: =0  <=.1 <=.25  <=.5   <1  >=1 |   max   mean "
           "| P6 hits | checks red\n", label);
}

static void
tally_line (
    const Tally *t)
{
    printf(" %5d %5d  %8d |         %4d %5d %5d %5d %4d %4d | %5.3f %6.4f | %7d | %10d\n",
           t->nets, t->wins, t->wins_halves, t->hist[0], t->hist[1], t->hist[2],
           t->hist[3], t->hist[4], t->hist[5], t->max_margin,
           t->nets ? t->sum_margin / t->nets : 0.0, t->p6, t->bad);
}

/* assignment code -> K / P / R per pair */
static void
t2_assign (
    int   code,
    int   lam,
    char *out)
{
    int k;

    for (k = 0; k < lam; k++) {
        int dg = code % 3;
        out[k] = dg == PS_KEPT ? 'K' : dg == PS_JOIN ? 'R' : 'P';
        code /= 3;
    }
    out[lam] = '\0';
}

/*
 * One oracle block: network idx at registered pairing pi, costs
 * recomputed here. When pi is where a record's minimum sits, the
 * recomputed value must be the recorded one.
 */
static void
t2_dump (
    FILE       *dump,
    const char *stem,
    int         idx,
    int         pi,
    Piscina    *pool)
{
    static Net net;
    static Tables tab;
    static int perms[24][LS];
    const Rec *r = &t2_rec[idx];
    Cell cl;
    Sors ps;
    Eval ev;
    int np, k, d2;

    t2_network(idx, &cl, &net, &ps);
    np = registered_pairings(cl.lam, &ps, perms);
    if (pi < 0 || pi >= np || np != r->np) fatal("T2 dump: pairing");
    d2 = net.pair_d2[0];
    for (k = 0; k < cl.lam; k++) net.pair_d2[k] = d2 + perms[pi][k];
    check_pairs(&net);
    build_tables(&net, cost_dp, pool, &tab);
    eval_tables(&tab, &ev);
    if (t2_word(&ev.m0opt) != r->m0opt || t2_word(&ev.m1) != r->m1
        || t2_word(&ev.m1w) != r->m1w)
        fatal("T2 dump: M0opt, M1 or M1w differs from the record");
    if (pi == r->pw && t2_word(&ev.m2w) != r->m2w) fatal("T2 dump: M2w differs from the record");
    if (pi == r->p2 && t2_word(&ev.m2) != r->m2) fatal("T2 dump: M2 differs from the record");
    if (t2_word(&ev.m2w) < r->m2w || t2_word(&ev.m2) < r->m2)
        fatal("T2 dump: a pairing below the recorded minimum");
    dump_block(dump, stem, idx, cl.lam, pi, &net, 0, NIHIL, &tab, &ev);
    piscina_vacare(pool);
}

static void
t2_report (
    Piscina *pool,
    FILE    *dump)
{
    static const int bundle[4] = { 0, 1, 2, 4 };
    static Tally by_ql[NUM_Q][NUM_LAM], by_b[5][5], by_c[2], by_p[2], by_qc[NUM_Q][2], all;
    static int by_rp[LS + 1][LS + 1];   /* M2w winners: rotated, plain */
    static int by_h[LS + 2];
    static Net net;
    static int perms[24][LS];
    char as[LS + 1];
    int idx, q, lam, a, b, i, k, wins = 0, positives = 0, red = 0, dumped_w = 0, dumped_s = 0;
    int via_w = 0, via_h = 0, both = 0;
    Cell cl;
    Sors ps;

    memset(by_ql, 0, sizeof(by_ql));
    memset(by_b, 0, sizeof(by_b));
    memset(by_c, 0, sizeof(by_c));
    memset(by_p, 0, sizeof(by_p));
    memset(by_qc, 0, sizeof(by_qc));
    memset(&all, 0, sizeof(all));
    memset(by_rp, 0, sizeof(by_rp));
    memset(by_h, 0, sizeof(by_h));
    for (idx = 0; idx < GRID; idx++) {
        const Rec *r = &t2_rec[idx];

        if (!r->have) fatal("T2: a network has no record");
        if (!cell_at(idx, &cl)) fatal("T2: grid");
        tally_add(&all, r);
        tally_add(&by_ql[cl.q - 1][cl.lam - 2], r);
        tally_add(&by_b[cl.stb][cl.slr], r);
        tally_add(&by_c[cl.c], r);
        tally_add(&by_qc[cl.q - 1][cl.c], r);
        if (cl.q == 3) tally_add(&by_p[cl.p_half], r);
    }

    printf("\n=== P3: A3, A3b, containment, joins on every network (DP trees) ===\n");
    for (idx = 0; idx < GRID; idx++)
        if (t2_rec[idx].bad) {
            red++;
            printf("  RED: network %d check mask %d\n", idx, t2_rec[idx].bad);
        }
    printf("networks %d, pairings evaluated %ld, check failures %d: P3 %s\n",
           all.nets, all.pairings, red, red == 0 ? "holds" : "FAILS");

    printf("\n=== P7: margin = log2 M0opt - log2 min(M2, M2w), by q and lambda ===\n");
    printf("(wins = min(M2, M2w) < M0opt exactly; M2<M0opt = the halves form alone wins; "
           "cap = Delta_s(lambda))\n");
    tally_head("q lam   cap");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            printf("%d  %d  %5.2f ", q + 1, lam + 2, delta_s(lam + 2));
            tally_line(&by_ql[q][lam]);
        }
    printf("%-12s", "all");
    tally_line(&all);

    printf("\n=== by side bundle (s_tb, s_lr) ===\n");
    tally_head("tb lr");
    for (a = 0; a < 4; a++)
        for (b = 0; b < 4; b++) {
            if (a == 0 && b == 0) continue;
            printf("%d  %d        ", bundle[a], bundle[b]);
            tally_line(&by_b[bundle[a]][bundle[b]]);
        }
    printf("\n=== by endpoints (c = 0 uniform, 1 correlated), per q ===\n");
    tally_head("q c");
    for (q = 0; q < NUM_Q; q++)
        for (k = 0; k < 2; k++) {
            printf("%d %d         ", q + 1, k);
            tally_line(&by_qc[q][k]);
        }
    for (k = 0; k < 2; k++) {
        printf("all c%d      ", k);
        tally_line(&by_c[k]);
    }
    printf("\n=== by third intra-quadrant edge (q = 3; p = 0 or 0.5) ===\n");
    tally_head("p");
    for (k = 0; k < 2; k++) {
        printf("p %s        ", k ? ".5" : "0 ");
        tally_line(&by_p[k]);
    }

    printf("\n=== Literal clause (against plain slicing of the same cut) and plain slicing "
           "against the tree ===\n");
    printf("q lam  nets | M2 < M1  max gap | M2w(no kept) < M1w  max gap | mean M1 - M0opt  "
           "mean M1w - M0opt\n");
    for (q = 0; q < NUM_Q; q++)
        for (lam = 0; lam < NUM_LAM; lam++) {
            const Tally *t = &by_ql[q][lam];
            printf("%d  %d  %5d | %7d  %7.3f | %18d  %7.3f | %15.2f  %16.2f\n",
                   q + 1, lam + 2, t->nets, t->lit, t->max_lit, t->litw, t->max_litw,
                   t->sum_m1 / t->nets, t->sum_m1w / t->nets);
        }
    printf("all    %5d | %7d  %7.3f | %18d  %7.3f | %15.2f  %16.2f\n",
           all.nets, all.lit, all.max_lit, all.litw, all.max_litw,
           all.sum_m1 / all.nets, all.sum_m1w / all.nets);

    printf("\n=== The six margins of every cell (bits) ===\n");
    for (idx = 0; idx < GRID; idx += 6) {
        if (!cell_at(idx, &cl)) fatal("T2: grid");
        printf("q%d lam%d tb%d lr%d p%s c%d |", cl.q, cl.lam, cl.stb, cl.slr,
               cl.p_half ? ".5" : "0", cl.c);
        for (i = 0; i < 6; i++) printf(" %5.3f", t2_margin(&t2_rec[idx + i]));
        printf("\n");
    }

    printf("\n=== Rotation strictly wins: every network with min(M2, M2w) < M0opt ===\n");
    printf("(assignment: K kept, P plain, R rotated, per pair of the listed pairing; "
           "the first minimiser found, C9)\n");
    for (idx = 0; idx < GRID; idx++) {
        const Rec *r = &t2_rec[idx];
        int np, nr = 0, npl = 0, w_wins, h_wins;

        if (t2_positive(r)) positives++;
        if (t2_min(r) >= r->m0opt) continue;
        wins++;
        w_wins = r->m2w < r->m0opt;
        h_wins = r->m2 < r->m0opt;
        if (w_wins && h_wins) both++;
        else if (w_wins) via_w++;
        else via_h++;
        t2_network(idx, &cl, &net, &ps);
        np = registered_pairings(cl.lam, &ps, perms);
        if (np != r->np) fatal("T2: pairing count differs from the record");
        printf("WIN %4d q%d lam%d tb%d lr%d p%s c%d r%d | T %2d E %2d rows %2d cols %2d | "
               "M0opt %lu (%.3f) M1 %.3f M1w %.3f M2 %.3f M2w %.3f | margin %.4f%s |",
               idx, cl.q, cl.lam, cl.stb, cl.slr, cl.p_half ? ".5" : "0", cl.c, cl.rep,
               net.nt, net.ne, cut_rows(&net), cut_cols(&net), r->m0opt, lg(r->m0opt),
               lg(r->m1), lg(r->m1w), lg(r->m2), lg(r->m2w), t2_margin(r),
               t2_positive(r) ? " POSITIVE" : "");
        if (r->m2w <= r->m2) {
            t2_assign(r->codew, cl.lam, as);
            for (k = 0; k < cl.lam; k++) {
                if (as[k] == 'R') nr++;
                if (as[k] == 'P') npl++;
            }
            by_rp[nr][npl]++;
            by_h[r->hw + 1]++;
            printf(" M2w %lu pairing %d [", r->m2w, r->pw);
            for (k = 0; k < cl.lam; k++) printf("%d", perms[r->pw][k]);
            printf("] %s h %d", as, r->hw);
            if (h_wins) printf("; M2 wins too");
        } else {
            printf(" M2 %lu pairing %d [", r->m2, r->p2);
            for (k = 0; k < cl.lam; k++) printf("%d", perms[r->p2][k]);
            printf("] rotated mask %d h %d", r->rm2, r->h2);
            if (w_wins) printf("; M2w wins too");
        }
        printf("\n");
        if (dump != NIHIL) {
            t2_dump(dump, "w", idx, r->m2w <= r->m2 ? r->pw : r->p2, pool);
            dumped_w++;
        }
    }
    printf("strict wins: %d of %d (whole form only %d, halves form only %d, both %d)\n",
           wins, GRID, via_w, via_h, both);
    printf("winners in the whole form, by rotated pairs (rows) and plain pairs (columns 0..%d):\n",
           LS);
    for (a = 0; a <= LS; a++) {
        printf("  rotated %d |", a);
        for (b = 0; b <= LS; b++) printf(" %5d", by_rp[a][b]);
        printf("\n");
    }
    printf("winners in the whole form, by h = -1..%d:", LS);
    for (a = 0; a <= LS + 1; a++) printf(" %d", by_h[a]);
    printf("\n");

    if (dump != NIHIL) {
        for (idx = 7; idx < GRID; idx += 60) {
            t2_dump(dump, "s", idx, 0, pool);
            dumped_s++;
        }
        printf("oracle dump: %d win blocks, %d sample blocks\n", dumped_w, dumped_s);
    }

    printf("\n=== T2 summary ===\n");
    printf("P3 (floor, implementation check): %s (%d red of %d)\n",
           red == 0 ? "holds" : "FAILS", red, GRID);
    printf("P6 (no network with min(M2, M2w) <= M0opt - 1 bit): %s (%d networks meet the "
           "POSITIVE test)\n", positives == 0 ? "holds" : "FAILS", positives);
    printf("P7 (reported): rotation strictly wins on %d of %d networks; largest margin %.4f "
           "bits\n", wins, GRID, all.max_margin);
    printf("literal clause: M2 < M1 on %d networks (largest gap %.3f bits); M2w (no pair "
           "kept) < M1w on %d (largest gap %.3f bits)\n",
           all.lit, all.max_lit, all.litw, all.max_litw);
}

static void
run_t2 (
    Piscina *pool)
{
    const char *acta = getenv("D137_T2_ACTA");
    const char *part = getenv("D137_T2_PARS");
    const char *path = getenv("D137_ORACULUM");
    FILE *dump = NIHIL;
    int idx;

    init_counts();
    memset(t2_rec, 0, sizeof(t2_rec));
    if (part != NIHIL) {
        FILE *f;
        int w = 0, nw = 0, done = 0;
        clock_t t0 = clock();

        if (sscanf(part, "%d %d", &w, &nw) != 2 || nw < 1 || w < 0 || w >= nw)
            fatal("D137_T2_PARS: expected \"w W\"");
        if (acta == NIHIL) fatal("D137_T2_PARS needs D137_T2_ACTA");
        f = fopen(acta, "w");
        if (f == NIHIL) fatal("T2: cannot open the records for writing");
        for (idx = w; idx < GRID; idx += nw) {
            t2_compute(idx, pool, &t2_rec[idx]);
            t2_write(f, idx, &t2_rec[idx]);
            if (++done % 50 == 0) {
                printf("worker %d of %d: %d networks, %.0f s\n", w, nw, done, seconds_since(t0));
                fflush(stdout);
            }
        }
        fclose(f);
        printf("worker %d of %d: done, %d networks, %.0f s\n", w, nw, done, seconds_since(t0));
        return;
    }
    if (acta != NIHIL) {
        t2_read(acta);
    } else {
        for (idx = 0; idx < GRID; idx++) t2_compute(idx, pool, &t2_rec[idx]);
    }
    if (path != NIHIL) {
        dump = fopen(path, "w");
        if (dump == NIHIL) fatal("cannot open the oracle dump");
    }
    t2_report(pool, dump);
    if (dump != NIHIL) fclose(dump);
}

/* ====================================================================
 * T3: family measurements (plan.md "T3 conventions", C12-C21)
 * ==================================================================== */

#define FL 14                   /* largest lambda with exact M2 / greedy M2w */
#define FSUB (1 << FL)
#define WCAP (1L << 18)         /* whole-network memo entries */
#define EXEC_CAP_LOG 34.0       /* configurations above 2^34 are not executed */

typedef struct {
    int lat;                    /* log2 elements of the largest intermediate */
    double oct;                 /* log2 bytes of the work table */
} Mem;

static Mem
mem_last (void)
{
    Mem m;

    m.lat = (int)last_sum.latitudo;
    if (last_sum.octeti_officinae == CONTRACTIO_SATURATUM) m.oct = 64.0;
    else if (last_sum.octeti_officinae == 0) m.oct = 0.0;
    else m.oct = log2((double)last_sum.octeti_officinae);
    return m;
}

static void
mem_up (
    Mem *a,
    Mem  b)
{
    if (b.lat > a->lat) a->lat = b.lat;
    if (b.oct > a->oct) a->oct = b.oct;
}

static Mem
mem_none (void)
{
    Mem m;

    m.lat = -1;
    m.oct = -1.0;
    return m;
}

static int fsel[4][MAXT];       /* top, bottom, left, right */
static unsigned long shape_big[2][FL + 1][FL + 2][FL + 1];
static Cost fam_half[4][FSUB], fam_val[4][FSUB];
static Mem fam_half_mem[4][FSUB];
static int fam_arg[4][FSUB];
static Cost wc[2][FSUB], wval[2][FSUB];
static Mem wm[2][FSUB];
static int warg[2][FSUB];

typedef struct {
    long key;
    Cost c;
    Mem m;
} WEnt;

static WEnt *wtab = NIHIL;
static long wcount = 0;

static void
wtab_clear (void)
{
    long i;

    if (wtab == NIHIL) {
        wtab = (WEnt *)malloc(sizeof(WEnt) * (size_t)WCAP);
        if (wtab == NIHIL) fatal("T3: memo memory");
    }
    for (i = 0; i < WCAP; i++) wtab[i].key = -1;
    wcount = 0;
}

static void
fam_sel (
    const Net *n)
{
    int i;

    for (i = 0; i < n->nt; i++) {
        fsel[0][i] = quad_top(n->quad[i]);
        fsel[1][i] = !fsel[0][i];
        fsel[2][i] = quad_left(n->quad[i]);
        fsel[3][i] = !fsel[2][i];
    }
}

static void
fam_cuts (
    const Net *n,
    int       *o_rows,
    int       *o_cols)
{
    static int pair_of[MAXE];
    int e, k;

    *o_rows = *o_cols = 0;
    for (e = 0; e < n->ne; e++) pair_of[e] = -1;
    for (k = 0; k < n->npair; k++)
        pair_of[n->pair_d1[k]] = pair_of[n->pair_d2[k]] = k;
    for (e = 0; e < n->ne; e++) {
        int qa = n->quad[n->ea[e]], qb = n->quad[n->eb[e]];
        if (pair_of[e] >= 0) continue;
        if (quad_top(qa) != quad_top(qb)) (*o_rows)++;
        if (quad_left(qa) != quad_left(qb)) (*o_cols)++;
    }
}

/* one half (side 0..3) of the slice network with pair states ps */
static void
fam_side (
    const Net  *n,
    int         side,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    static Net tmp;

    slice_net(n, side < 2 ? TYPE_ROWS : TYPE_COLS, ps, side < 2 ? 1 : 2, &tmp);
    cost_optimus(&tmp, fsel[side], pool, out);
    *mem = mem_last();
}

static void
fam_whole (
    const Net  *n,
    int         type,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    static Net tmp;

    slice_net(n, type, ps, 0, &tmp);
    cost_optimus(&tmp, NIHIL, pool, out);
    *mem = mem_last();
}

/* fam_whole through the memo (lambda <= FL) */
static void
whole_get (
    const Net  *n,
    int         type,
    const char *ps,
    Piscina    *pool,
    Cost       *out,
    Mem        *mem)
{
    long key = 0, i;
    int k, has_join = 0;

    for (k = n->npair - 1; k >= 0; k--) {
        key = key * 3 + (long)ps[k];
        if (ps[k] == PS_JOIN) has_join = 1;
    }
    if (!has_join) type = 0;
    key = key * 2 + (long)type;
    if (wcount > 3 * WCAP / 4) wtab_clear();
    i = (long)(((unsigned long)key * 11400714819323198485UL) >> 46);
    while (wtab[i].key != -1) {
        if (wtab[i].key == key) {
            *out = wtab[i].c;
            *mem = wtab[i].m;
            return;
        }
        i = (i + 1) & (WCAP - 1);
    }
    fam_whole(n, type, ps, pool, out, mem);
    wtab[i].key = key;
    wtab[i].c = *out;
    wtab[i].m = *mem;
    wcount++;
}

/* sum over d with mu != 0 of C(lam, d) 3^d x: N_type(h) times x */
static void
surv_times (
    int         type,
    int         lam,
    int         h,
    const Cost *x,
    Cost       *out)
{
    unsigned long p3 = 1;
    int d;

    cost_zero(out);
    for (d = 0; d <= lam; d++) {
        if (mu_of(type, lam, h, d) != 0) {
            Cost v = *x;
            cost_mul_ul(&v, binom[lam][d]);
            cost_mul_ul(&v, p3);
            cost_add(out, &v);
        }
        p3 *= 3UL;
    }
}

/* alpha*(lambda): the largest join price at which rotation still beats 4^lambda */
static double
alpha_star (
    int lam)
{
    double lo = 1.0, hi = 2.0, full = pow(4.0, (double)lam);
    int it, h, d, type;

    for (it = 0; it < 40; it++) {
        double mid = 0.5 * (lo + hi), best = 0.0;
        for (h = -1; h <= lam; h++) {
            double v = 0.0;
            for (type = 0; type < 2; type++)
                for (d = 0; d <= lam; d++)
                    if (mu_of(type, lam, h, d) != 0)
                        v += (double)binom[lam][d] * pow(mid, (double)(lam - d))
                             * pow(mid + 2.0, (double)d);
            if (h == -1 || v < best) best = v;
        }
        if (best < full) lo = mid;
        else hi = mid;
    }
    return lo;
}

/* ---------- M2 (halves), exact over every subset (C14) ---------- */

static void
fam_halves (
    const Net *n,
    Piscina   *pool)
{
    char ps[MAXP];
    int lam = n->npair, jm, k, side;

    for (jm = 0; jm < (1 << lam); jm++) {
        for (k = 0; k < lam; k++) ps[k] = (char)(((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        for (side = 0; side < 4; side++)
            fam_side(n, side, ps, pool, &fam_half[side][jm], &fam_half_mem[side][jm]);
    }
}

static void
fam_m2_prepare (
    int rm)
{
    int side;

    for (side = 0; side < 4; side++)
        join_choice(fam_half[side], rm, 1, MODE_BEST, fam_val[side], fam_arg[side]);
}

static void
fam_m2_sum (
    int   lam,
    int   o_rows,
    int   o_cols,
    int   rm,
    int   h,
    Cost *out)
{
    int r = popcount_int(rm), type;

    cost_zero(out);
    for (type = 0; type < 2; type++) {
        Cost s;
        int fm = rm;

        cost_zero(&s);
        for (;;) {
            unsigned long cnt = shape_big[type][r][h + 1][popcount_int(fm)];
            if (cnt != 0) {
                Cost v = fam_val[2 * type][fm];
                cost_add(&v, &fam_val[2 * type + 1][fm]);
                cost_add_pow2(&v, 0);
                cost_mul_ul(&v, cnt);
                cost_add(&s, &v);
            }
            if (fm == 0) break;
            fm = (fm - 1) & rm;
        }
        cost_shl(&s, (type == TYPE_ROWS ? o_rows : o_cols) + 2 * (lam - r));
        cost_add(out, &s);
    }
}

typedef struct {
    Cost m1, m2, m2all;
    int rm, h, hall, sliced;
    Mem mem;
} HalvesRes;

static void
fam_m2_search (
    int        lam,
    int        o_rows,
    int        o_cols,
    HalvesRes *res)
{
    int full = (1 << lam) - 1, rm, h, type, side, have = 0, have1 = 0, havea = 0;
    Cost c;

    for (rm = 0; rm <= full; rm++) {
        fam_m2_prepare(rm);
        for (h = -1; h <= popcount_int(rm); h++) {
            fam_m2_sum(lam, o_rows, o_cols, rm, h, &c);
            if (rm == 0 && (!have1 || cost_cmp(&c, &res->m1) < 0)) {
                res->m1 = c;
                have1 = 1;
            }
            if (rm == full && (!havea || cost_cmp(&c, &res->m2all) < 0)) {
                res->m2all = c;
                res->hall = h;
                havea = 1;
            }
            if (!have || cost_cmp(&c, &res->m2) < 0) {
                res->m2 = c;
                res->rm = rm;
                res->h = h;
                have = 1;
            }
        }
    }
    /* memory and sliced joins at the minimiser */
    fam_m2_prepare(res->rm);
    res->mem.lat = 0;
    res->mem.oct = 0.0;
    res->sliced = 0;
    for (type = 0; type < 2; type++) {
        int fm = res->rm, r = popcount_int(res->rm);
        for (;;) {
            if (shape_big[type][r][res->h + 1][popcount_int(fm)] != 0)
                for (side = 2 * type; side < 2 * type + 2; side++) {
                    mem_up(&res->mem, fam_half_mem[side][res->rm ^ fam_arg[side][fm]]);
                    if (fam_arg[side][fm] != fm) res->sliced++;
                }
            if (fm == 0) break;
            fm = (fm - 1) & res->rm;
        }
    }
}

/* ---------- M2w: one assignment, and the greedy rule (C15) ---------- */

static void
fam_m2w_eval (
    const Net  *n,
    const char *st,
    Piscina    *pool,
    Cost       *out,
    int        *best_h,
    Mem        *mem,
    int        *sliced)
{
    char ps[MAXP];
    int lam = n->npair, rm = 0, np = 0, r, k, type, h, have = 0;

    for (k = 0; k < lam; k++) {
        if (st[k] == PS_JOIN) rm |= 1 << k;
        else if (st[k] == PS_REMOVED) np++;
    }
    r = popcount_int(rm);
    for (type = 0; type < 2; type++) {
        int jm = rm;
        for (;;) {
            for (k = 0; k < lam; k++)
                ps[k] = (char)(st[k] == PS_KEPT ? PS_KEPT
                               : ((jm >> k) & 1) ? PS_JOIN : PS_REMOVED);
            whole_get(n, type, ps, pool, &wc[type][jm], &wm[type][jm]);
            if (jm == 0) break;
            jm = (jm - 1) & rm;
        }
        join_choice(wc[type], rm, 2, MODE_BEST, wval[type], warg[type]);
    }
    for (h = -1; h <= r; h++) {
        Cost s;

        cost_zero(&s);
        for (type = 0; type < 2; type++) {
            int fm = rm;
            for (;;) {
                unsigned long cnt = shape_big[type][r][h + 1][popcount_int(fm)];
                if (cnt != 0) {
                    Cost v = wval[type][fm];
                    cost_mul_ul(&v, cnt);
                    cost_add(&s, &v);
                }
                if (fm == 0) break;
                fm = (fm - 1) & rm;
            }
        }
        cost_shl(&s, 2 * np);
        if (!have || cost_cmp(&s, out) < 0) {
            *out = s;
            *best_h = h;
            have = 1;
        }
    }
    if (mem != NIHIL) {
        mem->lat = 0;
        mem->oct = 0.0;
        *sliced = 0;
        for (type = 0; type < 2; type++) {
            int fm = rm;
            for (;;) {
                if (shape_big[type][r][*best_h + 1][popcount_int(fm)] != 0) {
                    mem_up(mem, wm[type][rm ^ warg[type][fm]]);
                    if (warg[type][fm] != fm) (*sliced)++;
                }
                if (fm == 0) break;
                fm = (fm - 1) & rm;
            }
        }
    }
}

typedef struct {
    Cost cost;
    char st[MAXP];
    int h, steps, sliced;
    Mem mem;
} WholeRes;

static void
fam_greedy (
    const Net *n,
    Piscina   *pool,
    WholeRes  *res)
{
    int lam = n->npair, k, mv, h;
    Cost cur;

    for (k = 0; k < lam; k++) res->st[k] = PS_KEPT;
    fam_m2w_eval(n, res->st, pool, &cur, &h, NIHIL, NIHIL);
    res->steps = 0;
    for (;;) {
        Cost best = cur, c;
        int bk = -1, bmv = 0;

        for (mv = 0; mv < 2; mv++)
            for (k = 0; k < lam; k++) {
                if (res->st[k] != PS_KEPT) continue;
                res->st[k] = (char)(mv == 0 ? PS_JOIN : PS_REMOVED);
                fam_m2w_eval(n, res->st, pool, &c, &h, NIHIL, NIHIL);
                res->st[k] = PS_KEPT;
                if (cost_cmp(&c, &best) < 0) {
                    best = c;
                    bk = k;
                    bmv = mv;
                }
            }
        if (bk < 0) break;
        res->st[bk] = (char)(bmv == 0 ? PS_JOIN : PS_REMOVED);
        cur = best;
        res->steps++;
    }
    fam_m2w_eval(n, res->st, pool, &res->cost, &res->h, &res->mem, &res->sliced);
    if (cost_cmp(&res->cost, &cur) != 0) fatal("greedy: final cost differs");
}

static void
state_string (
    const char *st,
    int         lam,
    char       *out)
{
    int k;

    for (k = 0; k < lam; k++)
        out[k] = st[k] == PS_KEPT ? 'K' : st[k] == PS_JOIN ? 'R' : 'P';
    out[lam] = '\0';
}

/* ---------- reference values (C21) ---------- */

/* enumeration of all edge assignments, up to 30 edges */
static unsigned long
brute_fast (
    const Net     *n,
    unsigned long  p)
{
    static unsigned int *lo[MAXT], *hi[MAXT], *vm[MAXT];
    int nlo = n->ne < 15 ? n->ne : 15, nhi = n->ne - nlo, t, q;
    unsigned long a, b, total = 0;

    if (n->ne > 30) fatal("brute_fast: more than 30 edges");
    for (t = 0; t < n->nt; t++) {
        unsigned long size = 1UL << gdeg[t];
        lo[t] = (unsigned int *)calloc((size_t)1 << nlo, sizeof(unsigned int));
        hi[t] = (unsigned int *)calloc((size_t)1 << nhi, sizeof(unsigned int));
        vm[t] = (unsigned int *)malloc(sizeof(unsigned int) * (size_t)size);
        if (lo[t] == NIHIL || hi[t] == NIHIL || vm[t] == NIHIL) fatal("brute_fast: memory");
        for (a = 0; a < size; a++) vm[t][a] = (unsigned int)((unsigned long)gvals[t][a] % p);
        for (q = 0; q < gdeg[t]; q++) {
            int e = gleg_e[t][q];
            unsigned int bit = 1U << (gdeg[t] - 1 - q);
            if (e < nlo) {
                for (a = 0; a < (1UL << nlo); a++) if ((a >> e) & 1UL) lo[t][a] |= bit;
            } else {
                for (a = 0; a < (1UL << nhi); a++) if ((a >> (e - nlo)) & 1UL) hi[t][a] |= bit;
            }
        }
    }
    for (b = 0; b < (1UL << nhi); b++)
        for (a = 0; a < (1UL << nlo); a++) {
            unsigned long prod = 1;
            for (t = 0; t < n->nt; t++) prod = prod * vm[t][lo[t][a] | hi[t][b]] % p;
            total += prod;
            if (total >= p) total -= p;
        }
    for (t = 0; t < n->nt; t++) {
        free(lo[t]);
        free(hi[t]);
        free(vm[t]);
    }
    return total;
}

/*
 * The demo's own sweep: tensors absorbed one at a time into one table
 * over the open edges (next tensor: the one leaving the fewest open
 * edges, ties to the lowest index), plain modular arithmetic, no
 * contractio. *ok = 0 if a step would span more than 26 edges.
 */
static unsigned long
sweep_value (
    const Net     *n,
    unsigned long  p,
    int           *ok)
{
    static char done[MAXT], is_open[MAXE];
    int open_e[MAXE];
    int no = 0, step, t, q, j;
    unsigned long *cur, *nxt, a, result;

    memset(done, 0, sizeof(done));
    memset(is_open, 0, sizeof(is_open));
    cur = (unsigned long *)malloc(sizeof(unsigned long));
    if (cur == NIHIL) fatal("sweep: memory");
    cur[0] = 1 % p;
    *ok = 1;
    for (step = 0; step < n->nt; step++) {
        int ue[64], pos_old[64], pos_t[64], pos_new[64], keep[64];
        int nu = 0, nn = 0, best_t = -1, best_open = 0, idx;

        for (t = 0; t < n->nt; t++) {
            int after = no;
            if (done[t]) continue;
            for (q = 0; q < gdeg[t]; q++) after += is_open[gleg_e[t][q]] ? -1 : 1;
            if (best_t < 0 || after < best_open) {
                best_t = t;
                best_open = after;
            }
        }
        t = best_t;
        for (j = 0; j < no; j++) {
            ue[nu] = open_e[j];
            pos_old[nu] = no - 1 - j;
            pos_t[nu] = -1;
            keep[nu] = 1;
            nu++;
        }
        for (q = 0; q < gdeg[t]; q++) {
            int e = gleg_e[t][q];
            for (j = 0; j < no; j++) if (ue[j] == e) break;
            if (j < no) {
                pos_t[j] = gdeg[t] - 1 - q;
                keep[j] = 0;
            } else {
                if (nu >= 64) fatal("sweep: union above 64");
                ue[nu] = e;
                pos_old[nu] = -1;
                pos_t[nu] = gdeg[t] - 1 - q;
                keep[nu] = 1;
                nu++;
            }
        }
        if (nu > 26) {
            *ok = 0;
            free(cur);
            return 0;
        }
        for (j = 0; j < nu; j++) if (keep[j]) nn++;
        idx = 0;
        for (j = 0; j < nu; j++) pos_new[j] = keep[j] ? nn - 1 - idx++ : -1;
        nxt = (unsigned long *)calloc((size_t)1 << nn, sizeof(unsigned long));
        if (nxt == NIHIL) fatal("sweep: memory");
        for (a = 0; a < (1UL << nu); a++) {
            unsigned long io = 0, it = 0, in = 0;
            for (j = 0; j < nu; j++) {
                if (!((a >> j) & 1UL)) continue;
                if (pos_old[j] >= 0) io |= 1UL << pos_old[j];
                if (pos_t[j] >= 0) it |= 1UL << pos_t[j];
                if (pos_new[j] >= 0) in |= 1UL << pos_new[j];
            }
            nxt[in] = (nxt[in] + cur[io] * ((unsigned long)gvals[t][it] % p)) % p;
        }
        free(cur);
        cur = nxt;
        for (j = 0; j < no; j++) is_open[open_e[j]] = 0;
        no = 0;
        for (j = 0; j < nu; j++)
            if (keep[j]) {
                open_e[no++] = ue[j];
                is_open[ue[j]] = 1;
            }
        done[t] = 1;
    }
    if (no != 0) fatal("sweep: edges left open");
    result = cur[0];
    free(cur);
    return result;
}

/* ---------- one instance ---------- */

typedef struct {
    Cost m0, star;
    double spread;
    Mem m0_mem, star_mem;
    int star_src;
} Base;

static void
t3_base (
    const Net *n,
    Piscina   *pool,
    Base      *b)
{
    Cost c, pr, pc;
    double lo, hi, l;
    int k;

    whole_cost(n, CONATUS_M0, (unsigned long)SEMEN_BASE, 1, pool, &b->m0);
    b->m0_mem = mem_last();
    lo = hi = cost_log2(&b->m0);
    for (k = 1; k < NUM_SPREAD; k++) {
        whole_cost(n, CONATUS_M0, (unsigned long)(SEMEN_BASE + k), 1, pool, &c);
        l = cost_log2(&c);
        if (l < lo) lo = l;
        if (l > hi) hi = l;
    }
    b->spread = hi - lo;
    for (k = 0; k < NUM_STAR; k++) {
        whole_cost(n, CONATUS_STAR, (unsigned long)(SEMEN_BASE + k), 0, pool, &c);
        if (k == 0 || cost_cmp(&c, &b->star) < 0) {
            b->star = c;
            b->star_mem = mem_last();
        }
    }
    b->star_src = 0;
    partition_cost(n, 0, pool, &pr);
    partition_cost(n, 1, pool, &pc);
    if (cost_cmp(&pr, &b->star) < 0) {
        b->star = pr;
        b->star_src = 1;
        b->star_mem = mem_none();
    }
    if (cost_cmp(&pc, &b->star) < 0) {
        b->star = pc;
        b->star_src = 2;
        b->star_mem = mem_none();
    }
}

typedef struct {
    Net net;
    R3Info info;
    Base base;
    int o_rows, o_cols;
    Cost side0[4], sideJ[4], whole0, wholeJ[2];
    Mem side0_mem[4], sideJ_mem[4], whole0_mem, wholeJ_mem[2];
    Cost m1, m1w, u2, uw;
    int m1_type, u2_h, uw_h;
    double alpha[6];
} Inst;

static Inst inst[3];

/* everything that needs no tau: base costs, M1, M1w, the all-join networks */
static void
t3_first (
    Inst    *in,
    Piscina *pool)
{
    const Net *n = &in->net;
    char ps[MAXP];
    int lam = n->npair, k, side, type, h;
    Cost a, b, c;

    fam_sel(n);
    fam_cuts(n, &in->o_rows, &in->o_cols);
    t3_base(n, pool, &in->base);
    for (k = 0; k < lam; k++) ps[k] = PS_REMOVED;
    for (side = 0; side < 4; side++)
        fam_side(n, side, ps, pool, &in->side0[side], &in->side0_mem[side]);
    fam_whole(n, TYPE_ROWS, ps, pool, &in->whole0, &in->whole0_mem);
    for (k = 0; k < lam; k++) ps[k] = PS_JOIN;
    for (side = 0; side < 4; side++)
        fam_side(n, side, ps, pool, &in->sideJ[side], &in->sideJ_mem[side]);
    for (type = 0; type < 2; type++)
        fam_whole(n, type, ps, pool, &in->wholeJ[type], &in->wholeJ_mem[type]);

    /* M1 (C3): the cheaper cut */
    a = in->side0[0];
    cost_add(&a, &in->side0[1]);
    cost_add_pow2(&a, 0);
    cost_shl(&a, in->o_rows + 2 * lam);
    b = in->side0[2];
    cost_add(&b, &in->side0[3]);
    cost_add_pow2(&b, 0);
    cost_shl(&b, in->o_cols + 2 * lam);
    in->m1_type = cost_cmp(&b, &a) < 0 ? TYPE_COLS : TYPE_ROWS;
    in->m1 = in->m1_type == TYPE_COLS ? b : a;
    in->m1w = in->whole0;
    cost_shl(&in->m1w, 2 * lam);

    /* all-join bounds (C16) */
    for (h = -1; h <= lam; h++) {
        Cost x, y;

        x = in->sideJ[0];
        cost_add(&x, &in->sideJ[1]);
        cost_add_pow2(&x, 0);
        surv_times(TYPE_ROWS, lam, h, &x, &a);
        cost_shl(&a, in->o_rows);
        y = in->sideJ[2];
        cost_add(&y, &in->sideJ[3]);
        cost_add_pow2(&y, 0);
        surv_times(TYPE_COLS, lam, h, &y, &b);
        cost_shl(&b, in->o_cols);
        cost_add(&a, &b);
        if (h == -1 || cost_cmp(&a, &in->u2) < 0) {
            in->u2 = a;
            in->u2_h = h;
        }
        surv_times(TYPE_ROWS, lam, h, &in->wholeJ[0], &a);
        surv_times(TYPE_COLS, lam, h, &in->wholeJ[1], &c);
        cost_add(&a, &c);
        if (h == -1 || cost_cmp(&a, &in->uw) < 0) {
            in->uw = a;
            in->uw_h = h;
        }
    }
    for (side = 0; side < 4; side++)
        in->alpha[side] = pow(2.0, (cost_log2(&in->sideJ[side]) - cost_log2(&in->side0[side]))
                                   / (double)lam);
    for (type = 0; type < 2; type++)
        in->alpha[4 + type] = pow(2.0, (cost_log2(&in->wholeJ[type]) - cost_log2(&in->whole0))
                                       / (double)lam);
}

static long t3_p1 = 0, t3_p2 = 0, t3_p1_bad = 0, t3_p2_bad = 0, t3_skipped = 0, t3_ref_bad = 0;

/* one executed configuration at h (C21): P1 and P2 mod both primes */
static void
t3_exec (
    const Net           *n,
    const Tables        *tab,
    int                  halves,
    const char          *state,
    int                  h,
    const Cost          *expect,
    const char          *what,
    const unsigned long *ref,
    Piscina             *pool,
    Piscina             *ring_pool)
{
    static int garg[4][NSUB];
    Cost c;
    unsigned long w = 0;
    int ip;

    cost_config(tab, halves, state, h, MODE_BEST, garg, &c);
    if (expect != NIHIL && cost_cmp(&c, expect) != 0) fatal("T3: executed configuration's cost differs");
    if (cost_log2(&c) > EXEC_CAP_LOG) {
        t3_skipped++;
        printf("      not executed (%s, 2^%.2f multiplications)\n", what, cost_log2(&c));
        return;
    }
    for (ip = 0; ip < 2; ip++) {
        unsigned long p = ip == 0 ? PRIME_A : PRIME_B, v;

        ring_set(p, ring_pool);
        mult_count = 0;
        v = exec_config(n, halves, state, h, garg, p, pool);
        t3_p1++;
        t3_p2++;
        if (v != ref[ip]) {
            t3_p1_bad++;
            printf("      RED P1: %s mod %lu: %lu, reference %lu\n", what, p, v, ref[ip]);
        }
        if (!cost_word(&c, &w) || w != mult_count) {
            t3_p2_bad++;
            printf("      RED P2: %s mod %lu: counted %lu, cost 2^%.4f\n",
                   what, p, mult_count, cost_log2(&c));
        }
    }
}

/* the best h of a configuration by aggregated cost */
static int
t3_best_h (
    const Tables *tab,
    int           halves,
    const char   *state,
    Cost         *out)
{
    static int garg[4][NSUB];
    int r = 0, k, h, bh = -1;
    Cost c;

    for (k = 0; k < tab->lam; k++) if (state[k] == PS_JOIN) r++;
    for (h = -1; h <= r; h++) {
        cost_config(tab, halves, state, h, MODE_BEST, garg, &c);
        if (h == -1 || cost_cmp(&c, out) < 0) {
            *out = c;
            bh = h;
        }
    }
    return bh;
}

typedef struct {
    int n, floor_dec, exact, positive, bound_pos, unresolved, a3_findings, join_dec;
    int p4_bad, greedy_above;
} FamTally;

static void
mem_print (
    const char *label,
    Mem         m)
{
    if (m.lat < 0) printf(" %s -/-", label);
    else printf(" %s %d/%.0f", label, m.lat, m.oct);
}

/* the second pass: tau known */
static void
t3_second (
    int         fam,
    const char *fname,
    int         size,
    int         seed,
    Inst       *in,
    double      tau,
    int         executed,
    FamTally   *ft,
    Piscina    *pool,
    Piscina    *ring_pool)
{
    static Tables tab;
    const Net *n = &in->net;
    int lam = n->npair, k, do_exact, floor_dec, have_ex = 0, positive = 0;
    double l0 = cost_log2(&in->base.m0), ls = cost_log2(&in->base.star);
    double l1 = cost_log2(&in->m1), l1w = cost_log2(&in->m1w), ds = delta_s(lam);
    double thr = ls + tau + 3.0, base_min, rot = 0.0, amin, astar = alpha_star(lam);
    double lu2 = cost_log2(&in->u2), luw = cost_log2(&in->uw);
    HalvesRes hr;
    WholeRes wr;
    Eval ev;
    Mem m1_mem;
    char as[MAXP + 1];
    clock_t t0 = clock();

    fam_sel(n);
    floor_dec = (l1w - ds > thr) && (l1 - ds > thr);
    do_exact = lam <= LS || (lam <= FL && (fam == FAM_A || !floor_dec));
    base_min = ls < l1 ? ls : l1;
    if (l1w < base_min) base_min = l1w;
    amin = in->alpha[0];
    for (k = 1; k < 6; k++) if (in->alpha[k] < amin) amin = in->alpha[k];
    m1_mem = in->side0_mem[2 * in->m1_type];
    mem_up(&m1_mem, in->side0_mem[2 * in->m1_type + 1]);

    printf("%-3s %4d s%d  T %3d E %3d lam %2d rows %3d cols %3d | M0 %7.2f M0* %7.2f tau %5.2f "
           "| M1 %7.2f (%s) M1w %7.2f | Delta_s %5.2f | floor: M1-Ds %7.2f M1w-Ds %7.2f against "
           "M0*+tau+3 %7.2f: %s\n",
           fname, size, seed, n->nt, n->ne, lam, cut_rows(n), cut_cols(n), l0, ls, tau,
           l1, in->m1_type == TYPE_ROWS ? "rows" : "cols", l1w, ds, l1 - ds, l1w - ds, thr,
           floor_dec ? "FLOOR-DECIDED" : "not decided");
    printf("      join price alpha: top %.3f bottom %.3f left %.3f right %.3f whole-rows %.3f "
           "whole-cols %.3f | alpha* %.3f: %s | all-join bounds U2 %7.2f (h %d) Uw %7.2f (h %d)\n",
           in->alpha[0], in->alpha[1], in->alpha[2], in->alpha[3], in->alpha[4], in->alpha[5],
           astar, amin >= astar ? "join-decided" : "not join-decided", lu2, in->u2_h, luw,
           in->uw_h);
    if (amin >= astar) ft->join_dec++;

    if (do_exact) {
        Cost mw;
        int a3 = 0;
        double lm2, lmw;

        fam_halves(n, pool);
        fam_m2_search(lam, in->o_rows, in->o_cols, &hr);
        if (cost_cmp(&hr.m1, &in->m1) != 0) fatal("T3: M1 from the tables differs");
        wtab_clear();
        fam_greedy(n, pool, &wr);
        mw = wr.cost;
        if (lam <= LS) {
            build_tables(n, cost_optimus, pool, &tab);
            eval_tables(&tab, &ev);
            have_ex = 1;
            if (cost_cmp(&ev.m2, &hr.m2) != 0 || cost_cmp(&ev.m1, &in->m1) != 0
                || cost_cmp(&ev.m1w, &in->m1w) != 0 || cost_cmp(&ev.m0opt, &in->base.m0) != 0)
                fatal("T3: the two cost paths disagree at lambda <= 6");
            if (cost_cmp(&wr.cost, &ev.m2w) < 0) fatal("T3: greedy below the exhaustive minimum");
            if (cost_cmp(&ev.m2w, &wr.cost) < 0) {
                mw = ev.m2w;
                ft->greedy_above++;
            }
            a3 = floor_checks(&ev, lam, 0);
        } else {
            /* A3 under OPTIMUS from what exists: M2 against M1, greedy M2w against M0 */
            if (cost_log2(&hr.m2) < l1 - ds - 1e-9) a3 |= 1;
            if (cost_log2(&wr.cost) < l0 - ds - 1e-9) a3 |= 4;
        }
        if (a3 & 7) ft->a3_findings++;
        lm2 = cost_log2(&hr.m2);
        lmw = cost_log2(&mw);
        rot = lm2 < lmw ? lm2 : lmw;
        positive = rot <= base_min - tau;
        state_string(wr.st, lam, as);
        printf("      M2 %7.2f (rotated %d of %d, mask %d, h %d, joins sliced in %d shapes; "
               "M1 - M2 %.3f) | every pair rotated: M2 %7.2f (h %d) | M2w greedy %7.2f (%s, "
               "h %d, %d steps, joins sliced in %d shapes)",
               lm2, popcount_int(hr.rm), lam, hr.rm, hr.h, hr.sliced, l1 - lm2,
               cost_log2(&hr.m2all), hr.hall, cost_log2(&wr.cost), as, wr.h, wr.steps,
               wr.sliced);
        if (have_ex) {
            char es[LS + 1];
            int cc = ev.aw_code;
            for (k = 0; k < lam; k++) {
                es[k] = (cc % 3) == PS_KEPT ? 'K' : (cc % 3) == PS_JOIN ? 'R' : 'P';
                cc /= 3;
            }
            es[lam] = '\0';
            printf(" | M2w exhaustive %7.2f (%s, h %d)", cost_log2(&ev.m2w), es, ev.aw_h);
        }
        printf(" | A3 under OPTIMUS: %s\n", (a3 & 7) ? "violated (heuristic-order finding)" : "ok");
        if (fam == FAM_A) {
            int ok = cost_cmp(&hr.m2all, &in->m1) > 0 && fabs(l1 - l0) < 0.1;
            printf("      P4: M2 (every pair rotated) - M1 = %.3f bits, |M1 - M0| = %.3f: %s\n",
                   cost_log2(&hr.m2all) - l1, fabs(l1 - l0), ok ? "holds" : "FAILS");
            if (!ok) ft->p4_bad++;
        }
        ft->exact++;
    }
    printf("      memory apex/slab (log2 elements / log2 bytes, per slice):");
    mem_print("M0", in->base.m0_mem);
    mem_print("M0*", in->base.star_mem);
    mem_print("M1", m1_mem);
    mem_print("M1w", in->whole0_mem);
    if (do_exact) {
        mem_print("M2", hr.mem);
        mem_print("M2w", wr.mem);
    }
    {
        Mem hj = in->sideJ_mem[0], wj = in->wholeJ_mem[0];
        mem_up(&hj, in->sideJ_mem[1]);
        mem_up(&hj, in->sideJ_mem[2]);
        mem_up(&hj, in->sideJ_mem[3]);
        mem_up(&wj, in->wholeJ_mem[1]);
        mem_print("all-join halves", hj);
        mem_print("all-join whole", wj);
    }
    printf("\n");

    ft->n++;
    if (floor_dec) ft->floor_dec++;
    if (do_exact) {
        printf("      class: %s; min(M0*, M1, M1w) - min(M2, M2w) = %.3f bits (tau %.2f)%s\n",
               positive ? "POSITIVE test met (instance)"
               : floor_dec ? "NEGATIVE (floor-decided; exact M2 / M2w agree)"
               : "NEGATIVE (exact M2 / M2w)",
               base_min - rot, tau, floor_dec && positive ? " - floor-decided yet positive" : "");
        if (positive) ft->positive++;
    } else {
        double bnd = lu2 < luw ? lu2 : luw;
        int bpos = bnd <= base_min - tau;
        printf("      class: %s; min(M0*, M1, M1w) - min(U2, Uw) = %.3f bits (tau %.2f)\n",
               floor_dec ? "NEGATIVE (floor-decided)"
               : bpos ? "POSITIVE by the all-join bound" : "UNRESOLVED",
               base_min - bnd, tau);
        if (!floor_dec && bpos) ft->bound_pos++;
        if (!floor_dec && !bpos) ft->unresolved++;
    }

    if (executed) {
        int tup[3], how = 0, ok = 0, r;
        unsigned long ref[2], sw[2];
        long p1b = t3_p1, p2b = t3_p2, b1 = t3_p1_bad, b2 = t3_p2_bad, skb = t3_skipped;
        char st[LS];
        Sors vs;
        Cost c;
        int h;

        if (!have_ex) fatal("T3: executed instance without tables");
        tup[0] = fam;
        tup[1] = size;
        tup[2] = seed;
        vs = tuple_stream(tup, 3, 2);
        instance_values(n, &vs);
        if (n->ne <= 30) {
            ref[0] = brute_fast(n, PRIME_A);
            ref[1] = brute_fast(n, PRIME_B);
            how = 1;
            if (n->ne <= 22 && (brute_value(n, PRIME_A) != ref[0] || brute_value(n, PRIME_B) != ref[1]))
                t3_ref_bad++;
            sw[0] = sweep_value(n, PRIME_A, &ok);
            if (ok) {
                sw[1] = sweep_value(n, PRIME_B, &ok);
                how = 3;
                if (sw[0] != ref[0] || sw[1] != ref[1]) t3_ref_bad++;
            }
        } else {
            ref[0] = sweep_value(n, PRIME_A, &ok);
            if (!ok) fatal("T3: no reference value (sweep too wide)");
            ref[1] = sweep_value(n, PRIME_B, &ok);
            how = 2;
        }
        /* 1: the unsliced tree */
        for (k = 0; k < lam; k++) st[k] = PS_KEPT;
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, &in->base.m0, "M0 tree", ref, pool, ring_pool);
        /* 2, 3: M1 and M1w */
        for (k = 0; k < lam; k++) st[k] = PS_REMOVED;
        h = t3_best_h(&tab, 1, st, &c);
        t3_exec(n, &tab, 1, st, h, &in->m1, "M1", ref, pool, ring_pool);
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, &in->m1w, "M1w", ref, pool, ring_pool);
        /* 4: M2 at its minimiser */
        for (k = 0; k < lam; k++) st[k] = (char)(((hr.rm >> k) & 1) ? PS_JOIN : PS_REMOVED);
        t3_exec(n, &tab, 1, st, hr.h, &hr.m2, "M2 minimiser", ref, pool, ring_pool);
        /* 5: M2w greedy, and exhaustive if different */
        for (k = 0; k < lam; k++) st[k] = wr.st[k];
        t3_exec(n, &tab, 0, st, wr.h, &wr.cost, "M2w greedy", ref, pool, ring_pool);
        if (cost_cmp(&ev.m2w, &wr.cost) != 0) {
            int cc = ev.aw_code;
            for (k = 0; k < lam; k++) {
                st[k] = (char)(cc % 3);
                cc /= 3;
            }
            t3_exec(n, &tab, 0, st, ev.aw_h, &ev.m2w, "M2w exhaustive", ref, pool, ring_pool);
        }
        /* 6: every pair rotated, halves and whole */
        for (k = 0; k < lam; k++) st[k] = PS_JOIN;
        h = t3_best_h(&tab, 1, st, &c);
        t3_exec(n, &tab, 1, st, h, &hr.m2all, "M2 every pair rotated", ref, pool, ring_pool);
        h = t3_best_h(&tab, 0, st, &c);
        t3_exec(n, &tab, 0, st, h, NIHIL, "M2w every pair rotated", ref, pool, ring_pool);
        r = (int)(t3_skipped - skb);
        printf("      executed: reference %lu %lu (%s); P1 %ld (red %ld) P2 %ld (red %ld); "
               "configurations not executed %d\n",
               ref[0], ref[1],
               how == 1 ? "enumeration" : how == 2 ? "sweep" : "enumeration = sweep",
               t3_p1 - p1b, t3_p1_bad - b1, t3_p2 - p2b, t3_p2_bad - b2, r);
        instance_free(n);
    }
    if (show_times) printf("      [%.1f s]\n", seconds_since(t0));
    fflush(stdout);
}

static void
run_t3 (
    Piscina *pool)
{
    static const int sizes_A[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const int sizes_BC[] = { 2, 3, 8, 12, 16, 24, 32 };
    static const int sizes_R3[] = { 16, 20, 24, 30, 40, 60, 100, 160 };
    Piscina *ring_pool = piscina_generare_dynamicum("d137-anuli", (memoriae_index)1 << 16);
    const char *only = getenv("D137_T3_FAM");
    int no_exec = getenv("D137_T3_SINE_EXSECUTIONE") != NIHIL;
    int fam, type, r, h, f, red = 0;

    init_counts();
    for (type = 0; type < 2; type++)
        for (r = 0; r <= FL; r++)
            for (h = -1; h <= r; h++)
                for (f = 0; f <= r; f++)
                    shape_big[type][r][h + 1][f] = shape_count(type, r, h, f);
    /* A2 again, for the bounds: N_type(h) = sum over shapes, lambda <= FL */
    for (type = 0; type < 2; type++)
        for (r = 1; r <= FL; r++)
            for (h = -1; h <= r; h++) {
                Cost one, tot, sum;
                cost_from_ul(&one, 1UL);
                surv_times(type, r, h, &one, &tot);
                cost_zero(&sum);
                for (f = 0; f <= r; f++) {
                    Cost v;
                    cost_from_ul(&v, binom[r][f]);
                    cost_mul_ul(&v, shape_big[type][r][h + 1][f]);
                    cost_add(&sum, &v);
                }
                if (cost_cmp(&tot, &sum) != 0) fatal("T3: survivor total differs from the shape counts");
            }
    wtab_clear();
    printf("costs log2 multiplications; OPTIMUS conatus %d semen %d limen 0 for every slice "
           "network; M0* conatus %d semen %d..%d\n\n",
           CONATUS_M0, SEMEN_BASE, CONATUS_STAR, SEMEN_BASE, SEMEN_BASE + NUM_STAR - 1);
    for (fam = FAM_A; fam <= FAM_R3; fam++) {
        const int *sizes;
        int nsizes, ix, seed;
        const char *fname = fam == FAM_A ? "A" : fam == FAM_B ? "B" : fam == FAM_C ? "C" : "R3";
        FamTally ft;
        long p1b = t3_p1, p2b = t3_p2, b1 = t3_p1_bad, b2 = t3_p2_bad, skb = t3_skipped;
        long rb = t3_ref_bad;
        clock_t t0 = clock();

        if (only != NIHIL && strcmp(only, fname) != 0) continue;
        memset(&ft, 0, sizeof(ft));
        if (fam == FAM_A) { sizes = sizes_A; nsizes = 11; }
        else if (fam == FAM_R3) { sizes = sizes_R3; nsizes = 8; }
        else { sizes = sizes_BC; nsizes = 7; }
        printf("=== family %s ===\n", fname);
        for (ix = 0; ix < nsizes; ix++) {
            double size_spread = 0.0, tau;
            int executed;

            for (seed = 0; seed < 3; seed++) {
                Inst *in = &inst[seed];
                int tup[3];
                Sors s;

                tup[0] = fam;
                tup[1] = sizes[ix];
                tup[2] = seed;
                s = structure_stream(tup, 3);
                if (fam == FAM_A) gen_A(&in->net, sizes[ix]);
                else if (fam == FAM_B) gen_BC(&in->net, sizes[ix], 0, &s);
                else if (fam == FAM_C) gen_BC(&in->net, sizes[ix], 1, &s);
                else gen_R3(&in->net, sizes[ix], &s, &in->info);
                count_diagonals(&in->net);
                check_net(&in->net);
                if (in->net.npair < 1) fatal("T3: an instance without a crossing pair");
                t3_first(in, pool);
                if (in->base.spread > size_spread) size_spread = in->base.spread;
                piscina_vacare(pool);
            }
            tau = 2.0 * size_spread > 1.0 ? 2.0 * size_spread : 1.0;
            executed = !no_exec && (fam == FAM_A ? sizes[ix] <= 5
                                    : fam == FAM_R3 ? sizes[ix] <= 30 : sizes[ix] <= 3);
            for (seed = 0; seed < 3; seed++) {
                t3_second(fam, fname, sizes[ix], seed, &inst[seed], tau, executed, &ft,
                          pool, ring_pool);
                piscina_vacare(pool);
            }
        }
        printf("  family %s: instances %d; floor-decided %d; exact M2 / M2w on %d; POSITIVE "
               "test met on %d; positive by bound %d; UNRESOLVED %d; join-decided %d; A3 "
               "violations under OPTIMUS %d; exhaustive M2w below greedy on %d\n",
               fname, ft.n, ft.floor_dec, ft.exact, ft.positive, ft.bound_pos, ft.unresolved,
               ft.join_dec, ft.a3_findings, ft.greedy_above);
        if (fam == FAM_A)
            printf("  P4 (family A): %s (%d of %d instances fail)\n",
                   ft.p4_bad == 0 ? "holds" : "FAILS", ft.p4_bad, ft.n);
        else
            printf("  P5 (family %s, every instance floor-decided): %s (%d of %d floor-decided)\n",
                   fname, ft.floor_dec == ft.n ? "holds" : "FAILS", ft.floor_dec, ft.n);
        printf("  P1 %ld (red %ld); P2 %ld (red %ld); configurations not executed %ld; "
               "reference disagreements %ld\n",
               t3_p1 - p1b, t3_p1_bad - b1, t3_p2 - p2b, t3_p2_bad - b2, t3_skipped - skb,
               t3_ref_bad - rb);
        if (show_times) printf("  [time %s: %.1f s]\n", fname, seconds_since(t0));
        printf("\n");
        fflush(stdout);
    }
    red = (t3_p1_bad != 0) + (t3_p2_bad != 0) + (t3_ref_bad != 0);
    printf("T3 execution checks: P1 %ld (red %ld), P2 %ld (red %ld), reference disagreements "
           "%ld: %s\n", t3_p1, t3_p1_bad, t3_p2, t3_p2_bad, t3_ref_bad,
           red == 0 ? "ALL GREEN" : "RED");
    piscina_destruere(ring_pool);
    if (red != 0) exit(1);
}

int
main (void)
{
    Piscina *pool = piscina_generare_dynamicum("d137", (memoriae_index)1 << 24);
    const char *pars = getenv("D137_PARS");

    show_times = getenv("D137_TEMPORA") != NIHIL;
    show_lines = getenv("D137_LINEAE") != NIHIL;
    if (pars != NIHIL && strcmp(pars, "t2") == 0) {
        printf("KNOTAPEL DEMO 137 - T2: positive-control search on the registered grid\n");
        run_t2(pool);
        piscina_destruere(pool);
        return 0;
    }
    if (pars != NIHIL && strcmp(pars, "t3") == 0) {
        printf("KNOTAPEL DEMO 137 - T3: family measurements\n");
        run_t3(pool);
        piscina_destruere(pool);
        return 0;
    }
    if (pars != NIHIL && strcmp(pars, "t1") == 0) {
        printf("KNOTAPEL DEMO 137 - T1: machinery, oracles, DP checks, grid timing\n");
        run_t1(pool);
        piscina_destruere(pool);
        return 0;
    }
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
