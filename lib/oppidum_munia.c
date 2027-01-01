/* oppidum_munia.c - vide oppidum_munia.h */
#include "oppidum_munia.h"
#include "fixus.h"
#include <string.h>

#define U              OPPIDUM_UNITAS
#define LONGINQUUM     (1000 * U)
#define VIA_LIBERA     LXXVII      /* semilatitudo: duo praetereunt */
#define PLUTEI_SEMI          23      /* 0.35 */
#define CHORTES              IV
#define CHORTIS_LONGITUDO    640
#define CHORTIS_PROFUNDITAS  512
#define CHORTIS_CLIVUS       320     /* soli a via, maxime */
#define CHORTIS_MARGO        640     /* ubi solum in clivum redit */
#define CHORTIS_TRITUM       (FIXUS_UNUM / VIII)
#define CHORTIS_A_VIIS       (III * U) /* ab aliena via */
#define PASSUS_FACIEI  XVI
#define SUB_ARCU       (U * XIX / V)
#define PARIETES       IV          /* sedes liberae: directiones */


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

interior s32
_longitudo (
    s32 d_x,
    s32 d_z)
{
    redde (s32)fixus_radix((i64)((s64)d_x * d_x + (s64)d_z * d_z));
}

/* distantia a via media proxima eiusdem fere altitudinis */
interior s32
_a_viis (
    constans OppidumRete* r,
                     s32  x,
                     s32  y,
                     s32  z)
{
    s32 optima = LONGINQUUM;
    s32 k;

    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        constans OppidumRetisPunctum* a = &r->puncta[r->itinera[k].a];
        constans OppidumRetisPunctum* b = &r->puncta[r->itinera[k].b];

        si (_minor(_absolutum(a->y - y), _absolutum(b->y - y)) < II * U)
        {
            optima = _minor(optima, oppidum_a_segmento(x, z, a->x, a->z,
                b->x, b->z));
        }
    }
    redde optima;
}

interior s32
_punctum_proximum (
    constans OppidumRete* r,
                     s32  x,
                     s32  y,
                     s32  z)
{
    s32 minima   = X * U;
    s32 optimum  = -I;
    s32 k;

    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        s32 d = _longitudo(r->puncta[k].x - x, r->puncta[k].z - z);

        si (d < minima && _absolutum(r->puncta[k].y - y) < II * U)
        {
            minima   = d;
            optimum  = k;
        }
    }
    redde optimum;
}


/* ==================================================
 * Sedes
 * ================================================== */

interior vacuum
_distantias_implere (
        constans Oppidum* o,
    constans OppidumRete* r,
              MuniaSedes* s,
                     s32  x,
                     s32  z)
{
    s32 p_x;
    s32 p_z;
    s32 k;

    per (k = ZEPHYRUM; k < MUNIA_DISTANTIARUM; k++)
    {
        s->distantiae[k] = LONGINQUUM;
    }
    si (o->area.adest)
    {
        constans OppidumArea* a = &o->area;

        s->distantiae[MUNIA_AB_AREA] = _longitudo((a->x[ZEPHYRUM]
            + a->x[I] + a->x[II] + a->x[III]) / IV - x,
            (a->z[ZEPHYRUM] + a->z[I] + a->z[II] + a->z[III]) / IV - z);
        oppidum_puteum_locare(o, &p_x, &p_z);
        s->distantiae[MUNIA_AB_AQUA] = _longitudo(p_x - x, p_z - z);
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (a->genus == OPPIDUM_PORTA)
        {
            s->distantiae[MUNIA_A_PORTA] = _minor(
                s->distantiae[MUNIA_A_PORTA], _longitudo(
                (a->x[ZEPHYRUM] + a->x[II]) / II - x, (a->z[ZEPHYRUM]
                + a->z[II]) / II - z));
        }
    }
    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        si (r->puncta[k].numerus > II)
        {
            s->distantiae[MUNIA_A_COMPITO] = _minor(
                s->distantiae[MUNIA_A_COMPITO], _longitudo(
                r->puncta[k].x - x, r->puncta[k].z - z));
        }
    }
}

/* facies inferior domus ut sedes; FALSUM si scalae, arcus, via
 * deficiens aut nulla ianua ibi est */
interior b32
_faciem_legere (
        constans Oppidum* o,
    constans OppidumRete* r,
                     s32  aedificium,
              MuniaSedes* s)
{
    constans OppidumAedificium* a = &o->aedificia[aedificium];
             OppidumIanuaSitus  ianua;
                           s32  d_x = a->x[II] - a->x[III];
                           s32  d_z = a->z[II] - a->z[III];
                           s32  medium;
                           s32  t;

    si (   a->series < ZEPHYRUM
        || !oppidum_ianuam_locare(o, a, FALSUM, &ianua))
    {
        redde FALSUM;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->genus            = MUNIA_SEDES_PARIES;
    s->x                = a->x[III];
    s->z                = a->z[III];
    s->y                = a->limen_inferum;
    s->d_x              = ianua.d_x;
    s->d_z              = ianua.d_z;
    s->longitudo        = _longitudo(d_x, d_z);
    s->altitudo         = a->cornix - a->limen_inferum;
    medium              = _longitudo(ianua.x - s->x, ianua.z - s->z);
    s->ianua[ZEPHYRUM]  = medium - U * III / IV;
    s->ianua[I]         = medium + U * III / IV;
    s->profunditas      = LONGINQUUM;
    per (t = PASSUS_FACIEI / II; t < s->longitudo; t += PASSUS_FACIEI)
    {
        s32 x;
        s32 y;
        s32 z;

        munia_ad_mundum(s, t, XXXII, &x, &z);
        si (   !oppidum_viam_legere(o, a->series, x, z, &y)
            || _absolutum(y - a->limen_inferum) > U
            || oppidum_in_scalis(o, x, z, XXXII)
            || oppidum_sub_arcu(o, x, z, PASSUS_FACIEI, y, y
                + SUB_ARCU))
        {
            redde FALSUM;
        }
    }
    /* via inter gradus illos propior esse potest: spissius, et in
     * angulis ipsis */
    per (t = ZEPHYRUM; t <= s->longitudo; t += VIII)
    {
        s32 x;
        s32 z;

        munia_ad_mundum(s, t, ZEPHYRUM, &x, &z);
        s->profunditas = _minor(s->profunditas, _a_viis(r, x, s->y, z)
            - VIA_LIBERA);
    }
    munia_ad_mundum(s, s->longitudo / II, ZEPHYRUM, &t, &medium);
    _distantias_implere(o, r, s, t, medium);
    redde VERUM;
}


/* an chors ibi stet: solum paene planum, nihil in eo, nemo ibi stans */
interior b32
_chortem_probare (
         constans Oppidum* o,
     constans OppidumRete* r,
      constans MuniaSedes* s,
                      s32  clivus)
{
    s32 t;
    s32 d;
    s32 k;

    per (t = -U; t <= CHORTIS_LONGITUDO + U; t += U)
    {
        per (d = -U; d <= CHORTIS_PROFUNDITAS; d += U)
        {
            s32 x;
            s32 y;
            s32 z;

            munia_ad_mundum(s, t, d, &x, &z);
            si (   x <= (OPPIDUM_SOLI_SINISTRA + II) * U
                || x >= (OPPIDUM_SOLI_SINISTRA + OPPIDUM_SOLI_LATITUDO
                       - III) * U
                || z <= (OPPIDUM_SOLI_SUMMUM + II) * U
                || z >= (OPPIDUM_SOLI_SUMMUM + OPPIDUM_SOLI_LONGITUDO
                       - III) * U
                || oppidum_tritum(o, x, z) >= CHORTIS_TRITUM
                || oppidum_ab_alienis(o, x, z) < CHORTIS_A_VIIS
                || oppidum_obstaculum(o, x, z) < II * U)
            {
                redde FALSUM;
            }
            y = oppidum_solum(o, x, z);
            si (_absolutum(y - s->y) > clivus)
            {
                redde FALSUM;
            }
            per (k = ZEPHYRUM; k < r->stationum; k++)
            {
                si (_longitudo(r->stationes[k].x - x, r->stationes[k].z
                    - z) < r->stationes[k].radius + U / II)
                {
                    redde FALSUM;
                }
            }
        }
    }
    redde VERUM;
}

/* sedes chortium iuxta viam portae inferioris, solo eius altitudinis;
 * planissimae praeferuntur */
interior vacuum
_chortes_legere (
        constans Oppidum* o,
    constans OppidumRete* r,
            OppidumMunia* m)
{
    s32 numerus = ZEPHYRUM;
    s32 k;
    s32 n;
    s32 latus;
    s32 clivus;

    per (clivus = CHORTIS_CLIVUS / II; clivus <= CHORTIS_CLIVUS
         && numerus == ZEPHYRUM; clivus += CHORTIS_CLIVUS / VI) per (k =
                                                                    ZEPHYRUM; k
                                                                        < o->taeniarum; k++)
                                                                {
        constans OppidumTaenia* t = &o->taeniae[k];

        per (n = IV; t->genus == OPPIDUM_VIA_PORTAE && n < t->puncta
             - II; n++)
        {
            per (latus = -I; latus <= I && numerus < CHORTES; latus
                 += II)
            {
                MuniaSedes* s    = &m->sedes[m->sedium];
                       s32  d_x  = latus * (t->a_x[n] - t->b_x[n]);
                       s32  d_z  = latus * (t->a_z[n] - t->b_z[n]);
                       s32  l    = _maior(I, _longitudo(d_x, d_z));
                       s32  x    = latus > ZEPHYRUM ? t->b_x[n]
                           : t->a_x[n];
                       s32 z    = latus > ZEPHYRUM ? t->b_z[n]
                           : t->a_z[n];
                       s32 i;

                memset(s, ZEPHYRUM, magnitudo(*s));
                s->genus        = MUNIA_SEDES_CHORS;
                s->d_x          = d_x * MUNIA_DIRECTIO / l;
                s->d_z          = d_z * MUNIA_DIRECTIO / l;
                s->longitudo    = CHORTIS_LONGITUDO;
                s->profunditas  = CHORTIS_PROFUNDITAS;
                s->altitudo     = LONGINQUUM;
                s->y            = t->y[n];
                per (i = I; i <= V; i++)
                {
                    s32 angulus_x;
                    s32 angulus_z;

                    s->x = x;
                    s->z = z;
                    munia_ad_mundum(s, -CHORTIS_LONGITUDO / II,
                        -CHORTIS_PROFUNDITAS - i * U, &angulus_x,
                        &angulus_z);
                    s->x = angulus_x;
                    s->z = angulus_z;
                    si (_chortem_probare(o, r, s, clivus))
                    {
                        _distantias_implere(o, r, s, x, z);
                        m->aedificia[m->sedium++] = -I;
                        numerus++;
                        frange;
                    }
                }
            }
        }
                                                                }
}


/* ==================================================
 * Partes et stationes
 * ================================================== */

/* partes quae ipsae in solo stant et transitum impediunt */
interior b32
_stat (
    constans MuniaPositura* p)
{
    redde p->genus == MUNIA_PARS_CAPUT_PUTEI || p->genus
        == MUNIA_PARS_ALVEUS || p->genus == MUNIA_PARS_SITULA
        || p->genus == MUNIA_PARS_FURNUS || p->genus == MUNIA_PARS_MENSA
        || p->genus == MUNIA_PARS_LIGNA || p->genus
               == MUNIA_PARS_SACCI || p->genus == MUNIA_PARS_FORNAX
        || p->genus == MUNIA_PARS_INCUS || p->genus == MUNIA_PARS_LACUS
        || p->genus == MUNIA_PARS_CARBONES
        || p->genus == MUNIA_PARS_DOLIA || p->genus
               == MUNIA_PARS_MENSULA
        || p->genus == MUNIA_PARS_META || p->genus
               == MUNIA_PARS_GALLINARIUM || p->genus == MUNIA_PARS_FIMUS
        || p->genus == MUNIA_PARS_CARRUS;
}

/* an pars libere in area stet: viis, muris, colloquentibus cedit */
interior b32
_in_area_vacat (
          constans Oppidum* o,
      constans OppidumRete* r,
       constans MuniaSedes* s,
    constans MuniaPositura* p)
{
    s32 n;
    s32 k;

    per (n = -I; n <= I; n++)
    {
        s32 x;
        s32 z;

        munia_ad_mundum(s, p->t + n * p->semi, p->d, &x, &z);
        si (_a_viis(r, x, s->y, z) < VIA_LIBERA + p->profunditas / II)
        {
            redde FALSUM;
        }
        /* oppidum_obstaculum puteum ipsum numerat: muri ergo solum
         * ultra eum quaeruntur */
        si (   p->genus != MUNIA_PARS_CAPUT_PUTEI
            && oppidum_obstaculum(o, x, z) < II && oppidum_in_aedificio(
                   o, x, z) >= ZEPHYRUM)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < r->stationum; k++)
        {
            constans OppidumRetisStatio* e = &r->stationes[k];

            si (   e->genus != OPPIDUM_STATIO_PUTEUS
                && _longitudo(e->x - x, e->z - z) < e->radius
                       + p->profunditas / II)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* directio qua plurimae partes putei stant */
interior vacuum
_aream_legere (
        constans Oppidum* o,
    constans OppidumRete* r,
     constans MuniaForma* formae,
              MuniaSedes* s)
{
    hic_manens constans s32 DIRECTIONES[PARIETES][II] = {
        { 0, MUNIA_DIRECTIO }, { MUNIA_DIRECTIO, 0 },
        { -MUNIA_DIRECTIO, 0 }, { 0, -MUNIA_DIRECTIO }
    };
    MuniaPositura partes[MUNIA_PARTES_MAXIMAE];
              s32 optima  = ZEPHYRUM;
              s32 summa   = -I;
              s32 k;
              s32 i;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->genus        = MUNIA_SEDES_LIBERA;
    s->y            = o->area.y;
    s->longitudo    = OPPIDUM_PUTEI_RADIUS;
    s->profunditas  = OPPIDUM_PUTEI_RADIUS;
    s->altitudo     = LONGINQUUM;
    oppidum_puteum_locare(o, &s->x, &s->z);
    _distantias_implere(o, r, s, s->x, s->z);
    per (k = ZEPHYRUM; k < PARIETES; k++)
    {
        s32 n;
        s32 bonae = ZEPHYRUM;

        s->d_x = DIRECTIONES[k][ZEPHYRUM];
        s->d_z = DIRECTIONES[k][I];
        n = munia_partes_disponere(MUNIA_PUTEUS, s, formae, ZEPHYRUM,
            partes);
        per (i = ZEPHYRUM; i < n; i++)
        {
            bonae += _in_area_vacat(o, r, s, &partes[i]);
        }
        si (bonae > summa)
        {
            summa   = bonae;
            optima  = k;
        }
    }
    s->d_x = DIRECTIONES[optima][ZEPHYRUM];
    s->d_z = DIRECTIONES[optima][I];
}

interior s32
_altitudo (
         constans Oppidum* o,
    constans OppidumMunia* m,
                      s32  sedes,
                      s32  x,
                      s32  z)
{
    s32 y = m->sedes[sedes].y;

    si (m->aedificia[sedes] >= ZEPHYRUM)
    {
        (vacuum)oppidum_viam_legere(o,
            o->aedificia[m->aedificia[sedes]].series, x, z, &y);
    }
    redde y;
}

/* spatium circa stantem: ab aedificiis et a muris humilibus areae */
interior s32
_vacuum_circa (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 optima = oppidum_obstaculum(o, x, z);
    s32 k;

    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m = &o->muri[k];

        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z, m->x[ZEPHYRUM], m->z[ZEPHYRUM], m->x[I], m->z[I])
                - m->crassitudo / II));
    }
    /* pluteus areae ad vallem (oppidum_statua.c) */
    si (o->area.adest)
    {
        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z, o->area.x[III], o->area.z[III] - PLUTEI_SEMI,
            o->area.x[II], o->area.z[II] - PLUTEI_SEMI)
                - PLUTEI_SEMI));
    }
    redde optima;
}

/* angulus vicinus statione premit: homo secundum parietem paulum cedit,
 * quam minime */
interior vacuum
_a_muro_cedere (
       constans Oppidum* o,
    constans MuniaSedes* s,
            MuniaStatio* q)
{
    s32 finis = s->genus == MUNIA_SEDES_LIBERA ? LXI : XII;
    s32 k;

    per (k = ZEPHYRUM; k <= finis; k++)
    {
        /* in area etiam ante et retro, et longius */
        s32 n        = k <= XII ? k : k - XII;
        s32 gressus  = (n + I) / II * IV * (n & I ? I : -I);
        s32 t        = k <= XII ? gressus : ZEPHYRUM;
        s32 d        = gressus - t;
        s32 x        = q->x + (s->d_z * t + s->d_x * d)
            / MUNIA_DIRECTIO;
        s32 z        = q->z + (s->d_z * d - s->d_x * t)
            / MUNIA_DIRECTIO;

        si (_vacuum_circa(o, x, z) >= OPPIDUM_MUNIA_CORPUS)
        {
            q->x = x;
            q->z = z;
            redde;
        }
    }
}

interior vacuum
_locum_transferre (
        constans Oppidum* o,
    constans OppidumRete* r,
            OppidumMunia* m,
                     s32  locus)
{
             MuniaLocus* l      = &m->munia->loci[locus];
    constans MuniaSedes* s      = &m->sedes[l->sedes];
                    s32  prima  = m->rerum;
                    s32  k;
                    s32  i;

    per (k = ZEPHYRUM; k < l->partium; k++)
    {
        constans MuniaPositura* p = &l->partes[k];
               OppidumMuniaRes* e = &m->res[m->rerum];

        si (   s->genus == MUNIA_SEDES_LIBERA && _stat(p)
            && p->genus != MUNIA_PARS_CAPUT_PUTEI
            && !_in_area_vacat(o, r, s, p))
        {
            perge;
        }
        e->locus     = locus;
        e->positura  = *p;
        e->d_x       = s->d_x;
        e->d_z       = s->d_z;
        munia_ad_mundum(s, p->t, p->d, &e->x, &e->z);
        e->y = _altitudo(o, m, l->sedes, e->x + s->d_x * XVI
            / MUNIA_DIRECTIO, e->z + s->d_z * XVI / MUNIA_DIRECTIO);
        m->rerum++;
    }
    per (k = ZEPHYRUM; k < l->stationum; k++)
    {
        OppidumMuniaStatio* e       = &m->stationes[m->stationum++];
               MuniaStatio* q       = &l->stationes[k];
                       s32  minima  = LONGINQUUM;

        si (q->actio != MUNIA_ACTIO_SEDET)
        {
            _a_muro_cedere(o, &m->sedes[l->sedes], q);
        }
        q->y        = _altitudo(o, m, l->sedes, q->x, q->z);
        e->locus    = locus;
        e->pars     = -I;
        e->radius   = OPPIDUM_MUNIA_CORPUS;
        e->punctum  = _punctum_proximum(r, q->x, q->y, q->z);
        e->statio   = *q;
        per (i = prima; i < m->rerum; i++)
        {
            s32 d = _longitudo(m->res[i].x - q->x, m->res[i].z - q->z);

            si (_stat(&m->res[i].positura) && d < minima)
            {
                minima   = d;
                e->pars  = i;
            }
        }
    }
}


/* ==================================================
 * Publica
 * ================================================== */

OppidumMunia*
oppidum_munia_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
     constans MuniaForma* formae)
{
    OppidumMunia* m;
    MuniaPetitio  p;
             s32  k;

    si (!piscina || !o || !rete || !formae)
    {
        redde NIHIL;
    }
    m = (OppidumMunia*)piscina_conari_allocare(piscina, magnitudo(*m));
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->sedes = (MuniaSedes*)piscina_conari_allocare(piscina,
        (OPPIDUM_AEDIFICIA_MAXIMA + I
            + CHORTES) * magnitudo(MuniaSedes));
    m->aedificia = (s32*)piscina_conari_allocare(piscina,
        (OPPIDUM_AEDIFICIA_MAXIMA + I + CHORTES) * magnitudo(s32));
    m->res = (OppidumMuniaRes*)piscina_conari_allocare(piscina,
        MUNIA_LOCI_MAXIMI * MUNIA_PARTES_MAXIMAE
        * magnitudo(OppidumMuniaRes));
    m->stationes = (OppidumMuniaStatio*)piscina_conari_allocare(piscina,
        MUNIA_LOCI_MAXIMI * MUNIA_STATIONES_MAXIMAE
        * magnitudo(OppidumMuniaStatio));
    si (!m->sedes || !m->aedificia || !m->res || !m->stationes)
    {
        redde NIHIL;
    }
    si (o->area.adest)
    {
        _aream_legere(o, rete, formae, &m->sedes[ZEPHYRUM]);
        m->aedificia[ZEPHYRUM]  = -I;
        m->sedium               = I;
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (_faciem_legere(o, rete, k, &m->sedes[m->sedium]))
        {
            m->aedificia[m->sedium++] = k;
        }
    }
    _chortes_legere(o, rete, m);
    per (k = ZEPHYRUM; k < rete->ianuarum; k++)
    {
        si (   m->domuum < OPPIDUM_MUNIA_DOMUS_MAXIMAE
            && rete->ianuae[k].punctum >= ZEPHYRUM
            && o->aedificia[rete->ianuae[k].aedificium].genus
                   == OPPIDUM_DOMUS)
        {
            m->ianuae[m->domuum++] = k;
        }
    }
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.semen                   = o->praecepta.semen;
    p.sedium                  = m->sedium;
    p.sedes                   = m->sedes;
    p.formae                  = formae;
    p.copia[MUNIA_PUTEUS]     = o->area.adest ? I : ZEPHYRUM;
    p.copia[MUNIA_PISTRINUM]  = I;
    p.copia[MUNIA_FERRARIA]   = I;
    p.copia[MUNIA_TABERNA]    = I;
    p.copia[MUNIA_CHORS]      = I;
    p.domuum                  = m->domuum;
    m->munia                  = munia_struere(piscina, &p);
    si (!m->munia)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < m->munia->locorum; k++)
    {
        _locum_transferre(o, rete, m, k);
    }
    redde m;
}

/* solum chortis planum et calcatum; plantae absunt */
interior vacuum
_chortem_aequare (
                Oppidum* o,
    constans MuniaSedes* s)
{
    s32 i;
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LONGITUDO; k++)
    {
        per (i = ZEPHYRUM; i < OPPIDUM_SOLI_LATITUDO; i++)
        {
            s32 x = (i + OPPIDUM_SOLI_SINISTRA) * U - s->x;
            s32 z = (k + OPPIDUM_SOLI_SUMMUM) * U - s->z;
            s32 t = (x * s->d_z - z * s->d_x) / MUNIA_DIRECTIO;
            s32 d = (x * s->d_x + z * s->d_z) / MUNIA_DIRECTIO;
            s32 a  = _maior(_maior(-t, t - s->longitudo), _maior(-d, d
                - s->profunditas));
            s32 q  = k * OPPIDUM_SOLI_LATITUDO + i;

            si (a >= CHORTIS_MARGO)
            {
                perge;
            }
            si (o->trita[q] < CHORTIS_TRITUM)
            {
                b32 aditus = d > ZEPHYRUM && d <= s->profunditas + V
                    * U && _absolutum(t - s->longitudo / II) <= U * III
                    / II;

                a = _maior(a, ZEPHYRUM);
                o->altitudines[q] = s->y + (o->altitudines[q] - s->y)
                    * a / CHORTIS_MARGO;
                si (a > ZEPHYRUM && a <= U)
                {
                    o->trita[q] = _maior(o->trita[q], FIXUS_UNUM / IV);
                }
                si (a == ZEPHYRUM || aditus)
                {
                    o->trita[q] = FIXUS_UNUM * III / IV;
                    /* neque plantae neque petra (oppidum.c) */
                    o->spatia[q] = _minor(o->spatia[q], -XL * U);
                }
            }
        }
    }
}

vacuum
oppidum_munia_occupare (
                  Oppidum* o,
    constans OppidumMunia* m)
{
    s32 k;

    si (!o || !m)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < m->munia->locorum; k++)
    {
        constans MuniaSedes* s = &m->sedes[m->munia->loci[k].sedes];

        si (s->genus == MUNIA_SEDES_CHORS)
        {
            _chortem_aequare(o, s);
            o->calcatum = VERUM;
        }
        /* officinae ignis per caminum domus suae exit */
        alioquin si (   m->aedificia[m->munia->loci[k].sedes]
                     >= ZEPHYRUM
                     && munia_ignem_habet(m->munia->loci[k].genus))
        {
            o->aedificia[m->aedificia[m->munia->loci[k].sedes]].caminus
                = VERUM;
        }
    }
    o->occupatorum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < m->rerum
         && o->occupatorum < OPPIDUM_OCCUPATORUM_MAXIMUM; k++)
    {
        constans MuniaPositura* p = &m->res[k].positura;
        s32 sedes = m->munia->loci[m->res[k].locus].sedes;
        s32 domus = m->aedificia[sedes];
        OppidumOccupatum* e = &o->occupata[o->occupatorum];

        si (   !_stat(p)
            || (domus < ZEPHYRUM && p->genus != MUNIA_PARS_CAPUT_PUTEI))
        {
            perge;
        }
        memset(e, ZEPHYRUM, magnitudo(*e));
        e->aedificium   = domus;
        e->superior     = FALSUM;
        e->t0           = domus < ZEPHYRUM ? ZEPHYRUM : p->t - p->semi;
        e->t1           = domus < ZEPHYRUM ? ZEPHYRUM : p->t + p->semi;
        e->altitudo     = p->altitudo;
        e->profunditas  = p->profunditas;
        o->occupatorum++;
    }
}

/* spatium a puncto ad vestigium partis (rectangulum obliquum) */
interior s32
_a_parte (
    constans OppidumMuniaRes* e,
                         s32  x,
                         s32  z)
{
    s32 x_i  = x - e->x;
    s32 z_i  = z - e->z;
    s32 t    = (x_i * e->d_z - z_i * e->d_x) / MUNIA_DIRECTIO;
    s32 d    = (x_i * e->d_x + z_i * e->d_z) / MUNIA_DIRECTIO;

    t = (t < ZEPHYRUM ? -t : t) - e->positura.semi;
    d = (d < ZEPHYRUM ? -d : d) - e->positura.profunditas / II;
    redde _longitudo(t > ZEPHYRUM ? t : ZEPHYRUM, d > ZEPHYRUM ? d
        : ZEPHYRUM);
}

s32
oppidum_munia_stationes_liberare (
              OppidumRete* rete,
    constans OppidumMunia* m)
{
    s32 ablatae = ZEPHYRUM;
    s32 k;

    si (!rete || !m)
    {
        redde ZEPHYRUM;
    }
    per (k = rete->stationum - I; k >= ZEPHYRUM; k--)
    {
        constans OppidumRetisStatio* s = &rete->stationes[k];
                                s32  i;
                                s32  j;

        per (i = ZEPHYRUM; i < m->rerum; i++)
        {
            si (   _stat(&m->res[i].positura)
                && _a_parte(&m->res[i], s->x, s->z)
                    < OPPIDUM_MUNIA_CORPUS)
            {
                frange;
            }
        }
        si (i == m->rerum)
        {
            perge;
        }
        per (j = k; j + I < rete->stationum; j++)
        {
            rete->stationes[j] = rete->stationes[j + I];
        }
        rete->stationum--;
        ablatae++;
        per (j = ZEPHYRUM; j < rete->stationum; j++)
        {
            s32* par = &rete->stationes[j].par;

            *par = *par == k ? -I : *par > k ? *par - I : *par;
        }
    }
    redde ablatae;
}

s32
oppidum_munia_iudicare (
         constans Oppidum* o,
     constans OppidumRete* rete,
    constans OppidumMunia* m)
{
    s32 vitia = ZEPHYRUM;
    s32 k;

    si (!o || !rete || !m)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < m->rerum; k++)
    {
        constans OppidumMuniaRes* e = &m->res[k];

        si (!_stat(&e->positura))
        {
            perge;
        }
        vitia += _a_viis(rete, e->x, e->y, e->z) < VIA_LIBERA
            + e->positura.profunditas / II - II;
        vitia += oppidum_in_aedificio(o, e->x, e->z) >= ZEPHYRUM;
        vitia += oppidum_in_scalis(o, e->x, e->z,
            e->positura.profunditas
            / II);
    }
    per (k = ZEPHYRUM; k < m->stationum; k++)
    {
        constans MuniaStatio* e = &m->stationes[k].statio;

        vitia += m->stationes[k].punctum < ZEPHYRUM;
        vitia += e->actio != MUNIA_ACTIO_SEDET && _vacuum_circa(o,
            e->x, e->z) < OPPIDUM_MUNIA_CORPUS - II;
        vitia += oppidum_in_scalis(o, e->x, e->z, OPPIDUM_MUNIA_CORPUS
            / II);
    }
    redde _maior(vitia, ZEPHYRUM);
}
