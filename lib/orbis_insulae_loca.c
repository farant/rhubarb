/* orbis_insulae_loca.c - vide orbis_insulae_loca.h */
#include "orbis_insulae_loca.h"
#include <math.h>

#define SEMEN_LOCORUM      0x900e
/* cellae: unus locus summum per quadratum */
#define QUADRATUM          IX
/* flumen numeratur a tot cellis collectis */
#define RIVI_AREA          XL
/* cataracta: lapsus per tot cellas viae mensuratur */
#define FENESTRA_CASUS     V
#define CATARACTAE_SUMMAE  VI
/* cellae inter cataractas */
#define CATARACTAE_SPATIUM XVI
#define CATARACTAE_AREA    CC
/* quadratum circa locum formulae ubi flumen quaeritur, cellae */
#define FLUMINIS_LATUS     XXV
#define AREA_SUMMA         MM
#define LAPSUS_MINIMUS     (VI * FIXUS_UNUM)
#define LAPSUS_SUMMUS      (XXX * FIXUS_UNUM)
/* unitates */
#define DORSI_MINIMUM      V
/* radius anuli quocum locus comparatur ut dorsum sit */
#define DORSI_RADIUS       IV
/* quota pars locorum idoneorum formam fert */
#define PINNARUM_PARS      (FIXUS_UNUM * III / X)
#define IUGORUM_PARS       (FIXUS_UNUM * VII / X)

/* GRANITUM, cellae: unus locus summum per quadratum */
#define QUADRATUM_MONTIS   XV
#define QUADRATUM_COLLIS   XII
/* pes tholi; acus angustiores */
#define PES_MONTIS         IV
#define PES_COLLIS         II
/* rivus hinc magnus: moles in eo non stat, sed vallis eius eum sectum
 * facit */
#define FLUMINIS_AREA      CD
#define VALLIS_RADIUS      XI
/* unitates: quanto vallis infra locum iaceat ut tholus secetur */
#define VALLIS_PROFUNDUM   LXX
#define COLLIS_MINIMUM     IV
/* granum supra hoc: crista */
#define CRISTAE_GRANUM     (FIXUS_UNUM * LXXX / C)
/* quota pars locorum idoneorum formam fert */
#define ACUUM_PARS         (FIXUS_UNUM * IX / X)
#define DIMIDIORUM_PARS    (FIXUS_UNUM * VI / X)
#define THOLORUM_PARS      (FIXUS_UNUM * V / X)
#define STRUUM_PARS        (FIXUS_UNUM * VI / X)
/* cellae inter medias moles: vultus montis inter eas manet */
#define MONTIUM_SPATIUM    XX
#define COLLIUM_SPATIUM    XII

nomen structura {
    constans OrbisInsula* insula;
      constans OrbisAqua* aqua;
                     s32  latus;
                     i32  semen;
        OrbisInsulaLocus* loca;
                     s32  capacitas;
                     s32  numerus;
} Quaestor;

interior b32
_intra (
    constans Quaestor* q,
                  s32  c_x,
                  s32  c_z)
{
    redde c_x >= ZEPHYRUM && c_z >= ZEPHYRUM && c_x < q->latus
        && c_z < q->latus;
}

interior f32
_mundi (
    s32 origo,
    s32 cella)
{
    redde ((f32)(origo + cella) + 0.5f) * (f32)ORBIS_CELLA;
}

/* cella aqua stante aut rivo tacta */
interior b32
_uda (
    constans OrbisAqua* a,
                   s32  k)
{
    redde a->lacus[k] != ZEPHYRUM || a->aqua[k] > a->altitudo[k]
        || a->area[k] >= RIVI_AREA;
}

/* ==================================================
 * Cataractae
 * ================================================== */

/* cella quae in 'k' fluit, areae maximae; -I si fons est */
interior s32
_supra (
    constans Quaestor* q,
                  s32  k)
{
    constans OrbisAqua* a       = q->aqua;
                   s32  optima  = -I;
                   s32  d_x;
                   s32  d_z;

    per (d_z = -I; d_z <= I; d_z++)
    {
        per (d_x = -I; d_x <= I; d_x++)
        {
            s32 c_x = k % q->latus + d_x;
            s32 c_z = k / q->latus + d_z;
            s32 v   = c_z * q->latus + c_x;
            s32 e_x;
            s32 e_z;

            si (   (d_x == ZEPHYRUM && d_z == ZEPHYRUM)
                || !_intra(q, c_x, c_z)
                || a->fluxus[v] == (i8)ORBIS_FLUXUS_NULLUS)
            {
                perge;
            }
            orbis_fluxus_vicinus((s32)a->fluxus[v], &e_x, &e_z);
            si (   e_x == -d_x && e_z == -d_z
                && a->area[v] >= RIVI_AREA
                && (optima < ZEPHYRUM || a->area[v] > a->area[optima]))
            {
                optima = v;
            }
        }
    }
    redde optima;
}

/* via FENESTRA_CASUS cellarum a 'k' adversus aquam: tota in schisto,
 * nusquam lacus? */
interior b32
_viam_legere (
    constans Quaestor* q,
                  s32  k,
                  s32  via[FENESTRA_CASUS])
{
    s32 i;

    per (i = ZEPHYRUM; i < FENESTRA_CASUS; i++)
    {
        si (   k < ZEPHYRUM
            || (s32)q->insula->saxum[k] != ORBIS_SAXUM_SCHISTUS
            || q->aqua->lacus[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
        via[i]  = k;
        k       = _supra(q, k);
    }
    redde VERUM;
}

/* aliquid iam electum intra tot cellas? */
interior b32
_vicina (
    constans Quaestor* q,
                  f32  x,
                  f32  z,
                  s32  cellae)
{
    f32 spatium = (f32)(cellae * ORBIS_CELLA);
    s32 i;

    per (i = ZEPHYRUM; i < q->numerus; i++)
    {
        f32 d_x = q->loca[i].x - x;
        f32 d_z = q->loca[i].z - z;

        si (d_x * d_x + d_z * d_z < spatium * spatium)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* cataracta cuius imum 'k' est: pretium eius, ZEPHYRUM si nulla */
interior s64
_aestimare (
    constans Quaestor* q,
                  s32  k,
     OrbisInsulaLocus* l)
{
    constans OrbisAqua* a = q->aqua;
                   s32  via[FENESTRA_CASUS];
                   s32  imum;
                   s32  med;
                   s32  summ;
                   s64  lapsus;
                   f32  d_x;
                   f32  d_z;
                   f32  d;

    si (a->area[k] < CATARACTAE_AREA || !_viam_legere(q, k, via))
    {
        redde ZEPHYRUM;
    }
    imum    = via[ZEPHYRUM];
    med     = via[FENESTRA_CASUS / II];
    summ    = via[FENESTRA_CASUS - I];
    lapsus  = (s64)a->aqua[summ] - a->aqua[imum];
    d_x     = (f32)(imum % q->latus - summ % q->latus);
    d_z     = (f32)(imum / q->latus - summ / q->latus);
    d       = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    l->x    = _mundi(a->x0, med % q->latus);
    l->z    = _mundi(a->z0, med / q->latus);
    /* via in se rediens (d parva) cataractam rectam non fert */
    si (   lapsus < LAPSUS_MINIMUS || d < 2.5f
        || _vicina(q, l->x, l->z, CATARACTAE_SPATIUM))
    {
        redde ZEPHYRUM;
    }
    l->genus      = ORBIS_LOCUS_CATARACTA;
    l->cursus_x   = d_x / d;
    l->cursus_z   = d_z / d;
    l->longitudo  = d * (f32)ORBIS_CELLA;
    l->latitudo   = 0.0f;
    l->altitudo   = (f32)lapsus / (f32)FIXUS_UNUM;
    l->imum       = (f32)a->aqua[imum] / (f32)FIXUS_UNUM;
    l->area       = a->area[k];
    l->semen      = q->semen + (i32)med;
    /* aqua multa et lapsus altus; neuter ultra finem auget */
    redde (lapsus > LAPSUS_SUMMUS ? LAPSUS_SUMMUS : lapsus)
        * (a->area[k] > AREA_SUMMA ? AREA_SUMMA : a->area[k]);
}

/* flumen insulae ipsum (a iugo in mare per saxa omnia): cataracta eius
 * prima eligitur, etiamsi alibi maiores sunt. A loco formulae infra
 * montem ad fontem quaeritur: aqua a formula paulum aberrat */
interior vacuum
_cataractam_fluminis (
    Quaestor* q)
{
    constans OrbisAqua* a       = q->aqua;
                   s64  optimum = ZEPHYRUM;
                   s32  medium_x = q->insula->forma.flumen[II].x
                       / ORBIS_INSULAE_MINUTA - a->x0;
                   s32  medium_z = q->insula->forma.flumen[II].z
                       / ORBIS_INSULAE_MINUTA - a->z0;
                   s32  k       = -I;
                   s32  gressus = ZEPHYRUM;
                   s32  i;

    per (i = ZEPHYRUM; i < FLUMINIS_LATUS * FLUMINIS_LATUS; i++)
    {
        s32 c_x = medium_x + i % FLUMINIS_LATUS - FLUMINIS_LATUS / II;
        s32 c_z = medium_z + i / FLUMINIS_LATUS - FLUMINIS_LATUS / II;
        s32 v   = c_z * q->latus + c_x;

        si (   _intra(q, c_x, c_z) && a->lacus[v] != ORBIS_MARE
            && (k < ZEPHYRUM || a->area[v] > a->area[k]))
        {
            k = v;
        }
    }
    dum (k >= ZEPHYRUM && gressus < q->latus * q->latus)
    {
        OrbisInsulaLocus hic;
                     s64 pretium = _aestimare(q, k, &hic);

        si (pretium > optimum)
        {
            optimum              = pretium;
            q->loca[q->numerus]  = hic;
        }
        k = _supra(q, k);
        gressus++;
    }
    si (optimum > ZEPHYRUM)
    {
        q->numerus++;
    }
}

interior vacuum
_cataractas_quaerere (
    Quaestor* q)
{
    _cataractam_fluminis(q);
    dum (q->numerus < CATARACTAE_SUMMAE && q->numerus < q->capacitas)
    {
        s64 optimum = ZEPHYRUM;
        s32 k;

        per (k = ZEPHYRUM; k < q->latus * q->latus; k++)
        {
            OrbisInsulaLocus hic;
                         s64 pretium = _aestimare(q, k, &hic);

            si (pretium > optimum)
            {
                optimum              = pretium;
                q->loca[q->numerus]  = hic;
            }
        }
        si (optimum == ZEPHYRUM)
        {
            redde;
        }
        q->numerus++;
    }
}

/* ==================================================
 * Pinnae et iuga
 * ================================================== */

/* quantum cella supra anulum vicinum eminet, unitates fixae */
interior s32
_eminentia (
    constans Quaestor* q,
                  s32  c_x,
                  s32  c_z)
{
    s64 summa   = ZEPHYRUM;
    s32 numerus = ZEPHYRUM;
    s32 d_x;
    s32 d_z;

    per (d_z = -DORSI_RADIUS; d_z <= DORSI_RADIUS; d_z++)
    {
        per (d_x = -DORSI_RADIUS; d_x <= DORSI_RADIUS; d_x++)
        {
            s32 r = d_x * d_x + d_z * d_z;

            si (   r > DORSI_RADIUS * DORSI_RADIUS
                || r <= (DORSI_RADIUS - I) * (DORSI_RADIUS - I)
                || !_intra(q, c_x + d_x, c_z + d_z))
            {
                perge;
            }
            summa += q->aqua->altitudo[(c_z + d_z) * q->latus + c_x
                + d_x];
            numerus++;
        }
    }
    redde numerus == ZEPHYRUM ? ZEPHYRUM
        : q->aqua->altitudo[c_z * q->latus + c_x]
        - (s32)(summa / numerus);
}

/* area rectangula circa locum: tota sicca, tota in schisto, solum
 * paene aequum? 'lata' dimidia latitudo est. Latitudinem et imum
 * scribit */
interior b32
_area_idonea (
            constans Quaestor* q,
             OrbisInsulaLocus* l,
                          f32  lata,
                          f32  discrimen)
{
    f32 dimidia = l->longitudo * 0.5f;
    f32 imum    = 0.0f;
    f32 summum  = 0.0f;
    s32 i;
    s32 j;

    per (i = -II; i <= II; i++)
    {
        per (j = -I; j <= I; j++)
        {
            f32 s   = dimidia * (f32)i * 0.5f;
            f32 t   = lata * (f32)j;
            f32 x   = l->x + l->cursus_x * s - l->cursus_z * t;
            f32 z   = l->z + l->cursus_z * s + l->cursus_x * t;
            s32 c_x = (s32)floor((f64)x / (f64)ORBIS_CELLA)
                - q->aqua->x0;
            s32 c_z = (s32)floor((f64)z / (f64)ORBIS_CELLA)
                - q->aqua->z0;
            f32 y;

            si (   !_intra(q, c_x, c_z)
                || _uda(q->aqua, c_z * q->latus + c_x)
                || orbis_insulae_schistus_in(q->insula, x, z) < 4.0f)
            {
                redde FALSUM;
            }
            y = orbis_aquae_solum_in(q->aqua, x, z);
            si (i == -II && j == -I)
            {
                imum    = y;
                summum  = y;
            }
            imum    = y < imum ? y : imum;
            summum  = y > summum ? y : summum;
        }
    }
    l->imum      = imum;
    l->latitudo  = lata * 2.0f;
    redde summum - imum <= discrimen;
}

interior vacuum
_stantia_quaerere (
    Quaestor* q)
{
    s32 quadrata = q->latus / QUADRATUM;
    s32 k;

    per (k = ZEPHYRUM; k < quadrata * quadrata
        && q->numerus < q->capacitas; k++)
    {
        OrbisInsulaLocus l;
                     s32 optima     = -I;
                     s32 eminentia  = ZEPHYRUM;
                     s32 c_x;
                     s32 c_z;
                     s32 i;
                     f32 magnitudinis;
                     f32 lata;

        /* cella quadrati maxime eminens in schisto; margo I cellae
         * vacat ne vicini se tangant */
        per (i = ZEPHYRUM; i < (QUADRATUM - II) * (QUADRATUM - II);
            i++)
        {
            s32 e;

            c_x = (k % quadrata) * QUADRATUM + I + i % (QUADRATUM - II);
            c_z = (k / quadrata) * QUADRATUM + I + i / (QUADRATUM - II);
            si (   (s32)q->insula->saxum[c_z * q->latus + c_x]
                    != ORBIS_SAXUM_SCHISTUS
                || _uda(q->aqua, c_z * q->latus + c_x))
            {
                perge;
            }
            e = _eminentia(q, c_x, c_z);
            si (optima < ZEPHYRUM || e > eminentia)
            {
                optima     = c_z * q->latus + c_x;
                eminentia  = e;
            }
        }
        si (optima < ZEPHYRUM)
        {
            perge;
        }
        c_x           = optima % q->latus;
        c_z           = optima / q->latus;
        magnitudinis  = (f32)fixus_fortuitum((i32)c_x, (i32)c_z,
            q->semen)
            / (f32)FIXUS_UNUM;
        l.x           = _mundi(q->aqua->x0, c_x);
        l.z           = _mundi(q->aqua->z0, c_z);
        l.area        = ZEPHYRUM;
        l.semen       = q->semen + (i32)optima;
        /* rara: forma quaeque nota loci est, non tapete */
        si (fixus_fortuitum((i32)c_x, (i32)c_z, q->semen + I)
            > (eminentia >= DORSI_MINIMUM * FIXUS_UNUM
                ? PINNARUM_PARS : IUGORUM_PARS))
        {
            perge;
        }
        si (!orbis_insulae_cursus_in(q->insula, l.x, l.z, &l.cursus_x,
            &l.cursus_z))
        {
            perge;
        }
        si (eminentia >= DORSI_MINIMUM * FIXUS_UNUM)
        {
            l.genus      = ORBIS_LOCUS_PINNAE;
            l.longitudo  = 20.0f + 22.0f * magnitudinis;
            l.altitudo   = 10.0f + 12.0f * magnitudinis;
            lata         = 9.0f;
        }
        alioquin
        {
            l.genus      = ORBIS_LOCUS_IUGUM;
            l.longitudo  = 44.0f + 40.0f * magnitudinis;
            l.altitudo   = 10.0f + 9.0f * magnitudinis;
            lata         = 14.0f;
        }
        /* solum inclinatius quam forma celare potest: nihil */
        si (_area_idonea(q, &l, lata, l.altitudo * 0.9f))
        {
            q->loca[q->numerus++] = l;
        }
    }
}

/* FALSUM si argumentum deest aut fenestrae diversae sunt */
interior b32
_quaestorem_parare (
                Quaestor* q,
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas)
{
    si (   !insula || !aqua || !loca || capacitas <= ZEPHYRUM
        || aqua->x0 != insula->campus.x0
        || aqua->z0 != insula->campus.z0
        || aqua->latus != insula->campus.latus)
    {
        redde FALSUM;
    }
    q->insula     = insula;
    q->aqua       = aqua;
    q->latus      = aqua->latus;
    q->semen      = insula->semen + SEMEN_LOCORUM;
    q->loca       = loca;
    q->capacitas  = capacitas;
    q->numerus    = ZEPHYRUM;
    redde VERUM;
}

s32
orbis_insulae_loca_schisti (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas)
{
    Quaestor q;

    si (!_quaestorem_parare(&q, insula, aqua, loca, capacitas))
    {
        redde ZEPHYRUM;
    }
    _cataractas_quaerere(&q);
    _stantia_quaerere(&q);
    redde q.numerus;
}

/* ==================================================
 * Granitum
 * ================================================== */

/* discus radii 'radius' cellarum: totus in saxo dato, siccus, sine
 * flumine magno? Solum infimum et summum scribuntur */
interior b32
_discum_legere (
    constans Quaestor* q,
                  s32  c_x,
                  s32  c_z,
                  s32  radius,
                  s32  saxum,
                  s32* imum,
                  s32* summum)
{
    constans OrbisAqua* a = q->aqua;
                   s32  d_x;
                   s32  d_z;

    *imum    = a->altitudo[c_z * q->latus + c_x];
    *summum  = *imum;
    per (d_z = -radius; d_z <= radius; d_z++)
    {
        per (d_x = -radius; d_x <= radius; d_x++)
        {
            s32 v = (c_z + d_z) * q->latus + c_x + d_x;

            si (d_x * d_x + d_z * d_z > radius * radius)
            {
                perge;
            }
            si (   !_intra(q, c_x + d_x, c_z + d_z)
                || (s32)q->insula->saxum[v] != saxum
                || a->lacus[v] != ZEPHYRUM
                || a->area[v] >= FLUMINIS_AREA)
            {
                redde FALSUM;
            }
            *imum    = a->altitudo[v] < *imum ? a->altitudo[v] : *imum;
            *summum  = a->altitudo[v] > *summum ? a->altitudo[v]
                : *summum;
        }
    }
    redde VERUM;
}

/* flumen proximum in valle alta infra locum: cursus ad id. FALSUM si
 * nulla vallis talis est */
interior b32
_vallem_quaerere (
    constans Quaestor* q,
                  s32  c_x,
                  s32  c_z,
                  f32* cursus_x,
                  f32* cursus_z)
{
    constans OrbisAqua* a       = q->aqua;
                   s32  hic     = a->altitudo[c_z * q->latus + c_x];
                   s32  optimum = VALLIS_RADIUS * VALLIS_RADIUS + I;
                   s32  d_x;
                   s32  d_z;

    per (d_z = -VALLIS_RADIUS; d_z <= VALLIS_RADIUS; d_z++)
    {
        per (d_x = -VALLIS_RADIUS; d_x <= VALLIS_RADIUS; d_x++)
        {
            s32 r = d_x * d_x + d_z * d_z;
            s32 v = (c_z + d_z) * q->latus + c_x + d_x;

            si (   r < optimum && _intra(q, c_x + d_x, c_z + d_z)
                && a->area[v] >= FLUMINIS_AREA
                && hic - a->altitudo[v] >= VALLIS_PROFUNDUM
                    * FIXUS_UNUM)
            {
                f32 d = (f32)sqrt((f64)r);

                optimum    = r;
                *cursus_x  = (f32)d_x / d;
                *cursus_z  = (f32)d_z / d;
            }
        }
    }
    redde optimum <= VALLIS_RADIUS * VALLIS_RADIUS;
}

/* vector unitarius ex semine, sine functionibus angulorum: machinae
 * omnes eundem dant */
interior vacuum
_cursum_fortuitum (
    i32  semen,
    f32* cursus_x,
    f32* cursus_z)
{
    f32 x = (f32)fixus_fortuitum(semen, 3u, 5u) / (f32)FIXUS_UNUM
        - 0.5f;
    f32 z = (f32)fixus_fortuitum(semen, 7u, 11u) / (f32)FIXUS_UNUM
        - 0.5f;
    f32 d = (f32)sqrt((f64)(x * x + z * z));

    si (d < 0.01f)
    {
        x = 1.0f;
        z = 0.0f;
        d = 1.0f;
    }
    *cursus_x  = x / d;
    *cursus_z  = z / d;
}

/* cacumen montis: quae moles hic naturaliter stat? */
interior vacuum
_montem_formare (
    constans Quaestor* q,
                  s32  c_x,
                  s32  c_z,
                  f32  relevum,
     OrbisInsulaLocus* l)
{
    s32 k   = c_z * q->latus + c_x;
    f32 m   = (f32)fixus_fortuitum(l->semen, 13u, 17u)
        / (f32)FIXUS_UNUM;
    f32 pes = (f32)(PES_MONTIS * ORBIS_CELLA * II);

    si (   q->insula->granum[k] >= CRISTAE_GRANUM
        && orbis_insulae_cursus_in(q->insula, l->x, l->z, &l->cursus_x,
            &l->cursus_z))
    {
        l->genus      = ORBIS_LOCUS_ACUS;
        l->latitudo   = pes * (0.55f + 0.2f * m);
        l->longitudo  = l->latitudo * 1.4f;
        l->altitudo   = relevum + 60.0f + 50.0f * m;
        redde;
    }
    l->latitudo   = pes * (0.9f + 0.25f * m);
    l->longitudo  = l->latitudo * 1.25f;
    l->altitudo   = relevum + 32.0f + 30.0f * m;
    si (_vallem_quaerere(q, c_x, c_z, &l->cursus_x, &l->cursus_z))
    {
        /* planum sectum altum esse decet */
        l->genus     = ORBIS_LOCUS_DIMIDIUS;
        l->altitudo  += 20.0f;
        redde;
    }
    l->genus = ORBIS_LOCUS_THOLUS;
    _cursum_fortuitum(l->semen, &l->cursus_x, &l->cursus_z);
}

interior vacuum
_collem_formare (
                 f32  relevum,
    OrbisInsulaLocus* l)
{
    f32 m = (f32)fixus_fortuitum(l->semen, 13u, 17u) / (f32)FIXUS_UNUM;

    l->genus      = ORBIS_LOCUS_STRUES;
    l->longitudo  = 24.0f + 26.0f * m;
    l->latitudo   = 10.0f + 9.0f * m;
    l->altitudo   = relevum + 11.0f + 9.0f * m;
    _cursum_fortuitum(l->semen, &l->cursus_x, &l->cursus_z);
}

/* cacumina saxi dati quae formam generis dati ferunt, unum summum per
 * quadratum */
interior vacuum
_cacumina_quaerere (
    Quaestor* q,
         s32  saxum,
         s32  quadratum,
         s32  pes,
         s32  minimum,
         i32  genus,
         s32  pars,
         s32  spatium)
{
    s32 quadrata = q->latus / quadratum;
    s32 k;

    per (k = ZEPHYRUM; k < quadrata * quadrata
        && q->numerus < q->capacitas; k++)
    {
        OrbisInsulaLocus l;
                     s32 optima     = -I;
                     s32 eminentia  = minimum * FIXUS_UNUM - I;
                     s32 margo      = pes / II;
                     s32 series     = quadratum - II * margo;
                     s32 imum       = ZEPHYRUM;
                     s32 summum     = ZEPHYRUM;
                     s32 i;

        per (i = ZEPHYRUM; i < series * series; i++)
        {
            s32 c_x = (k % quadrata) * quadratum + margo + i % series;
            s32 c_z = (k / quadrata) * quadratum + margo + i / series;
            s32 v   = c_z * q->latus + c_x;
            s32 e;

            si (   (s32)q->insula->saxum[v] != saxum
                || _uda(q->aqua, v))
            {
                perge;
            }
            e = _eminentia(q, c_x, c_z);
            si (   e > eminentia && _discum_legere(q, c_x, c_z, pes,
                    saxum, &imum, &summum))
            {
                optima     = v;
                eminentia  = e;
            }
        }
        si (optima < ZEPHYRUM)
        {
            perge;
        }
        l.x      = _mundi(q->aqua->x0, optima % q->latus);
        l.z      = _mundi(q->aqua->z0, optima / q->latus);
        l.area   = ZEPHYRUM;
        l.semen  = q->semen + (i32)optima;
        /* imum et summum loci ELECTI, non ultimi temptati */
        si (   fixus_fortuitum(l.semen, 19u, 23u) > pars
            || _vicina(q, l.x, l.z, spatium)
            || !_discum_legere(q, optima % q->latus, optima / q->latus,
                pes, saxum, &imum, &summum))
        {
            perge;
        }
        l.imum = (f32)imum / (f32)FIXUS_UNUM;
        si (saxum == ORBIS_SAXUM_GRANITUM)
        {
            _montem_formare(q, optima % q->latus, optima / q->latus,
                (f32)(summum - imum) / (f32)FIXUS_UNUM, &l);
        }
        alioquin
        {
            _collem_formare((f32)(summum - imum) / (f32)FIXUS_UNUM,
                &l);
        }
        si (l.genus == genus)
        {
            q->loca[q->numerus++] = l;
        }
    }
}

s32
orbis_insulae_loca_graniti (
    constans OrbisInsula* insula,
      constans OrbisAqua* aqua,
        OrbisInsulaLocus* loca,
                     s32  capacitas)
{
    Quaestor q;

    si (!_quaestorem_parare(&q, insula, aqua, loca, capacitas))
    {
        redde ZEPHYRUM;
    }
    /* rariores prius: tholi, ubique apti, locum eorum ne occupent */
    _cacumina_quaerere(&q, ORBIS_SAXUM_GRANITUM, QUADRATUM_MONTIS,
        PES_MONTIS, DORSI_MINIMUM, ORBIS_LOCUS_ACUS, ACUUM_PARS,
        MONTIUM_SPATIUM);
    _cacumina_quaerere(&q, ORBIS_SAXUM_GRANITUM, QUADRATUM_MONTIS,
        PES_MONTIS, DORSI_MINIMUM, ORBIS_LOCUS_DIMIDIUS,
        DIMIDIORUM_PARS, MONTIUM_SPATIUM);
    _cacumina_quaerere(&q, ORBIS_SAXUM_GRANITUM, QUADRATUM_MONTIS,
        PES_MONTIS, DORSI_MINIMUM, ORBIS_LOCUS_THOLUS, THOLORUM_PARS,
        MONTIUM_SPATIUM);
    _cacumina_quaerere(&q, ORBIS_SAXUM_FUNDUS, QUADRATUM_COLLIS,
        PES_COLLIS, COLLIS_MINIMUM, ORBIS_LOCUS_STRUES, STRUUM_PARS,
        COLLIUM_SPATIUM);
    redde q.numerus;
}

constans character*
orbis_loci_titulus (
    i32 genus)
{
    hic_manens constans character* constans TITULI[] = {
        "cataracta", "pinnae", "iugum", "acus", "dimidius", "tholus",
        "strues"
    };

    redde genus < ORBIS_LOCORUM_GENERA ? TITULI[genus] : NIHIL;
}
