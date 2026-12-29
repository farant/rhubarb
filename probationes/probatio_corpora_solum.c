/* probatio_corpora_solum.c - solum cum foramine (corpora_solum.h)
 *
 * Casus noti manu computati; deinde solida et capsulae fortuitae
 * contra iudicem qui oram minutatim percurrit et angulos omnes in
 * duplici accuratione metitur.
 */
#include "latina.h"
#include "corpora_forma.h"
#include "corpora_solum.h"
#include "credo.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN               0xF0A6u
#define FORTUITA            MD
#define PUNCTA_IUDICIS      MMM
#define MARGO               0.02f

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior CorporaSitus
_situs (
    f32 x,
    f32 y,
    f32 z)
{
    CorporaSitus s = corpora_situs_identitas();

    s.positio = _v(x, y, z);
    redde s;
}

interior CorporaSolum
_solum (
    f32 radius)
{
    CorporaSolum s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.foramen.radius  = radius;
    s.recessus        = 0.05f;
    redde s;
}

interior i32
_partis (
    constans CorporaSoliTactus* t,
               CorporaSoliPars  pars)
{
    i32 n = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < t->punctorum; i++)
    {
        n += t->puncta[i].pars == pars ? I : ZEPHYRUM;
    }
    redde n;
}

interior vacuum
_sectio_nota (
    CredoContextus* contextus)
{
         CorporaSolum s = _solum(1.0f);
      CorporaConvexum capsa;
      CorporaConvexum tabula;
         CorporaForma f;
         CorporaSitus situs;
    CorporaSoliTactus t;
                  i32 i;

    (vacuum)contextus;
    corpora_convexum_capsa(_v(0.5f, 0.5f, 0.5f), &capsa);
    corpora_convexum_capsa(_v(2.0f, 0.1f, 0.2f), &tabula);
    f = corpora_forma_convexum(&capsa);
    /* procul a foramine: quattuor anguli sursum */
    situs = _situs(5.0f, 0.499f, 0.0f);
    CREDO_VERUM (corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO,
        &t));
    CREDO_AEQUALIS_I32 (t.punctorum, IV);
    CREDO_AEQUALIS_I32 (t.planorum, IV);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.001f,
        1.0e-5f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].normalis.y, 1.0f,
        1.0e-6f);
    /* dimidia super foramen: duo anguli, duae costae in ora, omnia
     * sursum */
    situs = _situs(1.2f, 0.499f, 0.0f);
    CREDO_VERUM (corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO,
        &t));
    CREDO_AEQUALIS_I32 (t.planorum, II);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_ORA), II);
    per (i = ZEPHYRUM; i < t.punctorum; i++)
    {
        CREDO_F32_PROXIMUS (t.puncta[i].normalis.y, 1.0f, 1.0e-6f);
        CREDO_F32_PROXIMUS (t.puncta[i].profunditas, 0.001f, 1.0e-5f);
    }
    per (i = t.planorum; i < t.punctorum; i++)
    {
        /* costa z = +-0.5 circulum in x = sqrt(0.75) transit */
        CREDO_F32_PROXIMUS (t.puncta[i].locus.x, 0.8660254f, 1.0e-4f);
    }
    /* foramen sub capsa totum: quattuor anguli */
    s.foramen.radius  = 0.3f;
    situs             = _situs(0.0f, 0.499f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.punctorum, IV);
    CREDO_AEQUALIS_I32 (t.planorum, IV);
    /* capsa tota in foramine: nihil tangit */
    s.foramen.radius = 1.0f;
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.punctorum, ZEPHYRUM);
    /* tabula foramen iungit: anguli quattuor extra, costae orae */
    f      = corpora_forma_convexum(&tabula);
    situs  = _situs(0.0f, 0.1f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.planorum, IV);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_ORA), IV);
    /* capsa infra oram paene parietem tangens: medium versus */
    f      = corpora_forma_convexum(&capsa);
    situs  = _situs(0.4f, -3.0f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, 0.3f, &t);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_PLANUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_PARIES), IV);
    CREDO_VERUM (t.puncta[ZEPHYRUM].normalis.x < 0.0f);
    /* foramen clausum: planum ubique */
    s.foramen.radius  = 0.0f;
    situs             = _situs(0.0f, 0.499f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.planorum, IV);
    /* argumenta prava */
    CREDO_FALSUM (corpora_solum_quaerere(NIHIL, &f, &situs, NIHIL,
        MARGO, &t));
    CREDO_FALSUM (corpora_solum_quaerere(&s, &f, &situs, NIHIL, -1.0f,
        &t));
    CREDO_AEQUALIS_I32 (t.punctorum, ZEPHYRUM);
}

interior vacuum
_sectio_rotunda (
    CredoContextus* contextus)
{
         CorporaSolum s = _solum(1.0f);
         CorporaForma f;
         CorporaSitus situs;
    CorporaSoliTactus t;
                  i32 i;

    (vacuum)contextus;
    f      = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f);
    situs  = _situs(3.0f, 0.49f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.punctorum, I);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.01f,
        1.0e-5f);
    /* centrum 0.3 intra oram et 0.4 supra: normalis (-0.6, 0.8) */
    situs = _situs(0.7f, 0.4f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.punctorum, I);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].normalis.x, -0.6f,
        1.0e-5f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].normalis.y, 0.8f, 1.0e-5f);
    CREDO_F32_PROXIMUS (t.puncta[ZEPHYRUM].profunditas, 0.0f,
        1.0e-5f);
    /* sphaera foramine latior in ora sedet: quattuor latera */
    f      = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 1.25f);
    situs  = _situs(0.0f, 0.75f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_ORA), IV);
    per (i = ZEPHYRUM; i < t.punctorum; i++)
    {
        CREDO_F32_PROXIMUS (t.puncta[i].normalis.y, 0.6f, 1.0e-5f);
        CREDO_F32_PROXIMUS (t.puncta[i].profunditas, 0.0f, 1.0e-5f);
    }
    /* capsula foramen iungit: duo capita, duo loci in ora */
    f = corpora_forma_capsula(_v(-2.0f, 0.0f, 0.3f), _v(2.0f, 0.0f,
        0.3f), 0.2f);
    situs = _situs(0.0f, 0.2f, 0.0f);
    corpora_solum_quaerere(&s, &f, &situs, NIHIL, MARGO, &t);
    CREDO_AEQUALIS_I32 (t.planorum, II);
    CREDO_AEQUALIS_I32 (_partis(&t, CORPORA_SOLI_ORA), II);
    per (i = t.planorum; i < t.punctorum; i++)
    {
        CREDO_F32_PROXIMUS (t.puncta[i].normalis.y, 1.0f, 1.0e-4f);
        CREDO_F32_PROXIMUS (t.puncta[i].profunditas, 0.0f, 1.0e-4f);
    }
}


/* ==================================================
 * IUDEX
 * ================================================== */

/* quantum solidum terram penetret: anguli via breviore, ora ad
 * faciem proximam */
interior f64
_iudicare (
         constans CorporaSolum* s,
      constans CorporaConvexum* k,
         constans CorporaSitus* situs)
{
    f64 maxima = -1.0;
    i32 i;
    i32 n;

    per (i = ZEPHYRUM; i < k->angulorum; i++)
    {
        StereometriaVector p = corpora_situs_punctum(situs,
            k->anguli[i]);
        f64 sub    = -(f64)p.y;
        f64 extra  = sqrt((f64)p.x * (f64)p.x + (f64)p.z * (f64)p.z)
            - (f64)s->foramen.radius;

        /* paries recedit */
        si (sub > 0.0)
        {
            extra -= (f64)s->recessus * sub;
        }
        sub     = extra < sub ? extra : sub;
        maxima  = sub > maxima ? sub : maxima;
    }
    per (n = ZEPHYRUM; n < PUNCTA_IUDICIS; n++)
    {
        f64 angulus  = 6.283185307179586 * (f64)n
            / (f64)PUNCTA_IUDICIS;
                       f64 minima   = 1.0e9;
        StereometriaVector q = _v((f32)cos(angulus)
            * s->foramen.radius, 0.0f, (f32)sin(angulus)
            * s->foramen.radius);

        q = stereometria_quaternio_vertere(
            stereometria_quaternio_coniugare(situs->versio),
            stereometria_subtrahere(q, situs->positio));
        per (i = ZEPHYRUM; i < k->facierum && minima > maxima; i++)
        {
            f64 d = (f64)k->facies[i].distantia
                - (f64)stereometria_productum(k->facies[i].normalis,
                q);

            minima = d < minima ? d : minima;
        }
        maxima = minima > maxima ? minima : maxima;
    }
    redde maxima;
}

/* saxum aut capsa fortuita circa oram */
interior vacuum
_fortuitum (
               Sors* s,
    CorporaConvexum* k,
       CorporaSitus* situs,
       CorporaSolum* solum)
{
      StereometriaVector puncta[XII];
      StereometriaVector dimidium;
                     f32 a;
                     f32 b;
                     f32 d;
                     i32 i;

    fac
    {
        dimidium.x = 0.1f + sors_f32(s) * 0.9f;
        dimidium.y = 0.1f + sors_f32(s) * 0.9f;
        dimidium.z = 0.1f + sors_f32(s) * 0.9f;
        si (sors_f32(s) < 0.5f)
        {
            corpora_convexum_capsa(dimidium, k);
        }
        alioquin
        {
            per (i = ZEPHYRUM; i < XII; i++)
            {
                puncta[i].x = (sors_f32(s) * 2.0f - 1.0f) * dimidium.x;
                puncta[i].y = (sors_f32(s) * 2.0f - 1.0f) * dimidium.y;
                puncta[i].z = (sors_f32(s) * 2.0f - 1.0f) * dimidium.z;
            }
            corpora_convexum_struere(puncta, XII, k);
        }
    }
    dum (k->facierum == ZEPHYRUM);
    *solum = _solum(0.3f + sors_f32(s) * 2.0f);
    /* locus in ora: directio ex quadrato, sine functionibus */
    fac
    {
        a = sors_f32(s) * 2.0f - 1.0f;
        b = sors_f32(s) * 2.0f - 1.0f;
        d = a * a + b * b;
    }
    dum (d < 0.01f || d > 1.0f);
    d = (solum->foramen.radius + sors_f32(s) * 1.6f - 0.8f)
        / (f32)sqrt((f64)d);
    situs->positio.x  = a * d;
    situs->positio.z  = b * d;
    situs->positio.y  = sors_f32(s) * 1.4f - 0.5f;
    situs->versio.x   = sors_f32(s) * 2.0f - 1.0f;
    situs->versio.y   = sors_f32(s) * 2.0f - 1.0f;
    situs->versio.z   = sors_f32(s) * 2.0f - 1.0f;
    situs->versio.w   = sors_f32(s) * 2.0f - 1.001f;
    si (sors_f32(s) < 0.3f)
    {
        /* iacens: costae et facies horae fere parallelae */
        situs->versio.x = 0.001f * situs->versio.x;
        situs->versio.z = 0.001f * situs->versio.z;
    }
    situs->versio = stereometria_quaternio_normalizare(situs->versio);
}

/* solidum in positione qua terram vix tangit ponere: ab alto
 * descendere donec iudex penetrationem @profunditate sentit */
interior b32
_demittere (
         constans CorporaSolum* s,
      constans CorporaConvexum* k,
                  CorporaSitus* situs,
                           f64  profunditas)
{
    f32 altum  = 4.0f;
    f32 imum   = -6.0f;
    i32 i;

    situs->positio.y = imum;
    si (_iudicare(s, k, situs) < profunditas)
    {
        redde FALSUM;    /* cadit: nihil obstat */
    }
    per (i = ZEPHYRUM; i < XX; i++)
    {
        f32 medium = 0.5f * (altum + imum);

        situs->positio.y = medium;
        si (_iudicare(s, k, situs) > profunditas)
        {
            imum = medium;
        }
        alioquin
        {
            altum = medium;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_iudex (
    CredoContextus* contextus)
{
        Sors fons;
         i32 i;
         i32 tangentia  = ZEPHYRUM;
         i32 orae       = ZEPHYRUM;
         i32 omissa     = ZEPHYRUM;
         i32 ficta      = ZEPHYRUM;
         i32 coni       = ZEPHYRUM;
         i32 manent     = ZEPHYRUM;
         f64 pessima    = 0.0;

    (vacuum)contextus;
    sors_seminare(&fons, SEMEN, ZEPHYRUM);
    per (i = ZEPHYRUM; i < FORTUITA; i++)
    {
           CorporaConvexum k;
              CorporaSolum s;
              CorporaSitus situs;
         CorporaSoliTactus t;
              CorporaForma f;
                       f64 iudicium;
                       i32 n;
                       i32 m;

        _fortuitum(&fons, &k, &situs, &s);
        f = corpora_forma_convexum(&k);
        si (!_demittere(&s, &k, &situs, 0.02))
        {
            perge;
        }
        iudicium = _iudicare(&s, &k, &situs);
        corpora_solum_quaerere(&s, &f, &situs, NIHIL, 0.0f, &t);
        tangentia++;
        omissa += t.punctorum == ZEPHYRUM && iudicium > 0.004
            ? I : ZEPHYRUM;
        orae   += _partis(&t, CORPORA_SOLI_ORA) > ZEPHYRUM ? I
            : ZEPHYRUM;
        per (n = ZEPHYRUM; n < t.punctorum; n++)
        {
            constans CorporaSoliPunctum* p = &t.puncta[n];
                                    f32  x = -p->locus.x;
                                    f32  z = -p->locus.z;
                                    f32  d;

            d = (f32)sqrt((f64)(x * x + z * z));
            /* normalis inter sursum et medium versus, unitaria */
            si (   p->normalis.y < -1.0e-4f
                || p->normalis.x * x + p->normalis.z * z < -1.0e-3f
                || fabs((f64)(p->normalis.x * z - p->normalis.z * x))
                > 0.05 * (f64)d
                || fabs((f64)stereometria_productum(p->normalis,
                p->normalis) - 1.0) > 1.0e-4)
            {
                coni++;
            }
        }
        /* tribus millimetris supra terram suspensum nihil tangit */
        si (_demittere(&s, &k, &situs, -0.003))
        {
            corpora_solum_quaerere(&s, &f, &situs, NIHIL, 0.0f, &t);
            per (n = ZEPHYRUM; n < t.punctorum; n++)
            {
                /* iudex oram per quinque fere millimetra legit */
                ficta += t.puncta[n].profunditas > 0.002f ? I
                    : ZEPHYRUM;
            }
            _demittere(&s, &k, &situs, 0.02);
        }
        /* solutor simplicissimus: per tactum pessimum expellere */
        per (m = ZEPHYRUM; m < CC; m++)
        {
            i32 pessimus = ZEPHYRUM;

            corpora_solum_quaerere(&s, &f, &situs, NIHIL, 0.0f, &t);
            si (t.punctorum == ZEPHYRUM)
            {
                frange;
            }
            per (n = I; n < t.punctorum; n++)
            {
                pessimus = t.puncta[n].profunditas
                    > t.puncta[pessimus].profunditas ? n : pessimus;
            }
            si (t.puncta[pessimus].profunditas < 1.0e-4f)
            {
                frange;
            }
            situs.positio = stereometria_addere(situs.positio,
                stereometria_scalare(t.puncta[pessimus].normalis,
                t.puncta[pessimus].profunditas));
        }
        iudicium  = _iudicare(&s, &k, &situs);
        pessima   = iudicium > pessima ? iudicium : pessima;
        manent    += iudicium > 0.003 ? I : ZEPHYRUM;
    }
    imprimere("\n    iudex: tangentia %u, orae %u, omissa %u, ficta "
        "%u, extra conum %u, post expulsionem manent %u (max %.5f)\n",
        tangentia, orae, omissa, ficta, coni, manent, pessima);
    CREDO_VERUM (tangentia > M);
    CREDO_VERUM (orae > CCC);
    CREDO_AEQUALIS_I32 (omissa, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (ficta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (coni, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (manent, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nota", _sectio_nota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rotunda", _sectio_rotunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudex", _sectio_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_solum", SECTIONES);
}
