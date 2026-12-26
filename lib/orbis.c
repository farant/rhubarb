/* orbis.c - strata lata mundi generati; vide orbis.h et
 * lib/orbis.worklog.md */
#include "orbis.h"

#define SEMEN_LARVAE      0x1001
#define SEMEN_NODI        0x2002
#define SEMEN_CRISTAE     0x3003
#define SEMEN_CALCIS      0x4004
#define SEMEN_COLLIUM     0x5005
#define SEMEN_CONTINENTIS 0x6006
#define SEMEN_VENAE       0x7007
#define SEMEN_FLEXUS      0x8008

/* VENA: quo iuga currunt. Quisque nodus montanus iugum UNUM emittit,
 * ad vicinum in directione venae loci: ita catenae parallelae cum
 * vallibus inter eas oriuntur, non craticula */
hic_manens constans s32 VENAE[IV][II] = {
    { I, ZEPHYRUM }, { I, I }, { ZEPHYRUM, I }, { -I, I }
};

/* p in cellam lateris 'latus' (> 0) et partem [0, FIXUS_UNUM)
 * dividere; negativa deorsum */
interior vacuum
_dividere (
    s32  p,
    s32  latus,
    s32* cella,
    s32* pars)
{
    s32 q = p / latus;

    si (p % latus < ZEPHYRUM)
    {
        q--;
    }
    *cella  = q;
    *pars   = (s32)(((s64)(p - q * latus) * FIXUS_UNUM) / latus);
}

interior i32
_semen (
    constans OrbisMundus* mundus,
                     i32  additum)
{
    redde (i32)((i64)mundus->semen * 0x9E3779B1u) + additum;
}

/* strepitus valoris lenis in plano sine fine: [0, FIXUS_UNUM) */
interior s32
_strepitus (
    s32 x,
    s32 z,
    s32 latus,
    i32 semen)
{
    s32 cx;
    s32 c_z;
    s32 tx;
    s32 t_z;
    s32 a;
    s32 b;

    _dividere(x, latus, &cx, &tx);
    _dividere(z, latus, &c_z, &t_z);
    tx   = fixus_duc(fixus_duc(tx, tx), III * FIXUS_UNUM - II * tx);
    t_z  = fixus_duc(fixus_duc(t_z, t_z), III * FIXUS_UNUM - II * t_z);
    a  = fixus_misce(fixus_fortuitum((i32)cx, (i32)c_z, semen),
        fixus_fortuitum((i32)(cx + I), (i32)c_z, semen), tx);
    b  = fixus_misce(fixus_fortuitum((i32)cx, (i32)(c_z + I), semen),
        fixus_fortuitum((i32)(cx + I), (i32)(c_z + I), semen), tx);
    redde fixus_misce(a, b, t_z);
}

/* summa octavarum (latus dimidiatur, pondus dimidiatur):
 * [0, FIXUS_UNUM) */
interior s32
_moles (
    s32 x,
    s32 z,
    s32 latus,
    s32 octavae,
    i32 semen)
{
    s64 summa   = ZEPHYRUM;
    s64 pondus  = FIXUS_UNUM;
    s64 totum   = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < octavae && latus >= I; k++)
    {
        summa  += (s64)_strepitus(x, z, latus, semen + (i32)k * 131u)
            * pondus;
        totum   += pondus;
        pondus  /= II;
        latus   /= II;
    }
    redde totum > ZEPHYRUM ? (s32)(summa / totum) : ZEPHYRUM;
}

/* nodus regionis (rx, r_z): locus in unitatibus mundi et vis
 * (0: non montanus .. FIXUS_UNUM) */
interior s32
_nodus (
    constans OrbisMundus* mundus,
                     s32  rx,
                     s32  r_z,
                     s64* x,
                     s64* z)
{
    constans OrbisFormula* f      = &mundus->formula;
                      s32  latus  = f->regio * ORBIS_CELLA;
                      i32  s      = _semen(mundus, SEMEN_NODI);
                      s32  larva;

    /* nodus intra dimidium medium regionis: iuga numquam nimis
     * brevia nec recta ut craticula */
    *x = (s64)rx * latus + latus / IV + (s64)fixus_duc(
        fixus_fortuitum((i32)rx, (i32)r_z, s), latus / II);
    *z = (s64)r_z * latus + latus / IV + (s64)fixus_duc(
        fixus_fortuitum((i32)rx, (i32)r_z, s + I), latus / II);
    /* larva lata: montes in catenas per plures regiones coeunt */
    larva = _moles(rx, r_z, IV, II, _semen(mundus, SEMEN_LARVAE));
    redde fixus_gradatio(f->montium_limen,
        f->montium_limen + FIXUS_UNUM / VI, larva);
}

/* elevatio ex segmento (a -> b) cum viribus va, vb, in puncto p;
 * 'latitudo' in unitatibus. Segmentum longitudinis 0: punctum */
interior s32
_iugum (
    s64 px,
    s64 p_z,
    s64 a_x,
    s64 a_z,
    s64 b_x,
    s64 b_z,
    s32 va,
    s32 vb,
    s64 calx,
    s32 latitudo)
{
    s64 dx         = b_x - a_x;
    s64 d_z        = b_z - a_z;
    s64 quadratum  = dx * dx + d_z * d_z;
    s64 t          = ZEPHYRUM;   /* 0 .. FIXUS_UNUM secundum iugum */
    s64 qx;
    s64 q_z;
    s64 distantia;
    s32 casus_lenis;

    si (quadratum > ZEPHYRUM)
    {
        t = ((px - a_x) * dx + (p_z - a_z) * d_z) * FIXUS_UNUM
            / quadratum;
        si (t < ZEPHYRUM)
        {
            t = ZEPHYRUM;
        }
        si (t > FIXUS_UNUM)
        {
            t = FIXUS_UNUM;
        }
    }
    qx         = px - (a_x + dx * t / FIXUS_UNUM);
    q_z        = p_z - (a_z + d_z * t / FIXUS_UNUM);
    distantia  = (s64)fixus_radix((i64)(qx * qx + q_z * q_z)) + calx;
    si (distantia < ZEPHYRUM)
    {
        distantia = ZEPHYRUM;
    }
    si (distantia >= latitudo)
    {
        redde ZEPHYRUM;
    }
    /* 1 in crista, 0 in pede; lenis in utroque (sine plica in pede
     * et sine acie recta in crista: cacumina ex strepitu cristae et
     * ex parte quadrata altitudinis veniunt) */
    casus_lenis = (s32)((latitudo - distantia) * FIXUS_UNUM / latitudo);
    casus_lenis = fixus_duc(fixus_duc(casus_lenis, casus_lenis),
        III * FIXUS_UNUM - II * casus_lenis);
    redde fixus_duc(casus_lenis, fixus_misce(va, vb, (s32)t));
}

OrbisMundus
orbis_mundus (
    s64 semen)
{
    OrbisMundus m;

    m.semen                     = semen;
    m.formula.regio             = CL;
    m.formula.iugi_latitudo     = LXVI;
    m.formula.montium_limen     = (FIXUS_UNUM * LIV) / C;
    m.formula.montis_altitudo   = CDXX;
    m.formula.collium_altitudo  = IX;
    m.formula.continens         = DCXL;
    m.formula.maris_limen       = (FIXUS_UNUM * XL) / C;
    m.formula.maris_profundum   = XL;
    m.formula.plani_altitudo    = XVIII;
    redde m;
}

s32
orbis_terra (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z)
{
    redde _moles(cella_x, cella_z, mundus->formula.continens, IV,
        _semen(mundus, SEMEN_CONTINENTIS));
}

/* quantum terra hic montes ferre potest: 0 in mari et in litore,
 * FIXUS_UNUM paulo intra terram */
interior s32
_solidum (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z)
{
    s32 limen = mundus->formula.maris_limen;

    redde fixus_gradatio(limen + FIXUS_UNUM / L,
        limen + FIXUS_UNUM / VIII,
        orbis_terra(mundus, cella_x, cella_z));
}

s32
orbis_elevatio (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z)
{
    constans OrbisFormula* f         = &mundus->formula;
                      s32  latitudo  = f->iugi_latitudo * ORBIS_CELLA;
                      s64  px = (s64)cella_x * ORBIS_CELLA
                               + ORBIS_CELLA / II;
                      s64 p_z = (s64)cella_z * ORBIS_CELLA
                               + ORBIS_CELLA / II;
                      s64 calx;
                      s32 rx;
                      s32 r_z;
                      s32 pars;
                      s32 summa = ZEPHYRUM;
                      s32 crista;
                      s32 j;
                      s32 k;

    _dividere(cella_x, f->regio, &rx, &pars);
    _dividere(cella_z, f->regio, &r_z, &pars);
    /* CALCES: distantia strepitu movetur, ut latera montis costas et
     * valles habeant, non conum levem */
    calx = ((s64)_moles(cella_x, cella_z, XX, II,
        _semen(mundus, SEMEN_CALCIS)) - FIXUS_DIMIDIUM)
        * latitudo / (II * FIXUS_UNUM);
    /* FLEXUS: locus ipse strepitu lento movetur, ut crista serpat
     * neque recta inter nodos currat */
    px += ((s64)_moles(cella_x, cella_z, XLVIII, II,
        _semen(mundus, SEMEN_FLEXUS)) - FIXUS_DIMIDIUM)
        * latitudo / FIXUS_UNUM;
    p_z += ((s64)_moles(cella_x, cella_z, XLVIII, II,
        _semen(mundus, SEMEN_FLEXUS) + 977u) - FIXUS_DIMIDIUM)
        * latitudo / FIXUS_UNUM;
    per (j = -II; j <= II; j++)
    {
        per (k = -II; k <= II; k++)
        {
            s32 vena;
            s64 a_x;
            s64 a_z;
            s64 b_x;
            s64 b_z;
            s32 va = _nodus(mundus, rx + k, r_z + j, &a_x, &a_z);
            s32 vb;
            s32 e;

            si (va == ZEPHYRUM)
            {
                perge;
            }
            /* nodus solus: cacumen unum */
            e = _iugum(px, p_z, a_x, a_z, a_x, a_z, va, va, calx,
                latitudo);
            summa = e > summa ? e : summa;
            /* iugum unum, secundum venam loci (lente vertitur) */
            vena = (_moles(rx + k, r_z + j, VII, II,
                _semen(mundus, SEMEN_VENAE)) * VIII / FIXUS_UNUM) % IV;
            vb = _nodus(mundus, rx + k + VENAE[vena][ZEPHYRUM],
                r_z + j + VENAE[vena][I], &b_x, &b_z);
            si (vb > ZEPHYRUM)
            {
                e = _iugum(px, p_z, a_x, a_z, b_x, b_z, va, vb, calx,
                    latitudo);
                summa = e > summa ? e : summa;
            }
        }
    }
    si (summa == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    /* CRISTA: cacumina et sellae secundum iugum */
    crista = _moles(cella_x, cella_z, XXVI, II,
        _semen(mundus, SEMEN_CRISTAE));
    summa  = fixus_duc(summa, (FIXUS_UNUM * LV) / C
        + fixus_duc(crista, (FIXUS_UNUM * XLV) / C));
    redde fixus_duc(summa, _solidum(mundus, cella_x, cella_z));
}

s32
orbis_altitudo (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z)
{
    constans OrbisFormula* f = &mundus->formula;
                      s32  terra = orbis_terra(mundus, cella_x,
                               cella_z);
                      s32 elevatio;
                      s32 colles;
                      s32 solidum;
                      s64 h;

    si (terra < f->maris_limen)
    {
        /* fundus: a litore (0) ad mare altum lenis */
        s32 t = fixus_gradatio(f->maris_limen - FIXUS_UNUM / V,
            f->maris_limen, terra);

        redde -(s32)(((s64)(FIXUS_UNUM - t) * f->maris_profundum));
    }
    /* planum: a litore surgit, deinde aequum */
    h = (s64)fixus_gradatio(f->maris_limen,
        f->maris_limen + FIXUS_UNUM / IV, terra) * f->plani_altitudo;
    solidum  = _solidum(mundus, cella_x, cella_z);
    colles   = _moles(cella_x, cella_z, XXII, II,
        _semen(mundus, SEMEN_COLLIUM)) - FIXUS_DIMIDIUM;
    h       += (s64)fixus_duc(colles, solidum) * II
        * f->collium_altitudo;
    elevatio = orbis_elevatio(mundus, cella_x, cella_z);
    /* montes: pars linearis (pedes lati) et pars quadrata (cacumina
     * ardua) */
    h += (s64)(elevatio / II + fixus_duc(elevatio, elevatio) / II)
        * f->montis_altitudo;
    si (h < ZEPHYRUM)
    {
        h = ZEPHYRUM;      /* colles terram sub mare non mergunt */
    }
    redde (s32)h;
}

OrbisTegula*
orbis_tegulam_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x,
                     s32  z)
{
    memoriae_index cellae = (memoriae_index)ORBIS_TEGULA_LATUS
                          * ORBIS_TEGULA_LATUS;
      OrbisTegula* t;
              s32  j;
              s32  k;

    si (!piscina || !mundus)
    {
        redde NIHIL;
    }
    t = (OrbisTegula*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisTegula), VIII);
    si (!t)
    {
        redde NIHIL;
    }
    t->x = x;
    t->z = z;
    t->elevatio = (s32*)piscina_allocare_ordinatum(piscina,
        cellae * magnitudo(s32), VIII);
    t->altitudo = (s32*)piscina_allocare_ordinatum(piscina,
        cellae * magnitudo(s32), VIII);
    si (!t->elevatio || !t->altitudo)
    {
        redde NIHIL;
    }
    per (j = ZEPHYRUM; j < ORBIS_TEGULA_LATUS; j++)
    {
        per (k = ZEPHYRUM; k < ORBIS_TEGULA_LATUS; k++)
        {
            s32 cx   = x * ORBIS_TEGULA_LATUS + k;
            s32 c_z  = z * ORBIS_TEGULA_LATUS + j;

            t->elevatio[j * ORBIS_TEGULA_LATUS + k] =
                orbis_elevatio(mundus, cx, c_z);
            t->altitudo[j * ORBIS_TEGULA_LATUS + k] =
                orbis_altitudo(mundus, cx, c_z);
        }
    }
    redde t;
}
