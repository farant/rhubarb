/* terrenum_viae.c - vide terrenum_viae.h */
#include "terrenum_viae.h"
#include <math.h>
#include <string.h>

#define CELLA            XVI
#define STATIO           4.0f      /* unitates inter stationes, circiter */
#define FOSSUM_SUMMUM    3.0f
#define AGGER_SUMMUS     1.6f
#define ITERATIONES      LXIV
#define TRANSITUS_ORA    0.3f      /* via supra aquam vicinam */
#define PARTES_STATIONIS IV        /* solum ad aquam: per I fere */
#define HIATUS           10.0f     /* insula brevior: pons unus */
#define RIPA_ARDUA       0.5f      /* clivus quo ripa adhuc cadit */
#define RIPA_LONGISSIMA  14.0f
#define PONTIS_LAXAMENTUM 3.5f   /* ne saxum caput pontis claudat */
#define VADUM_ALTUM      0.6f      /* altius et longius: pons */
#define VADUM_LONGUM     7.5f
#define FAUCES           4.0f      /* ripa humilior supra aquam */
#define PONS_SUPRA_AQUAM 1.1f
#define PONTIS_CLIVUS    0.40f

/* per genus (ORBIS_VIA_*) */
nomen structura {
    f32 dimidium;
    f32 clivus;                    /* supra hunc libra lenitur */
    f32 pondus;                    /* 0: pingitur, solum manet */
    i32 rotae;
} Forma;

hic_manens constans Forma FORMAE[ORBIS_VIARUM_GENERA] = {
    { 0.55f, 0.60f, 0.0f, TERRENUM_VIAE_SEMITA },
    { 1.10f, 0.40f, 1.0f, TERRENUM_VIAE_CALLIS },
    { 2.10f, 0.22f, 1.0f, TERRENUM_VIAE_HERBOSA },
    { 2.50f, 0.20f, 1.0f, TERRENUM_VIAE_TRITA }
};

nomen structura {
    f32 x;
    f32 z;
    f32 d_x;
    f32 d_z;
    f32 inversum;                  /* 1 / longitudo quadrata */
    f32 y;
    f32 d_y;
    f32 pondus;
    f32 d_pondus;
    s32 genus;
    b32 pons;                      /* solum et color viam nesciunt */
    b32 caput_pontis;              /* ante hoc segmentum pons est */
    b32 finis_pontis;              /* post hoc */
} Segmentum;

structura TerrenumVias {
          f32  x0;
          f32  z0;
          s32  latus;              /* cellae */
    Segmentum* segmenta;
          s32  segmentorum;
          s32* primum;             /* per cellam, + I */
          s32* index;
          s32* via_primum;         /* segmentum primum viae, + I */
          f32* solum;              /* ante vias, per segmentum (caput) */
          s32  viarum;
TerrenumViaeTransitus* transitus;
          s32  transituum;
TerrenumViarumLocus  loca[TERRENUM_VIARUM_LOCI_MAXIMI];
          s32  locorum;
};

nomen structura {
    f32 x;
    f32 z;
    f32 solum;
    f32 y;
    f32 pondus;
    b32 fixa;
    b32 pons;                      /* a statione hac ad proximam */
} Statio;


/* ==================================================
 * Libra viae
 * ================================================== */

interior f32
_altitudo_lata (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  radius)
{
    redde (terrenum_altitudo_nuda(regio, x, z) * 2.0f
        + terrenum_altitudo_nuda(regio, x + radius, z)
        + terrenum_altitudo_nuda(regio, x - radius, z)
        + terrenum_altitudo_nuda(regio, x, z + radius)
        + terrenum_altitudo_nuda(regio, x, z - radius)) / 6.0f;
}

interior vacuum
_stationem_ponere (
    constans TerrenumRegio* regio,
            constans Forma* forma,
                    Statio* s,
                       f32  x,
                       f32  z)
{
    f32 aqua = terrenum_aqua_loci(regio, x, z);

    s->x       = x;
    s->z       = z;
    s->solum   = _altitudo_lata(regio, x, z, forma->dimidium);
    s->fixa    = FALSUM;
    s->pons    = FALSUM;
    s->pondus  = forma->pondus;
    /* vadum aut pons: ripa et alveus manent, via super aquam it */
    si (aqua > s->solum - TRANSITUS_ORA)
    {
        s->solum   = s->solum > aqua ? s->solum : aqua;
        s->solum   += TRANSITUS_ORA;
        s->pondus  = 0.0f;
        s->fixa    = VERUM;
    }
    s->y = s->solum;
}

interior f32
_intra_modum (
    constans Statio* s,
                f32  y)
{
    redde y < s->solum - FOSSUM_SUMMUM ? s->solum - FOSSUM_SUMMUM
        : y > s->solum + AGGER_SUMMUS ? s->solum + AGGER_SUMMUS : y;
}

/* PRIMUM lenitas, DEINDE clivus: par nimis arduum aequaliter movetur,
 * quantum fossa et agger sinunt */
interior vacuum
_libram_lenire (
    Statio* s,
       s32  n,
       f32  clivus)
{
    s32 i;
    s32 k;

    per (i = ZEPHYRUM; i < ITERATIONES; i++)
    {
        per (k = I; k + I < n; k++)
        {
            si (!s[k].fixa)
            {
                s[k].y = _intra_modum(&s[k], s[k].y * 0.5f
                    + (s[k - I].y + s[k + I].y) * 0.25f);
            }
        }
    }
    per (i = ZEPHYRUM; i < ITERATIONES * II; i++)
    {
        per (k = ZEPHYRUM; k + I < n; k++)
        {
            f32 d_x = s[k + I].x - s[k].x;
            f32 d_z = s[k + I].z - s[k].z;
            f32 licet  = clivus * (f32)sqrt((f64)(d_x * d_x + d_z
                * d_z));
            f32 d      = s[k + I].y - s[k].y;
            f32 nimium = d > licet ? d - licet : d < -licet ? d + licet
                : 0.0f;

            si (nimium == 0.0f)
            {
                perge;
            }
            nimium *= s[k].fixa || s[k + I].fixa ? 1.0f : 0.5f;
            si (!s[k].fixa)
            {
                s[k].y = _intra_modum(&s[k], s[k].y + nimium);
            }
            si (!s[k + I].fixa)
            {
                s[k + I].y = _intra_modum(&s[k + I], s[k + I].y
                    - nimium);
            }
        }
    }
}


/* ==================================================
 * Transitus
 * ================================================== */

/* solum et aqua in puncto minuto: k = statio * PARTES_STATIONIS + pars */
interior f32
_solum_minutum (
    constans TerrenumRegio* regio,
           constans Statio* s,
                       s32  k,
                       f32* aqua)
{
    constans Statio* a = &s[k / PARTES_STATIONIS];
                f32  t = (f32)(k % PARTES_STATIONIS)
                    / (f32)PARTES_STATIONIS;
                f32 x = a->x;
                f32 z = a->z;

    si (t > 0.0f)
    {
        x += (a[I].x - a->x) * t;
        z += (a[I].z - a->z) * t;
    }
    si (aqua)
    {
        *aqua = terrenum_aqua_loci(regio, x, z);
        si (*aqua <= TERRENUM_VIAE_SINE_AQUA)
        {
            /* plerumque: aqua procul est, solum legere non opus */
            redde 0.0f;
        }
    }
    redde terrenum_altitudo_nuda(regio, x, z);
}

/* a puncto madido @k secundum @gradum: labrum ripae, ubi solum tam
 * cito surgere desinit */
interior s32
_labrum (
    constans TerrenumRegio* regio,
           constans Statio* s,
                       s32  k,
                       s32  gradus,
                       s32  ultimum,
                       f32  passus,
                       f32* altitudo)
{
    f32 h   = _solum_minutum(regio, s, k, NIHIL);
    f32 it  = 0.0f;

    dum (k != ultimum && it < RIPA_LONGISSIMA)
    {
        f32 sequens = _solum_minutum(regio, s, k + gradus, NIHIL);

        si (it > 0.0f && sequens - h < RIPA_ARDUA * passus)
        {
            frange;
        }
        k   += gradus;
        it  += passus;
        h   = sequens;
    }
    *altitudo = h;
    redde k;
}

interior vacuum
_pontem_ponere (
                   Statio* s,
                      s32  a,
                      s32  b,
                      s32  n,
                      f32  pondus,
    TerrenumViaeTransitus* t)
{
    f32 imum = t->aqua + PONS_SUPRA_AQUAM;
    f32 longitudo;
    s32 k;

    /* ripae: humilis aggeratur, nisi in bivio est (ibi libra communis
     * viarum est) */
    si (a > ZEPHYRUM)
    {
        s[a].y       = s[a].y < imum ? imum : s[a].y;
        s[a].fixa    = VERUM;
        s[a].pondus  = pondus;
    }
    si (b < n - I)
    {
        s[b].y       = s[b].y < imum ? imum : s[b].y;
        s[b].fixa    = VERUM;
        s[b].pondus  = pondus;
    }
    t->x0      = s[a].x;
    t->z0      = s[a].z;
    t->y0      = s[a].y;
    t->x1      = s[b].x;
    t->z1      = s[b].z;
    t->y1      = s[b].y;
    longitudo  = (f32)(b - a);
    per (k = a; k < b; k++)
    {
        s[k].pons = VERUM;
        si (k > a)
        {
            s[k].fixa    = VERUM;
            s[k].pondus  = 0.0f;
            s[k].y       = t->y0 + (t->y1 - t->y0) * (f32)(k - a)
                / longitudo;
            s[k].solum   = s[k].y;
        }
    }
}

/* transitus viae unius invenire et stationes ad pontes parare */
interior vacuum
_transitus_quaerere (
    constans TerrenumRegio* regio,
              TerrenumVias* v,
                    Statio* s,
                       s32  n,
            constans Forma* forma,
                       i32  genus,
                       s32  via)
{
    s32 ultimum  = (n - I) * PARTES_STATIONIS;
    s32 k        = ZEPHYRUM;

    dum (k <= ultimum && v->transituum < TERRENUM_VIAE_TRANSITUS_MAXIMI)
    {
        TerrenumViaeTransitus t;
                          f32 aqua;
                          f32 h       = _solum_minutum(regio, s, k,
                              &aqua);
                          f32 h_a;
                          f32 h_b;
                          f32 passus;
                          f32 d_x;
                          f32 d_z;
                          s32 a;
                          s32 b;
                          s32 siccum = ZEPHYRUM;
                          s32 madida = ZEPHYRUM;
                          s32 j;

        si (aqua <= h || aqua <= TERRENUM_VIAE_SINE_AQUA)
        {
            k++;
            perge;
        }
        j    = k / PARTES_STATIONIS;
        j    = j > n - II ? n - II : j;
        d_x  = s[j + I].x - s[j].x;
        d_z  = s[j + I].z - s[j].z;
        passus  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z))
            / (f32)PARTES_STATIONIS;
        passus  = passus < 0.05f ? 0.05f : passus;
        memset(&t, ZEPHYRUM, magnitudo(t));
        t.aqua       = aqua;
        t.imum       = h;
        t.genus      = ORBIS_TRANSITUS_VADUM;
        t.via_genus  = genus;
        t.via        = via;
        t.dimidium   = forma->dimidium;
        a            = k;
        b            = k;
        per (; k <= ultimum && (f32)siccum * passus <= HIATUS; k++)
        {
            h = _solum_minutum(regio, s, k, &aqua);
            si (aqua > h && aqua > TERRENUM_VIAE_SINE_AQUA)
            {
                b       = k;
                siccum  = ZEPHYRUM;
                madida++;
                t.aqua = aqua > t.aqua ? aqua : t.aqua;
                t.imum = h < t.imum ? h : t.imum;
            }
            alioquin
            {
                siccum++;
            }
        }
        t.madida  = (f32)madida * passus;
        a         = _labrum(regio, s, a, -I, ZEPHYRUM, passus, &h_a);
        b         = _labrum(regio, s, b, I, ultimum, passus, &h_b);
        si (   genus != (i32)ORBIS_VIA_SEMITA
            && (   (t.aqua - t.imum > VADUM_ALTUM
                    && t.madida > VADUM_LONGUM)
                || (h_a < h_b ? h_a : h_b) - t.aqua > FAUCES))
        {
            t.genus = ORBIS_TRANSITUS_PONS;
            /* ripa multo altior: caput pontis in ea descendit */
            dum ((f32)(b - a) * passus > IV * passus * PARTES_STATIONIS)
            {
                f32 licet = (f32)(b - a) * passus * PONTIS_CLIVUS;

                si (h_a - h_b > licet)
                {
                    a++;
                    h_a = _solum_minutum(regio, s, a, NIHIL);
                }
                alioquin si (h_b - h_a > licet)
                {
                    b--;
                    h_b = _solum_minutum(regio, s, b, NIHIL);
                }
                alioquin
                {
                    frange;
                }
            }
        }
        a = a / PARTES_STATIONIS;
        b = (b + PARTES_STATIONIS - I) / PARTES_STATIONIS;
        b = b > n - I ? n - I : b;
        si (t.genus == ORBIS_TRANSITUS_PONS)
        {
            _pontem_ponere(s, a, b, n, forma->pondus, &t);
        }
        alioquin
        {
            t.x0 = s[a].x;
            t.z0 = s[a].z;
            t.y0 = s[a].y;
            t.x1 = s[b].x;
            t.z1 = s[b].z;
            t.y1 = s[b].y;
        }
        v->transitus[v->transituum++] = t;
        k = b * PARTES_STATIONIS > k ? b * PARTES_STATIONIS : k;
    }
}


/* ==================================================
 * Index
 * ================================================== */

interior s32
_cella (
    f32 v,
    s32 latus)
{
    s32 c = (s32)floor((f64)v / (f64)CELLA);

    redde c < ZEPHYRUM ? ZEPHYRUM : c >= latus ? latus - I : c;
}

interior b32
_indicem_struere (
         Piscina* piscina,
    TerrenumVias* v)
{
    s32 cellae  = v->latus * v->latus;
    s32 summa   = ZEPHYRUM;
    s32 transitus;
    s32 k;

    v->primum = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(cellae + I) * magnitudo(s32), VIII);
    si (!v->primum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k <= cellae; k++)
    {
        v->primum[k] = ZEPHYRUM;
    }
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (k = v->segmentorum - I; k >= ZEPHYRUM; k--)
        {
            constans Segmentum* s = &v->segmenta[k];
            f32 r = TERRENUM_VIAE_SPATIUM + FORMAE[s->genus].dimidium;
            f32 a = s->x - v->x0;
            f32 b = s->z - v->z0;
            s32 x_a = _cella((s->d_x < 0.0f ? a + s->d_x : a) - r,
                v->latus);
            s32 x_b = _cella((s->d_x < 0.0f ? a : a + s->d_x) + r,
                v->latus);
            s32 z_a = _cella((s->d_z < 0.0f ? b + s->d_z : b) - r,
                v->latus);
            s32 z_b = _cella((s->d_z < 0.0f ? b : b + s->d_z) + r,
                v->latus);
            s32 x;
            s32 z;


            per (z = z_a; z <= z_b; z++)
            {
                per (x = x_a; x <= x_b; x++)
                {
                    s32* p = &v->primum[z * v->latus + x];

                    si (transitus == ZEPHYRUM)
                    {
                        (*p)++;
                    }
                    alioquin
                    {
                        v->index[--*p] = k;
                    }
                }
            }
        }
        si (transitus == ZEPHYRUM)
        {
            per (k = ZEPHYRUM; k <= cellae; k++)
            {
                summa         += v->primum[k];
                v->primum[k]  = summa;
            }
            v->index = (s32*)piscina_allocare_ordinatum(piscina,
                (memoriae_index)(summa + I) * magnitudo(s32), VIII);
            si (!v->index)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Vocationes
 * ================================================== */

interior s32
_partes (
    constans OrbisViaePunctum* a)
{
    f32 d_x = (f32)(a[I].x - a->x) / (f32)ORBIS_VIARUM_UNITAS;
    f32 d_z = (f32)(a[I].z - a->z) / (f32)ORBIS_VIARUM_UNITAS;
    s32 n = (s32)ceil(sqrt((f64)(d_x * d_x + d_z * d_z))
        / (f64)STATIO);

    redde n < I ? I : n;
}

TerrenumVias*
terrenum_vias_parare (
                   Piscina* piscina,
    constans TerrenumRegio* regio,
        constans OrbisViae* o,
                       s32  x0,
                       s32  z0,
                       s32  latus)
{
    TerrenumVias* v;
          Statio* stationes;
             s32  summa       = ZEPHYRUM;
             s32  longissima  = ZEPHYRUM;
             s32  k;
             s32  j;

    si (!piscina || !regio || !o || latus < CELLA)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < o->viarum; k++)
    {
        s32 n = I;

        per (j = ZEPHYRUM; j + I < o->viae[k].numerus; j++)
        {
            n += _partes(&o->puncta[o->viae[k].primum + j]);
        }
        summa       += n;
        longissima  = n > longissima ? n : longissima;
    }
    v = (TerrenumVias*)piscina_allocare_ordinatum(piscina,
        magnitudo(TerrenumVias), VIII);
    si (!v)
    {
        redde NIHIL;
    }
    v->x0           = (f32)x0;
    v->z0           = (f32)z0;
    v->latus        = (latus + CELLA - I) / CELLA;
    v->viarum       = o->viarum;
    v->locorum      = ZEPHYRUM;
    v->segmentorum  = ZEPHYRUM;
    v->segmenta = (Segmentum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(summa + I) * magnitudo(Segmentum), VIII);
    v->solum = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(summa + I) * magnitudo(f32), VIII);
    v->via_primum = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(o->viarum + I) * magnitudo(s32), VIII);
    stationes = (Statio*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(longissima + I) * magnitudo(Statio), VIII);
        v->transituum = ZEPHYRUM;
    v->transitus = (TerrenumViaeTransitus*)piscina_allocare_ordinatum(
        piscina, TERRENUM_VIAE_TRANSITUS_MAXIMI
        * magnitudo(TerrenumViaeTransitus), VIII);
    si (   !v->segmenta || !v->solum || !v->via_primum || !stationes
        || !v->transitus)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < o->viarum; k++)
    {
        constans OrbisVia* w      = &o->viae[k];
           constans Forma* forma  = &FORMAE[w->genus];
                      s32  n      = ZEPHYRUM;
                      s32  i;

        v->via_primum[k] = v->segmentorum;
        per (j = ZEPHYRUM; j + I < w->numerus; j++)
        {
            constans OrbisViaePunctum* a = &o->puncta[w->primum + j];
                                  s32  partes =
                                      _partes(a);

            per (i = ZEPHYRUM; i < partes + (j + II == w->numerus);
                i++)
            {
                f32 t = (f32)i / (f32)partes;

                _stationem_ponere(regio, forma, &stationes[n++],
                    ((f32)a->x + (f32)(a[I].x - a->x) * t)
                        / (f32)ORBIS_VIARUM_UNITAS,
                    ((f32)a->z + (f32)(a[I].z - a->z) * t)
                        / (f32)ORBIS_VIARUM_UNITAS);
            }
        }
        si (n < II)
        {
            perge;
        }
        /* bivium: libra non a genere pendet, ut omnes congruant */
        per (i = ZEPHYRUM; i < n; i += n - I)
        {
            Statio* s = &stationes[i];

            si (!s->fixa)
            {
                s->solum = _altitudo_lata(regio, s->x, s->z,
                    FORMAE[ORBIS_VIA_STRATA].dimidium);
                s->y     = s->solum;
                s->fixa  = VERUM;
            }
        }
        _transitus_quaerere(regio, v, stationes, n, forma, w->genus, k);
        _libram_lenire(stationes, n, forma->clivus);
        per (i = ZEPHYRUM; i + I < n; i++)
        {
            constans Statio* a = &stationes[i];
                  Segmentum* s = &v->segmenta[v->segmentorum];
                        f32  q;

            v->solum[v->segmentorum++] = a->solum;
            s->x = a->x;
            s->z = a->z;
            s->d_x = a[I].x - a->x;
            s->d_z = a[I].z - a->z;
            s->y = a->y;
            s->d_y = a[I].y - a->y;
            s->pondus = a->pondus;
            s->d_pondus = a[I].pondus - a->pondus;
            s->genus = (s32)w->genus;
            s->pons = a->pons;
            s->caput_pontis = i > ZEPHYRUM && a[-I].pons;
            s->finis_pontis = a[I].pons;
            q = s->d_x * s->d_x + s->d_z * s->d_z;
            s->inversum = q > 1.0e-6f ? 1.0f / q : 0.0f;
        }
    }
    v->via_primum[o->viarum] = v->segmentorum;
    redde _indicem_struere(piscina, v) ? v : NIHIL;
}

b32
terrenum_vias_quaerere (
       constans vacuum* datum,
                   f32  x,
                   f32  z,
     TerrenumViaeLocus* locus)
{
    constans TerrenumVias* v       = (constans TerrenumVias*)datum;
                      f32  optima  = TERRENUM_VIAE_SPATIUM;
                      f32  a;
                      f32  b;
                      s32  q;
                      s32  k;
                      b32  inventa = FALSUM;

    si (!v || !locus)
    {
        redde FALSUM;
    }
    a = (x - v->x0) / (f32)CELLA;
    b = (z - v->z0) / (f32)CELLA;
    si (   a < 0.0f || b < 0.0f || a >= (f32)v->latus
        || b >= (f32)v->latus)
    {
        redde FALSUM;
    }
    q = (s32)b * v->latus + (s32)a;
    per (k = v->primum[q]; k < v->primum[q + I]; k++)
    {
        constans Segmentum* s = &v->segmenta[v->index[k]];
            constans Forma* f = &FORMAE[s->genus];
        f32 p_x = x - s->x;
        f32 p_z = z - s->z;
        f32 t = (p_x * s->d_x + p_z * s->d_z) * s->inversum;
        f32 d;

        /* ante caput pontis via desinit: ultra id pons ipse est */
        si (   (s->caput_pontis && t < 0.0f)
            || (s->finis_pontis && t > 1.0f))
        {
            perge;
        }
        t    = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        p_x  -= s->d_x * t;
        p_z  -= s->d_z * t;
        d    = (f32)sqrt((f64)(p_x * p_x + p_z * p_z));
        si (d - f->dimidium < optima)
        {
            optima           = d - f->dimidium;
            inventa          = VERUM;
            locus->spatium   = optima;
            locus->a_media   = d;
            locus->dimidium  = f->dimidium;
            locus->altitudo  = s->y + s->d_y * t;
            locus->pondus    = s->pons ? 0.0f : s->pondus
                + s->d_pondus * t;
            locus->genus     = s->pons ? (i32)TERRENUM_VIAE_PONS
                : f->rotae;
            locus->laxamentum = s->pons || s->caput_pontis
                || s->finis_pontis ? PONTIS_LAXAMENTUM : 0.0f;
        }
    }
    redde inventa;
}

b32
terrenum_vias_mensurare (
    constans TerrenumVias* v,
                      s32  index,
                      f32* fossum,
                      f32* aggeratum,
                      f32* clivus)
{
    s32 k;

    si (   !v || index < ZEPHYRUM || index >= v->viarum || !fossum
        || !aggeratum || !clivus)
    {
        redde FALSUM;
    }
    *fossum     = 0.0f;
    *aggeratum  = 0.0f;
    *clivus     = 0.0f;
    per (k = v->via_primum[index]; k < v->via_primum[index + I]; k++)
    {
        constans Segmentum* s = &v->segmenta[k];
                       f32  d = s->y - v->solum[k];
                       f32  c = (f32)fabs((f64)s->d_y)
                           * (f32)sqrt((f64)s->inversum);

        *fossum     = -d > *fossum ? -d : *fossum;
        *aggeratum  = d > *aggeratum ? d : *aggeratum;
        si (s->pondus > 0.0f && s->pondus + s->d_pondus > 0.0f)
        {
            *clivus = c > *clivus ? c : *clivus;
        }
    }
    redde VERUM;
}

constans TerrenumViaeTransitus*
terrenum_vias_transitus (
    constans TerrenumVias* v,
                      s32* numerus)
{
    si (numerus)
    {
        *numerus = v ? v->transituum : ZEPHYRUM;
    }
    redde v && v->transituum > ZEPHYRUM ? v->transitus : NIHIL;
}

s32
terrenum_vias_genus (
    constans TerrenumVias* v,
                      s32  index)
{
    si (   !v || index < ZEPHYRUM || index >= v->viarum
        || v->via_primum[index] >= v->via_primum[index + I])
    {
        redde -I;
    }
    redde v->segmenta[v->via_primum[index]].genus;
}

b32
terrenum_vias_locum_addere (
    TerrenumVias* v,
             f32  x,
             f32  z,
             i32  genus)
{
    si (!v || v->locorum >= (s32)TERRENUM_VIARUM_LOCI_MAXIMI)
    {
        redde FALSUM;
    }
    v->loca[v->locorum].x      = x;
    v->loca[v->locorum].z      = z;
    v->loca[v->locorum].genus  = genus;
    v->locorum++;
    redde VERUM;
}

constans TerrenumViarumLocus*
terrenum_vias_loca (
    constans TerrenumVias* v,
                      s32* numerus)
{
    si (numerus)
    {
        *numerus = v ? v->locorum : ZEPHYRUM;
    }
    redde v && v->locorum > ZEPHYRUM ? v->loca : NIHIL;
}

f32
terrenum_vias_longitudo (
    constans TerrenumVias* v,
                      s32  index)
{
    f32 summa = 0.0f;
    s32 j;

    si (!v || index < ZEPHYRUM || index >= v->viarum)
    {
        redde 0.0f;
    }
    per (j = v->via_primum[index]; j < v->via_primum[index + I]; j++)
    {
        constans Segmentum* s = &v->segmenta[j];

        summa += (f32)sqrt((f64)(s->d_x * s->d_x + s->d_z * s->d_z));
    }
    redde summa;
}

b32
terrenum_vias_iter (
    constans TerrenumVias* v,
                      s32  index,
                      f32  iter,
                      f32* x,
                      f32* z,
                      f32* d_x,
                      f32* d_z,
                      f32* dimidium)
{
    f32 it = 0.0f;
    s32 j;

    si (   !v || index < ZEPHYRUM || index >= v->viarum || iter < 0.0f
        || !x || !z || !d_x || !d_z || !dimidium)
    {
        redde FALSUM;
    }
    per (j = v->via_primum[index]; j < v->via_primum[index + I]; j++)
    {
        constans Segmentum* s = &v->segmenta[j];
        f32 longitudo = (f32)sqrt((f64)(s->d_x * s->d_x + s->d_z
            * s->d_z));

        si (   longitudo > 0.0f && (it + longitudo >= iter
            || (j == v->via_primum[index + I] - I
                && iter < it + longitudo + 0.5f)))
        {
            f32 t = (iter - it) / longitudo;

            t          = t > 1.0f ? 1.0f : t;
            *x         = s->x + s->d_x * t;
            *z         = s->z + s->d_z * t;
            *d_x       = s->d_x / longitudo;
            *d_z       = s->d_z / longitudo;
            *dimidium  = FORMAE[s->genus].dimidium;
            redde VERUM;
        }
        it += longitudo;
    }
    redde FALSUM;
}

b32
terrenum_vias_punctum (
    constans TerrenumVias* v,
                      s32  index,
                      f32  iter,
                      f32* x,
                      f32* z,
                      f32* d_x,
                      f32* d_z)
{
    f32 it = 0.0f;
    s32 j;

    si (   !v || index < ZEPHYRUM || index >= v->viarum || iter < 0.0f
        || !x || !z || !d_x || !d_z)
    {
        redde FALSUM;
    }
    per (j = v->via_primum[index]; j < v->via_primum[index + I]; j++)
    {
        constans Segmentum* s = &v->segmenta[j];
        f32 longitudo = (f32)sqrt((f64)(s->d_x * s->d_x + s->d_z
            * s->d_z));

        si (it + longitudo >= iter && longitudo > 0.0f)
        {
            f32 t = (iter - it) / longitudo;

            *x    = s->x + s->d_x * t;
            *z    = s->z + s->d_z * t;
            *d_x  = s->d_x / longitudo;
            *d_z  = s->d_z / longitudo;
            redde !s->pons && !s->caput_pontis && !s->finis_pontis
                && s->pondus > 0.0f && s->pondus + s->d_pondus > 0.0f;
        }
        it += longitudo;
    }
    redde FALSUM;
}
