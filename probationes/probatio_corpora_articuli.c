/* probatio_corpora_articuli.c - articuli corporum (corpora_articuli.h)
 *
 * Genera quinque: quisque regulam suam tenet (iudex proprius ex sitibus
 * corporum, non ex articulo). Scenae: pendulum, lucerna, porta
 * versatilis, porta cadens, situla, carrus qui ictu frangitur. Vires,
 * rationes molis, collisio, quies, sublatio, servatio, fila, solum
 * inaequale, foramen. bita: digestum fixum.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
#include "corpora_clivus.h"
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

#define SEMEN                0xA271u
#define GRAVITAS             9.81
#define BITORUM_DIGESTUM     0x9DFEE26Au
#define CORPORA_THEATRI      CXXVIII
#define ARTICULI_THEATRI     CXXVIII
#define SOLIDA               LXIV
#define LIMES                (-20.0f)
/* tolerantiae: articulus unus aut corpora molis similis */
#define TOLERANTIA_LOCI      0.005
#define TOLERANTIA_ANGULI    0.01
/* ictus subiti metri per secundam et rotationes celeres */
#define TOLERANTIA_ICTUS     0.01
#define NODI_CLIVI           LXV

nomen structura {
             Piscina* piscina;
       CorporaMundus* mundus;
    CorporaManubrium  corpora[CORPORA_THEATRI];
                 i32  numerus;
     CorporaConvexum  solida[SOLIDA];
                 i32  solidorum;
                 f32  altitudines[NODI_CLIVI * NODI_CLIVI];
} Theatrum;

/* articulus ut initio positus est, in axibus utriusque corporis */
nomen structura {
    CorporaArticulusManubrium articulus;
        CorporaArticulusGenus genus;
             CorporaManubrium corpora[II];
           StereometriaVector ancorae[II];
           StereometriaVector axes[II];
        StereometriaQuaternio relativa;
                          f64 longitudo;
                          f64 locus_maximus;
                          f64 angulus_maximus;
} Iudex;

hic_manens constans CorporaManubrium MUNDUS = { ZEPHYRUM, ZEPHYRUM };


/* ==================================================
 * AUXILIA
 * ================================================== */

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

interior CorporaForma
_capsa (
    Theatrum* t,
         f32  x,
         f32  y,
         f32  z)
{
    CorporaConvexum* c = &t->solida[t->solidorum++];

    corpora_convexum_capsa(_v(x, y, z), c);
    redde corpora_forma_convexum(c);
}

interior CorporaForma
_sphaera (
    f32 radius)
{
    redde corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), radius);
}

interior CorporaManubrium
_ponere (
                Theatrum* t,
    CorporaCorporisGenus  genus,
            CorporaSitus  situs,
            CorporaForma  forma,
                     f32  densitas)
{
      CorporaMateria m = corpora_materia_ordinaria();
    CorporaManubrium h = corpora_addere(t->mundus, genus, &situs);

    m.densitas = densitas;
    CREDO_VERUM (corpora_formam_addere(t->mundus, h, &forma, NIHIL,
        &m));
    t->corpora[t->numerus++] = h;
    redde h;
}

interior vacuum
_aperire (
    Theatrum* t,
         b32  cum_solo)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();
    CorporaSoliMores s = corpora_solum_ordinarium();

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora        = CORPORA_THEATRI;
    c.formae         = CORPORA_THEATRI * II;
    c.tactus         = MXXIV;
    c.convexa        = SOLIDA;
    c.eventus        = CORPORA_THEATRI;
    m.limes_cadendi  = LIMES;
    t->piscina = piscina_generare_dynamicum("probatio_corpora_articuli",
        1048576u);
    t->mundus  = corpora_creare(t->piscina, &c, &m);
    CREDO_NECESSE (t->mundus != NIHIL);
    CREDO_VERUM (corpora_articulos_parare(t->mundus, t->piscina,
        ARTICULI_THEATRI));
    si (cum_solo)
    {
        CREDO_VERUM (corpora_solum_ponere(t->mundus, &s));
    }
}

interior vacuum
_sine_pondere (
    Theatrum* t)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();

    c.corpora   = CORPORA_THEATRI;
    c.formae    = CORPORA_THEATRI;
    c.tactus    = CXXVIII;
    m.gravitas  = _v(0.0f, 0.0f, 0.0f);
    t->mundus   = corpora_creare(t->piscina, &c, &m);
    CREDO_NECESSE (t->mundus != NIHIL);
    CREDO_VERUM (corpora_articulos_parare(t->mundus, t->piscina, IV));
}

interior vacuum
_claudere (
    Theatrum* t)
{
    CREDO_VERUM (corpora_sani(t->mundus));
    piscina_destruere(t->piscina);
}

interior vacuum
_currere (
    Theatrum* t,
         i32  gradus)
{
    i32 i;

    per (i = ZEPHYRUM; i < gradus; i++)
    {
        corpora_gradi(t->mundus, NIHIL);
    }
}

interior StereometriaVector
_locus (
    constans Theatrum* t,
     CorporaManubrium  h)
{
    redde corpora_situs(t->mundus, h).positio;
}

interior f64
_celeritas (
    constans Theatrum* t,
     CorporaManubrium  h)
{
    redde (f64)stereometria_longitudo(corpora_velocitas(t->mundus, h));
}

interior f64
_energia (
    constans Theatrum* t,
     CorporaManubrium  h)
{
          CorporaMoles m = corpora_moles(t->mundus, h);
          CorporaSitus s = corpora_situs(t->mundus, h);
    StereometriaVector v = corpora_velocitas(t->mundus, h);
    StereometriaVector w = stereometria_quaternio_revertere(s.versio,
        corpora_velocitas_angularis(t->mundus, h));

    redde 0.5 * (f64)m.moles * (f64)stereometria_productum(v, v)
        + 0.5 * (f64)stereometria_productum(w,
        stereometria_ternaria_applicare(m.inertia, w))
        + (f64)m.moles * GRAVITAS * (f64)corpora_situs_punctum(&s,
        m.centrum).y;
}

interior i32
_vivi (
    constans Theatrum* t)
{
    CorporaArticulorumNumeri n;

    corpora_articulorum_numeri(t->mundus, &n);
    redde n.articuli;
}

interior CorporaArticulusMores
_mores (
    CorporaArticulusGenus genus,
         CorporaManubrium a,
         CorporaManubrium b,
       StereometriaVector locus,
       StereometriaVector axis)
{
    CorporaArticulusMores s = corpora_articulus_ordinarius(genus);

    s.a      = a;
    s.b      = b;
    s.locus  = locus;
    s.axis   = axis;
    redde s;
}


/* ==================================================
 * IUDEX
 * ================================================== */

/* manubrium nullum: mundus, situs identitas */
interior CorporaSitus
_situs_lateris (
    constans Theatrum* t,
       constans Iudex* u,
                  i32  latus)
{
    redde corpora_situs(t->mundus, u->corpora[latus]);
}

interior Iudex
_iungere (
                           Theatrum* t,
    constans CorporaArticulusMores* s)
{
    Iudex u;
      i32 k;

    memset(&u, ZEPHYRUM, magnitudo(u));
    u.genus              = s->genus;
    u.corpora[ZEPHYRUM]  = s->a;
    u.corpora[I]         = s->b;
    per (k = ZEPHYRUM; k < II; k++)
    {
              CorporaSitus situs = _situs_lateris(t, &u, k);
        StereometriaVector locus = k == I
            && s->genus == CORPORA_ARTICULUS_INTERVALLUM ? s->locus_b
            : s->locus;

        u.ancorae[k]  = stereometria_quaternio_revertere(situs.versio,
            stereometria_subtrahere(locus, situs.positio));
        u.axes[k]     = stereometria_quaternio_revertere(situs.versio,
            stereometria_normalizare(s->axis));
    }
    u.longitudo  = (f64)stereometria_longitudo(stereometria_subtrahere(
        s->locus_b, s->locus));
    u.relativa   = stereometria_quaternio_multiplicare(
        stereometria_quaternio_coniugare(_situs_lateris(t, &u,
        ZEPHYRUM).versio), _situs_lateris(t, &u, I).versio);
    u.articulus  = corpora_articulum_addere(t->mundus, s);
    CREDO_VERUM (u.articulus.generatio != ZEPHYRUM);
    redde u;
}

interior vacuum
_iudicare (
    constans Theatrum* t,
                Iudex* u)
{
             CorporaSitus a = _situs_lateris(t, u, ZEPHYRUM);
             CorporaSitus b = _situs_lateris(t, u, I);
       StereometriaVector d = stereometria_subtrahere(
           corpora_situs_punctum(&b, u->ancorae[I]),
           corpora_situs_punctum(&a, u->ancorae[ZEPHYRUM]));
       StereometriaVector axis_a = stereometria_quaternio_vertere(
           a.versio, u->axes[ZEPHYRUM]);
    StereometriaQuaternio q;
                      f64 locus    = (f64)stereometria_longitudo(d);
                      f64 angulus  = 0.0;

    si (u->genus == CORPORA_ARTICULUS_INTERVALLUM)
    {
        locus = fabs(locus - u->longitudo);
    }
    si (u->genus == CORPORA_ARTICULUS_SULCUS)
    {
        locus = (f64)stereometria_longitudo(stereometria_crux(d,
            axis_a));
    }
    si (u->genus == CORPORA_ARTICULUS_CARDO)
    {
        angulus = (f64)stereometria_longitudo(stereometria_subtrahere(
            axis_a, stereometria_quaternio_vertere(b.versio,
            u->axes[I])));
    }
    si (   u->genus == CORPORA_ARTICULUS_FERRUMEN
        || u->genus == CORPORA_ARTICULUS_SULCUS)
    {
        q = stereometria_quaternio_multiplicare(
            stereometria_quaternio_coniugare(u->relativa),
            stereometria_quaternio_multiplicare(
            stereometria_quaternio_coniugare(a.versio), b.versio));
        angulus = 2.0 * (f64)stereometria_longitudo(_v(q.x, q.y, q.z));
    }
    u->locus_maximus    = locus > u->locus_maximus ? locus
        : u->locus_maximus;
    u->angulus_maximus  = angulus > u->angulus_maximus ? angulus
        : u->angulus_maximus;
}

interior vacuum
_currere_iudicans (
    Theatrum* t,
       Iudex* u,
         i32  iudicum,
         i32  gradus)
{
    i32 i;
    i32 k;

    per (i = ZEPHYRUM; i < gradus; i++)
    {
        corpora_gradi(t->mundus, NIHIL);
        per (k = ZEPHYRUM; k < iudicum; k++)
        {
            _iudicare(t, &u[k]);
        }
    }
}


/* ==================================================
 * GENERA
 * ================================================== */

/* corpora duo oblique posita, ictibus et rotationibus vexata; deinde
 * idem cum mundo fixo ab utroque latere */
interior vacuum
_sectio_genera (
    CredoContextus* contextus)
{
    hic_manens constans character* constans TITULI[] = { "globus",
        "intervallum", "ferrumen", "cardo", "sulcus" };
    i32 genus;
    i32 modus;

    (vacuum)contextus;
    per (genus = ZEPHYRUM; genus < CORPORA_ARTICULI_GENERA; genus++)
    {
        CREDO_GRADUS (TITULI[genus]);
        per (modus = ZEPHYRUM; modus < IV; modus++)
        {
                         Theatrum t;
                             Sors s;
                     CorporaSitus situs[II];
                     CorporaSitus addita;
                     CorporaForma globus;
                 CorporaManubrium h[II];
            CorporaArticulusMores m;
                            Iudex u;
           CorporaArticulusStatus status;
                              i32 i;

            _aperire(&t, FALSUM);
            si (genus == (i32)CORPORA_ARTICULUS_SULCUS)
            {
                /* sine pondere: alioquin in infinitum laberetur */
                _sine_pondere(&t);
            }
            sors_seminare(&s, SEMEN + genus, modus);
            per (i = ZEPHYRUM; i < II; i++)
            {
                situs[i] = _situs((f32)i * 0.9f, 0.3f * (f32)i, 0.0f);
                situs[i].versio.x = sors_f32(&s) - 0.5f;
                situs[i].versio.y = sors_f32(&s) - 0.5f;
                situs[i].versio.z = sors_f32(&s) - 0.5f;
                situs[i].versio    = stereometria_quaternio_normalizare(
                    situs[i].versio);
                h[i] = _ponere(&t, modus == III && i == ZEPHYRUM
                    ? CORPORA_DUCTUM : CORPORA_MOBILE, situs[i],
                    _capsa(&t, 0.35f, 0.15f, 0.25f), 1000.0f);
                /* centrum molis ab origine distat */
                addita          = corpora_situs_identitas();
                addita.positio  = _v(0.3f, 0.1f, -0.1f);
                globus          = _sphaera(0.25f);
                CREDO_VERUM (corpora_formam_addere(t.mundus, h[i],
                    &globus, &addita, NIHIL));
            }
            m = _mores((CorporaArticulusGenus)genus, modus == I ? MUNDUS
                : h[ZEPHYRUM], modus == II ? MUNDUS : h[I],
                _v(0.45f, 0.2f, 0.1f), _v(0.3f, -0.8f, 0.4f));
            m.locus_b  = _v(0.8f, 0.5f, -0.1f);
            u          = _iungere(&t, &m);
            per (i = ZEPHYRUM; i < XX; i++)
            {
                StereometriaVector impulsus;
                StereometriaVector locus = _locus(&t, h[i % II]);

                impulsus.x  = 200.0f * (sors_f32(&s) - 0.5f);
                impulsus.y  = 200.0f * (sors_f32(&s) - 0.5f);
                impulsus.z  = 200.0f * (sors_f32(&s) - 0.5f);
                locus.x     += 0.3f * (sors_f32(&s) - 0.5f);
                locus.y     += 0.3f * (sors_f32(&s) - 0.5f);
                corpora_impellere(t.mundus, h[i % II], impulsus,
                    locus);
                si (modus == III)
                {
                    corpora_velocitatem_ponere(t.mundus, h[ZEPHYRUM],
                        stereometria_scalare(impulsus, 0.01f),
                        stereometria_scalare(impulsus, genus
                        == (i32)CORPORA_ARTICULUS_SULCUS ? 0.002f
                        : 0.02f));
                }
                _currere_iudicans(&t, &u, I, XV);
            }
            CREDO_VERUM (corpora_articulum_legere(t.mundus, u.articulus,
                &status));
            si (   u.locus_maximus > TOLERANTIA_ICTUS
                || u.angulus_maximus > TOLERANTIA_ANGULI)
            {
                imprimere("\n    %s modus %u: locus %.5f angulus"
                    " %.5f\n", TITULI[genus], modus, u.locus_maximus,
                    u.angulus_maximus);
            }
            CREDO_VERUM (u.locus_maximus <= TOLERANTIA_ICTUS);
            CREDO_VERUM (u.angulus_maximus <= TOLERANTIA_ANGULI);
            _claudere(&t);
        }
    }
}


/* ==================================================
 * SCENAE
 * ================================================== */

/* tempus oscillationis parvae: 2 pi sqrt(I / (m g d)); energia */
interior vacuum
_sectio_pendulum (
    CredoContextus* contextus)
{
                 Theatrum t;
         CorporaManubrium h;
    CorporaArticulusMores m;
                    Iudex u;
                      f64 energia;
                      f64 prior = 0.0;
                      f64 speratum;
                      i32 primus   = ZEPHYRUM;
                      i32 ultimus  = ZEPHYRUM;
                      i32 numerus  = ZEPHYRUM;
                      i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    h           = _ponere(&t, CORPORA_MOBILE, _situs(0.1f, -1.0f, 0.0f),
        _sphaera(0.2f), 1000.0f);
    m           = _mores(CORPORA_ARTICULUS_GLOBUS, MUNDUS, h, _v(0.0f,
        0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    u        = _iungere(&t, &m);
    energia  = _energia(&t, h);
    per (i = I; i <= 1200u; i++)
    {
        f64 v;

        _currere_iudicans(&t, &u, I, I);
        v = (f64)corpora_velocitas(t.mundus, h).x;
        si (prior <= 0.0 && v > 0.0 && i > I)
        {
            primus   = numerus == ZEPHYRUM ? i : primus;
            ultimus  = i;
            numerus++;
        }
        prior = v;
    }
    /* longitudo 1.01^0.5, inertia sphaerae 0.4 r^2; amplitudo 0.1 */
    speratum = 6.28318531 * sqrt((1.01 + 0.4 * 0.04) / (GRAVITAS
        * sqrt(1.01))) * (1.0 + 0.01 / 16.0);
    CREDO_MAIOR_I32 (numerus, VIII);
    CREDO_F64_PROXIMUS ((f64)(ultimus - primus) / 60.0
        / (f64)(numerus - I), speratum, 0.01 * speratum);
    CREDO_VERUM (u.locus_maximus < TOLERANTIA_LOCI);
    /* energia supra imum: 1 pars per viginti secundas perire potest */
    CREDO_F64_PROXIMUS (_energia(&t, h), energia, 0.1 * (energia
        + (f64)corpora_moles(t.mundus, h).moles * GRAVITAS
        * sqrt(1.01)));
    _claudere(&t);
}

/* lucerna: quies et vis; ictu oscillat; finis vis eam dimittit */
interior vacuum
_sectio_lucerna (
    CredoContextus* contextus)
{
                  Theatrum t;
          CorporaManubrium h;
     CorporaArticulusMores m;
    CorporaArticulusStatus status;
                     Iudex u;
                       f32 pondus;
                       i32 numerus;
                       i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    h       = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 2.0f, 0.0f),
        _capsa(&t, 0.15f, 0.2f, 0.15f), 500.0f);
    m       = _mores(CORPORA_ARTICULUS_GLOBUS, MUNDUS, h, _v(0.0f, 3.0f,
        0.0f), _v(0.0f, 1.0f, 0.0f));
    pondus  = corpora_moles(t.mundus, h).moles * (f32)GRAVITAS;
    u       = _iungere(&t, &m);
    _currere_iudicans(&t, &u, I, XX);
    CREDO_VERUM (corpora_articulum_legere(t.mundus, u.articulus,
        &status));
    CREDO_F64_RELATIVE ((f64)status.vis, (f64)pondus, 0.01);
    CREDO_F64_PROXIMUS ((f64)status.momentum, 0.0, 1.0e-6);
    _currere_iudicans(&t, &u, I, XL);
    CREDO_VERUM (corpora_quiescit(t.mundus, h));
    CREDO_F32_PROXIMUS (_locus(&t, h).y, 2.0f, 0.001f);
    CREDO_VERUM (corpora_impellere(t.mundus, h, _v(15.0f, 0.0f, 0.0f),
        _locus(&t, h)));
    _currere_iudicans(&t, &u, I, XX);
    CREDO_FALSUM (corpora_quiescit(t.mundus, h));
    CREDO_VERUM (_locus(&t, h).x > 0.05f);
    CREDO_VERUM (u.locus_maximus < TOLERANTIA_LOCI);
    _claudere(&t);

    /* finis paulo supra pondus tenet, paulo infra rumpitur */
    per (i = ZEPHYRUM; i < II; i++)
    {
        constans CorporaRuptura* r;

        _aperire(&t, FALSUM);
        h             = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 2.0f,
            0.0f), _capsa(&t, 0.15f, 0.2f, 0.15f), 500.0f);
        m.b           = h;
        m.vis_maxima  = pondus * (i == ZEPHYRUM ? 1.05f : 0.95f);
        u             = _iungere(&t, &m);
        _currere(&t, C);
        CREDO_AEQUALIS_I32 (_vivi(&t), I - i);
        CREDO_AEQUALIS_I32 ((i32)corpora_articulum_legere(t.mundus,
            u.articulus, &status), I - i);
        r = corpora_rupturae(t.mundus, &numerus);
        CREDO_NON_NIHIL (r);
        CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
        _claudere(&t);
    }
}

/* porta: circa cardinem verticalem libera, cum poste non colliditur */
interior vacuum
_sectio_porta (
    CredoContextus* contextus)
{
                 Theatrum t;
         CorporaManubrium postis;
         CorporaManubrium porta;
    CorporaArticulusMores m;
                    Iudex u;
                      f64 prior;
                      i32 modus;

    (vacuum)contextus;
    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        CREDO_GRADUS (modus == ZEPHYRUM ? "porta libera"
            : "porta postem tangit");
        _aperire(&t, FALSUM);
        postis  = _ponere(&t, CORPORA_FIXUM, _situs(0.0f, 1.0f, 0.0f),
            _capsa(&t, 0.15f, 1.0f, 0.15f), 1000.0f);
        porta   = _ponere(&t, CORPORA_MOBILE, _situs(0.65f, 1.0f, 0.0f),
            _capsa(&t, 0.55f, 0.9f, 0.05f), 600.0f);
        m            = _mores(CORPORA_ARTICULUS_CARDO, postis, porta,
            _v(0.1f, 1.0f, 0.0f), _v(0.0f, 2.0f, 0.0f));
        m.collidunt  = modus == I;
        u            = _iungere(&t, &m);
        corpora_impellere(t.mundus, porta, _v(0.0f, 0.0f, 120.0f),
            _v(1.2f, 1.0f, 0.0f));
        prior  = (f64)corpora_velocitas_angularis(t.mundus, porta).y;
        CREDO_VERUM (prior < -1.0);
        _currere_iudicans(&t, &u, I, V);
        prior = (f64)corpora_velocitas_angularis(t.mundus, porta).y;
        _currere_iudicans(&t, &u, I, CCC);
        si (modus == ZEPHYRUM)
        {
            /* sine frictione: celeritas manet per secundas quinque */
            CREDO_F64_RELATIVE ((f64)corpora_velocitas_angularis(
                t.mundus, porta).y, prior, 0.02);
            CREDO_VERUM (u.locus_maximus < TOLERANTIA_LOCI);
            CREDO_VERUM (u.angulus_maximus < TOLERANTIA_ANGULI);
        }
        alioquin
        {
            CREDO_VERUM (fabs((f64)corpora_velocitas_angularis(t.mundus,
                porta).y - prior) > 0.1 * fabs(prior));
        }
        _claudere(&t);
    }
}

/* porta cadens in sulco: ad perpendiculum labitur, solum attingit;
 * ictus lateris eam non vertit */
interior vacuum
_sectio_cataracta (
    CredoContextus* contextus)
{
                 Theatrum t;
         CorporaManubrium porta;
    CorporaArticulusMores m;
                    Iudex u;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    porta  = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 3.0f, 0.0f),
        _capsa(&t, 1.0f, 1.0f, 0.1f), 700.0f);
    m      = _mores(CORPORA_ARTICULUS_SULCUS, MUNDUS, porta, _v(0.0f,
        3.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    u      = _iungere(&t, &m);
    _currere_iudicans(&t, &u, I, XX);
    /* cadit ut libera: 0.5 g t^2 */
    CREDO_F32_PROXIMUS (_locus(&t, porta).y, 3.0f - 0.545f, 0.05f);
    corpora_impellere(t.mundus, porta, _v(200.0f, 0.0f, 900.0f),
        _v(0.9f, 3.0f, 0.0f));
    _currere_iudicans(&t, &u, I, CC);
    CREDO_F32_PROXIMUS (_locus(&t, porta).y, 1.0f, 0.01f);
    CREDO_VERUM (corpora_quiescit(t.mundus, porta));
    CREDO_VERUM (u.locus_maximus < TOLERANTIA_LOCI);
    CREDO_VERUM (u.angulus_maximus < TOLERANTIA_ANGULI);
    _claudere(&t);
}

/* situla: distantia certa ab unco, etiam cum circum se iactatur */
interior vacuum
_sectio_situla (
    CredoContextus* contextus)
{
                 Theatrum t;
         CorporaManubrium situla;
    CorporaArticulusMores m;
                    Iudex u;

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    situla     = _ponere(&t, CORPORA_MOBILE, _situs(1.5f, 0.0f, 0.0f),
        _capsa(&t, 0.2f, 0.2f, 0.2f), 400.0f);
    m          = _mores(CORPORA_ARTICULUS_INTERVALLUM, MUNDUS, situla,
        _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    m.locus_b  = _v(1.4f, 0.2f, 0.0f);
    u          = _iungere(&t, &m);
    corpora_velocitatem_ponere(t.mundus, situla, _v(0.0f, 0.0f, 4.0f),
        _v(3.0f, 0.0f, 5.0f));
    _currere_iudicans(&t, &u, I, 600u);
    CREDO_VERUM (u.locus_maximus < TOLERANTIA_LOCI);
    CREDO_VERUM (_celeritas(&t, situla) > 0.1);
    _claudere(&t);

    /* longitudo data praesentem vincit */
    _aperire(&t, FALSUM);
    situla       = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f,
        0.0f), _sphaera(0.2f), 400.0f);
    m.b          = situla;
    m.locus_b    = _v(0.0f, -1.0f, 0.0f);
    m.longitudo  = 1.2f;
    CREDO_VERUM (corpora_articulum_addere(t.mundus, &m).generatio
        != ZEPHYRUM);
    _currere(&t, CC);
    CREDO_F32_PROXIMUS (_locus(&t, situla).y, -1.2f, 0.002f);
    _claudere(&t);
}

/* carrus: tabula, axes duo cardinibus, rotae sphaerae axibus
 * ferruminatae abunde sunt; hic rotae quattuor cardinibus singulis */
interior vacuum
_carrum_struere (
             Theatrum* t,
         CorporaSitus  situs,
                  f32  vis_maxima,
     CorporaManubrium* corpora,
                Iudex* iudices)
{
                      i32 i;
             CorporaForma tabula  = _capsa(t, 1.0f, 0.12f, 0.5f);
    CorporaArticulusMores m;

    corpora[ZEPHYRUM] = _ponere(t, CORPORA_MOBILE, situs, tabula,
        400.0f);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        StereometriaVector locus = _v(i < II ? 0.7f : -0.7f, -0.2f,
            i % II == ZEPHYRUM ? 0.65f : -0.65f);
              CorporaSitus rotae = situs;

        rotae.positio    = corpora_situs_punctum(&situs, locus);
        corpora[i + I]   = _ponere(t, CORPORA_MOBILE, rotae,
            _sphaera(0.3f), 500.0f);
        m                = _mores(CORPORA_ARTICULUS_CARDO,
            corpora[ZEPHYRUM], corpora[i + I], rotae.positio,
            stereometria_quaternio_vertere(situs.versio, _v(0.0f, 0.0f,
            1.0f)));
        m.vis_maxima  = vis_maxima;
        iudices[i]    = _iungere(t, &m);
    }
}

interior vacuum
_sectio_carrus (
    CredoContextus* contextus)
{
            Theatrum t;
    CorporaManubrium c[V];
    CorporaManubrium saxum;
               Iudex u[IV];
                 i32 rupti = ZEPHYRUM;
                 i32 numerus;
                 i32 i;
                 i32 k;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    _carrum_struere(&t, _situs(0.0f, 0.5f, 0.0f), 12000.0f, c, u);
    corpora_impellere(t.mundus, c[ZEPHYRUM], _v(400.0f, 0.0f, 0.0f),
        _locus(&t, c[ZEPHYRUM]));
    _currere_iudicans(&t, u, IV, CXX);
    /* volvitur, integer: rotae v / r */
    CREDO_AEQUALIS_I32 (_vivi(&t), IV);
    CREDO_VERUM (_celeritas(&t, c[ZEPHYRUM]) > 0.5);
    CREDO_F64_RELATIVE ((f64)corpora_velocitas_angularis(t.mundus,
        c[I]).z * -0.3, (f64)corpora_velocitas(t.mundus, c[ZEPHYRUM]).x,
        0.05);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_VERUM (u[k].locus_maximus < TOLERANTIA_LOCI);
        CREDO_VERUM (u[k].angulus_maximus < TOLERANTIA_ANGULI);
    }
    /* saxum grave celeriter a fronte */
    saxum = _ponere(&t, CORPORA_MOBILE, _situs(_locus(&t,
        c[ZEPHYRUM]).x + 4.0f, 0.7f, 0.2f), _sphaera(0.6f), 2500.0f);
    corpora_velocitatem_ponere(t.mundus, saxum, _v(-18.0f, 0.0f, 0.0f),
        _v(0.0f, 0.0f, 0.0f));
    per (i = ZEPHYRUM; i < LX; i++)
    {
        constans CorporaRuptura* r;
                  CorporaNumeri  n;

        _currere(&t, I);
        corpora_numeri(t.mundus, &n);
        r = corpora_rupturae(t.mundus, &numerus);
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            CREDO_AEQUALIS_I32 (r[k].gradus, n.gradus);
            CREDO_VERUM (r[k].vis > 12000.0f);
            CREDO_AEQUALIS_I32 (r[k].a.index, c[ZEPHYRUM].index);
            CREDO_AEQUALIS_I32 (r[k].b.index,
                c[r[k].articulus.index + I].index);
            CREDO_FALSUM (corpora_articulum_tollere(t.mundus,
                r[k].articulus));
            CREDO_VERUM (stereometria_longitudo(stereometria_subtrahere(
                r[k].locus, _locus(&t, r[k].b))) < 0.05f);
            rupti++;
        }
        CREDO_AEQUALIS_I32 (_vivi(&t) + rupti, IV);
        CREDO_VERUM (corpora_sani(t.mundus));
    }
    CREDO_VERUM (rupti >= II);
    _claudere(&t);
}

/* momentum: trabs ferruminata pondere suo tenet aut rumpitur */
interior vacuum
_sectio_momentum (
    CredoContextus* contextus)
{
                  Theatrum t;
          CorporaManubrium h;
     CorporaArticulusMores m;
    CorporaArticulusStatus status;
                     Iudex u;
                       f32 momentum;
                       i32 i;

    (vacuum)contextus;
    /* moles 0.4 m^3 / 10 . 1000, brachium 0.5 */
    momentum = 40.0f * (f32)GRAVITAS * 0.5f;
    per (i = ZEPHYRUM; i < II; i++)
    {
        _aperire(&t, FALSUM);
        h                   = _ponere(&t, CORPORA_MOBILE, _situs(0.5f,
            0.0f, 0.0f), _capsa(&t, 0.5f, 0.1f, 0.1f), 1000.0f);
        m                   = _mores(CORPORA_ARTICULUS_FERRUMEN, MUNDUS,
            h, _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        m.momentum_maximum  = momentum * (i == ZEPHYRUM ? 1.1f : 0.9f);
        u                   = _iungere(&t, &m);
        _currere(&t, C);
        CREDO_AEQUALIS_I32 (_vivi(&t), I - i);
        si (i == ZEPHYRUM)
        {
            CREDO_VERUM (corpora_articulum_legere(t.mundus, u.articulus,
                &status));
            CREDO_F64_RELATIVE ((f64)status.momentum, (f64)momentum,
                0.02);
            CREDO_F32_PROXIMUS (_locus(&t, h).y, 0.0f, 0.005f);
            CREDO_VERUM (corpora_quiescit(t.mundus, h));
        }
        _claudere(&t);
    }
}

/* leve supra, grave infra, a transverso cadunt: usque ad rationem X
 * tolerantia tenetur, ultra error crescit (docum. in worklog) */
interior vacuum
_sectio_ratio (
    CredoContextus* contextus)
{
    hic_manens constans f32 RATIONES[] = { 1.0f, 10.0f, 30.0f,
        100.0f };
    hic_manens constans f64 FINES[] = { 0.008, 0.008, 0.02, 0.05 };
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < IV; i++)
    {
                     Theatrum t;
             CorporaManubrium a;
             CorporaManubrium b;
        CorporaArticulusMores m;
                        Iudex u[II];
                          f64 maximus;

        _aperire(&t, FALSUM);
        a           = _ponere(&t, CORPORA_MOBILE, _situs(0.5f, 0.0f,
            0.0f), _capsa(&t, 0.4f, 0.05f, 0.05f), 1000.0f);
        b           = _ponere(&t, CORPORA_MOBILE, _situs(1.3f, 0.0f,
            0.0f), _capsa(&t, 0.2f, 0.2f, 0.2f), 125.0f * RATIONES[i]);
        m           = _mores(CORPORA_ARTICULUS_GLOBUS, MUNDUS, a,
            _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        u[ZEPHYRUM] = _iungere(&t, &m);
        m           = _mores(CORPORA_ARTICULUS_GLOBUS, a, b, _v(1.0f,
            0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        u[I]        = _iungere(&t, &m);
        _currere_iudicans(&t, u, II, 600u);
        maximus = u[ZEPHYRUM].locus_maximus > u[I].locus_maximus
            ? u[ZEPHYRUM].locus_maximus : u[I].locus_maximus;
        si (maximus > FINES[i])
        {
            imprimere("\n    ratio %g: %.5f\n", (f64)RATIONES[i],
                maximus);
        }
        CREDO_VERUM (maximus <= FINES[i]);
        _claudere(&t);
    }
}


/* ==================================================
 * COLLISIO, QUIES, SUBLATIO
 * ================================================== */

/* corpora se intrantia: coniuncta manent, soluta se expellunt; duo
 * articuli inter eadem: unus vetans satis est */
interior vacuum
_sectio_collisio (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium a;
             CorporaManubrium b;
             CorporaManubrium c;
        CorporaArticulusMores m;
    CorporaArticulusManubrium h[II];
                CorporaNumeri n;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 0.0f), _capsa(&t,
        0.5f, 0.5f, 0.5f), 1000.0f);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.8f, 0.5f, 0.0f), _capsa(&t,
        0.5f, 0.5f, 0.5f), 1000.0f);
    /* par iam notum: articulus id purgat */
    _currere(&t, I);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, I);
    m            = _mores(CORPORA_ARTICULUS_FERRUMEN, a, b, _v(0.4f,
        0.5f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    h[ZEPHYRUM]  = corpora_articulum_addere(t.mundus, &m);
    m.collidunt  = VERUM;
    h[I]         = corpora_articulum_addere(t.mundus, &m);
    _currere(&t, LX);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, ZEPHYRUM);
    CREDO_F32_PROXIMUS (_locus(&t, b).x - _locus(&t, a).x, 0.8f, 0.03f);
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, h[I]));
    _currere(&t, X);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, ZEPHYRUM);
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, h[ZEPHYRUM]));
    CREDO_AEQUALIS_I32 (_vivi(&t), ZEPHYRUM);
    _currere(&t, C);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, I);
    CREDO_VERUM (_locus(&t, b).x - _locus(&t, a).x > 0.985f);
    _claudere(&t);

    /* a cum mundo et cum c coniunctum b nihilominus tangit */
    CREDO_GRADUS ("alienum tangitur");
    _aperire(&t, VERUM);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 0.0f), _capsa(&t,
        0.5f, 0.5f, 0.5f), 1000.0f);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 1.6f, 0.0f), _capsa(&t,
        0.5f, 0.5f, 0.5f), 1000.0f);
    c = _ponere(&t, CORPORA_MOBILE, _situs(1.2f, 0.5f, 0.0f), _capsa(&t,
        0.5f, 0.5f, 0.5f), 1000.0f);
    m = _mores(CORPORA_ARTICULUS_FERRUMEN, a, c, _v(0.6f, 0.5f, 0.0f),
        _v(0.0f, 1.0f, 0.0f));
    corpora_articulum_addere(t.mundus, &m);
    m = _mores(CORPORA_ARTICULUS_SULCUS, MUNDUS, b, _v(0.0f, 1.6f,
        0.0f),
        _v(0.0f, 1.0f, 0.0f));
    corpora_articulum_addere(t.mundus, &m);
    _currere(&t, CXX);
    CREDO_F32_PROXIMUS (_locus(&t, b).y, 1.5f, 0.02f);
    _claudere(&t);
}

/* corpus celere quod in fixo haeret cui coniunctum est non retinetur */
interior vacuum
_sectio_celeritas (
    CredoContextus* contextus)
{
                 Theatrum t;
         CorporaManubrium axis;
         CorporaManubrium ala;
    CorporaArticulusMores m;
                    Iudex u;
            CorporaNumeri n;

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    axis  = _ponere(&t, CORPORA_FIXUM, _situs(0.0f, 0.0f, 0.0f),
        _capsa(&t, 0.3f, 0.3f, 0.3f), 1000.0f);
    ala   = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _capsa(&t, 1.0f, 0.1f, 0.1f), 1000.0f);
    m     = _mores(CORPORA_ARTICULUS_CARDO, axis, ala, _v(0.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 1.0f));
    u     = _iungere(&t, &m);
    corpora_velocitatem_ponere(t.mundus, ala, _v(0.0f, 0.0f, 0.0f),
        _v(0.0f, 0.0f, 25.0f));
    _currere_iudicans(&t, &u, I, CXX);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.sistuntur, ZEPHYRUM);
    CREDO_F64_RELATIVE ((f64)corpora_velocitas_angularis(t.mundus,
        ala).z, 25.0, 0.02);
    _claudere(&t);

    /* pila per laminam tenuem a qua pendet celeriter transit */
    _aperire(&t, FALSUM);
    axis  = _ponere(&t, CORPORA_FIXUM, _situs(0.0f, -1.0f, 0.0f),
        _capsa(&t, 0.02f, 1.0f, 0.5f), 1000.0f);
    ala   = _ponere(&t, CORPORA_MOBILE, _situs(-0.8f, 0.0f, 0.0f),
        _sphaera(0.05f), 1000.0f);
    m     = _mores(CORPORA_ARTICULUS_GLOBUS, axis, ala, _v(0.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 1.0f));
    u     = _iungere(&t, &m);
    corpora_velocitatem_ponere(t.mundus, ala, _v(0.0f, -30.0f, 0.0f),
        _v(0.0f, 0.0f, 0.0f));
    _currere_iudicans(&t, &u, I, III);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.sistuntur, ZEPHYRUM);
    CREDO_VERUM (_locus(&t, ala).x > 0.1f);
    _claudere(&t);
}

interior vacuum
_sectio_quies (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium a;
             CorporaManubrium b;
             CorporaManubrium ductum;
                 CorporaSitus situs;
        CorporaArticulusMores m;
    CorporaArticulusManubrium h;
                CorporaNumeri n;
                          i32 i;

    (vacuum)contextus;
    /* duo seiuncta in solo, virga coniuncta: insula una */
    _aperire(&t, VERUM);
    a          = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.25f, 0.0f),
        _capsa(&t, 0.25f, 0.25f, 0.25f), 1000.0f);
    b          = _ponere(&t, CORPORA_MOBILE, _situs(3.0f, 2.0f, 0.0f),
        _capsa(&t, 0.25f, 0.25f, 0.25f), 1000.0f);
    m          = _mores(CORPORA_ARTICULUS_GLOBUS, a, b, _v(0.0f, 0.5f,
        0.0f), _v(0.0f, 1.0f, 0.0f));
    m.genus    = CORPORA_ARTICULUS_INTERVALLUM;
    m.locus_b  = _v(3.0f, 2.0f, 0.0f);
    h          = corpora_articulum_addere(t.mundus, &m);
    per (i = ZEPHYRUM; i < 600u; i++)
    {
        _currere(&t, I);
        CREDO_AEQUALIS_I32 ((i32)corpora_quiescit(t.mundus, a),
            (i32)corpora_quiescit(t.mundus, b));
    }
    CREDO_VERUM (corpora_quiescit(t.mundus, a));
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.insulae, ZEPHYRUM);
    CREDO_VERUM (corpora_excitare(t.mundus, b));
    CREDO_FALSUM (corpora_quiescit(t.mundus, a));
    _currere(&t, I);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.insulae, I);
    CREDO_AEQUALIS_I32 (n.insula_maxima, II);
    /* articulus sublatus: ambo vigilant, deinde seorsum dormiunt */
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, a));
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, h));
    CREDO_FALSUM (corpora_quiescit(t.mundus, a));
    CREDO_FALSUM (corpora_quiescit(t.mundus, b));
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, a));
    corpora_excitare(t.mundus, a);
    CREDO_VERUM (corpora_quiescit(t.mundus, b));
    /* corpus sublatum: socium excitat, articuli abeunt */
    m.locus    = _locus(&t, a);
    m.locus_b  = _locus(&t, b);
    h          = corpora_articulum_addere(t.mundus, &m);
    CREDO_FALSUM (corpora_quiescit(t.mundus, b));
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, b));
    CREDO_VERUM (corpora_tollere(t.mundus, a));
    CREDO_FALSUM (corpora_quiescit(t.mundus, b));
    CREDO_AEQUALIS_I32 (_vivi(&t), ZEPHYRUM);
    CREDO_FALSUM (corpora_articulum_tollere(t.mundus, h));
    corpora_rupturae(t.mundus, &i);
    CREDO_AEQUALIS_I32 (i, ZEPHYRUM);
    _claudere(&t);

    /* ductum quod movetur coniunctum excitat et trahit */
    _aperire(&t, FALSUM);
    ductum  = _ponere(&t, CORPORA_DUCTUM, _situs(0.0f, 0.0f, 0.0f),
        _capsa(&t, 0.2f, 0.2f, 0.2f), 1000.0f);
    b       = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f, 0.0f),
        _capsa(&t, 0.2f, 0.2f, 0.2f), 1000.0f);
    m       = _mores(CORPORA_ARTICULUS_GLOBUS, ductum, b, _v(0.0f,
        0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    corpora_articulum_addere(t.mundus, &m);
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, b));
    corpora_velocitatem_ponere(t.mundus, ductum, _v(1.0f, 0.0f, 0.0f),
        _v(0.0f, 0.0f, 0.0f));
    _currere(&t, CXX);
    CREDO_FALSUM (corpora_quiescit(t.mundus, b));
    CREDO_F32_PROXIMUS (_locus(&t, b).x, 2.0f, 0.5f);
    _claudere(&t);

    /* uncus fixus translatus aut sublatus pendens excitat */
    CREDO_GRADUS ("uncus");
    _aperire(&t, FALSUM);
    a  = _ponere(&t, CORPORA_FIXUM, _situs(0.0f, 0.0f, 0.0f),
        _sphaera(0.1f), 1000.0f);
    b  = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f, 0.0f),
        _sphaera(0.2f), 1000.0f);
    m  = _mores(CORPORA_ARTICULUS_GLOBUS, a, b, _v(0.0f, 0.0f, 0.0f),
        _v(0.0f, 1.0f, 0.0f));
    corpora_articulum_addere(t.mundus, &m);
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, b));
    situs = _situs(0.1f, 0.0f, 0.0f);
    CREDO_VERUM (corpora_situm_ponere(t.mundus, a, &situs));
    CREDO_FALSUM (corpora_quiescit(t.mundus, b));
    _currere(&t, LX);
    CREDO_VERUM (_locus(&t, b).x > 0.05f);
    CREDO_VERUM (corpora_tollere(t.mundus, a));
    _currere(&t, C);
    CREDO_VERUM (_locus(&t, b).y < -5.0f);
    _claudere(&t);

    /* quaternio contrarius eundem situm significat */
    CREDO_GRADUS ("signum quaternionis");
    _aperire(&t, FALSUM);
    b  = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _sphaera(0.2f), 1000.0f);
    m  = _mores(CORPORA_ARTICULUS_FERRUMEN, MUNDUS, b, _v(0.0f, 0.0f,
        0.0f), _v(0.0f, 1.0f, 0.0f));
    corpora_articulum_addere(t.mundus, &m);
    situs           = corpora_situs_identitas();
    situs.versio.x  = -0.02f;
    situs.versio.w  = -1.0f;
    CREDO_VERUM (corpora_situm_ponere(t.mundus, b, &situs));
    _currere(&t, LX);
    situs = corpora_situs(t.mundus, b);
    CREDO_F32_PROXIMUS (situs.versio.w, -1.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (situs.versio.x, 0.0f, 1.0e-3f);
    _claudere(&t);
}

interior vacuum
_sectio_capacitas (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium a;
             CorporaManubrium fixum;
        CorporaArticulusMores m;
        CorporaArticulusMores p;
    CorporaArticulusManubrium h[ARTICULI_THEATRI];
    CorporaArticulusManubrium novum;
     CorporaArticulorumNumeri n;
       CorporaArticulusStatus status;
                          i32 numerus;
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    a      = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _sphaera(0.5f), 1000.0f);
    fixum  = _ponere(&t, CORPORA_FIXUM, _situs(5.0f, 0.0f, 0.0f),
        _sphaera(0.5f), 1000.0f);
    CREDO_FALSUM (corpora_articulos_parare(t.mundus, t.piscina, X));
    m = _mores(CORPORA_ARTICULUS_CARDO, MUNDUS, a, _v(0.0f, 1.0f, 0.0f),
        _v(0.0f, 1.0f, 0.0f));

    CREDO_GRADUS ("prava");
    p = m; p.b = MUNDUS;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.a = a;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.b = fixum;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.b.generatio++;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.axis = _v(0.0f, 0.0f, 0.0f);
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.vis_maxima = -1.0f;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.locus.x = 1.0e30f;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.genus = CORPORA_ARTICULUS_INTERVALLUM; p.locus_b = p.locus;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    p = m; p.genus = (CorporaArticulusGenus)CORPORA_ARTICULI_GENERA;
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
        &p).generatio, ZEPHYRUM);
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.articuli, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.recusati, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.capacitas, ARTICULI_THEATRI);

    CREDO_GRADUS ("plena");
    per (i = ZEPHYRUM; i < ARTICULI_THEATRI; i++)
    {
        h[i] = corpora_articulum_addere(t.mundus, &m);
        CREDO_VERUM (h[i].generatio != ZEPHYRUM);
    }
    per (i = I; i <= III; i++)
    {
        CREDO_AEQUALIS_I32 (corpora_articulum_addere(t.mundus,
            &m).generatio, ZEPHYRUM);
        corpora_articulorum_numeri(t.mundus, &n);
        CREDO_AEQUALIS_I32 (n.recusati, i);
    }
    CREDO_VERUM (corpora_sani(t.mundus));
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, h[V]));
    CREDO_FALSUM (corpora_articulum_tollere(t.mundus, h[V]));
    novum = corpora_articulum_addere(t.mundus, &m);
    CREDO_AEQUALIS_I32 (novum.index, h[V].index);
    CREDO_INAEQUALITAS_I32 (novum.generatio, h[V].generatio);
    CREDO_FALSUM (corpora_articulum_legere(t.mundus, h[V], &status));
    CREDO_VERUM (corpora_articulum_legere(t.mundus, novum, &status));
    CREDO_AEQUALIS_I32 (status.b.index, a.index);
    CREDO_AEQUALIS_I32 (status.a.generatio, ZEPHYRUM);
    CREDO_VERUM (corpora_sani(t.mundus));
    CREDO_VERUM (corpora_tollere(t.mundus, a));
    CREDO_AEQUALIS_I32 (_vivi(&t), ZEPHYRUM);
    CREDO_VERUM (corpora_sani(t.mundus));
    a      = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _sphaera(0.5f), 1000.0f);
    m.b    = a;
    novum  = corpora_articulum_addere(t.mundus, &m);
    CREDO_VERUM (corpora_articulum_legere(t.mundus, novum, &status));
    corpora_vacare(t.mundus);
    CREDO_FALSUM (corpora_articulum_legere(t.mundus, novum, &status));
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.articuli, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.recusati, ZEPHYRUM);
    _claudere(&t);

    CREDO_GRADUS ("mundus sine tabula");
    CREDO_AEQUALIS_I32 (corpora_articulum_addere(NIHIL, &m).generatio,
        ZEPHYRUM);
    CREDO_NIHIL (corpora_rupturae(NIHIL, &numerus));
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
    corpora_articulorum_numeri(NIHIL, &n);
    CREDO_AEQUALIS_I32 (n.capacitas, ZEPHYRUM);
}


/* ==================================================
 * SERVARE, FILA, BITA
 * ================================================== */

/* carri, catenae, portae, situlae; quidam rumpuntur */
interior vacuum
_turbam_struere (
    Theatrum* t,
         i32  semen)
{
    Sors s;
     i32 i;
     i32 k;

    sors_seminare(&s, (i64)semen, ZEPHYRUM);
    per (i = ZEPHYRUM; i < VI; i++)
    {
                          f32 x      = (f32)i * 5.0f - 12.0f;
                 CorporaSitus situs  = _situs(x, 3.0f, 0.0f);
             CorporaManubrium c[V];
             CorporaManubrium prior  = MUNDUS;
                        Iudex u[IV];
        CorporaArticulusMores m;
                 CorporaForma anulus = _capsa(t, 0.08f, 0.2f, 0.08f);

        situs.versio.x = sors_f32(&s) - 0.5f;
        situs.versio.z = sors_f32(&s) - 0.5f;
        situs.versio    = stereometria_quaternio_normalizare(
            situs.versio);
        _carrum_struere(t, situs, i % II == ZEPHYRUM ? 0.0f : 6000.0f,
            c, u);
        /* catena cuius ultimum membrum genere variat */
        per (k = ZEPHYRUM; k < VI; k++)
        {
            CorporaManubrium h = _ponere(t, CORPORA_MOBILE, _situs(x
                + 0.45f * (f32)k, 5.0f, 2.0f), anulus, 1000.0f);

            m          = _mores((CorporaArticulusGenus)((i + k)
                % CORPORA_ARTICULI_GENERA), prior, h, _v(x + 0.45f
                * (f32)k - 0.2f, 5.0f, 2.0f), _v(0.2f, 0.1f, 1.0f));
            m.locus_b  = _v(x + 0.45f * (f32)k, 5.1f, 2.0f);
            CREDO_VERUM (corpora_articulum_addere(t->mundus,
                &m).generatio != ZEPHYRUM);
            prior = h;
        }
    }
}

interior vacuum
_sectio_status (
    CredoContextus* contextus)
{
          Theatrum  t;
          Theatrum  alter;
    memoriae_index  octeti;
         character* status;
               i32  digesta[III];
               i32  k;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    _turbam_struere(&t, SEMEN);
    _currere(&t, LX);
    octeti = corpora_status_magnitudo(t.mundus);
    status = (character*)piscina_allocare(t.piscina, octeti);
    CREDO_NECESSE (status != NIHIL);
    digesta[ZEPHYRUM] = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* status inter medium turbatur: articuli tolluntur */
        _currere(&t, CC);
        digesta[k + I] = corpora_digestum(t.mundus);
        corpora_tollere(t.mundus, t.corpora[k * V]);
        _currere(&t, X);
        CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
        CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus),
            digesta[ZEPHYRUM]);
        CREDO_VERUM (corpora_sani(t.mundus));
    }
    CREDO_AEQUALIS_I32 (digesta[I], digesta[II]);

    CREDO_GRADUS ("alter mundus eiusdem capacitatis");
    _aperire(&alter, VERUM);
    CREDO_VERUM (corpora_restituere(alter.mundus, status, octeti));
    _currere(&alter, CC);
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus), digesta[I]);

    CREDO_GRADUS ("octetus articulorum mutatus recusatur");
    status[octeti - VIII * magnitudo(CorporaRuptura)] ^= I;
    CREDO_FALSUM (corpora_restituere(alter.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus), digesta[I]);
    _claudere(&alter);
    _claudere(&t);
}

/* mundus cui tabula numquam data est et mundus cum tabula vacua idem
 * digestum habent */
interior vacuum
_sectio_sine (
    CredoContextus* contextus)
{
    i32 digesta[II];
    i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < II; k++)
    {
         Piscina* piscina = piscina_generare_dynamicum("sine", 65536u);
        Theatrum  t;
             i32  i;

        memset(&t, ZEPHYRUM, magnitudo(t));
        t.piscina  = piscina;
        t.mundus   = corpora_creare(piscina, NIHIL, NIHIL);
        CREDO_NECESSE (t.mundus != NIHIL);
        si (k == I)
        {
            CREDO_VERUM (corpora_articulos_parare(t.mundus, piscina,
                X));
        }
        _ponere(&t, CORPORA_FIXUM, _situs(0.0f, -1.0f, 0.0f), _capsa(&t,
            10.0f, 1.0f, 10.0f), 1000.0f);
        per (i = ZEPHYRUM; i < X; i++)
        {
            _ponere(&t, CORPORA_MOBILE, _situs(0.1f * (f32)i, 1.0f
                + (f32)i, 0.0f), _sphaera(0.4f), 1000.0f);
        }
        _currere(&t, CCC);
        digesta[k] = corpora_digestum(t.mundus);
        CREDO_VERUM (corpora_sani(t.mundus));
        piscina_destruere(piscina);
    }
    CREDO_AEQUALIS_I32 (digesta[ZEPHYRUM], digesta[I]);
}

interior i32
_fila_currere (
    s32 operarii,
    b32 cum_filis)
{
    Theatrum  t;
    Opifices* o = NIHIL;
         i32  digestum;
         i32  i;

    _aperire(&t, VERUM);
    _turbam_struere(&t, SEMEN + I);
    si (cum_filis)
    {
        o = opifices_creare(operarii, t.piscina);
    }
    per (i = ZEPHYRUM; i < CCC; i++)
    {
        corpora_gradi(t.mundus, o);
    }
    CREDO_MINOR_I32 (_vivi(&t), LX);
    digestum = corpora_digestum(t.mundus);
    si (o)
    {
        opifices_destruere(o);
    }
    _claudere(&t);
    redde digestum;
}

interior vacuum
_sectio_fila (
    CredoContextus* contextus)
{
    i32 sine = _fila_currere(ZEPHYRUM, FALSUM);
    s32 operarii;

    (vacuum)contextus;
    per (operarii = ZEPHYRUM; operarii <= VIII; operarii++)
    {
        CREDO_AEQUALIS_I32 (_fila_currere(operarii, VERUM), sine);
    }
}

/* carrus per clivum devolvitur; catena corporum in foramen trahitur */
interior i32
_clivo_devolvere (
    Theatrum* t)
{
    CorporaClivusTabula  tabula;
      CorporaCliviMores  mores;
          CorporaClivus* clivus;
       CorporaManubrium  c[V];
           CorporaSitus  situs = _situs(3.0f, 0.0f, 16.0f);
                  Iudex  u[IV];
                    f32  x;
                    i32  i;

    _aperire(t, FALSUM);
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    memset(&mores, ZEPHYRUM, magnitudo(mores));
    per (i = ZEPHYRUM; i < NODI_CLIVI * NODI_CLIVI; i++)
    {
        /* declive -0.2, gibbis parvis */
        t->altitudines[i] = -0.1f * (f32)(i % NODI_CLIVI)
            + ((i % NODI_CLIVI) * VII + i / NODI_CLIVI * V)
                % IX * 0.01f;
    }
    tabula.columnae     = NODI_CLIVI;
    tabula.ordines      = NODI_CLIVI;
    tabula.altitudines  = t->altitudines;
    clivus = corpora_clivus_tabulae(t->piscina, 0.0f, 0.0f, 0.5f,
        &tabula);
    CREDO_NECESSE (clivus != NIHIL);
    mores.clivus = clivus;
    CREDO_VERUM (corpora_clivum_ponere(t->mundus, &mores));
    situs.positio.y = corpora_clivus_altitudo(clivus, 3.0f, 16.0f,
        NIHIL) + 0.8f;
    _carrum_struere(t, situs, 0.0f, c, u);
    _currere_iudicans(t, u, IV, CCC);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        /* ex altitudine cadit et per gibbos salit */
        CREDO_VERUM (u[i].locus_maximus   < TOLERANTIA_ICTUS);
        CREDO_VERUM (u[i].angulus_maximus < 1.5 * TOLERANTIA_ANGULI);
    }
    x = _locus(t, c[ZEPHYRUM]).x;
    CREDO_VERUM (x > 8.0f);
    CREDO_VERUM (_locus(t, c[ZEPHYRUM]).y > corpora_clivus_altitudo(
        clivus, x, _locus(t, c[ZEPHYRUM]).z, NIHIL));
    redde corpora_digestum(t->mundus);
}

interior i32
_foramine_haurire (
    Theatrum* t)
{
    CorporaManubrium prior = MUNDUS;
               Iudex u[V];
                 i32 i;

    _aperire(t, VERUM);
    per (i = ZEPHYRUM; i < VI; i++)
    {
             CorporaManubrium h = _ponere(t, CORPORA_MOBILE,
                 _situs(0.7f * (f32)i, 0.25f, 0.0f), _capsa(t, 0.25f,
                 0.25f, 0.25f), 1000.0f);
        CorporaArticulusMores m;

        si (i > ZEPHYRUM)
        {
            m         = _mores(CORPORA_ARTICULUS_GLOBUS, prior, h, _v(
                0.7f * (f32)i - 0.35f, 0.25f, 0.0f), _v(0.0f, 1.0f,
                0.0f));
            u[i - I]  = _iungere(t, &m);
        }
        prior = h;
    }
    _currere(t, C);
    CREDO_VERUM (corpora_quiescit(t->mundus, prior));
    /* foramen sub catena: excitat et haurit */
    CREDO_VERUM (corpora_foramen_petere(t->mundus, 1.75f, 0.0f, 2.5f));
    _currere_iudicans(t, u, V, CCC);
    per (i = ZEPHYRUM; i < VI; i++)
    {
        CREDO_VERUM (_locus(t, t->corpora[i]).y < -1.0f);
    }
    per (i = ZEPHYRUM; i < V; i++)
    {
        CREDO_VERUM (u[i].locus_maximus < 0.02);
    }
    redde corpora_digestum(t->mundus);
}

interior vacuum
_sectio_sola (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 digestum;

    (vacuum)contextus;
    CREDO_GRADUS ("clivus");
    digestum = _clivo_devolvere(&t);
    _claudere(&t);
    CREDO_AEQUALIS_I32 (_clivo_devolvere(&t), digestum);
    _claudere(&t);
    CREDO_GRADUS ("foramen");
    digestum = _foramine_haurire(&t);
    _claudere(&t);
    CREDO_AEQUALIS_I32 (_foramine_haurire(&t), digestum);
    _claudere(&t);
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 digestum = _fila_currere(II, VERUM);

    (vacuum)contextus;
    digestum = digestum * XXXI + _clivo_devolvere(&t);
    _claudere(&t);
    digestum = digestum * XXXI + _foramine_haurire(&t);
    _claudere(&t);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "genera", _sectio_genera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pendulum", _sectio_pendulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lucerna", _sectio_lucerna, NIHIL, NIHIL, NIHIL, NIHIL },
    { "porta", _sectio_porta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cataracta", _sectio_cataracta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "situla", _sectio_situla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "carrus", _sectio_carrus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "momentum", _sectio_momentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ratio", _sectio_ratio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "collisio", _sectio_collisio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeritas", _sectio_celeritas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "capacitas", _sectio_capacitas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine", _sectio_sine, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fila", _sectio_fila, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sola", _sectio_sola, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_articuli", SECTIONES);
}
