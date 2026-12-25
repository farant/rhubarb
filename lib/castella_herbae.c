/* castella_herbae.c - herbae in summis muris fractis; vide caput */

#include "castella_herbae.h"
#include "fixus.h"
#include "muri.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define DUO_PI          6.2831853f
#define SEMEN_HERBARUM  0x48455242U
/* quot ordines sub summo pristino murus fractus esse debeat */
#define FRACTURA        III
/* herba in caemento paulum sedet */
#define MERSIO          0.12f
/* quota pars lectorum aetate plena herbam ferat (per sortem) */
#define COPIA           0.7f
#define SORTES_LECTI    CASTELLA_HERBAE_SORTES

/* fortuitum [0, 1) */
interior f32
_sors (
    i32 a,
    i32 b,
    i32 s)
{
    redde (f32)(fixus_dispersio(a, b, s) >> XVI) / 65536.0f;
}

/* quanta pars herbarum aetate crescat: 0 ante aetatem primam, I ab
 * aetate VIII */
interior f32
_vigor_aetatis (
    s32 aetas)
{
    f32 v;

    si (aetas < CASTELLA_HERBAE_AETAS_PRIMA)
    {
        redde 0.0f;
    }
    v = (f32)(aetas - CASTELLA_HERBAE_AETAS_PRIMA + I) / 6.0f;
    redde v > 1.0f ? 1.0f : v;
}

/* ordo lecti columnae k, aut -I: summa cellula media stans, si murus
 * ibi satis fractus est et supra humum */
interior s32
_lectus (
    constans Murus* m,
               s32  k)
{
    s32 h;

    per (h = m->ordines - I; h >= ZEPHYRUM; h--)
    {
        constans MuriLocus* p = &m->locus[h & I][k];
                        i8  status;

        si (h >= p->summum)
        {
            perge;
        }
        status = m->status[muri_cellula(m, h, k, I)];
        si (status == MURI_STANS || status == MURI_SEPULTA)
        {
            si (h < p->summum - FRACTURA && h >= p->humus)
            {
                redde h;
            }
            redde -I;
        }
    }
    redde -I;
}

/* caespes aut filix: laminae circa punctum */
interior vacuum
_herbam_addere (
    StatuaStructor* s,
               s32  materia,
               b32  filix,
               f32  x,
               f32  y,
               f32  z,
               f32  mensura,
               i32  sors)
{
    StereometriaVector medium = stereometria_vector(x, y, z);
                   s32 q;

    per (q = ZEPHYRUM; q < CASTELLA_HERBAE_LAMINAE; q++)
    {
        i32 sors_laminae = fixus_dispersio(sors, (i32)q,
            SEMEN_HERBARUM);
        f32 angulus = DUO_PI * ((f32)q + _sors(sors_laminae, I,
            SEMEN_HERBARUM)) / (f32)CASTELLA_HERBAE_LAMINAE;
        f32 alta  = mensura * (filix ? 0.60f : 0.55f)
            * (0.7f + 0.6f * _sors(sors_laminae, II, SEMEN_HERBARUM));
        f32 lata  = (filix ? 0.13f : 0.075f)
            * (0.8f + 0.4f * _sors(sors_laminae, III, SEMEN_HERBARUM));
        /* filix late arcuatur, caespes paene rectus stat */
        f32 foras = alta * (filix ? 0.9f : 0.15f + 0.4f
            * _sors(sors_laminae, IV, SEMEN_HERBARUM));
        f32 d_x = (f32)cos((f64)angulus);
        f32 d_z = (f32)sin((f64)angulus);

        statua_structor_triangulum(s, materia,
            stereometria_vector(x - d_z * lata, y - MERSIO,
                z + d_x * lata),
            stereometria_vector(x + d_z * lata, y - MERSIO,
                z - d_x * lata),
            stereometria_vector(x + d_x * foras,
                y + alta * (filix ? 0.6f : 1.0f), z + d_z * foras),
            medium, NIHIL);
    }
}

Statua*
castella_herbae_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri)
{
    CastellaHerbaeNumeri  n;
          StatuaStructor* s;
                     f32  vigor = _vigor_aetatis(aetas);
                     s32  caespes;
                     s32  filix;
                     s32  i;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (!piscina || !castellum || !(vigor > 0.0f))
    {
        redde NIHIL;
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde NIHIL;
    }
    /* colores veri a castella_herbae_tempus ponuntur */
    caespes  = statua_structor_materia(s, 118.0f, 132.0f, 62.0f, VERUM);
    filix    = statua_structor_materia(s, 58.0f, 104.0f, 50.0f, VERUM);
    si (   caespes < ZEPHYRUM || filix < ZEPHYRUM
        || !statua_structor_materiam_ventilare(s, caespes, 0.0f, 1.0f)
        || !statua_structor_materiam_ventilare(s, filix, 0.0f, 1.0f))
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
        constans Murus* m = castellum->opera[i].murus;
                   s32  k;

        si (!m || !m->via || !m->status)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
                           s32  h = _lectus(m, k);
            constans MuriLocus* p;
                           f32  crassitudo;
                           f32  umor;
                           i32  sors;
                           s32  q;

            si (h < ZEPHYRUM)
            {
                perge;
            }
            n.lecti++;
            p           = &m->locus[h & I][k];
            crassitudo  = (f32)m->via->segmenta[p->segmentum]
                .crassitudo;
            /* facies exterior a sole aversa: 0 aprica .. I umbrosa
             * (n intro monstrat; septentrio -z) */
            umor  = 0.5f + 0.5f * (f32)p->n_z;
            sors  = fixus_dispersio((i32)(i * 9000 + h * 300),
                (i32)k, semen ^ SEMEN_HERBARUM);
            per (q = ZEPHYRUM; q < SORTES_LECTI; q++)
            {
                i32 sors_herbae = fixus_dispersio(sors, (i32)q,
                    SEMEN_HERBARUM);
                f32 altum;
                f32 secundum;
                b32 est_filix;

                si (_sors(sors_herbae, I, SEMEN_HERBARUM)
                    >= COPIA * vigor)
                {
                    perge;
                }
                altum     = crassitudo * (0.25f + 0.5f
                    * _sors(sors_herbae, II, SEMEN_HERBARUM));
                secundum  = (_sors(sors_herbae, III, SEMEN_HERBARUM)
                    - 0.5f) * (f32)m->passus;
                est_filix = umor > 0.6f && q % II == I;
                _herbam_addere(s, est_filix ? filix : caespes,
                    est_filix,
                    (f32)p->x + (f32)p->n_x * altum
                        - (f32)p->n_z * secundum,
                    (f32)(m->basis + h + I),
                    (f32)p->z + (f32)p->n_z * altum
                        + (f32)p->n_x * secundum,
                    0.8f + 0.6f * _sors(sors_herbae, IV,
                        SEMEN_HERBARUM),
                    sors_herbae);
                si (est_filix)
                {
                    n.filices++;
                }
                alioquin
                {
                    n.caespites++;
                }
            }
        }
    }
    n.triangula = statua_structor_triangula(s);
    si (numeri)
    {
        *numeri = n;
    }
    si (n.triangula == ZEPHYRUM)
    {
        redde NIHIL;
    }
    {
        Statua* statua = statua_structor_finire(s);

        (vacuum)castella_herbae_tempus(statua, I);
        redde statua;
    }
}

/* colores lineares per tempus anni (officina view.js YEAR) */
hic_manens constans f32 COLOR_CAESPITIS[IV][III] = {
    { 0.130f, 0.220f, 0.050f },
    { 0.115f, 0.165f, 0.050f },
    { 0.240f, 0.180f, 0.070f },
    { 0.360f, 0.280f, 0.170f }
};
/* filix hieme: frondes mortuae fuscae (officina eam omittit) */
hic_manens constans f32 COLOR_FILICIS[IV][III] = {
    { 0.180f, 0.320f, 0.060f },
    { 0.100f, 0.200f, 0.040f },
    { 0.360f, 0.200f, 0.060f },
    { 0.200f, 0.120f, 0.060f }
};
hic_manens constans f32 COLOR_SCANDENTIUM[IV][III] = {
    { 0.120f, 0.220f, 0.050f },
    { 0.060f, 0.130f, 0.030f },
    { 0.300f, 0.030f, 0.025f },
    { 0.060f, 0.130f, 0.030f }
};

interior vacuum
_colorem_ponere (
    StatuaMateria* m,
     constans f32* color)
{
    m->color[ZEPHYRUM]  = color[ZEPHYRUM];
    m->color[I]         = color[I];
    m->color[II]        = color[II];
}

b32
castella_herbae_tempus (
    Statua* herbae,
       s32  tempus)
{
    si (!herbae || herbae->materiarum != II)
    {
        redde FALSUM;
    }
    si (tempus < ZEPHYRUM || tempus > III)
    {
        tempus = I;
    }
    _colorem_ponere(&herbae->materiae[ZEPHYRUM],
        COLOR_CAESPITIS[tempus]);
    _colorem_ponere(&herbae->materiae[I], COLOR_FILICIS[tempus]);
    redde VERUM;
}

b32
castella_herbae_scandentium_tempus (
    Statua* scandentes,
       s32  tempus)
{
    /* gradus lucis glebarum: obscura, media, clara */
    hic_manens constans f32 LUX[CASTELLA_HERBAE_GRADUS] = {
        0.62f, 1.0f, 1.5f
    };
    s32 g;
    s32 j;

    si (   !scandentes
        || scandentes->materiarum != CASTELLA_HERBAE_GRADUS)
    {
        redde FALSUM;
    }
    si (tempus < ZEPHYRUM || tempus > III)
    {
        tempus = I;
    }
    per (g = ZEPHYRUM; g < CASTELLA_HERBAE_GRADUS; g++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            scandentes->materiae[g].color[j]
                = COLOR_SCANDENTIUM[tempus][j] * LUX[g];
        }
    }
    redde tempus != III;
}

/* ===== scandentes ===== */

#define SEMEN_SCANDENTIUM  0x5343414eU
/* sors ortus ad pedem per aetatem; vis serpendi */
#define ORTUS_PEDIS    0.028f
#define VIS_SERPENDI   0.975f

/* locus vicinus: circum in muro clauso, -I extra fines aperti */
interior s32
_ad (
    constans Murus* m,
               s32  k)
{
    si (m->clausus)
    {
        redde ((k % m->loci) + m->loci) % m->loci;
    }
    redde (k < ZEPHYRUM || k >= m->loci) ? -I : k;
}

/* an ullum stratum cellulae stet */
interior b32
_vivit (
    constans Murus* m,
               s32  h,
               s32  k)
{
    s32 d;

    per (d = ZEPHYRUM; d < III; d++)
    {
        si (m->status[muri_cellula(m, h, k, d)] == MURI_STANS)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quantum tractus muri plantae placeat: linea lenta secundum murum,
 * una per faciem; pars magna ZEPHYRUM est */
interior f32
_placet (
    constans Murus* m,
               s32  k,
               s32  facies,
               i32  semen)
{
    s32 partes = (m->loci + II) / V;
    f32 x;
    s32 i;
    f32 u;
    f32 e;
    f32 v;

    si (partes < II)
    {
        partes = II;
    }
    x = (f32)k * (f32)partes / (f32)m->loci;
    i = (s32)x;
    u = x - (f32)i;
    e = u * u * (3.0f - 2.0f * u);
    v  = _sors((i32)(i % partes), (i32)facies, semen)
        * (1.0f - e)
        + _sors((i32)((i + I) % partes), (i32)facies, semen) * e;
    v  = (v - 0.42f) * 3.2f;
    redde v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

/* tectum murum per aetates crescere: 2 octeti (facies) per cellulam
 * ordinis et loci. Redde tabulam, aut NIHIL */
interior i8*
_serpere (
           Piscina* piscina,
    constans Murus* m,
               s32  aetas,
               i32  semen)
{
    memoriae_index mensura = (memoriae_index)m->loci
        * (memoriae_index)m->ordines * II;
                i8* ante = (i8*)piscina_conari_allocare(piscina,
                    mensura);
                i8* nunc = (i8*)piscina_conari_allocare(piscina,
                    mensura);
               f32* placet = (f32*)piscina_conari_allocare(piscina,
                   (memoriae_index)m->loci * II * magnitudo(f32));
               s32 t;
               s32 h;
               s32 k;
               s32 f;

    si (!ante || !nunc || !placet)
    {
        redde NIHIL;
    }
    memset(ante, ZEPHYRUM, mensura);
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        per (f = ZEPHYRUM; f < II; f++)
        {
            placet[k * II + f] = _placet(m, k, f, semen + I);
        }
    }
    per (t = II; t <= aetas; t++)
    {
        i8* commutanda;

        memcpy(nunc, ante, mensura);
        per (h = ZEPHYRUM; h < m->ordines; h++)
        {
            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                constans MuriLocus* p      = &m->locus[h & I][k];
                               s32  supra  = h - p->humus;

                si (   supra < ZEPHYRUM || h >= p->summum
                    || !_vivit(m, h, k))
                {
                    perge;
                }
                per (f = ZEPHYRUM; f < II; f++)
                {
                    s32 i = (h * m->loci + k) * II + f;
                    /* umor faciei: exterior a sole aversa, interior
                     * contra */
                    f32 umor = 0.5f + 0.5f * (f32)p->n_z;
                    f32 madet;
                    f32 sors;
                    f32 c = 0.0f;
                    s32 infra[II];
                    s32 q;

                    si (ante[i])
                    {
                        perge;
                    }
                    si (f)
                    {
                        umor = 1.0f - umor;
                    }
                    madet  = (0.45f + 0.75f * umor)
                        * placet[k * II + f];
                    sors   = _sors((i32)i, (i32)t, semen);
                    si (supra == ZEPHYRUM)
                    {
                        si (sors < ORTUS_PEDIS * madet)
                        {
                            nunc[i] = I;
                        }
                        perge;
                    }
                    si (h & I)
                    {
                        infra[ZEPHYRUM]  = k;
                        infra[I]         = _ad(m, k + I);
                    }
                    alioquin
                    {
                        infra[ZEPHYRUM]  = _ad(m, k - I);
                        infra[I]         = k;
                    }
                    per (q = ZEPHYRUM; q < II; q++)
                    {
                        si (   infra[q] >= ZEPHYRUM && ante[((h - I)
                            * m->loci + infra[q]) * II + f])
                        {
                            c += 0.6f;
                        }
                    }
                    per (q = -I; q <= I; q += II)
                    {
                        s32 latus = _ad(m, k + q);

                        si (   latus >= ZEPHYRUM && ante[(h * m->loci
                            + latus) * II + f])
                        {
                            c += 0.17f;
                        }
                    }
                    si (sors < c * madet * VIS_SERPENDI)
                    {
                        nunc[i] = I;
                    }
                }
            }
        }
        commutanda  = ante;
        ante        = nunc;
        nunc        = commutanda;
    }
    redde ante;
}

/* gleba foliorum in facie muri (officina: "clump" pressum, sz 0.2):
 * DIMIDIA solum, quae e muro exstat - anulus sex punctorum in facie,
 * tria puncta exstantia, X triangula. Pars muro adversa numquam
 * videtur. */
interior vacuum
_glebam_muralem_addere (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  t_x,
               f32  t_z,
               f32  n_x,
               f32  n_z,
               f32  mensura,
               i32  sors,
               i32  semen)
{
    StereometriaVector anulus[VI];
    StereometriaVector summa[III];
    StereometriaVector intus = stereometria_vector(x - n_x, y,
        z - n_z);
                   f32 latus   = mensura * 0.55f;
                   f32 altum   = mensura * 0.45f;
                   f32 tumor   = mensura * 0.30f;
                   f32 versio  = _sors(sors, VI, semen) * 1.047f;
                   s32 j;

    per (j = ZEPHYRUM; j < VI; j++)
    {
        f32 angulus   = versio + (f32)j * 1.0472f;
        f32 radius    = 0.8f + 0.4f * _sors(sors, X + (i32)j, semen);
        f32 secundum  = (f32)cos((f64)angulus) * latus * radius;

        anulus[j] = stereometria_vector(
            x + t_x * secundum - n_x * 0.04f,
            y + (f32)sin((f64)angulus) * altum * radius,
            z + t_z * secundum - n_z * 0.04f);
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 angulus = versio + (f32)(II * j + I) * 1.0472f;
        f32 foras = tumor * (0.7f + 0.6f * _sors(sors, XX + (i32)j,
            semen));
        f32 secundum = (f32)cos((f64)angulus) * latus * 0.42f;

        summa[j] = stereometria_vector(
            x + t_x * secundum + n_x * foras,
            y + (f32)sin((f64)angulus) * altum * 0.42f,
            z + t_z * secundum + n_z * foras);
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        statua_structor_triangulum(s, materia, anulus[II * j],
            anulus[II * j + I], summa[j], intus, NIHIL);
        statua_structor_triangulum(s, materia, anulus[II * j + I],
            anulus[(II * j + II) % VI], summa[j], intus, NIHIL);
        statua_structor_triangulum(s, materia,
            anulus[(II * j + II) % VI], summa[(j + I) % III],
            summa[j], intus, NIHIL);
    }
    statua_structor_triangulum(s, materia, summa[ZEPHYRUM], summa[I],
        summa[II], intus, NIHIL);
}

Statua*
castella_herbae_scandentes_struere (
               Piscina* piscina,
    constans Castellum* castellum,
                   s32  aetas,
                   i32  semen,
  CastellaHerbaeNumeri* numeri)
{
    hic_manens constans f32  ALTUM_EXTRA[III] = { 0.0f, 0.2f, 0.8f };
    hic_manens constans f32  ALTUM_INTRA[III] = { 0.2f, 0.8f, 1.0f };
       CastellaHerbaeNumeri  n;
             StatuaStructor* s;
                        s32  materiae[CASTELLA_HERBAE_GRADUS];
                        s32  i;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (!piscina || !castellum || aetas < II)
    {
        redde NIHIL;
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < CASTELLA_HERBAE_GRADUS; i++)
    {
        materiae[i] = statua_structor_materia(s, 70.0f, 100.0f, 48.0f,
            FALSUM);
        si (   materiae[i] < ZEPHYRUM
            || !statua_structor_materiam_ventilare(s, materiae[i],
                0.0f, 0.4f)
            || !statua_structor_materia_nivalis(s, materiae[i],
                FALSUM))
        {
            redde NIHIL;
        }
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
        constans Murus* m = castellum->opera[i].murus;
                    i8* tecta;
                   i32  semen_muri = fixus_dispersio((i32)i, LXI,
                       semen ^ SEMEN_SCANDENTIUM);
                   s32 h;
                   s32 k;
                   s32 f;

        si (!m || !m->via || !m->status)
        {
            perge;
        }
        tecta = _serpere(piscina, m, aetas, semen_muri);
        si (!tecta)
        {
            redde NIHIL;
        }
        per (h = ZEPHYRUM; h < m->ordines; h++)
        {
            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                constans MuriLocus* p = &m->locus[h & I][k];
                               f32  crassitudo = (f32)m->via
                                   ->segmenta[p->segmentum].crassitudo;

                per (f = ZEPHYRUM; f < II; f++)
                {
                    s32 j = (h * m->loci + k) * II + f;
                    s32 d = -I;
                    s32 e;
                    f32 altum;
                    s32 q;

                    si (!tecta[j])
                    {
                        perge;
                    }
                    /* stratum stans faciei proximum */
                    per (e = ZEPHYRUM; e < III && d < ZEPHYRUM; e++)
                    {
                        s32 stratum = f ? II - e : e;

                        si (m->status[muri_cellula(m, h, k, stratum)]
                            == MURI_STANS)
                        {
                            d = stratum;
                        }
                    }
                    si (d < ZEPHYRUM)
                    {
                        perge;
                    }
                    n.tectae++;
                    altum = f ? ALTUM_INTRA[d] * crassitudo + 0.08f
                        : ALTUM_EXTRA[d] * crassitudo - 0.08f;
                    per (q = ZEPHYRUM; q < CASTELLA_HERBAE_FOLIA; q++)
                    {
                        i32 sors = fixus_dispersio((i32)(j * III + q),
                            (i32)i, semen_muri);
                        f32 secundum = (_sors(sors, I, semen_muri)
                            - 0.5f) * (f32)m->passus * 1.1f;
                        f32 mensura = (0.85f + 0.65f
                            * _sors(sors, II, semen_muri))
                            * (q ? 0.7f : 1.0f);
                        /* gradus lucis: medius frequentior */
                        f32 lux = _sors(sors, VII, semen_muri);

                        /* gleba altera sorte tantum */
                        si (q && _sors(sors, V, semen_muri) >= 0.35f)
                        {
                            perge;
                        }
                        _glebam_muralem_addere(s,
                            materiae[lux < 0.3f ? ZEPHYRUM
                                : lux < 0.72f ? I : II],
                            (f32)p->x + (f32)p->n_x * altum
                                - (f32)p->n_z * secundum,
                            (f32)(m->basis + h)
                                + _sors(sors, III, semen_muri),
                            (f32)p->z + (f32)p->n_z * altum
                                + (f32)p->n_x * secundum,
                            -(f32)p->n_z, (f32)p->n_x,
                            f ? (f32)p->n_x : -(f32)p->n_x,
                            f ? (f32)p->n_z : -(f32)p->n_z,
                            mensura, sors, semen_muri);
                        n.folia++;
                    }
                }
            }
        }
    }
    n.triangula = statua_structor_triangula(s);
    si (numeri)
    {
        *numeri = n;
    }
    si (n.triangula == ZEPHYRUM)
    {
        redde NIHIL;
    }
    {
        Statua* statua = statua_structor_finire(s);

        (vacuum)castella_herbae_scandentium_tempus(statua, I);
        redde statua;
    }
}

/* ===== dumi ===== */

#define SEMEN_DUMORUM  0x44554d49U
/* sors dumi in puncto acervi aetate plena. Officina 0.34 habet et
 * dumos minores; nos pauciores et maiores (XX triangula quisque) */
#define DUMORUM_COPIA  0.12f

hic_manens constans f32 COLOR_DUMORUM[IV][III] = {
    { 0.120f, 0.220f, 0.050f },
    { 0.070f, 0.130f, 0.030f },
    { 0.240f, 0.100f, 0.040f },
    { 0.130f, 0.090f, 0.080f }
};

b32
castella_herbae_dumorum_tempus (
    Statua* dumi,
       s32  tempus)
{
    si (!dumi || dumi->materiarum != I)
    {
        redde FALSUM;
    }
    si (tempus < ZEPHYRUM || tempus > III)
    {
        tempus = I;
    }
    _colorem_ponere(&dumi->materiae[ZEPHYRUM], COLOR_DUMORUM[tempus]);
    redde VERUM;
}

Statua*
castella_herbae_dumi_struere (
               Piscina* piscina,
             Castellum* castellum,
                   s32  aetas,
                   s32  rudera,
                   i32  semen,
  CastellaHerbaeNumeri* numeri)
{
    /* puncta lateralia sectionis: non pedes (0, VI) nec summum (III) */
    hic_manens constans s32  PUNCTA[IV] = { I, II, IV, V };
       CastellaHerbaeNumeri  n;
             StatuaStructor* s;
                        f32  serus = (f32)(aetas - IV) / 9.0f;
                        s32  materia;
                        s32  i;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (   !piscina || !castellum || !(serus > 0.0f)
        || rudera <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    si (serus > 1.0f)
    {
        serus = 1.0f;
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde NIHIL;
    }
    materia = statua_structor_materia(s, 70.0f, 100.0f, 48.0f, FALSUM);
    si (   materia < ZEPHYRUM
        || !statua_structor_materiam_ventilare(s, materia, 0.0f, 0.3f))
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
               constans Murus* m = castellum->opera[i].murus;
        CastellaStatuaAcervus* acervi;
                          s32  k;
                          s32  q;

        si (!m || !m->via)
        {
            perge;
        }
        acervi = castella_statua_acervi(piscina, m, rudera,
            castellum->opera[i].praecepta.turris, castella_altitudo,
            &castellum->solum);
        si (!acervi)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            si (!acervi[k].adest)
            {
                perge;
            }
            per (q = ZEPHYRUM; q < IV; q++)
            {
                s32 punctum = PUNCTA[q];
                i32 sors = fixus_dispersio(
                    (i32)(i * 7000 + k * VII + punctum), CXXXI,
                    semen ^ SEMEN_DUMORUM);
                f32 mensura;

                si (_sors(sors, I, SEMEN_DUMORUM)
                    >= DUMORUM_COPIA * serus)
                {
                    perge;
                }
                mensura = (0.55f + 1.0f
                    * _sors(sors, II, SEMEN_DUMORUM) * serus) * 1.5f;
                statua_structor_gleba(s, materia,
                    stereometria_vector((f32)acervi[k].x[punctum],
                        (f32)acervi[k].y[punctum] + mensura * 0.3f,
                        (f32)acervi[k].z[punctum]),
                    stereometria_vector(mensura * 0.55f,
                        mensura * 0.42f, mensura * 0.55f),
                    0.45f, sors);
                n.dumi++;
            }
        }
    }
    n.triangula = statua_structor_triangula(s);
    si (numeri)
    {
        *numeri = n;
    }
    si (n.triangula == ZEPHYRUM)
    {
        redde NIHIL;
    }
    {
        Statua* statua = statua_structor_finire(s);

        (vacuum)castella_herbae_dumorum_tempus(statua, I);
        redde statua;
    }
}

/* ===== arbores ===== */

#define SEMEN_ARBORUM  0x4152424fU

s32
castella_herbae_arbores (
                Piscina* piscina,
              Castellum* castellum,
                    s32  aetas,
                    s32  rudera,
                    i32  semen,
    CastellaHerbaeArbor* arbores,
                    s32  capacitas)
{
    s32 numerus = ZEPHYRUM;
    s32 i;

    si (!piscina || !castellum || !arbores || capacitas <= ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    /* in summis muris fractis */
    per (i = ZEPHYRUM; aetas > IV && i < castellum->opera_numerus; i++)
    {
        constans Murus* m = castellum->opera[i].murus;
                   s32  k;

        si (!m || !m->via || !m->status)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci && numerus < capacitas; k++)
        {
                           s32  h = _lectus(m, k);
            constans MuriLocus* p;
                           f32  crassitudo;
                           f32  mensura;
                           i32  sors;

            si (h < ZEPHYRUM)
            {
                perge;
            }
            p           = &m->locus[h & I][k];
            crassitudo  = (f32)m->via->segmenta[p->segmentum]
                .crassitudo;
            sors        = fixus_dispersio((i32)(i * 9000 + h * 300
                + k), CXXI, semen ^ SEMEN_ARBORUM);
            si (_sors(sors, I, SEMEN_ARBORUM)
                >= 0.012f * (crassitudo > 3.0f ? 1.0f : 0.5f))
            {
                perge;
            }
            mensura = 0.9f + (f32)(aetas - IV) * 0.32f;
            arbores[numerus].x = (f32)p->x + (f32)p->n_x * crassitudo
                * 0.5f;
            arbores[numerus].y = (f32)(m->basis + h + I);
            arbores[numerus].z = (f32)p->z + (f32)p->n_z * crassitudo
                * 0.5f;
            arbores[numerus].mensura    = mensura > 3.6f ? 3.6f
                : mensura;
            arbores[numerus].sors       = sors;
            arbores[numerus].in_acervo  = FALSUM;
            numerus++;
        }
    }
    /* in acervis ruderum */
    per (i = ZEPHYRUM; aetas > VII && rudera > ZEPHYRUM
        && i < castellum->opera_numerus; i++)
    {
               constans Murus* m = castellum->opera[i].murus;
        CastellaStatuaAcervus* acervi;
                          s32  k;
                          s32  q;

        si (!m || !m->via)
        {
            perge;
        }
        acervi = castella_statua_acervi(piscina, m, rudera,
            castellum->opera[i].praecepta.turris, castella_altitudo,
            &castellum->solum);
        si (!acervi)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            si (!acervi[k].adest)
            {
                perge;
            }
            per (q = I; q <= V && numerus < capacitas; q += IV)
            {
                i32 sors = fixus_dispersio(
                    (i32)(i * 7000 + k * VII + q), CXXXII,
                    semen ^ SEMEN_ARBORUM);
                f32 mensura;

                si (_sors(sors, I, SEMEN_ARBORUM) >= 0.006f)
                {
                    perge;
                }
                mensura             = 1.0f + (f32)(aetas - VII) * 0.3f;
                arbores[numerus].x  = (f32)acervi[k].x[q];
                arbores[numerus].y  = (f32)acervi[k].y[q];
                arbores[numerus].z  = (f32)acervi[k].z[q];
                arbores[numerus].mensura    = mensura > 3.6f ? 3.6f
                    : mensura;
                arbores[numerus].sors       = sors;
                arbores[numerus].in_acervo  = VERUM;
                numerus++;
            }
        }
    }
    redde numerus;
}
