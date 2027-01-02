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
#define SEMEN_AQUAE       0x8009
#define SEMEN_ASPERITATIS 0x800a
#define SEMEN_PRATI       0x800b
#define SEMEN_INSULAE     0x800c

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

s32
orbis_moles (
    s32 x,
    s32 z,
    s32 latus,
    s32 octavae,
    i32 semen)
{
    redde latus > ZEPHYRUM ? _moles(x, z, latus, octavae, semen)
        : ZEPHYRUM;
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

    m.semen                          = semen;
    m.campus                         = NIHIL;
    m.formula.regio                  = CL;
    m.formula.iugi_latitudo          = LXVI;
    m.formula.montium_limen          = (FIXUS_UNUM * LIV) / C;
    m.formula.montis_altitudo        = CDXX;
    m.formula.collium_altitudo       = IX;
    m.formula.continens              = DCXL;
    m.formula.maris_limen            = (FIXUS_UNUM * XL) / C;
    m.formula.maris_profundum        = XL;
    m.formula.plani_altitudo         = XVIII;
    m.formula.terrae_clivus          = C;
    m.formula.asperitas              = II;
    m.formula.fluminis_limen         = D;
    m.formula.fluminis_latitudo      = III;
    m.formula.fluminis_latissimum    = XL;
    m.formula.fluminis_clivus        = CC;
    m.formula.lapsus_minimus         = I;
    m.formula.lapsus_maximus         = IV;
    m.formula.lapsus_summus          = XII;
    m.formula.lacus_profundum        = V;
    m.formula.lacus_cellae           = XII;
    m.formula.lacus_summum           = X;
    m.formula.insulae_latus          = 2048;
    m.formula.vallis_clivus          = XII;
    m.formula.caloris_medium         = FIXUS_UNUM * LXII / C;
    m.formula.latitudinis_cellae     = 16384;
    m.formula.altitudinis_unitates   = DCC;
    m.formula.arborum_limen          = FIXUS_UNUM * XXX / C;
    m.formula.nivis_limen            = FIXUS_UNUM * XII / C;
    m.formula.expositionis_radius    = VIII;
    m.formula.expositionis_unitates  = XXX;
    m.formula.paludis_umor           = FIXUS_UNUM * LXXXII / C;
    m.formula.prati_limen            = FIXUS_UNUM * LVI / C;
    m.formula.litoris_latitudo       = II;
    m.formula.litoris_altitudo       = VI;
    m.formula.rupis_clivus           = X;
    redde m;
}

s32
orbis_terra (
    constans OrbisMundus* mundus,
                     s32  cella_x,
                     s32  cella_z)
{
    s32 terra  = _moles(cella_x, cella_z, mundus->formula.continens,
        IV, _semen(mundus, SEMEN_CONTINENTIS));
    s32 radius = mundus->formula.insulae_latus / II;
    s64 d;

    si (radius <= ZEPHYRUM)
    {
        redde terra;
    }
    /* insula: ad oram terra in mare cadit; ora strepitu flexa */
    d  = (s64)fixus_radix((i64)((s64)cella_x * cella_x
        + (s64)cella_z * cella_z));
    d += ((s64)_moles(cella_x, cella_z, XCVI, II,
        _semen(mundus, SEMEN_INSULAE)) - FIXUS_DIMIDIUM) * radius
        / (II * FIXUS_UNUM);
    si (d >= radius)
    {
        redde ZEPHYRUM;
    }
    redde fixus_duc(terra, FIXUS_UNUM - fixus_gradatio(
        radius * LXXV / C, radius * XCVII / C, (s32)d));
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
                      s32  terra;
                      s32  elevatio;
                      s32  colles;
                      s32  solidum;
                      s64  h;

    si (mundus->campus)
    {
        constans OrbisCampus* campus  = mundus->campus;
                         s32  c_x     = cella_x - campus->x0;
                         s32  c_z     = cella_z - campus->z0;

        redde c_x < ZEPHYRUM || c_z < ZEPHYRUM || c_x >= campus->latus
            || c_z >= campus->latus
            ? -f->maris_profundum * FIXUS_UNUM
            : campus->altitudo[c_z * campus->latus + c_x];
    }
    terra = orbis_terra(mundus, cella_x, cella_z);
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
    /* clivus continentis: aquae viam ad mare dat */
    h += (s64)(terra - f->maris_limen) * f->terrae_clivus
        * FIXUS_UNUM / (FIXUS_UNUM - f->maris_limen);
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
    h += (s64)(_moles(cella_x, cella_z, III, I,
        _semen(mundus, SEMEN_ASPERITATIS)) - FIXUS_DIMIDIUM) * II
        * f->asperitas;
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


/* ==================================================
 * AQUA
 * ================================================== */

hic_manens constans s32 VICINI[VIII][II] = {
    { I, ZEPHYRUM }, { I, I }, { ZEPHYRUM, I }, { -I, I },
    { -I, ZEPHYRUM }, { -I, -I }, { ZEPHYRUM, -I }, { I, -I }
};

b32
orbis_fluxus_vicinus (
    s32  f,
    s32* gressus_x,
    s32* gressus_z)
{
    si (f < ZEPHYRUM || f >= VIII || !gressus_x || !gressus_z)
    {
        redde FALSUM;
    }
    *gressus_x = VICINI[f][ZEPHYRUM];
    *gressus_z = VICINI[f][I];
    redde VERUM;
}

/* ACERVUS: cellae ordine librae (ima prima); pares ordine ingressus,
 * ut exitus in omni machina idem sit. Clavis librae et ingressum simul
 * tenet: comparatio acervum solum legit, non campos insulae */
nomen structura {
    i64* claves;
    s32* cellae;
    s32  numerus;
} Acervus;

/* ingressus in [0, FIXUS_UNUM): bita XVI ima */
interior i64
_clavis (
    s32 libra,
    s32 ingressus)
{
    redde ((i64)((s64)libra + (s64)2147483647 + I) << XVI)
        | (i64)(i32)ingressus;
}

interior vacuum
_acervo_addere (
    Acervus* a,
        i64  clavis,
        s32  cella)
{
    i64* claves  = a->claves;
    s32* cellae  = a->cellae;
    s32  k       = a->numerus++;

    dum (k > ZEPHYRUM)
    {
        s32 pater = (k - I) / II;

        si (clavis >= claves[pater])
        {
            frange;
        }
        claves[k]  = claves[pater];
        cellae[k]  = cellae[pater];
        k          = pater;
    }
    claves[k] = clavis;
    cellae[k] = cella;
}

interior s32
_acervo_demere (
    Acervus* a)
{
    i64* claves   = a->claves;
    s32* cellae   = a->cellae;
    s32  prima    = cellae[ZEPHYRUM];
    s32  numerus  = --a->numerus;
    i64  clavis   = claves[numerus];
    s32  ultima   = cellae[numerus];
    s32  k        = ZEPHYRUM;

    per (;;)
    {
        s32 filius = k * II + I;

        si (filius >= numerus)
        {
            frange;
        }
        si (   filius + I < numerus
            && claves[filius + I] < claves[filius])
        {
            filius++;
        }
        si (claves[filius] >= clavis)
        {
            frange;
        }
        claves[k]  = claves[filius];
        cellae[k]  = cellae[filius];
        k          = filius;
    }
    si (numerus > ZEPHYRUM)
    {
        claves[k] = clavis;
        cellae[k] = ultima;
    }
    redde prima;
}

interior s32*
_numeros_allocare (
    Piscina* piscina,
        s32  cellae)
{
    redde (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)cellae * magnitudo(s32), VIII);
}

/* lacus numerare: cellae ubi aqua stat, per pelves; parvi et vadosi
 * non numerantur */
interior vacuum
_lacus_numerare (
    constans OrbisMundus* mundus,
               OrbisAqua* a,
            constans s32* ordo,
                     s32* opus_a,
                     s32* opus_b)
{
    constans OrbisFormula* f        = &mundus->formula;
                      s32  cellae   = a->latus * a->latus;
                      s32  lacus    = ZEPHYRUM;
                      s32  servati  = ZEPHYRUM;
                      s32  k;

    /* opus_a[numerus]: cellae lacus; opus_b[numerus]: profunditas
     * summa; numeri provisorii ab I */
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 q = ordo[k];
        s32 p;
        s32 profunditas = a->aqua[q] - a->altitudo[q];

        si (   a->lacus[q]  == ORBIS_MARE || profunditas <= ZEPHYRUM
            || a->fluxus[q] == ORBIS_FLUXUS_NULLUS)
        {
            perge;
        }
        p = q + VICINI[a->fluxus[q]][ZEPHYRUM]
              + VICINI[a->fluxus[q]][I] * a->latus;
        si (a->lacus[p] > ZEPHYRUM && a->aqua[p] == a->aqua[q])
        {
            a->lacus[q] = a->lacus[p];
        }
        alioquin
        {
            /* pelvis eadem per aliam cellam iam numerata? (duae
             * cellae ex eodem puncto effusionis impletae) */
            s32 qx   = q % a->latus;
            s32 q_z  = q / a->latus;
            s32 v;

            per (v = ZEPHYRUM; v < VIII && a->lacus[q] == ZEPHYRUM; v++)
            {
                s32 v_x = qx + VICINI[v][ZEPHYRUM];
                s32 v_z = q_z + VICINI[v][I];

                si (v_x >= ZEPHYRUM && v_z >= ZEPHYRUM && v_x < a->latus
                    && v_z < a->latus
                    && a->lacus[v_z * a->latus + v_x] > ZEPHYRUM
                    && a->aqua[v_z * a->latus + v_x] == a->aqua[q])
                {
                    a->lacus[q] = a->lacus[v_z * a->latus + v_x];
                }
            }
        }
        si (a->lacus[q] == ZEPHYRUM)
        {
            a->lacus[q]    = ++lacus;
            opus_a[lacus]  = ZEPHYRUM;
            opus_b[lacus]  = ZEPHYRUM;
        }
        opus_a[a->lacus[q]]++;
        si (profunditas > opus_b[a->lacus[q]])
        {
            opus_b[a->lacus[q]] = profunditas;
        }
    }
    /* servandi numeros novos I .. accipiunt (in opus_a) */
    per (k = I; k <= lacus; k++)
    {
        b32 servatur = opus_a[k] >= f->lacus_cellae
            && opus_b[k] >= f->lacus_profundum * FIXUS_UNUM;

        opus_a[k] = servatur ? ++servati : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        si (a->lacus[k] > ZEPHYRUM)
        {
            a->lacus[k] = opus_a[a->lacus[k]];
        }
    }
    a->lacuum = servati;
}

/* quam alte aqua in cella q fenestrae stare possit */
interior s32
_lacus_summum (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
                     s32  q)
{
    constans OrbisCampus* campus = mundus->campus;

    si (campus && campus->summum)
    {
        s32 c_x = a->x0 + q % a->latus - campus->x0;
        s32 c_z = a->z0 + q / a->latus - campus->z0;

        si (   c_x >= ZEPHYRUM && c_z >= ZEPHYRUM
            && c_x < campus->latus && c_z < campus->latus
            && campus->summum[c_z * campus->latus + c_x] > ZEPHYRUM)
        {
            redde campus->summum[c_z * campus->latus + c_x];
        }
    }
    redde mundus->formula.lacus_summum;
}

/* FAUCES: aqua nusquam plus quam 'lacus_summum' supra solum stat.
 * Ordine inverso (superiores primae) libra cuiusque cellae deprimitur
 * et deorsum fertur; solum viae quod supra eam eminet inciditur.
 * 'aqua' intrans libra impleta sit (aut libra prior) */
interior vacuum
_fauces_incidere (
    constans OrbisMundus* mundus,
               OrbisAqua* a,
            constans s32* ordo)
{
    s32 cellae  = a->latus * a->latus;
    s32 latus   = a->latus;
    s32 k;

    per (k = cellae - I; k >= ZEPHYRUM; k--)
    {
        s32 q      = ordo[k];
        s32 summum = a->altitudo[q]
            + _lacus_summum(mundus, a, q) * FIXUS_UNUM;

        si (a->lacus[q] == ORBIS_MARE)
        {
            perge;
        }
        si (summum < a->aqua[q])
        {
            a->aqua[q] = summum;
        }
        si (a->aqua[q] < a->altitudo[q])
        {
            a->altitudo[q] = a->aqua[q];
        }
        si (a->fluxus[q] != ORBIS_FLUXUS_NULLUS)
        {
            s32 p = q + VICINI[a->fluxus[q]][ZEPHYRUM]
                + VICINI[a->fluxus[q]][I] * latus;

            si (a->lacus[p] != ORBIS_MARE && a->aqua[q] < a->aqua[p])
            {
                a->aqua[p] = a->aqua[q];
            }
        }
    }
}

/* INUNDATIO ab exitibus (mare et margo fenestrae) sursum: cella quaeque
 * a vicino imo iam viso attingitur; is est quo fluit. Si vicinus altior
 * est quam cella, cella in pelve iacet et ad libram eius impletur.
 * Post eam cella uda vicinam infra libram suam numquam habet.
 * a->altitudo et a->lacus (ORBIS_MARE) data sint; a->aqua, a->fluxus,
 * ordo scribuntur */
interior vacuum
_inundare (
       OrbisAqua* a,
             s32* ordo,
    constans s32* ingressus,
             i64* claves,
             s32* opus,
              i8* visa)
{
    Acervus acervus;
        s32 latus      = a->latus;
        s32 ordinatae  = ZEPHYRUM;
        s32 q;

    acervus.claves   = claves;
    acervus.cellae   = opus;
    acervus.numerus  = ZEPHYRUM;
    per (q = ZEPHYRUM; q < latus * latus; q++)
    {
        s32 q_x   = q % latus;
        s32 q_z   = q / latus;
        b32 mare  = a->lacus[q] == ORBIS_MARE;

        a->aqua[q]    = mare ? ZEPHYRUM : a->altitudo[q];
        a->fluxus[q]  = (i8)ORBIS_FLUXUS_NULLUS;
        visa[q]       = (i8)ZEPHYRUM;
        si (   mare || q_x == ZEPHYRUM || q_z == ZEPHYRUM
            || q_x == latus - I || q_z == latus - I)
        {
            visa[q] = (i8)I;
            _acervo_addere(&acervus, _clavis(a->aqua[q], ingressus[q]),
                q);
        }
    }
    dum (acervus.numerus > ZEPHYRUM)
    {
        s32 p    = _acervo_demere(&acervus);
        s32 p_x  = p % latus;
        s32 p_z  = p / latus;
        s32 v;

        ordo[ordinatae++] = p;
        per (v = ZEPHYRUM; v < VIII; v++)
        {
            s32 n_x  = p_x + VICINI[v][ZEPHYRUM];
            s32 n_z  = p_z + VICINI[v][I];
            s32 n    = n_z * latus + n_x;

            si (   n_x < ZEPHYRUM || n_z < ZEPHYRUM || n_x >= latus
                || n_z >= latus || visa[n])
            {
                perge;
            }
            visa[n]      = (i8)I;
            /* a cella ad p: directio contraria */
            a->fluxus[n] = (i8)((v + IV) % VIII);
            si (a->aqua[p] > a->aqua[n])
            {
                a->aqua[n] = a->aqua[p];
            }
            _acervo_addere(&acervus, _clavis(a->aqua[n], ingressus[n]),
                n);
        }
    }
}

OrbisAqua*
orbis_aquam_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  x0,
                     s32  z0,
                     s32  latus)
{
    OrbisAqua* a;
          i64* claves;
          s32* opus;
          s32* ordo;
          s32* ingressus;
           i8* visa;
          s32  cellae;
          s32  j;
          s32  k;

    si (!piscina || !mundus || latus < III || latus > 8192)
    {
        redde NIHIL;
    }
    cellae = latus * latus;
    a      = (OrbisAqua*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisAqua), VIII);
    si (!a)
    {
        redde NIHIL;
    }
    a->x0        = x0;
    a->z0        = z0;
    a->latus     = latus;
    a->lacuum    = ZEPHYRUM;
    a->altitudo  = _numeros_allocare(piscina, cellae);
    a->aqua      = _numeros_allocare(piscina, cellae);
    a->area      = _numeros_allocare(piscina, cellae);
    a->lacus     = _numeros_allocare(piscina, cellae);
    a->fluxus = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    visa = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    ordo       = _numeros_allocare(piscina, cellae);
    ingressus  = _numeros_allocare(piscina, cellae);
    opus       = _numeros_allocare(piscina, cellae);
    claves          = (i64*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)cellae * magnitudo(i64), VIII);
    si (   !a->altitudo || !a->aqua || !a->area || !a->lacus
        || !a->fluxus || !visa || !ordo || !ingressus
        || !opus || !claves)
    {
        redde NIHIL;
    }
    /* solum; ordo parium */
    per (j = ZEPHYRUM; j < latus; j++)
    {
        per (k = ZEPHYRUM; k < latus; k++)
        {
            s32 q = j * latus + k;
            s32 h = orbis_altitudo(mundus, x0 + k, z0 + j);

            a->altitudo[q]  = h;
            a->area[q]      = I;
            a->lacus[q]     = h < ZEPHYRUM ? ORBIS_MARE : ZEPHYRUM;
            /* pares (plana impleta) ordine fortuito loci mundi: non
             * ordine fenestrae, ne flumina recta currant */
            ingressus[q]   = (s32)fixus_fortuitum((i32)(x0 + k),
                (i32)(z0 + j), (i32)_semen(mundus, SEMEN_AQUAE));
        }
    }
    _inundare(a, ordo, ingressus, claves, opus, visa);
    _fauces_incidere(mundus, a, ordo);
    /* VALLES: latera faucium non arduiora quam 'vallis_clivus'. Duo
     * transitus (ante, retro) distantiam ab imo propagant */
    {
        s32 recta    = mundus->formula.vallis_clivus * FIXUS_UNUM;
        s32 obliqua  = recta * VII / V;
        s32 transitus;

        per (transitus = ZEPHYRUM; transitus < II; transitus++)
        {
            per (k = ZEPHYRUM; k < cellae; k++)
            {
                s32 q    = transitus == ZEPHYRUM ? k : cellae - I - k;
                s32 q_x  = q % latus;
                s32 q_z  = q / latus;
                s32 v;

                si (a->lacus[q] == ORBIS_MARE)
                {
                    perge;
                }
                per (v = ZEPHYRUM; v < VIII; v++)
                {
                    s32 n_x = q_x + VICINI[v][ZEPHYRUM];
                    s32 n_z = q_z + VICINI[v][I];
                    s32 limes;

                    si (n_x < ZEPHYRUM || n_z < ZEPHYRUM || n_x >= latus
                        || n_z                         >= latus
                        || a->lacus[n_z * latus + n_x] == ORBIS_MARE)
                    {
                        perge;
                    }
                    limes = a->altitudo[n_z * latus + n_x]
                        + (v % II == ZEPHYRUM ? recta : obliqua);
                    si (limes < a->altitudo[q])
                    {
                        a->altitudo[q] = limes;
                    }
                }
            }
        }
    }
    _fauces_incidere(mundus, a, ordo);
    /* ITERUM: valles incisae aquam alio ducunt quam prius. Sine hoc
     * aqua post iugum staret iuxta vallem inferiorem. Libra nova
     * numquam supra priorem est, ergo nec profundior */
    _inundare(a, ordo, ingressus, claves, opus, visa);
    /* AREA: ordine inverso (cella quaeque post eam in quam fluit
     * visa est) */
    per (k = cellae - I; k >= ZEPHYRUM; k--)
    {
        s32 q = ordo[k];

        si (a->fluxus[q] != ORBIS_FLUXUS_NULLUS)
        {
            a->area[q + VICINI[a->fluxus[q]][ZEPHYRUM]
                + VICINI[a->fluxus[q]][I] * latus] += a->area[q];
        }
    }
    _lacus_numerare(mundus, a, ordo, ingressus, opus);
    redde a;
}


/* ==================================================
 * SOLUM
 * ================================================== */

hic_manens constans character* constans PLAGARUM_TITULI[] = {
    "mare", "lacus", "litus", "palus", "pratum", "silva", "silva alta",
    "alpina", "rupes", "nix"
};

constans character*
orbis_plagae_titulus (
    s32 plaga)
{
    redde plaga < ZEPHYRUM || plaga >= ORBIS_PLAGAE_NUMERUS ? NIHIL
        : PLAGARUM_TITULI[plaga];
}

/* distantia (cellae, octo vicini) a cellis ubi distantia iam 0 est,
 * usque ad 'summum'; ceterae ORBIS_LONGE manent. 'libra' (si datur)
 * libram fontis proximi fert */
interior vacuum
_distantias_computare (
     s32  latus,
     s32  summum,
      i8* distantia,
     s32* libra,
     s32* ordo)
{
    s32 cellae  = latus * latus;
    s32 caput   = ZEPHYRUM;
    s32 cauda   = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < cellae; k++)
    {
        si (distantia[k] == ZEPHYRUM)
        {
            ordo[cauda++] = k;
        }
    }
    dum (caput < cauda)
    {
        s32 p = ordo[caput++];
        s32 v;

        si ((s32)distantia[p] >= summum)
        {
            perge;
        }
        per (v = ZEPHYRUM; v < VIII; v++)
        {
            s32 q_x = p % latus + VICINI[v][ZEPHYRUM];
            s32 q_z = p / latus + VICINI[v][I];
            s32 q;

            si (   q_x < ZEPHYRUM || q_z < ZEPHYRUM || q_x >= latus
                || q_z >= latus)
            {
                perge;
            }
            q = q_z * latus + q_x;
            si (distantia[q] != ORBIS_LONGE)
            {
                perge;
            }
            distantia[q] = (i8)(distantia[p] + I);
            si (libra)
            {
                libra[q] = libra[p];
            }
            ordo[cauda++] = q;
        }
    }
}

interior s32
_coercere (
    s64 valor,
    s32 infra,
    s32 supra)
{
    redde valor < infra ? infra : valor > supra ? supra : (s32)valor;
}

/* plaga cellae ex campis: ordo est ordo praecedentiae */
interior i8
_plagam_eligere (
    constans OrbisMundus* mundus,
      constans OrbisAqua* a,
     constans OrbisSolum* s,
                     s32  k)
{
    constans OrbisFormula* f       = &mundus->formula;
                      s32  planum  = s->clivus[k] <= III * FIXUS_UNUM;

    si (a->lacus[k] == ORBIS_MARE)
    {
        redde (i8)ORBIS_PLAGA_MARE;
    }
    si (a->lacus[k] > ZEPHYRUM)
    {
        redde (i8)ORBIS_PLAGA_LACUS;
    }
    si (s->calor[k] < f->nivis_limen)
    {
        redde (i8)ORBIS_PLAGA_NIX;
    }
    si (s->clivus[k] > f->rupis_clivus * FIXUS_UNUM)
    {
        redde (i8)ORBIS_PLAGA_RUPES;
    }
    si (s->calor[k] < f->arborum_limen)
    {
        redde (i8)ORBIS_PLAGA_ALPINA;
    }
    si (   (s32)s->litus[k] <= f->litoris_latitudo
        && a->altitudo[k]   <= f->litoris_altitudo * FIXUS_UNUM
        && s->clivus[k]     <= IV * FIXUS_UNUM)
    {
        redde (i8)ORBIS_PLAGA_LITUS;
    }
    si (   s->umor[k]   >= f->paludis_umor
        && s->clivus[k] <= FIXUS_UNUM * III / II)
    {
        redde (i8)ORBIS_PLAGA_PALUS;
    }
    si (s->calor[k] < f->arborum_limen + FIXUS_UNUM * VIII / C)
    {
        redde (i8)ORBIS_PLAGA_SILVA_ALTA;
    }
    /* pratum: planum ubi strepitus latus id eligit (O10: aptum et
     * fortuna) */
    si (   planum && _moles(a->x0 + k % a->latus, a->z0 + k / a->latus,
        XL, II, _semen(mundus, SEMEN_PRATI)) > f->prati_limen)
    {
        redde (i8)ORBIS_PLAGA_PRATUM;
    }
    redde (i8)ORBIS_PLAGA_SILVA;
}

OrbisSolum*
orbis_solum_computare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
      constans OrbisAqua* a)
{
    constans OrbisFormula* f;
               OrbisSolum* s;
                      s64* summae;
                      s32* libra;
                      s32* ordo;
                      s32  latus;
                      s32  cellae;
                      s32  ora;
                      s32  j;
                      s32  k;

    si (!piscina || !mundus || !a)
    {
        redde NIHIL;
    }
    f       = &mundus->formula;
    latus   = a->latus;
    cellae  = latus * latus;
    ora     = latus + I;
    s      = (OrbisSolum*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisSolum), VIII);
    si (!s)
    {
        redde NIHIL;
    }
    s->x0         = a->x0;
    s->z0         = a->z0;
    s->latus      = latus;
    s->calor      = _numeros_allocare(piscina, cellae);
    s->umor       = _numeros_allocare(piscina, cellae);
    s->expositio  = _numeros_allocare(piscina, cellae);
    s->clivus     = _numeros_allocare(piscina, cellae);
    s->litus = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    s->aquae_distantia = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    s->plaga  = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    libra  = _numeros_allocare(piscina, cellae);
    ordo   = _numeros_allocare(piscina, cellae);
    summae       = (s64*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)ora * (memoriae_index)ora * magnitudo(s64),
        VIII);
    si (   !s->calor || !s->umor || !s->expositio || !s->clivus
        || !s->litus || !s->aquae_distantia || !s->plaga || !libra
        || !ordo || !summae)
    {
        redde NIHIL;
    }
    /* summae altitudinis (mare ut 0): media circa cellam uno gressu */
    per (k = ZEPHYRUM; k < ora; k++)
    {
        summae[k]        = ZEPHYRUM;
        summae[k * ora]  = ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < latus; j++)
    {
        per (k = ZEPHYRUM; k < latus; k++)
        {
            s32 h = a->altitudo[j * latus + k];

            summae[(j + I) * ora + k + I] = (h
                < ZEPHYRUM ? ZEPHYRUM : h)
                + summae[j * ora + k + I] + summae[(j + I) * ora + k]
                - summae[j * ora + k];
        }
    }
    /* fontes distantiarum */
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        b32 mare  = a->lacus[k] == ORBIS_MARE;
        b32 aqua  = mare || a->lacus[k] > ZEPHYRUM
            || a->area[k] >= f->fluminis_limen
            || a->aqua[k] - a->altitudo[k] >= FIXUS_UNUM;

        s->litus[k]            = (i8)(mare ? ZEPHYRUM : ORBIS_LONGE);
        s->aquae_distantia[k]  = (i8)(aqua ? ZEPHYRUM : ORBIS_LONGE);
        libra[k]               = a->aqua[k];
    }
    _distantias_computare(latus, XXXII, s->litus, NIHIL, ordo);
    _distantias_computare(latus, XVI, s->aquae_distantia, libra, ordo);

    per (j = ZEPHYRUM; j < latus; j++)
    {
        per (k = ZEPHYRUM; k < latus; k++)
        {
            s32 q  = j * latus + k;
            s32 h  = a->altitudo[q] < ZEPHYRUM ? ZEPHYRUM
                : a->altitudo[q];
            s32 r    = f->expositionis_radius;
            s32 x_a  = k - r < ZEPHYRUM ? ZEPHYRUM : k - r;
            s32 z_a  = j - r < ZEPHYRUM ? ZEPHYRUM : j - r;
            s32 x_b  = k + r + I > latus ? latus : k + r + I;
            s32 z_b  = j + r + I > latus ? latus : j + r + I;
            s64 media = (summae[z_b * ora + x_b] - summae[z_a * ora
                + x_b]
                - summae[z_b * ora + x_a] + summae[z_a * ora + x_a])
                / ((s64)(x_b - x_a) * (z_b - z_a));
            s32 clivus       = ZEPHYRUM;
            s32 area_gradus  = ZEPHYRUM;
            s32 area         = a->area[q];
            s32 prope        = ZEPHYRUM;
            s64 umor;
            s32 v;

            per (v = ZEPHYRUM; v < VIII; v += II)
            {
                s32 v_x = k + VICINI[v][ZEPHYRUM];
                s32 v_z = j + VICINI[v][I];
                s32 d;

                si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM || v_x >= latus
                    || v_z >= latus)
                {
                    perge;
                }
                d       = a->altitudo[v_z * latus + v_x];
                d       = (d < ZEPHYRUM ? ZEPHYRUM : d) - h;
                d       = d < ZEPHYRUM ? -d : d;
                clivus  = d > clivus ? d : clivus;
            }
            s->clivus[q] = clivus;
            /* calor: septentrio (z minus) frigidior, altum frigidius */
            s->calor[q] = _coercere((s64)f->caloris_medium
                + (s64)(a->z0 + j) * FIXUS_UNUM / f->latitudinis_cellae
                - h / f->altitudinis_unitates, ZEPHYRUM, FIXUS_UNUM);
            s->expositio[q] = _coercere(((s64)h - media)
                / f->expositionis_unitates, -FIXUS_UNUM, FIXUS_UNUM);
            /* umor: aqua multa per cellam; terra prope et paulo supra
             * aquam; iuga sicciora, cava udiora */
            dum (area > I)
            {
                area >>= I;
                area_gradus++;
            }
            si ((s32)s->aquae_distantia[q] <= XII)
            {
                s32 supra = h - libra[q];
                s32 d = (XII - (s32)s->aquae_distantia[q]) * FIXUS_UNUM
                    / XII;
                s32 e = supra <= ZEPHYRUM ? FIXUS_UNUM
                    : supra >= VI * FIXUS_UNUM ? ZEPHYRUM
                    : FIXUS_UNUM - supra / VI;

                prope = fixus_duc(d, e);
            }
            area_gradus = area_gradus > XII ? XII : area_gradus;
            umor = (s64)FIXUS_UNUM * III / X - s->expositio[q] / V;
            si (area_gradus * (FIXUS_UNUM / XII) * VI / X
                > prope * VII / X)
            {
                umor += area_gradus * (FIXUS_UNUM / XII) * VI / X;
            }
            alioquin
            {
                umor += prope * VII / X;
            }
            s->umor[q] = a->lacus[q] != ZEPHYRUM
                || a->aqua[q] - a->altitudo[q]
                    >= FIXUS_UNUM ? FIXUS_UNUM
                : _coercere(umor, ZEPHYRUM, FIXUS_UNUM);
        }
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s->plaga[k] = _plagam_eligere(mundus, a, s, k);
    }
    redde s;
}


/* ==================================================
 * SPECIMEN LENE
 * ================================================== */

/* pondera Catmull-Rom pro t in [0, 1) */
interior vacuum
_pondera_cubica (
    f32  t,
    f32* pondera)
{
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    pondera[ZEPHYRUM]  = 0.5f * (-t3 + 2.0f * t2 - t);
    pondera[I]         = 0.5f * (3.0f * t3 - 5.0f * t2 + 2.0f);
    pondera[II]        = 0.5f * (-3.0f * t3 + 4.0f * t2 + t);
    pondera[III]       = 0.5f * (t3 - t2);
}

f32
orbis_aquae_solum_in (
    constans OrbisAqua* a,
                   f32  x,
                   f32  z)
{
    f32 pondera_x[IV];
    f32 pondera_z[IV];
    /* centrum cellae c in (c + 1/2) * ORBIS_CELLA */
    f32 u;
    f32 w;
    s32 c_x;
    s32 c_z;
    f32 summa = 0.0f;
    s32 j;
    s32 k;

    si (!a)
    {
        redde 0.0f;
    }
    u    = x / (f32)ORBIS_CELLA - 0.5f - (f32)a->x0;
    w    = z / (f32)ORBIS_CELLA - 0.5f - (f32)a->z0;
    c_x  = (s32)u - (u < 0.0f ? I : ZEPHYRUM);
    c_z  = (s32)w - (w < 0.0f ? I : ZEPHYRUM);
    _pondera_cubica(u - (f32)c_x, pondera_x);
    _pondera_cubica(w - (f32)c_z, pondera_z);
    per (j = ZEPHYRUM; j < IV; j++)
    {
        s32 s_z = c_z - I + j;

        s_z = s_z < ZEPHYRUM ? ZEPHYRUM : s_z >= a->latus ? a->latus - I
            : s_z;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 s_x = c_x - I + k;

            s_x = s_x < ZEPHYRUM ? ZEPHYRUM : s_x >= a->latus
                ? a->latus - I : s_x;
            summa += pondera_z[j] * pondera_x[k]
                * ((f32)a->altitudo[s_z * a->latus + s_x]
                / (f32)FIXUS_UNUM);
        }
    }
    redde summa;
}

vacuum
orbis_soli_pondera_in (
    constans OrbisSolum* s,
                    f32  x,
                    f32  z,
                    f32* pondera)
{
    f32 u;
    f32 w;
    f32 f_x;
    f32 f_z;
    s32 c_x;
    s32 c_z;
    s32 j;
    s32 k;

    per (k = ZEPHYRUM; k < ORBIS_PLAGAE_NUMERUS; k++)
    {
        pondera[k] = 0.0f;
    }
    si (!s)
    {
        redde;
    }
    u    = x / (f32)ORBIS_CELLA - 0.5f - (f32)s->x0;
    w    = z / (f32)ORBIS_CELLA - 0.5f - (f32)s->z0;
    c_x  = (s32)u - (u < 0.0f ? I : ZEPHYRUM);
    c_z  = (s32)w - (w < 0.0f ? I : ZEPHYRUM);
    f_x  = u - (f32)c_x;
    f_z  = w - (f32)c_z;
    per (j = ZEPHYRUM; j < II; j++)
    {
        s32 s_z = c_z + j;

        s_z = s_z < ZEPHYRUM ? ZEPHYRUM : s_z >= s->latus ? s->latus - I
            : s_z;
        per (k = ZEPHYRUM; k < II; k++)
        {
            s32 s_x = c_x + k;
             i8 p;

            s_x = s_x < ZEPHYRUM ? ZEPHYRUM : s_x >= s->latus
                ? s->latus - I : s_x;
            p = s->plaga[s_z * s->latus + s_x];
            si (p < ORBIS_PLAGAE_NUMERUS)
            {
                pondera[p] += (j == ZEPHYRUM ? 1.0f - f_z : f_z)
                    * (k == ZEPHYRUM ? 1.0f - f_x : f_x);
            }
        }
    }
}


/* ==================================================
 * Libra aquae propinquae
 * ================================================== */

/* aqua ad  in cella sicca k: tenetne terra eam undique? In
 * fine communi cum vicina quaque solum circiter medium inter centra
 * est; si infra libram iacet et vicina ipsa sub libra est, aqua ibi
 * in aere penderet */
interior b32
_ora_tenetur (
    constans OrbisAqua* a,
                   s32  k,
                   s32  libra)
{
    s32 c_x = k % a->latus;
    s32 c_z = k / a->latus;
    s32 v;

    per (v = ZEPHYRUM; v < VIII; v++)
    {
        s32 v_x  = c_x + VICINI[v][ZEPHYRUM];
        s32 v_z  = c_z + VICINI[v][I];
        s32 q    = v_z * a->latus + v_x;

        si (   v_x >= ZEPHYRUM && v_z >= ZEPHYRUM && v_x < a->latus
            && v_z < a->latus && a->aqua[q] < libra
            && (a->altitudo[k] + a->altitudo[q]) / II
                < libra - ORBIS_AQUAE_INFRA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

OrbisLibra*
orbis_libram_computare (
               Piscina* piscina,
    constans OrbisAqua* a,
    constans OrbisSolum* solum)
{
    OrbisLibra* l;
           s32* fons;      /* libra aquae proximae */
           s32* gradus;    /* cellae ab aqua; -I ignotum */
           s32  cellae;
           s32  ordo;
           s32  k;

    si (!piscina || !a)
    {
        redde NIHIL;
    }
    cellae = a->latus * a->latus;
    l      = (OrbisLibra*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisLibra), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    l->x0     = a->x0;
    l->z0     = a->z0;
    l->latus  = a->latus;
    l->libra  = _numeros_allocare(piscina, cellae);
    l->aqua   = _numeros_allocare(piscina, cellae);
    fons      = _numeros_allocare(piscina, cellae);
    gradus    = _numeros_allocare(piscina, cellae);
    l->stagnum = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    si (!l->libra || !l->aqua || !l->stagnum || !fons || !gradus)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        /* corpus aquae: lacus numeratus, mare, aut stagnum parvum
         * non numeratum (pelvis impleta) */
        l->stagnum[k] = ZEPHYRUM;
        si (   a->lacus[k] != ZEPHYRUM
            || a->aqua[k] - a->altitudo[k] > ORBIS_STAGNI_ALTITUDO)
        {
            gradus[k]      = ZEPHYRUM;
            fons[k]        = a->aqua[k];
            l->stagnum[k]  = a->lacus[k] == ZEPHYRUM ? I : ZEPHYRUM;
        }
        alioquin
        {
            gradus[k]  = -I;
            fons[k]    = ZEPHYRUM;
        }
    }
    /* anuli: cella ignota iuxta cellam ordinis prioris libram eius
     * sumit; inter plures ALTISSIMAM (aqua superior terram inter
     * lacus tenet) */
    per (ordo = I; ordo <= ORBIS_LIBRAE_SPATIUM; ordo++)
    {
        per (k = ZEPHYRUM; k < cellae; k++)
        {
            s32 c_x      = k % a->latus;
            s32 c_z      = k / a->latus;
            b32 inventa  = FALSUM;
            s32 optima   = ZEPHYRUM;
            s32 j;
            s32 q;

            si (gradus[k] >= ZEPHYRUM)
            {
                perge;
            }
            per (j = -I; j <= I; j++)
            {
                per (q = -I; q <= I; q++)
                {
                    s32 v_x = c_x + q;
                    s32 v_z = c_z + j;
                    s32 v;

                    si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM
                        || v_x >= a->latus || v_z >= a->latus)
                    {
                        perge;
                    }
                    v = v_z * a->latus + v_x;
                    si (gradus[v] != ordo - I)
                    {
                        perge;
                    }
                    si (!inventa || fons[v] > optima)
                    {
                        optima   = fons[v];
                        inventa  = VERUM;
                    }
                }
            }
            si (inventa)
            {
                /* ordo interim negativus, ne hoc ipso anulo
                 * propagetur */
                gradus[k]  = -(ordo + I);
                fons[k]    = optima;
            }
        }
        per (k = ZEPHYRUM; k < cellae; k++)
        {
            si (gradus[k] == -(ordo + I))
            {
                gradus[k] = ordo;
            }
        }
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 sicca = a->altitudo[k] - ORBIS_LIBRAE_SICCUM;

        si (gradus[k] < ZEPHYRUM)
        {
            l->libra[k] = sicca;
        }
        alioquin si (gradus[k] <= I)
        {
            l->libra[k] = fons[k];
        }
        alioquin
        {
            s32 cadens = fons[k] - (gradus[k] - I) * ORBIS_LIBRAE_CASUS;

            /* numquam infra libram siccam: campus continuus manet */
            l->libra[k] = cadens > sicca ? cadens : sicca;
        }
        /* AQUA plana: corpus; ora eius si solum prope libram */
        si (gradus[k] == ZEPHYRUM)
        {
            l->aqua[k] = fons[k];
        }
        alioquin si (   gradus[k] > ZEPHYRUM
                     && gradus[k]      <= ORBIS_AQUAE_ORA
                     && a->altitudo[k] >= fons[k] - ORBIS_AQUAE_INFRA
                     && _ora_tenetur(a, k, fons[k]))
        {
            l->aqua[k] = fons[k];
        }
        alioquin
        {
            l->aqua[k] = ORBIS_AQUA_NULLA;
        }
    }
    /* PALUS: cella paludis sine aqua, contigua cellae cum aqua, libram
     * eius sumit si solum prope libram est; per paludem propagatur
     * (libra eadem: aqua plana manet) */
    si (solum)
    {
        b32 mutatum  = VERUM;
        s32 gyri     = ZEPHYRUM;

        dum (mutatum && gyri < LXIV)
        {
            mutatum = FALSUM;
            gyri++;
            per (k = ZEPHYRUM; k < cellae; k++)
            {
                s32 c_x     = k % a->latus;
                s32 c_z     = k / a->latus;
                s32 optima  = ORBIS_AQUA_NULLA;
                s32 j;
                s32 q;

                si (   l->aqua[k]      != ORBIS_AQUA_NULLA
                    || solum->plaga[k] != (i8)ORBIS_PLAGA_PALUS)
                {
                    perge;
                }
                per (j = -I; j <= I; j++)
                {
                    per (q = -I; q <= I; q++)
                    {
                        s32 v_x = c_x + q;
                        s32 v_z = c_z + j;
                        s32 v;

                        si (   v_x < ZEPHYRUM || v_z < ZEPHYRUM
                            || v_x >= a->latus || v_z >= a->latus)
                        {
                            perge;
                        }
                        v = v_z * a->latus + v_x;
                        si (   l->aqua[v] != ORBIS_AQUA_NULLA
                            && a->altitudo[k]
                            >= l->aqua[v] - ORBIS_AQUAE_INFRA
                            && a->altitudo[k]
                            <= l->aqua[v] + ORBIS_PALUDIS_SUPRA
                            && l->aqua[v] > optima
                            && _ora_tenetur(a, k, l->aqua[v]))
                        {
                            optima = l->aqua[v];
                        }
                    }
                }
                si (optima != ORBIS_AQUA_NULLA)
                {
                    l->aqua[k]     = optima;
                    l->stagnum[k]  = I;
                    mutatum        = VERUM;
                }
            }
        }
    }
    redde l;
}

f32
orbis_aquae_planae_in (
    constans OrbisLibra* l,
                    f32  x,
                    f32  z)
{
    f32 u;
    f32 w;
    s32 c_x;
    s32 c_z;

    si (!l)
    {
        redde 0.0f;
    }
    u    = x / (f32)ORBIS_CELLA - (f32)l->x0;
    w    = z / (f32)ORBIS_CELLA - (f32)l->z0;
    c_x  = (s32)u - (u < 0.0f ? I : ZEPHYRUM);
    c_z  = (s32)w - (w < 0.0f ? I : ZEPHYRUM);
    c_x = c_x < ZEPHYRUM ? ZEPHYRUM : c_x >= l->latus ? l->latus - I
        : c_x;
    c_z = c_z < ZEPHYRUM ? ZEPHYRUM : c_z >= l->latus ? l->latus - I
        : c_z;
    redde (f32)l->aqua[c_z * l->latus + c_x] / (f32)FIXUS_UNUM;
}

f32
orbis_librae_in (
    constans OrbisLibra* l,
                    f32  x,
                    f32  z)
{
    f32 u;
    f32 w;
    f32 f_x;
    f32 f_z;
    f32 summa = 0.0f;
    s32 c_x;
    s32 c_z;
    s32 j;
    s32 k;

    si (!l)
    {
        redde 0.0f;
    }
    u    = x / (f32)ORBIS_CELLA - 0.5f - (f32)l->x0;
    w    = z / (f32)ORBIS_CELLA - 0.5f - (f32)l->z0;
    c_x  = (s32)u - (u < 0.0f ? I : ZEPHYRUM);
    c_z  = (s32)w - (w < 0.0f ? I : ZEPHYRUM);
    f_x  = u - (f32)c_x;
    f_z  = w - (f32)c_z;
    si (c_x < ZEPHYRUM || c_x >= l->latus - I)
    {
        f_x = 0.0f;
    }
    si (c_z < ZEPHYRUM || c_z >= l->latus - I)
    {
        f_z = 0.0f;
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        s32 s_z = c_z + j;

        s_z = s_z < ZEPHYRUM ? ZEPHYRUM : s_z >= l->latus ? l->latus - I
            : s_z;
        per (k = ZEPHYRUM; k < II; k++)
        {
            s32 s_x = c_x + k;

            s_x = s_x < ZEPHYRUM ? ZEPHYRUM : s_x >= l->latus
                ? l->latus - I : s_x;
            summa += (j == ZEPHYRUM ? 1.0f - f_z : f_z)
                * (k == ZEPHYRUM ? 1.0f - f_x : f_x)
                * ((f32)l->libra[s_z * l->latus + s_x]
                / (f32)FIXUS_UNUM);
        }
    }
    redde summa;
}
