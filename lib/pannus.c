/* pannus.c - vide pannus.h
 *
 * Gradus: velocitas ex viribus, locus praesumptus, deinde fila, termini,
 * membra locum corrigunt; velocitas ex loco correcto (position based
 * dynamics). Omnia in spatio cuius origo cum figura it: itus ut vis
 * ficta (inertia) et ut aer contrarius redit. */

#include "pannus.h"
#include <math.h>
#include <string.h>

#define GRADUS_PER_SECUNDAM  120.0f
#define GRADUS_MAXIMI        VIII
#define ITERATIONES          IV
#define QUADRUM_MAXIMUM      0.0667f
#define SALTUS_CELERITAS     90.0f    /* supra: translatio subita */
#define ITUS_LENITAS         0.05f    /* secundae */
#define ACCELERATIO_MAXIMA   70.0f
#define AERIS_MAXIMUS        26.0f    /* celeritas quam pannus sentit */
#define CELERITAS_MAXIMA     14.0f    /* puncti contra figuram */
#define MINIMUM              0.000001f
#define COINCIDENTIA         0.0005f

nomen structura {
    i32 a;
    i32 b;
    f32 longitudo;
    f32 pondus_a;       /* pars correctionis; affixum 0 */
    f32 pondus_b;
    f32 compressio;     /* vis si brevius est; extensio semper tota */
} Filum;

structura Pannus {
           PannusForma  forma;
         PannusMembrum  membra[PANNUS_MEMBRA_MAXIMA];
                   i32  solis[PANNUS_MEMBRA_MAXIMA];
          PannusDuctus* ductus;
                   i32  punctorum;
    StereometriaVector* quies;
    StereometriaVector* frontes;     /* normales quietis */
    StereometriaVector* loci;
    StereometriaVector* priores;
    StereometriaVector* velocitates;
    StereometriaVector* normales;
    StereometriaVector* metae;       /* quies nunc, axes mundi */
    StereometriaVector* foras;       /* frontes nunc */
                   f32* profunda;    /* 0 in ordine affixo .. 1 */
    StereometriaVector* pendentia;   /* minus quies; NIHIL: nulla */
    StereometriaVector* frontes_pendentes;     /* minus frontes */
                   f32  suspensum;
                   i32* paria;       /* puncta coincidentia, bina */
                   i32  parium;
                   f32* vagationes;  /* per punctum; NIHIL: ubique I */
                   f32* iacentes;    /* per punctum; NIHIL: ubique 0 */
                   f32* laxitates;   /* per membrum et punctum: spatium
                                      * quod in quiete adest, non ultra
                                      * marginem (negativum: quies ipsa
                                      * intrat) */
                 Filum* fila;
                   i32  filorum;
                   f32  signum;      /* normalium */
                   f32  scala;       /* spatium figurae -> mundus */
                   i32  filorum_maximum;
    StereometriaMatrix  sedes;       /* quadri prioris; origo separata */
    StereometriaMatrix  priora[PANNUS_MEMBRA_MAXIMA];
    StereometriaVector  origo;
    StereometriaVector  itus;        /* velocitas figurae, lenita */
                   b32  cum_solo;
                   f32  solum;       /* altitudo in mundo */
                   f32  solum_prius; /* ab origine quadri prioris */
                   b32  inceptus;
};


/* ==================================================
 * Vectores
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    StereometriaVector v;

    v.x = x;
    v.y = y;
    v.z = z;
    redde v;
}

/* a + b * s */
interior StereometriaVector
_plus (
    StereometriaVector a,
    StereometriaVector b,
                   f32 s)
{
    redde _v(a.x + b.x * s, a.y + b.y * s, a.z + b.z * s);
}

interior f32
_productum (
    StereometriaVector a,
    StereometriaVector b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

interior f32
_longitudo (
    StereometriaVector a)
{
    redde (f32)sqrt((f64)_productum(a, a));
}

interior StereometriaVector
_crux (
    StereometriaVector a,
    StereometriaVector b)
{
    redde _v(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x);
}

/* longitudo non ultra @maxima */
interior StereometriaVector
_cogere (
    StereometriaVector a,
                   f32 maxima)
{
    f32 l = _longitudo(a);

    redde l > maxima ? _plus(_v(0.0f, 0.0f, 0.0f), a, maxima / l) : a;
}

interior StereometriaVector
_directio (
    constans StereometriaMatrix* m,
             StereometriaVector  d)
{
    redde _v(m->e[ZEPHYRUM] * d.x + m->e[IV] * d.y + m->e[VIII] * d.z,
        m->e[I] * d.x + m->e[V] * d.y + m->e[IX] * d.z,
        m->e[II] * d.x + m->e[VI] * d.y + m->e[X] * d.z);
}

interior StereometriaVector
_punctum (
    constans StereometriaMatrix* m,
             StereometriaVector  q)
{
    redde _plus(_directio(m, q), _v(m->e[XII], m->e[XIII], m->e[XIV]),
        1.0f);
}

/* transposita partis rotationis: inversa per scalam quadratam */
interior StereometriaVector
_contra (
    constans StereometriaMatrix* m,
             StereometriaVector  d)
{
    redde _v(m->e[ZEPHYRUM] * d.x + m->e[I] * d.y + m->e[II] * d.z,
        m->e[IV] * d.x + m->e[V] * d.y + m->e[VI] * d.z,
        m->e[VIII] * d.x + m->e[IX] * d.y + m->e[X] * d.z);
}

interior f32
_scala_quadrata (
    constans StereometriaMatrix* m)
{
    redde m->e[IV] * m->e[IV] + m->e[V] * m->e[V] + m->e[VI] * m->e[VI];
}

interior StereometriaMatrix
_miscere (
    constans StereometriaMatrix* a,
    constans StereometriaMatrix* b,
                            f32  u)
{
    StereometriaMatrix m;
                   i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        m.e[k] = a->e[k] + (b->e[k] - a->e[k]) * u;
    }
    redde m;
}


/* ==================================================
 * Membra
 * ================================================== */

/* spatium inter @q (spatium figurae stantis) et superficiem membri;
 * @exitus: directio foras in eodem spatio cum longitudine per unitatem
 * spatii */
interior f32
_spatium (
    constans PannusMembrum* m,
        StereometriaVector  q,
        StereometriaVector  frons,
        StereometriaVector* exitus)
{
    StereometriaVector ab   = _plus(m->b, m->a, -1.0f);
    StereometriaVector a_q  = _plus(q, m->a, -1.0f);
                   f32 l    = _productum(ab, ab);
                   f32 t = l > MINIMUM ? _productum(a_q, ab)
                       / l : 0.0f;
                   f32 r;
                   f32 d;
                   f32 n;

    t    = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    r    = m->radius_a + (m->radius_b - m->radius_a) * t;
    a_q  = _plus(a_q, ab, -t);
    /* ellipsis: x ad radium z reducitur */
    a_q.x    /= m->latus;
    frons.x  /= m->latus;
    d        = _longitudo(a_q);
    n        = _productum(a_q, frons);
    /* punctum trans axem: per frontem suam exit, non retro */
    si (n < 0.0f || d < MINIMUM)
    {
        f32 f     = _productum(frons, frons);
        f32 radix;

        f      = f > MINIMUM ? f : 1.0f;
        n      /= f;
        radix  = n * n + (r * r - d * d) / f;
        si (d >= r || radix <= 0.0f)
        {
            *exitus = _v(0.0f, 0.0f, 0.0f);
            redde d - r;
        }
        *exitus = _v(frons.x * m->latus, frons.y, frons.z);
        redde n - (f32)sqrt((f64)radix);
    }
    *exitus = _v(a_q.x / d * m->latus, a_q.y / d, a_q.z / d);
    redde d - r;
}

/* puncta quae membrum tangit: [@ab, redditum) */
interior i32
_plagas_membri (
    constans Pannus* p,
                i32  membrum,
                i32* ab)
{
    i32 plaga  = p->forma.ordines * p->forma.columnae;
    i32 sola   = p->solis[membrum];

    *ab = sola ? (sola - I) * plaga : ZEPHYRUM;
    redde sola ? sola * plaga : p->punctorum;
}

interior vacuum
_membra_vitare (
                         Pannus* p,
    constans StereometriaMatrix* matrices)
{
    i32 k;
    i32 n;
    i32 finis;

    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        constans PannusMembrum* m = &p->membra[k];
        constans StereometriaMatrix* t = &matrices[k];
        constans f32* laxitas = p->laxitates + k * p->punctorum;
        StereometriaVector medium = _punctum(t, _plus(_plus(_v(0.0f,
            0.0f, 0.0f), m->a, 0.5f), m->b, 0.5f));
        f32 s2  = _scala_quadrata(t);
        f32 r   = m->radius_a > m->radius_b ? m->radius_a : m->radius_b;

        si (s2 < MINIMUM)
        {
            perge;
        }
        r  *= m->latus > 1.0f ? m->latus : 1.0f;
        r  += 0.5f * _longitudo(_plus(m->a, m->b, -1.0f))
            + p->forma.mores.margo;
        r      *= r * s2;
        finis  = _plagas_membri(p, k, &n);
        per (; n < finis; n++)
        {
            constans StereometriaVector* l = &p->loci[n];
                                    f32  dx =
                                        l->x - medium.x;
                                    f32 dy =
                                        l->y - medium.y;
                                    f32 dz =
                                        l->z - medium.z;
                     StereometriaVector d;
                     StereometriaVector q;
                     StereometriaVector exitus;
                                    f32 s;

            /* scalares: cribrum frequentissimum (vide worklog) */
            si (   dx * dx + dy * dy + dz * dz > r || p->profunda[n]
                <= 0.0f)
            {
                perge;
            }
            q = _contra(t, _plus(p->loci[n], _v(t->e[XII], t->e[XIII],
                t->e[XIV]), -1.0f));
            q = _v(q.x / s2, q.y / s2, q.z / s2);
            d = _contra(t, p->foras[n]);
            s = _spatium(m, q, d, &exitus) - laxitas[n];
            si (s < 0.0f)
            {
                p->loci[n] = _plus(p->loci[n], _directio(t, exitus),
                    -s);
            }
        }
    }
}


/* ==================================================
 * Structura
 * ================================================== */

PannusMores
pannus_mores_ordinarii (vacuum)
{
    PannusMores m;

    m.rigor     = 60.0f;
    m.mora      = 5.0f;
    m.gravitas  = 14.0f;
    m.inertia   = 0.45f;
    m.aer       = 1.6f;
    m.vagatio   = 0.36f;
    m.recessus  = 0.16f;
    m.margo     = 0.03f;
    redde m;
}

interior vacuum
_filum_addere (
    Pannus* p,
       i32  a,
       i32  b,
       f32  compressio)
{
    Filum* f   = &p->fila[p->filorum];
      f32  wa  = p->profunda[a] > 0.0f ? 1.0f : 0.0f;
      f32  wb  = p->profunda[b] > 0.0f ? 1.0f : 0.0f;

    si (wa + wb <= 0.0f || p->filorum >= p->filorum_maximum)
    {
        redde;
    }
    f->a           = a;
    f->b           = b;
    f->longitudo   = _longitudo(_plus(p->quies[a], p->quies[b], -1.0f));
    f->pondus_a    = wa / (wa + wb);
    f->pondus_b    = wb / (wa + wb);
    f->compressio  = compressio;
    p->filorum++;
}

interior vacuum
_fila_nectere (
    Pannus* p)
{
    i32 ordines   = p->forma.ordines;
    i32 columnae  = p->forma.columnae;
    i32 plaga     = ordines * columnae;
    i32 g;
    i32 o;
    i32 k;

    per (g = ZEPHYRUM; g < p->forma.plagae; g++)
    {
        per (o = ZEPHYRUM; o < ordines; o++)
        {
            per (k = ZEPHYRUM; k < columnae; k++)
            {
                i32 n = g * plaga + o * columnae + k;

                si (o + I < ordines)
                {
                    _filum_addere(p, n, n + columnae, 0.6f);
                }
                si (k + I < columnae)
                {
                    _filum_addere(p, n, n + I, 0.6f);
                }
                si (o + I < ordines && k + I < columnae)
                {
                    _filum_addere(p, n, n + columnae + I, 0.25f);
                    _filum_addere(p, n + I, n + columnae, 0.25f);
                }
                /* flexio: pannus crassus plicas parvas non facit */
                si (o + II < ordines)
                {
                    _filum_addere(p, n, n + columnae * II, 0.2f);
                }
                si (k + II < columnae)
                {
                    _filum_addere(p, n, n + II, 0.2f);
                }
                alioquin si (p->forma.tubi)
                {
                    /* ultima in prima iacet: trans commissuram ad
                     * secundam, ipsa ad primam */
                    _filum_addere(p, n, n - k + (k + I < columnae ? I
                        : ZEPHYRUM), k + I < columnae ? 0.2f : 1.0f);
                }
            }
        }
    }
    per (g = ZEPHYRUM; p->forma.sutura > 0.0f && g < p->punctorum; g++)
    {
        per (k = (g / plaga + I) * plaga; k < p->punctorum; k++)
        {
            si (_longitudo(_plus(p->quies[g], p->quies[k], -1.0f))
                < p->forma.sutura)
            {
                _filum_addere(p, g, k, 1.0f);
            }
        }
    }
}

/* normales ex vicinis; ordo et columna per plagam */
interior vacuum
_normales_ponere (
                constans Pannus* p,
    constans StereometriaVector* loci,
             StereometriaVector* normales)
{
    i32 ordines   = p->forma.ordines;
    i32 columnae  = p->forma.columnae;
    i32 n         = ZEPHYRUM;
    i32 g;
    i32 o;
    i32 k;

    per (g = ZEPHYRUM; g < p->forma.plagae; g++)
    {
        per (o = ZEPHYRUM; o < ordines; o++)
        {
            i32 supra = o ? columnae : ZEPHYRUM;
            i32 infra = o + I < ordines ? columnae : ZEPHYRUM;

            per (k = ZEPHYRUM; k < columnae; k++, n++)
            {
                i32 ante = k ? I : ZEPHYRUM;
                i32 post = k + I < columnae ? I : ZEPHYRUM;
                i32 alia = p->forma.tubi ? columnae - II : ZEPHYRUM;
                StereometriaVector c = _crux(_plus(loci[post ? n + I
                    : n - alia], loci[ante ? n - I : n + alia], -1.0f),
                    _plus(loci[n + infra],
                        loci[n - supra], -1.0f));
                f32 l = _longitudo(c);

                normales[n] = l > MINIMUM ? _plus(_v(0.0f, 0.0f, 0.0f),
                    c, p->signum / l) : p->foras[n];
            }
        }
    }
}

/* utro normales vertendae sint, ut a medio spectent */
interior vacuum
_frontes_ponere (
    Pannus* p)
{
    f32 summa = 0.0f;
    i32 plaga = p->forma.ordines * p->forma.columnae;
    i32 n;

    p->signum = 1.0f;
    memset(p->foras, ZEPHYRUM, (memoriae_index)p->punctorum
        * magnitudo(StereometriaVector));
    _normales_ponere(p, p->quies, p->frontes);
    per (n = ZEPHYRUM; n < p->punctorum; n++)
    {
        StereometriaVector d = _plus(p->quies[n], p->forma.media
            ? p->forma.media[n / plaga] : p->forma.medium, -1.0f);

        d.y    = 0.0f;
        summa  += _productum(d, p->frontes[n]);
    }
    si (summa < 0.0f)
    {
        p->signum = -1.0f;
        _normales_ponere(p, p->quies, p->frontes);
    }
}

interior vacuum
_laxitates_ponere (
    Pannus* p)
{
    i32 k;
    i32 n;

    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        per (n = ZEPHYRUM; n < p->punctorum; n++)
        {
            StereometriaVector exitus;
                           f32 s = _spatium(&p->membra[k], p->quies[n],
                               p->frontes[n], &exitus);

            p->laxitates[k * p->punctorum + n] = s
                < p->forma.mores.margo ? s : p->forma.mores.margo;
        }
    }
}

interior StereometriaVector*
_vectores (
    Piscina* piscina,
        i32  numerus)
{
    redde (StereometriaVector*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)numerus * magnitudo(StereometriaVector), VIII);
}

interior b32
_ductus_sumere (
                  Pannus* p,
                 Piscina* piscina,
    constans PannusForma* forma)
{
    i32 numerus = forma->plagae * forma->ordines;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   forma->ductus[k].a > forma->membrorum
            || forma->ductus[k].b > forma->membrorum)
        {
            redde FALSUM;
        }
    }
    p->ductus = (PannusDuctus*)piscina_conari_allocare_ordinatum(
        piscina, (memoriae_index)numerus * magnitudo(PannusDuctus),
        VIII);
    p->forma.ductus = NIHIL;
    si (p->ductus)
    {
        memcpy(p->ductus, forma->ductus, (memoriae_index)numerus
            * magnitudo(PannusDuctus));
    }
    redde p->ductus != NIHIL;
}

/* puncta plagarum diversarum quae in quiete coincidunt */
interior b32
_paria_quaerere (
     Pannus* p,
    Piscina* piscina)
{
    i32 plaga = p->forma.ordines * p->forma.columnae;
    i32 a;
    i32 b;

    si (!p->forma.consuta)
    {
        redde VERUM;
    }
    /* columna ultima cum prima alterius: unum par per punctum orae */
    p->paria = (i32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)(p->punctorum * II) * magnitudo(i32), VIII);
    per (a = ZEPHYRUM; p->paria && a < p->punctorum; a++)
    {
        per (b = (a / plaga + I) * plaga; b < p->punctorum; b++)
        {
            si (   p->parium < p->punctorum
                && _longitudo(_plus(p->quies[a], p->quies[b], -1.0f))
                    < COINCIDENTIA)
            {
                p->paria[p->parium * II]      = a;
                p->paria[p->parium * II + I]  = b;
                p->parium++;
            }
        }
    }
    redde p->paria != NIHIL;
}

interior vacuum
_paria_iungere (
         constans Pannus* p,
      StereometriaVector* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->parium; k++)
    {
        StereometriaVector* a = &v[p->paria[k * II]];
        StereometriaVector* b = &v[p->paria[k * II + I]];

        *a = _plus(_plus(_v(0.0f, 0.0f, 0.0f), *a, 0.5f), *b, 0.5f);
        *b = *a;
    }
}

/* quies altera: differentiae servantur; post _frontes_ponere */
interior b32
_pendentia_sumere (
                          Pannus* p,
                         Piscina* piscina,
     constans StereometriaVector* dati)
{
    i32 n;

    si (!dati)
    {
        redde VERUM;
    }
    p->pendentia          = _vectores(piscina, p->punctorum);
    p->frontes_pendentes  = _vectores(piscina, p->punctorum);
    si (!p->pendentia || !p->frontes_pendentes)
    {
        redde FALSUM;
    }
    _normales_ponere(p, dati, p->frontes_pendentes);
    per (n = ZEPHYRUM; n < p->punctorum; n++)
    {
        p->pendentia[n] = _plus(dati[n], p->quies[n], -1.0f);
        p->frontes_pendentes[n] = _plus(p->frontes_pendentes[n],
            p->frontes[n], -1.0f);
    }
    redde VERUM;
}

/* numeros per plagam (aut plagam et ordinem) in puncta dispergere */
interior b32
_dispergere (
     constans Pannus*  p,
             Piscina*  piscina,
        constans f32*  dati,
                 i32   per_plagam,
                 f32** exitus)
{
    i32 plaga = p->forma.ordines * p->forma.columnae;
    i32 n;

    si (!dati)
    {
        redde VERUM;
    }
    *exitus = (f32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)p->punctorum * magnitudo(f32), VIII);
    per (n = ZEPHYRUM; *exitus && n < p->punctorum; n++)
    {
        (*exitus)[n] = dati[n / plaga * per_plagam + (per_plagam > I
            ? n % plaga / p->forma.columnae : ZEPHYRUM)];
    }
    redde *exitus != NIHIL;
}

Pannus*
pannus_creare (
                 Piscina* piscina,
    constans PannusForma* forma)
{
    Pannus* p;
       i32  n;
       i32  numerus;
       i32  sutilia;

    si (   !piscina || !forma || !forma->puncta || !forma->plagae
        || forma->ordines < II || forma->columnae < II
        || forma->membrorum > PANNUS_MEMBRA_MAXIMA
        || (forma->membrorum && !forma->membra))
    {
        redde NIHIL;
    }
    per (n = ZEPHYRUM; n < forma->membrorum; n++)
    {
        si (   forma->membra[n].latus <= 0.0f
            || (forma->solis && forma->solis[n] > forma->plagae))
        {
            redde NIHIL;
        }
    }
    p = (Pannus*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(Pannus), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->forma         = *forma;
    p->forma.puncta  = NIHIL;
    p->forma.membra  = NIHIL;
    p->forma.solis   = NIHIL;
    p->scala         = 1.0f;
    numerus          = forma->plagae * forma->ordines * forma->columnae;
    p->punctorum     = numerus;
    /* VI per punctum in plaga; suturae: columna contra columnam */
    sutilia         = forma->plagae > I ? numerus * IV : ZEPHYRUM;
    p->quies        = _vectores(piscina, numerus);
    p->frontes      = _vectores(piscina, numerus);
    p->loci         = _vectores(piscina, numerus);
    p->priores      = _vectores(piscina, numerus);
    p->velocitates  = _vectores(piscina, numerus);
    p->normales     = _vectores(piscina, numerus);
    p->metae        = _vectores(piscina, numerus);
    p->foras        = _vectores(piscina, numerus);
    p->profunda      = (f32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)numerus * magnitudo(f32), VIII);
    p->laxitates     = (f32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)numerus * (forma->membrorum + I)
            * magnitudo(f32), VIII);
    p->filorum_maximum = numerus * VI + sutilia;
    p->fila          =
        (Filum*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)p->filorum_maximum * magnitudo(Filum), VIII);
    si (   !p->quies || !p->frontes || !p->loci || !p->priores
        || !p->velocitates || !p->normales || !p->metae || !p->foras
        || !p->profunda || !p->laxitates || !p->fila)
    {
        redde NIHIL;
    }
    si (forma->ductus && !_ductus_sumere(p, piscina, forma))
    {
        redde NIHIL;
    }
    si (   !_dispergere(p, piscina, forma->vagationes, I,
            &p->vagationes)
        || !_dispergere(p, piscina, forma->iacentes, forma->ordines,
            &p->iacentes))
    {
        redde NIHIL;
    }
    p->forma.vagationes  = NIHIL;
    p->forma.iacentes    = NIHIL;
    memcpy(p->quies, forma->puncta, (memoriae_index)numerus
        * magnitudo(StereometriaVector));
    per (n = ZEPHYRUM; n < forma->membrorum; n++)
    {
        p->membra[n]  = forma->membra[n];
        p->solis[n]   = forma->solis ? forma->solis[n] : ZEPHYRUM;
    }
    per (n = ZEPHYRUM; n < numerus; n++)
    {
        p->profunda[n] = (f32)(n / forma->columnae % forma->ordines)
            / (f32)(forma->ordines - I);
    }
    _frontes_ponere(p);
    si (   !_pendentia_sumere(p, piscina, forma->pendentia)
        || !_paria_quaerere(p, piscina))
    {
        redde NIHIL;
    }
    p->forma.media      = NIHIL;
    p->forma.pendentia  = NIHIL;
    _laxitates_ponere(p);
    _fila_nectere(p);
    memcpy(p->loci, p->quies, (memoriae_index)numerus
        * magnitudo(StereometriaVector));
    memcpy(p->normales, p->frontes, (memoriae_index)numerus
        * magnitudo(StereometriaVector));
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* matrix media inter ossa duo, ordini cui medium quiescens @q est:
 * mixtura linearis anulum genu flexo contraheret, hic latus manet */
interior StereometriaMatrix
_ductum_miscere (
    constans StereometriaMatrix* a,
    constans StereometriaMatrix* b,
                            f32  u,
             StereometriaVector  q)
{
    StereometriaMatrix m = _miscere(a, b, u);
    StereometriaVector c = _punctum(&m, q);
    StereometriaVector x = _v(m.e[ZEPHYRUM], m.e[I], m.e[II]);
    StereometriaVector y = _v(m.e[IV], m.e[V], m.e[VI]);
    StereometriaVector z;
                   f32 s = (f32)sqrt((f64)_scala_quadrata(a));
                   f32 l = _longitudo(y);

    si (u <= 0.0f || u >= 1.0f || l < MINIMUM)
    {
        redde m;
    }
    y = _plus(_v(0.0f, 0.0f, 0.0f), y, 1.0f / l);
    x = _plus(x, y, -_productum(x, y));
    l = _longitudo(x);
    si (l < MINIMUM)
    {
        redde m;
    }
    x              = _plus(_v(0.0f, 0.0f, 0.0f), x, 1.0f / l);
    z              = _crux(x, y);
    m.e[ZEPHYRUM]  = x.x * s;
    m.e[I]         = x.y * s;
    m.e[II]        = x.z * s;
    m.e[IV]        = y.x * s;
    m.e[V]         = y.y * s;
    m.e[VI]        = y.z * s;
    m.e[VIII]      = z.x * s;
    m.e[IX]        = z.y * s;
    m.e[X]         = z.z * s;
    c              = _plus(c, _punctum(&m, q), -1.0f);
    m.e[XII]       += c.x;
    m.e[XIII]      += c.y;
    m.e[XIV]       += c.z;
    redde m;
}

interior vacuum
_metas_ponere (
                         Pannus* p,
    constans StereometriaMatrix* sedes,
    constans StereometriaMatrix* membra)
{
    i32 k;
    f32 s = (f32)sqrt((f64)_scala_quadrata(sedes));
    i32 n;

    p->scala  = s;
    s         = s > MINIMUM ? 1.0f / s : 0.0f;
    per (n = ZEPHYRUM; p->ductus && n < p->punctorum; n++)
    {
        constans PannusDuctus* d = &p->ductus[n / p->forma.columnae];
           StereometriaMatrix  m;
           StereometriaVector  medium;

        si (n % p->forma.columnae)
        {
            perge;
        }
        medium = _v(0.0f, 0.0f, 0.0f);
        per (k = n; k < n + p->forma.columnae; k++)
        {
            medium = _plus(medium, p->quies[k], 1.0f
                / (f32)p->forma.columnae);
        }
        m = _ductum_miscere(d->a < p->forma.membrorum ? &membra[d->a]
            : sedes, d->b < p->forma.membrorum ? &membra[d->b] : sedes,
            d->pondus, medium);
        per (k = n; k < n + p->forma.columnae; k++)
        {
            p->metae[k]  = _punctum(&m, p->quies[k]);
            p->foras[k]  = _plus(_v(0.0f, 0.0f, 0.0f), _directio(&m,
                p->frontes[k]), s);
        }
    }
    per (n = ZEPHYRUM; !p->ductus && n < p->punctorum; n++)
    {
        StereometriaVector q = p->quies[n];
        StereometriaVector d = p->frontes[n];

        si (p->pendentia && p->suspensum > 0.0f)
        {
            q = _plus(q, p->pendentia[n], p->suspensum);
            d = _plus(d, p->frontes_pendentes[n], p->suspensum);
        }
        p->metae[n]  = _punctum(sedes, q);
        p->foras[n]  = _plus(_v(0.0f, 0.0f, 0.0f), _directio(sedes, d),
            s);
    }
}

interior vacuum
_in_quiete_ponere (
                         Pannus* p,
             StereometriaMatrix  sedes,
    constans StereometriaMatrix* membra)
{
    i32 k;

    p->origo       = _v(sedes.e[XII], sedes.e[XIII], sedes.e[XIV]);
    sedes.e[XII]   = 0.0f;
    sedes.e[XIII]  = 0.0f;
    sedes.e[XIV]   = 0.0f;
    p->sedes       = sedes;
    p->itus        = _v(0.0f, 0.0f, 0.0f);
    p->inceptus    = VERUM;
    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        p->priora[k]          = membra[k];
        p->priora[k].e[XII]   -= p->origo.x;
        p->priora[k].e[XIII]  -= p->origo.y;
        p->priora[k].e[XIV]   -= p->origo.z;
    }
    p->solum_prius = p->solum - p->origo.y;
    _metas_ponere(p, &p->sedes, p->priora);
    memcpy(p->loci, p->metae, (memoriae_index)p->punctorum
        * magnitudo(StereometriaVector));
    memset(p->velocitates, ZEPHYRUM, (memoriae_index)p->punctorum
        * magnitudo(StereometriaVector));
    _membra_vitare(p, p->priora);
    _normales_ponere(p, p->loci, p->normales);
}

interior vacuum
_fila_tendere (
    Pannus* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->filorum; k++)
    {
         constans Filum* f   = &p->fila[k];
     StereometriaVector* a   = &p->loci[f->a];
     StereometriaVector* b   = &p->loci[f->b];
                    f32  dx  = b->x - a->x;
                    f32  dy  = b->y - a->y;
                    f32  dz  = b->z - a->z;
                    f32  l = (f32)sqrt((f64)(dx * dx + dy * dy + dz
                        * dz));
                    f32 longa = f->longitudo * p->scala;
                    f32 c;
                    f32 s;

        si (l < MINIMUM)
        {
            perge;
        }
        si (p->ductus)
        {
            /* genu flexo frons tubi longior fit quam in quiete */
            f32 meta = _longitudo(_plus(p->metae[f->a], p->metae[f->b],
                -1.0f));

            longa = meta > longa ? meta : longa;
        }
        c     = (l - longa) / l;
        c     *= c < 0.0f ? f->compressio : 1.0f;
        s     = c * f->pondus_a;
        a->x  += dx * s;
        a->y  += dy * s;
        a->z  += dz * s;
        s     = -c * f->pondus_b;
        b->x  += dx * s;
        b->y  += dy * s;
        b->z  += dz * s;
    }
}

/* non ultra vagationem a loco quietis, nec intro ultra recessum */
interior vacuum
_terminos_servare (
    Pannus* p)
{
    i32 n;

    per (n = ZEPHYRUM; n < p->punctorum; n++)
    {
        StereometriaVector d;
                       f32 intro;
                       f32 via = p->vagationes
                           ? p->scala * p->vagationes[n] : p->scala;

        si (p->profunda[n] <= 0.0f)
        {
            p->loci[n] = p->metae[n];
            perge;
        }
        d      = _cogere(_plus(p->loci[n], p->metae[n], -1.0f),
            p->forma.mores.vagatio * via * p->profunda[n]);
        intro  = -_productum(d, p->foras[n]) - p->forma.mores.recessus
            * via * p->profunda[n];
        si (intro > 0.0f)
        {
            d = _plus(d, p->foras[n], intro);
        }
        p->loci[n] = _plus(p->metae[n], d, 1.0f);
    }
}

/* summum quod haeret solum neglegit */
interior vacuum
_solum_servare (
    Pannus* p,
       f32  solum)
{
    i32 n;

    per (n = ZEPHYRUM; p->cum_solo && n < p->punctorum; n++)
    {
        si (p->loci[n].y < solum && p->profunda[n] > 0.0f)
        {
            p->loci[n].y = solum;
        }
    }
}

/* @vis: communis omnibus (itus, aer, pondus versum) */
interior vacuum
_gradum_facere (
                         Pannus* p,
    constans StereometriaMatrix* membra,
             StereometriaVector  vis,
                            f32  solum,
                            f32  h)
{
    constans PannusMores* m         = &p->forma.mores;
                     f32  retentio  = 1.0f / (1.0f + m->mora * h);
                     i32  n;
                     i32  k;

    per (n = ZEPHYRUM; n < p->punctorum; n++)
    {
        StereometriaVector v = p->velocitates[n];

        p->priores[n] = p->loci[n];
        si (p->profunda[n] <= 0.0f)
        {
            p->loci[n] = p->metae[n];
            perge;
        }
        v = _plus(v, vis, h);
        si (p->iacentes)
        {
            v.y -= m->gravitas * p->iacentes[n] * h;
        }
        v = _plus(v, _plus(p->metae[n], p->loci[n], -1.0f), m->rigor
            * (1.0f - 0.75f * p->profunda[n]) * h);
        p->loci[n] = _plus(p->loci[n], v, retentio * h);
    }
    per (k = ZEPHYRUM; k < ITERATIONES; k++)
    {
        _fila_tendere(p);
        _terminos_servare(p);
        _solum_servare(p, solum);
        _membra_vitare(p, membra);
        _paria_iungere(p, p->loci);
    }
    _solum_servare(p, solum);
    per (n = ZEPHYRUM; n < p->punctorum; n++)
    {
        p->velocitates[n] = _cogere(_plus(_v(0.0f, 0.0f, 0.0f),
            _plus(p->loci[n], p->priores[n], -1.0f), 1.0f / h),
            CELERITAS_MAXIMA);
    }
}

vacuum
pannus_gradi (
                         Pannus* p,
             StereometriaMatrix  sedes,
    constans StereometriaMatrix* membra,
             StereometriaVector  ventus,
                            f32  dt)
{
    StereometriaMatrix nova[PANNUS_MEMBRA_MAXIMA];
    StereometriaMatrix haec[PANNUS_MEMBRA_MAXIMA];
    StereometriaVector origo;
    StereometriaVector via;
    StereometriaVector itus;
    StereometriaVector aer;
    StereometriaVector vis;
                   f32 h;
                   f32 solum;
                   f32 u;
                   i32 graduum;
                   i32 g;
                   i32 k;

    si (   !p || (p->forma.membrorum && !membra)
        || (p->inceptus && !(dt > 0.0f)))
    {
        redde;
    }
    origo  = _v(sedes.e[XII], sedes.e[XIII], sedes.e[XIV]);
    via    = _plus(origo, p->origo, -1.0f);
    si (   !p->inceptus
        || !(_longitudo(via) <= SALTUS_CELERITAS * dt + 0.5f))
    {
        _in_quiete_ponere(p, sedes, membra);
        redde;
    }
    /* itus lenitus: quadra inaequalia pannum non quatiunt */
    u     = dt / (dt + ITUS_LENITAS);
    itus  = _plus(p->itus, _plus(_plus(_v(0.0f, 0.0f, 0.0f), via, 1.0f
        / dt), p->itus, -1.0f), u);
    vis   = _plus(_v(0.0f, 0.0f, 0.0f), _cogere(_plus(_v(0.0f, 0.0f,
        0.0f), _plus(itus, p->itus, -1.0f), 1.0f / dt),
        ACCELERATIO_MAXIMA), -p->forma.mores.inertia);
    aer = _cogere(_plus(ventus, itus, -1.0f), AERIS_MAXIMUS);
    vis = _plus(vis, aer, p->forma.mores.aer);
    /* pondus: forma quietis id iam continet, ergo sola declinatio */
    h     = (f32)sqrt((f64)_scala_quadrata(&sedes));
    si (h > MINIMUM)
    {
        vis = _plus(vis, _directio(&sedes, _v(0.0f, 1.0f, 0.0f)),
            p->forma.mores.gravitas / h);
        vis.y -= p->forma.mores.gravitas;
    }
    solum          = p->solum - origo.y;
    p->itus        = itus;
    p->origo       = origo;
    sedes.e[XII]   = 0.0f;
    sedes.e[XIII]  = 0.0f;
    sedes.e[XIV]   = 0.0f;
    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        nova[k]          = membra[k];
        nova[k].e[XII]   -= origo.x;
        nova[k].e[XIII]  -= origo.y;
        nova[k].e[XIV]   -= origo.z;
    }
    dt       = dt > QUADRUM_MAXIMUM ? QUADRUM_MAXIMUM : dt;
    graduum  = (i32)(dt * GRADUS_PER_SECUNDAM + 0.98f);
    graduum  = graduum < I ? I : graduum > GRADUS_MAXIMI ? GRADUS_MAXIMI
        : graduum;
    h        = dt / (f32)graduum;
    per (g = I; g <= graduum; g++)
    {
        StereometriaMatrix s;

        u = (f32)g / (f32)graduum;
        s = _miscere(&p->sedes, &sedes, u);
        per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
        {
            haec[k] = _miscere(&p->priora[k], &nova[k], u);
        }
        _metas_ponere(p, &s, haec);
        _gradum_facere(p, haec, vis, p->solum_prius * (1.0f - u) + solum
            * u, h);
    }
    p->solum_prius  = solum;
    p->sedes        = sedes;
    memcpy(p->priora, nova, magnitudo(StereometriaMatrix)
        * p->forma.membrorum);
    _normales_ponere(p, p->loci, p->normales);
    _paria_iungere(p, p->normales);
}

vacuum
pannus_solum_ponere (
    Pannus* p,
       f32  altitudo)
{
    si (p)
    {
        p->solum     = altitudo;
        p->cum_solo  = VERUM;
    }
}

vacuum
pannus_suspendere (
    Pannus* p,
       f32  quantum)
{
    si (p)
    {
        p->suspensum = quantum < 0.0f ? 0.0f : quantum > 1.0f ? 1.0f
            : quantum;
    }
}

vacuum
pannus_quiescere (
    Pannus* p)
{
    si (p)
    {
        p->inceptus = FALSUM;
    }
}

i32
pannus_punctorum (
    constans Pannus* p)
{
    redde p->punctorum;
}

constans StereometriaVector*
pannus_puncta (
    constans Pannus* p)
{
    redde p->loci;
}

constans StereometriaVector*
pannus_normales (
    constans Pannus* p)
{
    redde p->normales;
}

StereometriaVector
pannus_origo (
    constans Pannus* p)
{
    redde p->origo;
}

f32
pannus_penetratio (
                constans Pannus* p,
    constans StereometriaMatrix* membra)
{
    f32 summa = 0.0f;
    i32 k;
    i32 n;
    i32 finis;

    per (k = ZEPHYRUM; k < p->forma.membrorum; k++)
    {
        StereometriaMatrix t   = membra[k];
                       f32 s2  = _scala_quadrata(&t);

        t.e[XII]   -= p->origo.x;
        t.e[XIII]  -= p->origo.y;
        t.e[XIV]   -= p->origo.z;
        finis      = s2 > MINIMUM ? _plagas_membri(p, k, &n) : ZEPHYRUM;
        per (n = finis ? n : ZEPHYRUM; n < finis; n++)
        {
            StereometriaVector q = _contra(&t, _plus(p->loci[n],
                _v(t.e[XII], t.e[XIII], t.e[XIV]), -1.0f));
            StereometriaVector exitus;
                           f32 laxitas = p->laxitates[k * p->punctorum
                               + n];
                           f32 s;

            q = _v(q.x / s2, q.y / s2, q.z / s2);
            s = _spatium(&p->membra[k], q, _contra(&t, p->foras[n]),
                &exitus);
            s      = (laxitas < 0.0f ? laxitas : 0.0f) - s;
            summa  = p->profunda[n] > 0.0f && s > summa ? s : summa;
        }
    }
    redde summa;
}
