/* vorago_pictura.c - vide vorago_pictura.h */

#include "vorago_pictura.h"
#include "imago_typus.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265f
#define PUTEI_LATERA    LXIV
#define PRATI_LATUS     CXXVIII    /* pixela texturae */
#define PRATI_TEGULA    7.0f       /* metra */
#define SOLI_DIMIDIUM   90.0f
#define CAESPITES       4200u
#define FLORES          DCC
#define ARBORES         CXL

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Figura;

structura VoragoPictura {
    constans VoragoCampus* campus;
                   Figura  formae[VORAGO_FORMAE];
                   Figura  solum;
                   Figura  herbae;
                   Figura  silva;
                   Figura  puteus;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_figuram_ponere (
             Piscina* piscina,
     constans Statua* statua,
              Figura* figura)
{
    si (!statua)
    {
        redde FALSUM;
    }
    figura->statua    = statua;
    figura->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!figura->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, figura->matrices);
    redde VERUM;
}

/* solum et quae in eo crescunt */
interior b32
_pratum_finire (
           Piscina* piscina,
    StatuaStructor* s,
               b32  umbram_iacit,
            Figura* figura)
{
    Statua* statua = statua_structor_finire(s);
       i32  k;

    si (!statua)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        statua->materiae[k].perforabilis  = VERUM;
        statua->materiae[k].sine_umbra    = !umbram_iacit;
    }
    redde _figuram_ponere(piscina, statua, figura);
}


/* ==================================================
 * Res
 * ================================================== */

interior vacuum
_quadrum_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}

/* cortex circum, anuli in sectione */
interior b32
_truncum_struere (
                 Piscina* piscina,
    constans VoragoForma* f,
                  Figura* figura)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  cortex  = statua_structor_materia(s, 104.0f, 74.0f,
                   50.0f, FALSUM);
               s32 radix   = statua_structor_materia(s, 84.0f, 60.0f,
                   42.0f, FALSUM);
                   s32 lignum[II];
    StereometriaVector medium  = _v(0.0f, f->puncta[XII].y, 0.0f);
    StereometriaVector intus   = _v(0.0f, medium.y * 0.5f, 0.0f);
                   i32 k;
                   i32 j;

    lignum[ZEPHYRUM] = statua_structor_materia(s, 214.0f, 176.0f,
        122.0f, FALSUM);
    lignum[I] = statua_structor_materia(s, 184.0f, 140.0f, 88.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        i32 n = (k + I) % XII;

        _quadrum_addere(s, k % II ? cortex : radix, f->puncta[k],
            f->puncta[n], f->puncta[n + XII], f->puncta[k + XII],
            intus);
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 extra = 1.0f - 0.2f * (f32)j;
            f32 intra = extra - 0.2f;

            _quadrum_addere(s, lignum[j % II],
                stereometria_miscere(medium, f->puncta[k + XII], extra),
                stereometria_miscere(medium, f->puncta[n + XII], extra),
                stereometria_miscere(medium, f->puncta[n + XII], intra),
                stereometria_miscere(medium, f->puncta[k + XII], intra),
                intus);
        }
    }
    redde _figuram_ponere(piscina, statua_structor_finire(s), figura);
}

interior b32
_palum_struere (
                 Piscina* piscina,
    constans VoragoForma* f,
                  Figura* figura)
{
        hic_manens constans i32  AMBITUS[IV] = { ZEPHYRUM, I, III, II };
                 StatuaStructor* s = statua_structor_creare(piscina);
                            s32  lignum = statua_structor_materia(s,
                                188.0f, 158.0f, 116.0f, FALSUM);
                            s32 caput = statua_structor_materia(s,
                                226.0f, 214.0f, 190.0f, FALSUM);
             StereometriaVector intus = _v(0.0f, 0.5f, 0.0f);
                            i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        i32 a = AMBITUS[k];
        i32 b = AMBITUS[(k + I) % IV];

        _quadrum_addere(s, lignum, f->puncta[a], f->puncta[b],
            f->puncta[b + IV], f->puncta[a + IV], intus);
        statua_structor_triangulum(s, caput, f->puncta[a + IV],
            f->puncta[b + IV], f->puncta[VIII], intus, NIHIL);
    }
    redde _figuram_ponere(piscina, statua_structor_finire(s), figura);
}


/* ==================================================
 * Pratum
 * ================================================== */

/* strepitus lenis qui in margine texturae se iungit */
interior f32
_strepitus (
    constans f32* retis,
             i32  cellae,
             f32  x,
             f32  y)
{
    i32 a   = (i32)x;
    i32 b   = (i32)y;
    f32 s   = x - (f32)a;
    f32 t   = y - (f32)b;
    i32 an  = (a + I) % cellae;
    i32 bn  = (b + I) % cellae;
    f32 altera;
    f32 prior;

    a %= cellae;
    b %= cellae;
    s = s * s * (3.0f - 2.0f * s);
    t = t * t * (3.0f - 2.0f * t);
    prior    = retis[b * XXXII + a] * (1.0f - s)
        + retis[b * XXXII + an] * s;
    altera  = retis[bn * XXXII + a] * (1.0f - s)
        + retis[bn * XXXII + an] * s;
    redde prior * (1.0f - t) + altera * t;
}

interior b32
_texturam_struere (
    Piscina* piscina,
       Sors* sors,
      Imago* imago)
{
    f32 retia[III][XXXII * XXXII];
    i32 k;
    i32 x;
    i32 y;

    per (k = ZEPHYRUM; k < III * XXXII * XXXII; k++)
    {
        retia[k / (XXXII * XXXII)][k % (XXXII * XXXII)]
            = sors_f32(sors);
    }
    imago->latitudo = PRATI_LATUS;
    imago->altitudo = PRATI_LATUS;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        PRATI_LATUS * PRATI_LATUS * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < PRATI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < PRATI_LATUS; x++)
        {
            f32 u = (f32)x / (f32)PRATI_LATUS;
            f32 w = (f32)y / (f32)PRATI_LATUS;
            f32 lata = _strepitus(retia[ZEPHYRUM], IV, u * 4.0f,
                w * 4.0f);
            f32 media = _strepitus(retia[I], XII, u * 12.0f,
                w * 12.0f);
            f32 parva = _strepitus(retia[II], XXXII, u * 32.0f,
                w * 32.0f);
            f32  sicca  = lata * 0.6f + media * 0.4f;
            f32  lux    = 0.86f + 0.14f * media + 0.12f * parva;
             i8* p      = imago->pixela + (y * PRATI_LATUS + x) * IV;

            p[ZEPHYRUM]  = (i8)((80.0f + 48.0f * sicca) * lux);
            p[I]         = (i8)((128.0f + 20.0f * sicca) * lux);
            p[II]        = (i8)((54.0f + 16.0f * sicca) * lux);
            p[III]       = 255u;
        }
    }
    redde VERUM;
}

interior b32
_solum_struere (
    Piscina* piscina,
       Sors* sors,
     Figura* figura)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                 Imago  imago;
                   s32  materia;
                   f32  d      = SOLI_DIMIDIUM;
    StereometriaVector  infra  = _v(0.0f, -10.0f, 0.0f);

    si (!_texturam_struere(piscina, sors, &imago))
    {
        redde FALSUM;
    }
    materia = statua_structor_materia_texturae(s, &imago);
    (vacuum)statua_structor_materiam_proicere(s, materia,
        PRATI_TEGULA);
    (vacuum)statua_structor_materiam_miscere(s, materia, 3.7f);
    _quadrum_addere(s, materia, _v(-d, 0.0f, -d), _v(d, 0.0f, -d),
        _v(d, 0.0f, d), _v(-d, 0.0f, d), infra);
    redde _pratum_finire(piscina, s, FALSUM, figura);
}

interior vacuum
_locum_ducere (
    Sors* sors,
     f32  minimus,
     f32  maximus,
     f32* x,
     f32* z)
{
    f32 angulus  = sors_f32(sors) * 2.0f * PI;
    f32 t        = sors_f32(sors);
    f32 r        = (f32)sqrt((f64)(minimus * minimus
        + t * (maximus * maximus - minimus * minimus)));

    *x = r * (f32)cos((f64)angulus);
    *z = r * (f32)sin((f64)angulus);
}

/* laminae tres per caespitem */
interior vacuum
_caespitem_addere (
    StatuaStructor* s,
               s32  materia,
              Sors* sors)
{
    f32 x;
    f32 z;
    f32 altitudo;
    i32 k;

    _locum_ducere(sors, 0.0f, 40.0f, &x, &z);
    altitudo = 0.10f + sors_f32(sors) * 0.12f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 angulus  = sors_f32(sors) * 2.0f * PI;
        f32 iter_x   = (f32)cos((f64)angulus) * 0.045f;
        f32 iter_z   = (f32)sin((f64)angulus) * 0.045f;
        f32 flexus   = altitudo * 24.0f;

        statua_structor_triangulum(s, materia,
            _v(x - iter_x, 0.0f, z - iter_z),
            _v(x + iter_x, 0.0f, z + iter_z),
            _v(x + iter_z * flexus, altitudo, z - iter_x * flexus),
            _v(x - iter_z, -1.0f, z + iter_x), NIHIL);
    }
}

interior b32
_herbas_struere (
    Piscina* piscina,
       Sors* sors,
     Figura* figura)
{
    hic_manens constans f32 VIRIDES[III][III] = {
        { 98.0f, 150.0f, 58.0f }, { 126.0f, 168.0f, 70.0f },
        { 82.0f, 132.0f, 54.0f }
    };
    hic_manens constans f32 FLORUM[III][III] = {
        { 250.0f, 246.0f, 236.0f }, { 250.0f, 206.0f, 66.0f },
        { 184.0f, 132.0f, 214.0f }
    };
     StatuaStructor* s = statua_structor_creare(piscina);
                s32  viridis[III];
                s32  flos[III];
                i32  k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        viridis[k] = statua_structor_materia(s, VIRIDES[k][ZEPHYRUM],
            VIRIDES[k][I], VIRIDES[k][II], VERUM);
        flos[k] = statua_structor_materia(s, FLORUM[k][ZEPHYRUM],
            FLORUM[k][I], FLORUM[k][II], VERUM);
    }
    per (k = ZEPHYRUM; k < CAESPITES; k++)
    {
        _caespitem_addere(s, viridis[k % III], sors);
    }
    per (k = ZEPHYRUM; k < FLORES; k++)
    {
        f32 x;
        f32 z;
        f32 y;
        f32 d;

        _locum_ducere(sors, 0.0f, 40.0f, &x, &z);
        y = 0.09f + sors_f32(sors) * 0.07f;
        d = 0.035f + sors_f32(sors) * 0.025f;
        _quadrum_addere(s, flos[k % VII % III], _v(x - d, y, z),
            _v(x, y, z - d), _v(x + d, y, z), _v(x, y, z + d),
            _v(x, -1.0f, z));
    }
    redde _pratum_finire(piscina, s, FALSUM, figura);
}

/* abietes circa pratum: finem campi monstrant */
interior b32
_silvam_struere (
    Piscina* piscina,
       Sors* sors,
     Figura* figura)
{
     StatuaStructor* s = statua_structor_creare(piscina);
                s32  truncus = statua_structor_materia(s, 98.0f, 72.0f,
                    52.0f, FALSUM);
                s32 coma[III];
                i32 k;
                i32 j;

    coma[ZEPHYRUM] = statua_structor_materia(s, 58.0f, 104.0f, 66.0f,
        FALSUM);
    coma[I] = statua_structor_materia(s, 74.0f, 118.0f, 62.0f,
        FALSUM);
    coma[II] = statua_structor_materia(s, 48.0f, 92.0f, 70.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < ARBORES; k++)
    {
        f32 x;
        f32 z;
        f32 h;

        _locum_ducere(sors, VORAGO_CAMPI_RADIUS + 6.0f, 62.0f, &x, &z);
        h = 4.0f + sors_f32(sors) * 4.0f;
        statua_structor_tubus(s, truncus, _v(x, 0.0f, z), h * 0.045f,
            _v(x, h * 0.3f, z), h * 0.035f, VI, 0.0f, 1.0f, FALSUM);
        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 y = h * (0.18f + 0.24f * (f32)j);

            statua_structor_tubus(s, coma[(k + j) % III], _v(x, y, z),
                h * (0.27f - 0.07f * (f32)j), _v(x, y + h * 0.36f, z),
                0.0f, IX, 0.0f, 1.0f, FALSUM);
        }
    }
    redde _figuram_ponere(piscina, statua_structor_finire(s), figura);
}

/* paries radii I, profunditas VIII: strata deorsum obscuriora */
interior b32
_puteum_struere (
    Piscina* piscina,
     Figura* figura)
{
    hic_manens constans f32 STRATA[][IV] = {
        { 0.0f, 92.0f, 120.0f, 52.0f }, { 0.07f, 112.0f, 78.0f, 50.0f },
        { 0.35f, 98.0f, 68.0f, 45.0f }, { 0.75f, 78.0f, 54.0f, 38.0f },
        { 1.2f, 56.0f, 39.0f, 29.0f }, { 1.8f, 36.0f, 26.0f, 21.0f },
        { 2.5f, 20.0f, 15.0f, 14.0f }, { 3.4f, 9.0f, 7.0f, 8.0f },
        { 8.0f, 0.0f, 0.0f, 0.0f }
    };
    StatuaStructor* s = statua_structor_creare(piscina);
               i32  k;
               i32  j;

    per (j = ZEPHYRUM; j + I < (i32)(magnitudo(STRATA)
        / magnitudo(STRATA[ZEPHYRUM])); j++)
    {
        s32 materia = statua_structor_materia(s, STRATA[j][I],
            STRATA[j][II], STRATA[j][III], FALSUM);
        f32 summum  = -STRATA[j][ZEPHYRUM];
        f32 imum    = -STRATA[j + I][ZEPHYRUM];

        per (k = ZEPHYRUM; k < PUTEI_LATERA; k++)
        {
            f32 a = (f32)k * 2.0f * PI / (f32)PUTEI_LATERA;
            f32 b = (f32)(k + I) * 2.0f * PI / (f32)PUTEI_LATERA;
            StereometriaVector p = _v((f32)cos((f64)a), imum,
                (f32)sin((f64)a));
            StereometriaVector q = _v((f32)cos((f64)b), imum,
                (f32)sin((f64)b));

            /* facies ad axem spectat: intus = extra parietem */
            _quadrum_addere(s, materia, _v(p.x, summum, p.z),
                _v(q.x, summum, q.z), q, p,
                _v(p.x * 2.0f, (summum + imum) * 0.5f, p.z * 2.0f));
            si (imum <= -8.0f)
            {
                statua_structor_triangulum(s, materia, p, q,
                    _v(0.0f, imum, 0.0f), _v(0.0f, imum - 1.0f, 0.0f),
                    NIHIL);
            }
        }
    }
    redde _figuram_ponere(piscina, statua_structor_finire(s), figura);
}

VoragoPictura*
vorago_pictura_creare (
                  Piscina* piscina,
    constans VoragoCampus* campus)
{
    VoragoPictura* p;
             Sors  sors;
              b32  bene = VERUM;
              i32  k;

    p = (VoragoPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->campus = campus;
    sors_seminare(&sors, XXIII, ZEPHYRUM);
    per (k = ZEPHYRUM; k < VORAGO_FORMAE && bene; k++)
    {
        constans VoragoForma* f = &campus->formae[k];

        bene = f->genus == VORAGO_SAXUM
            ? _figuram_ponere(piscina, f->statua, &p->formae[k])
            : f->genus == VORAGO_TRUNCUS
            ? _truncum_struere(piscina, f, &p->formae[k])
            : _palum_struere(piscina, f, &p->formae[k]);
    }
    bene = bene && _solum_struere(piscina, &sors, &p->solum)
        && _herbas_struere(piscina, &sors, &p->herbae)
        && _silvam_struere(piscina, &sors, &p->silva)
        && _puteum_struere(piscina, &p->puteus);
    redde bene ? p : NIHIL;
}


/* ==================================================
 * Quadrum
 * ================================================== */

vacuum
vorago_visus_capere (
    constans VoragoLudus* ludus,
             VoragoVisus* visus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        visus->situs[k] = corpora_situs(ludus->mundus,
            ludus->corpora[k]);
    }
    visus->x                 = ludus->x;
    visus->z                 = ludus->z;
    visus->radius            = ludus->radius;
    visus->oculus_x          = ludus->oculus_x;
    visus->oculus_z          = ludus->oculus_z;
    visus->oculus_distantia  = ludus->oculus_distantia;
}

interior f32
_inter (
    f32 prior,
    f32 nunc,
    f32 pars)
{
    redde prior + (nunc - prior) * pars;
}

interior vacuum
_figuram_locare (
         StatuaLocatae* index,
       constans Figura* figura,
    StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = figura->statua;
    l.matrices  = figura->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_rem_locare (
     constans VoragoPictura* p,
              StatuaLocatae* index,
                        i32  k,
      constans CorporaSitus* prior,
      constans CorporaSitus* nunc,
                        f32  pars)
{
      constans VoragoRes* r      = &p->campus->res[k];
    constans VoragoForma* f      = &p->campus->formae[r->forma];
                     f32  scala  = f->scala * r->mensura;
      StereometriaMatrix  m;

    m = stereometria_ex_trs(
        stereometria_miscere(prior->positio, nunc->positio, pars),
        stereometria_quaternio_slerp(prior->versio, nunc->versio,
            pars),
        _v(scala, scala, scala));
    m = stereometria_multiplicare(m, stereometria_translatio(
        stereometria_scalare(f->origo, -1.0f)));
    _figuram_locare(index, &p->formae[r->forma], m);
}

interior StatuaPictrixLux
_lux (
    f32 distantia,
    f32 x,
    f32 z,
    f32 radius)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    lux.sol[ZEPHYRUM]       = 2.5f;
    lux.sol[I]              = 2.25f;
    lux.sol[II]             = 1.85f;
    lux.umbrarum_distantia  = distantia * 1.05f;
    lux.nebulae_densitas    = 0.0015f;
    lux.marginum_umbra      = 0.18f;
    lux.puteus[ZEPHYRUM]    = x;
    lux.puteus[I]           = z;
    lux.puteus[II]          = radius;
    redde lux;
}

b32
vorago_pictura_pingere (
           VoragoPictura* p,
           StatuaLocatae* index,
           StatuaPictrix* sp,
    constans VoragoLudus* ludus,
    constans VoragoVisus* prior,
                     f32  pars,
                     i32  latitudo,
                     i32  altitudo,
     StatuaPictrixNumeri* numeri)
{
        StatuaOculus oculus;
         VoragoVisus nunc;
    StatuaPictrixLux lux;
                 f64 angulus = (f64)(ludus->mores.oculi_inclinatio * PI
                     / 180.0f);
                 f32 x;
                 f32 z;
                 f32 radius;
                 f32 distantia;
                 i32 k;

    vorago_visus_capere(ludus, &nunc);
    x       = _inter(prior->x, nunc.x, pars);
    z       = _inter(prior->z, nunc.z, pars);
    radius  = _inter(prior->radius, nunc.radius, pars);
    distantia  = _inter(prior->oculus_distantia, nunc.oculus_distantia,
        pars);
    statua_locatae_vacare(index);
    _figuram_locare(index, &p->solum, stereometria_identitas());
    _figuram_locare(index, &p->herbae, stereometria_identitas());
    _figuram_locare(index, &p->silva, stereometria_identitas());
    /* polygonum circulum tegat, ne rima appareat */
    _figuram_locare(index, &p->puteus, stereometria_ex_trs(
        _v(x, 0.0f, z), stereometria_quaternio_identitas(),
        _v(radius * 1.004f, radius, radius * 1.004f)));
    per (k = ZEPHYRUM; k < p->campus->numerus; k++)
    {
        si (   nunc.situs[k].positio.y > -8.0f * radius
            && corpora_vivit(ludus->mundus, ludus->corpora[k]))
        {
            _rem_locare(p, index, k, &prior->situs[k], &nunc.situs[k],
                pars);
        }
    }

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = _v(
        _inter(prior->oculus_x, nunc.oculus_x, pars),
        distantia * (f32)sin(angulus),
        _inter(prior->oculus_z, nunc.oculus_z, pars)
            + distantia * (f32)cos(angulus));
    oculus.inclinatio   = ludus->mores.oculi_inclinatio;
    oculus.campus       = ludus->mores.oculi_campus;
    oculus.prope        = 0.1f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = _v(-0.55f, 1.0f, 0.35f);
    lux                 = _lux(distantia, x, z, radius);
    redde statua_locatae_parare(index, sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
            ZEPHYRUM, latitudo, altitudo, &lux, numeri);
}
