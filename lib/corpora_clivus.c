/*
 * corpora_clivus.c - solum inaequale (vide corpora_clivus.h)
 *
 * CONUS NORMALIUM: punctum p super costam aut cacumen soli tangit
 * secundum u solum si omnes triangulorum partes ab u recedunt. Hac
 * quaestione una costae cavae et planae cadunt, et nulla alia regula
 * commissuris opus est.
 */

#include "corpora_clivus.h"
#include "corpora_vector_interna.h"

#include <math.h>
#include <string.h>

#define NODI_TESSERAE        (CORPORA_CLIVI_TESSERA + I)
#define GENERA_MAXIMA        256u
#define CANDIDATA_MAXIMA     CXXVIII
#define ELECTA_MAXIMA        XII
/* pars lateris: costa minus eminens plana habetur */
#define EMINENTIA            1.0e-5f
#define LAXITAS_CONI         1.0e-3f
#define LAXITAS_TRIANGULI    1.0e-3f
/* normales tam similes unum tactum faciunt (cosinus) */
#define NORMALIS_EADEM       0.9999f
#define FINITUM              1.0e12f
#define SUMMAE_INITIUM       0x811C9DC5u
#define SUMMAE_FACTOR        0x01000193u
/* vestigia */
#define VESTIGIUM_FACIEI     0x4000u
#define VESTIGIUM_COSTAE     0x10000u
#define VESTIGIUM_CACUMINIS  0x20000u
#define VESTIGIUM_MERSI      0x3FFFu
/* costa soli hoc profundius mersa sine alio tactu errorem indicat */
#define PROFUNDUM_CERTUM     0.005f

nomen structura {
    s32 columna;                       /* tesserae */
    s32 ordo;
    i32 usus;                          /* ZEPHYRUM: vacua */
    f32 imum;
    f32 summum;
    f32 altitudines[NODI_TESSERAE * NODI_TESSERAE];
     i8 genera[CORPORA_CLIVI_TESSERA * CORPORA_CLIVI_TESSERA];
} Tessera;

structura CorporaClivus {
      CorporaClivusFons  fons;
    CorporaClivusTabula  tabula;
                Tessera* tesserae;
                    i32  tesserarum;
                    i32  ultima;
                    i32  tempus;       /* petitiones: vetustas */
                    i32  impletae;
                    i32  summa;        /* tabulae */
                    b32  summata;
};

/* triangulum in mundo; anguli in ordine, normalis sursum */
nomen structura {
    StereometriaVector v[III];
    StereometriaVector n;
} Triangulum;

nomen structura {
    s32 x0;
    s32 z0;
    s32 x1;                            /* incluse */
    s32 z1;
} Cellae;

nomen structura {
               CorporaClivus* clivus;
   constans CorporaSoliMotus* motus;
                         f32  margo;
                         f32  praevisum;   /* metra: situs per motum
                                            * translatus; ZEPHYRUM */
                         i32 numerus;
          CorporaSoliPunctum puncta[CANDIDATA_MAXIMA];
} Collectio;


/* ==================================================
 * TESSERAE
 * ================================================== */

interior s32
_tessera_nodi (
    s32 nodus)
{
    redde nodus >= ZEPHYRUM ? nodus / (s32)CORPORA_CLIVI_TESSERA
        : -((-nodus + (s32)CORPORA_CLIVI_TESSERA - (s32)I)
        / (s32)CORPORA_CLIVI_TESSERA);
}

interior vacuum
_implere (
    CorporaClivus* c,
          Tessera* t,
              s32  columna,
              s32  ordo)
{
    constans CorporaClivusFons* f = &c->fons;
                           s32  x =
                               columna * (s32)CORPORA_CLIVI_TESSERA;
                           s32 z = ordo * (s32)CORPORA_CLIVI_TESSERA;
                           s32 i;
                           s32 j;

    t->columna  = columna;
    t->ordo     = ordo;
    t->imum     = FINITUM;
    t->summum   = -FINITUM;
    per (j = ZEPHYRUM; j < (s32)NODI_TESSERAE; j++)
    {
        per (i = ZEPHYRUM; i < (s32)NODI_TESSERAE; i++)
        {
            f32 h = f->altitudo(f->datum, x + i, z + j);

            /* fons pravus corpora non perdit */
            h = h >= -FINITUM && h <= FINITUM ? h : 0.0f;
            t->altitudines[j * (s32)NODI_TESSERAE + i] = h;
            t->imum = h < t->imum ? h : t->imum;
            t->summum = h > t->summum ? h : t->summum;
        }
    }
    per (j = ZEPHYRUM; j < (s32)CORPORA_CLIVI_TESSERA; j++)
    {
        per (i = ZEPHYRUM; i < (s32)CORPORA_CLIVI_TESSERA; i++)
        {
            t->genera[j * (s32)CORPORA_CLIVI_TESSERA + i] = f->genus
                ? f->genus(f->datum, x + i, z + j) : (i8)ZEPHYRUM;
        }
    }
    c->impletae++;
}

interior constans Tessera*
_tessera (
    CorporaClivus* c,
              s32  columna,
              s32  ordo)
{
    Tessera* t        = &c->tesserae[c->ultima];
        i32  antiqua  = ZEPHYRUM;
        i32  i;

    si (t->usus != ZEPHYRUM && t->columna == columna && t->ordo == ordo)
    {
        redde t;
    }
    c->tempus++;
    si (c->tempus == ZEPHYRUM)
    {
        /* numerus circumiit: vetustas iterum incipit */
        per (i = ZEPHYRUM; i < c->tesserarum; i++)
        {
            c->tesserae[i].usus = c->tesserae[i].usus ? I : ZEPHYRUM;
        }
        c->tempus = II;
    }
    per (i = ZEPHYRUM; i < c->tesserarum; i++)
    {
        t = &c->tesserae[i];
        si (   t->usus != ZEPHYRUM && t->columna == columna
            && t->ordo == ordo)
        {
            t->usus    = c->tempus;
            c->ultima  = i;
            redde t;
        }
        antiqua = t->usus < c->tesserae[antiqua].usus ? i : antiqua;
    }
    t = &c->tesserae[antiqua];
    _implere(c, t, columna, ordo);
    t->usus    = c->tempus;
    c->ultima  = antiqua;
    redde t;
}

/* a (0, 0), b (1, 0), c (1, 1), d (0, 1) */
interior vacuum
_cellam_legere (
    CorporaClivus* c,
              s32  x,
              s32  z,
              f32* h)
{
                 s32  t_x  = _tessera_nodi(x);
                 s32  t_z  = _tessera_nodi(z);
    constans Tessera* t    = _tessera(c, t_x, t_z);
        constans f32* p;

    x            -= t_x * (s32)CORPORA_CLIVI_TESSERA;
    z            -= t_z * (s32)CORPORA_CLIVI_TESSERA;
    p            = &t->altitudines[z * (s32)NODI_TESSERAE + x];
    h[ZEPHYRUM]  = p[ZEPHYRUM];
    h[I]         = p[I];
    h[II]        = p[NODI_TESSERAE + I];
    h[III]       = p[NODI_TESSERAE];
}

interior f32
_nodus (
    CorporaClivus* c,
              s32  x,
              s32  z)
{
    f32 h[IV];

    _cellam_legere(c, x, z, h);
    redde h[ZEPHYRUM];
}

interior b32
_diagonalis (
    constans f32* h)
{
    f32 ac = h[ZEPHYRUM] - h[II];
    f32 bd = h[I] - h[III];

    redde (ac < 0.0f ? -ac : ac) <= (bd < 0.0f ? -bd : bd);
}

interior StereometriaVector
_locus_nodi (
    constans CorporaClivus* c,
                       s32  x,
                       s32  z,
                       f32  h)
{
    redde _vector(c->fons.x + (f32)x * c->fons.latus, h,
        c->fons.z + (f32)z * c->fons.latus);
}

/* clivus per latus cellae; 0 - d ne zerum negativum fiat */
interior StereometriaVector
_normalis_clivi (
    f32 latus,
    f32 dx,
    f32 d_z)
{
    f32 l;

    dx   = 0.0f - dx;
    d_z  = 0.0f - d_z;
    si (dx == 0.0f && d_z == 0.0f)
    {
        redde _vector(0.0f, 1.0f, 0.0f);
    }
    l = 1.0f / (f32)sqrt((f64)(dx * dx + latus * latus + d_z * d_z));
    redde _vector(dx * l, latus * l, d_z * l);
}

/* pars ZEPHYRUM angulum b (u magnum) aut a tenet, I reliqua */
interior vacuum
_triangulum (
    constans CorporaClivus* c,
                       s32  x,
                       s32  z,
              constans f32* h,
                       i32  pars,
                Triangulum* t)
{
    StereometriaVector a = _locus_nodi(c, x, z, h[ZEPHYRUM]);
    StereometriaVector b = _locus_nodi(c, x + (s32)I, z, h[I]);
    StereometriaVector k = _locus_nodi(c, x + (s32)I, z + (s32)I,
        h[II]);
    StereometriaVector d = _locus_nodi(c, x, z + (s32)I, h[III]);
                   f32 l = c->fons.latus;

    si (_diagonalis(h))
    {
        t->v[ZEPHYRUM] = a;
        si (pars == ZEPHYRUM)
        {
            t->v[I]   = b;
            t->v[II]  = k;
            t->n      = _normalis_clivi(l, h[I] - h[ZEPHYRUM],
                h[II] - h[I]);
        }
        alioquin
        {
            t->v[I]   = k;
            t->v[II]  = d;
            t->n      = _normalis_clivi(l, h[II] - h[III],
                h[III] - h[ZEPHYRUM]);
        }
        redde;
    }
    si (pars == ZEPHYRUM)
    {
        t->v[ZEPHYRUM]  = a;
        t->v[I]         = b;
        t->v[II]        = d;
        t->n            = _normalis_clivi(l, h[I] - h[ZEPHYRUM],
            h[III] - h[ZEPHYRUM]);
        redde;
    }
    t->v[ZEPHYRUM]  = b;
    t->v[I]         = k;
    t->v[II]        = d;
    t->n            = _normalis_clivi(l, h[II] - h[III], h[II] - h[I]);
}

/* cella tota infra @limen? */
interior b32
_infra (
    constans f32* h,
             f32  limen)
{
    redde h[ZEPHYRUM] < limen && h[I] < limen && h[II] < limen
        && h[III] < limen;
}

/* cella ubi coordinata iacet, intra limites */
interior s32
_cella (
    f32 initium,
    f32 latus,
    f32 v)
{
    f64 q = floor(((f64)v - (f64)initium) / (f64)latus);

    si (!(q > -(f64)CORPORA_CLIVI_NODUS_MAXIMUS))
    {
        redde -(s32)CORPORA_CLIVI_NODUS_MAXIMUS;
    }
    si (!(q < (f64)CORPORA_CLIVI_NODUS_MAXIMUS))
    {
        redde (s32)CORPORA_CLIVI_NODUS_MAXIMUS;
    }
    redde (s32)q;
}

interior Cellae
_cellae (
    constans CorporaClivus* c,
                       f32  x0,
                       f32  z0,
                       f32  x1,
                       f32  z1)
{
    Cellae r;

    r.x0 = _cella(c->fons.x, c->fons.latus, x0);
    r.z0 = _cella(c->fons.z, c->fons.latus, z0);
    r.x1 = _cella(c->fons.x, c->fons.latus, x1);
    r.z1 = _cella(c->fons.z, c->fons.latus, z1);
    redde r;
}

/* triangulum sub (super) puncto */
interior vacuum
_sub_puncto (
         CorporaClivus* c,
                   f32  x,
                   f32  z,
            Triangulum* t)
{
    s32 c_x = _cella(c->fons.x, c->fons.latus, x);
    s32 c_z = _cella(c->fons.z, c->fons.latus, z);
    f32 h[IV];
    f32 u;
    f32 v;
    b32 prima;

    _cellam_legere(c, c_x, c_z, h);
    u = (x - (c->fons.x + (f32)c_x * c->fons.latus))
        / c->fons.latus;
    v = (z - (c->fons.z + (f32)c_z * c->fons.latus))
        / c->fons.latus;
    prima = _diagonalis(h) ? u >= v : u + v <= 1.0f;
    _triangulum(c, c_x, c_z, h, prima ? ZEPHYRUM : I, t);
}


/* ==================================================
 * COLLIGERE
 * ================================================== */

/* @profunditas ad situm praesentem iam refertur */
interior vacuum
_colligere (
             Collectio* c,
    StereometriaVector  locus,
    StereometriaVector  normalis,
                   f32  profunditas,
                   i32  vestigium)
{
    CorporaSoliPunctum* p         = NIHIL;
                   f32  accessus  = 0.0f;
                   i32  i;

    si (c->motus)
    {
        accessus = -_productum(normalis, _addere(c->motus->velocitas,
            _crux(c->motus->angularis, _subtrahere(locus,
            c->motus->centrum)))) * c->motus->tempus;
        accessus = accessus > 0.0f ? accessus : 0.0f;
    }
    si (c->praevisum > 0.0f)
    {
        /* tactus in fine gradus: quantum nunc absit */
        StereometriaVector via = _scalare(c->motus->velocitas,
            c->motus->tempus);

        profunditas  += _productum(normalis, via);
        locus        = _subtrahere(locus, via);
    }
    si (!(profunditas > -(c->margo + accessus)))
    {
        redde;
    }
    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        si (   c->puncta[i].vestigium == vestigium
            && (c->praevisum > 0.0f || _productum(c->puncta[i].normalis,
            normalis) > NORMALIS_EADEM))
        {
            si (   c->praevisum > 0.0f
                || c->puncta[i].profunditas >= profunditas)
            {
                redde;
            }
            p = &c->puncta[i];
            frange;
        }
    }
    si (!p && c->numerus < CANDIDATA_MAXIMA)
    {
        p = &c->puncta[c->numerus++];
    }
    si (!p)
    {
        /* plenum: levissimum cedit */
        p = &c->puncta[ZEPHYRUM];
        per (i = I; i < c->numerus; i++)
        {
            p = c->puncta[i].profunditas < p->profunditas
                ? &c->puncta[i] : p;
        }
        si (p->profunditas >= profunditas)
        {
            redde;
        }
    }
    p->locus        = _secundum(locus, normalis, profunditas * 0.5f);
    p->normalis     = normalis;
    p->profunditas  = profunditas;
    p->celeritas    = 0.0f;
    p->vestigium    = vestigium;
    p->pars         = CORPORA_SOLI_CLIVUS;
    p->genus        = ZEPHYRUM;
}

/* proiectio p in planum trianguli intra triangulum (paulo auctum)? */
interior b32
_in_triangulo (
     constans Triangulum* t,
      StereometriaVector  p,
                     f32  s)
{
    StereometriaVector q = _secundum(p, t->n, -s);
    /* in plano xz: normalis numquam iacet */
    f32 a_x  = t->v[I].x - t->v[ZEPHYRUM].x;
    f32 a_z  = t->v[I].z - t->v[ZEPHYRUM].z;
    f32 b_x  = t->v[II].x - t->v[ZEPHYRUM].x;
    f32 b_z  = t->v[II].z - t->v[ZEPHYRUM].z;
    f32 p_x  = q.x - t->v[ZEPHYRUM].x;
    f32 p_z  = q.z - t->v[ZEPHYRUM].z;
    f32 d    = a_x * b_z - a_z * b_x;
    f32 u    = (p_x * b_z - p_z * b_x) / d;
    f32 v    = (a_x * p_z - a_z * p_x) / d;

    redde u >= -LAXITAS_TRIANGULI && v >= -LAXITAS_TRIANGULI
        && u + v <= 1.0f + LAXITAS_TRIANGULI;
}

/* costa soli: termini, anguli oppositi, normales */
nomen structura {
    StereometriaVector a;
    StereometriaVector b;
    StereometriaVector oppositi[II];
    StereometriaVector n[II];
} Costa;

/* @versus: ZEPHYRUM secundum x, I secundum z, II diagonalis cellae.
 * Redde: FALSUM si costa tota infra @limen, plana aut cava est */
interior b32
_costam_legere (
    CorporaClivus* c,
              s32  x,
              s32  z,
              i32  versus,
              f32  limen,
            Costa* k)
{
    Triangulum prima;
    Triangulum altera;
           f32 h[IV];
           f32 g[IV];
           b32 ac;
           i32 i;

    _cellam_legere(c, x, z, h);
    ac = _diagonalis(h);
    si (versus == II ? (ac ? h[ZEPHYRUM] < limen && h[II] < limen
            : h[I] < limen && h[III] < limen)
        : h[ZEPHYRUM] < limen && h[versus == ZEPHYRUM ? I : III]
            < limen)
    {
        redde FALSUM;
    }
    si (versus == II)
    {
        _triangulum(c, x, z, h, ZEPHYRUM, &prima);
        _triangulum(c, x, z, h, I, &altera);
        k->a                   = ac ? prima.v[ZEPHYRUM] : prima.v[I];
        k->b                   = prima.v[II];
        k->oppositi[ZEPHYRUM]  = ac ? prima.v[I] : prima.v[ZEPHYRUM];
        k->oppositi[I]         = ac ? altera.v[II] : altera.v[I];
    }
    alioquin si (versus == ZEPHYRUM)
    {
        _cellam_legere(c, x, z - (s32)I, g);
        _triangulum(c, x, z, h, ZEPHYRUM, &prima);
        _triangulum(c, x, z - (s32)I, g, I, &altera);
        k->a                   = prima.v[ZEPHYRUM];
        k->b                   = prima.v[I];
        k->oppositi[ZEPHYRUM]  = prima.v[II];
        k->oppositi[I]         = altera.v[ZEPHYRUM];
    }
    alioquin
    {
        _cellam_legere(c, x - (s32)I, z, g);
        _triangulum(c, x, z, h, ac ? I : ZEPHYRUM, &prima);
        _triangulum(c, x - (s32)I, z, g, _diagonalis(g) ? ZEPHYRUM : I,
            &altera);
        k->a                   = prima.v[ZEPHYRUM];
        k->b                   = prima.v[II];
        k->oppositi[ZEPHYRUM]  = prima.v[I];
        k->oppositi[I]         = _diagonalis(g) ? altera.v[ZEPHYRUM]
            : altera.v[II];
    }
    per (i = ZEPHYRUM; i < II; i++)
    {
        k->n[i] = i == ZEPHYRUM ? prima.n : altera.n;
    }
    redde _productum(k->n[ZEPHYRUM], _subtrahere(k->oppositi[I], k->a))
        < -EMINENTIA * c->fons.latus;
}

interior b32
_in_cono_costae (
    constans CorporaClivus* c,
            constans Costa* k,
        StereometriaVector  u)
{
    f32 laxitas = LAXITAS_CONI * c->fons.latus;

    redde _productum(u, _subtrahere(k->oppositi[ZEPHYRUM], k->a))
        <= laxitas && _productum(u, _subtrahere(k->oppositi[I], k->a))
        <= laxitas;
}

nomen structura {
    StereometriaVector locus;
    StereometriaVector vicini[VIII];
                   i32 vicinorum;
} Cacumen;

/* FALSUM si nodus non eminet: planus, cavus, sella */
interior b32
_cacumen_legere (
    CorporaClivus* c,
              s32  x,
              s32  z,
          Cacumen* k)
{
    hic_manens constans s32 CRUX[IV][II] = {
        { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 }
    };
    hic_manens constans s32 ANGULI[IV][II] = {
        { 0, 0 }, { -1, 0 }, { -1, -1 }, { 0, -1 }
    };
    StereometriaVector summa   = _vector(0.0f, 0.0f, 0.0f);
                   b32 eminet  = FALSUM;
                   i32 i;

    k->locus      = _locus_nodi(c, x, z, _nodus(c, x, z));
    k->vicinorum  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < IV; i++)
    {
        s32 n_x = x + CRUX[i][ZEPHYRUM];
        s32 n_z = z + CRUX[i][I];

        k->vicini[k->vicinorum++] = _locus_nodi(c, n_x, n_z,
            _nodus(c, n_x, n_z));
    }
    per (i = ZEPHYRUM; i < IV; i++)
    {
        s32 c_x = x + ANGULI[i][ZEPHYRUM];
        s32 c_z = z + ANGULI[i][I];
        b32 ac;
        f32 h[IV];

        _cellam_legere(c, c_x, c_z, h);
        ac = _diagonalis(h);
        /* diagonalis per hunc nodum transit? */
        si (ac == (i == ZEPHYRUM || i == II))
        {
            i32 longe = i == ZEPHYRUM ? II : i == I ? III
                : i == II ? ZEPHYRUM : I;

            /* oppositus: a-c aut b-d */
            k->vicini[k->vicinorum++] = _locus_nodi(c,
                c_x + (longe == I || longe == II ? (s32)I : ZEPHYRUM),
                c_z + (longe >= II ? (s32)I : ZEPHYRUM), h[longe]);
        }
    }
    per (i = ZEPHYRUM; i < k->vicinorum; i++)
    {
        StereometriaVector e = _subtrahere(k->vicini[i], k->locus);
                       f32 l = (f32)sqrt((f64)_productum(e, e));

        summa = _addere(summa, _scalare(e, 1.0f / l));
    }
    /* directio media a vicinis: in cono sit oportet */
    si (!(_productum(summa, summa) > EMINENTIA * EMINENTIA))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < k->vicinorum; i++)
    {
        f32 s = _productum(summa, _subtrahere(k->vicini[i], k->locus));

        eminet = s > 0.0f;
        si (!eminet)
        {
            frange;
        }
    }
    redde eminet;
}

interior b32
_in_cono_cacuminis (
    constans CorporaClivus* c,
          constans Cacumen* k,
        StereometriaVector  u)
{
    i32 i;

    per (i = ZEPHYRUM; i < k->vicinorum; i++)
    {
        si (_productum(u, _subtrahere(k->vicini[i], k->locus))
            > LAXITAS_CONI * c->fons.latus)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior i32
_vestigium_nodi (
    s32 x,
    s32 z)
{
    redde (((i32)x & 0x3Fu) << VI) | ((i32)z & 0x3Fu);
}


/* ==================================================
 * ROTUNDA
 * ================================================== */

/* minima distantia a puncto ad segmentum: pars 0 .. 1 */
interior f32
_pars_segmenti (
    StereometriaVector a,
    StereometriaVector e,
    StereometriaVector p)
{
    f32 e_e  = _productum(e, e);
    f32 t   = e_e > 0.0f ? _productum(_subtrahere(p, a), e) / e_e
        : 0.0f;

    redde t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}

interior f32
_procul (
    constans Collectio* c)
{
    f32 v = 0.0f;

    si (c->motus && !(c->praevisum > 0.0f))
    {
        v = (f32)sqrt((f64)_productum(c->motus->velocitas,
            c->motus->velocitas)) * c->motus->tempus;
    }
    redde v + c->margo;
}

interior vacuum
_sphaera (
             Collectio* c,
    StereometriaVector  p,
                   f32  radius,
                   i32  caput)
{
    CorporaClivus* k = c->clivus;
       Triangulum  t;
           Cellae  r;
              f32  s;
              f32  longe;
              f32  limen;
              s32  x;
              s32  z;
              i32  i;

    _sub_puncto(k, p.x, p.z, &t);
    s = _productum(t.n, _subtrahere(p, t.v[ZEPHYRUM]));
    si (!(s > 0.0f))
    {
        _colligere(c, _secundum(p, t.n, -radius), t.n, radius - s,
            VESTIGIUM_FACIEI + caput);
        redde;
    }
    longe = radius + _procul(c);
    limen = p.y - longe;
    r      = _cellae(k, p.x - longe, p.z - longe, p.x + longe,
        p.z + longe);
    per (z = r.z0; z <= r.z1; z++)
    {
        per (x = r.x0; x <= r.x1; x++)
        {
            f32 h[IV];

            _cellam_legere(k, x, z, h);
            si (_infra(h, limen))
            {
                perge;
            }
            per (i = ZEPHYRUM; i < II; i++)
            {
                _triangulum(k, x, z, h, i, &t);
                s = _productum(t.n, _subtrahere(p, t.v[ZEPHYRUM]));
                si (s > 0.0f && s <= longe && _in_triangulo(&t, p, s))
                {
                    _colligere(c, _secundum(p, t.n, -radius), t.n,
                        radius - s, VESTIGIUM_FACIEI + caput);
                }
            }
        }
    }
    per (z = r.z0; z <= r.z1 + (s32)I; z++)
    {
        per (x = r.x0; x <= r.x1 + (s32)I; x++)
        {
                       Costa costa;
                     Cacumen cacumen;
          StereometriaVector u;
                         f32 d;

            per (i = ZEPHYRUM; i < III; i++)
            {
                f32 pars;

                si (!_costam_legere(k, x, z, i, limen, &costa))
                {
                    perge;
                }
                pars = _pars_segmenti(costa.a, _subtrahere(costa.b,
                    costa.a), p);
                u = _subtrahere(p, _secundum(costa.a,
                    _subtrahere(costa.b, costa.a), pars));
                d = (f32)sqrt((f64)_productum(u, u));
                si (   !(pars > 0.0f) || !(pars < 1.0f) || d > longe
                    || !(d > 1.0e-6f))
                {
                    perge;
                }
                u = _scalare(u, 1.0f / d);
                si (_in_cono_costae(k, &costa, u))
                {
                    _colligere(c, _secundum(p, u, -radius), u,
                        radius - d, VESTIGIUM_FACIEI + caput);
                }
            }
            u = _subtrahere(p, _locus_nodi(k, x, z, _nodus(k, x, z)));
            d = (f32)sqrt((f64)_productum(u, u));
            si (   d > longe || !(d > 1.0e-6f)
                || !_cacumen_legere(k, x, z, &cacumen))
            {
                perge;
            }
            u = _scalare(u, 1.0f / d);
            si (_in_cono_cacuminis(k, &cacumen, u))
            {
                _colligere(c, _secundum(p, u, -radius), u, radius - d,
                    VESTIGIUM_FACIEI + caput);
            }
        }
    }
}

/* rectarum a + e s, q + g t loci proximi; FALSUM si parallelae aut
 * extra segmenta */
interior b32
_inter_costas (
    StereometriaVector  a,
    StereometriaVector  e,
    StereometriaVector  q,
    StereometriaVector  g,
                   f32* s,
                   f32* t)
{
    StereometriaVector w     = _subtrahere(a, q);
                   f32 e_e   = _productum(e, e);
                   f32 e_g   = _productum(e, g);
                   f32 g_g   = _productum(g, g);
                   f32 e_w   = _productum(e, w);
                   f32 g_w   = _productum(g, w);
                   f32 area  = e_e * g_g - e_g * e_g;

    si (!(area > 1.0e-6f * e_e * g_g))
    {
        redde FALSUM;
    }
    *s = (e_g * g_w - g_g * e_w) / area;
    *t = (e_e * g_w - e_g * e_w) / area;
    redde *s >= 0.0f && *s <= 1.0f && *t >= 0.0f && *t <= 1.0f;
}

/* normalis inter costam corporis et costam soli, a solo versa */
interior StereometriaVector
_normalis_costarum (
    StereometriaVector  e,
        constans Costa* k)
{
    StereometriaVector n = _crux(e, _subtrahere(k->b, k->a));
                   f32 l = (f32)sqrt((f64)_productum(n, n));

    n = _scalare(n, 1.0f / l);
    redde _productum(n, _addere(k->n[ZEPHYRUM], k->n[I])) < 0.0f
        ? _scalare(n, -1.0f) : n;
}

/* latus inter capita: costae et cacumina soli sola */
interior vacuum
_latus_capsulae (
             Collectio* c,
    StereometriaVector  a,
    StereometriaVector  b,
                   f32  radius)
{
         CorporaClivus* k      = c->clivus;
    StereometriaVector  e      = _subtrahere(b, a);
                   f32  longe  = radius + _procul(c);
                   f32  limen  = (a.y < b.y ? a.y : b.y) - longe;
                Cellae  r;
                   s32  x;
                   s32  z;
                   i32  i;

    r = _cellae(k, (a.x < b.x ? a.x : b.x) - longe,
        (a.z < b.z ? a.z : b.z) - longe,
        (a.x > b.x ? a.x : b.x) + longe,
        (a.z > b.z ? a.z : b.z) + longe);
    per (z = r.z0; z <= r.z1 + (s32)I; z++)
    {
        per (x = r.x0; x <= r.x1 + (s32)I; x++)
        {
                       Costa costa;
                     Cacumen cacumen;
          StereometriaVector n;
          StereometriaVector p;
                         f32 s;
                         f32 t;
                         f32 d;

            per (i = ZEPHYRUM; i < III; i++)
            {
                si (   !_costam_legere(k, x, z, i, limen, &costa)
                    || !_inter_costas(a, e, costa.a,
                    _subtrahere(costa.b,
                        costa.a), &s, &t))
                {
                    perge;
                }
                n = _normalis_costarum(e, &costa);
                si (!_in_cono_costae(k, &costa, n))
                {
                    perge;
                }
                p = _secundum(a, e, s);
                d = _productum(n, _subtrahere(p, costa.a));
                _colligere(c, _secundum(p, n, -radius), n, radius - d,
                    VESTIGIUM_COSTAE + (_vestigium_nodi(x, z) << II)
                    + i);
            }
            si (   _nodus(k, x, z) < limen
                || !_cacumen_legere(k, x, z, &cacumen))
            {
                perge;
            }
            s = _pars_segmenti(a, e, cacumen.locus);
            p = _secundum(a, e, s);
            n = _subtrahere(p, cacumen.locus);
            d = (f32)sqrt((f64)_productum(n, n));
            si (!(s > 0.0f) || !(s < 1.0f) || !(d > 1.0e-6f))
            {
                perge;
            }
            n = _scalare(n, 1.0f / d);
            si (_in_cono_cacuminis(k, &cacumen, n))
            {
                _colligere(c, _secundum(p, n, -radius), n, radius - d,
                    VESTIGIUM_CACUMINIS + _vestigium_nodi(x, z));
            }
        }
    }
}


/* ==================================================
 * CONVEXUM
 * ================================================== */

/* costa soli capsam (longe auctam) attingit? */
interior b32
_costa_prope (
        constans Costa* k,
    StereometriaVector  imum,
    StereometriaVector  summum,
                   f32  longe)
{
    redde (k->a.x < k->b.x ? k->a.x : k->b.x) <= summum.x + longe
        && (k->a.x > k->b.x ? k->a.x : k->b.x) >= imum.x - longe
        && (k->a.z < k->b.z ? k->a.z : k->b.z) <= summum.z + longe
        && (k->a.z > k->b.z ? k->a.z : k->b.z) >= imum.z - longe;
}

/* solidum hac costa a solo secundum n pelli potest? */
interior b32
_in_cono_solidi (
    StereometriaVector n,
    StereometriaVector prima,
    StereometriaVector altera)
{
    StereometriaVector m = _addere(prima, altera);
                   f32 q = _productum(m, m);

    si (!(q > 1.0e-6f))
    {
        redde VERUM;
    }
    m = _scalare(m, 1.0f / (f32)sqrt((f64)q));
    redde -_productum(n, m) >= _productum(prima, m) - LAXITAS_CONI;
}

/* solum in solido sine angulo solidi infra et sine normali in conis
 * (sella, iugum profunde mersum): locus pars costae aut nodus */
nomen structura {
    StereometriaVector locus;
    StereometriaVector normalis;
                   f32 profunditas;
} Mersum;

/* pars segmenti intra solidum, deinde quantum solidum secundum @n
 * tollendum sit donec medium eius exeat */
interior vacuum
_mergere (
                         Mersum* m,
                            i32  facierum,
    constans StereometriaVector* normales,
                   constans f32* distantiae,
             StereometriaVector  a,
             StereometriaVector  e,
             StereometriaVector  n)
{
    f32 u0  = 0.0f;
    f32 u1  = 1.0f;
    f32 t   = FINITUM;
    f32 l;
    i32 i;

    per (i = ZEPHYRUM; i < facierum; i++)
    {
        f32 d = distantiae[i] - _productum(normales[i], a);
        f32 v = _productum(normales[i], e);

        si (v == 0.0f)
        {
            si (!(d > 0.0f))
            {
                redde;
            }
            perge;
        }
        d /= v;
        si (v > 0.0f)
        {
            u1 = d < u1 ? d : u1;
        }
        alioquin
        {
            u0 = d > u0 ? d : u0;
        }
    }
    si (!(u1 >= u0))
    {
        redde;
    }
    a = _secundum(a, e, 0.5f * (u0 + u1));
    l = (f32)sqrt((f64)_productum(n, n));
    n = _scalare(n, 1.0f / l);
    per (i = ZEPHYRUM; i < facierum; i++)
    {
        f32 v = -_productum(normales[i], n);
        f32 d = distantiae[i] - _productum(normales[i], a);

        si (v > 1.0e-6f && d < t * v)
        {
            t = d / v;
        }
    }
    si (t < FINITUM && t > m->profunditas)
    {
        m->profunditas  = t;
        m->normalis     = n;
        m->locus        = _secundum(a, n, -t);
    }
}

interior vacuum
_convexum (
                   Collectio* c,
    constans CorporaConvexum* s,
       constans CorporaSitus* situs)
{
    StereometriaVector  anguli[CORPORA_ANGULI_MAXIMI];
    StereometriaVector  normales[CORPORA_FACIES_MAXIMAE];
                   f32  distantiae[CORPORA_FACIES_MAXIMAE];
         CorporaClivus* k      = c->clivus;
    StereometriaVector  imum;
    StereometriaVector  summum;
                   f32  longe  = _procul(c);
                   f32  limen;
                Cellae  r;
                Mersum  mersum;
                   s32  x;
                   s32  z;
                   i32  i;
                   i32  j;

    mersum.locus        = situs->positio;
    mersum.normalis     = _vector(0.0f, 1.0f, 0.0f);
    mersum.profunditas  = PROFUNDUM_CERTUM;
    per (i = ZEPHYRUM; i < s->angulorum; i++)
    {
         StereometriaVector p = _addere(situs->positio,
             _vertere(situs->versio, s->anguli[i]));
                 Triangulum t;

        anguli[i]  = p;
        imum       = i == ZEPHYRUM ? p : imum;
        summum     = i == ZEPHYRUM ? p : summum;
        imum       = _vector(p.x < imum.x ? p.x : imum.x,
            p.y < imum.y ? p.y : imum.y, p.z < imum.z ? p.z : imum.z);
        summum     = _vector(p.x > summum.x ? p.x : summum.x,
            p.y > summum.y ? p.y : summum.y,
            p.z > summum.z ? p.z : summum.z);
        _sub_puncto(k, p.x, p.z, &t);
        _colligere(c, p, t.n, _productum(t.n, _subtrahere(
            t.v[ZEPHYRUM], p)), VESTIGIUM_FACIEI + XVI + i);
    }
    per (i = ZEPHYRUM; i < s->facierum; i++)
    {
        normales[i]    = _vertere(situs->versio, s->facies[i].normalis);
        distantiae[i]  = s->facies[i].distantia
            + _productum(normales[i], situs->positio);
    }
    limen  = imum.y - longe;
    r      = _cellae(k, imum.x - longe, imum.z - longe, summum.x
        + longe,
        summum.z + longe);
    per (z = r.z0; z <= r.z1 + (s32)I; z++)
    {
        per (x = r.x0; x <= r.x1 + (s32)I; x++)
        {
                 Costa costa;
               Cacumen cacumen;
                   f32 h = _nodus(k, x, z);

            per (i = ZEPHYRUM; i < III; i++)
            {
                si (   !_costam_legere(k, x, z, i, limen, &costa)
                    || !_costa_prope(&costa, imum, summum, longe))
                {
                    perge;
                }
                si (costa.a.y > imum.y || costa.b.y > imum.y)
                {
                    _mergere(&mersum, s->facierum, normales, distantiae,
                        costa.a, _subtrahere(costa.b, costa.a),
                        _addere(costa.n[ZEPHYRUM], costa.n[I]));
                }
                per (j = ZEPHYRUM; j < s->costarum; j++)
                {
                    constans CorporaCosta* f = &s->costae[j];
                       StereometriaVector  a = anguli[f->a];
                       StereometriaVector  e = _subtrahere(
                           anguli[f->b], a);
                       StereometriaVector n;
                       StereometriaVector p;
                                      f32 u;
                                      f32 v;

                    si (!_inter_costas(a, e, costa.a, _subtrahere(
                        costa.b, costa.a), &u, &v))
                    {
                        perge;
                    }
                    n = _normalis_costarum(e, &costa);
                    si (   !_in_cono_costae(k, &costa, n)
                        || !_in_cono_solidi(n,
                            normales[f->facies[ZEPHYRUM]],
                            normales[f->facies[I]]))
                    {
                        perge;
                    }
                    p = _secundum(a, e, u);
                    _colligere(c, p, n, _productum(n, _subtrahere(
                        costa.a, p)), VESTIGIUM_COSTAE
                        + (((_vestigium_nodi(x, z) << II) + i) << VII)
                        + j);
                }
            }
            si (   h < imum.y - longe
                || !_cacumen_legere(k, x, z, &cacumen))
            {
                perge;
            }
            /* facies cui cacumen proximum est */
            {
                f32 maximum  = -FINITUM;
                i32 optima   = ZEPHYRUM;

                per (j = ZEPHYRUM; j < s->facierum; j++)
                {
                    f32 d = _productum(normales[j], cacumen.locus)
                        - distantiae[j];

                    si (d > maximum)
                    {
                        maximum  = d;
                        optima   = j;
                    }
                }
                si (_in_cono_cacuminis(k, &cacumen,
                    _scalare(normales[optima], -1.0f)))
                {
                    /* punctum in facie, quod solum tangit */
                    _colligere(c, _secundum(cacumen.locus,
                        normales[optima], -maximum),
                        _scalare(normales[optima], -1.0f), -maximum,
                        VESTIGIUM_CACUMINIS + _vestigium_nodi(x, z));
                }
            }
        }
    }
    /* mersum quod regulae supra aut non aut levius viderunt */
    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        si (c->puncta[i].profunditas > 0.25f * mersum.profunditas)
        {
            redde;
        }
    }
    si (mersum.profunditas > PROFUNDUM_CERTUM)
    {
        _colligere(c, mersum.locus, mersum.normalis, mersum.profunditas,
            VESTIGIUM_MERSI);
    }
}


/* ==================================================
 * ELIGERE
 * ================================================== */

/* unum corpus rotundum: normales fere eaedem unum tactum faciunt */
interior vacuum
_similes_iungere (
    Collectio* c)
{
    i32 manent = ZEPHYRUM;
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        CorporaSoliPunctum p = c->puncta[i];

        per (k = ZEPHYRUM; k < manent; k++)
        {
            StereometriaVector d = _subtrahere(p.locus,
                c->puncta[k].locus);

            si (   _productum(p.normalis, c->puncta[k].normalis)
                > 0.999f
                && _productum(d, d) < 1.0e-3f)
            {
                frange;
            }
        }
        si (k == manent)
        {
            c->puncta[manent++] = p;
        }
        alioquin si (p.profunditas > c->puncta[k].profunditas)
        {
            c->puncta[k] = p;
        }
    }
    c->numerus = manent;
}

/* Candidata per normales eaedem ordine primo contigua fiunt, et quisque
 * globus ut in solo plano minuitur: in reticulo plano eadem puncta
 * eodem ordine manent ac in corpora_solum */
interior vacuum
_globos_minuere (
    Collectio* c)
{
    CorporaSoliPunctum globus[CANDIDATA_MAXIMA];
    CorporaSoliPunctum exitus[CANDIDATA_MAXIMA];
                   b32 sumptum[CANDIDATA_MAXIMA];
                   i32 electa[CORPORA_SOLI_PLANA_MAXIMA];
                   i32 summa = ZEPHYRUM;
                   i32 i;
                   i32 k;

    memset(sumptum, ZEPHYRUM, magnitudo(sumptum));
    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        StereometriaVector u = c->puncta[i].normalis;
                       i32 n = ZEPHYRUM;

        si (sumptum[i])
        {
            perge;
        }
        per (k = i; k < c->numerus; k++)
        {
            si (   !sumptum[k] && c->puncta[k].normalis.x == u.x
                && c->puncta[k].normalis.y == u.y
                && c->puncta[k].normalis.z == u.z)
            {
                sumptum[k]   = VERUM;
                globus[n++]  = c->puncta[k];
            }
        }
        n = corpora_soli_plana_eligere(globus, n, electa);
        per (k = ZEPHYRUM; k < n; k++)
        {
            exitus[summa++] = globus[electa[k]];
        }
    }
    memcpy(c->puncta, exitus, summa * magnitudo(CorporaSoliPunctum));
    c->numerus = summa;
}

/* si nimis multa: profundissimum, deinde quae ab electis longissime
 * absunt (loco et normali); profunda praeferuntur. Ordo manet */
interior vacuum
_eligere (
            Collectio* c,
    CorporaSoliTactus* tactus)
{
    f32 merita[CANDIDATA_MAXIMA];
    i32 numerus = ZEPHYRUM;
    i32 i;

    _globos_minuere(c);
    si (c->numerus <= ELECTA_MAXIMA)
    {
        per (i = ZEPHYRUM; i < c->numerus; i++)
        {
            tactus->puncta[tactus->punctorum++] = c->puncta[i];
        }
        redde;
    }
    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        merita[i] = 1.0e6f;
    }
    dum (numerus < ELECTA_MAXIMA)
    {
        i32 optimum = c->numerus;
        f32 maximum = -FINITUM;

        per (i = ZEPHYRUM; i < c->numerus; i++)
        {
            f32 m = c->puncta[i].profunditas;

            si (merita[i] < 0.0f)
            {
                perge;
            }
            m = numerus == ZEPHYRUM ? m : merita[i] * (m > 0.0f ? 1.0f
                + 100.0f * m : 1.0f);
            si (m > maximum)
            {
                maximum = m;
                optimum = i;
            }
        }
        si (optimum == c->numerus)
        {
            frange;
        }
        numerus++;
        merita[optimum] = -1.0f;
        per (i = ZEPHYRUM; i < c->numerus; i++)
        {
            StereometriaVector d = _subtrahere(c->puncta[i].locus,
                c->puncta[optimum].locus);
                           f32 m = _productum(d, d) + 1.0f
                               - _productum(c->puncta[i].normalis,
                               c->puncta[optimum].normalis);

            si (merita[i] >= 0.0f && m < merita[i])
            {
                merita[i] = m < 0.0f ? 0.0f : m;
            }
        }
    }
    per (i = ZEPHYRUM; i < c->numerus; i++)
    {
        si (merita[i] < 0.0f)
        {
            tactus->puncta[tactus->punctorum++] = c->puncta[i];
        }
    }
}


/* ==================================================
 * INTERFACIES
 * ================================================== */

CorporaClivus*
corpora_clivus_creare (
                       Piscina* piscina,
    constans CorporaClivusFons* fons,
                           i32  tesserae)
{
    CorporaClivus* c;

    tesserae = tesserae == ZEPHYRUM ? CORPORA_CLIVI_TESSERAE_ORDINARIAE
        : tesserae;
    si (   !piscina || !fons || !fons->altitudo
        || !(fons->latus > 0.0f) || !(fons->latus <= 1.0e6f)
        || !(fons->x >= -FINITUM) || !(fons->x <= FINITUM)
        || !(fons->z >= -FINITUM) || !(fons->z <= FINITUM)
        || tesserae > 65536u)
    {
        redde NIHIL;
    }
    c = (CorporaClivus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*c), VIII);
    si (!c)
    {
        redde NIHIL;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->fons        = *fons;
    c->tesserarum  = tesserae;
    c->tesserae    = (Tessera*)piscina_allocare_ordinatum(piscina,
        tesserae * magnitudo(Tessera), VIII);
    si (!c->tesserae)
    {
        redde NIHIL;
    }
    corpora_clivus_oblivisci(c);
    redde c;
}

interior i32
_artare (
    s32 v,
    i32 maximum)
{
    redde v < ZEPHYRUM ? ZEPHYRUM : (i32)v > maximum ? maximum : (i32)v;
}

interior f32
_altitudo_tabulae (
    vacuum* datum,
       s32  columna,
       s32  ordo)
{
    constans CorporaClivusTabula* t = (constans CorporaClivusTabula*)
        datum;
                             i32 k = _artare(ordo, t->ordines - I)
                                 * t->columnae
                                 + _artare(columna, t->columnae - I);

    redde t->altitudines ? t->altitudines[k]
        : t->imum + (f32)t->numeri[k] * t->scala;
}

interior i8
_genus_tabulae (
    vacuum* datum,
       s32  columna,
       s32  ordo)
{
    constans CorporaClivusTabula* t = (constans CorporaClivusTabula*)
        datum;

    redde t->genera[_artare(ordo, t->ordines - II) * (t->columnae - I)
        + _artare(columna, t->columnae - II)];
}

CorporaClivus*
corpora_clivus_tabulae (
                         Piscina* piscina,
                             f32  x,
                             f32  z,
                             f32  latus,
    constans CorporaClivusTabula* tabula)
{
    CorporaClivusFons  fons;
        CorporaClivus* c;

    si (   !tabula || tabula->columnae < II || tabula->ordines < II
        || (!tabula->altitudines && (!tabula->numeri
        || !(tabula->scala > 0.0f))))
    {
        redde NIHIL;
    }
    fons.x         = x;
    fons.z         = z;
    fons.latus     = latus;
    fons.altitudo  = _altitudo_tabulae;
    fons.genus     = tabula->genera ? _genus_tabulae : NIHIL;
    fons.datum     = NIHIL;
    c              = corpora_clivus_creare(piscina, &fons, ZEPHYRUM);
    si (c)
    {
        c->tabula      = *tabula;
        c->fons.datum  = &c->tabula;
    }
    redde c;
}

vacuum
corpora_clivus_oblivisci (
    CorporaClivus* c)
{
    i32 i;

    per (i = ZEPHYRUM; c && i < c->tesserarum; i++)
    {
        c->tesserae[i].usus = ZEPHYRUM;
    }
    si (c)
    {
        c->summata = FALSUM;
    }
}

interior i32
_summare (
    i32 summa,
    i32 verbum)
{
    redde (summa ^ verbum) * SUMMAE_FACTOR;
}

interior i32
_summare_f32 (
    i32 summa,
    f32 x)
{
    i32 verbum;

    /* zerum negativum idem solum est */
    x = x == 0.0f ? 0.0f : x;
    memcpy(&verbum, &x, magnitudo(verbum));
    redde _summare(summa, verbum);
}

i32
corpora_clivus_summa (
    CorporaClivus* c)
{
    constans CorporaClivusTabula* t = &c->tabula;
                             i32  summa;
                             i32  i;

    si (c->summata)
    {
        redde c->summa;
    }
    summa  = _summare_f32(SUMMAE_INITIUM, c->fons.x);
    summa  = _summare_f32(summa, c->fons.z);
    summa  = _summare_f32(summa, c->fons.latus);
    summa  = _summare(summa, t->columnae);
    summa  = _summare(summa, t->ordines);
    /* functio: columnae ZEPHYRUM */
    per (i = ZEPHYRUM; i < t->columnae * t->ordines; i++)
    {
        summa = _summare_f32(summa, _altitudo_tabulae(&c->tabula,
            (s32)(i % t->columnae), (s32)(i / t->columnae)));
    }
    per (i = ZEPHYRUM; t->genera && i < (t->columnae - I)
        * (t->ordines - I); i++)
    {
        summa = _summare(summa, (i32)t->genera[i] + I);
    }
    c->summa    = summa;
    c->summata  = VERUM;
    redde summa;
}

i32
corpora_clivus_summam_augere (
    CorporaClivus* c,
              i32  summa,
              f32  x,
              f32  z)
{
    f32 h[IV];
    i32 i;

    si (c->tabula.columnae != ZEPHYRUM)
    {
        redde summa;
    }
    _cellam_legere(c, _cella(c->fons.x, c->fons.latus, x),
        _cella(c->fons.z, c->fons.latus, z), h);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        summa = _summare_f32(summa, h[i]);
    }
    redde _summare(summa, corpora_clivus_genus(c, x, z) + I);
}

i32
corpora_clivus_impletae (
    constans CorporaClivus* c)
{
    redde c ? c->impletae : ZEPHYRUM;
}

f32
corpora_clivus_altitudo (
         CorporaClivus* c,
                   f32  x,
                   f32  z,
    StereometriaVector* normalis)
{
    Triangulum t;

    _sub_puncto(c, x, z, &t);
    si (normalis)
    {
        *normalis = t.n;
    }
    redde t.v[ZEPHYRUM].y - (t.n.x * (x - t.v[ZEPHYRUM].x)
        + t.n.z * (z - t.v[ZEPHYRUM].z)) / t.n.y;
}

i32
corpora_clivus_genus (
    CorporaClivus* c,
              f32  x,
              f32  z)
{
    s32 c_x = _cella(c->fons.x, c->fons.latus, x);
    s32 c_z = _cella(c->fons.z, c->fons.latus, z);
    s32 t_x = _tessera_nodi(c_x);
    s32 t_z = _tessera_nodi(c_z);

    redde _tessera(c, t_x, t_z)->genera[(c_z - t_z
        * (s32)CORPORA_CLIVI_TESSERA) * (s32)CORPORA_CLIVI_TESSERA
        + c_x - t_x * (s32)CORPORA_CLIVI_TESSERA];
}

b32
corpora_clivus_attingit (
            CorporaClivus* c,
    constans CorporaCapsa* capsa)
{
    Cellae r = _cellae(c, capsa->imum.x, capsa->imum.z,
        capsa->summum.x, capsa->summum.z);
       s32 x;
       s32 z;

    per (z = _tessera_nodi(r.z0); z <= _tessera_nodi(r.z1); z++)
    {
        per (x = _tessera_nodi(r.x0); x <= _tessera_nodi(r.x1); x++)
        {
            si (capsa->imum.y <= _tessera(c, x, z)->summum)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_formam_colligere (
               Collectio* c,
   constans CorporaForma* forma,
   constans CorporaSitus* situs)
{
    StereometriaVector a;
    StereometriaVector b;

    si (forma->genus == CORPORA_CONVEXUM)
    {
        _convexum(c, forma->convexum, situs);
        redde;
    }
    a = corpora_situs_punctum(situs, forma->a);
    _sphaera(c, a, forma->radius, ZEPHYRUM);
    si (forma->genus == CORPORA_CAPSULA)
    {
        b = corpora_situs_punctum(situs, forma->b);
        _sphaera(c, b, forma->radius, I);
        _latus_capsulae(c, a, b, forma->radius);
    }
}

b32
corpora_clivus_quaerere (
               CorporaClivus* clivus,
       constans CorporaForma* forma,
       constans CorporaSitus* situs,
   constans CorporaSoliMotus* motus,
                         f32  margo,
           CorporaSoliTactus* tactus)
{
       Collectio c;
             f32 via = 0.0f;
             i32 i;

    si (!tactus)
    {
        redde FALSUM;
    }
    memset(tactus, ZEPHYRUM, magnitudo(*tactus));
    si (   !clivus || !situs || !corpora_forma_valida(forma)
        || !(margo >= 0.0f))
    {
        redde FALSUM;
    }
    c.clivus     = clivus;
    c.motus      = motus;
    c.margo      = margo;
    c.praevisum  = 0.0f;
    c.numerus    = ZEPHYRUM;
    si (motus)
    {
        via = (f32)sqrt((f64)_productum(motus->velocitas,
            motus->velocitas)) * motus->tempus;
    }
    si (via <= 0.5f * clivus->fons.latus)
    {
        _formam_colligere(&c, forma, situs);
    }
    alioquin
    {
        CorporaSitus finis = *situs;

        /* celeriter: hic quae iam tangit, ibi quae tanget. Triangula
         * huius loci ultra se extensa ibi falsa essent */
        c.motus = NIHIL;
        _formam_colligere(&c, forma, situs);
        c.motus      = motus;
        c.praevisum  = via;
        finis.positio  = _secundum(situs->positio, motus->velocitas,
            motus->tempus);
        _formam_colligere(&c, forma, &finis);
    }
    si (forma->genus != CORPORA_CONVEXUM)
    {
        _similes_iungere(&c);
    }
    _eligere(&c, tactus);
    per (i = ZEPHYRUM; i < tactus->punctorum; i++)
    {
        tactus->puncta[i].genus = corpora_clivus_genus(clivus,
            tactus->puncta[i].locus.x, tactus->puncta[i].locus.z);
    }
    redde tactus->punctorum > ZEPHYRUM;
}


/* ==================================================
 * ITER
 * ================================================== */

nomen structura {
    StereometriaVector a;
    StereometriaVector d;
                   f32 radius;
                   f32 pars;
    StereometriaVector normalis;
                   b32 tangit;
} Iter;

interior vacuum
_iter_notare (
                  Iter* i,
                   f32  t,
    StereometriaVector  normalis)
{
    si (t >= 0.0f && t <= 1.0f && (!i->tangit || t < i->pars))
    {
        i->tangit    = VERUM;
        i->pars      = t;
        i->normalis  = normalis;
    }
}

interior vacuum
_iter_puncti (
                  Iter* i,
    StereometriaVector  q)
{
    StereometriaVector o   = _subtrahere(i->a, q);
                   f32 dd  = _productum(i->d, i->d);
                   f32 b   = _productum(o, i->d);
                   f32 s   = b * b - dd * (_productum(o, o) - i->radius
                       * i->radius);
                   f32 t;

    si (!(s > 0.0f) || !(dd > 0.0f) || !(b < 0.0f))
    {
        redde;
    }
    t = (-b - (f32)sqrt((f64)s)) / dd;
    _iter_notare(i, t, _scalare(_subtrahere(_secundum(i->a, i->d, t),
        q), 1.0f / i->radius));
}

interior vacuum
_iter_costae (
                  Iter* i,
    StereometriaVector  a,
    StereometriaVector  b)
{
    StereometriaVector e    = _subtrahere(b, a);
    StereometriaVector o    = _subtrahere(i->a, a);
                   f32 e_e  = _productum(e, e);
                   f32 de   = _productum(i->d, e) / e_e;
                   f32 o_e  = _productum(o, e) / e_e;
    /* partes ad costam rectae */
    StereometriaVector d   = _secundum(i->d, e, -de);
                   f32 dd;
                   f32 q;
                   f32 s;
                   f32 t;

    o   = _secundum(o, e, -o_e);
    dd  = _productum(d, d);
    q   = _productum(o, d);
    s   = q * q - dd * (_productum(o, o) - i->radius * i->radius);
    si (!(dd > 0.0f) || !(s > 0.0f) || !(q < 0.0f))
    {
        redde;
    }
    t = (-q - (f32)sqrt((f64)s)) / dd;
    si (o_e + de * t >= 0.0f && o_e + de * t <= 1.0f)
    {
        _iter_notare(i, t, _scalare(_secundum(o, d, t), 1.0f
            / i->radius));
    }
}

interior vacuum
_iter_trianguli (
                    Iter* i,
     constans Triangulum* t)
{
    f32 h = _productum(t->n, _subtrahere(i->a, t->v[ZEPHYRUM]))
        - i->radius;
    f32 v = _productum(t->n, i->d);
    f32 pars;

    si (!(v < 0.0f))
    {
        /* a facie recedit; costas eius alia triangula habent, aut
         * sphaera eas non prius attingit */
        redde;
    }
    pars = -h / v;
    si (   pars >= 0.0f && pars <= 1.0f && _in_triangulo(t,
        _secundum(i->a, i->d, pars), i->radius))
    {
        _iter_notare(i, pars, t->n);
    }
    si (i->radius > 0.0f)
    {
        i32 k;

        per (k = ZEPHYRUM; k < III; k++)
        {
            _iter_costae(i, t->v[k], t->v[(k + I) % III]);
            _iter_puncti(i, t->v[k]);
        }
    }
}

b32
corpora_clivus_iter (
         CorporaClivus* c,
    StereometriaVector  a,
    StereometriaVector  motus,
                   f32  radius,
                   f32* pars,
    StereometriaVector* normalis)
{
                 Iter i;
    CorporaSoliTactus iam;
         CorporaForma sphaera;
         CorporaSitus nullus = corpora_situs_identitas();
               Cellae r;
                  f32 limen;
                  s32 z;

    si (!c || !(radius >= 0.0f))
    {
        redde FALSUM;
    }
    i.a         = a;
    i.d         = motus;
    i.radius    = radius;
    i.tangit    = FALSUM;
    i.pars      = 0.0f;
    i.normalis  = _vector(0.0f, 1.0f, 0.0f);
    si (a.y <= corpora_clivus_altitudo(c, a.x, a.z, &i.normalis))
    {
        i.tangit = VERUM;
    }
    alioquin si (radius > 0.0f)
    {
        /* iam tangit in initio? */
        sphaera = corpora_forma_sphaera(a, radius);
        si (   corpora_clivus_quaerere(c, &sphaera, &nullus, NIHIL,
            0.0f,
                &iam)
            && _productum(iam.puncta[ZEPHYRUM].normalis, motus) < 0.0f)
        {
            i.tangit    = VERUM;
            i.normalis  = iam.puncta[ZEPHYRUM].normalis;
        }
    }
    limen = (motus.y < 0.0f ? a.y + motus.y : a.y) - radius;
    limen -= 1.0e-5f * (limen < 0.0f ? -limen : limen) + 1.0e-6f;
    si (!i.tangit)
    {
        r = _cellae(c, (motus.x < 0.0f ? a.x + motus.x : a.x) - radius,
            (motus.z < 0.0f ? a.z + motus.z : a.z) - radius,
            (motus.x > 0.0f ? a.x + motus.x : a.x) + radius,
            (motus.z > 0.0f ? a.z + motus.z : a.z) + radius);
        per (z = r.z0; z <= r.z1; z++)
        {
            /* pars viae super hunc ordinem: columnae eius solae */
            f32 imum    = c->fons.z + (f32)z * c->fons.latus - radius;
            f32 summum  = imum + c->fons.latus + 2.0f * radius;
            f32 t0      = 0.0f;
            f32 t1      = 1.0f;
            f32 x0;
            f32 x1;
            s32 x;
            s32 finis;

            si (motus.z != 0.0f)
            {
                f32 p = (imum - a.z) / motus.z;
                f32 q = (summum - a.z) / motus.z;

                t0 = p < q ? p : q;
                t1 = p < q ? q : p;
                t0 = t0 < 0.0f ? 0.0f : t0 > 1.0f ? 1.0f : t0;
                t1 = t1 < 0.0f ? 0.0f : t1 > 1.0f ? 1.0f : t1;
            }
            x0 = a.x + motus.x * t0;
            x1 = a.x + motus.x * t1;
            x      = _cella(c->fons.x, c->fons.latus, (x0 < x1 ? x0
                : x1) - radius) - (s32)I;
            finis  = _cella(c->fons.x, c->fons.latus, (x0 > x1 ? x0
                : x1) + radius) + (s32)I;
            per (; x <= finis; x++)
            {
                Triangulum t;
                       f32 h[IV];

                _cellam_legere(c, x, z, h);
                si (_infra(h, limen))
                {
                    perge;
                }
                _triangulum(c, x, z, h, ZEPHYRUM, &t);
                _iter_trianguli(&i, &t);
                _triangulum(c, x, z, h, I, &t);
                _iter_trianguli(&i, &t);
            }
        }
    }
    si (i.tangit && pars)
    {
        *pars = i.pars;
    }
    si (i.tangit && normalis)
    {
        *normalis = i.normalis;
    }
    redde i.tangit;
}
