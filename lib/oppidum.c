/* oppidum.c - vide oppidum.h */
#include "oppidum_specula.h"
#include "oppidum.h"
#include "fixus.h"
#include <string.h>

#define U                OPPIDUM_UNITAS

/* lineae per x: specimina unitate I distantia */
#define DIMIDIUM         LXXX
#define SPECIMINA        CLXI

#define RIVUS_VIARUM     11u
#define RIVUS_LATERUM    13u
#define RIVUS_SCALARUM   17u
#define RIVUS_FRONTIUM   19u
#define RIVUS_DOMORUM    23u
#define RIVUS_CAMINORUM   71u
#define RIVUS_LIMITUM    29u
#define RIVUS_ARCUUM     31u
#define RIVUS_VIAE_TRITAE 37u
#define RIVUS_CELLARUM   41u

/* sub pavimento terra tantum deprimitur; ora ultra marginem, quia
 * facies terrae unitate I latae sunt */
#define DEPRESSIO        (U * II / V)
/* plus quam diagonalis cellae soli (1.414): aliter angulus altus
 * cellae quae viam tangit per pavimentum eminet */
#define ORA              (U * III / II)
/* pavimentum sub domos tantum procedit */
#define SUB_DOMO         (U * IV / V)
#define LIMEN_SCALARUM   (U * II)

#define DOMUS_MINIMA     (U * XI / II)     /* locus angustior vacat */
#define SCALAE_LATITUDO  (U * XI / IV)
#define TABULATUM        (U * XXI / V)     /* altitudo tabulati */
#define VIA_ARCUS        (U * V)           /* via libera sub arcu */
#define SPATIUM_MAGNUM   (1000 * U)
/* sacellum: quantum solum a limine recedere possit, ut firmum sit. In
 * clivo solito ad 3.6 recedit (semina CXX), super rupem ad 30 */
#define OPPIDUM_SACELLI_CASUS  (U * V)

nomen structura {
    s32 z[SPECIMINA];
    s32 y[SPECIMINA];
} Linea;

/* pars seriei: domus, scalae, area, ecclesia */
enumeratio {
    PARS_DOMUS = 0,
    PARS_SCALAE,
    PARS_AREA,
    PARS_ECCLESIA
};

#define PARTIUM_MAXIMUM  XL

nomen structura {
    i32 genus;
    s32 latitudo;
    s32 medium;
} Propria;

nomen structura {
             Oppidum* o;
             Piscina* piscina;
                 i32  semen;
                 s32  viae;
    /* margines et medium cuiusque viae; supra[k]: margo superior */
               Linea media[OPPIDUM_VIARUM_MAXIMUM];
                 s32 lata[OPPIDUM_VIARUM_MAXIMUM];
    /* fines serierum: superior[r], inferior[r] */
               Linea superior[OPPIDUM_VIARUM_MAXIMUM + I];
               Linea inferior[OPPIDUM_VIARUM_MAXIMUM + I];
    /* occupata ad margines: pro quoque x in unitatibus, [margo][k][i]:
     * 0 margo superior viae k, I inferior */
                  i8 occupata[II][OPPIDUM_VIARUM_MAXIMUM][SPECIMINA];
} Opus;


/* ==================================================
 * Numeri
 * ================================================== */

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* inter a et b, ex semine */
interior s32
_inter (
    constans Opus* p,
              s32  a,
              s32  b,
              i32  rivus,
              s32  k)
{
    redde fixus_misce(a, b, fixus_fortuitum((i32)k, rivus, p->semen));
}

/* valor lineae ad x, inter specimina rectus */
interior s32
_ad (
    constans s32* valores,
             s32  x)
{
    s32 t = fixus_coge(x + DIMIDIUM * U, ZEPHYRUM,
        (SPECIMINA - I) * U);
    s32 i = _minor(t / U, SPECIMINA - II);

    redde valores[i] + (valores[i + I] - valores[i]) * (t - i * U) / U;
}

/* media currens, latitudine 2 * semi + I */
interior vacuum
_lenire (
    s32* valores,
    s32  semi,
    s32  iterationes)
{
    s32 prior[SPECIMINA];
    s32 n;
    s32 i;
    s32 k;

    per (n = ZEPHYRUM; n < iterationes; n++)
    {
        memcpy(prior, valores, magnitudo(prior));
        per (i = ZEPHYRUM; i < SPECIMINA; i++)
        {
            s32 summa = ZEPHYRUM;

            /* ad fines inclinatio servatur, non planities */
            s32 s = _minor(semi, _minor(i, SPECIMINA - I - i));

            per (k = -s; k <= s; k++)
            {
                summa += prior[i + k];
            }
            valores[i] = summa / (II * s + I);
        }
    }
}


/* ==================================================
 * Fines
 * ================================================== */

/* dimidia latitudo intra moenia, latere -I aut I, ad z */
interior s32
_dimidium (
    constans Opus* p,
              s32  latus,
              s32  z)
{
    constans OppidumPraecepta* q = &p->o->praecepta;
    s32 longa = q->longitudo * U;
    s32 plena = q->latitudo * U / II;
    s32 t = fixus_coge(z, ZEPHYRUM, longa + VIII * U);
    s32 venter = _inter(p, ZEPHYRUM, V * U, RIVUS_LATERUM, latus);

    plena += _inter(p, -VI * U, VI * U, RIVUS_LATERUM, latus + X);
    redde V * U + (s32)((s64)(plena - V * U) * t / longa)
        + (s32)((s64)venter * IV * t / longa * (longa - _minor(t,
            longa)) / longa);
}

/* z ubi solum altitudinem petitam habet, prope z priorem */
interior s32
_aequare (
    constans Oppidum* o,
                 s32  x,
                 s32  prior,
                 s32  spatium,
                 s32  petita)
{
    s32 imus    = prior - spatium;
    s32 summus  = prior + spatium;

    dum (summus - imus > I)
    {
        s32 medius = imus + (summus - imus) / II;

        si (o->altitudo(o->datum, x, medius) > petita)
        {
            imus = medius;
        }
        alioquin
        {
            summus = medius;
        }
    }
    redde summus;
}


/* ==================================================
 * Viae
 * ================================================== */

/* z ubi solum praeceps cadere incipit, a z deorsum per 'spatium'
 * unitates; si nusquam, z + si_nusquam */
interior s32
_oram_quaerere (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  spatium,
                 s32  si_nusquam)
{
    s32 n;

    per (n = ZEPHYRUM; n < spatium * IV; n++)
    {
        s32 q = z + n * U / IV;

        si (o->altitudo(o->datum, x, q) - o->altitudo(o->datum, x, q
            + U)
            > U * III / II)
        {
            redde q;
        }
    }
    redde z + si_nusquam;
}

interior vacuum
_vias_ducere (
    Opus* p)
{
              Oppidum* o  = p->o;
    s32 longa             = o->praecepta.longitudo * U;
    s32 prima             = longa * XXI / XC;
    s32 ultima            = _oram_quaerere(o, ZEPHYRUM, longa - XII * U,
        XXXVI, XII * U) - U * XXIX / II;
    s32 passus            = (ultima - prima) / (p->viae - I);
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k < p->viae; k++)
    {
        Linea* l     = &p->media[k];
          s32  z        = prima + k * passus + _inter(p, -U, U,
              RIVUS_VIARUM, k);
        s32 petita   = o->altitudo(o->datum, ZEPHYRUM, z);
        /* via paulum surgit aut cadit: XXV partes ex M */
        s32 clivus   = _inter(p, -LV, LV, RIVUS_VIARUM, k + X);
        s32 latus;

        p->lata[k] = _inter(p, U * XVII / V, U * XXII / V,
            RIVUS_VIARUM, k + XX);
        l->z[DIMIDIUM] = z;
        per (latus = -I; latus <= I; latus += II)
        {
            per (i = I; i <= DIMIDIUM; i++)
            {
                s32 j = DIMIDIUM + latus * i;

                l->z[j] = _aequare(o, latus * i * U, l->z[j - latus],
                    U * III / V,
                    petita + latus * i * U * clivus / 1000);
            }
        }
        _lenire(l->z, V, III);
        per (i = ZEPHYRUM; i < SPECIMINA; i++)
        {
            /* flexus lenis: ne viae ad circinum ductae videantur */
            l->z[i] += (s32)((s64)fixus_strepitus(i * FIXUS_UNUM
                / XVIII, k * V * FIXUS_UNUM, LXIV, p->semen) * U
                    * IV / FIXUS_UNUM)
                        - (s32)((s64)fixus_strepitus(DIMIDIUM
                        * FIXUS_UNUM / XVIII, k * V * FIXUS_UNUM, LXIV,
                        p->semen) * U * IV
                            / FIXUS_UNUM);
        }
        per (i = ZEPHYRUM; k > ZEPHYRUM && i < SPECIMINA; i++)
        {
            l->z[i] = fixus_coge(l->z[i],
                p->media[k - I].z[i] + passus - III * U,
                p->media[k - I].z[i] + passus + IV * U);
        }
        /* via infima ora rupis non accedit: ordo domorum interest */
        per (i = ZEPHYRUM; k == p->viae - I && i < SPECIMINA; i++)
        {
            si (_absolutum(i - DIMIDIUM) <= LXXII)
            {
                l->z[i] = _minor(l->z[i], _oram_quaerere(o, (i
                    - DIMIDIUM)
                    * U, l->z[i] - VI * U, XX, XXX * U) - XI * U);
            }
        }
        _lenire(l->z, II, II);
        per (i = ZEPHYRUM; i < SPECIMINA; i++)
        {
            l->y[i] = o->altitudo(o->datum, (i - DIMIDIUM) * U,
                l->z[i]);
        }
        _lenire(l->y, IV, III);
        si (k == p->viae / II - I)
        {
            /* iuxta aream (prope medium) via plana est, ne gradus inter
             * eas sit */
            s32 medium = l->y[DIMIDIUM];

            per (i = ZEPHYRUM; i < SPECIMINA; i++)
            {
                l->y[i] = fixus_misce(medium, l->y[i], fixus_gradatio(
                    XVII * U, XXXIV * U, _absolutum(i - DIMIDIUM) * U));
            }
        }
    }
}

/* fines serierum ex viis; ad imum margo rupis aut linea aequa */
interior vacuum
_series_finire (
    Opus* p)
{
    Oppidum* o = p->o;
        s32  r;
        s32  i;

    per (r = ZEPHYRUM; r <= p->viae; r++)
    {
        per (i = ZEPHYRUM; i < SPECIMINA; i++)
        {
            s32 x = (i - DIMIDIUM) * U;

            si (r > ZEPHYRUM)
            {
                p->superior[r].z[i] = p->media[r - I].z[i]
                    + p->lata[r - I] / II;
                p->superior[r].y[i] = p->media[r - I].y[i];
            }
            alioquin
            {
                p->superior[r].z[i] = p->media[r].z[i] - p->lata[r] / II
                    - XI * U;
                p->superior[r].y[i] = o->altitudo(o->datum, x,
                    p->superior[r].z[i]);
            }
            si (r < p->viae)
            {
                p->inferior[r].z[i] = p->media[r].z[i]
                    - p->lata[r] / II;
                p->inferior[r].y[i] = p->media[r].y[i];
            }
            alioquin
            {
                s32 z = _oram_quaerere(o, x, p->superior[r].z[i] + VIII
                    * U, X, VI * U);

                p->inferior[r].z[i] = z;
                p->inferior[r].y[i] = o->altitudo(o->datum, x, z - U);
            }
        }
        si (r == p->viae)
        {
            _lenire(p->inferior[r].z, III, II);
            per (i = ZEPHYRUM; i < SPECIMINA; i++)
            {
                /* paries in facie saxi, quod paulum foras stat */
                p->inferior[r].z[i] += U * IX / X;
            }
            _lenire(p->inferior[r].y, III, II);
        }
    }
}

/* taenia nova; NIHIL si plenae */
interior OppidumTaenia*
_taeniam (
    Opus* p,
     i32  genus,
     i32  gradus,
     s32  series)
{
    OppidumTaenia* t;

    si (p->o->taeniarum >= OPPIDUM_TAENIAE_MAXIMAE)
    {
        redde NIHIL;
    }
    t          = &p->o->taeniae[p->o->taeniarum++];
    t->genus   = genus;
    t->gradus  = gradus;
    t->series  = series;
    t->puncta  = ZEPHYRUM;
    redde t;
}

interior i32
_gradus_seriei (
    s32 series)
{
    redde series <= I ? OPPIDUM_GRADUS_SUPERIOR : OPPIDUM_GRADUS_MOENIA;
}

/* quo via k latere dato finiatur: ad faciem interiorem moenium */
interior s32
_viae_finis (
    constans Opus* p,
              s32  k,
              s32  latus)
{
    s32 x = _dimidium(p, latus, p->media[k].z[DIMIDIUM]);
    s32 n;

    per (n = ZEPHYRUM; n < X; n++)
    {
        x = (x + _dimidium(p, latus, _ad(p->media[k].z, latus * x)))
            / II;
    }
    redde latus * x;
}

interior vacuum
_vias_sternere (
    Opus* p)
{
    s32 k;

    per (k = ZEPHYRUM; k < p->viae; k++)
    {
        OppidumTaenia* t = _taeniam(p, OPPIDUM_VIA, _gradus_seriei(k),
            k);
        s32 initium  = _viae_finis(p, k, -I);
        s32 finis    = _viae_finis(p, k, I);
        s32 n            = _minor((finis - initium) / U + I,
            OPPIDUM_TAENIAE_PUNCTA - I);
        s32 i;

        si (!t)
        {
            redde;
        }
        per (i = ZEPHYRUM; i <= n; i++)
        {
            s32 x = initium + (finis - initium) * i / n;
            s32 z = _ad(p->media[k].z, x);

            t->a_x[i]  = x;
            t->b_x[i]  = x;
            t->a_z[i]  = z - p->lata[k] / II - SUB_DOMO;
            t->b_z[i]  = z + p->lata[k] / II + SUB_DOMO;
            t->y[i]    = _ad(p->media[k].y, x);
        }
        t->puncta = n + I;
        t->strata = t->puncta;
    }
}


/* ==================================================
 * Series domorum
 * ================================================== */

interior OppidumAedificium*
_aedificium (
    Opus* p,
     i32  genus,
     i32  gradus,
     s32  series)
{
    OppidumAedificium* a;

    si (p->o->aedificiorum >= OPPIDUM_AEDIFICIA_MAXIMA)
    {
        redde NIHIL;
    }
    a          = &p->o->aedificia[p->o->aedificiorum];
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->genus   = genus;
    a->gradus  = gradus;
    a->series  = series;
    a->semen   = fixus_dispersio(p->semen, (i32)p->o->aedificiorum,
        RIVUS_DOMORUM);
    /* domus quattuor tres caminum habent */
    a->caminus = genus == OPPIDUM_DOMUS && fixus_fortuitum(ZEPHYRUM,
        RIVUS_CAMINORUM, a->semen) < FIXUS_UNUM * III / IV;
    p->o->aedificiorum++;
    redde a;
}

interior vacuum
_occupare (
    Opus* p,
     s32  margo,
     s32  k,
     s32  x0,
     s32  x1)
{
    s32 i;

    si (k < ZEPHYRUM || k >= p->viae)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < SPECIMINA; i++)
    {
        s32 x = (i - DIMIDIUM) * U + U / II;

        si (x > x0 && x < x1)
        {
            p->occupata[margo][k][i] = I;
        }
    }
}

/* anguli a linea seriei recedunt PER PARIETEM communem, ne vicini
 * paulum aliter recedentes inter se secent */
interior vacuum
_recedere (
    OppidumAedificium* a,
                  s32  superior,
                  s32  inferior)
{
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 j    = III - k;
        s32 d_x  = a->x[j] - a->x[k];
        s32 d_z  = _maior(U, a->z[j] - a->z[k]);

        a->x[k] += (s32)((s64)d_x * superior / d_z);
        a->z[k] += superior;
        a->x[j] -= (s32)((s64)d_x * inferior / d_z);
        a->z[j] -= inferior;
    }
}

/* quantum frons recta ab x0 ad x1 in viam curvam promineat; signum: I
 * margo superior seriei, -I inferior */
interior s32
_sagitta (
    constans Linea* l,
               s32  x0,
               s32  x1,
               s32  signum)
{
    s32 z0      = _ad(l->z, x0);
    s32 z1      = _ad(l->z, x1);
    s32 maxima  = ZEPHYRUM;
    s32 n;

    per (n = I; n < VIII; n++)
    {
        maxima = _maior(maxima, signum * (_ad(l->z, x0 + (x1 - x0) * n
            / VIII) - z0 - (z1 - z0) * n / VIII));
    }
    redde _minor(maxima, SUB_DOMO);
}

/* domus una seriei r inter limites (xs superiores, x_i inferiores) */
interior vacuum
_domum_ponere (
    Opus* p,
     s32  r,
     s32  ordo,
     s32  x_a,
     s32  x_b,
     s32  x_i0,
     s32  x_i1)
{
        OppidumAedificium* a  = _aedificium(p, OPPIDUM_DOMUS,
            _gradus_seriei(r), r);
    s32 n        = r * C + ordo;
    s32 tractus  = r > ZEPHYRUM ? _inter(p, ZEPHYRUM, U / II,
        RIVUS_DOMORUM, n) : ZEPHYRUM;
    s32 recessus = _inter(p, ZEPHYRUM, r < p->viae ? U * II / III
        : 1000, RIVUS_DOMORUM, n + 1000);
    s32 fors     = _inter(p, ZEPHYRUM, C, RIVUS_DOMORUM, n + 2000);
    s32 tabulata;
    s32 altitudo;

    si (!a)
    {
        redde;
    }
    si (r == p->viae)
    {
        /* frontes supra vallem: pleraeque prope oram, paucae longe
         * recedunt */
        recessus = -U / II + III * U * recessus / 1000 * recessus
            / 1000;
    }
    a->x[ZEPHYRUM]  = x_a;
    a->x[I]         = x_b;
    a->x[II]        = x_i1;
    a->x[III]       = x_i0;
    a->z[ZEPHYRUM]  = _ad(p->superior[r].z, x_a);
    a->z[I]         = _ad(p->superior[r].z, x_b);
    a->z[II]        = _ad(p->inferior[r].z, x_i1);
    a->z[III]       = _ad(p->inferior[r].z, x_i0);
    _recedere(a, r > ZEPHYRUM ? _maior(tractus, _sagitta(
        &p->superior[r], x_a, x_b, I)) : ZEPHYRUM, r < p->viae ? _maior(
            recessus, _sagitta(&p->inferior[r], x_i0, x_i1, -I))
                : recessus);
    a->limen_superum = _ad(p->superior[r].y, (x_a + x_b) / II);
    a->limen_inferum = _ad(p->inferior[r].y, (x_i0 + x_i1) / II);

    tabulata = fors < XXXIV ? I : II;
    si (r == p->viae && fors > LXXVI)
    {
        tabulata = III;
    }
    altitudo = tabulata * TABULATUM + U / IV + _inter(p, -U * III / V,
        U, RIVUS_DOMORUM, n + 3000);
    a->cornix = _maior(a->limen_superum, a->limen_inferum + VI * U)
        + altitudo;
    /* series summa a fronte videtur: ne turrim occultet */
    si (r == ZEPHYRUM)
    {
        a->cornix = _minor(a->cornix, a->limen_inferum + XII * U);
        a->cornix = _maior(a->cornix, _maior(_ad(p->superior[r].y, x_a),
            _ad(p->superior[r].y, x_b)) + III * U);
    }
    a->ianua_superior  = r > ZEPHYRUM;
    a->ianua_inferior  = r == ZEPHYRUM || (r < p->viae
        && _inter(p, ZEPHYRUM, C, RIVUS_DOMORUM, n + 4000) < LX);

    fors       = _inter(p, ZEPHYRUM, C, RIVUS_DOMORUM, n + 5000);
    a->tectum  = fors < (r == p->viae ? XLIV : LXXVI)
        ? OPPIDUM_TECTUM_SECUNDUM
        : fors < (r == p->viae ? LXXX : LXXXVIII)
            ? OPPIDUM_TECTUM_TRANSVERSUM
            : OPPIDUM_TECTUM_PRONUM;
    /* tectum humile: XV .. XIX gradus */
    altitudo      = a->tectum == OPPIDUM_TECTUM_TRANSVERSUM
        ? (_maior(x_b, x_i1) - _minor(x_a, x_i0)) / II
        : (a->z[II] + a->z[III] - a->z[ZEPHYRUM] - a->z[I]) / IV;
    si (a->tectum == OPPIDUM_TECTUM_PRONUM)
    {
        altitudo = altitudo * III / II;
    }
    a->fastigium = altitudo * _inter(p, XXVII, XXXV, RIVUS_DOMORUM,
        n + 6000) / C;
    _occupare(p, I, r - I, x_a, x_b);
    _occupare(p, ZEPHYRUM, r, x_i0, x_i1);
}

interior vacuum
_scalas_ponere (
    Opus* p,
     s32  r,
     s32  x_a,
     s32  x_b,
     s32  x_i0,
     s32  x_i1)
{
    OppidumTaenia* t = _taeniam(p, OPPIDUM_SCALAE, _gradus_seriei(r),
        r);
    s32 summum  = _ad(p->superior[r].y, (x_a + x_b) / II);
    s32 imum    = _ad(p->inferior[r].y, (x_i0 + x_i1) / II);
    s32 a_z     = _ad(p->superior[r].z, (x_a + x_b) / II) + SUB_DOMO;
    s32 b_z     = _ad(p->inferior[r].z, (x_i0 + x_i1) / II) + U / IV;
    /* scalae summae nullam viam supra se habent: LIMEN planum ante
     * gradum primum, aliter solum ibi depressum fovea est ex qua gradus
     * altior est quam pes scandit */
    s32 limen   = r == ZEPHYRUM ? I : ZEPHYRUM;
    s32 n       = fixus_coge((summum - imum) * V / (II * U), II,
        OPPIDUM_TAENIAE_PUNCTA - I
        - limen);
    s32 i;

    si (!t)
    {
        redde;
    }
    per (i = ZEPHYRUM; i <= n; i++)
    {
        t->a_x[i + limen]  = x_a + (x_i0 - x_a) * i / n;
        t->b_x[i + limen]  = x_b + (x_i1 - x_b) * i / n;
        t->a_z[i + limen]  = a_z + (b_z - a_z) * i / n;
        t->b_z[i + limen]  = t->a_z[i + limen];
        t->y[i + limen]    = summum + (imum - summum) * i / n;
    }
    si (limen)
    {
        t->a_x[ZEPHYRUM] = x_a;
        t->b_x[ZEPHYRUM] = x_b;
        t->a_z[ZEPHYRUM] = a_z - LIMEN_SCALARUM;
        t->b_z[ZEPHYRUM] = t->a_z[ZEPHYRUM];
        /* paulum supra solum, ne ambo in eodem plano fulgeant */
        t->y[I]         = summum + U / XII;
        t->y[ZEPHYRUM]  = t->y[I];
    }
    t->puncta = n + limen + I;
    t->strata = t->puncta;
    /* pluteus pedem scalarum non angustat */
    _occupare(p, I, r - I, x_a - U, x_b + U);
    _occupare(p, ZEPHYRUM, r, x_i0 - U, x_i1 + U);
}

interior vacuum
_aream_ponere (
    Opus* p,
     s32  r,
     s32  x_a,
     s32  x_b,
     s32  x_i0,
     s32  x_i1)
{
    OppidumArea* a = &p->o->area;

    a->adest        = VERUM;
    a->x[ZEPHYRUM]  = x_a;
    a->x[I]         = x_b;
    a->x[II]        = x_i1;
    a->x[III]       = x_i0;
    a->z[ZEPHYRUM]  = _ad(p->superior[r].z, x_a) - U / II;
    a->z[I]         = _ad(p->superior[r].z, x_b) - U / II;
    a->z[II]        = _ad(p->inferior[r].z, x_i1);
    a->z[III]       = _ad(p->inferior[r].z, x_i0);
    a->y            = _ad(p->superior[r].y, (x_a + x_b) / II);
    a->imum         = _ad(p->inferior[r].y, (x_i0 + x_i1) / II);
    _occupare(p, I, r - I, x_a, x_b);
    _occupare(p, ZEPHYRUM, r, x_i0, x_i1);
}

interior vacuum
_ecclesiam_ponere (
    Opus* p,
     s32  r,
     s32  frons,
     s32  x_a,
     s32  x_b,
     s32  x_i0,
     s32  x_i1)
{
    OppidumAedificium* a = _aedificium(p, OPPIDUM_ECCLESIA,
        OPPIDUM_GRADUS_SUPERIOR, r);

    si (!a)
    {
        redde;
    }
    a->x[ZEPHYRUM]  = x_a;
    a->x[I]         = x_b;
    a->x[II]        = x_i1;
    a->x[III]       = x_i0;
    a->z[ZEPHYRUM]  = _ad(p->superior[r].z, x_a);
    a->z[I]         = _ad(p->superior[r].z, x_b);
    a->z[II]        = _ad(p->inferior[r].z, x_i1);
    a->z[III]       = _ad(p->inferior[r].z, x_i0);
    _recedere(a, _sagitta(&p->superior[r], x_a, x_b, I), _maior(U / II,
        _sagitta(&p->inferior[r], x_i0, x_i1, -I)));
    a->limen_superum  = p->o->area.y;
    a->limen_inferum  = _ad(p->inferior[r].y, (x_i0 + x_i1) / II);
    a->cornix         = a->limen_superum + XI * U;
    a->fastigium      = (a->z[II] - a->z[I]) * XIX / C;
    a->tectum         = OPPIDUM_TECTUM_SECUNDUM;
    a->frons          = frons;
    _occupare(p, I, r - I, x_a, x_b);
    _occupare(p, ZEPHYRUM, r, x_i0, x_i1);
}

/* limes seriei in linea superiore et inferiore: a medio leniter
 * divergit (partes ex M) */
interior vacuum
_limitem (
    constans Opus* p,
              s32  r,
              s32  ordo,
              s32  medium,
              s32  divergentia,
              s32* xs,
              s32* x_i)
{
    s32 d = (s32)((s64)medium * divergentia / 1000);

    *xs   = medium - d;
    *x_i  = medium + d;
    si (ordo > ZEPHYRUM)
    {
        *x_i += _inter(p, -U * II / V, U * II / V, RIVUS_LIMITUM, r * C
            + ordo);
    }
}

/* partes in ordinem ponere: [ab, usque] domibus implere */
interior s32
_domibus_implere (
    constans Opus* p,
              s32  r,
              s32  ab,
              s32  usque,
              s32* limites,
              i32* genera,
              s32  n)
{
    constans OppidumPraecepta* q = &p->o->praecepta;
    s32 media    = (q->frons_minima + q->frons_maxima) * U / II
        - (r == p->viae ? U * II / III : ZEPHYRUM);
    s32 spatium  = usque - ab;
    s32 numerus;
    s32 summa    = ZEPHYRUM;
    s32 currens  = ZEPHYRUM;
    /* series infima e valle videtur: frontes valde inaequales */
    s32 angusta  = r == p->viae ? 620 : 780;
    s32 lata     = r == p->viae ? 1700 : 1240;
    s32 k;

    si (spatium < DOMUS_MINIMA)
    {
        redde n;
    }
    numerus = (spatium + media / II) / media;
    numerus = _maior(numerus, (spatium + q->frons_maxima * U - I)
        / (q->frons_maxima * U));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += _inter(p, angusta, lata, RIVUS_FRONTIUM, r * C + n
            + k);
    }
    per (k = ZEPHYRUM; k < numerus && n < PARTIUM_MAXIMUM - I; k++)
    {
        genera[n]   = PARS_DOMUS;
        limites[n]  = ab + (s32)((s64)spatium * currens / summa);
        currens += _inter(p, angusta, lata, RIVUS_FRONTIUM, r * C
            + n);
        n++;
    }
    redde n;
}

interior vacuum
_seriem_implere (
    Opus* p,
     s32  r)
{
    Propria propria[VI];
        s32 limites[PARTIUM_MAXIMUM + I];
        s32 fines[PARTIUM_MAXIMUM + I];
        i32 genera[PARTIUM_MAXIMUM + I];
        s32 propriorum  = ZEPHYRUM;
        s32 n           = ZEPHYRUM;
        s32 latera[II];
        s32 divergentia;
        s32 currens;
        s32 restat     = ZEPHYRUM;
        s32 latus;
        s32 frons      = ZEPHYRUM;
        s32 k;
        s32 j;
        s32 lata_supra[II];
        s32 lata_infra[II];

    /* quam late series supra et infra pateat */
    per (k = ZEPHYRUM; k < II; k++)
    {
        latus          = k == ZEPHYRUM ? -I : I;
        lata_supra[k]  = _dimidium(p, latus, p->superior[r].z[
            DIMIDIUM]);
        lata_supra[k]  = _dimidium(p, latus, _ad(p->superior[r].z,
            latus * lata_supra[k])) - U * VI / V;
        lata_infra[k]  = _dimidium(p, latus, p->inferior[r].z[
            DIMIDIUM]);
        lata_infra[k]  = _dimidium(p, latus, _ad(p->inferior[r].z,
            latus * lata_infra[k])) - U * VI / V;
    }
    divergentia = 1000 * (lata_infra[ZEPHYRUM] + lata_infra[I]
        - lata_supra[ZEPHYRUM] - lata_supra[I])
        / (lata_infra[ZEPHYRUM] + lata_infra[I] + lata_supra[ZEPHYRUM]
            + lata_supra[I]);
    /* series infima ipsa murus est: ad moenia pertinet. Ceterae minus
     * divergunt; angulus residuus hortus est */
    si (r < p->viae)
    {
        divergentia = divergentia * II / V;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 supra  = (s32)((s64)lata_supra[k] * 1000
            / (1000 - divergentia));
        s32 infra  = (s32)((s64)lata_infra[k] * 1000
            / (1000 + divergentia));

        latera[k] = _minor(supra, infra);
    }
    latera[ZEPHYRUM] = -latera[ZEPHYRUM];

    /* partes propriae */
    latus = fixus_fortuitum(ZEPHYRUM, RIVUS_SCALARUM, p->semen)
        < FIXUS_DIMIDIUM ? -I : I;
    si (r & I)
    {
        latus = -latus;
    }
    si (r < p->viae)
    {
        s32 ad = latus < ZEPHYRUM ? -latera[ZEPHYRUM] : latera[I];

        propria[propriorum].genus     = PARS_SCALAE;
        propria[propriorum].latitudo  = SCALAE_LATITUDO;
        propria[propriorum].medium    = r == ZEPHYRUM ? ZEPHYRUM
            : latus * _inter(p, ad / IV, ad * III / V, RIVUS_SCALARUM,
                r);
        propriorum++;
        si (r > ZEPHYRUM && latera[I] - latera[ZEPHYRUM] > LII * U)
        {
            ad = latus < ZEPHYRUM ? latera[I] : -latera[ZEPHYRUM];
            propria[propriorum].genus = PARS_SCALAE;
            propria[propriorum].latitudo = SCALAE_LATITUDO;
            propria[propriorum].medium    = -latus * _inter(p, ad / II,
                ad * III / IV, RIVUS_SCALARUM, r + X);
            propriorum++;
        }
    }
    si (r == p->viae / II && r > ZEPHYRUM)
    {
        /* area et ecclesia prope medium, ex altera parte scalarum */
        frons = latus;
        propria[propriorum].genus     = latus > ZEPHYRUM ? PARS_ECCLESIA
            : PARS_AREA;
        propria[propriorum].latitudo  = (latus > ZEPHYRUM ? XV : XIII)
            * U;
        propria[propriorum].medium    = -latus * II * U - VII * U;
        propriorum++;
        propria[propriorum].genus     = latus > ZEPHYRUM ? PARS_AREA
            : PARS_ECCLESIA;
        propria[propriorum].latitudo  = (latus > ZEPHYRUM ? XIII : XV)
            * U;
        propria[propriorum].medium    = -latus * II * U + VII * U;
        propriorum++;
    }
    per (k = I; k < propriorum; k++)
    {
        Propria x = propria[k];

        per (j = k; j > ZEPHYRUM && propria[j - I].medium > x.medium;
             j--)
        {
            propria[j] = propria[j - I];
        }
        propria[j] = x;
    }
    per (k = ZEPHYRUM; k < propriorum; k++)
    {
        restat += propria[k].latitudo;
    }

    currens = latera[ZEPHYRUM];
    per (k = ZEPHYRUM; k < propriorum; k++)
    {
        s32 initium = fixus_coge(propria[k].medium
            - propria[k].latitudo / II, currens, _maior(currens,
                latera[I] - restat));
        s32 hiatus  = initium - currens;

        /* locus domui angustior: aut nullus aut unius domus */
        si (hiatus < DOMUS_MINIMA)
        {
            initium = hiatus * II < DOMUS_MINIMA ? currens
                : currens + DOMUS_MINIMA;
        }
        n           = _domibus_implere(p, r, currens, initium, limites,
            genera, n);
        limites[n]  = initium;
        genera[n]   = propria[k].genus;
        n++;
        currens  = initium + propria[k].latitudo;
        restat   -= propria[k].latitudo;
    }
    j = n;
    n = _domibus_implere(p, r, currens, latera[I], limites, genera, n);
    limites[n] = n > j ? latera[I] : currens;

    /* limites communes: vicini easdem duas partes parietis habent */
    per (k = ZEPHYRUM; k <= n; k++)
    {
        s32 medium  = limites[k];
        b32 finis   = k == ZEPHYRUM || k == n;

        _limitem(p, r, finis ? ZEPHYRUM : k, medium, divergentia,
            &limites[k], &fines[k]);
    }
    /* ecclesia limen areae legit: area prima ponitur */
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (genera[k] == PARS_AREA)
        {
            _aream_ponere(p, r, limites[k], limites[k + I], fines[k],
                fines[k + I]);
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        commutatio (genera[k])
        {
            casus PARS_DOMUS:
                _domum_ponere(p, r, k, limites[k], limites[k + I],
                    fines[k], fines[k + I]);
                frange;
            casus PARS_SCALAE:
                _scalas_ponere(p, r, limites[k], limites[k + I],
                    fines[k], fines[k + I]);
                frange;
            casus PARS_ECCLESIA:
                _ecclesiam_ponere(p, r, frons, limites[k],
                    limites[k + I], fines[k], fines[k + I]);
                frange;
            ordinarius:
                frange;
        }
    }
}


/* ==================================================
 * Turris, moenia, portae
 * ================================================== */

interior vacuum
_quadratum (
    OppidumAedificium* a,
                  s32  x0,
                  s32  z0,
                  s32  x1,
                  s32  z1)
{
    a->x[ZEPHYRUM]  = x0;
    a->x[I]         = x1;
    a->x[II]        = x1;
    a->x[III]       = x0;
    a->z[ZEPHYRUM]  = z0;
    a->z[I]         = z0;
    a->z[II]        = z1;
    a->z[III]       = z1;
}

interior vacuum
_turrim_ponere (
    Opus* p)
{
              Oppidum* o     = p->o;
    OppidumAedificium* a   = _aedificium(p, OPPIDUM_TURRIS,
        OPPIDUM_GRADUS_TURRIS, -I);
                  s32 semi = _inter(p, U * XVI / V, U * XIX / V,
                      RIVUS_LATERUM, C);
                  s32 h;

    si (!a)
    {
        redde;
    }
    _quadratum(a, -semi, U - semi, semi, U + semi);
    h                  = o->altitudo(o->datum, ZEPHYRUM, U);
    a->limen_superum   = h;
    a->limen_inferum   = h;
    a->cornix          = h + o->praecepta.turris * U;
    a->tectum          = OPPIDUM_TECTUM_PLANUM;
    a->ianua_inferior  = VERUM;
}

interior vacuum
_murum_addere (
    Opus* p,
     i32  genus,
     i32  gradus,
     s32  x0,
     s32  z0,
     s32  x1,
     s32  z1,
     s32  supra,
     s32  crassitudo)
{
         Oppidum* o = p->o;
    OppidumMurus* m;
             s32  h0;
             s32  h1;

    si (o->murorum >= OPPIDUM_MURI_MAXIMI)
    {
        redde;
    }
    h0                   = o->altitudo(o->datum, x0, z0);
    h1                   = o->altitudo(o->datum, x1, z1);
    m                    = &o->muri[o->murorum++];
    m->genus             = genus;
    m->gradus            = gradus;
    m->x[ZEPHYRUM]       = x0;
    m->x[I]              = x1;
    m->z[ZEPHYRUM]       = z0;
    m->z[I]              = z1;
    m->imum[ZEPHYRUM]    = _minor(h0, h1) - II * U;
    m->imum[I]           = m->imum[ZEPHYRUM];
    m->summum[ZEPHYRUM]  = _maior(h0, h1) + supra;
    m->summum[I]         = m->summum[ZEPHYRUM];
    m->crassitudo        = crassitudo;
}

/* moenia a z0 ad z1 latere dato, in partes circa VI unitatum */
interior vacuum
_moenia_ducere (
    Opus* p,
     s32  latus,
     s32  z0,
     s32  z1)
{
    s32 n = _maior(I, (z1 - z0 + III * U) / (VI * U));
    s32 k;

    si (z1 - z0 < U)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 a = z0 + (z1 - z0) * k / n;
        s32 b = z0 + (z1 - z0) * (k + I) / n;

        _murum_addere(p, OPPIDUM_MOENIA, OPPIDUM_GRADUS_MOENIA,
            latus * (_dimidium(p, latus, a) + U / II), a,
            latus * (_dimidium(p, latus, b) + U / II), b,
            U * XV / II, U * VI / V);
    }
}

/* porta in fine viae k; redde fines eius in z */
interior vacuum
_portam_ponere (
    Opus* p,
     s32  latus,
     s32  k,
     b32  magna,
     s32* z0,
     s32* z1)
{
    OppidumAedificium* a = _aedificium(p, OPPIDUM_PORTA,
        OPPIDUM_GRADUS_MOENIA, -I);
    s32 x       = _viae_finis(p, k, latus);
    s32 medium  = _ad(p->media[k].z, x);
    s32 semi    = p->lata[k] / II + (magna ? U * II : U * V / IV);
    s32 intra   = x - latus * U * (magna ? II : I);
    s32 foras   = x + latus * U * (magna ? III : II);

    *z0 = medium - semi;
    *z1 = medium + semi;
    si (!a)
    {
        redde;
    }
    _quadratum(a, _minor(intra, foras), *z0, _maior(intra, foras), *z1);
    a->limen_superum  = _ad(p->media[k].y, x);
    a->limen_inferum  = a->limen_superum;
    a->hiatus         = p->lata[k] - (magna ? ZEPHYRUM : U / II);
    a->fornix         = magna ? U * VI : U * V;
    a->cornix         = a->limen_superum + (magna ? XIV : IX) * U;
    a->tectum         = OPPIDUM_TECTUM_PLANUM;
    a->frons          = latus;
}


/* ==================================================
 * Viae extra portas
 * ================================================== */

/* taenia a porta foras: singulis punctis unitates II, 'cadit' partes ex
 * M; margo a sursum (z minor). Redde: imum vallis attactum */
interior b32
_foras_ducere (
             Opus* p,
              s32  latus,
              s32  k,
              s32  cadit,
              s32  puncta,
              s32  semi,
    OppidumTaenia* t)
{
    Oppidum* o = p->o;
        s32  x[OPPIDUM_TAENIAE_PUNCTA];
        s32  z[OPPIDUM_TAENIAE_PUNCTA];
        s32  y0        = _ad(p->media[k].y, _viae_finis(p, k, latus));
        s32  via       = ZEPHYRUM;
        b32  attactum  = FALSUM;
        s32  n;
        s32  i;

    x[ZEPHYRUM]     = _viae_finis(p, k, latus);
    z[ZEPHYRUM]     = _ad(p->media[k].z, x[ZEPHYRUM]);
    t->y[ZEPHYRUM]  = y0;
    /* per portam recta */
    x[I]     = x[ZEPHYRUM] + latus * IV * U;
    z[I]     = z[ZEPHYRUM];
    t->y[I]  = y0;
    per (n = II; n < puncta; n++)
    {
        s32 d;
        s32 y;

        x[n] = x[n - I] + latus * II * U;
        si (_absolutum(x[n]) > o->praecepta.via_ultima * U)
        {
            attactum = o->praecepta.via_ultima < OPPIDUM_VIA_ULTIMA;
            frange;
        }
        y = y0 - (s32)((s64)via * cadit / 1000);
        z[n] = _aequare(o, x[n], z[n - I], U * XII / V, y);
        d = z[n] - z[n - I];
        via += (s32)fixus_radix((i64)((s64)d * d + (s64)IV * U * U));
        t->y[n] = y;
        si (cadit > ZEPHYRUM && y < U * o->praecepta.via_ima)
        {
            attactum = VERUM;
            n++;
            frange;
        }
    }
    /* z lenire: a porta tertium punctum incipit */
    per (i = ZEPHYRUM; i < IV; i++)
    {
        s32 j;

        per (j = II; j < n - I; j++)
        {
            z[j] = (z[j - I] + II * z[j] + z[j + I]) / IV;
        }
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        s32 j    = _minor(i + I, n - I);
        s32 h    = _maior(i - I, ZEPHYRUM);
        s32 d_x  = x[j] - x[h];
        s32 d_z  = z[j] - z[h];
        s32 l    = _maior(I, (s32)fixus_radix((i64)((s64)d_x * d_x
            + (s64)d_z * d_z)));
        /* normalis deorsum versa (z crescens) */
        s32 nx   = -d_z * latus;
        s32 n_z  = d_x * latus;

        t->a_x[i] = x[i] - nx * semi / l;
        t->a_z[i] = z[i] - n_z * semi / l;
        t->b_x[i] = x[i] + nx * semi / l;
        t->b_z[i] = z[i] + n_z * semi / l;
    }
    t->puncta = n;
    t->strata = II;
    redde attactum;
}

/* punctum intra quadrangulum convexum (margine aucto)? Anguli ordine
 * circulari */
interior b32
_intra (
    constans s32* x,
    constans s32* z,
             s32  p_x,
             s32  p_z,
             s32  margo)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j    = (k + I) & III;
        s32 d_x  = x[j] - x[k];
        s32 d_z  = z[j] - z[k];
        s64 l    = (s64)fixus_radix((i64)((s64)d_x * d_x
            + (s64)d_z * d_z));

        si (  (s64)d_x * (p_z - z[k]) - (s64)d_z * (p_x - x[k])
            < -(s64)margo * l)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* anguli aut latera media domus a in b? */
interior b32
_tangit (
    constans OppidumAedificium* a,
    constans OppidumAedificium* b)
{
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 i = k / II;
        s32 j = (i + (k & I)) & III;

        si (_intra(b->x, b->z, (a->x[i] + a->x[j]) / II, (a->z[i]
            + a->z[j]) / II, U))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* domus extra portam, supra viam carrariam */
interior vacuum
_suburbium_ponere (
                      Opus* p,
                       s32  latus,
    constans OppidumTaenia* t)
{
    /* puncta viae inter quae frontes stant: duae iunctae, una sola */
    hic_manens constans s32  INITIA[III]  = { 6, 10, 21 };
                    Oppidum* o            = p->o;
                        s32  k;

    per (k = ZEPHYRUM; k < o->praecepta.suburbium && k < III; k++)
    {
        s32 i = INITIA[k];
        s32 j = i + IV;
        s32 d_x;
        s32 d_z;
        s32 l;
        s32 alta = _inter(p, VIII * U, X * U, RIVUS_DOMORUM, k + 9000);
        s32 q;
        s32 sinister;
        s32 dexter;
        OppidumAedificium* a;

        si (j >= t->puncta)
        {
            redde;
        }
        a = _aedificium(p, OPPIDUM_DOMUS, OPPIDUM_GRADUS_SUBURBIUM, -I);
        si (!a)
        {
            redde;
        }
        sinister  = latus > ZEPHYRUM ? i : j;
        dexter    = latus > ZEPHYRUM ? j : i;
        /* normalis communis, ne parietes vicinorum se secent */
        d_x = t->b_x[INITIA[k > I ? k : ZEPHYRUM] + IV]
            - t->a_x[INITIA[k > I ? k : ZEPHYRUM] + IV];
        d_z = t->b_z[INITIA[k > I ? k : ZEPHYRUM] + IV]
            - t->a_z[INITIA[k > I ? k : ZEPHYRUM] + IV];
        l   = _maior(I, (s32)fixus_radix((i64)((s64)d_x * d_x
            + (s64)d_z * d_z)));
        a->x[III]         = t->a_x[sinister] - d_x * U / (III * l);
        a->z[III]         = t->a_z[sinister] - d_z * U / (III * l);
        a->x[II]          = t->a_x[dexter] - d_x * U / (III * l);
        a->z[II]          = t->a_z[dexter] - d_z * U / (III * l);
        a->x[ZEPHYRUM]    = a->x[III] - (s32)((s64)d_x * alta / l);
        a->z[ZEPHYRUM]    = a->z[III] - (s32)((s64)d_z * alta / l);
        a->x[I]           = a->x[II] - (s32)((s64)d_x * alta / l);
        a->z[I]           = a->z[II] - (s32)((s64)d_z * alta / l);
        a->limen_inferum  = (t->y[i] + t->y[j]) / II;
        a->limen_superum  = _maior(o->altitudo(o->datum, a->x[ZEPHYRUM],
            a->z[ZEPHYRUM]), o->altitudo(o->datum, a->x[I], a->z[I]));
        q = _inter(p, U * XV / II, U * XIX / II, RIVUS_DOMORUM,
            k + 9100);
        a->cornix          = _maior(a->limen_inferum + q,
            a->limen_superum + V * U);
        a->ianua_inferior  = VERUM;
        a->tectum          = OPPIDUM_TECTUM_SECUNDUM;
        a->fastigium       = alta * _inter(p, XIII, XVII, RIVUS_DOMORUM,
            k + 9200) / C;
        /* in flexu viae domus sola vicinam tangere potest: omittitur */
        si (k == II && (_tangit(a, a - I) || _tangit(a - I, a)))
        {
            o->aedificiorum--;
        }
    }
}

/* anguli sacelli post punctum @n semitae */
interior vacuum
_sacelli_angulos (
      constans OppidumTaenia* t,
                         s32  n,
           OppidumAedificium* a)
{
    s32 x;
    s32 z;
    s32 d_x;
    s32 d_z;
    s32 l;

    x    = (t->a_x[n] + t->b_x[n]) / II;
    z    = (t->a_z[n] + t->b_z[n]) / II;
    d_x  = x - (t->a_x[n - III] + t->b_x[n - III]) / II;
    d_z  = z - (t->a_z[n - III] + t->b_z[n - III]) / II;
    l    = _maior(I, (s32)fixus_radix((i64)((s64)d_x * d_x + (s64)d_z
        * d_z)));
    x += d_x * U / l;
    z += d_z * U / l;
    /* anguli ordine ceterorum: III et II in fronte */
    a->x[III]       = x + d_z * II * U / l;
    a->z[III]       = z - d_x * II * U / l;
    a->x[II]        = x - d_z * II * U / l;
    a->z[II]        = z + d_x * II * U / l;
    a->x[ZEPHYRUM]  = a->x[III] + d_x * V * U / l;
    a->z[ZEPHYRUM]  = a->z[III] + d_z * V * U / l;
    a->x[I]         = a->x[II] + d_x * V * U / l;
    a->z[I]         = a->z[II] + d_z * V * U / l;
}

/* quantum solum nativum sub sacello a limine @y recedat: infra
 * pendet, supra collis intrat (ter minus nocet) */
interior s32
_sacelli_vitium (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           s32  y)
{
    s32 vitium = ZEPHYRUM;
    s32 i;
    s32 j;

    per (j = ZEPHYRUM; j <= IV; j++)
    {
        per (i = ZEPHYRUM; i <= IV; i++)
        {
            s32 a_x = a->x[III] + (a->x[II] - a->x[III]) * i / IV;
            s32 a_z = a->z[III] + (a->z[II] - a->z[III]) * i / IV;
            s32 b_x = a->x[ZEPHYRUM]
                + (a->x[I] - a->x[ZEPHYRUM]) * i / IV;
            s32 b_z = a->z[ZEPHYRUM]
                + (a->z[I] - a->z[ZEPHYRUM]) * i / IV;
            s32 s   = o->altitudo(o->datum, a_x + (b_x - a_x) * j / IV,
                a_z + (b_z - a_z) * j / IV) - y;

            vitium = _maior(vitium, s < ZEPHYRUM ? -s : s / III);
        }
    }
    redde vitium;
}

/* sacellum in fine semitae: frons viam spectat. Si ibi rupes cadit,
 * semita brevior fit usque ad solum quod sacellum ferat; si nusquam,
 * ubi minime pendet */
interior vacuum
_sacellum_ponere (
             Opus* p,
    OppidumTaenia* t)
{
              Oppidum* o        = p->o;
    OppidumAedificium* a;
                  s32  n        = t->puncta - I;
                  s32  optimum  = SPATIUM_MAGNUM;
                  s32  i;
                  s32  k;

    si (n < VI)
    {
        redde;
    }
    a = _aedificium(p, OPPIDUM_SACELLUM, OPPIDUM_GRADUS_MOENIA, -I);
    si (!a)
    {
        redde;
    }
    per (i = n; i >= VI && optimum > OPPIDUM_SACELLI_CASUS; i--)
    {
        s32 vitium;

        _sacelli_angulos(t, i, a);
        vitium = _sacelli_vitium(o, a, t->y[i]);
        si (vitium < optimum)
        {
            optimum  = vitium;
            n        = i;
        }
    }
    _sacelli_angulos(t, n, a);
    t->puncta         = n + I;
    a->limen_inferum  = t->y[n];
    a->limen_superum  = t->y[n];
    a->cornix         = t->y[n] + U * XXIII / V;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        a->cornix = _maior(a->cornix, o->altitudo(o->datum, a->x[k],
            a->z[k]) + III * U);
    }
    a->ianua_inferior  = VERUM;
    a->tectum          = OPPIDUM_TECTUM_TRANSVERSUM;
    a->fastigium       = U * VII / V;
}

interior vacuum
_moenia_ponere (
    Opus* p)
{
    Oppidum* o       = p->o;
        s32  infima  = p->viae - I;
        s32  media   = _maior(ZEPHYRUM, p->viae - III);
    /* humerus collis semitam accipit, latus humilius viam carrariam */
    s32 z_humeri   = p->media[media].z[DIMIDIUM];
    s32 latus      = o->altitudo(o->datum, XC * U, z_humeri)
        < o->altitudo(o->datum, -XC * U, z_humeri) ? I : -I;
    OppidumTaenia* via;
    OppidumTaenia* t;
              s32  s;

    via = _taeniam(p, OPPIDUM_VIA_PORTAE, OPPIDUM_GRADUS_MOENIA, -I);
    si (   via && !_foras_ducere(p, latus, infima,
        o->praecepta.via_cadit,
        OPPIDUM_TAENIAE_PUNCTA, U * XI / V, via))
    {
        /* latere altero, si ibi vallis attingitur */
        si (_foras_ducere(p, -latus, infima,
            o->praecepta.via_cadit,
            OPPIDUM_TAENIAE_PUNCTA, U * XI / V, via))
        {
            latus = -latus;
        }
        alioquin
        {
            (vacuum)_foras_ducere(p, latus, infima,
                o->praecepta.via_cadit,
                OPPIDUM_TAENIAE_PUNCTA, U * XI / V, via);
        }
    }
    o->latus_portae = latus;
    t = _taeniam(p, OPPIDUM_SEMITA, OPPIDUM_GRADUS_MOENIA, -I);
    si (t)
    {
        (vacuum)_foras_ducere(p, -latus, media, -LX, XLIV, U * VI / V,
            t);
        _sacellum_ponere(p, t);
    }

    per (s = -I; s <= I; s += II)
    {
        s32 k      = s == latus ? infima : media;
        s32 z0;
        s32 z1;
        s32 finis  = _ad(p->inferior[p->viae].z, s * _dimidium(p, s,
            o->praecepta.longitudo * U)) - U;
        s32 x      = s * (_dimidium(p, s, finis) + U / II);
        OppidumAedificium* a;

        _portam_ponere(p, s, k, s == latus, &z0, &z1);
        /* a turri ad initium muri */
        _murum_addere(p, OPPIDUM_MOENIA, OPPIDUM_GRADUS_MOENIA,
            s * III * U, U, s * (_dimidium(p, s, II * U) + U / II),
            II * U, U * VII, U * VI / V);
        _moenia_ducere(p, s, II * U, z0 + U / IV);
        /* turricula portam non tangit */
        finis  = _maior(finis, z1 + VI * U);
        x      = s * (_dimidium(p, s, finis) + U / II);
        _moenia_ducere(p, s, z1 - U / IV, finis - II * U);
        a = _aedificium(p, OPPIDUM_TURRICULA, OPPIDUM_GRADUS_MOENIA,
            -I);
        si (a)
        {
            _quadratum(a, x - U * XI / IV, finis - U * V, x + U * XI
                / IV, finis + U / II);
            a->limen_superum  = o->altitudo(o->datum, x, finis - U * V);
            a->limen_inferum  = a->limen_superum;
            a->cornix         = a->limen_superum + U * X;
            a->tectum         = OPPIDUM_TECTUM_PLANUM;
        }
    }
    si (via)
    {
        _suburbium_ponere(p, latus, via);
    }
}


/* ==================================================
 * Plutei, arcus, cellae
 * ================================================== */

/* ubi margo viae nihil tangit: murus humilis */
interior vacuum
_pluteos_ponere (
    Opus* p)
{
    s32 k;
    s32 margo;

    per (k = ZEPHYRUM; k < p->viae; k++)
    {
        s32 a = _viae_finis(p, k, -I);
        s32 b = _viae_finis(p, k, I);

        per (margo = ZEPHYRUM; margo < II; margo++)
        {
            s32 i = ZEPHYRUM;
            s32 j;

            /* hiatus unius unitatis inter domos murum non poscit */
            per (j = I; j < SPECIMINA - I; j++)
            {
                si (   p->occupata[margo][k][j - I]
                    && p->occupata[margo][k][j + I])
                {
                    p->occupata[margo][k][j] = I;
                }
            }

            dum (i < SPECIMINA - I)
            {
                         s32  initium;
                         s32  x0;
                         s32  x1;
                         s32  z0;
                         s32  z1;
                         s32  semi = p->lata[k] / II + U / IV;
                OppidumMurus* m;

                si (   p->occupata[margo][k][i]
                    || (i - DIMIDIUM + I) * U <= a
                    || (i - DIMIDIUM) * U     >= b)
                {
                    i++;
                    perge;
                }
                initium = i;
                dum (   i < SPECIMINA - I && i < initium + IV
                     && !p->occupata[margo][k][i]
                     && (i - DIMIDIUM) * U < b)
                {
                    i++;
                }
                x0 = _maior(a, (initium - DIMIDIUM) * U);
                x1 = _minor(b, (i - DIMIDIUM) * U);
                si (margo == ZEPHYRUM)
                {
                    semi = -semi;
                }
                x0 = _maior(x0, -_dimidium(p, -I, _ad(p->media[k].z, x0)
                    + semi));
                x1 = _minor(x1, _dimidium(p, I, _ad(p->media[k].z, x1)
                    + semi));
                si (x1 - x0 < U / II)
                {
                    perge;
                }
                z0 = _ad(p->media[k].z, x0) + semi;
                z1 = _ad(p->media[k].z, x1) + semi;
                _murum_addere(p, OPPIDUM_PLUTEUS, _gradus_seriei(k), x0,
                    z0, x1, z1, U / II, U / II);
                m = &p->o->muri[p->o->murorum - I];
                m->summum[ZEPHYRUM] = _maior(m->summum[ZEPHYRUM],
                    _maior(_ad(p->media[k].y, x0), _ad(p->media[k].y,
                        x1)) + U * V / IV);
                m->summum[I] = m->summum[ZEPHYRUM];
            }
        }
    }
}

/* domus seriei r cuius margo (superior aut inferior) [x0, x1] totum
 * tenet et saltem ad 'summum' surgit */
interior constans OppidumAedificium*
_domum_marginis (
    constans Opus* p,
              s32  r,
              b32  superior,
              s32  x0,
              s32  x1,
              s32  summum)
{
    s32 k;

    per (k = ZEPHYRUM; k < p->o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &p->o->aedificia[k];
        s32 sinister = superior ? a->x[ZEPHYRUM] : a->x[III];
        s32 dexter = superior ? a->x[I] : a->x[II];

        si (   a->genus == OPPIDUM_DOMUS && a->series == r
            && sinister <= x0 && dexter >= x1 && a->cornix >= summum)
        {
            redde a;
        }
    }
    redde NIHIL;
}

interior vacuum
_arcus_ponere (
    Opus* p)
{
    Oppidum* o = p->o;
        s32  k;
        s32  modus;
        s32  n;

    per (k = I; k < p->viae; k++)
    {
        s32 prior = -SPATIUM_MAGNUM;

        per (modus = ZEPHYRUM; modus < II; modus++)
        {
            b32 camera = modus == ZEPHYRUM;

            /* camera una, deinde arcus nudus unus, per viam */
            per (n = ZEPHYRUM; n < LX; n++)
            {
                s32 semi  = camera ? _inter(p, U * III / II, U * V / II,
                    RIVUS_ARCUUM, k * 1000 + n) : U / II;
                s32 a = _viae_finis(p, k, -I) + V * U;
                s32 b = _viae_finis(p, k, I) - V * U;
                s32 x     = _inter(p, a, b, RIVUS_ARCUUM, k * 1000
                    + modus * C + n + 500);
                s32 y     = _ad(p->media[k].y, x);
                s32 summum = y + VIA_ARCUS + (camera ? U * VII / II
                    : U * III / II);
                         s32  margo = p->lata[k] / II + U * III / IV;
                OppidumArcus* c;

                si (   _absolutum(x - prior) < IX * U
                    || o->arcuum >= OPPIDUM_ARCUS_MAXIMI
                    || !_domum_marginis(p, k, FALSUM, x - semi,
                        x + semi, summum)
                    || !_domum_marginis(p, k + I, VERUM, x - semi,
                        x + semi, summum))
                {
                    perge;
                }
                c          = &o->arcus[o->arcuum++];
                c->camera  = camera;
                c->gradus  = _maior(k, I) > I ? OPPIDUM_GRADUS_MOENIA
                    : OPPIDUM_GRADUS_MOENIA;
                c->x[ZEPHYRUM]  = x - semi;
                c->x[I]         = x + semi;
                c->x[II]        = x + semi;
                c->x[III]       = x - semi;
                c->z[ZEPHYRUM]  = _ad(p->media[k].z, x - semi) - margo;
                c->z[I]         = _ad(p->media[k].z, x + semi) - margo;
                c->z[II]        = _ad(p->media[k].z, x + semi) + margo;
                c->z[III]       = _ad(p->media[k].z, x - semi) + margo;
                c->via          = y;
                c->imum         = y + VIA_ARCUS;
                c->summum       = summum;
                prior           = x;
                frange;
            }
        }
    }
}

/* ostia cellarum ad pedem rupis, sub domibus infimis */
interior vacuum
_cellas_ponere (
    Opus* p)
{
    Oppidum* o = p->o;
        s32  k;
        s32  prior = -SPATIUM_MAGNUM;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a  = &o->aedificia[k];
                               s32  x   =
                                   (a->x[II] + a->x[III]) / II;
                               s32 z   =
                                   (a->z[II] + a->z[III]) / II;
                               s32 n;

        si (   a->genus    != OPPIDUM_DOMUS || a->series != p->viae
            || o->cellarum >= OPPIDUM_CELLAE_MAXIMAE
            || x - prior < XII * U
            || _inter(p, ZEPHYRUM, C, RIVUS_CELLARUM, k) > LX)
        {
            perge;
        }
        /* pes: ubi solum praeceps esse desinit; humilis: nulla cella */
        per (n = ZEPHYRUM; n < XII && o->altitudo(o->datum, x, z)
             - o->altitudo(o->datum, x, z + U) > U; n++)
        {
            z += U / II;
        }
        si (a->limen_inferum - o->altitudo(o->datum, x, z) < VI * U)
        {
            perge;
        }
        o->cellae[o->cellarum].x = x;
        o->cellae[o->cellarum].z = z;
        o->cellae[o->cellarum].y = o->altitudo(o->datum, x, z);
        o->cellarum++;
        prior = x;
    }
}


/* ==================================================
 * Solum
 * ================================================== */

/* distantia a puncto ad segmentum; *pars 0 .. FIXUS_UNUM */
interior s32
_a_segmento (
    s32  p_x,
    s32  p_z,
    s32  a_x,
    s32  a_z,
    s32  b_x,
    s32  b_z,
    s32* pars)
{
    s64 d_x  = b_x - a_x;
    s64 d_z  = b_z - a_z;
    s64 l    = d_x * d_x + d_z * d_z;
    s64 t    = l > ZEPHYRUM ? ((p_x - a_x) * d_x + (p_z - a_z) * d_z)
        * FIXUS_UNUM / l : ZEPHYRUM;
    s64 e_x;
    s64 e_z;

    t      = t < ZEPHYRUM ? ZEPHYRUM : t > FIXUS_UNUM ? FIXUS_UNUM : t;
    e_x    = p_x - a_x - d_x * t / FIXUS_UNUM;
    e_z    = p_z - a_z - d_z * t / FIXUS_UNUM;
    *pars  = (s32)t;
    redde (s32)fixus_radix((i64)(e_x * e_x + e_z * e_z));
}

/* intra moenia? */
interior b32
_in_oppido (
    constans Opus* p,
              s32  x,
              s32  z)
{
    redde z > -U * II && z < _ad(p->inferior[p->viae].z, x)
        && _absolutum(x) < _dimidium(p, x < ZEPHYRUM ? -I : I, z) + U
            / II;
}

/* solum sub quadrangulis taeniae ipsis: media via et latitudo (infra) in
 * flexibus, ad portas et ad pedem scalarum pavimentum totum non tenent */
interior s32
_sub_taenia (
    constans OppidumTaenia* t,
                       s32  x,
                       s32  z,
                       s32  h)
{
    s32 i;

    per (i = ZEPHYRUM; i + I < t->strata; i++)
    {
        s32 q_x[IV];
        s32 q_z[IV];
        s32 pars = ZEPHYRUM;
        s32 p_x;
        s32 p_z;
        b32 retro;

        q_x[ZEPHYRUM]  = t->a_x[i];
        q_x[I]         = t->b_x[i];
        q_x[II]        = t->b_x[i + I];
        q_x[III]       = t->a_x[i + I];
        si (   x < _minor(_minor(q_x[ZEPHYRUM], q_x[I]), _minor(q_x[II],
                q_x[III])) - II * U
            || x > _maior(_maior(q_x[ZEPHYRUM], q_x[I]), _maior(q_x[II],
                q_x[III])) + II * U)
        {
            perge;
        }
        q_z[ZEPHYRUM]  = t->a_z[i];
        q_z[I]         = t->b_z[i];
        q_z[II]        = t->b_z[i + I];
        q_z[III]       = t->a_z[i + I];
        /* _intra angulos sinistrorsum poscit */
        retro = (s64)(q_x[I] - q_x[ZEPHYRUM]) * (q_z[III]
            - q_z[ZEPHYRUM])
            < (s64)(q_z[I] - q_z[ZEPHYRUM]) * (q_x[III]
                - q_x[ZEPHYRUM]);
        si (retro)
        {
            p_x       = q_x[I];
            p_z       = q_z[I];
            q_x[I]    = q_x[III];
            q_z[I]    = q_z[III];
            q_x[III]  = p_x;
            q_z[III]  = p_z;
        }
        si (!_intra(q_x, q_z, x, z, ORA))
        {
            perge;
        }
        (vacuum)_a_segmento(x, z, (t->a_x[i] + t->b_x[i]) / II,
            (t->a_z[i] + t->b_z[i]) / II, (t->a_x[i + I]
            + t->b_x[i + I]) / II, (t->a_z[i + I] + t->b_z[i + I]) / II,
            &pars);
        h = _minor(h, fixus_misce(t->y[i], t->y[i + I], pars)
            - DEPRESSIO);
    }
    redde h;
}

interior vacuum
_punctum_incidere (
    Opus* p,
     s32  x,
     s32  z,
    s32*  altitudo,
    s32*  spatium,
    s32*  tritum,
    b32*  sine_petra)
{
    Oppidum* o = p->o;
        s32  h = *altitudo;
        s32  k;
        b32  intra  = _in_oppido(p, x, z);

    *spatium  = SPATIUM_MAGNUM;
    *tritum   = ZEPHYRUM;
    *sine_petra = _in_oppido(p, x, z)
        && z < _ad(p->inferior[p->viae].z, x) - II * U;
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];
                           s32  semi;
                           s32  optima  = SPATIUM_MAGNUM;
                           s32  y       = ZEPHYRUM;
                           s32  fossa   = ZEPHYRUM;
                           s32  fors;
                           s32  i;

        si (t->genus == OPPIDUM_SCALAE)
        {
            s32 q_x[IV];
            s32 q_z[IV];
            s32 pars;
            /* limen solum non deprimit */
            s32 j = t->series == ZEPHYRUM ? I : ZEPHYRUM;

            i              = t->puncta - I;
            q_x[ZEPHYRUM]  = t->a_x[j];
            q_x[I]         = t->b_x[j];
            q_x[II]        = t->b_x[i];
            q_x[III]       = t->a_x[i];
            q_z[ZEPHYRUM]  = t->a_z[j];
            q_z[I]         = t->b_z[j];
            q_z[II]        = t->b_z[i];
            q_z[III]       = t->a_z[i];
            si (_intra(q_x, q_z, x, z, ORA))
            {
                pars = fixus_coge((s32)((s64)(z - q_z[ZEPHYRUM])
                    * FIXUS_UNUM / (q_z[II] - q_z[ZEPHYRUM])), ZEPHYRUM,
                        FIXUS_UNUM);
                h = _minor(h, fixus_misce(t->y[j], t->y[i], pars)
                    - DEPRESSIO - U * IV / V);
            }
            si (_intra(q_x, q_z, x, z, ZEPHYRUM))
            {
                *spatium = ZEPHYRUM;
            }
            perge;
        }
        si (t->genus == OPPIDUM_VIA)
        {
            h = _sub_taenia(t, x, z, h);
            perge;
        }
        si (intra)
        {
            perge;
        }
        /* viae extra portas: solum ad eas ducitur, aggere aut fossa */
        semi = (_absolutum(t->a_x[I] - t->b_x[I])
            + _absolutum(t->a_z[I] - t->b_z[I])) / II;
        per (i = ZEPHYRUM; i + I < t->puncta; i++)
        {
            s32 pars;
            s32 d;
            s32 c_x = (t->a_x[i] + t->b_x[i]) / II;

            si (_absolutum(x - c_x) > XXIV * U)
            {
                perge;
            }
            d = _a_segmento(x, z, c_x, (t->a_z[i] + t->b_z[i]) / II,
                (t->a_x[i + I] + t->b_x[i + I]) / II,
                (t->a_z[i + I] + t->b_z[i + I]) / II, &pars);
            si (d < optima)
            {
                optima  = d;
                y       = fixus_misce(t->y[i], t->y[i + I], pars);
                /* sub pavimento DEPRESSIO, quae ultra id evanescit */
                fossa   = i + I < t->strata ? DEPRESSIO
                    : i < t->strata ? fixus_misce(DEPRESSIO, ZEPHYRUM,
                        pars) : ZEPHYRUM;
            }
        }
        si (optima < semi + XVI * U)
        {
            /* strepitus: LXIV cellae per tegulam, ergo cellae IV et XVI
             * unitatum. orae inaequales; medium pedibus rotisque cavum */
            fors  = fixus_strepitus(x * IV, z * IV, LXIV, p->semen
                + RIVUS_VIAE_TRITAE);
            y    -= fossa + U / V - fixus_duc(U / V, fixus_gradatio(
                ZEPHYRUM, semi, optima));
            h     = fixus_misce(y, h, fixus_gradatio(semi, semi
                + VIII * U
                + fixus_duc(VI * U, fixus_strepitus(x, z, LXIV,
                p->semen)),
                optima));
            *tritum = _maior(*tritum, FIXUS_UNUM - fixus_gradatio(semi
                - U * III / IV, semi + U * III / IV + fixus_duc(U,
                fors),
                optima));
            *sine_petra = VERUM;
        }
        /* gramen in oras viae serpit */
        *spatium = _minor(*spatium, _maior(ZEPHYRUM, optima - semi + U
            * II / III));
    }
    si (intra)
    {
        per (k = ZEPHYRUM; k < p->viae; k++)
        {
            s32 d = _absolutum(z - _ad(p->media[k].z, x))
                - p->lata[k] / II;

            si (d < ORA)
            {
                h = _minor(h, _ad(p->media[k].y, x) - DEPRESSIO);
            }
            *spatium = _minor(*spatium, _maior(ZEPHYRUM, d));
        }
        si (   o->area.adest && _intra(o->area.x, o->area.z, x, z,
            ORA))
        {
            h         = _minor(h, o->area.y - DEPRESSIO);
            *spatium  = ZEPHYRUM;
        }
        /* horti: gramen, arbores nullae */
        *spatium = _minor(*spatium, U);
    }
    /* porticus cellarum quoque (_cellam: altitudo 4.4 supra y) */
    per (k = ZEPHYRUM; k < o->cellarum; k++)
    {
        constans OppidumCella* e = &o->cellae[k];

        si (   _absolutum(x - e->x) < III * U && z > e->z - IV * U
            && z < e->z + III * U)
        {
            h = _minor(h, e->y + IV * U);
        }
    }
    /* summum muri ex solo eminet */
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m = &o->muri[k];
                          s32  pars;
                          s32  d;

        si (   x < _minor(m->x[ZEPHYRUM], m->x[I]) - II * U
            || x > _maior(m->x[ZEPHYRUM], m->x[I]) + II * U
            || z < _minor(m->z[ZEPHYRUM], m->z[I]) - II * U
            || z > _maior(m->z[ZEPHYRUM], m->z[I]) + II * U)
        {
            perge;
        }
        d = _a_segmento(x, z, m->x[ZEPHYRUM], m->z[ZEPHYRUM], m->x[I],
            m->z[I], &pars);
        si (d < m->crassitudo / II + U)
        {
            h = _minor(h, fixus_misce(m->summum[ZEPHYRUM], m->summum[I],
                pars) - DEPRESSIO);
        }
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        /* tecta et summa turrium supra solum manent */
        si (   _absolutum(x - a->x[ZEPHYRUM]) < XL * U
            && _intra(a->x, a->z, x, z, U))
        {
            h = _minor(h, a->cornix - U);
        }
        si (   *spatium > ZEPHYRUM
            && _absolutum(x - a->x[ZEPHYRUM]) < XL * U
            && _intra(a->x, a->z, x, z, ZEPHYRUM))
        {
            *spatium = -U;
        }
    }
    *altitudo = h;
}

/* distantia per craticulam: transitus duo (LXIV recta, XC oblique) */
interior vacuum
_spatia_diffundere (
    s32* s)
{
    s32 lata  = OPPIDUM_SOLI_LATITUDO;
    s32 n     = OPPIDUM_SOLI_LATITUDO * OPPIDUM_SOLI_LONGITUDO;
    s32 q;

    per (q = ZEPHYRUM; q < n; q++)
    {
        s32 i = q % lata;

        si (i > ZEPHYRUM)
        {
            s[q] = _minor(s[q], s[q - I] + U);
        }
        si (q >= lata)
        {
            s[q] = _minor(s[q], s[q - lata] + U);
        }
        si (q >= lata && i > ZEPHYRUM)
        {
            s[q] = _minor(s[q], s[q - lata - I] + XC);
        }
        si (q >= lata && i < lata - I)
        {
            s[q] = _minor(s[q], s[q - lata + I] + XC);
        }
    }
    per (q = n - I; q >= ZEPHYRUM; q--)
    {
        s32 i = q % lata;

        si (i < lata - I)
        {
            s[q] = _minor(s[q], s[q + I] + U);
        }
        si (q < n - lata)
        {
            s[q] = _minor(s[q], s[q + lata] + U);
        }
        si (q < n - lata && i < lata - I)
        {
            s[q] = _minor(s[q], s[q + lata + I] + XC);
        }
        si (q < n - lata && i > ZEPHYRUM)
        {
            s[q] = _minor(s[q], s[q + lata - I] + XC);
        }
    }
}

/* intra oppidum et iuxta vias petra vestita non emergit: spatium valde
 * negativum (oppidum_locus.c id legit) */
#define SINE_PETRA  (-XL * U)

interior b32
_solum_incidere (
    Opus* p)
{
    Oppidum* o = p->o;
         i8* nuda = (i8*)piscina_conari_allocare(p->piscina,
             (memoriae_index)(OPPIDUM_SOLI_LATITUDO
             * OPPIDUM_SOLI_LONGITUDO));
    s32 i;
    s32 k;

    si (!nuda)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LONGITUDO; k++)
    {
        per (i = ZEPHYRUM; i < OPPIDUM_SOLI_LATITUDO; i++)
        {
            s32 q = k * OPPIDUM_SOLI_LATITUDO + i;
            s32 x = (i + OPPIDUM_SOLI_SINISTRA) * U;
            s32 z = (k + OPPIDUM_SOLI_SUMMUM) * U;
            b32 sine_petra;

            o->altitudines[q] = o->altitudo(o->datum, x, z);
            _punctum_incidere(p, x, z, &o->altitudines[q],
                &o->spatia[q], &o->trita[q], &sine_petra);
            nuda[q] = (i8)(sine_petra ? I : ZEPHYRUM);
        }
    }
    _spatia_diffundere(o->spatia);
    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LATITUDO
         * OPPIDUM_SOLI_LONGITUDO; k++)
    {
        si (nuda[k])
        {
            o->spatia[k] = SINE_PETRA;
        }
    }
    redde VERUM;
}

/* parietes infra solum descendunt: pes ex solo inciso, per latus
 * quodque */
interior vacuum
_pedes_ponere (
    Oppidum* o)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        OppidumAedificium* a        = &o->aedificia[k];
                      s32  minimum  = SPATIUM_MAGNUM;
                      s32  i;
                      s32  n;

        per (i = ZEPHYRUM; i < IV; i++)
        {
            s32 j = (i + I) & III;

            per (n = ZEPHYRUM; n < VIII; n++)
            {
                minimum = _minor(minimum, oppidum_solum(o, a->x[i]
                    + (a->x[j] - a->x[i]) * n / VIII, a->z[i]
                        + (a->z[j] - a->z[i]) * n / VIII));
            }
        }
        per (i = ZEPHYRUM; i < IV; i++)
        {
            /* a fronte et a tergo suus: paries altus non gravat */
            s32 j = i < II ? I - i : V - i;

            minimum   = SPATIUM_MAGNUM;
            per (n = ZEPHYRUM; n <= VIII; n++)
            {
                minimum = _minor(minimum, oppidum_solum(o, a->x[i]
                    + (a->x[j] - a->x[i]) * n / VIII, a->z[i]
                        + (a->z[j] - a->z[i]) * n / VIII));
            }
            a->pes[i] = minimum - U * III / II;
        }
        /* latera: solum inter frontem et tergum demissius sit */
        minimum = ZEPHYRUM;
        per (i = ZEPHYRUM; i < II; i++)
        {
            s32 j = III - i;

            per (n = ZEPHYRUM; n <= XVI; n++)
            {
                s32 d = oppidum_solum(o, a->x[i] + (a->x[j] - a->x[i])
                    * n / XVI, a->z[i] + (a->z[j] - a->z[i]) * n / XVI)
                    - a->pes[i] - (a->pes[j] - a->pes[i]) * n / XVI;

                minimum = _minor(minimum, d - U / II);
            }
        }
        per (i = ZEPHYRUM; i < IV; i++)
        {
            a->pes[i] += minimum;
        }
    }
}


/* ==================================================
 * Vocationes
 * ================================================== */

OppidumPraecepta
oppidum_praecepta_ordinaria (
    vacuum)
{
    OppidumPraecepta q;

    q.semen         = I;
    q.latitudo      = CX;
    q.longitudo     = XC;
    q.viae          = IV;
    q.frons_minima  = VI;
    q.frons_maxima  = X;
    q.turris        = XXX;
    q.suburbium     = III;
    q.via_ultima    = OPPIDUM_VIA_ULTIMA;
    q.via_ima       = V;
    q.via_cadit     = CXC;
    q.specula       = FALSUM;
    q.aqua          = NIHIL;
    redde q;
}

Oppidum*
oppidum_struere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
              OppidumAltitudo  altitudo,
              constans vacuum* datum)
{
    /* horae IX, XII, XV (diurnum.h): oriens +x, meridies +z */
    hic_manens constans s32 SOLES[OPPIDUM_SOLES][III] = {
        { 724, 593, 415 }, { 0, 839, 587 }, { -724, 593, 415 }
    };
           Oppidum* o;
              Opus* p;
    memoriae_index  n = (memoriae_index)(OPPIDUM_SOLI_LATITUDO
        * OPPIDUM_SOLI_LONGITUDO);
         s32 r;

    si (   !piscina || !praecepta || !altitudo
        || praecepta->latitudo < LXX || praecepta->latitudo > CXL
        || praecepta->longitudo < LX || praecepta->longitudo > CXX
        || praecepta->viae < II || praecepta->viae > IV
        || praecepta->frons_minima < V
        || praecepta->frons_maxima < praecepta->frons_minima + II
        || praecepta->frons_maxima > XVI
        || praecepta->turris < XX || praecepta->turris > L
        || praecepta->suburbium < ZEPHYRUM
        || praecepta->suburbium > III
        || praecepta->via_ultima < LX
        || praecepta->via_ultima > OPPIDUM_VIA_ULTIMA
        || praecepta->via_ima < -C || praecepta->via_ima > L
        || praecepta->via_cadit < X || praecepta->via_cadit > CCC)
    {
        redde NIHIL;
    }
    o = (Oppidum*)piscina_conari_allocare(piscina, magnitudo(Oppidum));
    p = (Opus*)piscina_conari_allocare(piscina, magnitudo(Opus));
    si (!o || !p)
    {
        redde NIHIL;
    }
    memset(o, ZEPHYRUM, magnitudo(*o));
    memset(p, ZEPHYRUM, magnitudo(*p));
    memcpy(o->soles, SOLES, magnitudo(SOLES));
    o->praecepta  = *praecepta;
    o->altitudo   = altitudo;
    o->datum      = datum;
    o->taeniae      = (OppidumTaenia*)piscina_conari_allocare(piscina,
        OPPIDUM_TAENIAE_MAXIMAE * magnitudo(OppidumTaenia));
    o->muri         = (OppidumMurus*)piscina_conari_allocare(piscina,
        OPPIDUM_MURI_MAXIMI * magnitudo(OppidumMurus));
    o->altitudines  = (s32*)piscina_conari_allocare(piscina,
        n * magnitudo(s32));
    o->spatia       = (s32*)piscina_conari_allocare(piscina,
        n * magnitudo(s32));
    o->trita        = (s32*)piscina_conari_allocare(piscina,
        n * magnitudo(s32));
    si (   !o->taeniae || !o->muri || !o->altitudines || !o->spatia
        || !o->trita)
    {
        redde NIHIL;
    }
    p->o        = o;
    p->piscina  = piscina;
    p->semen    = fixus_dispersio(praecepta->semen, 0x0bb1du, 7u);
    p->viae     = praecepta->viae;

    _vias_ducere(p);
    _series_finire(p);
    _vias_sternere(p);
    _turrim_ponere(p);
    per (r = ZEPHYRUM; r <= p->viae; r++)
    {
        _seriem_implere(p, r);
    }
    _moenia_ponere(p);
    _pluteos_ponere(p);
    _arcus_ponere(p);
    _cellas_ponere(p);
    (vacuum)oppidum_speculam_ponere(o);
    si (!_solum_incidere(p))
    {
        redde NIHIL;
    }
    oppidum_speculam_incidere(o);
    _pedes_ponere(o);
    redde o;
}

/* index faciei et pars in ea; FALSUM extra craticulam */
interior b32
_faciem (
    s32  v,
    s32  origo,
    s32  numerus,
    s32* index,
    s32* pars)
{
    s32 t = v - origo * U;

    si (t < ZEPHYRUM || t >= (numerus - I) * U)
    {
        redde FALSUM;
    }
    *index  = t / U;
    *pars   = t - *index * U;
    redde VERUM;
}

/* valor craticulae inter quattuor puncta */
interior s32
_legere (
    constans s32* valores,
             s32  i,
             s32  k,
             s32  u,
             s32  v)
{
    constans s32* a      = &valores[k * OPPIDUM_SOLI_LATITUDO + i];
             s32  supra  = a[ZEPHYRUM] * (U - u) + a[I] * u;
             s32  infra  = a[OPPIDUM_SOLI_LATITUDO] * (U - u)
                 + a[OPPIDUM_SOLI_LATITUDO + I] * u;

    redde (s32)(((s64)supra * (U - v) + (s64)infra * v) / (U * U));
}

s32
oppidum_solum (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 i;
    s32 k;
    s32 u;
    s32 v;

    si (   !_faciem(x, OPPIDUM_SOLI_SINISTRA, OPPIDUM_SOLI_LATITUDO, &i,
               &u)
        || !_faciem(z, OPPIDUM_SOLI_SUMMUM, OPPIDUM_SOLI_LONGITUDO, &k,
               &v))
    {
        redde o->altitudo(o->datum, x, z);
    }
    redde _legere(o->altitudines, i, k, u, v);
}

s32
oppidum_spatium (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 i;
    s32 k;
    s32 u;
    s32 v;

    si (   !_faciem(x, OPPIDUM_SOLI_SINISTRA, OPPIDUM_SOLI_LATITUDO, &i,
               &u)
        || !_faciem(z, OPPIDUM_SOLI_SUMMUM, OPPIDUM_SOLI_LONGITUDO, &k,
               &v))
    {
        redde SPATIUM_MAGNUM;
    }
    redde _legere(o->spatia, i, k, u, v);
}

s32
oppidum_ab_alienis (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    redde o && o->alienae ? o->alienae(o->alienarum_datum, x, z)
        : OPPIDUM_ALIENAE_PROCUL;
}

s32
oppidum_tritum (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 i;
    s32 k;
    s32 u;
    s32 v;

    si (   !_faciem(x, OPPIDUM_SOLI_SINISTRA, OPPIDUM_SOLI_LATITUDO, &i,
               &u)
        || !_faciem(z, OPPIDUM_SOLI_SUMMUM, OPPIDUM_SOLI_LONGITUDO, &k,
               &v))
    {
        redde ZEPHYRUM;
    }
    redde _legere(o->trita, i, k, u, v);
}
