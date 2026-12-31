/* orbis_viae.c - rete viarum per labores minimos; vide orbis_viae.h */
#include "orbis_viae.h"
#include <string.h>

#define LABORIS_UNITAS     XVI          /* labor: partes unitatis planae */
#define LABOR_INFINITUS    0x3FFFFFFF
#define DIRECTIONES        XXIV
#define DIRECTIONES_UNAE   VIII         /* primae: gradus unus */
#define NULLUS             (-I)
#define CLIVUS_SUMMUS      4000         /* millesimae; ultra nihil refert */
#define VETITI_LABOR       20000        /* millesimae additae */
#define PALUDIS_LABOR      1500
#define MOLLIS_PARS        V            /* rupes in tofo toties vilior */
#define LENITATES          VI
#define RIPAE_LABOR        VIII         /* unitates viae per unitatem ripae */
#define NEXUS_MAXIMI       (ORBIS_VIARUM_FINES * IV)

/* primae VIII gradus unus sunt, k et k + IV oppositae */
hic_manens constans s32 GRADUS_X[DIRECTIONES] = {
     1,  1,  0, -1, -1, -1,  0,  1,
     2,  1, -1, -2, -2, -1,  1,  2,
     3,  1, -1, -3, -3, -1,  1,  3
};
hic_manens constans s32 GRADUS_Z[DIRECTIONES] = {
     0,  1,  1,  1,  0, -1, -1, -1,
     1,  2,  2,  1, -1, -2, -2, -1,
     1,  3,  3,  1, -1, -3, -3, -1
};
/* millesimae passus */
hic_manens constans s32 GRADUS_LONGITUDO[III][II] = {
    { 1000, 1414 }, { 2236, 2236 }, { 3162, 3162 }
};

nomen structura {
    s32 a;
    s32 b;
    s32 labor;
    s64 usus;
    b32 structus;
    b32 iumentis;      /* trames brevior, plaustris negatus */
} Nexus;

/* labor in acervo ipso: comparatio memoriam longinquam non tangit */
nomen structura {
    s32 labor;
    s32 punctum;
} Exspectans;

nomen structura {
                      Piscina* piscina;
    constans OrbisViarumTerra* terra;
    constans OrbisViarumMores* mores;
                          s32  punctorum;
                          s32  vetus;        /* pars viae iam stratae */
                          b32  solae;        /* per vias structas solas */
                          s32  flexus[DIRECTIONES][DIRECTIONES];
                          s32  gradus_minimus[DIRECTIONES];
                          s32* additus;      /* labor additus, millesimae */
                          s32* labor;
                          s32* origo;        /* index finis */
                           i8* unde;         /* directio qua ventum est */
                          Exspectans* acervus;
                          s32* sedes;        /* in acervo; NULLUS */
                          s32  acervi;
                           i8* iuncta;       /* directiones viae */
                           i8* pedestres;    /* idem, semitae solae */
                          s64* usus;         /* IV directiones primae */
                          s32* iter;         /* puncta itineris */
                          s32  iterum;
                          s32  nodi[ORBIS_VIARUM_FINES];
                        Nexus  nexus[NEXUS_MAXIMI];
                          s32  nexuum;
} Opus;

interior s32
_absolutus (
    s32 a)
{
    redde a < ZEPHYRUM ? -a : a;
}


/* ==================================================
 * Labor
 * ================================================== */

s32
orbis_viarum_clivus (
    constans OrbisViarumTerra* t,
                          s32  index)
{
    s32 x      = index % t->latus;
    s32 z      = index / t->latus;
    s32 maior  = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < DIRECTIONES_UNAE; k++)
    {
        s32 a = x + GRADUS_X[k];
        s32 b = z + GRADUS_Z[k];
        s64 c;

        si (   a < ZEPHYRUM || b < ZEPHYRUM || a >= t->latus || b
            >= t->latus || t->aqua[b * t->latus + a] != ZEPHYRUM)
        {
            perge;
        }
        c = (s64)_absolutus(t->altitudo[b * t->latus + a]
            - t->altitudo[index]) * 1000000
            / ((s64)ORBIS_VIARUM_UNITAS * t->passus
            * GRADUS_LONGITUDO[ZEPHYRUM][k & I]);
        si (c > (s64)maior)
        {
            maior = c > CLIVUS_SUMMUS ? CLIVUS_SUMMUS : (s32)c;
        }
    }
    redde maior;
}

interior vacuum
_additos_computare (
    Opus* p)
{
    constans OrbisViarumTerra* t = p->terra;
    constans OrbisViarumMores* m = p->mores;
                          s32  k;

    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        s32 genus = t->genus ? (s32)t->genus[k] : ORBIS_TERRA_COMMUNIS;
        s32 c;
        s32 a;

        si (t->aqua[k] != ZEPHYRUM)
        {
            p->additus[k] = ZEPHYRUM;
            perge;
        }
        c = orbis_viarum_clivus(t, k);
        a = (s32)((s64)c * c * 1000 / ((s64)m->latus_arduum
            * m->latus_arduum));
        si (c > m->rupes)
        {
            s32 r = m->rupis_labor * 1000;

            a += genus == ORBIS_TERRA_MOLLIS ? r / MOLLIS_PARS : r;
        }
        si (genus == ORBIS_TERRA_UDA)
        {
            a += PALUDIS_LABOR;
        }
        si (genus == ORBIS_TERRA_VETITA)
        {
            a += VETITI_LABOR;
        }
        p->additus[k] = a;
    }
}

interior s32
_clivus_callis (
    constans Opus* p)
{
    redde (p->mores->clivus_viae + p->mores->clivus_semitae) / II;
}

interior s32
_transitus_labor (
    constans Opus* p,
              s32  latitudo)
{
    constans OrbisViarumMores* m = p->mores;

    redde latitudo <= m->vadum_latissimum * ORBIS_VIARUM_UNITAS
        ? m->vadi_labor : m->pontis_labor;
}

/* quod gradus per solum constat saltem: planus, sine additis */
interior vacuum
_gradus_computare (
    Opus* p)
{
    s32 d;

    per (d = ZEPHYRUM; d < DIRECTIONES; d++)
    {
        p->gradus_minimus[d] = (s32)((s64)p->terra->passus
            * GRADUS_LONGITUDO[d / VIII][d & I] * LABORIS_UNITAS / 1000);
    }
}

/* quid flexus ab una directione in alteram constet */
interior vacuum
_flexus_computare (
    Opus* p)
{
    s32 acutus = p->mores->flexus_labor * LABORIS_UNITAS;
    s32 a;
    s32 b;

    per (a = ZEPHYRUM; a < DIRECTIONES; a++)
    {
        per (b = ZEPHYRUM; b < DIRECTIONES; b++)
        {
            s32 c = GRADUS_X[a] * GRADUS_X[b] + GRADUS_Z[a]
                * GRADUS_Z[b];
            s32 m = (GRADUS_X[a] * GRADUS_X[a] + GRADUS_Z[a]
                * GRADUS_Z[a]) * (GRADUS_X[b] * GRADUS_X[b]
                + GRADUS_Z[b] * GRADUS_Z[b]);

            /* angulus rectus aut maior; cosinus sub 6/10 */
            p->flexus[a][b] = c <= ZEPHYRUM ? acutus
                : c * c * XXV < IX * m ? acutus / IV : ZEPHYRUM;
        }
    }
}

/* labor gradus a puncto a ad b per directionem d; NULLUS: non licet */
interior s32
_laborem (
    constans Opus* p,
              s32  a,
              s32  x,
              s32  z,
              s32  d,
              s32  clivus_viae)
{
    constans OrbisViarumTerra* t   = p->terra;
                          s32  x1  = x + GRADUS_X[d];
                          s32  z1  = z + GRADUS_Z[d];
                          s32  b;
                          s32  longitudo;
                          s32  dh;
                          s64  c;
                          s64  factor;
                          s64  labor;

    si (   x1 < ZEPHYRUM || z1 < ZEPHYRUM || x1 >= t->latus
        || z1 >= t->latus)
    {
        redde NULLUS;
    }
    b = z1 * t->latus + x1;
    si (t->aqua[b] < ZEPHYRUM)
    {
        redde NULLUS;
    }
    longitudo  = GRADUS_LONGITUDO[d / VIII][d & I];
    dh         = _absolutus(t->altitudo[b] - t->altitudo[a]);
    si (t->aqua[a] != ZEPHYRUM || t->aqua[b] != ZEPHYRUM)
    {
        si (d >= DIRECTIONES_UNAE)
        {
            redde NULLUS;
        }
        labor = (s64)t->passus * longitudo * LABORIS_UNITAS / 1000;
        si (t->aqua[a] != ZEPHYRUM && t->aqua[b] != ZEPHYRUM)
        {
            redde (s32)(labor * p->mores->pontis_unitas);
        }
        labor += (s64)dh * RIPAE_LABOR * LABORIS_UNITAS
            / ORBIS_VIARUM_UNITAS;
        si (t->aqua[b] != ZEPHYRUM)
        {
            labor += (s64)_transitus_labor(p, t->aqua[b])
                * LABORIS_UNITAS;
        }
        redde (s32)labor;
    }
    c = (s64)dh * 1000000 / ((s64)ORBIS_VIARUM_UNITAS * t->passus
        * longitudo);
    c       = c > CLIVUS_SUMMUS ? CLIVUS_SUMMUS : c;
    factor  = 1000 + c * c * 1000 / ((s64)clivus_viae * clivus_viae);
    si (d < DIRECTIONES_UNAE)
    {
        factor += (p->additus[a] + p->additus[b]) / II;
    }
    alioquin
    {
        /* gradus longus: puncta media quoque leguntur */
        s32 n = d < XVI ? II : III;
        s32 s = p->additus[a] / II + p->additus[b] / II;
        s32 k;

        per (k = I; k < n; k++)
        {
            /* per puncta utrimque proxima lineae */
            s32 i0  = x + (GRADUS_X[d] * k) / n;
            s32 j0  = z + (GRADUS_Z[d] * k) / n;
            s32 i1  = x1 - (GRADUS_X[d] * (n - k)) / n;
            s32 j1  = z1 - (GRADUS_Z[d] * (n - k)) / n;
            s32 u   = j0 * t->latus + i0;
            s32 v   = j1 * t->latus + i1;

            si (t->aqua[u] != ZEPHYRUM || t->aqua[v] != ZEPHYRUM)
            {
                redde NULLUS;
            }
            s += (p->additus[u] + p->additus[v]) / II;
        }
        factor += s / n;
    }
    /* iumenta et pedites latus arduum facilius ferunt quam rotae */
    si (clivus_viae > p->mores->clivus_viae)
    {
        s64 clivi = 1000 + c * c * 1000 / ((s64)clivus_viae
            * clivus_viae);

        factor = clivi + (factor - clivi) / III;
    }
    redde (s32)((s64)t->passus * longitudo * LABORIS_UNITAS / 1000
        * factor / 1000);
}


/* ==================================================
 * Acervus et quaestio
 * ================================================== */

interior vacuum
_ponere (
          Opus* p,
           s32  sedes,
    Exspectans  quis)
{
    p->acervus[sedes]          = quis;
    p->sedes[quis.punctum]     = sedes;
}

interior vacuum
_tollere_sursum (
    Opus* p,
     s32  punctum)
{
           s32 k = p->sedes[punctum];
    Exspectans quis;

    quis.labor    = p->labor[punctum];
    quis.punctum  = punctum;
    dum (k > ZEPHYRUM)
    {
        Exspectans parens = p->acervus[(k - I) / II];

        si (parens.labor <= quis.labor)
        {
            frange;
        }
        _ponere(p, k, parens);
        k = (k - I) / II;
    }
    _ponere(p, k, quis);
}

interior s32
_minimum_sumere (
    Opus* p)
{
    s32 primum       = p->acervus[ZEPHYRUM].punctum;
    Exspectans quis  = p->acervus[--p->acervi];
    s32 k            = ZEPHYRUM;

    p->sedes[primum] = NULLUS;
    si (p->acervi == ZEPHYRUM)
    {
        redde primum;
    }
    per (;;)
    {
        s32 f = k * II + I;

        si (f >= p->acervi)
        {
            frange;
        }
        si (   f + I < p->acervi && p->acervus[f + I].labor
            < p->acervus[f].labor)
        {
            f++;
        }
        si (p->acervus[f].labor >= quis.labor)
        {
            frange;
        }
        _ponere(p, k, p->acervus[f]);
        k = f;
    }
    _ponere(p, k, quis);
    redde primum;
}

interior vacuum
_quaestionem_vacare (
    Opus* p)
{
    s32 k;

    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        p->labor[k] = LABOR_INFINITUS;
        p->origo[k] = NULLUS;
        p->sedes[k] = NULLUS;
    }
    p->acervi = ZEPHYRUM;
}

interior vacuum
_offerre (
    Opus* p,
     s32  punctum,
     s32  labor,
     s32  origo,
     s32  unde)
{
    si (labor >= p->labor[punctum])
    {
        redde;
    }
    p->labor[punctum]  = labor;
    p->origo[punctum]  = origo;
    p->unde[punctum]   = (i8)unde;
    si (p->sedes[punctum] == NULLUS)
    {
        Exspectans quis;

        quis.labor    = labor;
        quis.punctum  = punctum;
        _ponere(p, p->acervi++, quis);
    }
    _tollere_sursum(p, punctum);
}

/* fines iam oblati: donec @meta attingatur aut @limes superetur */
interior vacuum
_diffundere (
    Opus* p,
     s32  clivus_viae,
     s32  meta,
     s32  limes)
{
    dum (p->acervi > ZEPHYRUM)
    {
        s32 a = _minimum_sumere(p);
        s32 x = a % p->terra->latus;
        s32 z = a / p->terra->latus;
        s32 d;
        s32 iam;

        si (a == meta || p->labor[a] > limes)
        {
            redde;
        }
        iam = p->labor[a];
        per (d = ZEPHYRUM; d < DIRECTIONES; d++)
        {
            s32 labor;
            s32 x1 = x + GRADUS_X[d];
            s32 z1 = z + GRADUS_Z[d];
            s32 meta_gradus;

            si (   x1 < ZEPHYRUM || z1 < ZEPHYRUM
                || x1 >= p->terra->latus || z1 >= p->terra->latus)
            {
                perge;
            }
            /* quod iam vilius est quam ullus gradus hinc, non computatur:
             * exitus idem, tempus minus */
            meta_gradus = p->labor[z1 * p->terra->latus + x1];
            si (meta_gradus <= iam)
            {
                perge;
            }

            si (   d < DIRECTIONES_UNAE
                && ((s32)p->iuncta[a] >> d & I) != ZEPHYRUM)
            {
                /* via iam est: pons quoque iam stat */
                s32 b = a + GRADUS_Z[d] * p->terra->latus
                    + GRADUS_X[d];

                labor = p->terra->aqua[a] != ZEPHYRUM
                    || p->terra->aqua[b] != ZEPHYRUM
                    ? p->terra->passus * II * LABORIS_UNITAS
                    : _laborem(p, a, x, z, d, clivus_viae);
                labor = (s32)((s64)labor * p->vetus / 1000) + I;
            }
            alioquin si (p->solae)
            {
                perge;
            }
            alioquin si (iam + p->gradus_minimus[d] >= meta_gradus)
            {
                perge;
            }
            alioquin
            {
                labor = _laborem(p, a, x, z, d, clivus_viae);
                /* in viam veterem redire constat, etiam ab ea ipsa: ne trames
                 * iuxta eam repat neve angulos eius secet */
                si (   labor >= ZEPHYRUM
                    && p->iuncta[a + GRADUS_Z[d] * p->terra->latus
                        + GRADUS_X[d]] != ZEPHYRUM)
                {
                    labor += p->mores->introitus_labor
                        * LABORIS_UNITAS;
                }
            }
            si (labor >= ZEPHYRUM)
            {
                /* a fonte omnis directio libera est */
                labor += p->labor[a] > ZEPHYRUM
                    ? p->flexus[(s32)p->unde[a]][d] : ZEPHYRUM;
                _offerre(p, a + GRADUS_Z[d] * p->terra->latus
                    + GRADUS_X[d], p->labor[a] + labor, p->origo[a], d);
            }
        }
    }
}


/* ==================================================
 * Iter in viam
 * ================================================== */

/* iter a @meta retro ad fontem, gradibus unis; in p->iter */
interior b32
_iter_legere (
    Opus* p,
     s32  meta)
{
    s32 latus  = p->terra->latus;
    s32 k      = meta;

    p->iterum = ZEPHYRUM;
    si (p->labor[meta] >= LABOR_INFINITUS)
    {
        redde FALSUM;
    }
    p->iter[p->iterum++] = k;
    dum (p->labor[k] > ZEPHYRUM && p->iterum + IV < p->punctorum)
    {
        s32 d = (s32)p->unde[k];

        si (d >= DIRECTIONES_UNAE)
        {
            s32 n       = d < XVI ? II : III;
            s32 s_x     = GRADUS_X[d];
            s32 s_z     = GRADUS_Z[d];
            s32 u_x     = _absolutus(s_x) > I ? s_x / n : ZEPHYRUM;
            s32 u_z     = _absolutus(s_z) > I ? s_z / n : ZEPHYRUM;
            s32 prior   = k - s_z * latus - s_x;
            s32 rectum  = k - u_z * latus - u_x;

            si (n == II)
            {
                s32 obliquum = prior + u_z * latus + u_x;

                p->iter[p->iterum++] = p->additus[obliquum]
                    < p->additus[rectum] ? obliquum : rectum;
            }
            alioquin
            {
                p->iter[p->iterum++] = rectum;
                p->iter[p->iterum++] = prior + u_z * latus + u_x;
            }
            k = prior;
        }
        alioquin
        {
            k -= GRADUS_Z[d] * latus + GRADUS_X[d];
        }
        p->iter[p->iterum++] = k;
    }
    redde VERUM;
}

interior s32
_directionem (
    constans Opus* p,
              s32  a,
              s32  b)
{
    s32 d;

    per (d = ZEPHYRUM; d < DIRECTIONES_UNAE; d++)
    {
        si (b - a == GRADUS_Z[d] * p->terra->latus + GRADUS_X[d])
        {
            redde d;
        }
    }
    redde NULLUS;
}

interior vacuum
_iungere (
    Opus* p,
     s32  a,
     s32  b,
     s64  usus,
     b32  semita)
{
    s32 d = _directionem(p, a, b);

    si (d == NULLUS)
    {
        redde;
    }
    si (d & I)
    {
        /* obliqua altera iam ibi est: per punctum eius, ne viae se
         * sine bivio secent */
        s32 c = a + GRADUS_X[d];
        s32 e = a + GRADUS_Z[d] * p->terra->latus;
        s32 f = _directionem(p, c, e);

        si (   ((s32)(p->iuncta[c] | p->pedestres[c]) >> f & I)
            != ZEPHYRUM)
        {
            _iungere(p, a, c, usus, semita);
            _iungere(p, c, b, usus, semita);
            redde;
        }
    }
    si (semita)
    {
        p->pedestres[a] = (i8)(p->pedestres[a] | I << d);
        p->pedestres[b] = (i8)(p->pedestres[b] | I << (d ^ IV));
        redde;
    }
    p->iuncta[a] = (i8)(p->iuncta[a] | I << d);
    p->iuncta[b] = (i8)(p->iuncta[b] | I << (d ^ IV));
    si (d < IV)
    {
        p->usus[a * IV + d] += usus;
    }
    alioquin
    {
        p->usus[b * IV + (d ^ IV)] += usus;
    }
}

interior s64
_usum_legere (
    constans Opus* p,
              s32  a,
              s32  d)
{
    s32 b = a + GRADUS_Z[d] * p->terra->latus + GRADUS_X[d];

    redde d < IV ? p->usus[a * IV + d] : p->usus[b * IV + (d ^ IV)];
}


/* ==================================================
 * Fines et nexus
 * ================================================== */

interior s32
_nodum_quaerere (
    constans Opus* p,
              s32  x,
              s32  z)
{
    constans OrbisViarumTerra* t = p->terra;
    s32 c_x = (x - t->x0 + t->passus / II) / t->passus;
    s32 c_z = (z - t->z0 + t->passus / II) / t->passus;
    s32 optimus = NULLUS;
    s32 spatium = LABOR_INFINITUS;
    s32 r;

    c_x = c_x < ZEPHYRUM ? ZEPHYRUM : c_x >= t->latus ? t->latus - I
        : c_x;
    c_z = c_z < ZEPHYRUM ? ZEPHYRUM : c_z >= t->latus ? t->latus - I
        : c_z;
    per (r = ZEPHYRUM; r < t->latus && r * r <= spatium; r++)
    {
        s32 i;
        s32 j;

        per (j = -r; j <= r; j++)
        {
            per (i = -r; i <= r; i += _absolutus(j) == r || r
                == ZEPHYRUM ? I : II * r)
            {
                s32 a = c_x + i;
                s32 b = c_z + j;

                si (   a >= ZEPHYRUM && b >= ZEPHYRUM && a < t->latus
                    && b < t->latus && t->aqua[b * t->latus + a]
                    == ZEPHYRUM && i * i + j * j < spatium)
                {
                    spatium = i * i + j * j;
                    optimus = b * t->latus + a;
                }
            }
        }
    }
    redde optimus;
}

interior vacuum
_nexum_offerre (
    Nexus* nexus,
      s32* numerus,
      s32  a,
      s32  b,
      s32  labor)
{
    s32 k;

    si (a > b)
    {
        s32 c = a;

        a = b;
        b = c;
    }
    per (k = ZEPHYRUM; k < *numerus; k++)
    {
        si (nexus[k].a == a && nexus[k].b == b)
        {
            si (labor < nexus[k].labor)
            {
                nexus[k].labor = labor;
            }
            redde;
        }
    }
    si (*numerus < NEXUS_MAXIMI)
    {
        memset(&nexus[*numerus], ZEPHYRUM, magnitudo(Nexus));
        nexus[*numerus].a      = a;
        nexus[*numerus].b      = b;
        nexus[*numerus].labor  = labor;
        (*numerus)++;
    }
}

/* distantiae inter omnes per nexus electos; via[a][b]: finis proximus */
nomen structura {
    s32 spatium[ORBIS_VIARUM_FINES][ORBIS_VIARUM_FINES];
    s32 via[ORBIS_VIARUM_FINES][ORBIS_VIARUM_FINES];
} Distantiae;

interior vacuum
_distantias_computare (
    constans Opus* p,
              s32  finium,
       Distantiae* e)
{
    s32 a;
    s32 b;
    s32 c;

    per (a = ZEPHYRUM; a < finium; a++)
    {
        per (b = ZEPHYRUM; b < finium; b++)
        {
            e->spatium[a][b]  = a == b ? ZEPHYRUM : LABOR_INFINITUS;
            e->via[a][b]      = b;
        }
    }
    per (c = ZEPHYRUM; c < p->nexuum; c++)
    {
        constans Nexus* n = &p->nexus[c];

        e->spatium[n->a][n->b] = n->labor;
        e->spatium[n->b][n->a] = n->labor;
    }
    per (c = ZEPHYRUM; c < finium; c++)
    {
        per (a = ZEPHYRUM; a < finium; a++)
        {
            per (b = ZEPHYRUM; b < finium; b++)
            {
                si (   e->spatium[a][c] < LABOR_INFINITUS
                    && e->spatium[c][b] < LABOR_INFINITUS
                    && e->spatium[a][c] + e->spatium[c][b]
                    < e->spatium[a][b])
                {
                    e->spatium[a][b]  = e->spatium[a][c]
                        + e->spatium[c][b];
                    e->via[a][b]      = e->via[a][c];
                }
            }
        }
    }
}

/* quid iter a fine ad finem per vias iam structas iumento constet */
interior s32
_iter_iumenti (
              Opus* p,
    constans Nexus* n)
{
    s32 labor;

    p->solae = VERUM;
    _quaestionem_vacare(p);
    _offerre(p, p->nodi[n->a], ZEPHYRUM, n->a, ZEPHYRUM);
    _diffundere(p, _clivus_callis(p), p->nodi[n->b],
        LABOR_INFINITUS - I);
    labor     = p->labor[p->nodi[n->b]];
    p->solae  = FALSUM;
    redde labor;
}

/* @fines: maiores soli. @iumentis: iterum, viis plaustrorum iam
 * structis, clivo callis: trames ubi iumentum per vias multo longius
 * circumit. Iumentum cum iumento comparatur, non cum plaustro: aliter
 * omnis clivus tramitem iuxta viam poscit */
interior b32
_nexus_eligere (
                          Opus* p,
                           b32  iumentis,
     constans OrbisViarumFinis* fines,
                           s32  finium,
                    Distantiae* e)
{
    Nexus* oblati = (Nexus*)piscina_conari_allocare(p->piscina,
        (memoriae_index)NEXUS_MAXIMI * magnitudo(Nexus));
      s32 numerus  = ZEPHYRUM;
      s32 latus    = p->terra->latus;
      s32 clivus  = iumentis ? _clivus_callis(p)
          : p->mores->clivus_viae;
      s32 k;
      s32 j;

    si (!oblati)
    {
        redde FALSUM;
    }
    _quaestionem_vacare(p);
    per (k = ZEPHYRUM; k < finium; k++)
    {
        si (   fines[k].pondus >= p->mores->pondus_viae
            && p->nodi[k]      != NULLUS)
        {
            _offerre(p, p->nodi[k], ZEPHYRUM, k, ZEPHYRUM);
        }
    }
    _diffundere(p, clivus, NULLUS, LABOR_INFINITUS - I);
    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        s32 d;

        per (d = ZEPHYRUM; d < IV; d++)
        {
            s32 x = k % latus + GRADUS_X[d];
            s32 z = k / latus + GRADUS_Z[d];
            s32 b = z * latus + x;

            si (   x           >= ZEPHYRUM && x < latus && z < latus
                && p->origo[k] != NULLUS && p->origo[b] != NULLUS
                && p->origo[k] != p->origo[b])
            {
                s32 c = _laborem(p, k, k % latus, k / latus, d,
                    clivus);

                si (c >= ZEPHYRUM)
                {
                    _nexum_offerre(oblati, &numerus, p->origo[k],
                        p->origo[b], p->labor[k] + p->labor[b] + c);
                }
            }
        }
    }
    /* brevissimi primi; ordo oblatorum ubi pares sunt */
    per (k = I; k < numerus; k++)
    {
        Nexus n = oblati[k];

        per (j = k; j > ZEPHYRUM && oblati[j - I].labor > n.labor; j--)
        {
            oblati[j] = oblati[j - I];
        }
        oblati[j] = n;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        s64 iter;

        si (iumentis)
        {
            iter = (s64)_iter_iumenti(p, &oblati[k]);
        }
        alioquin
        {
            _distantias_computare(p, finium, e);
            iter = (s64)e->spatium[oblati[k].a][oblati[k].b];
        }
        si (   iter * 1000 > (s64)oblati[k].labor * (iumentis
            ? p->mores->circuitus_iumentis : p->mores->circuitus)
            && p->nexuum < NEXUS_MAXIMI)
        {
            oblati[k].iumentis     = iumentis;
            p->nexus[p->nexuum++]  = oblati[k];
        }
    }
    redde VERUM;
}

interior vacuum
_usus_computare (
                          Opus* p,
     constans OrbisViarumFinis* fines,
                           s32  finium,
                    Distantiae* e)
{
    s32 a;
    s32 b;
    s32 k;

    _distantias_computare(p, finium, e);
    per (a = ZEPHYRUM; a < finium; a++)
    {
        per (b = a + I; b < finium; b++)
        {
            s64 usus;
            s32 c = a;

            si (   fines[a].pondus < p->mores->pondus_viae
                || fines[b].pondus < p->mores->pondus_viae
                || e->spatium[a][b] >= LABOR_INFINITUS)
            {
                perge;
            }
            usus = (s64)fines[a].pondus * fines[b].pondus * 1000000
                / (e->spatium[a][b] / LABORIS_UNITAS + 200);
            dum (c != b)
            {
                s32 f = e->via[c][b];

                per (k = ZEPHYRUM; k < p->nexuum; k++)
                {
                    si (   (p->nexus[k].a == c && p->nexus[k].b == f)
                        || (p->nexus[k].a == f && p->nexus[k].b == c))
                    {
                        p->nexus[k].usus += usus;
                        frange;
                    }
                }
                c = f;
            }
        }
    }
}

interior vacuum
_nexus_struere (
    Opus* p)
{
    s32 k;
    s32 n;

    per (n = ZEPHYRUM; n < p->nexuum; n++)
    {
        s32 optimus = NULLUS;
        s32 clivus;

        per (k = ZEPHYRUM; k < p->nexuum; k++)
        {
            si (   !p->nexus[k].structus && (optimus == NULLUS
                || (p->nexus[optimus].iumentis && !p->nexus[k].iumentis)
                || (p->nexus[k].iumentis == p->nexus[optimus].iumentis
                && p->nexus[k].usus > p->nexus[optimus].usus)))
            {
                optimus = k;
            }
        }
        si (optimus == NULLUS)
        {
            frange;
        }
        p->nexus[optimus].structus = VERUM;
        clivus = p->nexus[optimus].iumentis ? _clivus_callis(p)
            : p->mores->clivus_viae;
        p->vetus = p->nexus[optimus].iumentis
            ? p->mores->vetus_iumentis : p->mores->vetus_pars;
        _quaestionem_vacare(p);
        _offerre(p, p->nodi[p->nexus[optimus].a], ZEPHYRUM,
            p->nexus[optimus].a, ZEPHYRUM);
        _diffundere(p, clivus, p->nodi[p->nexus[optimus].b],
            LABOR_INFINITUS - I);
        si (_iter_legere(p, p->nodi[p->nexus[optimus].b]))
        {
            per (k = ZEPHYRUM; k + I < p->iterum; k++)
            {
                _iungere(p, p->iter[k], p->iter[k + I],
                    p->nexus[optimus].iumentis ? ZEPHYRUM
                    : p->nexus[optimus].usus, FALSUM);
            }
        }
    }
}

/* fines minores ad rete: opera (@semita FALSUM, callis) aut semitae */
interior s32
_minores_struere (
                          Opus* p,
                           b32  semita,
     constans OrbisViarumFinis* fines,
                           s32  finium)
{
    s32 limes    = semita ? p->mores->semita_longissima
        * LABORIS_UNITAS : LABOR_INFINITUS - I;
    s32 relicti  = ZEPHYRUM;
    s32 k;
    s32 j;

    _quaestionem_vacare(p);
    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        si (p->iuncta[k] | p->pedestres[k])
        {
            _offerre(p, k, ZEPHYRUM, k, ZEPHYRUM);
        }
    }
    _diffundere(p, semita ? p->mores->clivus_semitae
        : _clivus_callis(p), NULLUS, limes);
    per (k = ZEPHYRUM; k < finium; k++)
    {
        si (   p->nodi[k] == NULLUS || (semita ? fines[k].pondus
            > ZEPHYRUM : fines[k].pondus <= ZEPHYRUM
            || fines[k].pondus >= p->mores->pondus_viae))
        {
            perge;
        }
        si (   p->labor[p->nodi[k]] > limes
            || !_iter_legere(p, p->nodi[k]))
        {
            relicti++;
            perge;
        }
        per (j = ZEPHYRUM; j + I < p->iterum; j++)
        {
            _iungere(p, p->iter[j], p->iter[j + I], ZEPHYRUM, semita);
        }
    }
    redde relicti;
}


/* ==================================================
 * Rete in lineas
 * ================================================== */

interior s32
_altitudinem (
    constans Opus* p,
              s32  x,
              s32  z)
{
    constans OrbisViarumTerra* t  = p->terra;
                          s32  u   =
                              t->passus * ORBIS_VIARUM_UNITAS;
                          s32 a   = x
                              - t->x0 * ORBIS_VIARUM_UNITAS;
                          s32 b   = z
                              - t->z0 * ORBIS_VIARUM_UNITAS;
                          s32  i = a / u;
                          s32  j = b / u;
                          s64  f_x;
                          s64  f_z;
                          s64  h0;
                          s64  h1;
                 constans s32* h;

    i    = i > t->latus - II ? t->latus - II : i;
    j    = j > t->latus - II ? t->latus - II : j;
    f_x  = (s64)(a - i * u);
    f_z  = (s64)(b - j * u);
    h    = &t->altitudo[j * t->latus + i];
    h0   = (s64)h[ZEPHYRUM] * (u - f_x) + (s64)h[I] * f_x;
    h1   = (s64)h[t->latus] * (u - f_x) + (s64)h[t->latus + I] * f_x;
    redde (s32)((h0 * (u - f_z) + h1 * f_z) / ((s64)u * u));
}

interior vacuum
_lenire (
           constans Opus* p,
        OrbisViaePunctum* q,
                     s32  n)
{
    s32 vice;
    s32 k;

    per (vice = ZEPHYRUM; vice < LENITATES; vice++)
    {
        s32 x = q[ZEPHYRUM].x;
        s32 z = q[ZEPHYRUM].z;

        per (k = I; k + I < n; k++)
        {
            s32 a = q[k].x;
            s32 b = q[k].z;

            q[k].x  = (x + II * a + q[k + I].x) / IV;
            q[k].z  = (z + II * b + q[k + I].z) / IV;
            x       = a;
            z       = b;
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        q[k].y = _altitudinem(p, q[k].x, q[k].z);
    }
}

interior i32
_genus_nexus (
    constans Opus* p,
              s32  a,
              s32  d,
              s64  maximus,
              s32* usus)
{
    s64 u;

    *usus = ZEPHYRUM;
    si (((s32)p->iuncta[a] >> d & I) == ZEPHYRUM)
    {
        redde ORBIS_VIA_SEMITA;
    }
    u      = _usum_legere(p, a, d) * 1000 / maximus;
    *usus  = (s32)u;
    redde u >= p->mores->usus_stratae ? ORBIS_VIA_STRATA
        : u >= p->mores->usus_viae ? ORBIS_VIA_COMMUNIS
        : ORBIS_VIA_CALLIS;
}

interior b32
_rete_scribere (
         Opus* p,
          s32  finium,
    OrbisViae* v)
{
    s32* bivium = (s32*)piscina_conari_allocare(p->piscina,
        (memoriae_index)p->punctorum * magnitudo(s32));
     i8* visa   = (i8*)piscina_conari_allocare(p->piscina,
         (memoriae_index)p->punctorum);
    s64 maximus  = I;
    s32 extrema  = ZEPHYRUM;
    s32 puncta   = ZEPHYRUM;
    s32 udae     = ZEPHYRUM;
    s32 k;
    s32 d;

    si (!bivium || !visa)
    {
        redde FALSUM;
    }
    memset(visa, ZEPHYRUM, (memoriae_index)p->punctorum);
    per (k = ZEPHYRUM; k < p->punctorum * IV; k++)
    {
        maximus = p->usus[k] > maximus ? p->usus[k] : maximus;
    }
    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        s32 omnes   = (s32)(p->iuncta[k] | p->pedestres[k]);
        s32 gradus  = ZEPHYRUM;
        i32 genera[DIRECTIONES_UNAE];
        s32 usus;

        bivium[k] = NULLUS;
        per (d = ZEPHYRUM; d < DIRECTIONES_UNAE; d++)
        {
            si ((omnes >> d & I) != ZEPHYRUM)
            {
                genera[gradus++] = _genus_nexus(p, k, d, maximus,
                    &usus);
            }
        }
        si (gradus == ZEPHYRUM)
        {
            perge;
        }
        puncta  += gradus;
        udae    += p->terra->aqua[k] != ZEPHYRUM;
        si (gradus != II || genera[ZEPHYRUM] != genera[I])
        {
            bivium[k]  = v->biviorum++;
            extrema    += gradus;
        }
    }
    per (k = ZEPHYRUM; k < finium; k++)
    {
        s32 q = p->nodi[k];

        si (   q != NULLUS && bivium[q] == NULLUS && (p->iuncta[q]
            | p->pedestres[q]) != ZEPHYRUM)
        {
            bivium[q]  = v->biviorum++;
            extrema    += II;
        }
    }
    v->bivia = (OrbisBivium*)piscina_conari_allocare(p->piscina,
        (memoriae_index)(v->biviorum + I) * magnitudo(OrbisBivium));
    v->viae = (OrbisVia*)piscina_conari_allocare(p->piscina,
        (memoriae_index)(extrema / II + I) * magnitudo(OrbisVia));
    v->puncta = (OrbisViaePunctum*)piscina_conari_allocare(p->piscina,
        (memoriae_index)(puncta / II + extrema + I)
        * magnitudo(OrbisViaePunctum));
    v->transitus = (OrbisTransitus*)piscina_conari_allocare(p->piscina,
        (memoriae_index)(udae + extrema + I)
        * magnitudo(OrbisTransitus));
    si (!v->bivia || !v->viae || !v->puncta || !v->transitus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        si (bivium[k] != NULLUS)
        {
            OrbisBivium* b = &v->bivia[bivium[k]];

            b->x = (p->terra->x0 + k % p->terra->latus
                * p->terra->passus) * ORBIS_VIARUM_UNITAS;
            b->z = (p->terra->z0 + k / p->terra->latus
                * p->terra->passus) * ORBIS_VIARUM_UNITAS;
            b->viarum  = ZEPHYRUM;
            b->locus   = NULLUS;
        }
    }
    per (k = finium - I; k >= ZEPHYRUM; k--)
    {
        si (p->nodi[k] != NULLUS && bivium[p->nodi[k]] != NULLUS)
        {
            v->bivia[bivium[p->nodi[k]]].locus = k;
        }
    }
    per (k = ZEPHYRUM; k < p->punctorum; k++)
    {
        si (bivium[k] == NULLUS)
        {
            perge;
        }
        per (d = ZEPHYRUM; d < DIRECTIONES_UNAE; d++)
        {
            OrbisVia* w;
                 s32  a    = k;
                 s32  e    = d;
                 s32  uda  = ZEPHYRUM;      /* aqua in qua iter nunc est */

            si (   ((s32)(p->iuncta[k] | p->pedestres[k]) >> d & I)
                == ZEPHYRUM || ((s32)visa[k] >> d & I) != ZEPHYRUM)
            {
                perge;
            }
            w           = &v->viae[v->viarum++];
            w->primum   = v->punctorum;
            w->numerus  = ZEPHYRUM;
            w->genus    = _genus_nexus(p, k, d, maximus, &w->usus);
            w->caput    = bivium[k];
            per (;;)
            {
                OrbisViaePunctum* q     = &v->puncta[v->punctorum++];
                             s32  aqua  = p->terra->aqua[a];
                             s32  f;

                q->x = (p->terra->x0 + a % p->terra->latus
                    * p->terra->passus) * ORBIS_VIARUM_UNITAS;
                q->z = (p->terra->z0 + a / p->terra->latus
                    * p->terra->passus) * ORBIS_VIARUM_UNITAS;
                w->numerus++;
                si (aqua > ZEPHYRUM)
                {
                    OrbisTransitus* t;

                    si (uda == ZEPHYRUM)
                    {
                        t            = &v->transitus[v->transituum++];
                        t->x         = q->x;
                        t->z         = q->z;
                        t->latitudo  = ZEPHYRUM;
                        t->usus      = w->usus;
                    }
                    alioquin
                    {
                        t = &v->transitus[v->transituum - I];
                    }
                    t->latitudo  = aqua > t->latitudo ? aqua
                        : t->latitudo;
                    t->genus     = t->latitudo
                        <= p->mores->vadum_latissimum
                        * ORBIS_VIARUM_UNITAS ? ORBIS_TRANSITUS_VADUM
                        : ORBIS_TRANSITUS_PONS;
                }
                uda = aqua;
                si (a != k || w->numerus > I)
                {
                    si (bivium[a] != NULLUS)
                    {
                        frange;
                    }
                    /* directio altera */
                    per (f = ZEPHYRUM; f < DIRECTIONES_UNAE; f++)
                    {
                        si (   f != (e ^ IV) && ((s32)(p->iuncta[a]
                            | p->pedestres[a]) >> f & I) != ZEPHYRUM)
                        {
                            frange;
                        }
                    }
                    e = f;
                }
                visa[a]  = (i8)(visa[a] | I << e);
                a        += GRADUS_Z[e] * p->terra->latus + GRADUS_X[e];
                visa[a]  = (i8)(visa[a] | I << (e ^ IV));
            }
            w->finis = bivium[a];
            v->bivia[w->caput].viarum++;
            v->bivia[w->finis].viarum++;
            _lenire(p, &v->puncta[w->primum], w->numerus);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Publica
 * ================================================== */

OrbisViarumMores
orbis_viarum_mores_ordinarii (
    vacuum)
{
    OrbisViarumMores m;

    m.clivus_viae         = 140;
    m.clivus_semitae      = 320;
    m.latus_arduum        = 450;
    m.rupes               = 1000;
    m.rupis_labor         = XXX;
    m.vetus_pars          = 400;
    m.vetus_iumentis      = 700;
    m.introitus_labor     = C;
    m.flexus_labor        = XXX;
    m.vadum_latissimum    = VI;
    m.vadi_labor          = XXV;
    m.pontis_labor        = CXX;
    m.pontis_unitas       = VIII;
    m.circuitus           = 1700;
    m.circuitus_iumentis  = 1500;
    m.semita_longissima   = 1500;
    m.pondus_viae         = XX;
    m.usus_viae           = 1;
    m.usus_stratae        = 350;
    redde m;
}

interior b32
_argumenta_valent (
    constans OrbisViarumTerra* t,
    constans OrbisViarumMores* m,
    constans OrbisViarumFinis* fines,
                          s32  finium)
{
    redde t && m && fines && finium > ZEPHYRUM
        && finium <= ORBIS_VIARUM_FINES && t->altitudo && t->aqua
        && t->passus > ZEPHYRUM && t->latus >= II
        && t->latus <= ORBIS_VIARUM_LATUS_MAXIMUM
        && m->clivus_viae > ZEPHYRUM && m->clivus_semitae > ZEPHYRUM
        && m->latus_arduum > ZEPHYRUM;
}

OrbisViae*
orbis_vias_computare (
                      Piscina* piscina,
    constans OrbisViarumTerra* terra,
    constans OrbisViarumMores* mores,
    constans OrbisViarumFinis* fines,
                          s32  finium)
{
         OrbisViae* v;
              Opus* p;
        Distantiae* e;
    memoriae_index  n;
               s32  k;
               s32  j;

    si (   !piscina || !_argumenta_valent(terra, mores, fines, finium))
    {
        redde NIHIL;
    }
    n = (memoriae_index)terra->latus * (memoriae_index)terra->latus;
    v = (OrbisViae*)piscina_conari_allocare(piscina,
        magnitudo(OrbisViae));
    p = (Opus*)piscina_conari_allocare(piscina, magnitudo(Opus));
    e = (Distantiae*)piscina_conari_allocare(piscina,
        magnitudo(Distantiae));
    si (!v || !p || !e)
    {
        redde NIHIL;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina    = piscina;
    p->terra      = terra;
    p->mores      = mores;
    p->vetus      = mores->vetus_pars;
    p->punctorum  = (s32)n;
    p->additus    = (s32*)piscina_conari_allocare(piscina, n * IV);
    p->labor      = (s32*)piscina_conari_allocare(piscina, n * IV);
    p->origo      = (s32*)piscina_conari_allocare(piscina, n * IV);
    p->acervus    = (Exspectans*)piscina_conari_allocare(piscina,
        n * magnitudo(Exspectans));
    p->sedes      = (s32*)piscina_conari_allocare(piscina, n * IV);
    p->iter       = (s32*)piscina_conari_allocare(piscina, n * IV);
    p->unde       = (i8*)piscina_conari_allocare(piscina, n);
    p->iuncta     = (i8*)piscina_conari_allocare(piscina, n);
    p->pedestres  = (i8*)piscina_conari_allocare(piscina, n);
    p->usus       = (s64*)piscina_conari_allocare(piscina, n * IV
        * magnitudo(s64));
    si (   !p->additus || !p->labor || !p->origo || !p->acervus
        || !p->sedes || !p->iter || !p->unde || !p->iuncta
        || !p->pedestres || !p->usus)
    {
        redde NIHIL;
    }
    memset(p->unde, ZEPHYRUM, n);
    memset(p->iuncta, ZEPHYRUM, n);
    memset(p->pedestres, ZEPHYRUM, n);
    memset(p->usus, ZEPHYRUM, n * IV * magnitudo(s64));
    _additos_computare(p);
    _flexus_computare(p);
    _gradus_computare(p);
    per (k = ZEPHYRUM; k < finium; k++)
    {
        p->nodi[k] = _nodum_quaerere(p, fines[k].x, fines[k].z);
        /* finis in eodem puncto: prior solus manet */
        per (j = ZEPHYRUM; j < k; j++)
        {
            si (p->nodi[j] == p->nodi[k])
            {
                p->nodi[k] = NULLUS;
                frange;
            }
        }
    }
    si (!_nexus_eligere(p, FALSUM, fines, finium, e))
    {
        redde NIHIL;
    }
    _usus_computare(p, fines, finium, e);
    _nexus_struere(p);
    p->vetus = 1000;
    si (!_nexus_eligere(p, VERUM, fines, finium, e))
    {
        redde NIHIL;
    }
    _nexus_struere(p);
    p->vetus   = mores->vetus_pars;
    v->nexuum  = p->nexuum;
    (vacuum)_minores_struere(p, FALSUM, fines, finium);
    v->relicti  = _minores_struere(p, VERUM, fines, finium);
    per (k = ZEPHYRUM; k < finium; k++)
    {
        si (   fines[k].pondus > ZEPHYRUM && p->nodi[k] != NULLUS
            && !p->iuncta[p->nodi[k]])
        {
            v->disiuncti++;
        }
    }
    redde _rete_scribere(p, finium, v) ? v : NIHIL;
}
