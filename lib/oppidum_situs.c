/* oppidum_situs.c - vide oppidum_situs.h */
#include "oppidum_situs.h"
#include "fixus.h"
#include <string.h>

#define U                OPPIDUM_SITUS_UNITAS

/* rete altitudinum: unitates inter puncta */
#define PASSUS           VIII
#define IGNOTUM          (-2000000000)

/* area: puncta per PASSUM */
#define SEMI_LATITUDO         (OPPIDUM_SITUS_LATITUDO / II)
#define LONGA            OPPIDUM_SITUS_LONGITUDO
#define COLUMNAE         (OPPIDUM_SITUS_LATITUDO / PASSUS + I)
#define ORDINES          (OPPIDUM_SITUS_LONGITUDO / PASSUS + I)

/* partes unitatis */
#define FOSSIO_MAXIMA    (IV * U)       /* a plano: ultra hoc reicitur */
#define PRAECEPS_AREAE   (VIII * U)     /* per PASSUM: gradus XLV */
#define TURRIS_PLENA     (VI * U)
#define TURRIS_NULLA     (-VIII * U)
#define DORSUM_PLENUM    (XVI * U)
#define RUPES_MINIMA     (V * U)
#define RUPES_PLENA      (XIV * U)
#define AQUA_INFRA       (60 * U)       /* sine poena */
#define AQUA_NIMIS       (200 * U)

/* millesimae: solum trans clivum inclinatum */
#define TRANSVERSUM      180
#define CLIVUS_OPTIMUS   460

/* cellae latae */
#define VIAE_CLIVUS      (FIXUS_UNUM / X * LVI)   /* 0.35 */
#define AGRI_CLIVUS      (FIXUS_UNUM * V / II)
#define AGRI_RADIUS      XX
#define AGRI_PLENI       DCC            /* ex 1681 */
#define MARE_PROPE       XXV
#define LONGISSIME       CC

nomen structura {
        constans OppidumSitusTerra* terra;
        constans OppidumSitusMores* mores;
       constans OppidumSitusTentus* tenentur;
                               s32  tentorum;
                constans OrbisAqua* aqua;
                               s32  latus;      /* cellae */
                               s32  x0;         /* unitates */
                               s32  z0;
                               s32  puncta;     /* retis, per latus */
                               s32* rete;
                               s32* fons;       /* cella aquae dulcis
                                                * proxima; -I */
                              s32* dulcis;     /* cellae ad eam */
                              s32* mare;       /* cellae ad mare */
                               i8* pervia;     /* I: via carraria ex
                                                * maxima parte insulae */
                              s32* agri;       /* summae: latus + I */
} Quaestor;

/* sinus et cosinus XVI directionum, partes ex 1024 */
hic_manens constans s32 GYRI[OPPIDUM_SITUS_DIRECTIONES + IV] = {
    0, 392, 724, 946, 1024, 946, 724, 392, 0, -392, -724, -946, -1024,
    -946, -724, -392, 0, 392, 724, 946
};

hic_manens constans character* constans TITULI[OPPIDUM_VIRTUTES] = {
    "clivus", "aequum", "turris", "dorsum", "rupes", "tofus", "aqua",
    "via", "victus"
};

constans character*
oppidum_situs_virtutis_titulus (
    s32 virtus)
{
    redde virtus >= ZEPHYRUM && virtus < (s32)OPPIDUM_VIRTUTES
        ? TITULI[virtus] : NIHIL;
}

b32
oppidum_situs_directio (
    s32  directio,
    s32* d_x,
    s32* d_z)
{
    si (   directio < ZEPHYRUM || directio >= OPPIDUM_SITUS_DIRECTIONES
        || !d_x || !d_z)
    {
        redde FALSUM;
    }
    *d_x = GYRI[directio];
    *d_z = GYRI[directio + IV];
    redde VERUM;
}

OppidumSitusMores
oppidum_situs_mores_ordinarii (
    vacuum)
{
    OppidumSitusMores m;

    m.pondera[OPPIDUM_VIRTUS_CLIVUS]  = III;
    m.pondera[OPPIDUM_VIRTUS_AEQUUM]  = III;
    m.pondera[OPPIDUM_VIRTUS_TURRIS]  = II;
    m.pondera[OPPIDUM_VIRTUS_DORSUM]  = I;
    m.pondera[OPPIDUM_VIRTUS_RUPES]   = II;
    m.pondera[OPPIDUM_VIRTUS_TOFUS]   = II;
    m.pondera[OPPIDUM_VIRTUS_AQUA]    = II;
    m.pondera[OPPIDUM_VIRTUS_VIA]     = II;
    m.pondera[OPPIDUM_VIRTUS_VICTUS]  = II;
    m.clivus_minimus                  = 220;
    m.clivus_maximus                  = 620;
    m.spatium                         = DC;
    m.aqua_longissima                 = CD;
    redde m;
}


/* ==================================================
 * Numeri et terra
 * ================================================== */

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* 0 ubi v = nullum, M ubi v = plenum, inter ea recta */
interior s32
_millesimae (
    s32 v,
    s32 nullum,
    s32 plenum)
{
    redde fixus_coge((s32)((s64)(v - nullum) * M / (plenum - nullum)),
        ZEPHYRUM, M);
}

interior s32
_punctum_retis (
    constans Quaestor* q,
                  s32  i,
                  s32  k)
{
    s32* p = &q->rete[k * q->puncta + i];

    si (*p == IGNOTUM)
    {
        *p = q->terra->altitudo(q->terra->datum, q->x0 + i * PASSUS,
            q->z0 + k * PASSUS);
    }
    redde *p;
}

/* altitudo in puncto mundi, inter puncta retis */
interior s32
_solum (
    constans Quaestor* q,
                  s32  x,
                  s32  z)
{
    s32 finis  = (q->puncta - I) * PASSUS - I;
    s32 a      = fixus_coge(x - q->x0, ZEPHYRUM, finis);
    s32 b      = fixus_coge(z - q->z0, ZEPHYRUM, finis);
    s32 i      = a / PASSUS;
    s32 k      = b / PASSUS;
    s32 u      = a - i * PASSUS;
    s32 v      = b - k * PASSUS;

    redde ((_punctum_retis(q, i, k) * (PASSUS - u)
            + _punctum_retis(q, i + I, k) * u) * (PASSUS - v)
        + (_punctum_retis(q, i, k + I) * (PASSUS - u)
            + _punctum_retis(q, i + I, k + I) * u) * v)
        / (PASSUS * PASSUS);
}

/* cella puncti; -I extra fenestram */
interior s32
_cella (
    constans Quaestor* q,
                  s32  x,
                  s32  z)
{
    s32 a = x - q->x0;
    s32 b = z - q->z0;

    si (   a < ZEPHYRUM || b < ZEPHYRUM || a >= q->latus * ORBIS_CELLA
        || b >= q->latus * ORBIS_CELLA)
    {
        redde -I;
    }
    redde b / ORBIS_CELLA * q->latus + a / ORBIS_CELLA;
}

/* flumen (non rivulus) aut aqua stans */
interior b32
_uda (
    constans OrbisAqua* a,
                   s32  k,
                   s32  limen)
{
    redde a->lacus[k] != ZEPHYRUM || a->aqua[k] > a->altitudo[k]
        || a->area[k] >= limen;
}


/* ==================================================
 * Campi insulae, semel computati
 * ================================================== */

/* ex fontibus iam in 'ordo' positis: distantia octo vicinis, et fons
 * proximus (si 'fons' non NIHIL) */
interior vacuum
_diffundere (
     s32* distantia,
     s32* fons,
     s32* ordo,
     s32  positi,
     s32  latus)
{
    s32 prima = ZEPHYRUM;

    dum (prima < positi)
    {
        s32 k  = ordo[prima++];
        s32 j;

        per (j = ZEPHYRUM; j < IX; j++)
        {
            s32 c_x  = k % latus + j % III - I;
            s32 c_z  = k / latus + j / III - I;
            s32 n    = c_z * latus + c_x;

            si (   c_x < ZEPHYRUM || c_z < ZEPHYRUM || c_x >= latus
                || c_z >= latus || distantia[n] <= distantia[k] + I
                || distantia[k] >= LONGISSIME)
            {
                perge;
            }
            distantia[n] = distantia[k] + I;
            si (fons)
            {
                fons[n] = fons[k];
            }
            ordo[positi++] = n;
        }
    }
}

/* pars maxima cellarum siccarum inter quas via leniter currit */
interior vacuum
_viam_quaerere (
       Quaestor* q,
            s32* ordo,
            s32* pars,
            s32  limen)
{
    constans OrbisAqua* a        = q->aqua;
                   s32  cellae   = q->latus * q->latus;
                   s32  optima   = ZEPHYRUM;
                   s32  maxima   = ZEPHYRUM;
                   s32  numerus  = ZEPHYRUM;
                   s32  k;

    memset(pars, ZEPHYRUM, (memoriae_index)cellae * magnitudo(s32));
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s32 prima   = ZEPHYRUM;
        s32 positi  = ZEPHYRUM;

        si (pars[k] != ZEPHYRUM || _uda(a, k, limen))
        {
            perge;
        }
        pars[k]         = ++numerus;
        ordo[positi++]  = k;
        dum (prima < positi)
        {
            s32 c  = ordo[prima++];
            s32 j;

            per (j = I; j < IX; j += II)
            {
                s32 c_x  = c % q->latus + j % III - I;
                s32 c_z  = c / q->latus + j / III - I;
                s32 n    = c_z * q->latus + c_x;

                si (   c_x < ZEPHYRUM || c_z < ZEPHYRUM
                    || c_x     >= q->latus || c_z >= q->latus
                    || pars[n] != ZEPHYRUM || _uda(a, n, limen)
                    || _absolutum(a->altitudo[n] - a->altitudo[c])
                        > VIAE_CLIVUS)
                {
                    perge;
                }
                pars[n]         = numerus;
                ordo[positi++]  = n;
            }
        }
        si (positi > maxima)
        {
            maxima = positi;
            optima = numerus;
        }
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        q->pervia[k] = (i8)(optima > ZEPHYRUM && pars[k] == optima);
    }
}

/* cellae siccae et fere planae: summae a fine ad angulum */
interior vacuum
_agros_numerare (
    Quaestor* q,
         s32  limen)
{
    constans OrbisAqua* a     = q->aqua;
                   s32  n     = q->latus;
                   s32  ordo  = n + I;
                   s32  c_x;
                   s32  c_z;

    memset(q->agri, ZEPHYRUM, (memoriae_index)(ordo * ordo)
        * magnitudo(s32));
    per (c_z = ZEPHYRUM; c_z < n; c_z++)
    {
        per (c_x = ZEPHYRUM; c_x < n; c_x++)
        {
            s32 k      = c_z * n + c_x;
            b32 ager   = c_x > ZEPHYRUM && c_z > ZEPHYRUM && c_x < n - I
                && c_z < n - I && !_uda(a, k, limen);

            si (ager)
            {
                ager = _absolutum(a->altitudo[k + I]
                        - a->altitudo[k - I]) <= II * AGRI_CLIVUS
                    && _absolutum(a->altitudo[k + n]
                        - a->altitudo[k - n]) <= II * AGRI_CLIVUS;
            }
            q->agri[(c_z + I) * ordo + c_x + I] = (ager ? I : ZEPHYRUM)
                + q->agri[c_z * ordo + c_x + I]
                + q->agri[(c_z + I) * ordo + c_x]
                - q->agri[c_z * ordo + c_x];
        }
    }
}

interior s32
_agri_circa (
    constans Quaestor* q,
                  s32  k)
{
    s32 ordo  = q->latus + I;
    s32 a     = fixus_coge(k % q->latus - AGRI_RADIUS, ZEPHYRUM,
        q->latus);
    s32 b     = fixus_coge(k % q->latus + AGRI_RADIUS + I, ZEPHYRUM,
        q->latus);
    s32 s     = fixus_coge(k / q->latus - AGRI_RADIUS, ZEPHYRUM,
        q->latus);
    s32 m     = fixus_coge(k / q->latus + AGRI_RADIUS + I, ZEPHYRUM,
        q->latus);

    redde q->agri[m * ordo + b] - q->agri[s * ordo + b]
        - q->agri[m * ordo + a] + q->agri[s * ordo + a];
}

interior b32
_quaestorem_parare (
                       Quaestor* q,
                        Piscina* piscina,
     constans OppidumSitusTerra* terra,
     constans OppidumSitusMores* mores,
    constans OppidumSitusTentus* tenentur,
                            s32  tentorum)
{
    constans OrbisAqua* a       = terra->orbis->aqua;
                   s32  cellae  = a->latus * a->latus;
                   s32  limen   = ZEPHYRUM;
        memoriae_index  octeti  = (memoriae_index)cellae
            * magnitudo(s32);
                  s32* ordo;
                  s32* pars;
                  s32  positi;
                  s32  marini;
                  s32  k;

    q->terra     = terra;
    q->mores     = mores;
    q->tenentur  = tenentur;
    q->tentorum  = tenentur ? tentorum : ZEPHYRUM;
    q->aqua      = a;
    q->latus     = a->latus;
    q->x0        = a->x0 * ORBIS_CELLA;
    q->z0        = a->z0 * ORBIS_CELLA;
    q->puncta    = a->latus * (ORBIS_CELLA / PASSUS) + I;
    q->rete      = (s32*)piscina_allocare(piscina,
        (memoriae_index)(q->puncta * q->puncta) * magnitudo(s32));
    q->fons    = (s32*)piscina_allocare(piscina, octeti);
    q->dulcis  = (s32*)piscina_allocare(piscina, octeti);
    q->mare    = (s32*)piscina_allocare(piscina, octeti);
    q->pervia    = (i8*)piscina_allocare(piscina,
        (memoriae_index)cellae);
    q->agri      = (s32*)piscina_allocare(piscina,
        (memoriae_index)((a->latus + I) * (a->latus + I))
        * magnitudo(s32));
    ordo = (s32*)piscina_allocare(piscina, octeti);
    pars = (s32*)piscina_allocare(piscina, octeti);
    si (   !q->rete || !q->fons || !q->dulcis || !q->mare || !q->pervia
        || !q->agri || !ordo || !pars)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < q->puncta * q->puncta; k++)
    {
        q->rete[k] = IGNOTUM;
    }
    /* flumen: a tot cellis collectis ut orbis ipse id numerat */
    limen   = OPPIDUM_SITUS_FLUMEN;
    positi  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        b32 fons = a->lacus[k] > ZEPHYRUM
            || (a->lacus[k] == ZEPHYRUM && a->area[k] >= limen);

        q->fons[k]    = fons ? k : -I;
        q->dulcis[k]  = fons ? ZEPHYRUM : LONGISSIME + I;
        si (fons)
        {
            ordo[positi++] = k;
        }
    }
    _diffundere(q->dulcis, q->fons, ordo, positi, q->latus);
    marini = ZEPHYRUM;
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        b32 mare = a->lacus[k] == ORBIS_MARE;

        q->mare[k] = mare ? ZEPHYRUM : LONGISSIME + I;
        si (mare)
        {
            ordo[marini++] = k;
        }
    }
    _diffundere(q->mare, NIHIL, ordo, marini, q->latus);
    _viam_quaerere(q, ordo, pars, limen);
    _agros_numerare(q, limen);
    redde VERUM;
}


/* ==================================================
 * Locus unus
 * ================================================== */

/* punctum areae (t trans, s deorsum) in mundo */
interior vacuum
_in_mundo (
    constans OppidumSitus* l,
                      s32  t,
                      s32  s,
                      s32* x,
                      s32* z)
{
    s32 d_x = GYRI[l->directio];
    s32 d_z = GYRI[l->directio + IV];

    *x = l->x + (t * d_z + s * d_x) / 1024;
    *z = l->z + (s * d_z - t * d_x) / 1024;
}

interior s32
_solum_areae (
        constans Quaestor* q,
    constans OppidumSitus* l,
                      s32  t,
                      s32  s)
{
    s32 x;
    s32 z;

    _in_mundo(l, t, s, &x, &z);
    redde _solum(q, x, z);
}

/* area circulum tentum tangit? */
interior b32
_tenetur (
        constans Quaestor* q,
    constans OppidumSitus* l)
{
    s32 d_x = GYRI[l->directio];
    s32 d_z = GYRI[l->directio + IV];
    s32 k;

    per (k = ZEPHYRUM; k < q->tentorum; k++)
    {
        constans OppidumSitusTentus* c = &q->tenentur[k];
                                s32  a = c->x - l->x;
                                s32  b = c->z - l->z;
                                s32  t;
                                s32  s;

        si (   _absolutum(a) > M + c->radius || _absolutum(b) > M
            + c->radius)
        {
            perge;
        }
        t = _absolutum((a * d_z - b * d_x) / 1024) - SEMI_LATITUDO;
        s = (a * d_x + b * d_z) / 1024;
        s = s < ZEPHYRUM ? -s : s - LONGA;
        t = t < ZEPHYRUM ? ZEPHYRUM : t;
        s = s < ZEPHYRUM ? ZEPHYRUM : s;
        si (t * t + s * s < c->radius * c->radius)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* area ipsa: planum inclinatum optimum, quantum solum ab eo distet;
 * aqua, praeceps, tofus. FALSUM: reicitur */
interior b32
_aream_legere (
    constans Quaestor* q,
         OppidumSitus* l)
{
    constans OrbisInsula* insula  = q->terra->orbis->insula;
                     s32  h[ORDINES][COLUMNAE];
                     s64  summa      = ZEPHYRUM;
                     s64  trans      = ZEPHYRUM;
                     s64  deorsum    = ZEPHYRUM;
                     s64  trans_q    = ZEPHYRUM;
                     s64  deorsum_q  = ZEPHYRUM;
                     s64  distantia  = ZEPHYRUM;
                     s32  praeceps   = ZEPHYRUM;
                     s32  tofus      = ZEPHYRUM;
                     s32  numerus    = ORDINES * COLUMNAE;
                     s32  clivus;
                     s32  i;
                     s32  k;

    per (k = ZEPHYRUM; k < ORDINES; k++)
    {
        per (i = ZEPHYRUM; i < COLUMNAE; i++)
        {
            s32 t = i * PASSUS - SEMI_LATITUDO;
            s32 s = k * PASSUS;
            s32 x;
            s32 z;
            s32 c;

            _in_mundo(l, t, s, &x, &z);
            c = _cella(q, x, z);
            si (c < ZEPHYRUM || _uda(q->aqua, c, OPPIDUM_SITUS_FLUMEN))
            {
                redde FALSUM;
            }
            si (insula && (s32)insula->saxum[c] == ORBIS_SAXUM_TOFUS)
            {
                tofus++;
            }
            h[k][i]    = _solum(q, x, z);
            summa      += h[k][i];
            trans      += (s64)h[k][i] * t;
            deorsum    += (s64)h[k][i] * (s - LONGA / II);
            trans_q    += t * t;
            deorsum_q  += (s - LONGA / II) * (s - LONGA / II);
            si (   k > ZEPHYRUM && _absolutum(h[k][i] - h[k - I][i])
                > PRAECEPS_AREAE)
            {
                praeceps++;
            }
        }
    }
    clivus = (s32)(-deorsum * M / deorsum_q / U);
    si (   praeceps * XX > numerus || clivus < q->mores->clivus_minimus
        || clivus > q->mores->clivus_maximus
        || trans * M / trans_q / U > TRANSVERSUM
        || trans * M / trans_q / U < -TRANSVERSUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ORDINES; k++)
    {
        per (i = ZEPHYRUM; i < COLUMNAE; i++)
        {
            s32 planum = (s32)(summa / numerus
                + trans * (i * PASSUS - SEMI_LATITUDO) / trans_q
                + deorsum * (k * PASSUS - LONGA / II) / deorsum_q);

            distantia += _absolutum(h[k][i] - planum);
        }
    }
    l->fossio    = (s32)(distantia / numerus);
    l->altitudo  = _solum(q, l->x, l->z);
    l->descensus     = l->altitudo - (_solum_areae(q, l, -XXXII, LONGA)
        + _solum_areae(q, l, ZEPHYRUM, LONGA)
        + _solum_areae(q, l, XXXII, LONGA)) / III;
    si (l->fossio > FOSSIO_MAXIMA)
    {
        redde FALSUM;
    }
    l->virtutes[OPPIDUM_VIRTUS_CLIVUS] = clivus < CLIVUS_OPTIMUS
        ? _millesimae(clivus, q->mores->clivus_minimus - XL,
            CLIVUS_OPTIMUS)
        : _millesimae(clivus, q->mores->clivus_maximus + LXXX,
            CLIVUS_OPTIMUS);
    l->virtutes[OPPIDUM_VIRTUS_AEQUUM] = _millesimae(l->fossio,
        FOSSIO_MAXIMA, U / II);
    l->virtutes[OPPIDUM_VIRTUS_TOFUS] = tofus * M / numerus;
    redde VERUM;
}

/* forma circa aream: turris, dorsum, rupes */
interior vacuum
_formam_legere (
    constans Quaestor* q,
         OppidumSitus* l)
{
    s32 post = (_solum_areae(q, l, ZEPHYRUM, -XXXII)
        + _solum_areae(q, l, ZEPHYRUM, -XLVIII)
        + _solum_areae(q, l, -XXIV, -XL)
        + _solum_areae(q, l, XXIV, -XL)) / IV;
    s32 dorsum  = ZEPHYRUM;
    s32 rupes   = ZEPHYRUM;
    s32 t;
    s32 s;

    per (s = XXIV; s <= LXXII; s += XXIV)
    {
        dorsum += _solum_areae(q, l, ZEPHYRUM, s)
            - (_solum_areae(q, l, -LXXII, s)
                + _solum_areae(q, l, LXXII, s)) / II;
    }
    /* praeceps maximum cuiusque lineae infra domos imas */
    per (t = -XXXII; t <= XXXII; t += XVI)
    {
        s32 maximum = ZEPHYRUM;

        per (s = LONGA - PASSUS; s <= LONGA + XL; s += PASSUS)
        {
            s32 cadit = _solum_areae(q, l, t, s)
                - _solum_areae(q, l, t, s + PASSUS);

            maximum = cadit > maximum ? cadit : maximum;
        }
        rupes += maximum;
    }
    rupes     /= V;
    l->rupes  = rupes >= RUPES_MINIMA ? rupes : ZEPHYRUM;
    l->virtutes[OPPIDUM_VIRTUS_TURRIS]  = _millesimae(l->altitudo
        - post, TURRIS_NULLA, TURRIS_PLENA);
    l->virtutes[OPPIDUM_VIRTUS_DORSUM]  = _millesimae(dorsum / III,
        ZEPHYRUM, DORSUM_PLENUM);
    l->virtutes[OPPIDUM_VIRTUS_RUPES]   = _millesimae(rupes,
        RUPES_MINIMA, RUPES_PLENA);
}

/* via, aqua, victus. FALSUM: nulla via */
interior b32
_viciniam_legere (
    constans Quaestor* q,
         OppidumSitus* l)
{
    s32 lenis = -I;
    s32 latus;
    s32 s;
    s32 x;
    s32 z;
    s32 c;
    s32 d;

    per (latus = -I; latus <= I; latus += II)
    {
        per (s = XL; s <= CXII; s += XXIV)
        {
            s32 v;

            _in_mundo(l, latus * LXXX, s, &x, &z);
            c = _cella(q, x, z);
            si (c < ZEPHYRUM || !q->pervia[c])
            {
                perge;
            }
            v = _millesimae(_absolutum(_solum(q, x, z) - _solum_areae(q,
                l, latus * XLVIII, s)), XX * U, II * U);
            lenis = v > lenis ? v : lenis;
        }
    }
    _in_mundo(l, ZEPHYRUM, LONGA / II, &x, &z);
    c = _cella(q, x, z);
    si (lenis < ZEPHYRUM || c < ZEPHYRUM)
    {
        redde FALSUM;
    }
    l->virtutes[OPPIDUM_VIRTUS_VIA] = lenis;

    l->aqua                           = -I;
    l->mare                           = q->mare[c] <= MARE_PROPE;
    l->virtutes[OPPIDUM_VIRTUS_AQUA]  = ZEPHYRUM;
    d                                 = q->dulcis[c] * ORBIS_CELLA;
    si (q->fons[c] >= ZEPHYRUM && d <= q->mores->aqua_longissima)
    {
        s32 infra = _solum(q, x, z)
            - q->aqua->aqua[q->fons[c]] / (FIXUS_UNUM / U);

        l->aqua = d;
        l->virtutes[OPPIDUM_VIRTUS_AQUA] = (s32)((s64)_millesimae(d,
            q->mores->aqua_longissima, LXXX) * _millesimae(infra,
                AQUA_NIMIS, AQUA_INFRA) / M);
    }
    l->virtutes[OPPIDUM_VIRTUS_VICTUS] = fixus_coge(_agri_circa(q, c)
        * DCC / AGRI_PLENI, ZEPHYRUM, DCC) + (l->mare ? CCC
        : l->aqua >= ZEPHYRUM && q->aqua->lacus[q->fons[c]] > ZEPHYRUM
            ? CC : ZEPHYRUM);
    redde VERUM;
}

/* pretium, aut ZEPHYRUM si locus reicitur */
interior s32
_aestimare (
    constans Quaestor* q,
         OppidumSitus* l)
{
    s64 summa    = ZEPHYRUM;
    s64 pondera  = ZEPHYRUM;
    s32 k;

    l->pretium = ZEPHYRUM;
    si (   _tenetur(q, l) || !_aream_legere(q, l)
        || !_viciniam_legere(q, l))
    {
        redde ZEPHYRUM;
    }
    _formam_legere(q, l);
    per (k = ZEPHYRUM; k < (s32)OPPIDUM_VIRTUTES; k++)
    {
        summa    += (s64)l->virtutes[k] * q->mores->pondera[k];
        pondera  += q->mores->pondera[k];
    }
    l->pretium = pondera > ZEPHYRUM ? (s32)(summa / pondera) : ZEPHYRUM;
    redde l->pretium;
}

/* locus cum turri in puncto, directione optima. Tabula lata
 * directiones eligit; terra subtilis solum ubi clivus idoneus est */
interior s32
_punctum_aestimare (
    constans Quaestor* q,
                  s32  x,
                  s32  z,
         OppidumSitus* optimus)
{
    s32 descensus_directionis[OPPIDUM_SITUS_DIRECTIONES];
    s32 c        = _cella(q, x, z);
    s32 maximus  = ZEPHYRUM;
    s32 k;

    optimus->pretium = ZEPHYRUM;
    si (c < ZEPHYRUM || _uda(q->aqua, c, OPPIDUM_SITUS_FLUMEN))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_SITUS_DIRECTIONES; k++)
    {
        s32 imum = _cella(q, x + LONGA * GYRI[k] / 1024,
            z + LONGA * GYRI[k + IV] / 1024);

        descensus_directionis[k] = imum < ZEPHYRUM ? ZEPHYRUM
            : (q->aqua->altitudo[c] - q->aqua->altitudo[imum])
                / (FIXUS_UNUM / U);
        maximus = descensus_directionis[k]
            > maximus ? descensus_directionis[k]
            : maximus;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_SITUS_DIRECTIONES; k++)
    {
        OppidumSitus hic;

        /* fere deorsum, et clivus non longe extra fines */
        si (   descensus_directionis[k] * V < maximus * IV
            || (s64)descensus_directionis[k] * M < (s64)LONGA * U
                * (q->mores->clivus_minimus - LXXX)
            || (s64)descensus_directionis[k] * M > (s64)LONGA * U
                * (q->mores->clivus_maximus + LXXX))
        {
            perge;
        }
        memset(&hic, ZEPHYRUM, magnitudo(hic));
        hic.x         = x;
        hic.z         = z;
        hic.directio  = k;
        si (_aestimare(q, &hic) > optimus->pretium)
        {
            *optimus = hic;
        }
    }
    redde optimus->pretium;
}

interior b32
_nimis_prope (
    constans OppidumSitus* loca,
                      s32  numerus,
                      s32  spatium,
                      s32  x,
                      s32  z)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s64 a = loca[k].x - x;
        s64 b = loca[k].z - z;

        si (a * a + b * b < (s64)spatium * spatium)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* pretium intra cellam crescit: ordo igitur hic servatur */
interior vacuum
_inserere (
             OppidumSitus* loca,
                      s32  numerus,
    constans OppidumSitus* novus)
{
    s32 k = numerus;

    dum (k > ZEPHYRUM && loca[k - I].pretium < novus->pretium)
    {
        loca[k] = loca[k - I];
        k--;
    }
    loca[k] = *novus;
}

s32
oppidum_situs_quaerere (
                        Piscina* piscina,
     constans OppidumSitusTerra* terra,
     constans OppidumSitusMores* mores,
    constans OppidumSitusTentus* tenentur,
                            s32  tentorum,
                   OppidumSitus* loca,
                            s32  capacitas)
{
    Quaestor  q;
         s32* pretia;
         s32  numerus = ZEPHYRUM;
         s32  cellae;
         s32  k;

    si (   !piscina || !terra || !mores || !loca
        || capacitas <= ZEPHYRUM
        || !terra->orbis || !terra->orbis->aqua || !terra->altitudo
        || !_quaestorem_parare(&q, piscina, terra, mores, tenentur,
            tentorum))
    {
        redde ZEPHYRUM;
    }
    cellae  = q.latus * q.latus;
    pretia  = (s32*)piscina_allocare(piscina, (memoriae_index)cellae
        * magnitudo(s32));
    si (!pretia)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        OppidumSitus hic;

        pretia[k] = _punctum_aestimare(&q, q.x0 + k % q.latus
            * ORBIS_CELLA + ORBIS_CELLA / II, q.z0 + k / q.latus
            * ORBIS_CELLA + ORBIS_CELLA / II, &hic);
    }
    dum (numerus < capacitas)
    {
        OppidumSitus optimus;
                 s32 prima    = -I;
                 s32 medium_x;
                 s32 medium_z;
                 s32 j;

        per (k = ZEPHYRUM; k < cellae; k++)
        {
            si (pretia[k] > ZEPHYRUM && (prima < ZEPHYRUM || pretia[k]
                > pretia[prima]))
            {
                prima = k;
            }
        }
        si (prima < ZEPHYRUM)
        {
            frange;
        }
        medium_x  = q.x0 + prima % q.latus * ORBIS_CELLA + ORBIS_CELLA
            / II;
        medium_z  = q.z0 + prima / q.latus * ORBIS_CELLA + ORBIS_CELLA
            / II;
        optimus.pretium = ZEPHYRUM;
        /* turris intra cellam ad quartas eius movetur */
        per (j = ZEPHYRUM; j < XXV; j++)
        {
            OppidumSitus hic;
                     s32 x = medium_x + (j % V - II) * IV;
                     s32 z = medium_z + (j / V - II) * IV;

            si (   !_nimis_prope(loca, numerus, mores->spatium, x, z)
                && _punctum_aestimare(&q, x, z, &hic) > optimus.pretium)
            {
                optimus = hic;
            }
        }
        _inserere(loca, numerus++, &optimus);
        per (k = ZEPHYRUM; k < cellae; k++)
        {
            s64 a = q.x0 + k % q.latus * ORBIS_CELLA + ORBIS_CELLA / II
                - optimus.x;
            s64 b = q.z0 + k / q.latus * ORBIS_CELLA + ORBIS_CELLA / II
                - optimus.z;

            si (   k == prima || a * a + b * b < (s64)mores->spatium
                * mores->spatium)
            {
                pretia[k] = ZEPHYRUM;
            }
        }
    }
    redde numerus;
}
