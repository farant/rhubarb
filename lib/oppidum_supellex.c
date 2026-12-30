/* oppidum_supellex.c - vide oppidum_supellex.h */
#include "oppidum_supellex.h"
#include "fixus.h"
#include <string.h>

#define U                 OPPIDUM_UNITAS
#define RERUM_MAXIMUM     512
#define LONGINQUUM        (1000 * U)
#define LIMES_CORPORIS    XXIX         /* radius ambulantis */
#define PASSUS_PARIETIS   (U * III / II)
#define RIVUS_RERUM       101u
#define RIVUS_LINTEORUM   103u
#define RIVUS_ARBORUM     107u

nomen structura {
        constans Oppidum* o;
    constans OppidumRete* r;
         OppidumSupellex* s;
} Opus;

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

interior s32
_longitudo (
    s32 d_x,
    s32 d_z)
{
    redde (s32)fixus_radix((i64)((s64)d_x * d_x + (s64)d_z * d_z));
}

/* fortuita 0 .. summa - I */
interior s32
_sors (
    i32 semen,
    i32 rivus,
    i32 index,
    s32 summa)
{
    redde (s32)((s64)fixus_fortuitum(index, rivus, semen) * summa
        / FIXUS_UNUM);
}

/* finis segmenti quod medium vestigii rei tenet */
interior vacuum
_axem_legere (
    constans OppidumRes* e,
                    s32* x,
                    s32* z)
{
    s32 l = _maior(ZEPHYRUM, e->semi - e->radius);

    x[ZEPHYRUM]  = e->x + e->d_z * l / OPPIDUM_RETIS_DIRECTIO;
    z[ZEPHYRUM]  = e->z - e->d_x * l / OPPIDUM_RETIS_DIRECTIO;
    x[I]         = e->x - e->d_z * l / OPPIDUM_RETIS_DIRECTIO;
    z[I]         = e->z + e->d_x * l / OPPIDUM_RETIS_DIRECTIO;
}

interior b32
_stat (
    constans OppidumRes* e)
{
    redde e->genus != OPPIDUM_RES_LINTEA && e->genus
        != OPPIDUM_RES_HEDERA;
}

s32
oppidum_supellex_obstat (
    constans OppidumSupellex* s,
                         s32  x,
                         s32  z)
{
    s32 optima = LONGINQUUM;
    s32 k;

    per (k = ZEPHYRUM; s && k < s->rerum; k++)
    {
        constans OppidumRes* e = &s->res[k];
        s32 p[II];
        s32 q[II];

        si (   !_stat(e) || _absolutum(e->x - x) > VIII * U
            || _absolutum(e->z - z) > VIII * U)
        {
            perge;
        }
        _axem_legere(e, p, q);
        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z, p[ZEPHYRUM], q[ZEPHYRUM], p[I], q[I]) - e->radius));
    }
    redde optima;
}

/* distantia minima inter rem et segmentum ambulatum */
interior s32
_ad_segmentum (
    constans OppidumRes* e,
                    s32  x0,
                    s32  z0,
                    s32  x1,
                    s32  z1)
{
    s32 margo = e->semi + III * U;
    s32 x[II];
    s32 z[II];
    s32 d;

    si (   _maior(x0, x1) < e->x - margo || _minor(x0, x1) > e->x
        + margo || _maior(z0, z1) < e->z - margo || _minor(z0, z1)
            > e->z + margo)
    {
        redde LONGINQUUM;
    }
    _axem_legere(e, x, z);
    d = oppidum_a_segmento(x[ZEPHYRUM], z[ZEPHYRUM], x0, z0, x1, z1);
    d = _minor(d, oppidum_a_segmento(x[I], z[I], x0, z0, x1, z1));
    d = _minor(d, oppidum_a_segmento(x0, z0, x[ZEPHYRUM], z[ZEPHYRUM],
        x[I], z[I]));
    d = _minor(d, oppidum_a_segmento(x1, z1, x[ZEPHYRUM], z[ZEPHYRUM],
        x[I], z[I]));
    redde d - e->radius;
}

/* an res nullam viam, ianuam, stationem angustet */
interior b32
_viis_cedit (
    constans OppidumRete* r,
     constans OppidumRes* e)
{
    s32 k;

    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        constans OppidumRetisIter* i = &r->itinera[k];
        constans OppidumRetisPunctum* a = &r->puncta[i->a];
        constans OppidumRetisPunctum* b = &r->puncta[i->b];
        /* scalae et portae totae liberae manent */
        s32 libera = i->genus == OPPIDUM_ITER_SCALAE || i->genus
            == OPPIDUM_ITER_PORTA ? _maior(OPPIDUM_VIA_LIBERA,
            i->latitudo / II) : OPPIDUM_VIA_LIBERA;

        si (_ad_segmentum(e, a->x, a->z, b->x, b->z) < libera)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < r->ianuarum; k++)
    {
        constans OppidumRetisIanua* i = &r->ianuae[k];
        constans OppidumRetisPunctum* a;

        si (i->punctum < ZEPHYRUM)
        {
            perge;
        }
        a = &r->puncta[i->punctum];
        si (   _ad_segmentum(e, i->x, i->z, a->x, a->z) < LIMES_CORPORIS
            || _ad_segmentum(e, i->x, i->z, i->x + i->d_x * U
                   / OPPIDUM_RETIS_DIRECTIO, i->z + i->d_z * U
                   / OPPIDUM_RETIS_DIRECTIO) < i->latitudo / II + VI)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < r->stationum; k++)
    {
        constans OppidumRetisStatio* i = &r->stationes[k];
        constans OppidumRetisPunctum* a = &r->puncta[i->punctum];

        si (   _ad_segmentum(e, i->x, i->z, i->x, i->z) < i->radius
            || _ad_segmentum(e, i->x, i->z, a->x, a->z)
                   < LIMES_CORPORIS)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_addere (
                   Opus* p,
    constans OppidumRes* e)
{
    si (p->s->rerum < RERUM_MAXIMUM)
    {
        p->s->res[p->s->rerum++] = *e;
    }
}

/* rem quae stat ponere, si locus vacat */
interior b32
_ponere (
                   Opus* p,
    constans OppidumRes* e)
{
    s32 x[II];
    s32 z[II];
    s32 k;

    _axem_legere(e, x, z);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 q_x = k == II ? e->x : x[k];
        s32 q_z = k == II ? e->z : z[k];

        si (   oppidum_obstaculum(p->o, q_x, q_z) < e->radius
            || oppidum_supellex_obstat(p->s, q_x, q_z) < e->radius + IV
            || oppidum_in_scalis(p->o, q_x, q_z, e->radius))
        {
            redde FALSUM;
        }
    }
    si (!_viis_cedit(p->r, e))
    {
        redde FALSUM;
    }
    _addere(p, e);
    redde VERUM;
}


/* ==================================================
 * Ad parietes domuum
 * ================================================== */

nomen structura {
    s32 semi;
    s32 radius;
    s32 altitudo;
} Mensura;

hic_manens constans Mensura MENSURAE[IV] = {
    { XVII, XVII, XXXII },      /* olla: 0.27 */
    { LVI, XVI, XXXII },        /* scamnum: 1.75 x 0.5 */
    { L, XVI, LXXV },           /* strues */
    { XL, VIII, 320 }           /* hedera */
};

interior vacuum
_faciem_ornare (
                          Opus* p,
    constans OppidumAedificium* a,
                           b32  superior)
{
    s32 i     = superior ? ZEPHYRUM : III;
    s32 j     = superior ? I : II;
    s32 d_x   = a->x[j] - a->x[i];
    s32 d_z   = a->z[j] - a->z[i];
    s32 l     = _maior(I, _longitudo(d_x, d_z));
    s32 via   = superior ? a->series - I : a->series;
    i32 rivus = RIVUS_RERUM + (superior ? I : ZEPHYRUM);
    b32 ligna = _sors(a->semen, rivus, ZEPHYRUM, C) < XXII;
    b32 sedes = _sors(a->semen, rivus, I, C) < XXVIII;
    b32 hedera = _sors(a->semen, rivus, II, C) < XXIV;
    s32 copia = _sors(a->semen, rivus, III, LXX);
    s32 n     = l / PASSUS_PARIETIS;
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 q = (i32)k * V + X;
        s32 locus = l * (II * k + I) / (II * n) + _sors(a->semen, rivus,
            q, XVI) - VIII;
        OppidumRes e;
        i32 genus;

        si (hedera && k == _sors(a->semen, rivus, IV, n))
        {
            genus = OPPIDUM_RES_HEDERA;
        }
        alioquin si (ligna && k < II)
        {
            genus = OPPIDUM_RES_STRUES;
        }
        alioquin si (sedes)
        {
            genus = OPPIDUM_RES_SCAMNUM;
        }
        alioquin si (_sors(a->semen, rivus, q + I, C) < copia)
        {
            genus = OPPIDUM_RES_OLLA;
        }
        alioquin
        {
            perge;
        }
        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus     = genus;
        e.semi      = MENSURAE[genus].semi;
        e.radius    = MENSURAE[genus].radius;
        e.altitudo  = MENSURAE[genus].altitudo;
        e.semen     = a->semen + q * XXXI + rivus;
        si (genus == OPPIDUM_RES_OLLA)
        {
            e.radius  -= _sors(e.semen, rivus, V, VI);
            e.semi     = e.radius;
        }
        si (locus < e.semi + IV || locus > l - e.semi - IV)
        {
            perge;
        }
        e.d_x = (s32)((s64)(superior ? d_z : -d_z)
            * OPPIDUM_RETIS_DIRECTIO / l);
        e.d_z = (s32)((s64)(superior ? -d_x : d_x)
            * OPPIDUM_RETIS_DIRECTIO / l);
        e.x   = a->x[i] + (s32)((s64)d_x * locus / l) + e.d_x
            * (e.radius + III) / OPPIDUM_RETIS_DIRECTIO;
        e.z   = a->z[i] + (s32)((s64)d_z * locus / l) + e.d_z
            * (e.radius + III) / OPPIDUM_RETIS_DIRECTIO;
        si (a->series < ZEPHYRUM)
        {
            e.y = oppidum_solum(p->o, e.x, e.z);
        }
        alioquin si (!oppidum_viam_legere(p->o, via, e.x, e.z, &e.y))
        {
            /* paries ad viam non spectat */
            perge;
        }
        si (genus == OPPIDUM_RES_HEDERA)
        {
            /* in pariete: ianuam solam vitat */
            s32 t;
            b32 bene = a->cornix > e.y + e.altitudo / II
                && !oppidum_sub_arcu(p->o, e.x, e.z, U, e.y, e.y + IV
                * U);

            e.altitudo = _minor(e.altitudo + _sors(e.semen, rivus, VI,
                III * U), a->cornix - e.y - U / II);
            per (t = ZEPHYRUM; bene && t < p->r->ianuarum; t++)
            {
                bene = _longitudo(p->r->ianuae[t].x - e.x,
                    p->r->ianuae[t].z - e.z) > e.semi + LXXV;
            }
            si (bene)
            {
                _addere(p, &e);
            }
            perge;
        }
        si (_ponere(p, &e) && genus == OPPIDUM_RES_SCAMNUM)
        {
            sedes = FALSUM;
        }
    }
}


/* ==================================================
 * Lintea, puteus, arbores
 * ================================================== */

/* paries domus a (x, z) recta quaesitus; FALSUM si nullus prope aut
 * humilior */
interior b32
_parietem_petere (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  d_x,
                 s32  d_z,
                 s32  altitudo,
                 s32* exitus_x,
                 s32* exitus_z)
{
    s32 t;

    per (t = U / II; t < IV * U; t += II)
    {
        s32 q_x = x + d_x * t / OPPIDUM_RETIS_DIRECTIO;
        s32 q_z = z + d_z * t / OPPIDUM_RETIS_DIRECTIO;
        s32 k   = oppidum_in_aedificio(o, q_x, q_z);

        si (k >= ZEPHYRUM)
        {
            *exitus_x  = q_x;
            *exitus_z  = q_z;
            redde o->aedificia[k].genus == OPPIDUM_DOMUS
                && o->aedificia[k].cornix > altitudo + U;
        }
    }
    redde FALSUM;
}

interior vacuum
_lintea_ponere (
    Opus* p)
{
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k < p->r->iterum; k++)
    {
        constans OppidumRetisIter* w = &p->r->itinera[k];
        constans OppidumRetisPunctum* a = &p->r->puncta[w->a];
        constans OppidumRetisPunctum* b = &p->r->puncta[w->b];
        s32 l = _maior(I, _longitudo(b->x - a->x, b->z - a->z));
        s32 x = (a->x + b->x) / II;
        s32 z = (a->z + b->z) / II;
        s32 y = (a->y + b->y) / II;
        OppidumRes e;
        b32 bene;

        si (   w->genus != OPPIDUM_ITER_VIA || l < U || w->caput
            || _sors(p->o->praecepta.semen, RIVUS_LINTEORUM, (i32)k, C)
                   > XXXVIII
            || oppidum_sub_arcu(p->o, x, z, II * U, y, y + VI * U))
        {
            perge;
        }
        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus  = OPPIDUM_RES_LINTEA;
        e.semen  = p->o->praecepta.semen * M + (i32)k;
        e.d_x    = (b->x - a->x) * OPPIDUM_RETIS_DIRECTIO / l;
        e.d_z    = (b->z - a->z) * OPPIDUM_RETIS_DIRECTIO / l;
        /* lintea ipsa altiora sunt quam quisquam ambulans */
        e.y      = y + V * U + _sors(e.semen, RIVUS_LINTEORUM, I, U);
        e.finis_y = e.y + _sors(e.semen, RIVUS_LINTEORUM, II, U / II);
        bene = _parietem_petere(p->o, x, z, -e.d_z, e.d_x, e.finis_y,
            &e.x, &e.z) && _parietem_petere(p->o, x, z, e.d_z, -e.d_x,
            e.finis_y, &e.finis_x, &e.finis_z);
        per (i = ZEPHYRUM; bene && i < p->s->rerum; i++)
        {
            bene = p->s->res[i].genus != OPPIDUM_RES_LINTEA
                || _longitudo(p->s->res[i].x - e.x, p->s->res[i].z
                       - e.z) > VII * U;
        }
        si (bene && _longitudo(e.finis_x - e.x, e.finis_z - e.z) > II
            * U)
        {
            _addere(p, &e);
        }
    }
}

/* cupressi: ordo iuxta viam carrariam et semitam, par ad sacellum */
interior vacuum
_arbores_ponere (
    Opus* p)
{
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k < p->o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &p->o->taeniae[k];
        s32 via = ZEPHYRUM;

        si (   t->genus != OPPIDUM_VIA_PORTAE
            && t->genus != OPPIDUM_SEMITA)
        {
            perge;
        }
        per (i = I; i < t->puncta; i++)
        {
            s32 d_x = t->b_x[i] - t->a_x[i];
            s32 d_z = t->b_z[i] - t->a_z[i];
            s32 l   = _maior(I, _longitudo(d_x, d_z));
            s32 latus = (i & I) ? I : -I;
            OppidumRes e;

            via += _longitudo(t->a_x[i] - t->a_x[i - I], t->a_z[i]
                - t->a_z[i - I]);
            si (i < t->strata + II || via < VI * U)
            {
                perge;
            }
            memset(&e, ZEPHYRUM, magnitudo(e));
            e.genus     = OPPIDUM_RES_CUPRESSUS;
            e.semen     = p->o->praecepta.semen * M + (i32)(k * CC + i);
            e.radius    = e.semi = XXVIII;
            e.altitudo  = VI * U + _sors(e.semen, RIVUS_ARBORUM, I, V
                * U);
            e.d_x       = d_x * latus * OPPIDUM_RETIS_DIRECTIO / l;
            e.d_z       = d_z * latus * OPPIDUM_RETIS_DIRECTIO / l;
            e.x         = (t->a_x[i] + t->b_x[i]) / II + e.d_x * (l / II
                + U * III / II) / OPPIDUM_RETIS_DIRECTIO;
            e.z         = (t->a_z[i] + t->b_z[i]) / II + e.d_z * (l / II
                + U * III / II) / OPPIDUM_RETIS_DIRECTIO;
            e.y         = oppidum_solum(p->o, e.x, e.z);
            /* locus aequus, a domibus remotus */
            si (   oppidum_obstaculum(p->o, e.x, e.z) > II * U
                && _absolutum(oppidum_solum(p->o, e.x + U, e.z) - e.y)
                       < U
                && _absolutum(oppidum_solum(p->o, e.x, e.z + U) - e.y)
                       < U
                && _ponere(p, &e))
            {
                via = ZEPHYRUM;
            }
        }
    }
}

OppidumSupellex*
oppidum_supellectilem_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete)
{
    Opus p;
     s32 k;

    si (!piscina || !o || !rete)
    {
        redde NIHIL;
    }
    p.o  = o;
    p.r  = rete;
    p.s  = (OppidumSupellex*)piscina_conari_allocare(piscina,
        magnitudo(*p.s));
    si (!p.s)
    {
        redde NIHIL;
    }
    p.s->rerum  = ZEPHYRUM;
    p.s->res    = (OppidumRes*)piscina_conari_allocare(piscina,
        RERUM_MAXIMUM * magnitudo(OppidumRes));
    si (!p.s->res)
    {
        redde NIHIL;
    }
    si (o->area.adest)
    {
        OppidumRes e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus     = OPPIDUM_RES_PUTEUS;
        e.d_z       = OPPIDUM_RETIS_DIRECTIO;
        e.semi      = e.radius = OPPIDUM_PUTEI_RADIUS;
        e.altitudo  = U;
        e.y         = o->area.y;
        e.semen     = o->praecepta.semen;
        oppidum_puteum_locare(o, &e.x, &e.z);
        _addere(&p, &e);
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (o->aedificia[k].genus == OPPIDUM_DOMUS)
        {
            _faciem_ornare(&p, &o->aedificia[k], FALSUM);
            _faciem_ornare(&p, &o->aedificia[k], VERUM);
        }
    }
    _lintea_ponere(&p);
    _arbores_ponere(&p);
    redde p.s;
}

s32
oppidum_supellectilem_iudicare (
        constans OppidumRete* rete,
    constans OppidumSupellex* s)
{
    s32 vitia = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; rete && s && k < s->rerum; k++)
    {
        si (_stat(&s->res[k]) && !_viis_cedit(rete, &s->res[k]))
        {
            vitia++;
        }
    }
    redde vitia;
}
