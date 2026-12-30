/* probatio_corpora_exacti.c - articuli exacte soluti et frictio GLOBI
 * (corpora_articuli.h, CURA MAIOR)
 *
 * Scenae: catena longa cum onere centuplo cadens et pendens, pluteus ex
 * capsis ferruminatis, moles inaequales, anuli, pons tensus, onus
 * subitum, catena quae media rumpitur, catena in clivo, quies, frictio
 * lucernae. Sine cura eadem scenae male se habent: hoc quoque probatur,
 * ne scenae faciles factae sint. bita: digestum fixum.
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
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRAVITAS             9.81
#define BITORUM_DIGESTUM     0x16D33A60u
#define CORPORA_THEATRI      LXIV
#define ARTICULI_THEATRI     LXIV
#define SOLIDA               LXIV

nomen structura {
                      Piscina* piscina;
                CorporaMundus* mundus;
             CorporaManubrium  corpora[CORPORA_THEATRI];
                          i32  numerus;
    CorporaArticulusManubrium  articuli[ARTICULI_THEATRI];
                          i32  articulorum;
              CorporaConvexum  solida[SOLIDA];
                          i32  solidorum;
                          b32  exacte;
} Theatrum;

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
         b32  exacte)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora  = CORPORA_THEATRI;
    c.formae   = CORPORA_THEATRI;
    c.tactus   = MXXIV;
    c.convexa  = SOLIDA;
    c.eventus  = CORPORA_THEATRI;
    t->exacte  = exacte;
    t->piscina  = piscina_generare_dynamicum("probatio_corpora_exacti",
        1048576u);
    t->mundus   = corpora_creare(t->piscina, &c, &m);
    CREDO_NECESSE (t->mundus != NIHIL);
    CREDO_VERUM (corpora_articulos_parare(t->mundus, t->piscina,
        ARTICULI_THEATRI));
    si (exacte)
    {
        CREDO_VERUM (corpora_articulos_exactos_parare(t->mundus,
            t->piscina, ARTICULI_THEATRI));
    }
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
_motus (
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
        stereometria_ternaria_applicare(m.inertia, w));
}

interior CorporaArticulusManubrium
_iungere (
                 Theatrum* t,
    CorporaArticulusGenus  genus,
         CorporaManubrium  a,
         CorporaManubrium  b,
       StereometriaVector  locus,
                      f32  vis_maxima)
{
        CorporaArticulusMores s = corpora_articulus_ordinarius(genus);
    CorporaArticulusManubrium h;

    s.a           = a;
    s.b           = b;
    s.locus       = locus;
    s.axis        = _v(0.0f, 0.0f, 1.0f);
    s.vis_maxima  = vis_maxima;
    h             = corpora_articulum_addere(t->mundus, &s);
    CREDO_VERUM (h.generatio != ZEPHYRUM);
    si (t->exacte)
    {
        CREDO_VERUM (corpora_articulum_exacte_solvere(t->mundus, h,
            VERUM));
    }
    t->articuli[t->articulorum++] = h;
    redde h;
}

interior CorporaArticulusStatus
_status (
             constans Theatrum* t,
     CorporaArticulusManubrium  h)
{
    CorporaArticulusStatus s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    CREDO_VERUM (corpora_articulum_legere(t->mundus, h, &s));
    redde s;
}

/* maxima articuli apertura, metra */
interior f64
_apertura (
    constans Theatrum* t)
{
    f64 maxima = 0.0;
    i32 i;

    per (i = ZEPHYRUM; i < t->articulorum; i++)
    {
        CorporaArticulusStatus s;
                           f64 d;

        si (!corpora_articulum_legere(t->mundus, t->articuli[i], &s))
        {
            perge;
        }
        d = (f64)stereometria_longitudo(stereometria_subtrahere(
            s.locus_b, s.locus_a));
        maxima = d <= maxima ? maxima : d;
    }
    redde maxima;
}

/* @numerus anulorum 0.2 m ab origine deorsum, aut in latus si @iacens;
 * @pondus: ultimus toties gravior quam ceteri */
interior vacuum
_catenam_struere (
                 Theatrum* t,
    CorporaArticulusGenus  genus,
                      i32  numerus,
                      f32  pondus,
                      b32  iacens)
{
    CorporaManubrium prior = MUNDUS;
                 i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
                 f32 s      = 0.2f * (f32)k;
                 b32 finis  = k == numerus - I && pondus > 0.0f;
        /* anulus 0.08 x 0.03 x 0.03, onus cubus 0.1: dimidia latera */
        CorporaForma f = finis ? _capsa(t, 0.1f, 0.1f, 0.1f)
            : iacens ? _capsa(t, 0.08f, 0.03f, 0.03f)
            : _capsa(t, 0.03f, 0.08f, 0.03f);
        CorporaManubrium hoc = _ponere(t, CORPORA_MOBILE, iacens
            ? _situs(s + 0.1f, 0.0f, 0.0f)
            : _situs(0.0f, -s - 0.1f, 0.0f), f, finis
            ? 72.0f * pondus : 1000.0f);

        _iungere(t, genus, prior, hoc, iacens ? _v(s, 0.0f, 0.0f)
            : _v(0.0f, -s, 0.0f), 0.0f);
        prior = hoc;
    }
}


/* ==================================================
 * MENSURAE
 * ================================================== */

/* longitudo maxima catenae XX anulorum: 3.9 m a clavo ad centrum
 * oneris */
interior f64
_catenam_metiri (
     b32  exacte,
     f32  pondus,
     b32  iacens,
     f64* apertura)
{
    Theatrum t;
         f64 maxima = 0.0;
         i32 i;

    _aperire(&t, exacte);
    _catenam_struere(&t, CORPORA_ARTICULUS_GLOBUS, XX, pondus, iacens);
    *apertura = 0.0;
    per (i = ZEPHYRUM; i < DC; i++)
    {
        f64 d;

        _currere(&t, I);
        d          = (f64)stereometria_longitudo(_locus(&t,
            t.corpora[XIX]));
        maxima     = d <= maxima ? maxima : d;
        d          = _apertura(&t);
        *apertura  = d <= *apertura ? *apertura : d;
    }
    _claudere(&t);
    redde maxima;
}

interior vacuum
_sectio_catena (
    CredoContextus* contextus)
{
    hic_manens constans f32 PONDERA[IV]  = { 1.0f, 10.0f, 100.0f,
        1000.0f };
                        f64 apertura;
                        f64 longitudo;
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < VIII; i++)
    {
        longitudo = _catenam_metiri(VERUM, PONDERA[i % IV], i >= IV,
            &apertura);
        /* minus quam centesima pars */
        si (!(longitudo < 3.939) || !(apertura < 0.05))
        {
            imprimere("\n    pondus %.0f iacens %u: %.4f m, apertura"
                " %.4f\n", (f64)PONDERA[i % IV], i / IV, longitudo,
                apertura);
        }
        CREDO_VERUM (longitudo < 3.939);
        CREDO_VERUM (longitudo > 3.8);
        CREDO_VERUM (apertura < 0.05);
    }
    CREDO_VERUM (_catenam_metiri(FALSUM, 100.0f, VERUM, &apertura)
        > 5.0);
}

/* @numerus capsarum 1 m ex pariete ferruminatarum. Redde: quantum
 * ultima cedit */
interior f64
_pluteum_metiri (
    b32 exacte,
    i32 numerus)
{
            Theatrum t;
    CorporaManubrium prior   = MUNDUS;
                 f64 maxima  = 0.0;
                 i32 k;

    _aperire(&t, exacte);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CorporaManubrium hoc = _ponere(&t, CORPORA_MOBILE, _situs(0.5f
            + (f32)k, 0.0f, 0.0f), _capsa(&t, 0.5f, 0.25f, 0.25f),
            1000.0f);

        _iungere(&t, CORPORA_ARTICULUS_FERRUMEN, prior, hoc, _v((f32)k,
            0.0f, 0.0f), 0.0f);
        prior = hoc;
    }
    per (k = ZEPHYRUM; k < DC; k++)
    {
        f64 d;

        _currere(&t, I);
        d       = -(f64)_locus(&t, prior).y;
        maxima  = d <= maxima ? maxima : d;
    }
    _claudere(&t);
    redde maxima;
}

interior vacuum
_sectio_pluteus (
    CredoContextus* contextus)
{
    (vacuum)contextus;
    CREDO_VERUM (_pluteum_metiri(VERUM, II) < 0.001);
    CREDO_VERUM (_pluteum_metiri(VERUM, V) < 0.001);
    CREDO_VERUM (_pluteum_metiri(VERUM, VIII) < 0.001);
    CREDO_VERUM (_pluteum_metiri(FALSUM, V) > 0.05);
}

/* corpus leve inter mundum et corpus @ratio gravius */
interior f64
_rationem_metiri (
                      b32 exacte,
    CorporaArticulusGenus genus,
                      f32 ratio)
{
            Theatrum t;
    CorporaManubrium leve;
    CorporaManubrium grave;
                 f64 maxima = 0.0;
                 i32 i;

    _aperire(&t, exacte);
    leve = _ponere(&t, CORPORA_MOBILE, _situs(0.25f, 0.0f, 0.0f),
        _capsa(&t, 0.25f, 0.1f, 0.1f), 1000.0f);
    grave = _ponere(&t, CORPORA_MOBILE, _situs(0.75f, 0.0f, 0.0f),
        _capsa(&t, 0.25f, 0.1f, 0.1f), 1000.0f * ratio);
    _iungere(&t, genus, MUNDUS, leve, _v(0.0f, 0.0f, 0.0f), 0.0f);
    _iungere(&t, genus, leve, grave, _v(0.5f, 0.0f, 0.0f), 0.0f);
    per (i = ZEPHYRUM; i < DC; i++)
    {
        f64 d;

        _currere(&t, I);
        d       = _apertura(&t);
        maxima  = d <= maxima ? maxima : d;
    }
    _claudere(&t);
    redde maxima;
}

interior vacuum
_sectio_ratio (
    CredoContextus* contextus)
{
    hic_manens constans f32 RATIONES[III]  = { 30.0f, 100.0f, 1000.0f };
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < III; i++)
    {
        CREDO_VERUM (_rationem_metiri(VERUM, CORPORA_ARTICULUS_GLOBUS,
            RATIONES[i]) < 0.006);
        CREDO_VERUM (_rationem_metiri(VERUM, CORPORA_ARTICULUS_CARDO,
            RATIONES[i]) < 0.006);
        CREDO_VERUM (_rationem_metiri(VERUM, CORPORA_ARTICULUS_FERRUMEN,
            RATIONES[i]) < 0.002);
    }
    CREDO_VERUM (_rationem_metiri(FALSUM, CORPORA_ARTICULUS_GLOBUS,
        1000.0f) > 0.05);
}


/* ==================================================
 * COMPLEXUS
 * ================================================== */

/* XII capsae in circulo clauso, a puncto summo pendentes */
interior vacuum
_sectio_anulus (
    CredoContextus* contextus)
{
    hic_manens constans CorporaArticulusGenus GENERA[III]  = {
        CORPORA_ARTICULUS_GLOBUS, CORPORA_ARTICULUS_CARDO,
        CORPORA_ARTICULUS_FERRUMEN };
                                          i32 g;

    (vacuum)contextus;
    per (g = ZEPHYRUM; g < III; g++)
    {
        Theatrum t;
             f64 maxima = 0.0;
             i32 k;

        _aperire(&t, VERUM);
        per (k = ZEPHYRUM; k < XII; k++)
        {
            f64 a = 6.283185307179586 * (f64)k / 12.0;

            _ponere(&t, CORPORA_MOBILE, _situs((f32)cos(a), (f32)sin(a),
                0.0f), _capsa(&t, 0.1f, 0.1f, 0.1f), 1000.0f);
        }
        per (k = ZEPHYRUM; k < XII; k++)
        {
            f64 a = 6.283185307179586 * ((f64)k + 0.5) / 12.0;

            _iungere(&t, GENERA[g], t.corpora[k],
                t.corpora[(k + I) % XII], _v((f32)cos(a), (f32)sin(a),
                0.0f), 0.0f);
        }
        _iungere(&t, GENERA[g], MUNDUS, t.corpora[III], _v(0.0f, 1.1f,
            0.0f), 0.0f);
        per (k = ZEPHYRUM; k < DC; k++)
        {
            f64 d;

            _currere(&t, I);
            d       = _apertura(&t);
            maxima  = d <= maxima ? maxima : d;
        }
        CREDO_VERUM (maxima < 0.015);
        CREDO_VERUM (_apertura(&t) < 0.001);
        si (GENERA[g] == CORPORA_ARTICULUS_FERRUMEN)
        {
            CREDO_VERUM ((f64)stereometria_longitudo(
                stereometria_subtrahere(_locus(&t, t.corpora[IX]),
                _v(0.0f, -1.0f, 0.0f))) < 0.001);
        }
        _claudere(&t);
    }
}

/* catena quae spatium suum prorsus implet: rigida vim infinitam
 * posceret. Dormire tamen debet */
interior vacuum
_sectio_pons (
    CredoContextus* contextus)
{
    Theatrum t;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    _catenam_struere(&t, CORPORA_ARTICULUS_CARDO, XX, 0.0f, VERUM);
    _iungere(&t, CORPORA_ARTICULUS_CARDO, t.corpora[XIX], MUNDUS,
        _v(4.0f, 0.0f, 0.0f), 0.0f);
    _currere(&t, DCCC);
    CREDO_VERUM (_apertura(&t) < 0.001);
    CREDO_VERUM (_locus(&t, t.corpora[X]).y > -0.1f);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[X]));
    _claudere(&t);
}

/* catena quieta cum onere centuplo dormit; onus subitum tenet */
interior vacuum
_sectio_onus (
    CredoContextus* contextus)
{
            Theatrum t;
    CorporaManubrium onus;
                 f64 maxima = 0.0;
                 i32 i;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    _catenam_struere(&t, CORPORA_ARTICULUS_GLOBUS, XX, 0.0f, FALSUM);
    _currere(&t, CXX);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[XIX]));
    onus = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -4.1f, 0.0f),
        _capsa(&t, 0.1f, 0.1f, 0.1f), 7200.0f);
    _iungere(&t, CORPORA_ARTICULUS_GLOBUS, t.corpora[XIX], onus,
        _v(0.0f, -4.0f, 0.0f), 0.0f);
    per (i = ZEPHYRUM; i < CCC; i++)
    {
        f64 d;

        _currere(&t, I);
        d       = _apertura(&t);
        maxima  = d <= maxima ? maxima : d;
    }
    CREDO_VERUM (maxima < 0.001);
    CREDO_VERUM (fabs((f64)_locus(&t, onus).y + 4.1) < 0.002);
    CREDO_VERUM (corpora_quiescit(t.mundus, onus));
    /* articulus summus pondus totum tenet */
    CREDO_VERUM (fabs((f64)_status(&t, t.articuli[ZEPHYRUM]).vis
        / ((20.0 * 0.576 + 57.6) * GRAVITAS) - 1.0) < 0.02);
    _claudere(&t);
}

/* articulus medius infirmus est: catena in duas abit, ambae integrae */
interior vacuum
_sectio_ruptura (
    CredoContextus* contextus)
{
                    Theatrum t;
    CorporaArticulorumNumeri n;
            CorporaManubrium prior   = MUNDUS;
                         f64 maxima  = 0.0;
                         i32 k;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        CorporaManubrium hoc = _ponere(&t, CORPORA_MOBILE, _situs(0.1f
            + 0.2f * (f32)k, 0.0f, 0.0f), _capsa(&t, 0.08f, 0.03f,
            0.03f), 1000.0f);

        _iungere(&t, CORPORA_ARTICULUS_GLOBUS, prior, hoc, _v(0.2f
            * (f32)k, 0.0f, 0.0f), k == X ? 70.0f : 0.0f);
        prior = hoc;
    }
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f64 d;

        _currere(&t, I);
        d       = _apertura(&t);
        maxima  = d <= maxima ? maxima : d;
    }
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.rupti, I);
    CREDO_AEQUALIS_I32 (n.articuli, XIX);
    CREDO_AEQUALIS_I32 (n.exacti, XIX);
    CREDO_AEQUALIS_I32 (n.omissi, ZEPHYRUM);
    CREDO_VERUM (maxima < 0.03);
    /* pars soluta cadit, tenta manet */
    CREDO_VERUM (_locus(&t, t.corpora[XIX]).y < -5.0f);
    CREDO_VERUM (stereometria_longitudo(_locus(&t, t.corpora[IX]))
        < 1.95f);
    _claudere(&t);
}

/* nimis multi articuli in uno corpore: complexus iteratur, et hoc
 * numeratur */
interior vacuum
_sectio_densa (
    CredoContextus* contextus)
{
                    Theatrum t;
    CorporaArticulorumNumeri n;
            CorporaManubrium onus;
                         i32 k;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    onus = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -2.0f, 0.0f),
        _capsa(&t, 0.5f, 0.1f, 0.5f), 1000.0f);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, onus,
            _v(0.4f * (f32)cos((f64)k), -1.9f, 0.4f
            * (f32)sin((f64)k)), 0.0f);
    }
    _currere(&t, I);
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.exacti, XX);
    CREDO_AEQUALIS_I32 (n.omissi, XX);
    _currere(&t, CXX);
    CREDO_VERUM (_apertura(&t) < 0.001);
    corpora_articulorum_numeri(t.mundus, &n);
    /* gradus ultimi: dormientes non solvuntur */
    CREDO_AEQUALIS_I32 (n.omissi, ZEPHYRUM);
    _claudere(&t);
}

/* rete: capsae in quadrato, vicinae globis iunctae. Tenetur ab angulis;
 * retia implicita (@saltus) locum in eliminando excedunt, non prius */
interior i32
_rete_struere (
    Theatrum* t,
         i32  latus,
         i32  saltus)
{
    CorporaArticulorumNumeri n;
                         i32 i;
                         i32 summa = latus * latus;

    per (i = ZEPHYRUM; i < summa; i++)
    {
        _ponere(t, CORPORA_MOBILE, _situs(0.3f * (f32)(i % latus), 0.0f,
            0.3f * (f32)(i / latus)), _capsa(t, 0.05f, 0.05f, 0.05f),
            1000.0f);
    }
    per (i = ZEPHYRUM; i < summa; i++)
    {
        si (saltus != ZEPHYRUM || i % latus != latus - I)
        {
            _iungere(t, CORPORA_ARTICULUS_GLOBUS, t->corpora[i],
                t->corpora[(i + I) % summa], _v(0.3f * (f32)(i % latus)
                + 0.15f, 0.0f, 0.3f * (f32)(i / latus)), 0.0f);
        }
        si (saltus != ZEPHYRUM || i / latus != latus - I)
        {
            _iungere(t, CORPORA_ARTICULUS_GLOBUS, t->corpora[i],
                t->corpora[(i * (saltus + I) + (saltus != ZEPHYRUM ? XI
                : latus)) % summa], _v(0.3f * (f32)(i % latus), 0.0f,
                0.3f * (f32)(i / latus) + 0.15f), 0.0f);
        }
    }
    _currere(t, I);
    corpora_articulorum_numeri(t->mundus, &n);
    redde n.omissi;
}

interior vacuum
_sectio_rete (
    CredoContextus* contextus)
{
    Theatrum t;
         f64 maxima = 0.0;
         i32 i;

    (vacuum)contextus;
    _aperire(&t, VERUM);
    CREDO_AEQUALIS_I32 (_rete_struere(&t, V, ZEPHYRUM), ZEPHYRUM);
    _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, t.corpora[ZEPHYRUM],
        _locus(&t, t.corpora[ZEPHYRUM]), 0.0f);
    _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, t.corpora[IV],
        _locus(&t, t.corpora[IV]), 0.0f);
    per (i = ZEPHYRUM; i < CCC; i++)
    {
        f64 d;

        _currere(&t, I);
        d       = _apertura(&t);
        maxima  = d <= maxima ? maxima : d;
    }
    CREDO_VERUM (maxima < 0.02);
    _claudere(&t);
    _aperire(&t, VERUM);
    CREDO_VERUM (_rete_struere(&t, V, V) > ZEPHYRUM);
    _claudere(&t);
}

interior f32
_unda (
    vacuum* datum,
       s32  x,
       s32  z)
{
    f32 altitudo = *(constans f32*)datum;

    redde altitudo * (0.15f * (f32)((x * x + III * z) % V)
        + 0.02f * (f32)(x * x + z * z));
}

/* catena libera cum capite gravi in terram inaequalem cadit. Redde:
 * quot corpora dormiant; @apertura maxima */
interior i32
_in_clivum_cadere (
    f32  altitudo,
    f64* apertura)
{
             Theatrum  t;
    CorporaClivusFons  f;
        CorporaClivus* clivus;
    CorporaCliviMores  mores;
       CorporaMateria  materia   = corpora_materia_ordinaria();
     CorporaManubrium  prior     = MUNDUS;
                  f64  maxima    = 0.0;
                  i32  dormiunt  = ZEPHYRUM;
                  i32  k;

    _aperire(&t, VERUM);
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.latus     = 0.7f;
    f.altitudo  = _unda;
    f.datum     = &altitudo;
    clivus      = corpora_clivus_creare(t.piscina, &f, ZEPHYRUM);
    CREDO_NECESSE (clivus != NIHIL);
    mores.clivus      = clivus;
    mores.materiae    = &materia;
    mores.materiarum  = I;
    CREDO_VERUM (corpora_clivum_ponere(t.mundus, &mores));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CorporaManubrium hoc = _ponere(&t, CORPORA_MOBILE, _situs(0.1f
            + 0.2f * (f32)k, 3.0f, 0.0f), k == XI
            ? _capsa(&t, 0.1f, 0.1f, 0.1f)
            : _capsa(&t, 0.08f, 0.03f, 0.03f), k == XI ? 3000.0f
            : 1000.0f);

        si (k > ZEPHYRUM)
        {
            _iungere(&t, CORPORA_ARTICULUS_GLOBUS, prior, hoc,
                _v(0.2f * (f32)k, 3.0f, 0.0f), 0.0f);
        }
        prior = hoc;
    }
    per (k = ZEPHYRUM; k < MCC; k++)
    {
        f64 d;

        _currere(&t, I);
        d       = _apertura(&t);
        maxima  = d <= maxima ? maxima : d;
    }
    per (k = ZEPHYRUM; k < XII; k++)
    {
        StereometriaVector p = _locus(&t, t.corpora[k]);

        dormiunt += corpora_quiescit(t.mundus, t.corpora[k]) ? I
            : ZEPHYRUM;
        CREDO_VERUM (p.y > corpora_clivus_altitudo(clivus, p.x, p.z,
            NIHIL));
    }
    _claudere(&t);
    *apertura = maxima;
    redde dormiunt;
}

/* ardua (gradus 0.6 m per 0.7 m): articuli tenent, sed anuli tenues in
 * iugis acutis non semper quiescunt (corpora_articuli.h, CURA MAIOR) */
interior vacuum
_sectio_clivus (
    CredoContextus* contextus)
{
    f64 apertura;

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_in_clivum_cadere(0.3f, &apertura), XII);
    CREDO_VERUM (apertura < 0.03);
    _in_clivum_cadere(1.0f, &apertura);
    CREDO_VERUM (apertura < 0.03);
}


/* ==================================================
 * FRICTIO GLOBI
 * ================================================== */

/* lucerna 0.4 kg, centrum 0.1 m a clavo, in latus tenta. Momentum quod
 * pondus poscit: 0.392 N m */
interior vacuum
_sectio_frictio (
    CredoContextus* contextus)
{
    hic_manens constans f32 MOMENTA[IV]  = { 0.0f, 0.2f, 0.38f, 0.41f };
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < VIII; i++)
    {
                   Theatrum t;
    CorporaArticulusRegimen r;
     CorporaArticulusStatus s;
           CorporaManubrium lucerna;
  CorporaArticulusManubrium h;
                        f64 y;

        _aperire(&t, i >= IV);
        memset(&r, ZEPHYRUM, magnitudo(r));
        lucerna = _ponere(&t, CORPORA_MOBILE, _situs(0.1f, 0.0f, 0.0f),
            _capsa(&t, 0.05f, 0.1f, 0.01f), 1000.0f);
        h = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, lucerna,
            _v(0.0f, 0.0f, 0.0f), 0.0f);
        r.vis_impulsoris = MOMENTA[i % IV];
        CREDO_VERUM (corpora_articulum_regere(t.mundus, h, &r));
        _currere(&t, MCC);
        y = (f64)_locus(&t, lucerna).y;
        s = _status(&t, h);
        CREDO_VERUM (_apertura(&t) < 0.001);
        si (i % IV == ZEPHYRUM)
        {
            /* sine frictione post XX secundas adhuc oscillat */
            CREDO_VERUM (_motus(&t, lucerna) > 0.01);
        }
        alioquin
        {
            CREDO_VERUM (corpora_quiescit(t.mundus, lucerna));
            CREDO_VERUM ((f64)s.momentum <= (f64)r.vis_impulsoris
                * 1.001);
        }
        si (i % IV == III)
        {
            CREDO_VERUM (fabs(y) < 0.001);
            CREDO_VERUM (fabs((f64)s.momentum - 0.3924) < 0.004);
        }
        alioquin si (i % IV != ZEPHYRUM)
        {
            CREDO_VERUM (y < -0.01);
        }
        _claudere(&t);
    }
    /* longe a clavo: ancora tamen tenet et corpus quiescit */
    {
                   Theatrum t;
    CorporaArticulusRegimen r;
           CorporaManubrium onus;
  CorporaArticulusManubrium h;

        _aperire(&t, FALSUM);
        memset(&r, ZEPHYRUM, magnitudo(r));
        onus = _ponere(&t, CORPORA_MOBILE, _situs(2.0f, 0.0f, 0.0f),
            _capsa(&t, 0.25f, 0.25f, 0.25f), 100.0f);
        h = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, onus,
            _v(0.0f, 0.0f, 0.0f), 0.0f);
        r.vis_impulsoris = 400.0f;
        CREDO_VERUM (corpora_articulum_regere(t.mundus, h, &r));
        _currere(&t, CCC);
        CREDO_VERUM (fabs((f64)_locus(&t, onus).y) < 0.001);
        CREDO_VERUM (_apertura(&t) < 0.0005);
        CREDO_VERUM (corpora_quiescit(t.mundus, onus));
        /* velocitas petita GLOBO nihil significat: recusatur */
        r.velocitas = 1.0f;
        CREDO_FALSUM (corpora_articulum_regere(t.mundus, h, &r));
        r.velocitas       = 0.0f;
        r.vis_impulsoris  = -1.0f;
        CREDO_FALSUM (corpora_articulum_regere(t.mundus, h, &r));
        _claudere(&t);
    }
}


/* impulsor axem levem vertit, cui onus 100 kg in brachio metri unius
 * ferruminatum est: celeritas petita sine tremore tenetur. Deinde finis
 * onus idem sistit et tenet */
interior vacuum
_sectio_axis (
    CredoContextus* contextus)
{
    hic_manens constans f32 AXES[IV]  = { 1.0f, 3.0f, 10.0f, 100.0f };
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < XII; i++)
    {
                      Theatrum t;
       CorporaArticulusRegimen r;
        CorporaArticulusStatus s;
              CorporaManubrium axis;
              CorporaManubrium onus;
     CorporaArticulusManubrium h;
                           f64 maxima  = 0.0;
                           f64 tremor  = 0.0;
                           b32 finis   = i >= IV;
                           b32 conus   = i >= VIII;
                           i32 k;

        _aperire(&t, VERUM);
        axis = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _capsa(&t, 0.05f, 0.05f, 0.05f), 1000.0f * AXES[i % IV]);
        onus = _ponere(&t, CORPORA_MOBILE, _situs(1.0f, 0.0f, 0.0f),
            _capsa(&t, 0.25f, 0.25f, 0.25f), 800.0f);
        _iungere(&t, CORPORA_ARTICULUS_FERRUMEN, axis, onus, _v(0.5f,
            0.0f, 0.0f), 0.0f);
        si (conus)
        {
            CorporaArticulusMores q = corpora_articulus_ordinarius(
                CORPORA_ARTICULUS_GLOBUS);

            q.b        = axis;
            q.axis     = _v(1.0f, 0.0f, 0.0f);
            q.cum_axe  = VERUM;
            h          = corpora_articulum_addere(t.mundus, &q);
            CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus, h,
                VERUM));
        }
        alioquin
        {
            h = _iungere(&t, CORPORA_ARTICULUS_CARDO, MUNDUS, axis,
                _v(0.0f, 0.0f, 0.0f), 0.0f);
        }
        memset(&r, ZEPHYRUM, magnitudo(r));
        si (conus)
        {
            r.conus = 0.3f;
        }
        alioquin si (finis)
        {
            r.cum_finibus  = VERUM;
            r.imum         = -0.3f;
            r.summum       = 0.3f;
        }
        alioquin
        {
            r.velocitas       = 0.5f;
            r.vis_impulsoris  = 2000.0f;
        }
        CREDO_VERUM (corpora_articulum_regere(t.mundus, h, &r));
        per (k = ZEPHYRUM; k < CCC; k++)
        {
            f64 d;

            _currere(&t, I);
            d       = _apertura(&t);
            maxima  = d <= maxima ? maxima : d;
            si (k >= CXX)
            {
                d = fabs((f64)corpora_velocitas_angularis(t.mundus,
                    onus).z - (finis ? 0.0 : 0.5));
                tremor = d <= tremor ? tremor : d;
            }
        }
        s = _status(&t, h);
        si (!(maxima < 0.002) || !(tremor < 0.01))
        {
            imprimere("\n    axis %.0f kg, modus %u: apertura %.5f,"
                " tremor %.4f, cursus %.4f\n", (f64)AXES[i % IV], i
                    / IV,
                maxima, tremor, (f64)s.cursus);
        }
        CREDO_VERUM (maxima < 0.002);
        CREDO_VERUM (tremor < 0.01);
        CREDO_VERUM (conus ? fabs((f64)s.conus - 0.3) < 0.01 : finis
            ? fabs((f64)s.cursus + 0.3) < 0.01
            : s.cursus > 2.3f);
        _claudere(&t);
    }
}

/* elastra in omni cardine, onus decies gravius: motus cum altitudine
 * numquam plus habet quam in initio, et oscillatio decrescit */
interior vacuum
_sectio_elastrum (
    CredoContextus* contextus)
{
    hic_manens constans f32 CELERITATES[VIII]  = { 0.5f, 2.0f, 5.0f,
        10.0f,
        15.0f, 20.0f, 30.0f, 60.0f };
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < XXXII; i++)
    {
                   Theatrum t;
    CorporaArticulusRegimen r;
           CorporaManubrium prior = MUNDUS;
                        i32 numerus = (i / VIII) % II
                            == ZEPHYRUM ? II : X;
                        f64 maximus  = 0.0;
                        f64 ultimus  = 0.0;
                        f64 summa    = -1.0e30;
                        i32 k;
                        i32 j;

        _aperire(&t, VERUM);
        memset(&r, ZEPHYRUM, magnitudo(r));
        r.frequentia  = CELERITATES[i % VIII];
        r.tarditas    = i < XVI ? 1.0f : 0.3f;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            f32 densitas = k == numerus - I ? 10000.0f : 1000.0f;
            CorporaManubrium hoc = _ponere(&t, CORPORA_MOBILE,
                _situs(0.5f * (f32)(k + I), 0.0f, 0.0f), _capsa(&t,
                0.1f, 0.1f, 0.1f), densitas);

            CREDO_VERUM (corpora_articulum_regere(t.mundus,
                _iungere(&t, CORPORA_ARTICULUS_CARDO, prior, hoc,
                _v(0.5f * (f32)k, 0.0f, 0.0f), 0.0f), &r));
                prior = hoc;
        }
        per (k = ZEPHYRUM; k < MCC; k++)
        {
            f64 motus     = 0.0;
            f64 altitudo  = 0.0;

            _currere(&t, I);
            per (j = ZEPHYRUM; j < numerus; j++)
            {
                motus += _motus(&t, t.corpora[j]);
                altitudo += GRAVITAS * 0.008 * (j == numerus - I
                    ? 10000.0 : 1000.0) * (f64)corpora_situs(t.mundus,
                    t.corpora[j]).positio.y;
            }
            summa = motus + altitudo <= summa ? summa : motus
                + altitudo;
            maximus = motus <= maximus ? maximus : motus;
            si (k >= M)
            {
                ultimus = motus <= ultimus ? ultimus : motus;
            }
        }
        si (!(ultimus < 0.9 * maximus) || !(summa < 0.01 * maximus))
        {
            imprimere("\n    elastra %.1f Hz, %u, tarditas %.1f: motus"
                " %.4f, ultimus %.5f (%.1f)\n",
                (f64)CELERITATES[i % VIII], numerus, (f64)r.tarditas,
                maximus, ultimus, summa);
        }
        CREDO_VERUM (ultimus < 0.9 * maximus);
        CREDO_VERUM (summa < 0.01 * maximus);
        CREDO_VERUM (_apertura(&t) < 0.005);
        _claudere(&t);
    }
}


/* ==================================================
 * MORES, STATUS, FILA
 * ================================================== */

interior vacuum
_sectio_mores (
    CredoContextus* contextus)
{
                     Theatrum t;
                     Theatrum alter;
     CorporaArticulorumNumeri n;
             CorporaManubrium b;
    CorporaArticulusManubrium h;
                          i32 digesta[II];

    (vacuum)contextus;
    _aperire(&t, FALSUM);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.1f, 0.0f, 0.0f), _capsa(&t,
        0.1f, 0.1f, 0.1f), 1000.0f);
    h = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, b, _v(0.0f, 0.0f,
        0.0f), 0.0f);
    /* locus nondum paratus */
    CREDO_FALSUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus, h, FALSUM));
    CREDO_FALSUM (corpora_articulos_exactos_parare(NIHIL, t.piscina,
        I));
    CREDO_FALSUM (corpora_articulos_exactos_parare(t.mundus, t.piscina,
        ZEPHYRUM));
    CREDO_VERUM (corpora_articulos_exactos_parare(t.mundus, t.piscina,
        I));
    CREDO_FALSUM (corpora_articulos_exactos_parare(t.mundus, t.piscina,
        I));
    CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.capacitas_exactorum, I);
    CREDO_AEQUALIS_I32 (n.exacti, I);
    /* capacitas plena: alter recusatur, iteratus manet */
    b = _ponere(&t, CORPORA_MOBILE, _situs(5.0f, 0.0f, 0.0f), _capsa(&t,
        0.1f, 0.1f, 0.1f), 1000.0f);
    h = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, b, _v(5.0f, 0.1f,
        0.0f), 0.0f);
    CREDO_FALSUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus,
        t.articuli[ZEPHYRUM], FALSUM));
    CREDO_VERUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, h));
    CREDO_FALSUM (corpora_articulum_exacte_solvere(t.mundus, h, VERUM));
    corpora_articulorum_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.exacti, ZEPHYRUM);
    _claudere(&t);

    /* locus paratus sed non adhibitus nihil mutat */
    _aperire(&t, FALSUM);
    _aperire(&alter, FALSUM);
    CREDO_VERUM (corpora_articulos_exactos_parare(alter.mundus,
        alter.piscina, LXIV));
    _catenam_struere(&t, CORPORA_ARTICULUS_CARDO, XX, 10.0f, VERUM);
    _catenam_struere(&alter, CORPORA_ARTICULUS_CARDO, XX, 10.0f, VERUM);
    _currere(&t, CC);
    _currere(&alter, CC);
    digesta[ZEPHYRUM]  = corpora_digestum(t.mundus);
    digesta[I]         = corpora_digestum(alter.mundus);
    CREDO_AEQUALIS_I32 (digesta[ZEPHYRUM], digesta[I]);
    _claudere(&alter);
    _claudere(&t);
}

/* omnia genera, regimina, contactus: catena in solum cadens, pluteus,
 * anulus, impulsor, frictio, catena iterata iuxta exactam */
interior vacuum
_turbam_struere (
    Theatrum* t)
{
           CorporaSoliMores s = corpora_solum_ordinarium();
    CorporaArticulusRegimen r;
           CorporaManubrium prior = MUNDUS;
                        i32 k;

    s.solum.altitudo = -2.5f;
    CREDO_VERUM (corpora_solum_ponere(t->mundus, &s));
    _catenam_struere(t, CORPORA_ARTICULUS_GLOBUS, XX, 100.0f, VERUM);
    memset(&r, ZEPHYRUM, magnitudo(r));
    r.vis_impulsoris = 0.05f;
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_VERUM (corpora_articulum_regere(t->mundus,
            t->articuli[k], &r));
    }
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CorporaManubrium hoc = _ponere(t, CORPORA_MOBILE, _situs(0.5f
            + (f32)k, 1.0f, 2.0f), _capsa(t, 0.5f, 0.1f, 0.1f),
            1000.0f);

        t->exacte = k < IX;
        _iungere(t, k % III == II ? CORPORA_ARTICULUS_CARDO
            : k % III == I ? CORPORA_ARTICULUS_FERRUMEN
            : CORPORA_ARTICULUS_SULCUS, prior, hoc, _v((f32)k, 1.0f,
            2.0f), 0.0f);
        si (k % III == II)
        {
            r.vis_impulsoris  = 200.0f;
            r.velocitas       = 1.0f;
            CREDO_VERUM (corpora_articulum_regere(t->mundus,
                t->articuli[t->articulorum - I], &r));
        }
        alioquin si (k % III == ZEPHYRUM)
        {
            memset(&r, ZEPHYRUM, magnitudo(r));
            r.cum_finibus  = VERUM;
            r.imum         = -0.1f;
            r.summum       = 0.1f;
            r.frequentia   = 4.0f;
            r.tarditas     = 1.0f;
            CREDO_VERUM (corpora_articulum_regere(t->mundus,
                t->articuli[t->articulorum - I], &r));
            memset(&r, ZEPHYRUM, magnitudo(r));
        }
        prior = hoc;
    }
    t->exacte = VERUM;
}

interior vacuum
_sectio_status (
    CredoContextus* contextus)
{
           Theatrum  t;
           Theatrum  alter;
     memoriae_index  octeti;
          character* status;
                i32  digesta[II];

    (vacuum)contextus;
    _aperire(&t, VERUM);
    _turbam_struere(&t);
    _currere(&t, LX);
    octeti = corpora_status_magnitudo(t.mundus);
    status = (character*)piscina_allocare(t.piscina, octeti);
    CREDO_NECESSE (status != NIHIL);
    digesta[ZEPHYRUM] = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    _currere(&t, CC);
    digesta[I] = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digesta[ZEPHYRUM]);
    _currere(&t, CC);
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digesta[I]);
    _aperire(&alter, VERUM);
    CREDO_VERUM (corpora_restituere(alter.mundus, status, octeti));
    _currere(&alter, CC);
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus), digesta[I]);
    _claudere(&alter);
    /* mundus sine loco exactis: status non mentitur, recusatur */
    _aperire(&alter, FALSUM);
    digesta[ZEPHYRUM] = corpora_digestum(alter.mundus);
    CREDO_AEQUALIS_I32 (
        (i32)corpora_restitutionis_causa(alter.mundus, status, octeti),
        (i32)CORPORA_RESTITUTIO_EXACTI);
    CREDO_FALSUM (corpora_restituere(alter.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus),
        digesta[ZEPHYRUM]);
    CREDO_VERUM (corpora_articulos_exactos_parare(alter.mundus,
        alter.piscina, XXVIII));
    CREDO_FALSUM (corpora_restituere(alter.mundus, status, octeti));
    _claudere(&alter);
    _claudere(&t);
}

interior i32
_fila_currere (
    s32 operarii)
{
    Theatrum  t;
    Opifices* o = NIHIL;
         i32  digestum;
         i32  i;

    _aperire(&t, VERUM);
    _turbam_struere(&t);
    si (operarii >= ZEPHYRUM)
    {
        o = opifices_creare(operarii, t.piscina);
    }
    per (i = ZEPHYRUM; i < CCC; i++)
    {
        corpora_gradi(t.mundus, o);
    }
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
    i32 sine = _fila_currere(-I);
    s32 operarii;

    (vacuum)contextus;
    per (operarii = ZEPHYRUM; operarii <= VIII; operarii++)
    {
        CREDO_AEQUALIS_I32 (_fila_currere(operarii), sine);
    }
    si (sine != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", sine);
    }
    CREDO_AEQUALIS_I32 (sine, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "catena", _sectio_catena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pluteus", _sectio_pluteus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ratio", _sectio_ratio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anulus", _sectio_anulus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pons", _sectio_pons, NIHIL, NIHIL, NIHIL, NIHIL },
    { "onus", _sectio_onus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruptura", _sectio_ruptura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "densa", _sectio_densa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rete", _sectio_rete, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frictio", _sectio_frictio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "axis", _sectio_axis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "elastrum", _sectio_elastrum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fila", _sectio_fila, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_exacti", SECTIONES);
}
