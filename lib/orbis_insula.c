/* orbis_insula.c - insula ex ordine saxorum; vide orbis_insula.h */
#include "orbis_insula.h"
#include "opifices.h"
#include <math.h>
#include <string.h>

#define MINUTA             ORBIS_INSULAE_MINUTA
#define UNUM               FIXUS_UNUM

#define SEMEN_FORMAE       0x9001
#define SEMEN_ORAE         0x9002
#define SEMEN_FLEXUS_X     0x9003
#define SEMEN_FLEXUS_Z     0x9004
#define SEMEN_LATERIS      0x9005
#define SEMEN_CRISTAE      0x9006
#define SEMEN_COLLIUM      0x9007
#define SEMEN_ASPERITATIS  0x9008
#define SEMEN_CINERIS      0x9009
#define SEMEN_CRATERIS     0x900a
#define SEMEN_TECTI        0x900b
#define SEMEN_FLUMINIS     0x900c
#define SEMEN_CONTACTUS    0x900d

/* latus ad quod mensurae horizontales scriptae sunt */
#define LATUS_NORMAE       512
/* radius insulae ad latus eius: ora flexa intra fenestram manet */
#define RADIUS_MILLESIMAE  426
/* unitates */
#define MONTIS_ALTITUDO    430
#define CINERIS_ALTITUDO   54
/* conus supra tabulam cineris: labrum crateris supra lacum eminet */
#define CONI_ALTITUDO      58
#define CONI_CASUS         XVI     /* cellae normae */
#define CRATERIS_CAVUM     28
#define LACUS_PROFUNDUM    XL
#define INCISIONES_MONTIS  IV
#define INCISIONES_TOFI    III
/* quanta pars fluminis in formula iam extra montem sit */
/* taeniae ordinum quas operarii faciunt */
#define TAENIAE_ORDINES    XVI
#define TAENIAE_MAXIMAE    LXIV
#define TAENIAE_CAMPI      VII
#define FLUMEN_EXIENS      ((UNUM * XXII) / C)

/* PARIES: clivus latus (XXXVII gradus) a tecto usque ad PARIETIS_IMUM
 * profunditatis in rupem colligitur; infra manet talus. Fauces
 * minores quam FAUCES_MINIMAE (unitates) vallis lenis manent */
#define FAUCES_MINIMAE     5.0f
#define PARIETIS_SUMMUM    0.76f
#define PARIETIS_IMUM      0.88f

/* campi laboris: unus per notionem, omnes latus x latus */
nomen structura {
    s32* interius;       /* cellae a litore intra (minuta), signatae */
    s32* gradus;         /* solum infimum quod flumina petunt */
    s32* granum;         /* elevatio iugi ante lenitionem */
    s32* fluminis_via;   /* distantia ab axe fluminis (minuta) */
    s32* fluminis_pars;  /* 0 fons .. UNUM mare */
    s32* ignis;          /* distantia a cratere (minuta) */
    s32* crater;         /* radius crateris, flexus (minuta) */
    s32* tofus;
    s32* tectum;         /* summus tofus ante incisiones */
    s32* opus_a;
    s32* opus_b;
     i8* unda;
} Labor;


/* ==================================================
 * Numeri
 * ================================================== */

interior i32
_semen_insulae (
    constans OrbisMundus* mundus,
                     i32  additum)
{
    redde (i32)((i64)mundus->semen * 0x9E3779B1u) + additum;
}

/* fortuitum numerus 'k' formae in [imum, summum] */
interior s32
_sors (
    constans OrbisMundus* mundus,
                     i32  k,
                     s32  imum,
                     s32  summum)
{
    redde fixus_misce(imum, summum, fixus_fortuitum(k, 77u,
        _semen_insulae(mundus, SEMEN_FORMAE)));
}

/* strepitus circa 0: +- 'amplitudo' / II */
interior s32
_strepitus_medius (
    constans OrbisMundus* mundus,
                     i32  semen,
                     s32  x,
                     s32  z,
                     s32  latus,
                     s32  octavae,
                     s32  amplitudo)
{
    s32 v = orbis_moles(x, z, latus < I ? I : latus, octavae,
        _semen_insulae(mundus, semen)) - FIXUS_DIMIDIUM;

    redde (s32)((s64)v * amplitudo / UNUM);
}

/* 1 / e^u proxime (u >= 0): sine tabula, monotonum */
interior s32
_casus_exponens (
    s32 u)
{
    s64 v = u;
    s64 n;

    si (u <= ZEPHYRUM)
    {
        redde UNUM;
    }
    si (u >= XVI * UNUM)
    {
        redde ZEPHYRUM;
    }
    n = (s64)UNUM + v + v * v / (II * UNUM);
    n += v * v / UNUM * v / (VI * UNUM);
    redde (s32)((s64)UNUM * UNUM / n);
}

/* log2 v (v >= 1), pars inter potentias linearis */
interior s32
_logarithmus (
    s32 v)
{
    s32 k = ZEPHYRUM;
    s32 p = I;

    dum (v / II >= p)
    {
        p *= II;
        k++;
    }
    redde k * UNUM + (s32)(((s64)(v - p) * UNUM) / p);
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

interior s32
_longitudo (
    s64 x,
    s64 z)
{
    redde (s32)fixus_radix((i64)(x * x + z * z));
}

/* distantia puncti a linea fracta; *pars locus proximus secundum
 * lineam, 0 .. UNUM */
interior s32
_a_linea (
                             s32  x,
                             s32  z,
     constans OrbisInsulaPunctum* linea,
                             s32  nodi,
                             s32* pars)
{
    s32 optima  = 0x7fffffff;
    s64 ante    = ZEPHYRUM;
    s64 locus   = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k + I < nodi; k++)
    {
        s64 dx         = linea[k + I].x - linea[k].x;
        s64 d_z        = linea[k + I].z - linea[k].z;
        s64 quadratum  = dx * dx + d_z * d_z;
        s64 t     = quadratum > ZEPHYRUM ? (((s64)x - linea[k].x) * dx
            + ((s64)z - linea[k].z) * d_z) * UNUM
                / quadratum : ZEPHYRUM;
        s32 longa = _longitudo(dx, d_z);
        s32 d;

        t = t < ZEPHYRUM ? ZEPHYRUM : t > UNUM ? UNUM : t;
        d = _longitudo((s64)x - linea[k].x - dx * t / UNUM,
            (s64)z - linea[k].z - d_z * t / UNUM);
        si (d < optima)
        {
            optima  = d;
            locus   = ante + longa * t / UNUM;
        }
        ante += longa;
    }
    si (pars)
    {
        *pars = ante > ZEPHYRUM ? (s32)(locus * UNUM / ante)
            : ZEPHYRUM;
    }
    redde optima;
}

/* nucleus I II I in utraque directione, 'vices' vicibus */
interior vacuum
_lenire (
    s32* campus,
    s32* opus,
    s32  latus,
    s32  vices)
{
    s32 vix;
    s32 j;
    s32 k;

    per (vix = ZEPHYRUM; vix < vices; vix++)
    {
        per (j = ZEPHYRUM; j < latus; j++)
        {
            per (k = ZEPHYRUM; k < latus; k++)
            {
                s32 q = j * latus + k;
                s32 a = k > ZEPHYRUM ? campus[q - I] : campus[q];
                s32 b = k + I < latus ? campus[q + I] : campus[q];

                opus[q] = (s32)(((s64)a + II * (s64)campus[q] + b)
                    / IV);
            }
        }
        per (j = ZEPHYRUM; j < latus; j++)
        {
            per (k = ZEPHYRUM; k < latus; k++)
            {
                s32 q = j * latus + k;
                s32 a = j > ZEPHYRUM ? opus[q - latus] : opus[q];
                s32 b = j + I < latus ? opus[q + latus] : opus[q];

                campus[q] = (s32)(((s64)a + II * (s64)opus[q] + b)
                    / IV);
            }
        }
    }
}

/* maximum viciniae: 'recta' solum quattuor vicini, aliter octo */
interior s32
_maximum_vicinum (
    constans s32* campus,
             s32  latus,
             s32  q,
             b32  recta)
{
    s32 c_x     = q % latus;
    s32 c_z     = q / latus;
    s32 summum  = campus[q];
    s32 j;
    s32 k;

    per (j = -I; j <= I; j++)
    {
        per (k = -I; k <= I; k++)
        {
            si (   (recta && j != ZEPHYRUM && k != ZEPHYRUM)
                || c_x + k < ZEPHYRUM || c_x + k >= latus
                || c_z + j < ZEPHYRUM || c_z + j >= latus)
            {
                perge;
            }
            summum = _maior(summum, campus[q + j * latus + k]);
        }
    }
    redde summum;
}


/* ==================================================
 * Forma: ubi quid sit
 * ================================================== */

OrbisInsulaForma
orbis_insulae_forma (
    constans OrbisMundus* mundus)
{
    OrbisInsulaForma f;
                 s32 r;           /* radius insulae */
                 s32 versus;      /* latus montis igniferi: +-1 */
                 s32 t;
                 s64 n;
                 s32 dx;          /* cursus iugi, vector unitarius */
                 s32 d_z;
                 s32 centrum_z;
                 s32 dimidium;
                 s32 arcus;
                 s32 serpens;
                 s32 k;

    r         = (s32)((s64)mundus->formula.insulae_latus * MINUTA
        * RADIUS_MILLESIMAE / M);
    f.radius  = r;
    versus    = _sors(mundus, 1u, ZEPHYRUM, UNUM) < FIXUS_DIMIDIUM
        ? -I : I;
    /* iugum ad XVIII gradus versum, sine sinu: t = tan (anguli / 2) */
    t    = _sors(mundus, 2u, -(UNUM * XVI) / C, (UNUM * XVI) / C);
    n    = (s64)UNUM * UNUM + (s64)t * t;
    dx   = (s32)(((s64)UNUM * UNUM - (s64)t * t) / (n / UNUM));
    d_z  = (s32)((s64)II * t * UNUM / (n / UNUM));
    centrum_z  = -fixus_duc(r, _sors(mundus, 3u, (UNUM * XXVIII) / C,
        (UNUM * XXXVIII) / C));
    dimidium   = fixus_duc(r, _sors(mundus, 4u, (UNUM * LXX) / C,
        (UNUM * LXXXVIII) / C));
    /* arcus in septentrionem tumet: planitiem meridianam aperit */
    arcus      = fixus_duc(r, _sors(mundus, 5u, UNUM / XX,
        (UNUM * XXIV) / C));
    serpens    = fixus_duc(r, _sors(mundus, 6u, -(UNUM * XXX) / C,
        (UNUM * XXX) / C));
    per (k = ZEPHYRUM; k < ORBIS_INSULAE_NODI; k++)
    {
        s32 u      = (k * II - (ORBIS_INSULAE_NODI - I)) * UNUM
            / (ORBIS_INSULAE_NODI - I);
        s32 v      = UNUM - fixus_duc(u, u);
        s32 longe  = fixus_duc(dimidium, u);
        s32 trans  = -fixus_duc(arcus, v)
            + fixus_duc(serpens, fixus_duc(u, v));

        f.iugum[k].x = fixus_duc(longe, dx) - fixus_duc(trans, d_z);
        f.iugum[k].z = centrum_z + fixus_duc(longe, d_z)
            + fixus_duc(trans, dx);
    }
    /* RAMUS: iugum minus in latere a monte ignifero averso */
    f.ramus_est = _sors(mundus, 7u, ZEPHYRUM, UNUM) < FIXUS_DIMIDIUM;
    {
        s32 nodus = versus > ZEPHYRUM ? III
            : ORBIS_INSULAE_NODI - IV;
        s32 longa = fixus_duc(r, _sors(mundus, 8u, (UNUM * XXXVI) / C,
            (UNUM * LV) / C));

        f.ramus[ZEPHYRUM]  = f.iugum[nodus];
        f.ramus[I].x       = f.iugum[nodus].x
            - versus * fixus_duc(longa, UNUM / II);
        f.ramus[I].z       = f.iugum[nodus].z + longa;
    }
    /* MONS IGNIFER: planities meridiana, satis longe a iugo */
    f.ignifer.x = versus * fixus_duc(r, _sors(mundus, 9u,
        (UNUM * XXII) / C, (UNUM * XLVI) / C));
    f.ignifer.z = fixus_duc(r, _sors(mundus, 10u, (UNUM * XXXVIII) / C,
        (UNUM * L) / C));
    per (k = ZEPHYRUM; k < X && _a_linea(f.ignifer.x, f.ignifer.z,
        f.iugum, ORBIS_INSULAE_NODI, NIHIL) < fixus_duc(r,
        (UNUM * LXX) / C); k++)
    {
        f.ignifer.z += r / 50;
    }
    f.crater = fixus_duc((s32)((s64)mundus->formula.insulae_latus
        * MINUTA / LATUS_NORMAE), _sors(mundus, 11u, XVI * UNUM,
        XXIII * UNUM));
    /* FLUMEN: a iugo, praeter montem in latere medii, in mare */
    {
        s32 praeter = f.ignifer.x - versus * fixus_duc(r,
            _sors(mundus, 12u, (UNUM * XXVIII) / C, (UNUM * XL) / C));
        s32 fons     = ZEPHYRUM;
        s32 petitum  = praeter - versus * r / X;
        s32 finis    = (s32)((s64)r * CXIV / C);

        per (k = I; k < ORBIS_INSULAE_NODI; k++)
        {
            s32 a = f.iugum[k].x - petitum;
            s32 b = f.iugum[fons].x - petitum;

            si ((a < ZEPHYRUM ? -a : a) < (b < ZEPHYRUM ? -b : b))
            {
                fons = k;
            }
        }
        f.flumen[ZEPHYRUM] = f.iugum[fons];
        per (k = I; k < VI; k++)
        {
            s32 pars   = k * UNUM / V;
            s32 lenis  = fixus_gradatio(ZEPHYRUM, (UNUM * VI) / X,
                pars);
            s32 vagum  = fixus_duc(r, _sors(mundus, 12u + (i32)k,
                -UNUM / XVI, UNUM / XVI));

            f.flumen[k].x = fixus_misce(f.iugum[fons].x, praeter,
                lenis) + vagum;
            f.flumen[k].z = fixus_misce(f.iugum[fons].z, finis, pars);
        }
    }
    redde f;
}


/* ==================================================
 * Terra ante ignem
 * ================================================== */

/* solum bilanx iugi ex elevatione: pars linearis (pedes lati) et
 * quadrata (cacumina), ut orbis_altitudo */
interior s32
_montis_solum (
    s32 e)
{
    redde (e / II + fixus_duc(e, e) / II) * MONTIS_ALTITUDO;
}

interior s32
_elevatio_iugi (
    constans OrbisMundus* mundus,
                     s32  distantia,
                     s32  pars,
                     s32  latitudo,
                     s32  vis,
                     s32  cella_x,
                     s32  cella_z,
                     s32  modus)
{
    s32 fines  = fixus_duc(fixus_gradatio(ZEPHYRUM, UNUM / VIII, pars),
        UNUM - fixus_gradatio((UNUM * LXXXVI) / C, UNUM, pars));
    s32 lata   = fixus_duc(latitudo, (UNUM * LXII) / C
        + fixus_duc(fines, (UNUM * XXXVIII) / C));
    s32 crista;
    s32 e;

    distantia += _strepitus_medius(mundus, SEMEN_LATERIS, cella_x,
        cella_z, XXIV * modus / LATUS_NORMAE, IV, XX * MINUTA);
    si (distantia >= lata)
    {
        redde ZEPHYRUM;
    }
    distantia  = _maior(distantia, ZEPHYRUM);
    e          = UNUM - fixus_gradatio(ZEPHYRUM, lata, distantia);
    crista     = fixus_coge((UNUM * LXXVIII) / C
        + _strepitus_medius(mundus, SEMEN_CRISTAE, cella_x, cella_z,
        XXXIV * modus / LATUS_NORMAE, III, UNUM), (UNUM * II) / V,
        (UNUM * CVIII) / C);
    e = fixus_duc(e, fixus_duc(crista, (UNUM * III) / V
        + fixus_duc(fines, (UNUM * II) / V)));
    redde fixus_duc(_minor(e, UNUM), vis);
}

/* sex campi solius formulae in ordinibus ab .. ad - I: cella quaeque
 * ex loco suo solo pendet, ergo ordines a quolibet operario fiunt */
nomen structura {
    s32* interius;
    s32* granum;
    s32* costa;
    s32* gradus;
    s32* fluminis_via;
    s32* fluminis_pars;
    s32* altitudo;
} Taenia;

interior vacuum
_ordines_facere (
    constans OrbisMundus* mundus,
    constans OrbisInsula* o,
                     s32  ab,
                     s32  ad,
                  Taenia* t)
{
    constans OrbisInsulaForma* f      = &o->forma;
                          s32  latus  = o->campus.latus;
                          s32  modus  = mundus->formula.insulae_latus;
                          s32  flexus  = (s32)((s64)XLIV * MINUTA
                              * modus / LATUS_NORMAE);
                          s32 latitudo = _maior((s32)((s64)LXXXIV
                              * MINUTA * modus / LATUS_NORMAE),
                              LVI * MINUTA);
                          s32 j;
                          s32 k;

    per (j = ab; j < ad; j++)
    {
        per (k = ZEPHYRUM; k < latus; k++)
        {
            s32 q    = (j - ab) * latus + k;
            s32 c_x  = o->campus.x0 + k;
            s32 c_z  = o->campus.z0 + j;
            s32 x    = c_x * MINUTA + MINUTA / II;
            s32 z    = c_z * MINUTA + MINUTA / II;
            s32 fx     = _strepitus_medius(mundus, SEMEN_FLEXUS_X, c_x,
                c_z, LX * modus / LATUS_NORMAE, IV, flexus);
            s32 f_z    = _strepitus_medius(mundus, SEMEN_FLEXUS_Z, c_x,
                c_z, LX * modus / LATUS_NORMAE, IV, flexus);
            s32 intra  = f->radius - _longitudo((s64)x * XCIII / C, z)
                - _strepitus_medius(mundus, SEMEN_ORAE, c_x, c_z,
                CX * modus / LATUS_NORMAE, V, (s32)((s64)CXC * MINUTA
                * modus / LATUS_NORMAE));
            s32 pars;
            s32 d      = _a_linea(x + fx, z + f_z, f->iugum,
                ORBIS_INSULAE_NODI, &pars);
            s32 e      = _elevatio_iugi(mundus, d, pars, latitudo, UNUM,
                c_x, c_z, modus);
            s32 cellae = (s32)((s64)intra * UNUM / MINUTA);
            s32 h;

            si (f->ramus_est)
            {
                s32 rami_pars;
                s32 r = _a_linea(x + fx, z + f_z, f->ramus, II,
                    &rami_pars);

                /* radix rami in iugo ipso iacet: ibi finis non est */
                e = _maior(e, _elevatio_iugi(mundus, r,
                    _maior(rami_pars, UNUM / VII),
                    latitudo * III / IV, (UNUM * LXXV) / C, c_x, c_z,
                    modus));
                d = _minor(d, r);
            }
            e                   = fixus_duc(e, fixus_gradatio(
                IV * MINUTA, XLV * MINUTA, intra));
            t->interius[q]  = intra;
            t->granum[q]    = e;
            t->costa[q]     = (s32)((s64)d * UNUM / MINUTA);
            t->gradus[q]        = UNUM * VI / V
                + _maior(cellae, ZEPHYRUM) / C * XVI;
            t->fluminis_via[q]  = _a_linea(x + fx / II
                + _strepitus_medius(mundus, SEMEN_FLUMINIS, c_x, c_z,
                XXXVI * modus / LATUS_NORMAE, II, flexus),
                z + f_z / II,
                f->flumen, VI, &t->fluminis_pars[q]);
            si (intra <= ZEPHYRUM)
            {
                /* fundus maris: in litore paulum infra 0 */
                t->altitudo[q] = _maior((s32)((s64)cellae * VI / V),
                    -mundus->formula.maris_profundum * UNUM) - I;
                perge;
            }
            h  = fixus_gradatio(ZEPHYRUM, L * MINUTA, intra) * XVI
                + cellae / C * XVII;
            h += fixus_duc(_strepitus_medius(mundus, SEMEN_COLLIUM, c_x,
                c_z, XXIV, IV, XVI * UNUM), fixus_gradatio(V * MINUTA,
                XL * MINUTA, intra));
            h += _montis_solum(e);
            /* VALLIS fluminis veteris */
            si (t->fluminis_via[q] < XXX * MINUTA)
            {
                s32 via    = t->fluminis_via[q];
                s32 pars   = via * UNUM / (XXX * MINUTA);
                s32 prope  = UNUM - fixus_duc(pars, pars);
                s32 fons   = _maior(UNUM - IV * t->fluminis_pars[q],
                    ZEPHYRUM);
                s32 imum   = t->gradus[q] + fixus_duc(fons, fons) * CC
                    + (s32)((s64)via * UNUM / MINUTA * VI / X);

                prope  = fixus_duc(fixus_duc(prope, prope),
                    fixus_gradatio(ZEPHYRUM, UNUM / X,
                    t->fluminis_pars[q]));
                h      = fixus_misce(h, _minor(imum, h), prope);
            }
            h += _strepitus_medius(mundus, SEMEN_ASPERITATIS, c_x, c_z,
                III, I, II * UNUM);
            t->altitudo[q] = _maior(h, UNUM / II);
        }
    }
}

interior s32*
_campum_allocare (
    Piscina* piscina,
        s32  cellae)
{
    s32* c = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)cellae * magnitudo(s32), VIII);
    s32 q;

    per (q = ZEPHYRUM; c && q < cellae; q++)
    {
        c[q] = ZEPHYRUM;
    }
    redde c;
}

/* campi taeniae ex memoria una */
interior b32
_taeniam_parare (
    Piscina* piscina,
        s32  cellae,
     Taenia* t)
{
    s32* m = _campum_allocare(piscina, cellae * TAENIAE_CAMPI);

    si (!m)
    {
        redde FALSUM;
    }
    t->interius       = m;
    t->granum         = m + cellae;
    t->costa          = m + cellae * II;
    t->gradus         = m + cellae * III;
    t->fluminis_via   = m + cellae * IV;
    t->fluminis_pars  = m + cellae * V;
    t->altitudo       = m + cellae * VI;
    redde VERUM;
}

/* mundus copiatur; campus eius hic non legitur (NIHIL) */
nomen structura {
         OrbisMundus mundus;
    OrbisInsulaForma forma;
         OrbisCampus campus;
                 s32 ab;
                 s32 ad;
} TaeniaeIngressus;

/* opus: ingressus lectus, taenia nova in piscina propria */
interior vacuum*
_taeniam_operari (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans TaeniaeIngressus* i =
        (constans TaeniaeIngressus*)ingressus;
                  OrbisInsula  o;
                       Taenia* t = (Taenia*)piscina_allocare_ordinatum(
                           piscina, magnitudo(Taenia), VIII);

    si (   !t || opificis_abruptum(contextus)
        || !_taeniam_parare(piscina, (i->ad - i->ab) * i->campus.latus,
               t))
    {
        redde NIHIL;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.forma   = i->forma;
    o.campus  = i->campus;
    _ordines_facere(&i->mundus, &o, i->ab, i->ad, t);
    redde t;
}

interior vacuum
_taeniam_reponere (
    constans Taenia* t,
                s32  ab,
                s32  ad,
        OrbisInsula* o,
              Labor* w)
{
               s32 q = ab * o->campus.latus;
    memoriae_index n = (memoriae_index)((ad - ab) * o->campus.latus)
        * magnitudo(s32);

    memcpy(w->interius + q, t->interius, n);
    memcpy(w->granum + q, t->granum, n);
    memcpy(o->costa + q, t->costa, n);
    memcpy(w->gradus + q, t->gradus, n);
    memcpy(w->fluminis_via + q, t->fluminis_via, n);
    memcpy(w->fluminis_pars + q, t->fluminis_pars, n);
    memcpy(o->altitudo + q, t->altitudo, n);
}

/* terra per taenias ab operariis fit et ordine suo reponitur. Taenia
 * quae defecit (memoria, ordo plenus) hic sine operario fit: insula
 * eadem est quotquot operarii sunt */
interior b32
_terram_facere (
    constans OrbisMundus* mundus,
             OrbisInsula* o,
                   Labor* w,
                     s32  operarii)
{
     OpificisTessera  tesserae[TAENIAE_MAXIMAE];
    TaeniaeIngressus  ingressus;
             Piscina* piscina = piscina_generare_dynamicum(
                 "insulae_opifices", 65536u);
            Opifices* opifices;
                 s32  latus      = o->campus.latus;
                 s32  altitudo   = _maior(TAENIAE_ORDINES,
                     (latus + TAENIAE_MAXIMAE - I) / TAENIAE_MAXIMAE);
                 s32 numerus    = (latus + altitudo - I) / altitudo;
                 s32 k;

    opifices = piscina ? opifices_creare(operarii, piscina) : NIHIL;
    si (!opifices)
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.mundus         = *mundus;
    ingressus.mundus.campus  = NIHIL;
    ingressus.forma          = o->forma;
    ingressus.campus         = o->campus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ingressus.ab = k * altitudo;
        ingressus.ad = _minor(latus, ingressus.ab + altitudo);
        tesserae[k]   = opifices_mittere(opifices, _taeniam_operari,
            &ingressus, magnitudo(ingressus),
            (memoriae_index)((ingressus.ad - ingressus.ab) * latus)
            * magnitudo(s32) * TAENIAE_CAMPI + 4096u);
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
         vacuum* exitus   = NIHIL;
        Piscina* propria  = NIHIL;
            s32  ab       = k * altitudo;
            s32  ad       = _minor(latus, ab + altitudo);
         Taenia  hic;

        si (tesserae[k])
        {
            (vacuum)opifices_exspectare(opifices, tesserae[k],
                ZEPHYRUM);
            (vacuum)opifices_metere(opifices, tesserae[k], &exitus,
                &propria);
        }
        si (exitus)
        {
            _taeniam_reponere((constans Taenia*)exitus, ab, ad, o, w);
        }
        alioquin
        {
            hic.interius       = w->interius + ab * latus;
            hic.granum         = w->granum + ab * latus;
            hic.costa          = o->costa + ab * latus;
            hic.gradus         = w->gradus + ab * latus;
            hic.fluminis_via   = w->fluminis_via + ab * latus;
            hic.fluminis_pars  = w->fluminis_pars + ab * latus;
            hic.altitudo       = o->altitudo + ab * latus;
            _ordines_facere(mundus, o, ab, ad, &hic);
        }
        si (propria)
        {
            piscina_destruere(propria);
        }
    }
    opifices_destruere(opifices);
    piscina_destruere(piscina);
    redde VERUM;
}

/* aquam in terra praesenti ducere; piscina laboris ante vacatur */
interior OrbisAqua*
_aquam_ducere (
                 Piscina* labor,
    constans OrbisMundus* mundus,
    constans OrbisInsula* o)
{
    OrbisMundus m = *mundus;

    m.campus = &o->campus;
    piscina_vacare(labor);
    redde orbis_aquam_computare(labor, &m, o->campus.x0, o->campus.z0,
        o->campus.latus);
}

/* rivi montes incidunt: quo plus aquae et quo clivus maior, eo
 * altius, numquam infra gradum ad mare */
interior b32
_montes_incidere (
                 Piscina* labor,
    constans OrbisMundus* mundus,
             OrbisInsula* o,
                   Labor* w)
{
    s32 latus   = o->campus.latus;
    s32 cellae  = latus * latus;
    s32 vix;
    s32 q;

    per (vix = ZEPHYRUM; vix < INCISIONES_MONTIS; vix++)
    {
        OrbisAqua* a = _aquam_ducere(labor, mundus, o);

        si (!a)
        {
            redde FALSUM;
        }
        /* clivus: gradus maximus ad quattuor vicinas */
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            s32 h       = _maior(a->altitudo[q], ZEPHYRUM);
            s32 clivus  = ZEPHYRUM;
            s32 v;

            per (v = ZEPHYRUM; v < VIII; v += II)
            {
                s32 gx;
                s32 g_z;
                s32 d;

                (vacuum)orbis_fluxus_vicinus(v, &gx, &g_z);
                si (   q % latus + gx < ZEPHYRUM
                    || q % latus + gx  >= latus
                    || q / latus + g_z < ZEPHYRUM
                    || q / latus + g_z >= latus)
                {
                    perge;
                }
                d       = _maior(a->altitudo[q + g_z * latus + gx],
                    ZEPHYRUM) - h;
                clivus  = _maior(clivus, d < ZEPHYRUM ? -d : d);
            }
            w->opus_a[q] = clivus;
        }
        _lenire(w->opus_a, w->opus_b, latus, II);
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            /* radix areae, CCLVI-plo aucta */
            s64 radix = fixus_radix((i64)_minor(a->area[q], 3000)
                * UNUM);

            w->opus_a[q] = a->altitudo[q] <= III * UNUM ? ZEPHYRUM
                : (s32)(radix * w->opus_a[q] / CCLVI * LV / M
                < XIV * UNUM ? radix * w->opus_a[q] / CCLVI * LV / M
                : XIV * UNUM);
            w->tofus[q] = w->opus_a[q];
        }
        /* ripae cum alveo cadunt */
        _lenire(w->tofus, w->opus_b, latus, III);
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            s32 h = o->altitudo[q];
            s32 incisum;

            si (w->interius[q] <= ZEPHYRUM)
            {
                perge;
            }
            incisum = _maior(w->opus_a[q], w->tofus[q] / X * XIII);
            o->altitudo[q] = _maior(h - incisum, _minor(h,
                w->gradus[q]));
        }
    }
    redde VERUM;
}


/* ==================================================
 * Mons ignifer
 * ================================================== */

interior vacuum
_cinerem_fundere (
    constans OrbisMundus* mundus,
             OrbisInsula* o,
                   Labor* w)
{
    constans OrbisInsulaForma* f       = &o->forma;
                          s32  latus   = o->campus.latus;
                          s32  cellae  = latus * latus;
                          s32  modus   = mundus->formula.insulae_latus;
                          /* minuta normae -> minuta huius insulae */
                          s32 norma   = (s32)((s64)MINUTA * modus
                              / LATUS_NORMAE);
                          s32 versus  = f->flumen[III].x < f->ignifer.x
                              ? -I : I;
                          s32 fundus;
                          s32 labrum;
                          s32 q;

    per (q = ZEPHYRUM; q < cellae; q++)
    {
        w->opus_a[q] = o->altitudo[q];
    }
    _lenire(w->opus_a, w->opus_b, latus, II);
    fundus = w->opus_a[(f->ignifer.z / MINUTA - o->campus.z0) * latus
        + f->ignifer.x / MINUTA - o->campus.x0];
    /* ultra flumen terra altior esse potest: cinis et ibi alte iaceat,
     * ut fauces fluminis ab utroque latere parietes habeant */
    {
        s32 ultra_x = f->flumen[III].x + versus * f->radius / VIII;
        s32 ultra   = w->opus_a[(f->flumen[III].z / MINUTA
            - o->campus.z0) * latus + ultra_x / MINUTA - o->campus.x0];

        fundus = fixus_coge(ultra, fundus, fundus + XV * UNUM);
    }
    labrum = fundus + (CINERIS_ALTITUDO - CRATERIS_CAVUM) * UNUM;
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        s32 c_x    = o->campus.x0 + q % latus;
        s32 c_z    = o->campus.z0 + q / latus;
        s32 x      = c_x * MINUTA + MINUTA / II - f->ignifer.x;
        s32 z      = c_z * MINUTA + MINUTA / II - f->ignifer.z;
        s32 ignis  = _longitudo(x, z);
        s32 longe;
        s32 tectum;
        s32 crassum = ZEPHYRUM;

        w->ignis[q]   = ignis;
        w->crater[q]  = f->crater + _strepitus_medius(mundus,
            SEMEN_CRATERIS, c_x, c_z, XXX * modus / LATUS_NORMAE, IV,
            VI * norma);
        /* ventus cinerem ultra flumen fert: ibi latius iacet */
        longe = ignis > ZEPHYRUM ? fixus_gradatio(UNUM / V, UNUM,
            (s32)((s64)versus * x * UNUM / ignis)) : ZEPHYRUM;
        longe = ignis - fixus_duc(ignis, fixus_duc(longe,
            (UNUM * XXXVI) / C)) + _strepitus_medius(mundus,
            SEMEN_CINERIS, c_x, c_z, XL * modus / LATUS_NORMAE, IV,
            XXVI * norma);
        si (   w->interius[q] > MINUTA && longe < CXVIII * norma
            && w->granum[q] <= UNUM / IV)
        {
            tectum = fundus - IV * UNUM + CINERIS_ALTITUDO
                * _casus_exponens((s32)((s64)(longe - XXIV * norma)
                * UNUM / (XLVIII * norma)))
                - (s32)((s64)longe * UNUM / norma / X)
                + _strepitus_medius(mundus, SEMEN_TECTI, c_x, c_z, XVI,
                III, III * UNUM)
                /* labrum inaequale: aqua per imum eius exit */
                + CONI_ALTITUDO * fixus_duc(_casus_exponens((s32)(
                (s64)(ignis - w->crater[q] - VI * norma) * UNUM
                / (CONI_CASUS * norma))), (UNUM * IX) / X
                + _strepitus_medius(mundus, SEMEN_CRATERIS, c_x, c_z,
                XXII * modus / LATUS_NORMAE, II, UNUM / II));
            crassum = fixus_duc(_maior(tectum - w->opus_a[q], ZEPHYRUM),
                UNUM - fixus_gradatio(XCII * norma, CXVIII * norma,
                longe));
        }
        w->tofus[q]     = crassum;
        o->altitudo[q]  += crassum;
        si (ignis < w->crater[q] + VI * norma)
        {
            s32 intus = UNUM - fixus_gradatio(w->crater[q],
                w->crater[q] + VI * norma, ignis);

            o->altitudo[q] = fixus_misce(o->altitudo[q],
                _minor(o->altitudo[q], labrum), intus);
        }
        w->tectum[q] = o->altitudo[q];
        /* FLUMEN VETUS: dum cinis cadit, alveum suum incidit */
        si (   crassum > ZEPHYRUM && w->fluminis_pars[q] > FLUMEN_EXIENS
            && ignis > w->crater[q] + VII * norma
            && w->fluminis_via[q] < XIII * MINUTA / V)
        {
            s32 imum = w->fluminis_via[q] < XIV * MINUTA / X
                ? w->gradus[q] - IV * UNUM / V : w->gradus[q] + IX
                * UNUM;
            s32 h = _minor(o->altitudo[q], _maior(imum, UNUM / II));

            w->tofus[q]    = _maior(crassum - (o->altitudo[q] - h),
                ZEPHYRUM);
            o->altitudo[q] = h;
        }
    }
}

/* rivi tofum incidunt: fauces angustae, inter eas linguae planae */
interior b32
_tofum_incidere (
                 Piscina* labor,
    constans OrbisMundus* mundus,
             OrbisInsula* o,
                   Labor* w)
{
    s32 latus   = o->campus.latus;
    s32 cellae  = latus * latus;
    s32 norma   = (s32)((s64)MINUTA * mundus->formula.insulae_latus
        / LATUS_NORMAE);
    s32 vix;
    s32 q;

    per (vix = ZEPHYRUM; vix < INCISIONES_TOFI; vix++)
    {
        OrbisAqua* a = _aquam_ducere(labor, mundus, o);

        si (!a)
        {
            redde FALSUM;
        }
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            s32 altum = ZEPHYRUM;

            si (   w->tofus[q] > V * UNUM
                && w->ignis[q] > w->crater[q] + VII * norma)
            {
                altum = _logarithmus(a->area[q]) - UNUM * XLVI / X;
                altum = fixus_coge(altum / X * XXIII, ZEPHYRUM,
                    XVII * UNUM);
                altum = _minor(altum, w->tofus[q] / V * IV);
            }
            w->opus_a[q] = altum;
        }
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            s32 altum  = w->opus_a[q];
            s32 h      = o->altitudo[q];
            s32 novum;

            si (   w->tofus[q] <= V * UNUM
                || w->ignis[q] <= w->crater[q] + VII * norma)
            {
                perge;
            }
            altum = _maior(altum, _maximum_vicinum(w->opus_a, latus, q,
                VERUM) / IV * III);
            novum = _maior(h - altum, _minor(h, w->gradus[q] / V * IV));
            w->tofus[q]     = _maior(w->tofus[q] - (h - novum),
                ZEPHYRUM);
            o->altitudo[q]  = novum;
        }
    }
    redde VERUM;
}

/* lacus crateris: libra ubi aqua iam effluit, fundus altus infra eam.
 * Aqua ibi profundior stare potest quam alibi (campus.summum) */
interior b32
_lacum_fodere (
                 Piscina* labor,
    constans OrbisMundus* mundus,
             OrbisInsula* o,
                   Labor* w)
{
    OrbisAqua* a       = _aquam_ducere(labor, mundus, o);
          s32  latus   = o->campus.latus;
          s32  cellae  = latus * latus;
          s32  libra;
          s32  q;

    si (!a)
    {
        redde FALSUM;
    }
    libra = a->aqua[(o->forma.ignifer.z / MINUTA - o->campus.z0) * latus
        + o->forma.ignifer.x / MINUTA - o->campus.x0];
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        s32 ora = w->crater[q] + MINUTA * II;
        s32 imum;

        /* solum incisum ab aqua ipsa (fauces) hoc est solum verum */
        si (w->interius[q] > ZEPHYRUM)
        {
            w->tofus[q]     = _maior(w->tofus[q] - (o->altitudo[q]
                - a->altitudo[q]), ZEPHYRUM);
            /* tofus summus siccus est: foveae parvae implentur */
            o->altitudo[q]  = _maior(w->tofus[q] > ZEPHYRUM
                && w->ignis[q] > ora ? a->aqua[q] : a->altitudo[q],
                ZEPHYRUM);
        }
        si (w->ignis[q] >= ora)
        {
            perge;
        }
        imum = fixus_gradatio(ora / II, ora, w->ignis[q]);
        imum = libra - LACUS_PROFUNDUM * (UNUM - imum) - UNUM / II;
        o->altitudo[q] = _minor(o->altitudo[q], imum);
        o->summum[q] = II * LACUS_PROFUNDUM;
    }
    redde VERUM;
}


/* ==================================================
 * Saxa
 * ================================================== */

/* DISTANTIA SIGNATA a finibus saxi, unitates fixae: positiva intus.
 * Duo transitus (V recta, VII obliqua), deinde lenita. 'opus_a',
 * 'opus_b' scribuntur */
interior vacuum
_confinium_facere (
    constans OrbisInsula* o,
                     s32  saxum,
                     s32* confinium,
                     s32* opus_a,
                     s32* opus_b)
{
    s32 latus   = o->campus.latus;
    s32 cellae  = latus * latus;
    s32 pars;
    s32 q;

    per (pars = ZEPHYRUM; pars < II; pars++)
    {
        s32 transitus;

        /* pars 0: distantia cellarum internarum; I: externarum */
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            b32 intus = (s32)o->saxum[q] == saxum;

            opus_a[q] = intus == (pars == ZEPHYRUM)
                ? ORBIS_CONFINII_SUMMUM * V / ORBIS_CELLA : ZEPHYRUM;
        }
        per (transitus = ZEPHYRUM; transitus < II; transitus++)
        {
            s32 k;

            per (k = ZEPHYRUM; k < cellae; k++)
            {
                s32 c    = transitus == ZEPHYRUM ? k : cellae - I - k;
                s32 v;

                per (v = ZEPHYRUM; opus_a[c] > ZEPHYRUM && v < VIII;
                    v++)
                {
                    s32 gx;
                    s32 g_z;

                    (vacuum)orbis_fluxus_vicinus(v, &gx, &g_z);
                    si (   c % latus + gx < ZEPHYRUM
                        || c % latus + gx  >= latus
                        || c / latus + g_z < ZEPHYRUM
                        || c / latus + g_z >= latus)
                    {
                        perge;
                    }
                    opus_a[c] = _minor(opus_a[c],
                        opus_a[c + g_z * latus + gx]
                        + (v % II == ZEPHYRUM ? V : VII));
                }
            }
        }
        per (q = ZEPHYRUM; q < cellae; q++)
        {
            /* finis medius inter centra: dimidia cella detrahitur */
            s32 d = opus_a[q] > ZEPHYRUM ? opus_a[q] * (ORBIS_CELLA
                * UNUM / V) - ORBIS_CELLA * UNUM / II : ZEPHYRUM;

            si (pars == ZEPHYRUM)
            {
                confinium[q] = d;
            }
            alioquin
            {
                confinium[q] -= d;
            }
        }
    }
    _lenire(confinium, opus_b, latus, II);
}

interior vacuum
_saxa_ponere (
    OrbisInsula* o,
          Labor* w)
{
    s32 latus   = o->campus.latus;
    s32 cellae  = latus * latus;
    s32 q;

    per (q = ZEPHYRUM; q < cellae; q++)
    {
        o->granum[q]  = w->granum[q];
        o->tofus[q]   = w->tofus[q];
    }
    /* contactus granit levis, non dentatus */
    _lenire(o->granum, w->opus_b, latus, XII);
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        o->saxum[q] = (i8)(o->tofus[q] > III * UNUM
            ? ORBIS_SAXUM_TOFUS
            : o->granum[q] > ORBIS_GRANI_GRANITUM ? ORBIS_SAXUM_GRANITUM
            : o->granum[q] > ORBIS_GRANI_SCHISTUS ? ORBIS_SAXUM_SCHISTUS
            : ORBIS_SAXUM_FUNDUS);
    }
    /* parietes faucium ad fundum tofum ostendunt: cella nuda inter
     * tofaceas adhuc tofus est; et contra, cella sola non est */
    per (q = latus + I; q < cellae - latus - I; q++)
    {
        s32 numerus = ZEPHYRUM;
        s32 v;

        per (v = ZEPHYRUM; v < VIII; v++)
        {
            s32 gx;
            s32 g_z;

            (vacuum)orbis_fluxus_vicinus(v, &gx, &g_z);
            numerus += (s32)o->saxum[q + g_z * latus + gx]
                == ORBIS_SAXUM_TOFUS ? I : ZEPHYRUM;
        }
        w->unda[q] = (i8)numerus;
    }
    per (q = latus + I; q < cellae - latus - I; q++)
    {
        si (w->unda[q] >= V && w->interius[q] > ZEPHYRUM)
        {
            o->saxum[q] = (i8)ORBIS_SAXUM_TOFUS;
            o->tofus[q] = _maior(o->tofus[q], IV * UNUM);
        }
    }
    _confinium_facere(o, ORBIS_SAXUM_TOFUS, o->confinium_tofi,
        w->opus_a, w->opus_b);
    _confinium_facere(o, ORBIS_SAXUM_SCHISTUS, o->confinium_schisti,
        w->opus_a, w->opus_b);
    /* FAUCES: quam alte cella vel vicinae infra tectum incisae sint */
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        b32 sola = w->ignis[q] <= w->crater[q] + VII * MINUTA
            || o->saxum[q] != (i8)ORBIS_SAXUM_TOFUS;

        o->tectum[q]  = _maior(w->tectum[q], o->altitudo[q]);
        w->opus_a[q]  = sola ? ZEPHYRUM : o->tectum[q]
            - o->altitudo[q];
    }
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        o->fauces[q] = _maximum_vicinum(w->opus_a, latus, q, FALSUM);
    }
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        w->opus_a[q] = _maximum_vicinum(o->fauces, latus, q, VERUM);
    }
    per (q = ZEPHYRUM; q < cellae; q++)
    {
        o->fauces[q] = w->opus_a[q];
    }
    _lenire(o->fauces, w->opus_b, latus, I);
}

OrbisInsula*
orbis_insulam_ab_operariis_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  latus,
                     s32  operarii)
{
    OrbisInsula* o;
          Labor  w;
        Piscina* campi;
        Piscina* labor;
            b32  bene;
            s32  cellae;

    si (   !piscina || !mundus || latus > 4096
        || mundus->formula.insulae_latus < ORBIS_INSULAE_LATUS_MINIMUM
        || latus < mundus->formula.insulae_latus)
    {
        redde NIHIL;
    }
    cellae = latus * latus;
    o      = (OrbisInsula*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisInsula), VIII);
    si (!o)
    {
        redde NIHIL;
    }
    o->semen              = _semen_insulae(mundus, SEMEN_CONTACTUS);
    o->forma              = orbis_insulae_forma(mundus);
    o->altitudo           = _campum_allocare(piscina, cellae);
    o->summum             = _campum_allocare(piscina, cellae);
    o->granum             = _campum_allocare(piscina, cellae);
    o->tofus              = _campum_allocare(piscina, cellae);
    o->costa              = _campum_allocare(piscina, cellae);
    o->tectum             = _campum_allocare(piscina, cellae);
    o->fauces             = _campum_allocare(piscina, cellae);
    o->confinium_schisti  = _campum_allocare(piscina, cellae);
    o->confinium_tofi     = _campum_allocare(piscina, cellae);
    o->saxum     = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    o->campus.x0        = -latus / II;
    o->campus.z0        = -latus / II;
    o->campus.latus     = latus;
    o->campus.altitudo  = o->altitudo;
    o->campus.summum    = o->summum;
    campi = piscina_generare_dynamicum("insulae_campi",
        (memoriae_index)cellae * 48u + 4096u);
    labor = piscina_generare_dynamicum("insulae_aqua",
        (memoriae_index)cellae * 32u + 4096u);
    bene = campi && labor && o->altitudo && o->summum && o->granum
        && o->tofus && o->costa && o->saxum
        && o->tectum && o->fauces && o->confinium_schisti
        && o->confinium_tofi;
    si (bene)
    {
        w.interius       = _campum_allocare(campi, cellae);
        w.gradus         = _campum_allocare(campi, cellae);
        w.granum         = _campum_allocare(campi, cellae);
        w.fluminis_via   = _campum_allocare(campi, cellae);
        w.fluminis_pars  = _campum_allocare(campi, cellae);
        w.ignis          = _campum_allocare(campi, cellae);
        w.crater         = _campum_allocare(campi, cellae);
        w.tectum         = _campum_allocare(campi, cellae);
        w.tofus          = _campum_allocare(campi, cellae);
        w.opus_a         = _campum_allocare(campi, cellae);
        w.opus_b         = _campum_allocare(campi, cellae);
        w.unda           = (i8*)piscina_allocare(campi,
            (memoriae_index)cellae);
        bene = w.interius && w.gradus && w.granum && w.fluminis_via
            && w.fluminis_pars && w.ignis && w.crater && w.tofus
            && w.tectum && w.opus_a && w.opus_b && w.unda;
    }
    si (bene)
    {
        bene = _terram_facere(mundus, o, &w, operarii)
            && _montes_incidere(labor, mundus, o, &w);
    }
    si (bene)
    {
        _cinerem_fundere(mundus, o, &w);
        bene = _tofum_incidere(labor, mundus, o, &w)
            && _lacum_fodere(labor, mundus, o, &w);
    }
    si (bene)
    {
        _saxa_ponere(o, &w);
    }
    si (campi)
    {
        piscina_destruere(campi);
    }
    si (labor)
    {
        piscina_destruere(labor);
    }
    redde bene ? o : NIHIL;
}

OrbisInsula*
orbis_insulam_creare (
                 Piscina* piscina,
    constans OrbisMundus* mundus,
                     s32  latus)
{
    redde orbis_insulam_ab_operariis_creare(piscina, mundus, latus,
        ZEPHYRUM);
}


/* ==================================================
 * In puncto mundi
 * ================================================== */

/* campus inter quattuor centra cellarum; FALSUM extra fenestram */
interior b32
_misce_in (
    constans OrbisInsula* o,
            constans s32* campus,
                     f32  x,
                     f32  z,
                     f32* valor)
{
    f32 u      = x / (f32)ORBIS_CELLA - 0.5f - (f32)o->campus.x0;
    f32 w      = z / (f32)ORBIS_CELLA - 0.5f - (f32)o->campus.z0;
    s32 latus  = o->campus.latus;
    s32 c_x;
    s32 c_z;
    s32 q;
    f32 a;
    f32 b;

    si (   u < 0.0f || w < 0.0f || u >= (f32)(latus - I)
        || w >= (f32)(latus - I))
    {
        redde FALSUM;
    }
    c_x  = (s32)u;
    c_z  = (s32)w;
    q    = c_z * latus + c_x;
    u    -= (f32)c_x;
    w    -= (f32)c_z;
    a    = (f32)campus[q] * (1.0f - u) + (f32)campus[q + I] * u;
    b    = (f32)campus[q + latus] * (1.0f - u)
        + (f32)campus[q + latus + I] * u;
    *valor = (a * (1.0f - w) + b * w) / (f32)UNUM;
    redde VERUM;
}

/* locus ubi saxum quaeritur: contactus paulum undat. Idem flexus
 * omnibus saxis, ergo nullus locus duorum est */
interior vacuum
_contactum_flectere (
    constans OrbisInsula* o,
                     f32* x,
                     f32* z)
{
    /* sextae decimae unitatis: strepitus gradus non ostendit */
    s32 u = (s32)floor((f64)*x * 16.0);
    s32 w = (s32)floor((f64)*z * 16.0);

    *x += 9.0f * ((f32)orbis_moles(u, w, CCCXX, II, o->semen)
        / (f32)UNUM - 0.5f);
    *z += 9.0f * ((f32)orbis_moles(u, w, CCCXX, II, o->semen + 977u)
        / (f32)UNUM - 0.5f);
}

f32
orbis_insulae_schistus_in (
    constans OrbisInsula* o,
                     f32  x,
                     f32  z)
{
    f32 d = -(f32)ORBIS_CONFINII_SUMMUM;
    f32 tofus;

    si (!o)
    {
        redde d;
    }
    _contactum_flectere(o, &x, &z);
    si (   !_misce_in(o, o->confinium_schisti, x, z, &d)
        || !_misce_in(o, o->confinium_tofi, x, z, &tofus))
    {
        redde -(f32)ORBIS_CONFINII_SUMMUM;
    }
    /* tofus super schistum iacet: ibi schistus non est */
    redde d < -tofus ? d : -tofus;
}

f32
orbis_insulae_tofus_in (
    constans OrbisInsula* o,
                     f32  x,
                     f32  z)
{
    f32 d;

    si (!o)
    {
        redde -(f32)ORBIS_CONFINII_SUMMUM;
    }
    _contactum_flectere(o, &x, &z);
    redde _misce_in(o, o->confinium_tofi, x, z, &d) ? d
        : -(f32)ORBIS_CONFINII_SUMMUM;
}

s32
orbis_insulae_saxum_in (
    constans OrbisInsula* o,
                     f32  x,
                     f32  z)
{
    f32 granum;

    si (orbis_insulae_tofus_in(o, x, z) > 0.0f)
    {
        redde ORBIS_SAXUM_TOFUS;
    }
    si (orbis_insulae_schistus_in(o, x, z) > 0.0f)
    {
        redde ORBIS_SAXUM_SCHISTUS;
    }
    si (!o)
    {
        redde ORBIS_SAXUM_FUNDUS;
    }
    _contactum_flectere(o, &x, &z);
    /* extra schistum et tofum: granitum novum aut vetus */
    redde _misce_in(o, o->granum, x, z, &granum) && granum
        > (f32)(ORBIS_GRANI_GRANITUM + ORBIS_GRANI_SCHISTUS)
        / (f32)(II * UNUM) ? ORBIS_SAXUM_GRANITUM : ORBIS_SAXUM_FUNDUS;
}

f32
orbis_insulae_solum_in (
    constans OrbisInsula* o,
                     f32  x,
                     f32  z,
                     f32  solum)
{
    OrbisAqua tabula;
          f32 fauces;
          f32 tectum;
          f32 pars;
          f32 pondus;

    si (   !o || !_misce_in(o, o->fauces, x, z, &fauces)
        || fauces <= FAUCES_MINIMAE)
    {
        redde solum;
    }
    /* tectum eadem interpolatione ac solum: ubi idem sunt, idem
     * manent */
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    tabula.x0        = o->campus.x0;
    tabula.z0        = o->campus.z0;
    tabula.latus     = o->campus.latus;
    tabula.altitudo  = o->tectum;
    tectum           = orbis_aquae_solum_in(&tabula, x, z);
    si (tectum <= solum)
    {
        redde solum;
    }
    pondus = (fauces - FAUCES_MINIMAE) / FAUCES_MINIMAE;
    pondus = pondus > 1.0f ? 1.0f : pondus;
    pars    = ((tectum - solum) / fauces - PARIETIS_SUMMUM)
        / (PARIETIS_IMUM - PARIETIS_SUMMUM);
    si (pars >= 1.0f)
    {
        redde solum;
    }
    pars  = pars < 0.0f ? 0.0f : pars * pars * (3.0f - 2.0f * pars);
    redde solum + (tectum - solum) * (1.0f - pars) * pondus;
}

b32
orbis_insulae_cursus_in (
    constans OrbisInsula* o,
                     f32  x,
                     f32  z,
                     f32* cursus_x,
                     f32* cursus_z)
{
    /* II cellae: costae parvae cursum non turbant */
    f32 g = 2.0f * (f32)ORBIS_CELLA;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 longa;

    si (   !o || !cursus_x || !cursus_z
        || !_misce_in(o, o->costa, x - g, z, &a)
        || !_misce_in(o, o->costa, x + g, z, &b)
        || !_misce_in(o, o->costa, x, z - g, &c)
        || !_misce_in(o, o->costa, x, z + g, &d))
    {
        redde FALSUM;
    }
    b      -= a;
    d      -= c;
    longa  = (f32)sqrt((f64)(b * b + d * d));
    si (longa < 0.01f)
    {
        redde FALSUM;
    }
    /* cursus ad gradientem costae rectus; semper in orientem */
    *cursus_x = (d < 0.0f ? -d : d) / longa;
    *cursus_z = (d < 0.0f ? b : -b) / longa;
    redde VERUM;
}

hic_manens constans character* constans SAXORUM_TITULI[] = {
    "fundus", "schistus", "granitum", "tofus"
};

constans character*
orbis_saxi_titulus (
    s32 saxum)
{
    redde saxum < ZEPHYRUM || saxum >= ORBIS_SAXORUM_NUMERUS ? NIHIL
        : SAXORUM_TITULI[saxum];
}
