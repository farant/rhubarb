/* probatio_corpora_regimen.c - fines, elastra, impulsores articulorum
 * (corpora_articuli.h, REGIMEN)
 *
 * Scenae: porta quae non ultra finem aperitur, ianua quam elastrum
 * claudit, rota molaris contra pondus, tollendum, situla in fune,
 * lucerna in cono. Fines celeriter tacti, initium extra fines, anguli
 * ultra semigyrum, elastra extrema, ruptura, quies, servatio, fila.
 * Anguli hic ex sitibus corporum numerantur, non ex articulo. bita:
 * digestum fixum.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_articuli.h"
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

#define SEMEN                0x2E61u
#define GRAVITAS             9.81
#define BITORUM_DIGESTUM     0xC331A790u
#define CORPORA_THEATRI      CXXVIII
#define ARTICULI_THEATRI     CXXVIII
#define SOLIDA               LXIV
#define TOLERANTIA_LOCI      0.005
#define TOLERANTIA_ANGULI    0.01
#define PI_F                 3.14159265358979

nomen structura {
             Piscina* piscina;
       CorporaMundus* mundus;
    CorporaManubrium  corpora[CORPORA_THEATRI];
                 i32  numerus;
     CorporaConvexum  solida[SOLIDA];
                 i32  solidorum;
} Theatrum;

/* angulus corporis circa axem mundi, gyris additis */
nomen structura {
    f64 angulus;
    f64 prior;
} Numerator;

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

/* ordo quo argumenta aestimantur compilatori liber est: sortes singulae
 * igitur, ne mundus a compilatore pendeat. Redde: -0.5 .. 0.5 */
interior StereometriaVector
_fortuitus (
    Sors* s)
{
    f32 x = sors_f32(s) - 0.5f;
    f32 y = sors_f32(s) - 0.5f;
    f32 z = sors_f32(s) - 0.5f;

    redde _v(x, y, z);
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
         b32  cum_solo,
         b32  cum_pondere)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
        CorporaMores m = corpora_mores_ordinarii();
    CorporaSoliMores s = corpora_solum_ordinarium();

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora  = CORPORA_THEATRI;
    c.formae   = CORPORA_THEATRI * II;
    c.tactus   = MXXIV;
    c.convexa  = SOLIDA;
    c.eventus  = CORPORA_THEATRI;
    si (!cum_pondere)
    {
        m.gravitas = _v(0.0f, 0.0f, 0.0f);
    }
    t->piscina = piscina_generare_dynamicum("probatio_corpora_regimen",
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
       StereometriaVector  axis)
{
        CorporaArticulusMores s = corpora_articulus_ordinarius(genus);
    CorporaArticulusManubrium h;

    s.a        = a;
    s.b        = b;
    s.locus    = locus;
    s.locus_b  = _locus(t, b);
    s.axis     = axis;
    s.cum_axe  = VERUM;
    h          = corpora_articulum_addere(t->mundus, &s);
    CREDO_VERUM (h.generatio != ZEPHYRUM);
    redde h;
}

interior CorporaArticulusRegimen
_liberum (vacuum)
{
    CorporaArticulusRegimen r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    redde r;
}

interior CorporaArticulusRegimen
_fines (
    f32 imum,
    f32 summum)
{
    CorporaArticulusRegimen r = _liberum();

    r.cum_finibus  = VERUM;
    r.imum         = imum;
    r.summum       = summum;
    redde r;
}

interior CorporaArticulusRegimen
_elastrum (
    f32 frequentia,
    f32 tarditas,
    f32 petitum)
{
    CorporaArticulusRegimen r = _liberum();

    r.frequentia  = frequentia;
    r.tarditas    = tarditas;
    r.petitum     = petitum;
    redde r;
}

interior CorporaArticulusRegimen
_impulsor (
    f32 velocitas,
    f32 vis)
{
    CorporaArticulusRegimen r = _liberum();

    r.velocitas       = velocitas;
    r.vis_impulsoris  = vis;
    redde r;
}

interior vacuum
_regere (
                     Theatrum* t,
    CorporaArticulusManubrium  h,
      CorporaArticulusRegimen  r)
{
    CREDO_VERUM (corpora_articulum_regere(t->mundus, h, &r));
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

/* angulus circa y (axis II) aut z (axis III) corporis quod sic solum
 * vertitur */
interior vacuum
_numerare (
     constans Theatrum* t,
      CorporaManubrium  h,
                   i32  axis,
             Numerator* n)
{
    StereometriaVector x = stereometria_quaternio_vertere(corpora_situs(
        t->mundus, h).versio, _v(1.0f, 0.0f, 0.0f));
                   f64 novus = axis == II ? atan2(-(f64)x.z, (f64)x.x)
                       : atan2((f64)x.y, (f64)x.x);
                   f64 d = novus - n->prior;

    d           -= 2.0 * PI_F * floor(d / (2.0 * PI_F) + 0.5);
    n->angulus  += d;
    n->prior    = novus;
}

/* porta in margine suspensa, axis y; sola in mundo */
interior CorporaManubrium
_portam_ponere (
                     Theatrum* t,
    CorporaArticulusManubrium* h)
{
    CorporaManubrium porta = _ponere(t, CORPORA_MOBILE, _situs(0.6f,
        1.0f, 0.0f), _capsa(t, 0.6f, 0.9f, 0.05f), 500.0f);

    *h = _iungere(t, CORPORA_ARTICULUS_CARDO, MUNDUS, porta, _v(0.0f,
        1.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    redde porta;
}

interior vacuum
_portam_vertere (
             Theatrum* t,
     CorporaManubrium  porta,
                  f32  celeritas)
{
         CorporaSitus s = corpora_situs(t->mundus, porta);
   StereometriaVector w = _v(0.0f, celeritas, 0.0f);

    corpora_velocitatem_ponere(t->mundus, porta, stereometria_crux(w,
        s.positio), w);
}


/* ==================================================
 * FINES
 * ================================================== */

/* porta quibuslibet velocitatibus in finem it: non transit, non
 * resilit, energia numquam crescit */
interior vacuum
_sectio_porta (
    CredoContextus* contextus)
{
    hic_manens constans f32 CELERITATES[] = { 1.0f, -3.0f, 10.0f,
        -25.0f, 45.0f };
    i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < V; k++)
    {
                         Theatrum t;
        CorporaArticulusManubrium h;
                 CorporaManubrium porta;
                        Numerator n = { 0.0, 0.0 };
                              f64 prior;
                              f64 infimus  = 0.0;
                              f64 summus   = 0.0;
                              f64 retro    = 0.0;
                              b32 tactus   = FALSUM;
                              i32 i;

        _aperire(&t, FALSUM, VERUM);
        porta = _portam_ponere(&t, &h);
        _regere(&t, h, _fines(-0.4f, 1.7f));
        _portam_vertere(&t, porta, CELERITATES[k]);
        prior = _motus(&t, porta);
        per (i = ZEPHYRUM; i < 240u; i++)
        {
            f64 e;

            _currere(&t, I);
            _numerare(&t, porta, II, &n);
            infimus  = n.angulus < infimus ? n.angulus : infimus;
            summus   = n.angulus > summus ? n.angulus : summus;
            e        = _motus(&t, porta);
            CREDO_VERUM (e <= prior * 1.002 + 1.0e-3);
            prior   = e;
            tactus  = tactus || n.angulus > 1.69 || n.angulus < -0.39;
            si (tactus)
            {
                /* a fine recedens */
                f64 w = (f64)corpora_velocitas_angularis(t.mundus,
                    porta).y * (CELERITATES[k] > 0.0f ? -1.0 : 1.0);

                retro = w > retro ? w : retro;
            }
        }
        si (   infimus < -0.4 - TOLERANTIA_ANGULI || retro > 0.02
            || summus > 1.7 + TOLERANTIA_ANGULI)
        {
            imprimere("\n    porta %g: %.4f .. %.4f, retro %.4f\n",
                (f64)CELERITATES[k], infimus, summus, retro);
        }
        CREDO_VERUM (tactus);
        CREDO_VERUM (infimus > -0.4 - TOLERANTIA_ANGULI);
        CREDO_VERUM (summus < 1.7 + TOLERANTIA_ANGULI);
        CREDO_VERUM (retro < 0.02);
        CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, n.angulus,
            0.001);
        CREDO_VERUM (corpora_quiescit(t.mundus, porta));
        _claudere(&t);
    }
}

/* duo corpora in spatio, cardo obliquus: fines relativi sunt */
interior vacuum
_sectio_relativa (
    CredoContextus* contextus)
{
                     Theatrum t;
                         Sors s;
             CorporaManubrium a;
             CorporaManubrium b;
    CorporaArticulusManubrium h[II];
       CorporaArticulusStatus status;
                          i32 genus;
                          i32 i;

    (vacuum)contextus;
    per (genus = ZEPHYRUM; genus < II; genus++)
    {
        f64 excessus = 0.0;

        CREDO_GRADUS (genus == ZEPHYRUM ? "cardo" : "sulcus");
        _aperire(&t, FALSUM, FALSUM);
        a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _capsa(&t, 0.3f, 0.2f, 0.4f), 1000.0f);
        b = _ponere(&t, CORPORA_MOBILE, _situs(0.9f, 0.2f, 0.0f),
            _capsa(&t, 0.4f, 0.3f, 0.1f), 1000.0f);
        h[ZEPHYRUM] = _iungere(&t, genus == ZEPHYRUM
            ? CORPORA_ARTICULUS_CARDO : CORPORA_ARTICULUS_SULCUS, a, b,
            _v(0.45f, 0.1f, 0.0f), _v(0.3f, 0.8f, -0.2f));
        _regere(&t, h[ZEPHYRUM], _fines(-0.3f, 0.6f));
        sors_seminare(&s, SEMEN, genus);
        per (i = ZEPHYRUM; i < 600u; i++)
        {
            si (i % XX == ZEPHYRUM)
            {
                corpora_impellere(t.mundus, i % XL == ZEPHYRUM ? a : b,
                    stereometria_scalare(_fortuitus(&s), 400.0f),
                    _locus(&t, i % XL == ZEPHYRUM ? a : b));
            }
            _currere(&t, I);
            status    = _status(&t, h[ZEPHYRUM]);
            excessus  = (f64)status.cursus - 0.6 > excessus
                ? (f64)status.cursus - 0.6 : excessus;
            excessus  = -0.3 - (f64)status.cursus > excessus
                ? -0.3 - (f64)status.cursus : excessus;
        }
        si (excessus > TOLERANTIA_ANGULI)
        {
            imprimere("\n    relativa %u: %.4f\n", genus, excessus);
        }
        CREDO_VERUM (excessus < TOLERANTIA_ANGULI);
        _claudere(&t);
    }
}

/* fines ultra semigyrum: gyri utroque sensu numerantur */
interior vacuum
_sectio_gyri (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium porta;
    CorporaArticulusManubrium h;
                    Numerator n = { 0.0, 0.0 };
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, VERUM);
    porta = _portam_ponere(&t, &h);
    _regere(&t, h, _fines(-8.0f, 11.0f));
    per (i = ZEPHYRUM; i < 1200u; i++)
    {
        si (i % 300u == ZEPHYRUM)
        {
            _portam_vertere(&t, porta, i % 600u == ZEPHYRUM ? 20.0f
                : -20.0f);
        }
        _currere(&t, I);
        _numerare(&t, porta, II, &n);
        si (i % 600u == 299u)
        {
            CREDO_F64_PROXIMUS (n.angulus, 11.0, TOLERANTIA_ANGULI);
            CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 11.0,
                TOLERANTIA_ANGULI);
        }
        si (i % 600u == 599u)
        {
            CREDO_F64_PROXIMUS (n.angulus, -8.0, TOLERANTIA_ANGULI);
            CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, -8.0,
                TOLERANTIA_ANGULI);
        }
    }
    /* finis exacte in semigyro */
    _regere(&t, h, _fines((f32)-PI_F, (f32)PI_F));
    _currere(&t, 600u);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, -PI_F,
        TOLERANTIA_ANGULI);
    CREDO_VERUM (corpora_quiescit(t.mundus, porta));
    _claudere(&t);
}

/* initium extra fines: sine saltu, sine excessu, sine velocitate
 * residua redit */
interior vacuum
_sectio_extra (
    CredoContextus* contextus)
{
    i32 genus;

    (vacuum)contextus;
    per (genus = ZEPHYRUM; genus < CORPORA_ARTICULI_GENERA; genus++)
    {
                         Theatrum t;
                 CorporaManubrium b;
        CorporaArticulusManubrium h;
           CorporaArticulusStatus s;
          CorporaArticulusRegimen r = _fines(1.0f, 1.5f);
                              f64 prior;
                              f64 maximus = 0.0;
                              i32 i;

        si (genus == (i32)CORPORA_ARTICULUS_FERRUMEN)
        {
            perge;
        }
        _aperire(&t, FALSUM, FALSUM);
        b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -0.5f, 0.0f),
            _capsa(&t, 0.2f, 0.4f, 0.3f), 800.0f);
        h = _iungere(&t, (CorporaArticulusGenus)genus, MUNDUS, b,
            _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        _regere(&t, h, r);
        prior = (f64)_status(&t, h).cursus;
        per (i = ZEPHYRUM; i < 180u; i++)
        {
            _currere(&t, I);
            s        = _status(&t, h);
            maximus  = fabs((f64)s.cursus - prior) > maximus
                ? fabs((f64)s.cursus - prior) : maximus;
            prior    = (f64)s.cursus;
            CREDO_VERUM ((f64)s.cursus < 1.0 + TOLERANTIA_ANGULI);
        }
        si (maximus > 0.075 || prior < 1.0 - TOLERANTIA_ANGULI)
        {
            imprimere("\n    extra %u: saltus %.4f, ultimus %.4f\n",
                genus, maximus, prior);
        }
        CREDO_VERUM (maximus < 0.075);
        CREDO_F64_PROXIMUS (prior, 1.0, TOLERANTIA_ANGULI);
        CREDO_VERUM (_motus(&t, b) < 1.0e-3);
        CREDO_VERUM (corpora_quiescit(t.mundus, b));
        _claudere(&t);
    }
}

/* funis: situla cadit libere donec tenditur, non resilit; laxus non
 * premit */
interior vacuum
_sectio_funis (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium situla;
    CorporaArticulusManubrium h;
                          f64 longissimus = 0.0;
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, VERUM);
    situla = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -0.3f, 0.0f),
        _capsa(&t, 0.2f, 0.2f, 0.2f), 400.0f);
    h = _iungere(&t, CORPORA_ARTICULUS_INTERVALLUM, MUNDUS, situla,
        _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    _regere(&t, h, _fines(0.0f, 2.0f));
    _currere(&t, XX);
    CREDO_F32_PROXIMUS (_locus(&t, situla).y, -0.3f - 0.545f, 0.05f);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).vis, 0.0, 1.0e-6);
    per (i = ZEPHYRUM; i < CXX; i++)
    {
        f64 l;

        _currere(&t, I);
        l            = (f64)_status(&t, h).cursus;
        longissimus  = l > longissimus ? l : longissimus;
        si (i > LX)
        {
            CREDO_VERUM (l > 2.0 - TOLERANTIA_LOCI);
        }
    }
    CREDO_VERUM (longissimus < 2.0 + TOLERANTIA_LOCI);
    CREDO_VERUM (corpora_quiescit(t.mundus, situla));
    CREDO_F64_RELATIVE ((f64)_status(&t, h).vis, 0.064 * 400.0
        * GRAVITAS, 0.02);
    /* per uncum ipsum transit et ex altera parte tenditur */
    corpora_velocitatem_ponere(t.mundus, situla, _v(0.0f, 12.0f, 0.0f),
        _v(0.0f, 0.0f, 0.0f));
    longissimus = 0.0;
    per (i = ZEPHYRUM; i < LX; i++)
    {
        f64 y;

        _currere(&t, I);
        y            = (f64)_locus(&t, situla).y;
        longissimus  = y > longissimus ? y : longissimus;
    }
    CREDO_F64_PROXIMUS (longissimus, 2.0, 0.01);
    _claudere(&t);
}

/* lucerna in cono, torsio finita; ictus vehementes */
interior vacuum
_sectio_conus (
    CredoContextus* contextus)
{
                     Theatrum t;
                         Sors s;
             CorporaManubrium b;
    CorporaArticulusManubrium h;
       CorporaArticulusStatus status;
      CorporaArticulusRegimen r       = _fines(-0.8f, 0.3f);
                          f64 conus   = 0.0;
                          f64 torsio  = 0.0;
                          f64 iudex   = 0.0;
                          f64 locus   = 0.0;
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, VERUM);
    b        = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -0.8f, 0.0f),
        _capsa(&t, 0.15f, 0.3f, 0.2f), 500.0f);
    h        = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, b,
        _v(0.0f, 0.0f, 0.0f), _v(0.0f, -1.0f, 0.0f));
    r.conus  = 0.6f;
    _regere(&t, h, r);
    sors_seminare(&s, SEMEN, II);
    per (i = ZEPHYRUM; i < 900u; i++)
    {
        StereometriaVector y;
        StereometriaVector p;
                       f64 angulus;

        si (i % XXX == ZEPHYRUM)
        {
            StereometriaVector ictus = _fortuitus(&s);

            ictus.y = 0.0f;
            corpora_impellere(t.mundus, b,
                stereometria_scalare(ictus, 300.0f),
                _v(_locus(&t, b).x + 0.15f, _locus(&t, b).y,
                _locus(&t, b).z));
        }
        _currere(&t, I);
        status = _status(&t, h);
        y        = stereometria_quaternio_vertere(corpora_situs(
            t.mundus, b).versio, _v(0.0f, 1.0f, 0.0f));
        p        = _locus(&t, b);
        angulus  = atan2(sqrt((f64)(y.x * y.x + y.z * y.z)), (f64)y.y);
        iudex    = angulus > iudex ? angulus : iudex;
        CREDO_F64_PROXIMUS ((f64)status.conus, angulus, 0.001);
        conus    = (f64)status.conus > conus ? (f64)status.conus
            : conus;
        torsio   = (f64)status.cursus - 0.3 > torsio
            ? (f64)status.cursus - 0.3 : torsio;
        torsio   = -0.8 - (f64)status.cursus > torsio
            ? -0.8 - (f64)status.cursus : torsio;
        angulus  = fabs((f64)stereometria_longitudo(p) - 0.8);
        locus    = angulus > locus ? angulus : locus;
    }
    si (   iudex > 0.6 + TOLERANTIA_ANGULI || torsio > TOLERANTIA_ANGULI
        || locus > 0.01)
    {
        imprimere("\n    conus %.4f torsio %.4f locus %.4f\n", iudex,
            torsio, locus);
    }
    CREDO_VERUM (iudex > 0.59);
    /* ictus eam circa conum rapit: directio intra subgradum mutatur */
    CREDO_VERUM (iudex < 0.6 + 2.0 * TOLERANTIA_ANGULI);
    CREDO_VERUM (torsio < TOLERANTIA_ANGULI);
    CREDO_VERUM (locus < 0.01);
    _claudere(&t);
}

/* derivata torsionis: velocitas cursus nuntiata differentia finita
 * comprobatur, etiam in cono magno */
interior vacuum
_sectio_torsio (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium b;
    CorporaArticulusManubrium h;
       CorporaArticulusStatus prior;
       CorporaArticulusStatus novus;
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, FALSUM);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _sphaera(0.4f), 500.0f);
    h = _iungere(&t, CORPORA_ARTICULUS_GLOBUS, MUNDUS, b, _v(0.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 1.0f));
    corpora_velocitatem_ponere(t.mundus, b, _v(0.0f, 0.0f, 0.0f),
        _v(1.0f, 0.4f, 0.5f));
    prior = _status(&t, h);
    per (i = ZEPHYRUM; i < C; i++)
    {
        _currere(&t, I);
        novus = _status(&t, h);
        CREDO_F64_PROXIMUS (((f64)novus.cursus - (f64)prior.cursus)
            * 60.0, 0.5 * ((f64)novus.velocitas
            + (f64)prior.velocitas), 0.01);
        prior = novus;
    }
    CREDO_VERUM ((f64)prior.conus > 1.0);
    _claudere(&t);
}


/* ==================================================
 * ELASTRA
 * ================================================== */

interior vacuum
_sectio_ianua (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium porta;
    CorporaArticulusManubrium h;
                    Numerator n        = { 0.0, 0.0 };
                          f64 prior    = 0.0;
                          i32 primus   = ZEPHYRUM;
                          i32 ultimus  = ZEPHYRUM;
                          i32 numerus  = ZEPHYRUM;
                          i32 i;

    (vacuum)contextus;
    CREDO_GRADUS ("claudit");
    _aperire(&t, FALSUM, VERUM);
    porta = _portam_ponere(&t, &h);
    _regere(&t, h, _impulsor(3.0f, 1.0e5f));
    _currere(&t, XXX);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 1.5, 0.05);
    _regere(&t, h, _elastrum(0.5f, 1.0f, 0.0f));
    per (i = ZEPHYRUM; i < 600u; i++)
    {
        _currere(&t, I);
        CREDO_VERUM ((f64)_status(&t, h).cursus > -TOLERANTIA_ANGULI);
    }
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 0.0,
        TOLERANTIA_ANGULI);
    CREDO_VERUM (corpora_quiescit(t.mundus, porta));

    /* frequentia: porta in margine suspensa vere semel per secundam */
    CREDO_GRADUS ("frequentia");
    _regere(&t, h, _elastrum(1.0f, 0.0f, 1.0f));
    per (i = I; i <= 600u; i++)
    {
        _currere(&t, I);
        _numerare(&t, porta, II, &n);
        si (prior < 1.0 && n.angulus >= 1.0)
        {
            primus   = numerus == ZEPHYRUM ? i : primus;
            ultimus  = i;
            numerus++;
        }
        prior = n.angulus;
    }
    CREDO_MAIOR_I32 (numerus, V);
    CREDO_F64_PROXIMUS ((f64)(ultimus - primus) / 60.0 / (f64)(numerus
        - I), 1.0, 0.03);
    _claudere(&t);

    /* pondus in elastro: g / omega^2 deprimitur */
    CREDO_GRADUS ("pondus");
    per (i = ZEPHYRUM; i < II; i++)
    {
        CorporaManubrium b;

        _aperire(&t, FALSUM, VERUM);
        b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f, 0.0f),
            _capsa(&t, 0.2f, 0.2f, 0.2f), 700.0f);
        h = _iungere(&t, i == ZEPHYRUM ? CORPORA_ARTICULUS_SULCUS
            : CORPORA_ARTICULUS_INTERVALLUM, MUNDUS, b, _v(0.0f, 0.0f,
            0.0f), _v(0.0f, 1.0f, 0.0f));
        _regere(&t, h, _elastrum(1.0f, 0.7f, i == ZEPHYRUM ? 0.0f
            : 1.0f));
        _currere(&t, 400u);
        CREDO_F64_PROXIMUS ((f64)_locus(&t, b).y, -1.0 - GRAVITAS
            / (4.0 * PI_F * PI_F), 0.005);
        CREDO_VERUM (corpora_quiescit(t.mundus, b));
        _claudere(&t);
    }

    /* tardissimum: lente repit nec ante metam dormit */
    CREDO_GRADUS ("lentum");
    _aperire(&t, FALSUM, VERUM);
    porta = _portam_ponere(&t, &h);
    _regere(&t, h, _elastrum(0.3f, 8.0f, 0.3f));
    _currere(&t, 3600u);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 0.3, 0.01);
    CREDO_VERUM (corpora_quiescit(t.mundus, porta));
    _claudere(&t);
}

/* omnia quae regimen accipit: energia non crescit, articulus tenet */
interior vacuum
_sectio_extrema (
    CredoContextus* contextus)
{
    hic_manens constans f32 FREQUENTIAE[] = { 0.001f, 0.5f, 10.0f,
        120.0f, 1000.0f };
    hic_manens constans f32 TARDITATES[] = { 0.0f, 1.0f, 100.0f };
                        i32 genus;
                        i32 k;
                        i32 n;

    (vacuum)contextus;
    per (genus = ZEPHYRUM; genus < III; genus++)
    {
        per (k = ZEPHYRUM; k < XV; k++)
        {
            /* moles par, X, et contraria */
            per (n = ZEPHYRUM; n < III; n++)
            {
                                 Theatrum t;
                         CorporaManubrium a;
                         CorporaManubrium b;
                CorporaArticulusManubrium h;
                                      f64 maxima = 0.0;
                                      f64 cursus = 0.0;
                                      i32 i;

                _aperire(&t, FALSUM, FALSUM);
                a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f,
                    0.0f), _capsa(&t, 0.3f, 0.2f, 0.25f), n == I
                    ? 5000.0f : 500.0f);
                b = _ponere(&t, CORPORA_MOBILE, _situs(0.9f, 0.1f,
                    0.1f), _capsa(&t, 0.4f, 0.1f, 0.2f), n == II
                    ? 5000.0f : 500.0f);
                h = _iungere(&t, genus == ZEPHYRUM
                    ? CORPORA_ARTICULUS_CARDO : genus == I
                    ? CORPORA_ARTICULUS_SULCUS
                    : CORPORA_ARTICULUS_INTERVALLUM, a, b, _v(0.3f,
                    0.0f, 0.0f), _v(0.2f, 1.0f, 0.1f));
                _regere(&t, h, _elastrum(FREQUENTIAE[k / III],
                    TARDITATES[k % III], genus == II ? 1.0f : 0.5f));
                per (i = ZEPHYRUM; i < 300u; i++)
                {
                    f64 e;
                    f64 c;

                    _currere(&t, I);
                    e       = _motus(&t, a) + _motus(&t, b);
                    c       = fabs((f64)_status(&t, h).cursus);
                    maxima  = e > maxima ? e : maxima;
                    cursus  = c > cursus ? c : cursus;
                    CREDO_VERUM (e >= 0.0 && e < 1.0e5);
                }
                si (cursus > (genus == II ? 1.5 : 1.1))
                {
                    imprimere("\n    extrema %u %u %u: %.3f, energia "
                        "%.1f\n", genus, k, n, cursus, maxima);
                }
                CREDO_VERUM (cursus < (genus == II ? 1.5 : 1.1));
                _claudere(&t);
            }
        }
    }
}


/* ==================================================
 * IMPULSORES
 * ================================================== */

/* rota cum pondere in margine: impulsor id attollit; debilior haeret */
interior vacuum
_sectio_rota (
    CredoContextus* contextus)
{
    f64 momentum = 0.0;
    i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < III; k++)
    {
                         Theatrum t;
                 CorporaManubrium rota;
        CorporaArticulusManubrium h;
                     CorporaForma pondus  = _sphaera(0.2f);
                   CorporaMateria m       = corpora_materia_ordinaria();
                     CorporaSitus addita  = _situs(1.0f, 0.0f, 0.0f);
                        Numerator n       = { 0.0, 0.0 };
                              i32 i;

        CREDO_GRADUS (k == ZEPHYRUM ? "vacua" : k == I ? "onusta"
            : "debilis");
        _aperire(&t, FALSUM, VERUM);
        rota = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _capsa(&t, 0.8f, 0.8f, 0.15f), 300.0f);
        si (k > ZEPHYRUM)
        {
            m.densitas = 1000.0f;
            CREDO_VERUM (corpora_formam_addere(t.mundus, rota, &pondus,
                &addita, &m));
        }
        momentum = 4.0 / 3.0 * PI_F * 0.008 * 1000.0 * GRAVITAS;
        h = _iungere(&t, CORPORA_ARTICULUS_CARDO, MUNDUS, rota, _v(0.0f,
            0.0f, 0.0f), _v(0.0f, 0.0f, 1.0f));
        _regere(&t, h, _impulsor(2.0f, (f32)(k == II ? 0.5 * momentum
            : k == I ? 2.0 * momentum : 400.0)));
        per (i = ZEPHYRUM; i < 900u; i++)
        {
            _currere(&t, I);
            _numerare(&t, rota, III, &n);
            si (k == II)
            {
                /* aequilibrium 60 gradibus infra horizontem; momentum
                 * dimidium eam numquam circumagit */
                CREDO_VERUM (n.angulus < 0.01 && n.angulus > -1.95);
            }
            si (k < II && i > CXX)
            {
                CREDO_F64_PROXIMUS ((f64)_status(&t, h).velocitas, 2.0,
                    0.05);
            }
        }
        CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, n.angulus,
            0.001);
        CREDO_FALSUM (corpora_quiescit(t.mundus, rota) && k < II);
        si (k < II)
        {
            CREDO_VERUM (n.angulus > 27.0);
        }
        _claudere(&t);
    }
}

/* tollendum: capsam in fastigium fert, ibi dormit; pondus legitur */
interior vacuum
_sectio_tollendum (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium tabula;
             CorporaManubrium capsa;
    CorporaArticulusManubrium h;
      CorporaArticulusRegimen r;
                          f64 pondus;

    (vacuum)contextus;
    _aperire(&t, VERUM, VERUM);
    tabula = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.2f, 0.0f),
        _capsa(&t, 1.0f, 0.1f, 1.0f), 300.0f);
    capsa  = _ponere(&t, CORPORA_MOBILE, _situs(0.3f, 0.6f, 0.1f),
        _capsa(&t, 0.3f, 0.3f, 0.3f), 400.0f);
    pondus = ((f64)corpora_moles(t.mundus, tabula).moles
        + (f64)corpora_moles(t.mundus, capsa).moles) * GRAVITAS;
    h      = _iungere(&t, CORPORA_ARTICULUS_SULCUS, MUNDUS, tabula,
        _v(0.0f, 0.2f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    r                 = _fines(0.0f, 3.0f);
    r.velocitas       = 1.0f;
    r.vis_impulsoris  = (f32)(1.5 * pondus);
    _regere(&t, h, r);
    _currere(&t, CXX);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).velocitas, 1.0, 0.01);
    CREDO_F64_RELATIVE ((f64)_status(&t, h).vis_impulsoris, pondus,
        0.03);
    _currere(&t, 240u);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 3.0,
        TOLERANTIA_LOCI);
    /* in fine: impulsor tenet, contra finem non premit */
    CREDO_F64_RELATIVE ((f64)_status(&t, h).vis, pondus, 0.03);
    CREDO_F64_RELATIVE ((f64)_status(&t, h).vis_impulsoris, pondus,
        0.03);
    CREDO_VERUM (corpora_quiescit(t.mundus, tabula));
    CREDO_VERUM (corpora_quiescit(t.mundus, capsa));
    CREDO_F32_PROXIMUS (_locus(&t, capsa).y, 3.6f, 0.03f);

    /* idem regimen non excitat, aliud excitat */
    _regere(&t, h, r);
    CREDO_VERUM (corpora_quiescit(t.mundus, tabula));
    r.velocitas = -1.0f;
    _regere(&t, h, r);
    CREDO_FALSUM (corpora_quiescit(t.mundus, tabula));
    CREDO_FALSUM (corpora_quiescit(t.mundus, capsa));
    _currere(&t, 300u);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 0.0, 0.01);
    CREDO_VERUM (corpora_quiescit(t.mundus, tabula));

    /* debile pondus non movet */
    r.velocitas       = 1.0f;
    r.vis_impulsoris  = (f32)(0.8 * pondus);
    _regere(&t, h, r);
    _currere(&t, CC);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).cursus, 0.0, 0.01);
    CREDO_VERUM (corpora_quiescit(t.mundus, tabula));
    _claudere(&t);
}

/* frictio portam sistit; impulsor lentissimus tamen movet */
interior vacuum
_sectio_frictio (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium porta;
    CorporaArticulusManubrium h;
                          f64 angulus;
                          f64 inertia;
                          i32 k;

    (vacuum)contextus;
    _aperire(&t, FALSUM, VERUM);
    porta = _portam_ponere(&t, &h);
    /* sine frictione numquam dormit */
    _portam_vertere(&t, porta, 2.0f);
    _currere(&t, 600u);
    CREDO_FALSUM (corpora_quiescit(t.mundus, porta));
    _portam_vertere(&t, porta, 2.0f);
    inertia = _motus(&t, porta) / 2.0;
    angulus = (f64)_status(&t, h).cursus;
    _regere(&t, h, _impulsor(0.0f, (f32)inertia));
    angulus  = (f64)_status(&t, h).cursus - angulus;
    CREDO_F64_PROXIMUS (angulus, 0.0, 1.0e-6);
    /* retardatio 1 rad / s^2: post secundas duas stat */
    _currere(&t, LX);
    CREDO_F64_PROXIMUS (fabs((f64)_status(&t, h).velocitas), 1.0, 0.03);
    _currere(&t, C);
    CREDO_F64_PROXIMUS ((f64)_status(&t, h).velocitas, 0.0, 1.0e-4);
    CREDO_VERUM (corpora_quiescit(t.mundus, porta));

    per (k = ZEPHYRUM; k < II; k++)
    {
        angulus = (f64)_status(&t, h).cursus;
        _regere(&t, h, _impulsor(k == ZEPHYRUM ? 0.01f : -0.01f,
            1000.0f));
        _currere(&t, 1200u);
        CREDO_FALSUM (corpora_quiescit(t.mundus, porta));
        CREDO_F64_PROXIMUS (fabs((f64)_status(&t, h).cursus - angulus),
            0.2, 0.01);
    }
    _claudere(&t);
}


/* ==================================================
 * MORES, RUPTURA
 * ================================================== */

/* capsa ex mundo aut ex altera pendens, elastro et impulsore simul
 * acta. Redde: omnia finita manent. @celeritas: articuli in fine */
interior b32
_finite_currit (
      CorporaArticulusGenus  genus,
    CorporaArticulusRegimen  r,
                        f32  densitas,
                        f32  tempus,
                        i32  partes,
                        f32  velocitas_maxima,
                        b32  duo,
                        f64* celeritas)
{
                     Piscina* piscina = piscina_generare_dynamicum(
                         "probatio_finita", 65536u);
            CorporaCapacitas  c = corpora_capacitas_ordinaria();
                CorporaMores  m = corpora_mores_ordinarii();
       CorporaArticulusMores  s = corpora_articulus_ordinarius(genus);
              CorporaMateria  q = corpora_materia_ordinaria();
             CorporaConvexum  solida[II];
                CorporaForma  forma;
               CorporaMundus* mundus;
   CorporaArticulusManubrium  h;
      CorporaArticulusStatus  status;
                CorporaSitus  situs  = _situs(0.5f, 0.1f, 0.0f);
                         b32  bene   = VERUM;
                         i32  i;

    c.corpora           = IV;
    c.formae            = IV;
    c.tactus            = XVI;
    c.convexa           = II;
    c.eventus           = IV;
    m.tempus            = tempus;
    m.subgradus         = partes;
    m.velocitas_maxima  = velocitas_maxima;
    mundus              = corpora_creare(piscina, &c, &m);
    memset(&status, ZEPHYRUM, magnitudo(status));
    CREDO_NECESSE (mundus != NIHIL);
    CREDO_VERUM (corpora_articulos_parare(mundus, piscina, II));
    corpora_convexum_capsa(_v(0.1f, 0.1f, 0.1f), &solida[ZEPHYRUM]);
    corpora_convexum_capsa(_v(0.1f, 0.2f, 0.15f), &solida[I]);
    si (duo)
    {
        CorporaSitus origo = corpora_situs_identitas();

        s.a    = corpora_addere(mundus, CORPORA_MOBILE, &origo);
        forma  = corpora_forma_convexum(&solida[ZEPHYRUM]);
        CREDO_VERUM (corpora_formam_addere(mundus, s.a, &forma, NIHIL,
            &q));
    }
    q.densitas  = densitas;
    forma       = corpora_forma_convexum(&solida[I]);
    s.b         = corpora_addere(mundus, CORPORA_MOBILE, &situs);
    s.locus     = _v(0.2f, 0.0f, 0.0f);
    s.axis      = _v(0.3f, 1.0f, 0.2f);
    CREDO_VERUM (corpora_formam_addere(mundus, s.b, &forma, NIHIL, &q));
    h = corpora_articulum_addere(mundus, &s);
    CREDO_VERUM (corpora_articulum_regere(mundus, h, &r));
    per (i = ZEPHYRUM; bene && i < (duo ? CCXL : CXX); i++)
    {
        CorporaSitus nunc;

        corpora_gradi(mundus, NIHIL);
        nunc  = corpora_situs(mundus, s.b);
        bene  = corpora_articulum_legere(mundus, h, &status)
            && fabs((f64)status.cursus) < 1.0e20
            && (f64)status.vis < 1.0e20
            && (f64)status.momentum < 1.0e20
            && fabs((f64)nunc.positio.x) < 1.0e20
            && fabs((f64)nunc.positio.y) < 1.0e20
            && fabs((f64)nunc.versio.w) <= 1.001;
    }
    *celeritas = bene ? fabs((f64)status.velocitas) : 1.0e30;
    piscina_destruere(piscina);
    redde bene;
}

/* elastrum durum et impulsor fortis alter alterum olim augebant donec
 * numeri finiti non iam essent */
interior vacuum
_sectio_finita (
    CredoContextus* contextus)
{
    hic_manens constans f32 VIRES[III]     = { 1.0e3f, 1.0e6f,
        CORPORA_REGIMEN_VIS_MAXIMA };
    hic_manens constans f32 DENSITATES[III]  = { 0.01f, 1.0f, 1000.0f };
    hic_manens constans f32 TEMPORA[VI]    = { 0.0001f, 0.001f, 0.001f,
        0.0166666667f, 0.0166666667f, 1.0f };
    hic_manens constans i32 PARTES[VI]  = { I, I, IV, IV, LXIV, I };
                        i32 prava       = ZEPHYRUM;
                        i32 mota        = ZEPHYRUM;
                        f64 v;
                        i32 i;

    (vacuum)contextus;
    /* numerus i omnes optiones dat */
    per (i = ZEPHYRUM; i < III * III * VI * II * II * II * II; i++)
    {
                            i32 n      = i / IX;
                            i32 k      = n % VI;
                            i32 optio  = n / VI;
        CorporaArticulusRegimen r = _elastrum((optio & I) != ZEPHYRUM
            ? CORPORA_REGIMEN_FREQUENTIA_MAXIMA : 150.0f, 0.0f, 0.3f);

        r.vis_impulsoris  = VIRES[i % III];
        r.velocitas       = (optio & II) != ZEPHYRUM ? 30.0f : 0.0f;
        si ((optio & IV) != ZEPHYRUM)
        {
            r.cum_finibus  = VERUM;
            r.imum         = -0.2f;
            r.summum       = 0.4f;
        }
        prava += _finite_currit((optio & VIII) != ZEPHYRUM
            ? CORPORA_ARTICULUS_CARDO : CORPORA_ARTICULUS_SULCUS, r,
            DENSITATES[i / III % III], TEMPORA[k], PARTES[k],
            200.0f, FALSUM, &v) ? ZEPHYRUM : I;
        /* finita non sufficiunt: quod tenetur stat, quod movetur
         * velocitatem petitam non excedit. Decimae millisecundae nimis
         * breves sunt, secunda integra nimis longa */
        si (   k != ZEPHYRUM && k != V && !(v < (r.velocitas == 0.0f
            || r.cum_finibus ? 1.0 : 30.1)))
        {
            mota++;
        }
    }
    /* mundus qui velocitates immodicas sinit */
    {
        CorporaArticulusRegimen r = _elastrum(500.0f, 0.0f, 0.3f);

        r.vis_impulsoris  = 1.0e6f;
        r.velocitas       = 30.0f;
        prava += _finite_currit(CORPORA_ARTICULUS_SULCUS, r, 1000.0f,
            1.0f, I, 1.0e6f, VERUM, &v) ? ZEPHYRUM : I;
        r                 = _elastrum(1.0f, 100.0f, 0.3f);
        r.vis_impulsoris  = 3.16228e7f;
        r.velocitas       = 1000.0f;
        prava += _finite_currit(CORPORA_ARTICULUS_SULCUS, r, 10000.0f,
            1.0f, VIII, 1.0e4f, VERUM, &v) ? ZEPHYRUM : I;
        /* sine terminis impulsoris et finis haec non finita fiunt */
        r.cum_finibus  = VERUM;
        r.imum         = -0.2f;
        r.summum       = 0.4f;
        r.frequentia   = 500.0f;
        r.tarditas     = 0.1f;
        prava += _finite_currit(CORPORA_ARTICULUS_SULCUS, r, 10000.0f,
            0.25f, XVI, 200.0f, VERUM, &v) ? ZEPHYRUM : I;
        r.frequentia      = 0.001f;
        r.tarditas        = 1.0f;
        r.vis_impulsoris  = 1.0e7f;
        prava += _finite_currit(CORPORA_ARTICULUS_SULCUS, r, 10000.0f,
            0.004f, II, 1.0e6f, VERUM, &v) ? ZEPHYRUM : I;
    }
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (mota, ZEPHYRUM);
}


/* ==================================================
 * BRACHIA
 *
 * Elastrum in corpore parvo longe ab articulo: numeri finiti non
 * sufficiunt, corpus quiescere debet, et frequentia tarditasque eae
 * esse quae petitae sunt.
 * ================================================== */

nomen structura {
    f64 error;        /* maximus contra elastrum ideale, partes viae */
    f64 celeritas;    /* maxima in parte ultima */
    f64 auctus;       /* maxima distantia a meta, partes viae */
    f64 energia;      /* maximus auctus energiae, partes primae */
} Mensura;

hic_manens constans f32 FREQUENTIAE[IX]    = { 0.5f, 1.0f, 2.0f, 5.0f,
    10.0f, 15.0f, 20.0f, 30.0f, 60.0f };
hic_manens constans f32 TARDITATES[IV]  = { 0.3f, 1.0f, 3.0f, 0.0f };
hic_manens constans f32 BRACHIA[VI]    = { 0.0f, 0.25f, 0.5f, 1.0f,
    2.0f, 5.0f };

/* capsa @k in brachio longitudinis @b, elastro ex quiete acta. @lapsus:
 * gravitas per momentum inertiae, m g b / I; ZEPHYRUM si non adest */
interior Mensura
_brachium_metiri (
    CorporaArticulusGenus genus,
                      b32 duo,
                      b32 cum_pondere,
                      i32 k,
                      f32 b,
                      f32 frequentia,
                      f32 tarditas)
{
    hic_manens constans f32 LATERA[III][III]  = {
        { 0.25f, 0.25f, 0.25f }, { 0.1f, 0.6f, 0.25f },
        { 0.5f, 0.1f, 0.1f } };
                   Theatrum t;
                    Mensura m;
           CorporaManubrium a = MUNDUS;
           CorporaManubrium onus;
               CorporaMoles moles;
  CorporaArticulusManubrium h;
     CorporaArticulusStatus s;
                        f64 temporis  = 1.0 / (60.0 * 4.0);
                        f64 omega  = 6.283185307179586
                            * (f64)frequentia;
                        f64 x;
                        f64 v         = 0.0;
                        f64 meta;
                        f64 via;
                        f64 prima   = 0.0;
                        f64 minima  = 0.0;
                        f64 lapsus;
                        i32 i;
                        i32 j;

    memset(&m, ZEPHYRUM, magnitudo(m));
    _aperire(&t, FALSUM, cum_pondere);
    si (duo)
    {
        a = _ponere(&t, CORPORA_MOBILE, _situs(-b, 0.0f, 0.0f),
            _capsa(&t, LATERA[k][ZEPHYRUM], LATERA[k][I],
            LATERA[k][II]), 100.0f);
    }
    onus = _ponere(&t, CORPORA_MOBILE, _situs(b, 0.0f, 0.0f), _capsa(&t,
        LATERA[k][ZEPHYRUM], LATERA[k][I], LATERA[k][II]), 100.0f);
    h = _iungere(&t, genus, a, onus, _v(0.0f, 0.0f, 0.0f),
        genus == CORPORA_ARTICULUS_SULCUS ? _v(0.0f, 1.0f, 0.0f)
        : _v(0.0f, 0.0f, 1.0f));
    x     = (f64)_status(&t, h).cursus;
    via   = 0.2;
    meta  = x + via;
    _regere(&t, h, _elastrum(frequentia, tarditas, (f32)meta));
    moles   = corpora_moles(t.mundus, onus);
    lapsus  = cum_pondere ? GRAVITAS * (f64)moles.moles * (f64)b
        / ((f64)moles.inertia.e[VIII] + (f64)moles.moles * (f64)b
        * (f64)b) : 0.0;
    per (i = ZEPHYRUM; i < DC; i++)
    {
        f64 e;
        f64 d;

        corpora_gradi(t.mundus, NIHIL);
        si (!corpora_articulum_legere(t.mundus, h, &s))
        {
            m.error = 1.0e9;
            frange;
        }
        /* idem elastrum, solum, eisdem subgradibus */
        per (j = ZEPHYRUM; j < IV; j++)
        {
            v = (v - temporis * omega * omega * (x - meta)) / (1.0
                + 2.0 * (f64)tarditas * omega * temporis + omega * omega
                * temporis * temporis);
            x += temporis * v;
        }
        d         = fabs((f64)s.cursus - x) / via;
        m.error   = d <= m.error ? m.error : d;
        d         = fabs((f64)s.cursus - meta) / via;
        m.auctus  = d <= m.auctus ? m.auctus : d;
        d         = fabs((f64)s.velocitas);
        si (i >= D && !(d <= m.celeritas))
        {
            m.celeritas = d;
        }
        e = 0.5 * d * d + 0.5 * omega * omega * ((f64)s.cursus - meta)
            * ((f64)s.cursus - meta) + lapsus * sin((f64)s.cursus);
        si (i == ZEPHYRUM)
        {
            prima   = 0.5 * omega * omega * via * via + lapsus;
            minima  = e;
        }
        d          = (e - minima) / prima;
        m.energia  = d <= m.energia ? m.energia : d;
        minima     = e < minima ? e : minima;
    }
    _claudere(&t);
    redde m;
}

interior vacuum
_sectio_brachia (
    CredoContextus* contextus)
{
    Mensura pessima;
        i32 mota   = ZEPHYRUM;
        i32 casus_brachiorum;

    (vacuum)contextus;
    memset(&pessima, ZEPHYRUM, magnitudo(pessima));
    per (casus_brachiorum = ZEPHYRUM; casus_brachiorum < IX * IV * VI
        * III * II; casus_brachiorum++)
    {
            i32 n       = casus_brachiorum / XXXVI;
            f32 tardum  = TARDITATES[casus_brachiorum / IX % IV];
            b32 pondus  = n / XVIII != ZEPHYRUM;
        Mensura m       = _brachium_metiri(CORPORA_ARTICULUS_CARDO,
            FALSUM, pondus, n % III, BRACHIA[n / III % VI],
            FREQUENTIAE[casus_brachiorum % IX], tardum);

        si (!pondus)
        {
            pessima.error = m.error <= pessima.error ? pessima.error
                : m.error;
        }
        pessima.energia = m.energia <= pessima.energia
            ? pessima.energia : m.energia;
        si (tardum > 0.0f && !(m.celeritas < 0.02))
        {
            mota++;
        }
    }
    si (   !(pessima.error < 0.025) || !(pessima.energia < 0.02)
        || mota != ZEPHYRUM)
    {
        imprimere("\n    brachia: error %.4f energia %.4f mota %u\n",
            pessima.error, pessima.energia, mota);
    }
    CREDO_VERUM (pessima.error < 0.025);
    CREDO_VERUM (pessima.energia < 0.02);
    CREDO_AEQUALIS_I32 (mota, ZEPHYRUM);
}

/* sulcus extra centrum, intervallum, duo corpora libera */
interior vacuum
_sectio_brachia_cetera (
    CredoContextus* contextus)
{
    Mensura pessima;
        i32 i;

    (vacuum)contextus;
    memset(&pessima, ZEPHYRUM, magnitudo(pessima));
    per (i = ZEPHYRUM; i < IX * III * VI * III * III; i++)
    {
          i32 n = i / XXVII;
          i32 q = n / XVIII;
      Mensura m;

        /* centra non coniuncta: intervallum brevissimum nihil docet */
        si (q == I && n / III % VI < II)
        {
            perge;
        }
        m = _brachium_metiri(q == ZEPHYRUM ? CORPORA_ARTICULUS_SULCUS
            : q == I ? CORPORA_ARTICULUS_INTERVALLUM
            : CORPORA_ARTICULUS_CARDO, q == II, FALSUM, n % III,
            BRACHIA[n / III % VI], FREQUENTIAE[i % IX],
            TARDITATES[i / IX % III]);
        /* duorum inertia cum angulo mutatur: ideale non est */
        si (q != II)
        {
            pessima.error = m.error <= pessima.error ? pessima.error
                : m.error;
        }
        pessima.auctus     = m.auctus <= pessima.auctus ? pessima.auctus
            : m.auctus;
        pessima.celeritas  = m.celeritas <= pessima.celeritas
            ? pessima.celeritas : m.celeritas;
    }
    si (   !(pessima.error < 0.025) || !(pessima.auctus < 1.01)
        || !(pessima.celeritas < 0.02))
    {
        imprimere("\n    cetera: error %.4f auctus %.4f celeritas"
            " %.4f\n", pessima.error, pessima.auctus,
            pessima.celeritas);
    }
    CREDO_VERUM (pessima.error < 0.025);
    CREDO_VERUM (pessima.auctus < 1.01);
    CREDO_VERUM (pessima.celeritas < 0.02);
}

/* catena ubi quisque cardo elastrum habet, sine pondere: usque ad XV
 * per secundam quiescit */
interior vacuum
_sectio_brachia_catenae (
    CredoContextus* contextus)
{
    hic_manens constans f32 CELERITATES[IV]  = { 2.0f, 5.0f,
        10.0f, 15.0f };
                        i32 mota       = ZEPHYRUM;
                        i32 i;

    (vacuum)contextus;
    per (i = ZEPHYRUM; i < IV * III * III * II; i++)
    {
                  Theatrum t;
          CorporaManubrium prior    = MUNDUS;
 CorporaArticulusManubrium h[X];
                       f32 b        = 0.5f * (f32)(I << (i / XII
                           % III));
                       i32 nodi     = i / IV % III == ZEPHYRUM ? II
                           : i / IV % III == I ? IV : X;
                       f64 maxima = 0.0;
                       f64 ultima = 0.0;
                       i32 k;
                       i32 j;

        _aperire(&t, FALSUM, FALSUM);
        per (k = ZEPHYRUM; k < nodi; k++)
        {
            CorporaManubrium hoc = _ponere(&t, CORPORA_MOBILE, _situs(b
                * (f32)(k + I), 0.0f, 0.0f), _capsa(&t, 0.1f, 0.1f,
                0.1f), i / XXXVI != ZEPHYRUM && k == nodi - I
                ? 10000.0f : 1000.0f);

            h[k] = _iungere(&t, CORPORA_ARTICULUS_CARDO, prior, hoc,
                _v(b * (f32)k, 0.0f, 0.0f), _v(0.0f, 0.0f, 1.0f));
            _regere(&t, h[k], _elastrum(CELERITATES[i % IV], 1.0f,
                0.1f));
            prior = hoc;
        }
        per (j = ZEPHYRUM; j < MCC; j++)
        {
            corpora_gradi(t.mundus, NIHIL);
            per (k = ZEPHYRUM; k < nodi; k++)
            {
                CorporaArticulusStatus s;
                                   f64 v;

                v = corpora_articulum_legere(t.mundus, h[k], &s)
                    ? fabs((f64)s.velocitas) : 1.0e9;

                si (j < CC)
                {
                    maxima = v <= maxima ? maxima : v;
                }
                alioquin si (j > M)
                {
                    ultima = v <= ultima ? ultima : v;
                }
            }
        }
        si (!(ultima < 0.1 * maxima))
        {
            mota++;
            imprimere("\n    catena %u: %.4f, primo %.4f\n", i, ultima,
                maxima);
        }
        _claudere(&t);
    }
    CREDO_AEQUALIS_I32 (mota, ZEPHYRUM);
}


/* capsa parva in cono longe ab ancora iacet; impulsor rapidissimus non
 * plus vis dat quam velocitas mundi poscit */
interior vacuum
_sectio_brachia_reliqua (
    CredoContextus* contextus)
{
                   Theatrum t;
      CorporaArticulusMores s = corpora_articulus_ordinarius(
          CORPORA_ARTICULUS_GLOBUS);
    CorporaArticulusRegimen r = _liberum();
  CorporaArticulusManubrium h;
     CorporaArticulusStatus status;
                        i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, VERUM);
    s.b = _ponere(&t, CORPORA_MOBILE, _situs(2.0f, 0.0f, 0.0f),
        _capsa(&t, 0.25f, 0.25f, 0.25f), 100.0f);
    s.axis     = _v(1.0f, 0.0f, 0.0f);
    s.cum_axe  = VERUM;
    h          = corpora_articulum_addere(t.mundus, &s);
    r.conus    = 0.3f;
    _regere(&t, h, r);
    per (i = ZEPHYRUM; i < DC; i++)
    {
        _currere(&t, I);
    }
    status = _status(&t, h);
    CREDO_VERUM (fabs((f64)status.conus - 0.3) < 0.01);
    CREDO_VERUM (stereometria_longitudo(stereometria_subtrahere(
        status.locus_b, status.locus_a)) < 0.001);
    CREDO_VERUM (stereometria_longitudo(corpora_velocitas(t.mundus,
        s.b)) < 0.01);
    /* momentum quod pondus in brachio tenet: m g b cos */
    CREDO_VERUM (fabs((f64)status.momentum / (12.5 * GRAVITAS * 2.0
        * cos(0.3)) - 1.0) < 0.05);
    _claudere(&t);

    _aperire(&t, FALSUM, FALSUM);
    s.b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
        _capsa(&t, 0.25f, 0.25f, 0.25f), 8.0f);
    h = _iungere(&t, CORPORA_ARTICULUS_SULCUS, MUNDUS, s.b, _v(0.0f,
        0.0f, 0.0f), _v(1.0f, 0.0f, 0.0f));
    _regere(&t, h, _impulsor(1.0e4f, CORPORA_REGIMEN_VIS_MAXIMA));
    _currere(&t, I);
    /* 1 kg, bis 200 m/s, CCXL subgradus per secundam */
    CREDO_VERUM (fabs((f64)_status(&t, h).vis_impulsoris) < 1.01
        * 400.0 * 240.0);
    _claudere(&t);
}

interior vacuum
_sectio_mores (
    CredoContextus* contextus)
{
                     Theatrum t;
             CorporaManubrium b;
    CorporaArticulusManubrium h[CORPORA_ARTICULI_GENERA];
    CorporaArticulusManubrium vetus;
      CorporaArticulusRegimen r;
      CorporaArticulusRegimen lecta;
                          i32 digestum;
                          i32 digesta[II];
                          i32 i;

    (vacuum)contextus;
    _aperire(&t, FALSUM, FALSUM);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f, 0.0f),
        _sphaera(0.3f), 500.0f);
    per (i = ZEPHYRUM; i < CORPORA_ARTICULI_GENERA; i++)
    {
        h[i] = _iungere(&t, (CorporaArticulusGenus)i, MUNDUS, b,
            _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    }
    digestum = corpora_digestum(t.mundus);

#define LICET(genus, regimen, exspectatum) \
    r = regimen; \
    CREDO_AEQUALIS_I32 ((i32)corpora_articulum_regere(t.mundus, \
        h[genus], &r), (i32)(exspectatum))

    CREDO_GRADUS ("recusata nihil mutant");
    LICET(CORPORA_ARTICULUS_FERRUMEN, _fines(0.0f, 1.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_FERRUMEN, _elastrum(1.0f, 1.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_GLOBUS, _elastrum(1.0f, 1.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_GLOBUS, _impulsor(1.0f, 1.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_INTERVALLUM, _impulsor(1.0f, 1.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_INTERVALLUM, _fines(-1.0f, 1.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_INTERVALLUM, _elastrum(1.0f, 0.0f, -1.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _fines(1.0f, 0.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _fines(0.0f, 1.0e5f), FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _elastrum(1.0e-4f, 0.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _elastrum(2000.0f, 0.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _elastrum(1.0f, -1.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _elastrum(1.0f, 101.0f, 0.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _impulsor(1.0f, -1.0f), FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _impulsor((f32)sqrt(-1.0), 1.0f),
        FALSUM);
    LICET(CORPORA_ARTICULUS_SULCUS, _impulsor(1.0f, (f32)HUGE_VAL),
        FALSUM);
    LICET(CORPORA_ARTICULUS_SULCUS, _impulsor(1.0f, 1.01f
        * CORPORA_REGIMEN_VIS_MAXIMA), FALSUM);
    LICET(CORPORA_ARTICULUS_CARDO, _impulsor(1.0f, 1.01f
        * CORPORA_REGIMEN_VIS_MAXIMA), FALSUM);
    r        = _liberum();
    r.conus  = 0.5f;
    CREDO_FALSUM (corpora_articulum_regere(t.mundus,
        h[CORPORA_ARTICULUS_CARDO], &r));
    r.conus = 0.001f;
    CREDO_FALSUM (corpora_articulum_regere(t.mundus,
        h[CORPORA_ARTICULUS_GLOBUS], &r));
    r.conus = 3.2f;
    CREDO_FALSUM (corpora_articulum_regere(t.mundus,
        h[CORPORA_ARTICULUS_GLOBUS], &r));
    CREDO_FALSUM (corpora_articulum_regere(t.mundus,
        h[CORPORA_ARTICULUS_CARDO], NIHIL));
    CREDO_FALSUM (corpora_articulum_regere(NIHIL,
        h[CORPORA_ARTICULUS_CARDO], &r));
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digestum);

    CREDO_GRADUS ("liberum articulo libero nihil est");
    LICET(CORPORA_ARTICULUS_CARDO, _liberum(), VERUM);
    LICET(CORPORA_ARTICULUS_FERRUMEN, _liberum(), VERUM);
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digestum);

    CREDO_GRADUS ("legitur, tollitur");
    LICET(CORPORA_ARTICULUS_CARDO, _fines(-1.0f, 0.5f), VERUM);
    CREDO_INAEQUALITAS_I32 (corpora_digestum(t.mundus), digestum);
    CREDO_VERUM (corpora_articuli_regimen(t.mundus,
        h[CORPORA_ARTICULUS_CARDO], &lecta));
    CREDO_VERUM (lecta.cum_finibus && lecta.imum == -1.0f
        && lecta.summum == 0.5f);
    CREDO_FALSUM (corpora_articuli_regimen(t.mundus,
        h[CORPORA_ARTICULUS_CARDO], NIHIL));
    vetus = h[CORPORA_ARTICULUS_CARDO];
    CREDO_VERUM (corpora_articulum_tollere(t.mundus, vetus));
    CREDO_FALSUM (corpora_articulum_regere(t.mundus, vetus, &r));
    CREDO_FALSUM (corpora_articuli_regimen(t.mundus, vetus, &lecta));
    CREDO_VERUM (corpora_sani(t.mundus));
    /* locus idem, articulus novus: liber est */
    vetus = _iungere(&t, CORPORA_ARTICULUS_CARDO, MUNDUS, b, _v(0.0f,
        0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    CREDO_VERUM (corpora_articuli_regimen(t.mundus, vetus, &lecta));
    CREDO_FALSUM (lecta.cum_finibus);
    corpora_vacare(t.mundus);
    CREDO_VERUM (corpora_sani(t.mundus));
#undef LICET
    _claudere(&t);

    /* intervallum: laxum, deinde iterum rigidum eadem longitudine */
    CREDO_GRADUS ("rigidum redit");
    _aperire(&t, FALSUM, VERUM);
    b     = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, -1.0f, 0.0f),
        _sphaera(0.3f), 500.0f);
    vetus = _iungere(&t, CORPORA_ARTICULUS_INTERVALLUM, MUNDUS, b,
        _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
    _regere(&t, vetus, _fines(0.0f, 1.3f));
    _currere(&t, C);
    CREDO_F32_PROXIMUS (_locus(&t, b).y, -1.3f, 0.005f);
    _regere(&t, vetus, _liberum());
    _currere(&t, C);
    CREDO_F32_PROXIMUS (_locus(&t, b).y, -1.0f, 0.005f);
    _claudere(&t);

    /* quod tollitur statim desinit, cetera manent */
    CREDO_GRADUS ("pars tollitur");
    per (i = ZEPHYRUM; i < II; i++)
    {
        _aperire(&t, FALSUM, VERUM);
        b     = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _sphaera(0.3f), 500.0f);
        vetus = _iungere(&t, CORPORA_ARTICULUS_SULCUS, MUNDUS, b,
            _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        r                 = _fines(-9.0f, 9.0f);
        r.frequentia      = i == ZEPHYRUM ? 5.0f : 0.0f;
        r.tarditas        = 1.0f;
        r.vis_impulsoris  = i == ZEPHYRUM ? 0.0f : 1.0e4f;
        _regere(&t, vetus, r);
        _currere(&t, C);
        CREDO_F32_PROXIMUS (_locus(&t, b).y, 0.0f, 0.02f);
        _regere(&t, vetus, _fines(-9.0f, 9.0f));
        _currere(&t, LX);
        CREDO_F32_PROXIMUS (_locus(&t, b).y, -4.93f, 0.05f);
        _claudere(&t);
    }

    /* mundus vacuatus regiminis non meminit */
    CREDO_GRADUS ("vacatio");
    per (i = ZEPHYRUM; i < II; i++)
    {
        _aperire(&t, FALSUM, VERUM);
        b     = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _sphaera(0.3f), 500.0f);
        vetus = _iungere(&t, CORPORA_ARTICULUS_SULCUS, MUNDUS, b,
            _v(0.0f, 0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f));
        si (i == I)
        {
            _regere(&t, vetus, _fines(-9.0f, 9.0f));
        }
        corpora_vacare(t.mundus);
        digesta[i] = corpora_digestum(t.mundus);
        _claudere(&t);
    }
    CREDO_AEQUALIS_I32 (digesta[I], digesta[ZEPHYRUM]);
}

/* vires regiminis in rupturam numerantur */
interior vacuum
_sectio_ruptura (
    CredoContextus* contextus)
{
    i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < VI; k++)
    {
                         Theatrum t;
                 CorporaManubrium b;
        CorporaArticulusManubrium h;
            CorporaArticulusMores m;
          CorporaArticulusRegimen r;
         CorporaArticulorumNumeri n;
                              f32 finis;

        /* paria: tenet; imparia: rumpitur */
        CREDO_GRADUS (k < II ? "finis" : k < IV ? "impulsor"
            : "elastrum");
        _aperire(&t, FALSUM, FALSUM);
        b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.0f, 0.0f),
            _capsa(&t, 0.5f, 0.5f, 0.5f), 100.0f);
        m    = corpora_articulus_ordinarius(k < II
            ? CORPORA_ARTICULUS_CARDO : CORPORA_ARTICULUS_SULCUS);
        m.b  = b;
        /* finis: I omega / tempus = 100/6 . 3 . 60 = 3000 N m;
         * impulsor: 500 N; elastrum: m omega^2 x circa 1700 N */
        finis = k == ZEPHYRUM ? 3300.0f : k == I ? 2700.0f
            : k == II ? 550.0f : k == III ? 450.0f
            : k == IV ? 2100.0f : 800.0f;
        si (k < II)
        {
            m.momentum_maximum = finis;
        }
        alioquin
        {
            m.vis_maxima = finis;
        }
        h = corpora_articulum_addere(t.mundus, &m);
        r = k < II ? _fines(-0.5f, 0.5f) : k < IV ? _impulsor(1.0e4f,
            500.0f) : _elastrum(1.0f, 0.0f, 0.43f);
        _regere(&t, h, r);
        si (k < II)
        {
            corpora_velocitatem_ponere(t.mundus, b, _v(0.0f, 0.0f,
                0.0f), _v(0.0f, 3.0f, 0.0f));
        }
        _currere(&t, XL);
        corpora_articulorum_numeri(t.mundus, &n);
        CREDO_AEQUALIS_I32 (n.rupti, k % II);
        _claudere(&t);
    }
}


/* ==================================================
 * SERVARE, FILA, BITA
 * ================================================== */

/* omnia genera regiminis simul, corpora se tangentia */
interior vacuum
_turbam_struere (
    Theatrum* t)
{
    Sors s;
     i32 i;

    sors_seminare(&s, (i64)SEMEN, III);
    per (i = ZEPHYRUM; i < XXX; i++)
    {
                              f32 x = (f32)(i % VI) * 1.6f - 4.0f;
                              f32 z = (f32)(i / VI) * 1.6f - 3.0f;
                 CorporaManubrium a = _ponere(t, CORPORA_MOBILE,
                     _situs(x, 1.0f + sors_f32(&s), z), _capsa(t, 0.3f,
                     0.2f, 0.3f), 600.0f);
                 CorporaManubrium b = _ponere(t, CORPORA_MOBILE,
                     _situs(x + 0.8f, 1.0f + sors_f32(&s), z),
                     _capsa(t, 0.3f, 0.3f, 0.2f), 400.0f);
        CorporaArticulusManubrium h;
            CorporaArticulusGenus genus = i % IV == ZEPHYRUM
                ? CORPORA_ARTICULUS_CARDO : i % IV == I
                ? CORPORA_ARTICULUS_SULCUS : i % IV == II
                ? CORPORA_ARTICULUS_INTERVALLUM
                : CORPORA_ARTICULUS_GLOBUS;
          CorporaArticulusRegimen r = _fines(i % IV == II ? 0.3f
              : -0.5f, 1.2f);

        h = _iungere(t, genus, a, b, _v(x + 0.4f, 1.3f, z),
            stereometria_addere(_v(0.5f, 1.0f, 0.5f), _fortuitus(&s)));
        si (genus == CORPORA_ARTICULUS_GLOBUS)
        {
            r.conus = 0.7f;
        }
        alioquin si (i % III == ZEPHYRUM)
        {
            r.frequentia  = 2.0f;
            r.tarditas    = 0.3f;
            r.petitum     = 0.6f;
        }
        si (   (genus == CORPORA_ARTICULUS_CARDO
            || genus == CORPORA_ARTICULUS_SULCUS) && i % III != I)
        {
            r.vis_impulsoris  = 300.0f;
            r.velocitas       = i % V == ZEPHYRUM ? 0.0f : 1.5f;
        }
        _regere(t, h, r);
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
               i32  digesta[II];
               i32  k;

    (vacuum)contextus;
    _aperire(&t, VERUM, VERUM);
    _turbam_struere(&t);
    _currere(&t, XC);
    octeti = corpora_status_magnitudo(t.mundus);
    status = (character*)piscina_allocare(t.piscina, octeti);
    CREDO_NECESSE (status != NIHIL);
    digesta[ZEPHYRUM] = corpora_digestum(t.mundus);
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    _currere(&t, CC);
    digesta[I] = corpora_digestum(t.mundus);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        CREDO_VERUM (corpora_tollere(t.mundus, t.corpora[k * III]));
    }
    _currere(&t, X);
    CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digesta[ZEPHYRUM]);
    _currere(&t, CC);
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digesta[I]);
    _aperire(&alter, VERUM, VERUM);
    CREDO_VERUM (corpora_restituere(alter.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus),
        digesta[ZEPHYRUM]);
    _currere(&alter, CC);
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus), digesta[I]);
    /* ultimus octetus regiminis est */
    status[octeti - I] ^= I;
    CREDO_FALSUM (corpora_restituere(alter.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(alter.mundus), digesta[I]);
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

    _aperire(&t, VERUM, VERUM);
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
    { "porta", _sectio_porta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "relativa", _sectio_relativa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gyri", _sectio_gyri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extra", _sectio_extra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "funis", _sectio_funis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conus", _sectio_conus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "torsio", _sectio_torsio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ianua", _sectio_ianua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extrema", _sectio_extrema, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rota", _sectio_rota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tollendum", _sectio_tollendum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frictio", _sectio_frictio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finita", _sectio_finita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "brachia", _sectio_brachia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "brachia cetera", _sectio_brachia_cetera, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "brachia catenae", _sectio_brachia_catenae, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "brachia reliqua", _sectio_brachia_reliqua, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ruptura", _sectio_ruptura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fila", _sectio_fila, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_regimen", SECTIONES);
}
