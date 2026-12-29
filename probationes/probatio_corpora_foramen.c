/* probatio_corpora_foramen.c - corpora circa foramen (corpora.h)
 *
 * Scenae sine fenestra: capsa dimidia super foramen, columna in ora,
 * foramen sub capsa transiens, tabula foramen iungens, sphaera
 * intrans, foramen crescens, saxa quae transeunt, celeria, excitatio,
 * status servatus, fila. bita: digestum fixum.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "corpora_solum.h"
#include "credo.h"
#include "opifices.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN                0xF0A7u
#define BITORUM_DIGESTUM     0x3DBDE469u
#define CORPORA_THEATRI      CCLVI
#define LIMES                -8.0f
/* cosinus unius gradus */
#define COS_UNIUS            0.99985

nomen structura {
          Piscina* piscina;
    CorporaMundus* mundus;
 CorporaManubrium  corpora[CORPORA_THEATRI];
              i32  numerus;
} Theatrum;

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

/* solum in y = 0 cum foramine in origine */
interior vacuum
_aperire (
    Theatrum* t,
         f32  radius)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();
    CorporaSoliMores s = corpora_solum_ordinarium();

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora               = CORPORA_THEATRI;
    c.formae                = CORPORA_THEATRI;
    c.tactus                = 4096u;
    c.convexa               = CXXVIII;
    m.limes_cadendi         = LIMES;
    s.solum.foramen.radius  = radius;
    t->piscina = piscina_generare_dynamicum("probatio_corpora_foramen",
        1048576u);
    t->mundus  = corpora_creare(t->piscina, &c, &m);
    CREDO_NON_NIHIL (t->mundus);
    CREDO_VERUM (corpora_solum_ponere(t->mundus, &s));
}

interior vacuum
_claudere (
    Theatrum* t)
{
    CREDO_VERUM (corpora_sani(t->mundus));
    piscina_destruere(t->piscina);
}

interior i32
_formam_ponere (
        Theatrum* t,
    CorporaSitus  situs,
    CorporaForma  forma)
{
    i32 i = t->numerus++;

    t->corpora[i] = corpora_addere(t->mundus, CORPORA_MOBILE, &situs);
    CREDO_VERUM (corpora_formam_addere(t->mundus, t->corpora[i],
        &forma, NIHIL, NIHIL));
    redde i;
}

interior i32
_capsam_ponere (
              Theatrum* t,
          CorporaSitus  situs,
    StereometriaVector  dimidium)
{
    CorporaConvexum c;

    corpora_convexum_capsa(dimidium, &c);
    redde _formam_ponere(t, situs, corpora_forma_convexum(&c));
}

interior i32
_saxum_ponere (
        Theatrum* t,
            Sors* s,
    CorporaSitus  situs,
             f32  radius)
{
    StereometriaVector puncta[XVI];
       CorporaConvexum c;
                   i32 i;

    per (i = ZEPHYRUM; i < XVI; i++)
    {
        f32 x = sors_f32(s) * 2.0f - 1.0f;
        f32 y = sors_f32(s) * 2.0f - 1.0f;
        f32 z = sors_f32(s) * 2.0f - 1.0f;

        puncta[i] = stereometria_scalare(stereometria_normalizare(
            _v(x, y, z + 0.001f)), radius);
    }
    corpora_convexum_struere(puncta, XVI, &c);
    redde _formam_ponere(t, situs, corpora_forma_convexum(&c));
}

interior vacuum
_currere (
    Theatrum* t,
         i32  gradus)
{
    dum (gradus-- > ZEPHYRUM)
    {
        corpora_gradi(t->mundus, NIHIL);
    }
}

interior StereometriaVector
_locus (
    constans Theatrum* t,
                  i32  i)
{
    redde corpora_situs(t->mundus, t->corpora[i]).positio;
}

/* cosinus inclinationis: axis y corporis cum verticali */
interior f64
_rectum (
    constans Theatrum* t,
                  i32  i)
{
    redde (f64)stereometria_quaternio_vertere(corpora_situs(t->mundus,
        t->corpora[i]).versio, _v(0.0f, 1.0f, 0.0f)).y;
}


/* ==================================================
 * SCENAE
 * ================================================== */

/* capsa unius metri; foramen (radius 1.5) lente ad eam venit.
 * Fulcrum finitur recta per loca ubi latera circulum transeunt:
 * sqrt(1.5^2 - 0.5^2) = 1.41421 a centro foraminis */
interior vacuum
_sectio_dimidia (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 c;
         i32 i;
         f64 inclinata  = 0.0;
         f64 trahitur   = 0.0;

    (vacuum)contextus;
    /* manet: centrum molis duobus centimetris extra fulcrum */
    _aperire(&t, 1.5f);
    c = _capsam_ponere(&t, _situs(1.4342f, 0.5f, 0.0f), _v(0.5f, 0.5f,
        0.5f));
    _currere(&t, DC);
    CREDO_VERUM (_rectum(&t, c) > COS_UNIUS);
    CREDO_F32_PROXIMUS (_locus(&t, c).x, 1.4342f, 0.003f);
    CREDO_F32_PROXIMUS (_locus(&t, c).y, 0.5f, 0.007f);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[c]));
    _claudere(&t);
    /* cadit: totidem intus */
    _aperire(&t, 1.5f);
    c = _capsam_ponere(&t, _situs(1.3942f, 0.5f, 0.0f), _v(0.5f, 0.5f,
        0.5f));
    _currere(&t, DC);
    CREDO_VERUM (_locus(&t, c).y < LIMES);
    _claudere(&t);
    /* foramen decem centimetris per secundam venit */
    _aperire(&t, 1.5f);
    c = _capsam_ponere(&t, _situs(2.2f, 0.5f, 0.0f), _v(0.5f, 0.5f,
        0.5f));
    per (i = ZEPHYRUM; i < MCC && inclinata == 0.0; i++)
    {
        corpora_foramen_petere(t.mundus, (f32)i * (0.1f / 60.0f),
            0.0f, 1.5f);
        corpora_gradi(t.mundus, NIHIL);
        trahitur = fabs((f64)_locus(&t, c).x - 2.2);
        si (_rectum(&t, c) < COS_UNIUS)
        {
            inclinata = (f64)_locus(&t, c).x
                - (f64)corpora_foramen(t.mundus).x;
        }
    }
    _currere(&t, CCC);
    imprimere("\n    dimidia: inclinatur ad %.4f (computatum 1.4142), "
        "ante mota %.4f\n", inclinata, trahitur);
    CREDO_VERUM (fabs(inclinata - 1.41421) < 0.05);
    CREDO_VERUM (_locus(&t, c).y < LIMES);
    _claudere(&t);
}

/* columna: inclinatur, circa oram vertitur, cadit; sine tremore */
interior vacuum
_sectio_columna (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 c;
         i32 i;
         i32 retro   = ZEPHYRUM;
         i32 lapsa   = ZEPHYRUM;
         f64 prior   = 1.0;
         f64 saltus  = 0.0;

    (vacuum)contextus;
    _aperire(&t, 1.2f);
    c = _capsam_ponere(&t, _situs(1.15f, 1.0f, 0.0f), _v(0.15f, 1.0f,
        0.15f));
    per (i = ZEPHYRUM; i < DC && lapsa == ZEPHYRUM; i++)
    {
        f64 r;
        f64 v;

        corpora_gradi(t.mundus, NIHIL);
        corpora_lapsa(t.mundus, &lapsa);
        r = _rectum(&t, c);
        v = (f64)corpora_velocitas(t.mundus, t.corpora[c]).y;
        /* donec supina est, semper magis inclinatur */
        si (prior > 0.1)
        {
            retro += r > prior + 1.0e-5 ? I : ZEPHYRUM;
        }
        saltus  = v > saltus ? v : saltus;
        prior   = r;
    }
    imprimere("\n    columna: cecidit post %u gradus, retro %u, "
        "sursum max %.3f m/s\n", i, retro, saltus);
    CREDO_VERUM (lapsa == I);
    CREDO_AEQUALIS_I32 (retro, ZEPHYRUM);
    CREDO_VERUM (saltus < 0.05);
    _claudere(&t);
}

/* foramen parvum sub capsa transit: nec salit nec trahitur */
interior vacuum
_sectio_transitus (
    CredoContextus* contextus)
{
    hic_manens constans f32 CELERITATES[IV] = { 0.5f, 2.0f, 5.0f,
        10.0f };
    hic_manens constans f32 LATERA[III]  = { 0.0f, 0.35f, 0.6f };
                        f64 salit        = 0.0;
                        f64 mota         = 0.0;
                        i32 i;
                        i32 k;
                        i32 g;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < IV; i++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
              Theatrum t;
          CorporaSitus situs = _situs(0.0f, 0.5f, 0.0f);
                   i32 c;
    StereometriaVector locus;

            _aperire(&t, 0.35f);
            corpora_foramen_petere(t.mundus, -3.0f, LATERA[k], 0.35f);
            _currere(&t, LX);
            /* capsa oblique posita */
            situs.versio.y  = 0.2f * (f32)k;
            situs.versio    = stereometria_quaternio_normalizare(
                situs.versio);
            c = _capsam_ponere(&t, situs, _v(0.5f, 0.5f, 0.5f));
            _currere(&t, XX);
            locus = _locus(&t, c);
            per (g = ZEPHYRUM; g < MM
                && corpora_foramen(t.mundus).x < 3.0f; g++)
            {
                StereometriaVector p;
                               f64 d;

                corpora_foramen_petere(t.mundus,
                    corpora_foramen(t.mundus).x + CELERITATES[i]
                    / 60.0f, LATERA[k], 0.35f);
                corpora_gradi(t.mundus, NIHIL);
                p      = _locus(&t, c);
                d      = (f64)(p.y - locus.y);
                salit  = d > salit ? d : salit;
                d      = sqrt((f64)((p.x - locus.x) * (p.x - locus.x)
                    + (p.z - locus.z) * (p.z - locus.z)));
                mota   = d > mota ? d : mota;
            }
            CREDO_VERUM (_rectum(&t, c) > COS_UNIUS);
            _claudere(&t);
        }
    }
    imprimere("\n    transitus: capsa salit %.5f, movetur %.5f\n",
        salit, mota);
    CREDO_VERUM (salit < 0.004);
    CREDO_VERUM (mota < 0.01);
}

interior vacuum
_sectio_tabula (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 c;
         i32 i;
         f64 minima = 1.0;

    (vacuum)contextus;
    _aperire(&t, 1.0f);
    c = _capsam_ponere(&t, _situs(0.0f, 0.3f, 0.2f), _v(1.4f, 0.05f,
        0.15f));
    _currere(&t, DC);
    per (i = ZEPHYRUM; i < DC; i++)
    {
        /* foramen sub ea huc illuc currit */
        corpora_foramen_petere(t.mundus, i % CC < C ? 0.3f : -0.3f,
            0.0f, 1.0f);
        corpora_gradi(t.mundus, NIHIL);
        minima = (f64)_locus(&t, c).y < minima ? (f64)_locus(&t,
            c).y : minima;
    }
    imprimere("\n    tabula: ima %.4f (0.05), inclinata %.6f\n", minima,
        1.0 - _rectum(&t, c));
    CREDO_VERUM (minima > 0.042);
    CREDO_VERUM (_rectum(&t, c) > COS_UNIUS);
    CREDO_F32_PROXIMUS (_locus(&t, c).x, 0.0f, 0.02f);
    _claudere(&t);
}

interior vacuum
_sectio_sphaera (
    CredoContextus* contextus)
{
              Theatrum t;
                   i32 c;
    StereometriaVector p;

    (vacuum)contextus;
    /* angustior intrat */
    _aperire(&t, 0.8f);
    c = _formam_ponere(&t, _situs(2.5f, 0.3f, 0.1f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f));
    corpora_velocitatem_ponere(t.mundus, t.corpora[c], _v(-1.5f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 5.0f));
    _currere(&t, 400u);
    CREDO_VERUM (_locus(&t, c).y < LIMES);
    _claudere(&t);
    /* latior in ora sedet: altitudo sqrt(0.5^2 - 0.4^2) = 0.3 */
    _aperire(&t, 0.4f);
    c = _formam_ponere(&t, _situs(0.05f, 0.9f, 0.02f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f));
    _currere(&t, DC);
    p = _locus(&t, c);
    imprimere("\n    sphaera latior: (%.4f %.4f %.4f), quiescit %d\n",
        p.x, p.y, p.z, corpora_quiescit(t.mundus, t.corpora[c]));
    CREDO_F32_PROXIMUS (p.x, 0.0f, 0.01f);
    CREDO_F32_PROXIMUS (p.y, 0.3f, 0.012f);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[c]));
    /* foramen crescit: transit */
    corpora_foramen_petere(t.mundus, 0.0f, 0.0f, 0.55f);
    _currere(&t, CC);
    CREDO_VERUM (_locus(&t, c).y < LIMES);
    _claudere(&t);
    /* capsula foramen iungit, deinde per finem intrat */
    _aperire(&t, 0.5f);
    c = _formam_ponere(&t, _situs(0.0f, 0.3f, 0.0f),
        corpora_forma_capsula(_v(-0.8f, 0.0f, 0.0f), _v(0.8f, 0.0f,
        0.0f), 0.15f));
    _currere(&t, CCC);
    CREDO_F32_PROXIMUS (_locus(&t, c).y, 0.15f, 0.007f);
    corpora_foramen_petere(t.mundus, 0.8f, 0.0f, 0.9f);
    _currere(&t, CCC);
    CREDO_VERUM (_locus(&t, c).y < LIMES);
    _claudere(&t);
}

/* saxa et capsae iacent; foramen sub eis crescit */
interior vacuum
_sectio_crescens (
    CredoContextus* contextus)
{
    Theatrum t;
        Sors s;
         i32 i;
         i32 k;
         i32 cadentia  = ZEPHYRUM;
         f64 sursum    = 0.0;

    (vacuum)contextus;
    _aperire(&t, 0.0f);
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    per (i = ZEPHYRUM; i < XXXVI; i++)
    {
        CorporaSitus situs = _situs((f32)(i % VI) * 0.9f - 2.25f, 0.5f,
            (f32)(i / VI) * 0.9f - 2.25f);

        si (i % III == ZEPHYRUM)
        {
            _capsam_ponere(&t, situs, _v(0.3f, 0.3f, 0.3f));
        }
        alioquin
        {
            _saxum_ponere(&t, &s, situs, 0.4f);
        }
    }
    _currere(&t, CD);
    corpora_foramen_petere(t.mundus, 0.0f, 0.0f, 4.5f);
    per (i = ZEPHYRUM; i < DC; i++)
    {
        i32 n;

        corpora_gradi(t.mundus, NIHIL);
        corpora_lapsa(t.mundus, &n);
        cadentia += n;
        per (k = ZEPHYRUM; k < t.numerus; k++)
        {
            f64 v = (f64)corpora_velocitas(t.mundus, t.corpora[k]).y;

            sursum = v > sursum ? v : sursum;
        }
    }
    imprimere("\n    crescens: ceciderunt %u ex 36, sursum max %.3f "
        "m/s\n", cadentia, sursum);
    CREDO_AEQUALIS_I32 (cadentia, XXXVI);
    CREDO_VERUM (sursum < 1.0);
    _claudere(&t);
}

/* saxa multa in foramen angustum iactantur: nihil infra oram haeret */
interior vacuum
_sectio_transeunt (
    CredoContextus* contextus)
{
    Theatrum t;
        Sors s;
         i32 i;
         i32 k;
         i32 haerent = ZEPHYRUM;

    (vacuum)contextus;
    _aperire(&t, 1.0f);
    sors_seminare(&s, SEMEN + I, ZEPHYRUM);
    per (i = ZEPHYRUM; i < C; i++)
    {
        f32 x = (sors_f32(&s) - 0.5f) * 1.6f;
        f32 z = (sors_f32(&s) - 0.5f) * 1.6f;

        _saxum_ponere(&t, &s, _situs(x, 1.0f + (f32)i * 0.5f, z),
            i % II == ZEPHYRUM ? 0.45f : 0.6f);
    }
    per (i = ZEPHYRUM; i < 2400u; i++)
    {
        /* foramen circum errat, ut quae in ora iacent decidant */
        corpora_foramen_petere(t.mundus, i > DCCC ? (f32)((i / XL)
            % V) - 2.0f : 0.0f, i > DCCC ? (f32)((i / CC) % V)
            - 2.0f : 0.0f, 1.0f);
        corpora_gradi(t.mundus, NIHIL);
    }
    /* foramen stat: quae sub ora sunt cadere debent */
    _currere(&t, CCC);
    per (k = ZEPHYRUM; k < t.numerus; k++)
    {
        f32 y = _locus(&t, k).y;

        haerent += y < -0.7f && y > LIMES ? I : ZEPHYRUM;
    }
    imprimere("\n    transeunt: sub ora haerent %u ex 100\n", haerent);
    CREDO_AEQUALIS_I32 (haerent, ZEPHYRUM);
    _claudere(&t);
}

interior vacuum
_sectio_celeria (
    CredoContextus* contextus)
{
    Theatrum t;
        Sors s;
         i32 i;
         i32 k;
         f64 minima = 1.0;

    (vacuum)contextus;
    _aperire(&t, 0.0f);
    sors_seminare(&s, SEMEN + II, ZEPHYRUM);
    per (i = ZEPHYRUM; i < C; i++)
    {
        CorporaSitus situs = _situs((f32)(i % X) * 4.0f, 6.0f,
            (f32)(i / X) * 4.0f);
                 i32 c     = i % II == ZEPHYRUM ? _saxum_ponere(&t,
                     &s, situs, 0.4f) : _capsam_ponere(&t, situs,
                     _v(0.4f, 0.02f, 0.4f));

        corpora_velocitatem_ponere(t.mundus, t.corpora[c], _v(0.0f,
            -(f32)i - 10.0f, 0.0f), _v(3.0f, 1.0f, 2.0f));
    }
    per (i = ZEPHYRUM; i < CXX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        per (k = ZEPHYRUM; k < t.numerus; k++)
        {
            minima = (f64)_locus(&t, k).y < minima ? (f64)_locus(&t,
                k).y
                : minima;
        }
    }
    imprimere("\n    celeria: centrum imum %.4f (ad 109 m/s)\n",
        minima);
    CREDO_VERUM (minima > -0.05);
    _claudere(&t);
}

/* foramen excitat quae attingit, non alia */
interior vacuum
_sectio_excitatio (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 i;

    (vacuum)contextus;
    _aperire(&t, 0.5f);
    per (i = ZEPHYRUM; i < V; i++)
    {
        _capsam_ponere(&t, _situs(3.0f + (f32)i * 3.0f, 0.5f, 0.0f),
            _v(0.5f, 0.5f, 0.5f));
    }
    _currere(&t, C);
    per (i = ZEPHYRUM; i < V; i++)
    {
        CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[i]));
    }
    corpora_foramen_petere(t.mundus, 6.0f, 0.0f, 0.5f);
    per (i = ZEPHYRUM; i < LX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[II]));
        CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[IV]));
        si (i == XX)
        {
            CREDO_FALSUM (corpora_quiescit(t.mundus, t.corpora[0]));
        }
    }
    CREDO_F32_PROXIMUS (corpora_foramen(t.mundus).x, 6.0f, 1.0e-6f);
    CREDO_F32_PROXIMUS (corpora_foramen(t.mundus).velocitas_x, 0.0f,
        1.0e-6f);
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[I]));
    /* celeritas finita: decem metra per secundam */
    corpora_foramen_petere(t.mundus, 106.0f, 0.0f, 0.5f);
    _currere(&t, LX);
    CREDO_F32_PROXIMUS (corpora_foramen(t.mundus).x, 16.0f, 0.01f);
    /* prava */
    CREDO_FALSUM (corpora_foramen_petere(t.mundus, 0.0f, 0.0f, -1.0f));
    CREDO_FALSUM (corpora_foramen_petere(NIHIL, 0.0f, 0.0f, 1.0f));
    CREDO_VERUM (corpora_solum_ponere(t.mundus, NIHIL));
    CREDO_FALSUM (corpora_foramen_petere(t.mundus, 0.0f, 0.0f, 1.0f));
    _currere(&t, CC);
    CREDO_VERUM (_locus(&t, ZEPHYRUM).y < LIMES);
    _claudere(&t);
}


/* ==================================================
 * BITA
 * ================================================== */

interior vacuum
_campum_struere (
    Theatrum* t)
{
    Sors s;
     i32 i;

    _aperire(t, 0.8f);
    sors_seminare(&s, SEMEN + III, ZEPHYRUM);
    per (i = ZEPHYRUM; i < CXX; i++)
    {
                 f32 x      = (sors_f32(&s) - 0.5f) * 20.0f;
                 f32 z      = (sors_f32(&s) - 0.5f) * 20.0f;
                 f32 r      = 0.25f + 0.35f * sors_f32(&s);
        CorporaSitus situs  = _situs(x, 1.0f + (f32)(i % V), z);

        si (i % IV == ZEPHYRUM)
        {
            _capsam_ponere(t, situs, _v(0.3f, 0.6f, 0.2f));
        }
        alioquin si (i % IV == I)
        {
            _formam_ponere(t, situs, corpora_forma_capsula(_v(-0.3f,
                0.0f, 0.0f), _v(0.3f, 0.0f, 0.0f), 0.2f));
        }
        alioquin
        {
            /* solida pauca: tabula convexorum brevis est */
            _formam_ponere(t, situs, corpora_forma_sphaera(_v(0.0f,
                0.0f, 0.0f), r));
        }
    }
    per (i = ZEPHYRUM; i < XX; i++)
    {
        _saxum_ponere(t, &s, _situs((f32)i - 10.0f, 7.0f, 0.0f), 0.5f);
    }
}

/* foramen per campum currit et crescit */
interior vacuum
_errare (
    Theatrum* t,
    Opifices* o,
         i32  primus,
         i32  ultimus)
{
    i32 g;

    per (g = primus; g < ultimus; g++)
    {
        i32 pars = g / LX;

        corpora_foramen_petere(t->mundus, (f32)((pars * VII) % XX)
            - 10.0f, (f32)((pars * XI) % XX) - 10.0f, 0.8f + (f32)g
            * 0.002f);
        corpora_gradi(t->mundus, o);
    }
}

interior vacuum
_sectio_status (
    CredoContextus* contextus)
{
          Theatrum  t;
            vacuum* status;
    memoriae_index  octeti;
               i32  digestum;

    (vacuum)contextus;
    _campum_struere(&t);
    _errare(&t, NIHIL, ZEPHYRUM, CCC);
    octeti = corpora_status_magnitudo(t.mundus);
    status = piscina_allocare(t.piscina, octeti);
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    _errare(&t, NIHIL, CCC, DC);
    digestum = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
    _errare(&t, NIHIL, CCC, DC);
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digestum);
    _claudere(&t);
}

interior i32
_fila_currere (
    s32 operarii,
    b32 cum_filis)
{
    Theatrum  t;
    Opifices* o = NIHIL;
         i32  digestum;

    _campum_struere(&t);
    si (cum_filis)
    {
        o = opifices_creare(operarii, t.piscina);
    }
    _errare(&t, o, ZEPHYRUM, M);
    digestum = corpora_digestum(t.mundus);
    si (o)
    {
        opifices_destruere(o);
    }
    _claudere(&t);
    redde digestum;
}

/* imum leviter rotundum: anguli multi fere pares. Omnes tactum
 * habere debent quos pondus deprimit, ne corpus mergatur aut inter
 * duas positiones perpetuo titubet */
interior vacuum
_sectio_sedent (
    CredoContextus* contextus)
{
           Theatrum t;
               Sors s;
      CorporaNumeri n;
    CorporaConvexum formae[XL];
                f32 imum = 1.0f;
                i32 gradus;
                i32 i;
                i32 k;

    (vacuum)contextus;
    _aperire(&t, 0.0f);
    sors_seminare(&s, SEMEN, IX);
    per (i = ZEPHYRUM; i < XL; i++)
    {
        StereometriaVector puncta[XXIV];

        per (k = ZEPHYRUM; k < XXIV; k++)
        {
            f32 x = sors_f32(&s);
            f32 z = sors_f32(&s);
            f32 y;

            x          = (x - 0.5f) * 0.6f;
            z          = (z - 0.5f) * 0.6f;
            y          = (x * x + z * z) * 0.35f;
            puncta[k]  = _v(x, k < XVI ? y : 0.5f - y, z);
        }
        CREDO_VERUM (corpora_convexum_struere(puncta, XXIV, &formae[i])
            == CORPORA_CONVEXUM_BONUM);
        (vacuum)_formam_ponere(&t, _situs((f32)(i % VIII) * 1.5f, 0.02f,
            (f32)(i / VIII) * 1.5f), corpora_forma_convexum(
            &formae[i]));
    }
    per (gradus = ZEPHYRUM; gradus < DC; gradus++)
    {
        corpora_gradi(t.mundus, NIHIL);
        corpora_numeri(t.mundus, &n);
        si (n.vigilantia == ZEPHYRUM)
        {
            frange;
        }
    }
    per (i = ZEPHYRUM; i < XL; i++)
    {
        CorporaSitus situs = corpora_situs(t.mundus, t.corpora[i]);

        per (k = ZEPHYRUM; k < formae[i].angulorum; k++)
        {
            f32 y = corpora_situs_punctum(&situs, formae[i].anguli[k])
                .y;

            imum = y < imum ? y : imum;
        }
    }
    imprimere("\n    sedent: vigilant %u post gradus %u, imum %.4f\n",
        n.vigilantia, gradus, (f64)imum);
    CREDO_AEQUALIS_I32 (n.vigilantia, ZEPHYRUM);
    CREDO_VERUM (imum > -0.004f);
    _claudere(&t);
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    i32 digestum = _fila_currere(ZEPHYRUM, FALSUM);

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_fila_currere(I, VERUM), digestum);
    CREDO_AEQUALIS_I32 (_fila_currere(IV, VERUM), digestum);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "dimidia", _sectio_dimidia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "columna", _sectio_columna, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sphaera", _sectio_sphaera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "crescens", _sectio_crescens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transeunt", _sectio_transeunt, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeria", _sectio_celeria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "excitatio", _sectio_excitatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sedent", _sectio_sedent, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_foramen", SECTIONES);
}
