#!/usr/bin/env python3
"""Independent oracle for Demo 137 (G3: rotated slicing).

Written from plan.md only ("Definitions", "Analytic claims", "T1 conventions"
C1-C6); main.c was not read.  Python 3, standard library only.

    python3 oracle_d137.py DUMPFILE      check a dump (plan C6)
    python3 oracle_d137.py --selftest    internal consistency on own networks

Output: one line per check
    OK name key ...
    MISMATCH name key expected got
    SKIP name key reason
and a last line  ORACLE: N checks, M mismatches[, S skips].
Exit status 1 if any mismatch, 2 on a malformed dump, 0 otherwise.
"""

import sys
import time
import random
from fractions import Fraction
from math import comb

# ----------------------------------------------------------------------
# limits (a check over a limit is reported as SKIP, never hangs)
# ----------------------------------------------------------------------

MAX_BRUTE_EDGES = 22        # 2^edges table entries for value checks
MAX_DP_TENSORS = 14         # subset DP: 3^n steps
DP_WORK_BUDGET = 4 * 10 ** 8  # sum of 3^n over the DPs of one quantity
MAX_SURV_ENUM = 10          # 4^lambda tuples enumerated directly up to here
MAX_SURV_LAMBDA = 64


def popc(x):
    return bin(x).count("1")


def submasks(m):
    s = m
    while True:
        yield s
        if s == 0:
            break
        s = (s - 1) & m


# ----------------------------------------------------------------------
# mu formulas (plan "Definitions" -> "Per-bit states")
# ----------------------------------------------------------------------

def mu_rows(lam, h, d):
    # mu_h(d) = sum_{i=d..h} (-1)^i C(lam-d, i-d) 2^(lam-i)
    return sum((-1) ** i * comb(lam - d, i - d) * 2 ** (lam - i)
               for i in range(d, h + 1))


def mu_cols(lam, h, d):
    # mu'_h(d) = sum_{i=h+1..lam, d<=lam-i} (-1)^i C(lam-d, i) 2^i
    return sum((-1) ** i * comb(lam - d, i) * 2 ** i
               for i in range(h + 1, lam + 1) if d <= lam - i)


def shape_count_rows(r, h, f):
    # Nr(r, h, f) = 2^f sum_{d=f..h, mu_h(d)!=0} C(r-f, d-f)     (C3)
    return 2 ** f * sum(comb(r - f, d - f) for d in range(f, h + 1)
                        if d <= r and mu_rows(r, h, d) != 0)


def shape_count_cols(r, h, f):
    # Nc(r, h, f) = 2^f sum_{d=f..r, mu'_h(d)!=0} C(r-f, d-f)    (C3)
    return 2 ** f * sum(comb(r - f, d - f) for d in range(f, r + 1)
                        if mu_cols(r, h, d) != 0)


_hist_cache = {}


def tuple_histogram(lam):
    """Direct enumeration of the 4^lam basis tuples: hist[d] = number of
    tuples with d non-special positions (state 0 is the special one)."""
    if lam in _hist_cache:
        return _hist_cache[lam]
    hist = [0] * (lam + 1)
    digits = [0] * lam
    n = 4 ** lam
    d = 0
    for _ in range(n):
        hist[d] += 1
        # increment the base-4 counter, tracking d incrementally
        j = 0
        while j < lam:
            if digits[j] == 3:
                digits[j] = 0
                d -= 1
                j += 1
            else:
                if digits[j] == 0:
                    d += 1
                digits[j] += 1
                break
    _hist_cache[lam] = hist
    return hist


def survivors(lam, h, enumerate_tuples=True):
    """(nrows, ncols): surviving 4^lam tuples for rows (mu) and columns
    (mu')."""
    if enumerate_tuples:
        hist = tuple_histogram(lam)
    else:
        hist = [comb(lam, d) * 3 ** d for d in range(lam + 1)]
    nr = sum(hist[d] for d in range(lam + 1) if mu_rows(lam, h, d) != 0)
    nc = sum(hist[d] for d in range(lam + 1) if mu_cols(lam, h, d) != 0)
    return nr, nc


# ----------------------------------------------------------------------
# per-bit state tables (plan "Definitions"; bit-pair index 2*first+second)
# ----------------------------------------------------------------------

# rows: bottom states on (y, v); index 0 is the special direction a
ROWS_BOTTOM = [
    [1, 0, 0, 1],    # a  = |00> + |11>   join
    [1, 0, 0, -1],   # Z  = |00> - |11>   join
    [0, 1, 0, 0],    # |01>               fixing
    [0, 0, 1, 0],    # |10>               fixing
]
# rows: top states on (x, u) = (s (x) s) bottom, as the plan lists them:
# a -> a, Z -> -Z, |01> -> -|10>, |10> -> -|01>
ROWS_TOP = [
    [1, 0, 0, 1],
    [-1, 0, 0, 1],
    [0, 0, -1, 0],
    [0, -1, 0, 0],
]
ROWS_NORM = [2, 2, 1, 1]

# columns: the same state on Left (x, y) and Right (u, v); index 0 = sigma
COLS_STATE = [
    [0, 1, -1, 0],   # sigma = |01> - |10>  join (y = not x, sign)
    [1, 0, 0, 0],    # |00>                 fixing
    [0, 0, 0, 1],    # |11>                 fixing
    [0, 1, 1, 0],    # X = |01> + |10>      join
]
COLS_NORM = [2, 1, 1, 2]

DEFAULT_TABLES = {
    "rows_top": ROWS_TOP, "rows_bottom": ROWS_BOTTOM, "rows_norm": ROWS_NORM,
    "cols_left": COLS_STATE, "cols_right": COLS_STATE,
    "cols_norm": COLS_NORM,
}


def s_tensor_s(vec):
    """(s (x) s) vec with s = [0 1; -1 0]."""
    s = [[0, 1], [-1, 0]]
    out = [0] * 4
    for p in range(2):
        for q in range(2):
            out[2 * p + q] = sum(s[p][i] * s[q][j] * vec[2 * i + j]
                                 for i in range(2) for j in range(2))
    return out


# ----------------------------------------------------------------------
# networks
# ----------------------------------------------------------------------

class FormatError(Exception):
    pass


class Net(object):
    def __init__(self, name):
        self.name = name
        self.nt = 0
        self.quad = []
        self.edges = []     # (a, b)
        self.pairs = []     # (d1, d2) edge numbers
        self.vals = {}      # tensor -> list of entries
        self.expects = []   # list of token lists (after EXPECT)

    # -- structure ------------------------------------------------------

    def finish(self):
        """Validate and derive the structure used by every check."""
        nt = self.nt
        if len(self.quad) != nt:
            raise FormatError("%s: Q has %d entries, T says %d"
                              % (self.name, len(self.quad), nt))
        for q in self.quad:
            if q not in (0, 1, 2, 3):
                raise FormatError("%s: bad quadrant %r" % (self.name, q))
        self.kind = []
        for i, (a, b) in enumerate(self.edges):
            if not (0 <= a < nt and 0 <= b < nt):
                raise FormatError("%s: edge %d has a bad tensor" %
                                  (self.name, i))
            if a == b:
                raise FormatError("%s: edge %d is a self loop (unsupported)"
                                  % (self.name, i))
            qs = frozenset((self.quad[a], self.quad[b]))
            if len(qs) == 1:
                k = "intra"
            elif qs == frozenset((0, 1)):
                k = "top"
            elif qs == frozenset((2, 3)):
                k = "bottom"
            elif qs == frozenset((0, 2)):
                k = "left"
            elif qs == frozenset((1, 3)):
                k = "right"
            elif qs == frozenset((0, 3)):
                k = "tlbr"
            else:
                k = "trbl"
            self.kind.append(k)
        used = set()
        # ends of pair k: x in TL, v in BR (edge d1); u in TR, y in BL (d2)
        self.px, self.pv, self.pu, self.py = [], [], [], []
        for k, (d1, d2) in enumerate(self.pairs):
            for d in (d1, d2):
                if not 0 <= d < len(self.edges):
                    raise FormatError("%s: pair %d names a bad edge"
                                      % (self.name, k))
                if d in used:
                    raise FormatError("%s: edge %d is in two pairs"
                                      % (self.name, d))
                used.add(d)
            if self.kind[d1] != "tlbr" or self.kind[d2] != "trbl":
                raise FormatError(
                    "%s: pair %d: d1 must be a TL-BR edge and d2 a TR-BL "
                    "edge (got %s, %s)" % (self.name, k, self.kind[d1],
                                           self.kind[d2]))
            a, b = self.edges[d1]
            if self.quad[a] == 0:
                self.px.append(a)
                self.pv.append(b)
            else:
                self.px.append(b)
                self.pv.append(a)
            a, b = self.edges[d2]
            if self.quad[a] == 1:
                self.pu.append(a)
                self.py.append(b)
            else:
                self.pu.append(b)
                self.py.append(a)
        self.lam = len(self.pairs)
        self.paired = used
        self.unpaired = [i for i, k in enumerate(self.kind)
                         if k in ("tlbr", "trbl") and i not in used]
        cnt = lambda kk: sum(1 for k in self.kind if k == kk)
        self.o_rows = cnt("left") + cnt("right") + len(self.unpaired)
        self.o_cols = cnt("top") + cnt("bottom") + len(self.unpaired)
        self.legs = [[] for _ in range(nt)]
        for i, (a, b) in enumerate(self.edges):
            self.legs[a].append(i)
            self.legs[b].append(i)
        for t, v in self.vals.items():
            if not 0 <= t < nt:
                raise FormatError("%s: V names tensor %d" % (self.name, t))
            if len(v) != 1 << len(self.legs[t]):
                raise FormatError(
                    "%s: tensor %d has %d legs but %d entries"
                    % (self.name, t, len(self.legs[t]), len(v)))
        self.has_values = len(self.vals) > 0
        if self.has_values and len(self.vals) != nt:
            raise FormatError("%s: V lines for %d of %d tensors"
                              % (self.name, len(self.vals), nt))


def parse_dump(text):
    """Returns (nets, surv_records).  Line based (plan C6)."""
    nets = []
    surv = []
    cur = None
    lines = text.split("\n")
    i = 0
    n = len(lines)

    def ints(tokens, what):
        try:
            return [int(t) for t in tokens]
        except ValueError:
            raise FormatError("line %d: bad integer in %s" % (i, what))

    while i < n:
        tok = lines[i].split()
        i += 1
        if not tok or tok[0].startswith("#"):
            continue
        key = tok[0]
        if key == "SURV":
            if len(tok) != 5:
                raise FormatError("line %d: SURV needs 4 numbers" % i)
            surv.append(tuple(ints(tok[1:], "SURV")))
            continue
        if key == "NET":
            if cur is not None:
                raise FormatError("line %d: NET inside a block" % i)
            if len(tok) < 2:
                raise FormatError("line %d: NET without a name" % i)
            cur = Net("_".join(tok[1:]))
            continue
        if cur is None:
            raise FormatError("line %d: %r outside a NET block" % (i, key))
        if key == "T":
            cur.nt = ints(tok[1:2], "T")[0]
        elif key == "Q":
            cur.quad = ints(tok[1:], "Q")
        elif key == "E":
            ne = ints(tok[1:2], "E")[0]
            for _ in range(ne):
                while i < n and not lines[i].split():
                    i += 1
                if i >= n:
                    raise FormatError("%s: E list truncated" % cur.name)
                e = ints(lines[i].split(), "edge")
                i += 1
                if len(e) != 2:
                    raise FormatError("line %d: an edge is two tensors" % i)
                cur.edges.append((e[0], e[1]))
        elif key == "PAIRS":
            lam = ints(tok[1:2], "PAIRS")[0]
            for _ in range(lam):
                while i < n and not lines[i].split():
                    i += 1
                if i >= n:
                    raise FormatError("%s: PAIRS list truncated" % cur.name)
                e = ints(lines[i].split(), "pair")
                i += 1
                if len(e) != 2:
                    raise FormatError("line %d: a pair is two edges" % i)
                cur.pairs.append((e[0], e[1]))
        elif key == "V":
            v = ints(tok[1:], "V")
            if len(v) < 2 or len(v) != 2 + v[1]:
                raise FormatError("line %d: V count does not match" % i)
            if v[0] in cur.vals:
                raise FormatError("line %d: tensor %d given twice"
                                  % (i, v[0]))
            cur.vals[v[0]] = v[2:]
        elif key == "EXPECT":
            cur.expects.append(tok[1:])
        elif key == "END":
            cur.finish()
            nets.append(cur)
            cur = None
        else:
            raise FormatError("line %d: unknown record %r" % (i, key))
    if cur is not None:
        raise FormatError("%s: block without END" % cur.name)
    return nets, surv


def dump_net(net, expects):
    """The C6 text of a network (used by the self-test round trip)."""
    out = ["NET %s" % net.name, "T %d" % net.nt,
           "Q " + " ".join(str(q) for q in net.quad),
           "E %d" % len(net.edges)]
    out += ["%d %d" % e for e in net.edges]
    out.append("PAIRS %d" % len(net.pairs))
    out += ["%d %d" % p for p in net.pairs]
    for t in sorted(net.vals):
        out.append("V %d %d %s" % (t, len(net.vals[t]),
                                   " ".join(str(v) for v in net.vals[t])))
    for e in expects:
        out.append("EXPECT " + " ".join(str(x) for x in e))
    out.append("END")
    return "\n".join(out) + "\n"


# ----------------------------------------------------------------------
# subset DP (plan "Methods", M0opt)
# ----------------------------------------------------------------------

class TooLarge(Exception):
    pass


_dp_cache = {}
_dp_work = [0]


def dp_cost(n, edges):
    """Cost of the optimal pairwise contraction tree of n tensors joined by
    binary edges: exact DP over tensor subsets, outer products allowed, step
    cost 2^|open(A) u open(B)|, open(S) = edges with exactly one end in S.
    n <= 1 costs 0."""
    if n <= 1:
        return 0
    key = (n, tuple(sorted((a, b) if a < b else (b, a) for a, b in edges)))
    if key in _dp_cache:
        return _dp_cache[key]
    if n > MAX_DP_TENSORS:
        raise TooLarge("%d tensors over the DP limit %d"
                       % (n, MAX_DP_TENSORS))
    _dp_work[0] += 3 ** n
    if _dp_work[0] > DP_WORK_BUDGET:
        raise TooLarge("DP work budget exhausted")
    masks = [0] * n
    for i, (a, b) in enumerate(edges):
        masks[a] ^= 1 << i
        masks[b] ^= 1 << i
    size = 1 << n
    opn = [0] * size
    for s in range(1, size):
        low = s & -s
        opn[s] = opn[s ^ low] ^ masks[low.bit_length() - 1]
    cost = [0] * size
    for s in range(3, size):
        if s & (s - 1) == 0:
            continue
        low = s & -s
        rest = s ^ low
        best = -1
        sub = (rest - 1) & rest     # A = low | sub, B = s ^ A nonempty
        while True:
            a = low | sub
            b = s ^ a
            c = cost[a] + cost[b] + (1 << popc(opn[a] | opn[b]))
            if best < 0 or c < best:
                best = c
            if sub == 0:
                break
            sub = (sub - 1) & rest
        cost[s] = best
    _dp_cache[key] = cost[size - 1]
    return cost[size - 1]


def all_sequences_cost(n, edges):
    """Minimum over every sequence of pairwise contractions, by plain
    recursion over the current list of clusters (no DP table): the check of
    dp_cost for small n."""
    masks = [0] * n
    for i, (a, b) in enumerate(edges):
        masks[a] ^= 1 << i
        masks[b] ^= 1 << i

    def rec(clusters):
        if len(clusters) <= 1:
            return 0
        best = None
        m = len(clusters)
        for i in range(m):
            for j in range(i + 1, m):
                step = 1 << popc(clusters[i] | clusters[j])
                rest = [clusters[k] for k in range(m) if k != i and k != j]
                rest.append(clusters[i] ^ clusters[j])
                c = step + rec(rest)
                if best is None or c < best:
                    best = c
        return best

    return rec(masks)


# ----------------------------------------------------------------------
# costs of the methods (plan C1, C3)
# ----------------------------------------------------------------------

class Costs(object):
    def __init__(self, net):
        self.net = net
        self.lam = net.lam
        self.full = (1 << net.lam) - 1
        self.other = [e for i, e in enumerate(net.edges)
                      if i not in net.paired]
        # halves: tensors and internal edges
        self.half = {}
        for name, quads in (("top", (0, 1)), ("bot", (2, 3)),
                            ("left", (0, 2)), ("right", (1, 3))):
            ids = [t for t in range(net.nt) if net.quad[t] in quads]
            idx = dict((t, k) for k, t in enumerate(ids))
            internal = [(idx[a], idx[b]) for a, b in net.edges
                        if a in idx and b in idx]
            self.half[name] = (len(ids), idx, internal)
        self._side = {}
        self._whole = {}
        self._m2 = None
        self._m2w = None

    # -- slice networks (C1) -------------------------------------------

    def joins(self, form, k):
        """The two join edges of pair k: rows -> (x-u top, y-v bottom);
        columns -> (x-y left, u-v right)."""
        n = self.net
        if form == "rows":
            return (n.px[k], n.pu[k]), (n.py[k], n.pv[k])
        return (n.px[k], n.py[k]), (n.pu[k], n.pv[k])

    def side(self, name, jmask):
        """top(J), bot(J), left(J), right(J): the half's tensors and
        internal edges plus its joins of J; every other cut edge deleted."""
        key = (name, jmask)
        if key in self._side:
            return self._side[key]
        cnt, idx, internal = self.half[name]
        edges = list(internal)
        form = "rows" if name in ("top", "bot") else "cols"
        which = 0 if name in ("top", "left") else 1
        for k in range(self.lam):
            if jmask >> k & 1:
                a, b = self.joins(form, k)[which]
                edges.append((idx[a], idx[b]))
        c = dp_cost(cnt, edges)
        self._side[key] = c
        return c

    def whole(self, form, kmask, jmask):
        """rows(K, J) / cols(K, J): the whole network with the pairs of K
        intact, the pairs of J reconnected as joins, every other pair
        deleted; side edges and unpaired diagonals stay."""
        key = (form, kmask, jmask)
        if key in self._whole:
            return self._whole[key]
        n = self.net
        edges = list(self.other)
        for k in range(self.lam):
            if kmask >> k & 1:
                edges.append(n.edges[n.pairs[k][0]])
                edges.append(n.edges[n.pairs[k][1]])
            elif jmask >> k & 1:
                e1, e2 = self.joins(form, k)
                edges.append(e1)
                edges.append(e2)
        c = dp_cost(n.nt, edges)
        self._whole[key] = c
        return c

    # -- plain methods --------------------------------------------------

    def m0opt(self):
        return dp_cost(self.net.nt, self.net.edges)

    def m1(self):
        n = self.net
        rows = 2 ** (n.o_rows + 2 * self.lam) * (
            self.side("top", 0) + self.side("bot", 0) + 1)
        cols = 2 ** (n.o_cols + 2 * self.lam) * (
            self.side("left", 0) + self.side("right", 0) + 1)
        return min(rows, cols)

    def m1w(self):
        # 4^lambda * (network with the 2 lambda paired diagonals deleted)
        n = self.net
        return 4 ** self.lam * dp_cost(n.nt, self.other)

    # -- rotated, halves form ------------------------------------------

    def _best_split(self, rmask, fmask, factor, fn):
        """min over G, F in G in R, of factor^|G - F| * fn(R - G)."""
        best = None
        free = rmask & ~fmask
        for dm in submasks(free):          # dm = G - F
            c = factor ** popc(dm) * fn(rmask & ~(fmask | dm))
            if best is None or c < best:
                best = c
        return best

    def m2_table(self):
        """{(R, h): M2(R, h)} for every subset R and h = -1 .. |R|."""
        if self._m2 is not None:
            return self._m2
        n = self.net
        lam = self.lam
        tab = {}
        for rmask in submasks(self.full):
            r = popc(rmask)
            sums_rows = [0] * (r + 1)   # by f: sum_F (T_top + T_bot + 1)
            sums_cols = [0] * (r + 1)
            for fmask in submasks(rmask):
                f = popc(fmask)
                tt = self._best_split(rmask, fmask, 2,
                                      lambda j: self.side("top", j))
                tb = self._best_split(rmask, fmask, 2,
                                      lambda j: self.side("bot", j))
                tl = self._best_split(rmask, fmask, 2,
                                      lambda j: self.side("left", j))
                tr = self._best_split(rmask, fmask, 2,
                                      lambda j: self.side("right", j))
                sums_rows[f] += tt + tb + 1
                sums_cols[f] += tl + tr + 1
            pre_rows = 2 ** (n.o_rows + 2 * (lam - r))
            pre_cols = 2 ** (n.o_cols + 2 * (lam - r))
            for h in range(-1, r + 1):
                rows = sum(shape_count_rows(r, h, f) * sums_rows[f]
                           for f in range(r + 1))
                cols = sum(shape_count_cols(r, h, f) * sums_cols[f]
                           for f in range(r + 1))
                tab[(rmask, h)] = pre_rows * rows + pre_cols * cols
        self._m2 = tab
        return tab

    def m2(self):
        return min(self.m2_table().values())

    # -- rotated, whole form -------------------------------------------

    def m2w_table(self):
        """{(K, P, R, h): M2w} over the 3^lambda assignments, h = -1..|R|."""
        if self._m2w is not None:
            return self._m2w
        tab = {}
        for kmask in submasks(self.full):
            for rmask in submasks(self.full & ~kmask):
                pmask = self.full & ~kmask & ~rmask
                r = popc(rmask)
                sums_rows = [0] * (r + 1)
                sums_cols = [0] * (r + 1)
                for fmask in submasks(rmask):
                    f = popc(fmask)
                    sums_rows[f] += self._best_split(
                        rmask, fmask, 4,
                        lambda j: self.whole("rows", kmask, j))
                    sums_cols[f] += self._best_split(
                        rmask, fmask, 4,
                        lambda j: self.whole("cols", kmask, j))
                pre = 4 ** popc(pmask)
                for h in range(-1, r + 1):
                    rows = sum(shape_count_rows(r, h, f) * sums_rows[f]
                               for f in range(r + 1))
                    cols = sum(shape_count_cols(r, h, f) * sums_cols[f]
                               for f in range(r + 1))
                    tab[(kmask, pmask, rmask, h)] = pre * (rows + cols)
        self._m2w = tab
        return tab

    def m2w(self):
        return min(self.m2w_table().values())

    def m2w_nokept(self):
        return min(v for (k, p, r, h), v in self.m2w_table().items()
                   if k == 0)


# ----------------------------------------------------------------------
# values: brute force and the slicing identity A1 (exact arithmetic)
# ----------------------------------------------------------------------

def half_table(net, tids, open_edges):
    """Brute force: contract the tensors tids with the edges open_edges left
    open.  Returns a list indexed by the assignment of open_edges (bit i =
    value of open_edges[i]); internal edges are summed."""
    tset = set(tids)
    oset = set(open_edges)
    internal = []
    for i, (a, b) in enumerate(net.edges):
        ina, inb = a in tset, b in tset
        if ina and inb:
            internal.append(i)
        elif ina or inb:
            if i not in oset:
                raise ValueError("edge %d leaves the half but is not open"
                                 % i)
    local = list(open_edges) + internal
    nl = len(local)
    if nl > MAX_BRUTE_EDGES:
        raise TooLarge("%d edges over the brute-force limit %d"
                       % (nl, MAX_BRUTE_EDGES))
    pos = dict((e, k) for k, e in enumerate(local))
    prod = None
    for t in tids:
        legs = net.legs[t]          # ascending edge number, last fastest
        nleg = len(legs)
        weight = [0] * nl
        for j, e in enumerate(legs):
            weight[pos[e]] += 1 << (nleg - 1 - j)
        idx = [0]
        for k in range(nl):         # doubling: idx[m] for all local masks
            w = weight[k]
            idx = idx + [x + w for x in idx]
        v = net.vals[t]
        if prod is None:
            prod = [v[x] for x in idx]
        else:
            prod = [p * v[x] for p, x in zip(prod, idx)]
    if prod is None:
        prod = [1] * (1 << nl)
    no = len(open_edges)
    if nl == no:
        return prod
    table = [0] * (1 << no)
    omask = (1 << no) - 1
    for m, p in enumerate(prod):
        table[m & omask] += p
    return table


def brute_value(net):
    return half_table(net, list(range(net.nt)), [])[0]


def _transform(vec, lam, mat):
    """Apply the 4x4 matrix mat (rows = basis states, columns = bit-pair
    index) at every base-4 digit of the index of vec."""
    for j in range(lam):
        stride = 4 ** j
        new = [0] * len(vec)
        block = stride * 4
        for base in range(0, len(vec), block):
            for off in range(stride):
                b0 = base + off
                o0 = vec[b0]
                o1 = vec[b0 + stride]
                o2 = vec[b0 + 2 * stride]
                o3 = vec[b0 + 3 * stride]
                for k in range(4):
                    m = mat[k]
                    new[b0 + k * stride] = (m[0] * o0 + m[1] * o1 +
                                            m[2] * o2 + m[3] * o3)
        vec = new
    return vec


def a1_sums(net, tables=None):
    """The slicing identity from its linear-algebra definition.  Returns
    (brute, {h: sliced sum as a Fraction}) for h = -1 .. lambda, all pairs
    rotated.  Each half is contracted by brute force with every crossing leg
    open; non-pair crossing legs are summed plainly; the pair legs are
    paired with the per-bit basis states."""
    if tables is None:
        tables = DEFAULT_TABLES
    lam = net.lam
    npair = 4 ** lam
    # swap the two bits of every pair: index (d2, d1) <-> (d1, d2)
    swap = [0] * npair
    for pm in range(npair):
        s = 0
        for k in range(lam):
            g = pm >> (2 * k) & 3
            s |= ((g >> 1) | ((g & 1) << 1)) << (2 * k)
        swap[pm] = s
    # tuple index -> (d, product of norms)
    def tuple_classes(norm):
        cls = []
        for b in range(npair):
            d = 0
            nn = 1
            for k in range(lam):
                g = b >> (2 * k) & 3
                if g:
                    d += 1
                nn *= norm[g]
            cls.append((d, nn))
        return cls

    acc = {}
    brute = None
    for form in ("rows", "cols"):
        if form == "rows":
            side_a = [t for t in range(net.nt) if net.quad[t] in (0, 1)]
            side_b = [t for t in range(net.nt) if net.quad[t] in (2, 3)]
            mat_a, mat_b = tables["rows_top"], tables["rows_bottom"]
            norm = tables["rows_norm"]
        else:
            side_a = [t for t in range(net.nt) if net.quad[t] in (0, 2)]
            side_b = [t for t in range(net.nt) if net.quad[t] in (1, 3)]
            mat_a, mat_b = tables["cols_left"], tables["cols_right"]
            norm = tables["cols_norm"]
        sa = set(side_a)
        crossing = [i for i, (a, b) in enumerate(net.edges)
                    if (a in sa) != (b in sa)]
        others = [i for i in crossing if i not in net.paired]
        # open legs: the plain ones first, then per pair (d1, d2) with d1 on
        # the low bit of its 2-bit group
        open_edges = list(others)
        for d1, d2 in net.pairs:
            open_edges.append(d1)
            open_edges.append(d2)
        ta = half_table(net, side_a, open_edges)
        tb = half_table(net, side_b, open_edges)
        val = sum(x * y for x, y in zip(ta, tb))
        if brute is None:
            brute = val
        elif brute != val:
            raise AssertionError("rows and columns cuts disagree on the "
                                 "plain value")
        no = len(others)
        # digit of pair k as a 2-bit group g = bit(d1) + 2 bit(d2).
        #   rows: Top on (x, u): index 2 x + u = 2 bit(d1) + bit(d2) -> swap
        #         Bottom on (y, v): 2 y + v = 2 bit(d2) + bit(d1)   -> g
        #   cols: Left on (x, y): 2 x + y = 2 bit(d1) + bit(d2)     -> swap
        #         Right on (u, v): 2 u + v = 2 bit(d2) + bit(d1)    -> g
        cls = tuple_classes(norm)
        sums = {}
        for o in range(1 << no):
            va = [0] * npair
            vb = [0] * npair
            for pm in range(npair):
                m = o | (pm << no)
                va[swap[pm]] = ta[m]
                vb[pm] = tb[m]
            va = _transform(va, lam, mat_a)
            vb = _transform(vb, lam, mat_b)
            for b in range(npair):
                p = va[b] * vb[b]
                if p:
                    c = cls[b]
                    sums[c] = sums.get(c, 0) + p
        acc[form] = sums
    result = {}
    for h in range(-1, lam + 1):
        tot = Fraction(0)
        for (d, nn), s in acc["rows"].items():
            w = mu_rows(lam, h, d)
            if w:
                tot += Fraction(w * s, nn)
        for (d, nn), s in acc["cols"].items():
            w = mu_cols(lam, h, d)
            if w:
                tot += Fraction(w * s, nn)
        result[h] = tot
    return brute, result


# ----------------------------------------------------------------------
# reporting
# ----------------------------------------------------------------------

class Report(object):
    def __init__(self, quiet=False):
        self.checks = 0
        self.mismatches = 0
        self.skips = 0
        self.quiet = quiet

    def ok(self, name, key, *rest):
        self.checks += 1
        if not self.quiet:
            print(" ".join(["OK", name, key] + [str(r) for r in rest]))

    def mismatch(self, name, key, expected, got):
        self.checks += 1
        self.mismatches += 1
        print("MISMATCH %s %s %s %s" % (name, key, expected, got))

    def skip(self, name, key, reason):
        self.skips += 1
        print("SKIP %s %s %s" % (name, key, reason))

    def compare(self, name, key, expected, got):
        if expected == got:
            self.ok(name, key, got)
        else:
            self.mismatch(name, key, expected, got)

    def summary(self):
        s = "ORACLE: %d checks, %d mismatches" % (self.checks,
                                                 self.mismatches)
        if self.skips:
            s += ", %d skips" % self.skips
        print(s)


def check_surv(rep, rec):
    lam, h, nrows, ncols = rec
    key = "%d %d" % (lam, h)
    if lam < 0 or lam > MAX_SURV_LAMBDA or h < -1 or h > lam:
        rep.skip("SURV", key, "lambda or h out of range")
        return
    direct = lam <= MAX_SURV_ENUM
    nr, nc = survivors(lam, h, direct)
    how = "enumerated" if direct else "binomial(no-enumeration)"
    if (nr, nc) == (nrows, ncols):
        rep.ok("SURV", key, nr, nc, how)
    else:
        rep.mismatch("SURV", key, "%d,%d" % (nrows, ncols),
                     "%d,%d" % (nr, nc))


def check_net(rep, net):
    name = net.name
    costs = Costs(net)
    _dp_work[0] = 0
    brute = None
    brute_err = None
    a1 = None
    if net.has_values:
        try:
            brute, a1 = a1_sums(net)
            plain = brute_value(net)
            if plain != brute:
                rep.mismatch(name, "BRUTE-internal", plain, brute)
        except TooLarge as e:
            brute_err = str(e)
            try:
                brute = brute_value(net)
            except TooLarge:
                brute = None
    for exp in net.expects:
        if not exp:
            rep.skip(name, "EXPECT", "empty")
            continue
        key = exp[0]
        try:
            args = [int(x) for x in exp[1:]]
        except ValueError:
            rep.skip(name, key, "non-integer argument")
            continue
        try:
            if key == "BRUTE" and len(args) == 2:
                k = "BRUTE %d" % args[0]
                if not net.has_values:
                    rep.skip(name, k, "no V lines")
                elif brute is None:
                    rep.skip(name, k, brute_err or "too large")
                else:
                    rep.compare(name, k, args[1], brute % args[0])
            elif key == "M0OPT" and len(args) == 1:
                rep.compare(name, key, args[0], costs.m0opt())
            elif key == "M1" and len(args) == 1:
                rep.compare(name, key, args[0], costs.m1())
            elif key == "M1W" and len(args) == 1:
                rep.compare(name, key, args[0], costs.m1w())
            elif key == "M2" and len(args) == 1:
                rep.compare(name, key, args[0], costs.m2())
            elif key == "M2W" and len(args) == 1:
                rep.compare(name, key, args[0], costs.m2w())
            elif key == "M2ALL" and len(args) == 2:
                k = "M2ALL %d" % args[0]
                tab = costs.m2_table()
                if (costs.full, args[0]) not in tab:
                    rep.skip(name, k, "h out of range")
                else:
                    rep.compare(name, k, args[1], tab[(costs.full, args[0])])
            elif key == "M2WALL" and len(args) == 2:
                k = "M2WALL %d" % args[0]
                tab = costs.m2w_table()
                kk = (0, 0, costs.full, args[0])
                if kk not in tab:
                    rep.skip(name, k, "h out of range")
                else:
                    rep.compare(name, k, args[1], tab[kk])
            else:
                rep.skip(name, key, "unknown key or wrong argument count")
        except TooLarge as e:
            rep.skip(name, " ".join(exp[:-1]), str(e))
    if net.has_values:
        if a1 is None:
            rep.skip(name, "A1", brute_err or "too large")
        else:
            for h in range(-1, net.lam + 1):
                if a1[h] == brute:
                    rep.ok(name, "A1", h)
                else:
                    rep.mismatch(name, "A1 %d" % h, brute, a1[h])


def run_dump(path):
    with open(path) as f:
        text = f.read()
    try:
        nets, surv = parse_dump(text)
    except FormatError as e:
        print("FORMAT ERROR: %s" % e)
        return 2
    rep = Report()
    for rec in surv:
        check_surv(rep, rec)
    for net in nets:
        check_net(rep, net)
    rep.summary()
    return 1 if rep.mismatches else 0


# ----------------------------------------------------------------------
# self-test
# ----------------------------------------------------------------------

def build_net(rng, name, q, lam, s_top=0, s_bot=0, s_left=0, s_right=0,
              u_tlbr=0, u_trbl=0, extra_intra=0, lo=0, hi=65535):
    """A small network with a quadrant structure: q tensors per quadrant on
    a path, side bundles, lam crossing pairs, unpaired diagonals.  Tensor
    ids, edge order and edge orientation are shuffled."""
    nt = 4 * q
    ids = list(range(nt))
    rng.shuffle(ids)
    quad_of = [0] * nt
    members = [[], [], [], []]
    for k, t in enumerate(ids):
        quad_of[t] = k // q
        members[k // q].append(t)
    edges = []      # (a, b, tag)
    for qq in range(4):
        for j in range(q - 1):
            edges.append((members[qq][j], members[qq][j + 1], None))
        for _ in range(extra_intra):
            if q >= 2:
                a, b = rng.sample(members[qq], 2)
                edges.append((a, b, None))
    pick = lambda qq: rng.choice(members[qq])
    for _ in range(s_top):
        edges.append((pick(0), pick(1), None))
    for _ in range(s_bot):
        edges.append((pick(2), pick(3), None))
    for _ in range(s_left):
        edges.append((pick(0), pick(2), None))
    for _ in range(s_right):
        edges.append((pick(1), pick(3), None))
    for k in range(lam):
        edges.append((pick(0), pick(3), ("d1", k)))
        edges.append((pick(1), pick(2), ("d2", k)))
    for _ in range(u_tlbr):
        edges.append((pick(0), pick(3), None))
    for _ in range(u_trbl):
        edges.append((pick(1), pick(2), None))
    rng.shuffle(edges)
    net = Net(name)
    net.nt = nt
    net.quad = quad_of
    d1 = [None] * lam
    d2 = [None] * lam
    for i, (a, b, tag) in enumerate(edges):
        if rng.random() < 0.5:
            a, b = b, a
        net.edges.append((a, b))
        if tag is not None:
            if tag[0] == "d1":
                d1[tag[1]] = i
            else:
                d2[tag[1]] = i
    perm = list(range(lam))
    rng.shuffle(perm)
    net.pairs = [(d1[k], d2[perm[k]]) for k in range(lam)]
    deg = [0] * nt
    for a, b in net.edges:
        deg[a] += 1
        deg[b] += 1
    for t in range(nt):
        net.vals[t] = [rng.randint(lo, hi) for _ in range(1 << deg[t])]
    net.finish()
    return net


def selftest():
    rep = Report()
    rng = random.Random(137)
    t_start = time.time()

    # -- the state tables as the plan states them -----------------------
    for k in range(4):
        if s_tensor_s(ROWS_BOTTOM[k]) == ROWS_TOP[k]:
            rep.ok("tables", "rows-top=(s(x)s)bottom", k)
        else:
            rep.mismatch("tables", "rows-top=(s(x)s)bottom %d" % k,
                         s_tensor_s(ROWS_BOTTOM[k]), ROWS_TOP[k])
        n2r = sum(x * x for x in ROWS_BOTTOM[k])
        n2c = sum(x * x for x in COLS_STATE[k])
        rep.compare("tables", "rows-norm %d" % k, ROWS_NORM[k], n2r)
        rep.compare("tables", "cols-norm %d" % k, COLS_NORM[k], n2c)

    # -- survivors: enumeration, binomial, shape totals (A2) -------------
    for lam in range(0, 8):
        for h in range(-1, lam + 1):
            e = survivors(lam, h, True)
            b = survivors(lam, h, False)
            rep.compare("surv", "enum=binomial %d %d" % (lam, h), b, e)
            sr = sum(comb(lam, f) * shape_count_rows(lam, h, f)
                     for f in range(lam + 1))
            sc = sum(comb(lam, f) * shape_count_cols(lam, h, f)
                     for f in range(lam + 1))
            rep.compare("surv", "shapes-sum %d %d" % (lam, h), e, (sr, sc))
    rep.compare("surv", "rows(3,2)=28 (consilium/formula.py)", 28,
                survivors(3, 2)[0])

    # -- DP against every contraction sequence ---------------------------
    for trial in range(60):
        n = rng.randint(2, 5)
        ne = rng.randint(0, 9)
        edges = []
        for _ in range(ne):
            a, b = rng.sample(range(n), 2)
            edges.append((a, b))
        rep.compare("dp", "all-sequences n=%d e=%d #%d" % (n, ne, trial),
                    all_sequences_cost(n, edges), dp_cost(n, edges))

    # -- networks ---------------------------------------------------------
    specs = [
        # name, q, lam, kwargs
        ("gadget-l1", 1, 1, {}),
        ("gadget-l2", 1, 2, {}),
        ("gadget-l3", 1, 3, {}),
        ("gadget-l2-sides", 1, 2, dict(s_top=1, s_bot=1, s_left=1,
                                       s_right=1)),
        ("gadget-l1-top", 1, 1, dict(s_top=1)),
        ("gadget-l2-left2", 1, 2, dict(s_left=2, s_bot=1)),
        ("gadget-l2-unpaired", 1, 2, dict(u_tlbr=1, s_top=1)),
        ("gadget-l0-sides", 1, 0, dict(s_top=1, s_bot=1, s_left=1,
                                       s_right=1, u_tlbr=1)),
        ("q2-l2-unpaired", 2, 2, dict(s_top=1, s_left=1, u_tlbr=1)),
        ("q2-l1-unpaired2", 2, 1, dict(s_bot=1, s_right=1, u_tlbr=1,
                                       u_trbl=1)),
        ("gadget-l4", 1, 4, {}),
        ("gadget-l4-sides", 1, 4, dict(s_top=1, s_right=1)),
        ("q2-l3-big", 2, 3, dict(s_top=1, s_bot=1, s_left=1, s_right=1,
                                 u_tlbr=1, u_trbl=1)),
    ]
    nets = []
    largest = (None, 0.0)
    for name, q, lam, kw in specs:
        for rep_i in range(2):
            signed = rep_i == 1
            nm = name + ("-signed" if signed else "")
            net = build_net(rng, nm, q, lam,
                            lo=-9 if signed else 0,
                            hi=9 if signed else 65535, **kw)
            t0 = time.time()
            selftest_net(rep, net)
            dt = time.time() - t0
            print("TIME %s tensors=%d edges=%d lambda=%d %.2fs"
                  % (nm, net.nt, len(net.edges), net.lam, dt))
            if dt > largest[1]:
                largest = (nm, dt)
            if not signed:
                nets.append(net)

    # -- plants: A1 must turn red on a wrong state table -----------------
    plant_net = nets[2]     # gadget-l3
    plants = {}
    t = dict(DEFAULT_TABLES)
    t["rows_top"] = [ROWS_TOP[0], [1, 0, 0, -1], ROWS_TOP[2], ROWS_TOP[3]]
    plants["Z-top-sign"] = t
    t = dict(DEFAULT_TABLES)
    t["rows_top"] = [ROWS_TOP[0], ROWS_TOP[1], ROWS_TOP[3], ROWS_TOP[2]]
    plants["01/10-not-swapped"] = t
    t = dict(DEFAULT_TABLES)
    t["rows_top"] = [ROWS_TOP[0], ROWS_TOP[1], [0, 0, 1, 0], [0, 1, 0, 0]]
    plants["fixing-sign"] = t
    t = dict(DEFAULT_TABLES)
    t["cols_right"] = [[0, -1, 1, 0]] + COLS_STATE[1:]
    plants["sigma-sign"] = t
    t = dict(DEFAULT_TABLES)
    t["cols_norm"] = [2, 1, 1, 1]
    plants["X-norm"] = t
    for pname, tables in sorted(plants.items()):
        brute, sums = a1_sums(plant_net, tables)
        bad = [h for h in sorted(sums) if sums[h] != brute]
        if bad:
            rep.ok("plant", pname, "red at h=" + ",".join(str(h)
                                                         for h in bad))
        else:
            rep.mismatch("plant", pname, "A1 red", "A1 stayed green")

    # -- round trip through the dump format, with one planted EXPECT ------
    text = "# self-test dump\nSURV 3 2 28 %d\nSURV 12 5 %d %d\n" % (
        survivors(3, 2)[1], survivors(12, 5, False)[0],
        survivors(12, 5, False)[1])
    wrong_total = 0
    for net in nets[:10]:
        c = Costs(net)
        b = brute_value(net)
        exp = [("BRUTE", 4294967291, b % 4294967291),
               ("BRUTE", 2147483647, b % 2147483647),
               ("M0OPT", c.m0opt()), ("M1", c.m1()), ("M1W", c.m1w()),
               ("M2", c.m2()), ("M2W", c.m2w())]
        for h in range(-1, net.lam + 1):
            exp.append(("M2ALL", h, c.m2_table()[(c.full, h)]))
            exp.append(("M2WALL", h, c.m2w_table()[(0, 0, c.full, h)]))
        text += dump_net(net, exp)
    # planted: the first network again, every cost off by one and a wrong
    # value
    net = nets[1]
    c = Costs(net)
    b = brute_value(net)
    wrong = [("BRUTE", 2147483647, (b + 1) % 2147483647),
             ("M0OPT", c.m0opt() + 1), ("M1", c.m1() - 1),
             ("M1W", c.m1w() + 1), ("M2", c.m2() + 1), ("M2W", c.m2w() - 1),
             ("M2ALL", 0, c.m2_table()[(c.full, 0)] + 1),
             ("M2WALL", 1, c.m2w_table()[(0, 0, c.full, 1)] + 1)]
    wrong_total = len(wrong)
    planted_text = dump_net(net, wrong).replace(
        "NET " + net.name, "NET planted") + "SURV 3 2 27 37\n"
    wrong_total += 1
    sub = Report(quiet=True)
    nets2, surv2 = parse_dump(text)
    for rec in surv2:
        check_surv(sub, rec)
    for n2 in nets2:
        check_net(sub, n2)
    if sub.mismatches == 0 and sub.skips == 0 and sub.checks > 0:
        rep.ok("roundtrip", "dump-parse-check", "%d checks" % sub.checks)
    else:
        rep.mismatch("roundtrip", "dump-parse-check", "0 mismatches",
                     "%d mismatches, %d skips" % (sub.mismatches,
                                                  sub.skips))
    print("--- planted dump: the MISMATCH lines below are expected ---")
    sub = Report(quiet=True)
    nets2, surv2 = parse_dump(planted_text)
    for rec in surv2:
        check_surv(sub, rec)
    for n2 in nets2:
        check_net(sub, n2)
    print("--- end of planted dump ---")
    rep.compare("roundtrip", "planted-mismatches", wrong_total,
                sub.mismatches)

    print("LARGEST %s %.2fs; total %.2fs" % (largest[0], largest[1],
                                             time.time() - t_start))
    print("SELFTEST " + ("PASS" if rep.mismatches == 0 else "FAIL"))
    rep.summary()
    return 1 if rep.mismatches else 0


def selftest_net(rep, net):
    name = net.name
    lam = net.lam
    _dp_work[0] = 0
    # A1 for every h, from the linear-algebra definition
    brute, sums = a1_sums(net)
    rep.compare(name, "brute(halves)=brute(plain)", brute_value(net), brute)
    for h in range(-1, lam + 1):
        if sums[h] == brute:
            rep.ok(name, "A1", h)
        else:
            rep.mismatch(name, "A1 %d" % h, brute, sums[h])
    c = Costs(net)
    m0 = c.m0opt()
    m1 = c.m1()
    m1w = c.m1w()
    m2t = c.m2_table()
    m2wt = c.m2w_table()
    m2 = c.m2()
    m2w = c.m2w()
    # M2 at R empty = M1
    rep.compare(name, "M2(R=0)=M1", m1, min(m2t[(0, -1)], m2t[(0, 0)]))
    # M2w all kept = M0opt (both h), all plain = M1w (both h)
    rep.compare(name, "M2W(all-kept)=M0OPT", (m0, m0),
                (m2wt[(c.full, 0, 0, -1)], m2wt[(c.full, 0, 0, 0)]))
    rep.compare(name, "M2W(all-plain)=M1W", (m1w, m1w),
                (m2wt[(0, c.full, 0, -1)], m2wt[(0, c.full, 0, 0)]))
    # A3b
    for label, v in (("M1", m1), ("M1W", m1w)):
        if m0 <= v:
            rep.ok(name, "M0OPT<=" + label, m0, v)
        else:
            rep.mismatch(name, "M0OPT<=" + label, "<= %d" % v, m0)
    if m2 <= m1:
        rep.ok(name, "M2<=M1", m2, m1)
    else:
        rep.mismatch(name, "M2<=M1", "<= %d" % m1, m2)
    if m2w <= min(m0, m1w):
        rep.ok(name, "M2W<=min(M0OPT,M1W)", m2w, min(m0, m1w))
    else:
        rep.mismatch(name, "M2W<=min(M0OPT,M1W)", "<= %d" % min(m0, m1w),
                     m2w)
    # A3 (floor), in integers: X >= Y - Delta_s  <=>  X 4^lam >= Y minN
    minn = min(sum(survivors(lam, h, False)) for h in range(-1, lam + 1))
    four = 4 ** lam
    for label, x, y in (("M2>=M1-Delta", m2, m1),
                        ("M2W(no-kept)>=M1W-Delta", c.m2w_nokept(), m1w),
                        ("M2W>=M0OPT-Delta", m2w, m0)):
        if x * four >= y * minn:
            rep.ok(name, "A3 " + label, x, y)
        else:
            rep.mismatch(name, "A3 " + label, ">= %d*%d/%d" % (y, minn,
                                                               four), x)
    # DP against every contraction sequence on the small slice networks
    if net.nt <= 5:
        n = net.nt
        cases = [("whole", n, net.edges)]
        for k in range(min(lam, 2)):
            edges = list(c.other)
            e1, e2 = c.joins("rows", k)
            edges += [e1, e2]
            cases.append(("rows-join-%d" % k, n, edges))
            edges = list(c.other)
            e1, e2 = c.joins("cols", k)
            edges += [e1, e2]
            cases.append(("cols-join-%d" % k, n, edges))
        for label, nn, edges in cases:
            rep.compare(name, "dp=all-sequences " + label,
                        all_sequences_cost(nn, edges), dp_cost(nn, edges))


def main(argv):
    if len(argv) != 2:
        print(__doc__)
        return 2
    if argv[1] == "--selftest":
        return selftest()
    return run_dump(argv[1])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
