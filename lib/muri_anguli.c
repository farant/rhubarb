/* muri_anguli.c - vide muri_anguli.h */

#include "muri_anguli.h"
#include "muri_pes.h"
#include <math.h>
#include <string.h>

#define TENUE           1e-6
/* corpus ad humum sectum hoc altius super eam manet */
#define CORPUS_MINIMUM  0.02
/* residuum minus hac parte loci lapis non est */
#define PARS_MINIMA     0.35
/* trabs ultra aperturam iacet, si vocans non dicit: pars loci */
#define TRABIS_FULCRUM  0.35
/* cursus hoc sinu minus flexi angulum non faciunt */
#define SINUS_MINIMUS   0.17
/* iunctura iuncturae ordinis inferioris propior quam haec pars loci
 * movetur, tantum */
#define IUNCTURA_PROPE  0.2
#define IUNCTURA_MOTUS  0.27

/* spatium in ordine: lapis certus aut apertura */
nomen structura {
    f64 s0;
    f64 s1;
    b32 vacuum_est;
    b32 trabs;
} Spatium;

/* ordo unus dum dividitur. Limites @s crescunt; lapis i inter limitem i
 * et i + I */
nomen structura {
    Spatium* spatia;
        s32  spatiorum;
        s32  spatiorum_maximum;
        f64* limites;
        s32* genera;        /* lapidis: 0 ordinarius, aliter spatium
                             * + I */
        s32* loci;
        s32  limitum;
        s32  limitum_maximum;
        f64* inferiores;    /* limites ordinis inferioris */
        s32  inferiorum;
} Ordo;

/* ubi cursus duo recti concurrunt; s in via tota, dimidiae longitudines
 * utrimque */
nomen structura {
    f64 s;
    f64 ante;
    f64 post;
} Angulus;


/* ==================================================
 * Spatia
 * ================================================== */

/* differentia minima in via clausa: b - a in (-summa/2, summa/2] */
interior f64
_a_ad (
    constans Murus* m,
               f64  a,
               f64  b)
{
    f64 d = b - a;

    si (m->clausus)
    {
        d -= m->via->summa * floor(d / m->via->summa + 0.5);
    }
    redde d;
}

/* spatium addere, a prioribus sectum; hiatus minimus impletur */
interior b32
_spatium_addere (
    constans Murus* m,
              Ordo* o,
               f64  s0,
               f64  s1,
               b32  vacuum_est,
               b32  trabs)
{
         f64  pars    = m->passus * PARS_MINIMA;
         f64  medium  = (s0 + s1) * 0.5;
     Spatium* q;
         s32  i;

    per (i = ZEPHYRUM; i < o->spatiorum; i++)
    {
        constans Spatium* p = &o->spatia[i];
                     f64  dimidium = (p->s1 - p->s0) * 0.5;
                     f64  d = _a_ad(m, medium, (p->s0 + p->s1) * 0.5);

        si (fabs(d) < dimidium)
        {
            redde VERUM;        /* medium iam tenetur */
        }
        si (d > 0.0 && medium + d - dimidium < s1 + pars)
        {
            s1 = medium + d - dimidium;
        }
        si (d < 0.0 && medium + d + dimidium > s0 - pars)
        {
            s0 = medium + d + dimidium;
        }
    }
    si (s1 - s0 < pars * 0.99)
    {
        redde VERUM;
    }
    si (o->spatiorum >= o->spatiorum_maximum)
    {
        redde FALSUM;
    }
    q              = &o->spatia[o->spatiorum++];
    q->s0          = s0;
    q->s1          = s1;
    q->vacuum_est  = vacuum_est;
    q->trabs       = trabs;
    redde VERUM;
}

/* anguli veri viae; redde: quot */
interior s32
_angulos_quaerere (
    constans Murus* m,
           Angulus* anguli)
{
    constans MuriVia* via      = m->via;
                 s32  numerus  = ZEPHYRUM;
                 s32  i;

    per (i = ZEPHYRUM; i < via->numerus; i++)
    {
        constans MuriSegmentum* g = &via->segmenta[i];
        constans MuriSegmentum* v
            = &via->segmenta[(i + I) % via->numerus];
                           f64 x = g->p_x + g->d_x * g->longitudo;
                           f64 z = g->p_z + g->d_z * g->longitudo;

        si (   (i + I == via->numerus && !m->clausus) || g->arcus
            || v->arcus || g->turris || v->turris || g == v
            || fabs(x - v->p_x) > 1e-4 || fabs(z - v->p_z) > 1e-4
            || fabs(g->d_x * v->d_z - g->d_z * v->d_x) < SINUS_MINIMUS)
        {
            perge;
        }
        anguli[numerus].s     = i + I == via->numerus ? 0.0 : v->s0;
        anguli[numerus].ante  = g->longitudo * 0.5;
        anguli[numerus].post  = v->longitudo * 0.5;
        numerus++;
    }
    redde numerus;
}

interior f64
_minor (
    f64 a,
    f64 b)
{
    redde a < b ? a : b;
}

/* ordo cursus ad s */
interior s32
_cursus_ad (
    constans Murus* m,
               f64  s,
               s32* humus,
               s32* summum)
{
                   s32  k = (s32)(s / m->passus);
    constans MuriLocus* l;

    k = k < ZEPHYRUM ? ZEPHYRUM : (k >= m->loci ? m->loci
        - I : k);
    l        = &m->locus[ZEPHYRUM][k];
    *humus   = l->humus;
    *summum  = l->summum;
    redde l->ordo_cursus;
}

/* apertura una in ordine h: vacuum, latera, trabs */
interior b32
_aperturam_addere (
                     Murus* m,
                      Ordo* o,
                       s32  h,
                       f64  s,
                       f64  dimidia,
                       s32  imum,         /* ordines, inclusi */
                       s32  summum,
                       b32  limen,
    constans MuriAngulares* angulares,
                       b32  latera)       /* solum latera addit */
{
    f64 trabs = angulares->trabs > 0.0 ? angulares->trabs
        : m->passus * TRABIS_FULCRUM;
    f64 longe = h & I ? angulares->brevior : angulares->longior;

    si (limen && !latera && h == summum + I)
    {
        redde _spatium_addere(m, o, s - dimidia - trabs,
            s + dimidia + trabs, FALSUM, VERUM);
    }
    si (h < imum || h > summum)
    {
        redde VERUM;
    }
    si (!latera)
    {
        redde _spatium_addere(m, o, s - dimidia, s + dimidia, VERUM,
            FALSUM);
    }
    redde _spatium_addere(m, o, s - dimidia - longe, s - dimidia,
            FALSUM, FALSUM)
        && _spatium_addere(m, o, s + dimidia, s + dimidia + longe,
            FALSUM, FALSUM);
}

interior b32
_aperturas_addere (
                     Murus* m,
                      Ordo* o,
                       s32  h,
    constans MuriConsilium* consilium,
    constans MuriAngulares* angulares,
                       b32  latera)
{
    constans MuriVia* via = m->via;
                 s32  i;
                 s32  j;

    per (i = ZEPHYRUM; i < via->numerus; i++)
    {
        constans MuriSegmentum* g = &via->segmenta[i];

        si (g->arcus || g->turris)
        {
            perge;
        }
        per (j = ZEPHYRUM; angulares->aperturae
             && j < g->foramina_numerus; j++)
        {
            constans MuriForamen* f = &g->foramina[j];
                             f64  s = g->s0 + f->s;
                             s32  humus;
                             s32  cacumen;
                             s32  imum;
                             s32  summum;

            imum     = _cursus_ad(m, s, &humus, &cacumen);
            summum   = imum + f->summum;
            imum     += f->imum;
            cacumen  -= m->pinnae + II;
            si (!_aperturam_addere(m, o, h, s,
                m->passus * f->loci + f->latitudo,
                imum > humus ? imum : humus,
                summum < cacumen ? summum : cacumen, VERUM, angulares,
                latera))
            {
                redde FALSUM;
            }
        }
        per (j = ZEPHYRUM; j < consilium->arcus_numerus; j++)
        {
            constans MuriArcus* a = &consilium->arcus[j];
                           f64  s;
                           s32  humus;
                           s32  cacumen;
                           s32  cursus;
                           s32  imum;

            si (   a->cursus != g->cursus || a->fultus[ZEPHYRUM]
                || a->fultus[I] || (latera && !angulares->aperturae))
            {
                perge;
            }
            s       = g->s0 + a->s - g->origo;
            cursus  = _cursus_ad(m, s, &humus, &cacumen);
            imum    = cursus + a->imum;
            si (!_aperturam_addere(m, o, h, s, a->latitudo,
                imum > humus ? imum : humus, cursus + a->ortus - I,
                FALSUM, angulares, latera))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Limites et loci
 * ================================================== */

/* s in [origo, origo + summa) */
interior f64
_evolvere (
    constans Murus* m,
               f64  s,
               f64  origo)
{
    dum (m->clausus && s < origo - TENUE)
    {
        s += m->via->summa;
    }
    dum (m->clausus && s >= origo + m->via->summa - TENUE)
    {
        s -= m->via->summa;
    }
    redde s;
}

/* limitem ordine inserere; duplex omittitur */
interior b32
_limitem_inserere (
    Ordo* o,
     f64  s)
{
    s32 i;
    s32 j;

    per (i = ZEPHYRUM; i < o->limitum && o->limites[i] < s - TENUE;
         i++)
    {
    }
    si (i < o->limitum && fabs(o->limites[i] - s) <= TENUE)
    {
        redde VERUM;
    }
    si (o->limitum >= o->limitum_maximum)
    {
        redde FALSUM;
    }
    per (j = o->limitum; j > i; j--)
    {
        o->limites[j] = o->limites[j - I];
    }
    o->limites[i] = s;
    o->limitum++;
    redde VERUM;
}

/* quam longe iunctura ordinis inferioris proxima absit */
interior f64
_ab_inferiore (
    constans Murus* m,
     constans Ordo* o,
               f64  s)
{
    f64 minima = 1e9;
    s32 i;

    per (i = ZEPHYRUM; i < o->inferiorum; i++)
    {
        f64 d = fabs(_a_ad(m, s, o->inferiores[i]));

        minima = d < minima ? d : minima;
    }
    redde minima;
}

/* longene satis a spatiis certis et a limitibus positis? */
interior b32
_liber (
    constans Ordo* o,
              f64  s,
              f64  pars)
{
    s32 i;

    per (i = ZEPHYRUM; i < o->limitum; i++)
    {
        si (fabs(o->limites[i] - s) < pars - TENUE)
        {
            redde FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < o->spatiorum; i++)
    {
        si (s > o->spatia[i].s0 && s < o->spatia[i].s1)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* limites certi, deinde ordinarii qui satis longe absunt */
interior b32
_limites_ponere (
    constans Murus* m,
              Ordo* o,
               s32  h,
               f64* origo)
{
    f64 pars   = m->passus * PARS_MINIMA;
    f64 summa  = m->via->summa;
    s32 i;
    s32 j;
    s32 k;

    o->limitum  = ZEPHYRUM;
    *origo      = 0.0;
    si (m->clausus)
    {
        *origo = 1e9;
        per (i = ZEPHYRUM; i < o->spatiorum; i++)
        {
            f64 s = _evolvere(m, o->spatia[i].s0, 0.0);

            *origo = s < *origo ? s : *origo;
        }
    }
    si (   !_limitem_inserere(o, *origo)
        || !_limitem_inserere(o, *origo + summa))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < o->spatiorum; i++)
    {
        f64 s0 = _evolvere(m, o->spatia[i].s0, *origo);
        f64 s1 = s0 + o->spatia[i].s1 - o->spatia[i].s0;

        s0               = s0 < *origo ? *origo : s0;
        s1               = s1 > *origo + summa ? *origo + summa : s1;
        o->spatia[i].s0  = s0;
        o->spatia[i].s1  = s1;
        si (!_limitem_inserere(o, s0) || !_limitem_inserere(o, s1))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        f64 s = _evolvere(m, ((f64)k + ((h & I) ? 0.5 : 0.0))
            * m->passus, *origo);
        f64 optimus    = s;
        f64 distantia  = -1.0;

        /* suo loco, nisi iunctura super iuncturam veniat */
        per (j = ZEPHYRUM; j < III && distantia < m->passus
             * IUNCTURA_PROPE; j++)
        {
            f64 t = s + (j == ZEPHYRUM ? 0.0 : j == I ? 1.0 : -1.0)
                * m->passus * IUNCTURA_MOTUS;
            f64 d;

            si (   t < *origo + pars - TENUE
                || t > *origo + summa - pars + TENUE
                || !_liber(o, t, pars))
            {
                perge;
            }
            d = _ab_inferiore(m, o, t);
            si (d > distantia)
            {
                distantia  = d;
                optimus    = t;
            }
        }
        si (distantia >= 0.0 && !_limitem_inserere(o, optimus))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_genera_ponere (
    Ordo* o)
{
    s32 i;
    s32 j;

    per (i = ZEPHYRUM; i + I < o->limitum; i++)
    {
        f64 medium = (o->limites[i] + o->limites[i + I]) * 0.5;

        o->genera[i] = ZEPHYRUM;
        per (j = ZEPHYRUM; j < o->spatiorum; j++)
        {
            si (medium > o->spatia[j].s0 && medium < o->spatia[j].s1)
            {
                o->genera[i] = j + I;
            }
        }
    }
}

interior b32
_patet (
    constans Ordo* o,
              s32  i)
{
    redde o->genera[i] > ZEPHYRUM
        && o->spatia[o->genera[i] - I].vacuum_est;
}

/* lapidi cuique locum dare, ordine servato, proxime ad suum. Ubi loci
 * desunt lapis vicino iungitur */
interior b32
_locos_dare (
    constans Murus* m,
              Ordo* o,
               s32  h)
{
    b32 iterum = VERUM;
    s32 i;

    dum (iterum)
    {
        s32 prior    = -M;
        s32 ultimus  = m->loci - I;
        s32 minimus  = ZEPHYRUM;
        b32 primus   = VERUM;

        iterum = FALSUM;
        _genera_ponere(o);
        per (i = ZEPHYRUM; i + I < o->limitum; i++)
        {
            f64 medium = (o->limites[i] + o->limites[i + I]) * 0.5;
            s32 proprius;
            s32 k;

            si (_patet(o, i))
            {
                perge;
            }
            proprius = (s32)floor(medium / m->passus
                - ((h & I) ? 0.5 : 0.0));
            si (m->clausus && primus)
            {
                minimus = proprius;
                ultimus = proprius + m->loci - I;
            }
            proprius  = proprius < minimus ? minimus
                : (proprius > ultimus ? ultimus : proprius);
            k       = proprius - (primus ? ZEPHYRUM : I);
            k       = k < prior + I ? prior + I : k;
            k       = k < minimus ? minimus : k;
            primus  = FALSUM;
            si (k > proprius + I || k > ultimus)
            {
                s32 j;

                /* limes proximus a tergo qui lapides duos separat;
                 * ordinarius ante certum */
                s32 optimus = -I;

                per (j = i; j >= I; j--)
                {
                    si (_patet(o, j) || _patet(o, j - I))
                    {
                        perge;
                    }
                    si (optimus < ZEPHYRUM)
                    {
                        optimus = j;
                    }
                    si (!o->genera[j] || !o->genera[j - I])
                    {
                        optimus = j;
                        frange;
                    }
                    si (i - j > IV)
                    {
                        frange;
                    }
                }
                si (optimus < ZEPHYRUM)
                {
                    redde FALSUM;
                }
                per (j = optimus; j + I < o->limitum; j++)
                {
                    o->limites[j] = o->limites[j + I];
                }
                o->limitum--;
                iterum = VERUM;
                frange;
            }
            o->loci[i]  = k;
            prior       = k;
        }
        si (!iterum)
        {
            s32 posterior = ultimus + I;

            /* a fine: quisque ad locum suum redit */
            per (i = o->limitum - II; i >= ZEPHYRUM; i--)
            {
                f64 medium = (o->limites[i] + o->limites[i + I]) * 0.5;
                s32 k;

                si (_patet(o, i))
                {
                    perge;
                }
                k = (s32)floor(medium / m->passus
                    - ((h & I) ? 0.5 : 0.0));
                k           = k < o->loci[i] ? o->loci[i] : k;
                k           = k >= posterior ? posterior - I : k;
                o->loci[i]  = k;
                posterior   = k;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Ordo in murum
 * ================================================== */

interior vacuum
_ordinem_scribere (
              Murus* m,
      constans Ordo* o,
                s32  h,
                 i8* altera)        /* per locum: aliter quam sine
                                     * angulis */
{
    f64 summa = m->via->summa;
    s32 i;
    s32 k;
    s32 d;

    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        altera[k] = II;     /* sine lapide */
    }
    per (i = ZEPHYRUM; i + I < o->limitum; i++)
    {
        MuriSectio* q;
               f64  s0 = o->limites[i];
               f64  s1 = o->limites[i + I];
               f64  prius;
               f64  posterius;

        si (_patet(o, i))
        {
            perge;
        }
        k = o->loci[i];
        k = ((k % m->loci) + m->loci) % m->loci;
        q = &m->sectiones[h * m->loci + k];
        si (m->clausus && s0 >= summa - TENUE)
        {
            s0 -= summa;
            s1 -= summa;
        }
        s0            = fabs(s0) <= TENUE ? 0.0 : s0;
        prius         = q->s0;
        posterius     = q->s1;
        q->angularis  = o->genera[i] > ZEPHYRUM;
        q->trabs      = q->angularis
            && o->spatia[o->genera[i] - I].trabs;
        altera[k]     = (i8)(q->angularis || fabs(prius - s0) > TENUE
            || fabs(posterius - s1) > TENUE ? I : ZEPHYRUM);
        q->s0 = s0;
        q->s1 = s1;
    }
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        MuriSectio* q = &m->sectiones[h * m->loci + k];

        si (altera[k] == II)
        {
            q->s1 = q->s0;
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                m->status[muri_cellula(m, h, k, d)] = MURI_NULLA;
            }
        }
    }
}

/* mutata est cellula quae aliter iacet aut cuius vicina aliter iacet:
 * pictura et fulcra earum e_x formis quaeruntur */
interior vacuum
_mutata_ponere (
          Murus* m,
    constans i8* altera)
{
    s32 h;
    s32 k;
    s32 a;
    s32 b;

    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            per (a = -I; a <= I; a++)
            {
                per (b = -I; b <= I; b++)
                {
                    s32 u = h + a;
                    s32 v = k + b;

                    si (m->clausus)
                    {
                        v = (v + m->loci) % m->loci;
                    }
                    si (   u >= ZEPHYRUM && u < m->ordines
                        && v >= ZEPHYRUM && v < m->loci
                        && altera[u * m->loci + v])
                    {
                        m->sectiones[h * m->loci + k].mutata = VERUM;
                    }
                }
            }
        }
    }
}

b32
muri_angulos_ponere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriConsilium* consilium,
    constans MuriAngulares* angulares)
{
    Angulus  anguli[MURI_SEGMENTA_MAXIMA];
       Ordo  o;
         i8* altera;
        s32  angulorum;
        s32  capacitas;
        s32  h;
        s32  i;

    si (   !piscina || !m || !m->via || !m->sectiones || !consilium
        || !angulares)
    {
        redde FALSUM;
    }
    si (   angulares->brevior < m->passus * PARS_MINIMA
        || angulares->longior < angulares->brevior
        || angulares->trabs < 0.0)
    {
        redde FALSUM;
    }
    angulorum = _angulos_quaerere(m, anguli);
    capacitas = angulorum + II;
    per (i = ZEPHYRUM; i < m->via->numerus; i++)
    {
        capacitas += III * m->via->segmenta[i].foramina_numerus;
    }
    capacitas            += III * consilium->arcus_numerus;
    o.spatiorum_maximum  = capacitas;
    o.limitum_maximum    = m->loci + II * capacitas + IV;
    o.spatia = (Spatium*)piscina_conari_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(Spatium));
    o.limites = (f64*)piscina_conari_allocare(piscina,
        (memoriae_index)o.limitum_maximum * magnitudo(f64));
    o.genera = (s32*)piscina_conari_allocare(piscina,
        (memoriae_index)o.limitum_maximum * magnitudo(s32));
    o.inferiores = (f64*)piscina_conari_allocare(piscina,
        (memoriae_index)o.limitum_maximum * magnitudo(f64));
    o.inferiorum = ZEPHYRUM;
    o.loci = (s32*)piscina_conari_allocare(piscina,
        (memoriae_index)o.limitum_maximum * magnitudo(s32));
    altera = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)m->ordines * (memoriae_index)m->loci);
    si (   !o.spatia || !o.limites || !o.genera || !o.loci || !altera
        || !o.inferiores)
    {
        redde FALSUM;
    }
    memset(altera, ZEPHYRUM,
        (memoriae_index)m->ordines * (memoriae_index)m->loci);
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        f64 ante = h & I ? angulares->brevior : angulares->longior;
        f64 post = h & I ? angulares->longior : angulares->brevior;
        f64 origo;

        o.spatiorum = ZEPHYRUM;
        si (!_aperturas_addere(m, &o, h, consilium, angulares, FALSUM))
        {
            redde FALSUM;
        }
        per (i = ZEPHYRUM; i < angulorum; i++)
        {
            si (!_spatium_addere(m, &o,
                anguli[i].s - _minor(ante, anguli[i].ante),
                anguli[i].s + _minor(post, anguli[i].post), FALSUM,
                FALSUM))
            {
                redde FALSUM;
            }
        }
        si (   !m->clausus
            && (   !_spatium_addere(m, &o, 0.0, _minor(post,
                       m->via->summa * 0.5), FALSUM, FALSUM)
                || !_spatium_addere(m, &o, m->via->summa - _minor(ante,
                       m->via->summa * 0.5), m->via->summa, FALSUM,
                       FALSUM)))
        {
            redde FALSUM;
        }
        si (!_aperturas_addere(m, &o, h, consilium, angulares, VERUM))
        {
            redde FALSUM;
        }
        si (o.spatiorum == ZEPHYRUM)
        {
            perge;
        }
        si (   !_limites_ponere(m, &o, h, &origo)
            || !_locos_dare(m, &o, h))
        {
            redde FALSUM;
        }
        _ordinem_scribere(m, &o, h, altera + h * m->loci);
        o.inferiorum = o.limitum;
        memcpy(o.inferiores, o.limites,
            (memoriae_index)o.limitum * magnitudo(f64));
    }
    _mutata_ponere(m, altera);
    redde VERUM;
}


/* ==================================================
 * Corpora solida
 * ================================================== */

/* quantum intro linea strati iaceat (muri_statua.c eadem) */
interior f64
_intro (
    constans MuriSegmentum* g,
                       s32  d)
{
    hic_manens constans f64 PARTES[MURI_STRATA + I]
        = { 0.0, 0.2, 0.8, 1.0 };

    redde g->crassitudo * PARTES[d];
}

/* polygonum infra lineam a * s + b * y <= c secare */
interior vacuum
_dimidium_secare (
    MuriPars* p,
         f64  a,
         f64  b,
         f64  c)
{
    MuriPars r;
         s32 i;

    r.vertices = ZEPHYRUM;
    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j   = (i + I) % p->vertices;
        f64 d0  = a * p->s[i] + b * p->y[i] - c;
        f64 d1  = a * p->s[j] + b * p->y[j] - c;

        si (d0 <= 0.0 && r.vertices < MURI_PARS_VERTICES)
        {
            r.s[r.vertices] = p->s[i];
            r.y[r.vertices] = p->y[i];
            r.vertices++;
        }
        si (   ((d0 < 0.0 && d1 > 0.0) || (d0 > 0.0 && d1 < 0.0))
            && r.vertices < MURI_PARS_VERTICES)
        {
            f64 t = d0 / (d0 - d1);

            r.s[r.vertices] = p->s[i] + (p->s[j] - p->s[i]) * t;
            r.y[r.vertices] = p->y[i] + (p->y[j] - p->y[i]) * t;
            r.vertices++;
        }
    }
    p->vertices = r.vertices >= III ? r.vertices : ZEPHYRUM;
    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        p->s[i] = r.s[i];
        p->y[i] = r.y[i];
    }
}

/* cursus vicinus ad angulum verum; FALSUM si nullus. @inclinatio: in
 * hoc cursu, quantum bisectrix per unitatem introrsum versus finem
 * prorsus eat */
interior b32
_linea_media (
             constans Murus* m,
     constans MuriSegmentum* g,
                        b32  ad_finem,
                        f64* inclinatio)
{
          constans MuriVia* via = m->via;
                       s32  j   = (s32)(g - via->segmenta)
                           + (ad_finem ? I : -I);
    constans MuriSegmentum* v;
                       f64  crux;
                       f64  punctum;

    si (j < ZEPHYRUM || j >= via->numerus)
    {
        si (!m->clausus)
        {
            redde FALSUM;
        }
        j = j < ZEPHYRUM ? via->numerus - I : ZEPHYRUM;
    }
    v = &via->segmenta[j];
    si (v == g || g->arcus || v->arcus || g->turris || v->turris)
    {
        redde FALSUM;
    }
    crux     = g->d_x * v->d_z - g->d_z * v->d_x;
    punctum  = g->d_x * v->d_x + g->d_z * v->d_z;
    si (fabs(crux) < SINUS_MINIMUS)
    {
        redde FALSUM;
    }
    /* linea q introrsum: normae (-d_z, d_x) utriusque. Ad finem:
     * t = q * (punctum - I) / crux; ad initium contra */
    *inclinatio = (punctum - 1.0) / crux;
    redde VERUM;
}

/* humus in puncto plani:  secundum cursum,  introrsum */
interior f64
_humus_in (
            constans Murus* m,
    constans MuriSegmentum* g,
                       s32  stratum,
                       f64  s,
                       f64  q)
{
    f64 q0  = _intro(g, stratum);
    f64 q1  = _intro(g, stratum + I);
    f64 a   = muri_humus(m, stratum, g->s0 + s);
    f64 b   = muri_humus(m, stratum + I, g->s0 + s);

    redde a + (b - a) * (q - q0) / (q1 - q0);
}

interior vacuum
_columnam_scribere (
    constans MuriSegmentum* g,
                       f64  s,
                       f64  q,
                       f64  imum,
                       f64  summum,
               MuriSolidum* exitus)
{
    f64 x;
    f64 z;
    f64 n_x;
    f64 n_z;
    s32 j;

    /* rectus etiam ultra fines suos (bisectrix) */
    si (g->arcus)
    {
        muri_in_via(g, s, &x, &z, &n_x, &n_z);
    }
    alioquin
    {
        x    = g->p_x + g->d_x * s;
        z    = g->p_z + g->d_z * s;
        n_x  = -g->d_z;
        n_z  = g->d_x;
    }
    per (j = ZEPHYRUM; j < II && exitus->puncta < MURI_SOLIDI_PUNCTA;
         j++)
    {
        s32 n = exitus->puncta++;

        exitus->x[n] = x + n_x * q;
        exitus->z[n] = z + n_z * q;
        exitus->y[n] = j ? summum : imum;
    }
}

/* capsa super polygonum  (s, introrsum).  >= 0: imum tantum
 * super humum manet, et pars quae tota sub humo est abscinditur */
interior b32
_capsam_scribere (
            constans Murus* m,
    constans MuriSegmentum* g,
         constans MuriPars* p,
                       s32  stratum,
                       f64  imum,
                       f64  summum,
                       f64  super,
               MuriSolidum* exitus)
{
    b32 patet = FALSUM;
    s32 i;

    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j = (i + I) % p->vertices;
        f64 a = imum;
        f64 b = imum;
        f64 d0;
        f64 d1;

        si (super >= 0.0)
        {
            f64 u = _humus_in(m, g, stratum, p->s[i], p->y[i]) + super;
            f64 v = _humus_in(m, g, stratum, p->s[j], p->y[j]) + super;

            a = u > a ? u : a;
            b = v > b ? v : b;
        }
        d0 = summum - CORPUS_MINIMUM - a;
        d1 = summum - CORPUS_MINIMUM - b;
        si (d0 >= 0.0)
        {
            patet = VERUM;
            _columnam_scribere(g, p->s[i], p->y[i], a, summum, exitus);
        }
        si ((d0 > 0.0 && d1 < 0.0) || (d0 < 0.0 && d1 > 0.0))
        {
            f64 t = d0 / (d0 - d1);

            _columnam_scribere(g, p->s[i] + (p->s[j] - p->s[i]) * t,
                p->y[i] + (p->y[j] - p->y[i]) * t,
                summum - CORPUS_MINIMUM, summum, exitus);
        }
    }
    redde patet;
}

b32
muri_partis_solidum (
       constans Murus* m,
    constans MuriPars* pars,
                  s32  stratum,
                  f64  contractio,
          MuriSolidum* exitus)
{
    constans MuriSegmentum* g;
                  MuriPars  forma;
                  MuriPars  minor;
                       f64  medium  = 0.0;
                       f64  y0      = 1e9;
                       f64  y1      = -1e9;
                       f64  q0;
                       f64  q1;
                       f64  t0 = 1e9;
                       f64  t1 = -1e9;
                       f64  k0 = 0.0;
                       f64  k1 = 0.0;
                       b32  a0;
                       b32  a1;
                       b32  rectum    = VERUM;
                       b32  ad_humum  = FALSUM;
                       s32  i;
                       s32  j;

    si (   !m || !m->via || !pars || !exitus || stratum < ZEPHYRUM
        || stratum >= MURI_STRATA || pars->vertices < III)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < pars->vertices; i++)
    {
        f64 s = pars->s[i];
        f64 y = pars->y[i];

        medium  += s / (f64)pars->vertices;
        t0      = s < t0 ? s : t0;
        t1      = s > t1 ? s : t1;
        y0      = y < y0 ? y : y0;
        y1      = y > y1 ? y : y1;
    }
    per (i = ZEPHYRUM; i < pars->vertices; i++)
    {
        rectum = rectum
            && (fabs(pars->s[i] - t0) < TENUE
                || fabs(pars->s[i] - t1) < TENUE)
            && (fabs(pars->y[i] - y0) < TENUE
                || fabs(pars->y[i] - y1) < TENUE);
    }
    g = &m->via->segmenta[m->via->numerus - I];
    per (i = ZEPHYRUM; i < m->via->numerus; i++)
    {
        si (medium < m->via->segmenta[i].s1)
        {
            g = &m->via->segmenta[i];
            frange;
        }
    }
    si (m->humi)
    {
        /* in clivo: capsa cuius imum humum sequitur */
        ad_humum = rectum;
        per (i = ZEPHYRUM; i < pars->vertices; i++)
        {
            ad_humum = ad_humum || pars->latera[i] == MURI_LATUS_HUMI;
        }
        rectum = rectum || ad_humum;
    }
    q0              = _intro(g, stratum);
    q1              = _intro(g, stratum + I);
    a0              = rectum && _linea_media(m, g, FALSUM, &k0);
    a1              = rectum && _linea_media(m, g, VERUM, &k1);
    exitus->puncta  = ZEPHYRUM;
    si (a0 || a1 || ad_humum)
    {
        f64 l      = g->longitudo;
        f64 ultra  = g->crassitudo * 8.0;

        t0 -= g->s0;
        t1 -= g->s0;
        si (a0 && t0 < TENUE)
        {
            t0 = -ultra;
        }
        si (a1 && t1 > l - TENUE)
        {
            t1 = l + ultra;
        }
        /* a supra visum: s secundum murum, y introrsum */
        memset(&forma, ZEPHYRUM, magnitudo(forma));
        forma.vertices     = IV;
        forma.s[ZEPHYRUM]  = forma.s[III] = t0;
        forma.s[I]         = forma.s[II] = t1;
        forma.y[ZEPHYRUM]  = forma.y[I] = q0;
        forma.y[II]        = forma.y[III] = q1;
        si (a0)
        {
            _dimidium_secare(&forma, -1.0, k0, 0.0);
        }
        si (a1)
        {
            _dimidium_secare(&forma, 1.0, -k1, l);
        }
        si (   forma.vertices < III
            || !muri_partem_contrahere(&forma, contractio, &minor)
            || y1 - y0 <= II * contractio)
        {
            redde FALSUM;
        }
        redde _capsam_scribere(m, g, &minor, stratum, y0 + contractio,
            y1 - contractio, ad_humum ? contractio : -1.0, exitus);
    }
    si (   !muri_partem_contrahere(pars, contractio, &minor)
        || q1 - q0 <= II * contractio)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < minor.vertices; i++)
    {
        f64 x;
        f64 z;
        f64 n_x;
        f64 n_z;

        muri_in_via(g, minor.s[i] - g->s0, &x, &z, &n_x, &n_z);
        per (j = ZEPHYRUM; j < II; j++)
        {
            s32 n = exitus->puncta++;
            f64 q = j ? q1 - contractio : q0 + contractio;

            exitus->x[n] = x + n_x * q;
            exitus->z[n] = z + n_z * q;
            exitus->y[n] = minor.y[i];
        }
    }
    redde VERUM;
}
