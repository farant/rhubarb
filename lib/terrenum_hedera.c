/* terrenum_hedera.c - vide terrenum_hedera.h */
#include "terrenum_hedera.h"
#include "terrenum_tofus.h"
#include "fixus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define RIVUS_SEDIS     811u
#define RIVUS_FOLII     821u
#define RIVUS_CAMPI     823u
#define RIVUS_ASCENSUS  827u
#define RIVUS_MUSCI     829u

#define SPATIUM         0.25f   /* inter sedes foliorum */
#define FOLIUM          0.25f
#define FOLIUM_ANTE     0.06f
#define MUSCUS_ANTE     0.045f
#define ASCENSUS        15.0f   /* altissima hedera supra pedem */
#define PRAERUPTUM      0.80f   /* normalis.y: infra hanc paries */
#define IACENS          0.80f
#define PES             5.0f    /* quam longe a pariete situs legatur */
#define ANGULI_FOLII    V

/* situs per quadrata lata: novem altitudines pro quoque triangulo
 * nimis constant */
#define QUADRATUM       4.0f
#define MEMORIA_SITUS   LXIV

/* folium a via ostii tantum distat: facies praecisa et latera nuda */
#define FOLIA_AB_OSTIO  0.6f

nomen structura {
    s32 x;
    s32 z;
    f32 situs;
    b32 plena;
} SitusNotus;

nomen structura {
    constans TerrenumRegio* regio;
                   Piscina* piscina;
              TerrenumUmor* exitus;
                       i32  capacitas;
                       i32  semen;
 constans TerrenumApertura* aperturae;
                       i32  aperturarum;
                       b32  fracta;
                SitusNotus  noti[MEMORIA_SITUS];
} Opus;

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus lenis, 0 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 ix   = (s32)floor((f64)x);
    s32 i_z  = (s32)floor((f64)z);
    f32 u    = x - (f32)ix;
    f32 v    = z - (f32)i_z;
    f32 a    = _fortuna(ix, i_z, rivus, semen);
    f32 b    = _fortuna(ix + I, i_z, rivus, semen);
    f32 d    = _fortuna(ix, i_z + I, rivus, semen);
    f32 e    = _fortuna(ix + I, i_z + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde a + (d - a) * v;
}

/* clausura quadrati in quo punctum iacet, 0 .. 1 */
interior f32
_clausum (
    Opus* o,
     f32  x,
     f32  z)
{
           s32  q_x = (s32)floor((f64)(x / QUADRATUM));
           s32  q_z = (s32)floor((f64)(z / QUADRATUM));
    SitusNotus* q  = &o->noti[((i32)q_x * VII + (i32)q_z * XXXI)
        % MEMORIA_SITUS];

    si (!q->plena || q->x != q_x || q->z != q_z)
    {
        q->x      = q_x;
        q->z      = q_z;
        q->plena  = VERUM;
        q->situs  = terrenum_situs(o->regio,
            ((f32)q_x + 0.5f) * QUADRATUM, ((f32)q_z
                + 0.5f) * QUADRATUM);
        q->situs  = q->situs < 0.0f ? 0.0f : q->situs;
    }
    redde q->situs;
}

interior b32
_spatium (
    Opus* o,
     i32  numerus)
{
          TerrenumUmor* e     = o->exitus;
                   i32  nova  = o->capacitas;
    StereometriaVector* anguli;
                    i8* genera;

    si (o->fracta)
    {
        redde FALSUM;
    }
    si (e->triangula + numerus <= o->capacitas)
    {
        redde VERUM;
    }
    dum (nova < e->triangula + numerus)
    {
        nova = nova ? nova * II : DXII;
    }
    anguli  = (StereometriaVector*)piscina_allocare(o->piscina,
        (memoriae_index)nova * III * magnitudo(StereometriaVector));
    genera  = (i8*)piscina_allocare(o->piscina, (memoriae_index)nova);
    si (!anguli || !genera)
    {
        o->fracta = VERUM;
        redde FALSUM;
    }
    si (e->triangula > ZEPHYRUM)
    {
        memcpy(anguli, e->anguli, (memoriae_index)e->triangula * III
            * magnitudo(StereometriaVector));
        memcpy(genera, e->genera, (memoriae_index)e->triangula);
    }
    e->anguli     = anguli;
    e->genera     = genera;
    o->capacitas  = nova;
    redde VERUM;
}

interior vacuum
_triangulum_addere (
                  Opus* o,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
                    i8  genus)
{
    StereometriaVector* t;

    si (!_spatium(o, I))
    {
        redde;
    }
    t = o->exitus->anguli + o->exitus->triangula * III;
    t[ZEPHYRUM] = a;
    t[I] = b;
    t[II] = c;
    o->exitus->genera[o->exitus->triangula++] = genus;
}

/* folium in pariete: apex deorsum fere, lobi duo, paulum a petra
 * surgens */
interior vacuum
_folium_struere (
                  Opus* o,
    StereometriaVector  sedes,
    StereometriaVector  n,
                   s32  a,
                   s32  b)
{
    /* (infra, latus, ante) in partibus folii, contra horologium ab
     * extra spectanti */
    hic_manens constans f32 FORMA[ANGULI_FOLII][III] = {
        { 1.0f, 0.0f, 0.15f }, { 0.25f, 0.62f, 0.10f },
        { -0.45f, 0.40f, 0.0f }, { -0.45f, -0.40f, 0.0f },
        { 0.25f, -0.62f, 0.10f }
    };
    StereometriaVector sursum = stereometria_vector(0.0f, 1.0f, 0.0f);
    StereometriaVector latus  = stereometria_normalizare(
        stereometria_crux(sursum, n));
    StereometriaVector infra  = stereometria_crux(latus, n);
    StereometriaVector p[ANGULI_FOLII];
                   f32 sors   = _fortuna(a, b, RIVUS_FOLII, o->semen);
                   f32 gyrus  = 1.6f * (_fortuna(b, a, RIVUS_FOLII,
                       o->semen) - 0.5f);
                   f32 c = (f32)cos((f64)gyrus);
                   f32 s = (f32)sin((f64)gyrus);
                   f32 m = FOLIUM * (0.70f + 0.65f * sors);
                    i8 genus  = (i8)(sors > 0.84f
                        ? TERRENUM_UMOR_HEDERA_CLARA
                        : _fortuna(a + b, a - b, RIVUS_FOLII, o->semen)
                           < 0.55f ? TERRENUM_UMOR_HEDERA
                        : TERRENUM_UMOR_HEDERA_OBSCURA);
                   i32 k;

    si (infra.y > 0.0f)
    {
        infra = stereometria_scalare(infra, -1.0f);
        latus = stereometria_scalare(latus, -1.0f);
    }
    sedes = stereometria_addere(sedes, stereometria_scalare(n,
        FOLIUM_ANTE + 0.05f * sors));
    per (k = ZEPHYRUM; k < ANGULI_FOLII; k++)
    {
        f32 i = m * (c * FORMA[k][ZEPHYRUM] - s * FORMA[k][I]);
        f32 l = m * (s * FORMA[k][ZEPHYRUM] + c * FORMA[k][I]);

        p[k] = stereometria_addere(sedes, stereometria_addere(
            stereometria_scalare(infra, i), stereometria_addere(
                stereometria_scalare(latus, l),
                stereometria_scalare(n, m * FORMA[k][II]))));
    }
    per (k = I; k + I < ANGULI_FOLII; k++)
    {
        StereometriaVector q = stereometria_crux(
            stereometria_subtrahere(p[k], p[ZEPHYRUM]),
            stereometria_subtrahere(p[k + I], p[ZEPHYRUM]));

        si (stereometria_productum(q, n) >= 0.0f)
        {
            _triangulum_addere(o, p[ZEPHYRUM], p[k], p[k + I], genus);
        }
        alioquin
        {
            _triangulum_addere(o, p[ZEPHYRUM], p[k + I], p[k], genus);
        }
    }
}

/* quam densa hedera in puncto parietis, 0 .. 1 */
interior f32
_densitas (
                  Opus* o,
    StereometriaVector  p,
    StereometriaVector  n)
{
    f32 l = (f32)sqrt((f64)(n.x * n.x + n.z * n.z));
    f32 p_x;
    f32 p_z;
    f32 supra;
    f32 clausum;
    f32 campus;
    f32 ascensus;

    si (l < 0.01f)
    {
        redde 0.0f;
    }
    p_x      = p.x + n.x / l * PES;
    p_z      = p.z + n.z / l * PES;
    clausum  = _clausum(o, p_x, p_z);
    si (clausum < 0.05f)
    {
        redde 0.0f;
    }
    clausum   = clausum > 0.5f ? 1.0f : clausum * 2.0f;
    /* fasciae erectae: campus secundum locum horizontalem solum */
    campus    = _strepitus(p.x / 6.0f, p.z / 6.0f, RIVUS_CAMPI,
        o->semen);
    campus    = (campus - 0.28f) / 0.14f;
    ascensus  = ASCENSUS * (0.15f + 0.85f * _strepitus(p.x / 2.3f,
        p.z / 2.3f, RIVUS_ASCENSUS, o->semen));
    supra   = p.y - terrenum_altitudo(o->regio, p_x, p_z);
    campus  = campus > 1.0f ? 1.0f : campus;
    si (campus <= 0.0f)
    {
        redde 0.0f;
    }
    ascensus  *= campus * clausum;
    supra     = (ascensus - supra) / 2.0f;
    redde supra < 0.0f ? 0.0f : (supra > 1.0f ? 1.0f : supra);
}

/* sedes foliorum quae in triangulo (in planum xy aut zy proiecto)
 * iacent */
interior vacuum
_parietem_vestire (
                           Opus* o,
    constans StereometriaVector* t,
             StereometriaVector  n)
{
    b32 per_x = n.z * n.z > n.x * n.x;
    f32 u[III];
    f32 area;
    f32 imum_u    = 1.0e9f;
    f32 summum_u  = -1.0e9f;
    f32 imum_v    = 1.0e9f;
    f32 summum_v  = -1.0e9f;
    s32 a;
    s32 b;
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        u[k]      = per_x ? t[k].x : t[k].z;
        imum_u    = u[k] < imum_u ? u[k] : imum_u;
        summum_u  = u[k] > summum_u ? u[k] : summum_u;
        imum_v    = t[k].y < imum_v ? t[k].y : imum_v;
        summum_v  = t[k].y > summum_v ? t[k].y : summum_v;
    }
    area = (u[I] - u[ZEPHYRUM]) * (t[II].y - t[ZEPHYRUM].y)
        - (u[II] - u[ZEPHYRUM]) * (t[I].y - t[ZEPHYRUM].y);
    si (area * area < 1.0e-10f)
    {
        redde;
    }
    per (b = (s32)floor((f64)(imum_v / SPATIUM));
        (f32)b * SPATIUM <= summum_v; b++)
    {
        per (a = (s32)floor((f64)(imum_u / SPATIUM));
            (f32)a * SPATIUM <= summum_u; a++)
        {
            f32 p_u = ((f32)a + _fortuna(a, b, RIVUS_SEDIS, o->semen))
                * SPATIUM;
            f32 p_v = ((f32)b + _fortuna(b, a, RIVUS_SEDIS, o->semen))
                * SPATIUM;
            f32 w1 = ((p_u - u[ZEPHYRUM]) * (t[II].y - t[ZEPHYRUM].y)
                - (u[II] - u[ZEPHYRUM]) * (p_v - t[ZEPHYRUM].y)) / area;
            f32 w2 = ((u[I] - u[ZEPHYRUM]) * (p_v - t[ZEPHYRUM].y)
                - (p_u - u[ZEPHYRUM]) * (t[I].y - t[ZEPHYRUM].y))
                / area;
            StereometriaVector p;

            si (w1 < 0.0f || w2 < 0.0f || w1 + w2 >= 1.0f)
            {
                perge;
            }
            p = stereometria_addere(stereometria_scalare(t[ZEPHYRUM],
                1.0f - w1 - w2), stereometria_addere(
                stereometria_scalare(t[I], w1),
                stereometria_scalare(t[II], w2)));
            si (   terrenum_aperturarum_altitudo(o->aperturae,
                       o->aperturarum, p.x, p.z) < -FOLIA_AB_OSTIO
                && _fortuna(a, b, RIVUS_CAMPI, o->semen)
                    < _densitas(o, p, n))
            {
                _folium_struere(o, p, n, a, b);
            }
        }
    }
}

b32
terrenum_hederam_struere (
             constans TerrenumRegio* regio,
    constans TerrenumMolesReticulum* moles,
          constans TerrenumApertura* aperturae,
                                i32  aperturarum,
                                i32  semen,
                            Piscina* piscina,
                       TerrenumUmor* exitus)
{
            Opus o;
    TerrenumUmor prior;
             i32 k;

    si (!regio || !moles || !piscina || !exitus)
    {
        redde FALSUM;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    prior          = *exitus;
    o.regio        = regio;
    o.piscina      = piscina;
    o.exitus       = exitus;
    o.capacitas    = exitus->triangula;
    o.semen        = semen;
    o.aperturae    = aperturae;
    o.aperturarum  = aperturarum;
    per (k = ZEPHYRUM; moles->genera && k < moles->triangula; k++)
    {
        constans StereometriaVector* t = moles->anguli + k * III;
                 StereometriaVector  n;
                 StereometriaVector  medium;

        si (moles->genera[k] < TERRENUM_MOLES_TOFUS)
        {
            perge;
        }
        n = stereometria_crux(stereometria_subtrahere(t[I],
            t[ZEPHYRUM]), stereometria_subtrahere(t[II], t[ZEPHYRUM]));
        si (stereometria_productum(n, n) < 1.0e-8f)
        {
            perge;
        }
        n = stereometria_normalizare(n);
        si (n.y < PRAERUPTUM && n.y > -0.5f)
        {
            _parietem_vestire(&o, t, n);
            perge;
        }
        si (n.y < IACENS)
        {
            perge;
        }
        medium  = stereometria_scalare(stereometria_addere(t[ZEPHYRUM],
            stereometria_addere(t[I], t[II])), 1.0f / 3.0f);
        si (_strepitus(medium.x * 0.7f, medium.z * 0.7f, RIVUS_MUSCI,
            semen) > 1.0f - 0.62f * _clausum(&o, medium.x, medium.z))
        {
            StereometriaVector ante = stereometria_scalare(n,
                MUSCUS_ANTE);

            _triangulum_addere(&o, stereometria_addere(t[ZEPHYRUM],
                ante), stereometria_addere(t[I], ante),
                stereometria_addere(t[II], ante),
                (i8)(_fortuna((s32)floor((f64)medium.x),
                    (s32)floor((f64)medium.z), RIVUS_MUSCI, semen)
                    < 0.5f ? TERRENUM_UMOR_MUSCUS
                    : TERRENUM_UMOR_MUSCUS_OBSCURUS));
        }
    }
    si (o.fracta)
    {
        *exitus = prior;
        redde FALSUM;
    }
    redde VERUM;
}
