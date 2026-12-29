/* probatio_corpora.c - mundus corporum rigidorum (corpora.h)
 *
 * Scenae sine fenestra: casus liber, strues decem capsarum, gravis
 * super levem, clivus, tesserae cadentes, pyramis, acervus mixtus,
 * volutatio, resultus, rotatio libera, celeria contra murum tenuem,
 * fulcrum sublatum, ductum, eventus, capacitates, servatio, fila.
 * bita: digesta statuum post cursus longos fixa.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "corpora_tactus.h"
#include "credo.h"
#include "opifices.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN                0xC0F0u
#define GRAVITAS             9.81f
#define BITORUM_DIGESTUM     0xB0667671u
#define CORPORA_THEATRI      CCLVI
#define GRADUS_SECUNDAE      LX

/* mundus cum corporibus ordine additis; solum: index ZEPHYRUM */
nomen structura {
          Piscina* piscina;
    CorporaMundus* mundus;
 CorporaManubrium  corpora[CORPORA_THEATRI];
              i32  numerus;
     CorporaForma  formae[CORPORA_THEATRI];
  CorporaConvexum  solida[XVI];
              i32  solidorum;
} Theatrum;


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

/* rotatio cuius tangens dimidii anguli est longitudo @axis: sine
 * functionibus systematis, ergo ubique eadem bita */
interior StereometriaQuaternio
_rotatio (
    StereometriaVector axis)
{
    StereometriaQuaternio q;

    q.x = axis.x;
    q.y = axis.y;
    q.z = axis.z;
    q.w = 1.0f;
    redde stereometria_quaternio_normalizare(q);
}

interior CorporaMateria
_materia (
    f32 densitas,
    f32 frictio,
    f32 resultus,
    f32 volutatio)
{
    CorporaMateria m;

    m.densitas   = densitas;
    m.frictio    = frictio;
    m.resultus   = resultus;
    m.volutatio  = volutatio;
    redde m;
}

/* corpus unius formae additum; index in theatro */
interior i32
_ponere (
                   Theatrum* t,
       CorporaCorporisGenus  genus,
               CorporaSitus  situs,
               CorporaForma  forma,
    constans CorporaMateria* materia)
{
    i32 index = t->numerus++;

    t->formae[index]   = forma;
    t->corpora[index]  = corpora_addere(t->mundus, genus, &situs);
    CREDO_VERUM (corpora_formam_addere(t->mundus, t->corpora[index],
        &forma, NIHIL, materia));
    redde index;
}

interior CorporaForma
_capsa (
              Theatrum* t,
    StereometriaVector  dimidium)
{
    CorporaConvexum* c = &t->solida[t->solidorum++];

    corpora_convexum_capsa(dimidium, c);
    redde corpora_forma_convexum(c);
}

interior CorporaForma
_saxum (
    Theatrum* t,
        Sors* s,
         f32  radius)
{
    StereometriaVector  puncta[XVI];
       CorporaConvexum* c = &t->solida[t->solidorum++];
                   i32  i;

    per (i = ZEPHYRUM; i < XVI; i++)
    {
        f32 x = sors_f32(s) * 2.0f - 1.0f;
        f32 y = sors_f32(s) * 2.0f - 1.0f;
        f32 z = sors_f32(s) * 2.0f - 1.0f;

        puncta[i] = stereometria_scalare(stereometria_normalizare(
            _v(x, y, z + 0.001f)), radius);
    }
    corpora_convexum_struere(puncta, XVI, c);
    redde corpora_forma_convexum(c);
}

/* cylindrus XII laterum, axe z */
interior CorporaForma
_dolium (
    Theatrum* t,
         f32  radius,
         f32  dimidium)
{
    hic_manens constans f32 COS[XII] = { 1.0f, 0.8660254f, 0.5f, 0.0f,
        -0.5f, -0.8660254f, -1.0f, -0.8660254f, -0.5f, 0.0f, 0.5f,
        0.8660254f };
    StereometriaVector  puncta[XXIV];
       CorporaConvexum* c = &t->solida[t->solidorum++];
                   i32  i;

    per (i = ZEPHYRUM; i < XII; i++)
    {
        puncta[i]        = _v(COS[i] * radius, COS[(i + IX) % XII]
            * radius, -dimidium);
        puncta[i + XII]    = puncta[i];
        puncta[i + XII].z  = dimidium;
    }
    corpora_convexum_struere(puncta, XXIV, c);
    redde corpora_forma_convexum(c);
}

/* mundus cum solo plano (superficies y = 0) */
interior vacuum
_aperire (
                 Theatrum* t,
    constans CorporaMores* mores,
                      f32  frictio)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();
      CorporaMateria m = _materia(1000.0f, frictio, 0.0f, 0.0f);

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora  = CORPORA_THEATRI;
    c.formae   = CORPORA_THEATRI * II;
    c.tactus   = 4096u;
    c.convexa  = XXXII;
    t->piscina  = piscina_generare_dynamicum("probatio_corpora",
        1048576u);
    t->mundus   = corpora_creare(t->piscina, &c, mores);
    CREDO_NON_NIHIL (t->mundus);
    _ponere(t, CORPORA_FIXUM, _situs(0.0f, -1.0f, 0.0f),
        _capsa(t, _v(50.0f, 1.0f, 50.0f)), &m);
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
                  i32  index)
{
    redde corpora_situs(t->mundus, t->corpora[index]).positio;
}

interior f64
_celeritas (
    constans Theatrum* t,
                  i32  index)
{
    redde (f64)stereometria_longitudo(corpora_velocitas(t->mundus,
        t->corpora[index]));
}

interior b32
_quiescunt (
    constans Theatrum* t)
{
    i32 i;

    per (i = I; i < t->numerus; i++)
    {
        si (!corpora_quiescit(t->mundus, t->corpora[i]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* energia mechanica MOBILIUM, ioulia (centrum molis in origine) */
interior f64
_energia (
    constans Theatrum* t)
{
    f64 summa = 0.0;
    i32 i;

    per (i = I; i < t->numerus; i++)
    {
              CorporaMoles m = corpora_moles(t->mundus, t->corpora[i]);
              CorporaSitus s = corpora_situs(t->mundus, t->corpora[i]);
        StereometriaVector v = corpora_velocitas(t->mundus,
            t->corpora[i]);
        StereometriaVector w = corpora_velocitas_angularis(t->mundus,
            t->corpora[i]);

        w = stereometria_quaternio_vertere(
            stereometria_quaternio_coniugare(s.versio), w);
        summa += 0.5 * (f64)m.moles * (f64)stereometria_productum(v, v)
            + 0.5 * (f64)stereometria_productum(w,
            stereometria_ternaria_applicare(m.inertia, w))
            + (f64)m.moles * (f64)GRAVITAS * (f64)corpora_situs_punctum(
            &s, m.centrum).y;
    }
    redde summa;
}

/* penetratio maxima inter corpora theatri */
interior f32
_penetratio (
    constans Theatrum* t)
{
    f32 maxima = 0.0f;
    i32 i;
    i32 k;
    i32 n;

    per (i = ZEPHYRUM; i < t->numerus; i++)
    {
        CorporaSitus a = corpora_situs(t->mundus, t->corpora[i]);

        per (k = i + I; k < t->numerus; k++)
        {
             CorporaSitus b = corpora_situs(t->mundus, t->corpora[k]);
            CorporaTactus tactus;

            corpora_tactus_quaerere(&t->formae[i], &a, &t->formae[k],
                &b, 0.0f, NIHIL, &tactus);
            per (n = ZEPHYRUM; n < tactus.punctorum; n++)
            {
                maxima = tactus.puncta[n].profunditas > maxima
                    ? tactus.puncta[n].profunditas : maxima;
            }
        }
    }
    redde maxima;
}

/* acervus capsarum, saxorum, sphaerarum, capsularum, doliorum */
interior vacuum
_acervum_struere (
    Theatrum* t,
         i32  numerus,
         i32  semen)
{
            Sors s;
    CorporaForma formae[VI];
             i32 i;

    sors_seminare(&s, semen, ZEPHYRUM);
    formae[ZEPHYRUM]  = _capsa(t, _v(0.25f, 0.25f, 0.25f));
    formae[I]         = _saxum(t, &s, 0.35f);
    formae[II]        = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f),
        0.25f);
    formae[III]       = corpora_forma_capsula(_v(-0.2f, 0.0f, 0.0f),
        _v(0.2f, 0.0f, 0.0f), 0.15f);
    formae[IV]  = _dolium(t, 0.25f, 0.3f);
    formae[V]   = _capsa(t, _v(0.4f, 0.1f, 0.2f));
    per (i = ZEPHYRUM; i < numerus; i++)
    {
          CorporaSitus situs;
        CorporaMateria m = _materia(1000.0f, 0.6f, 0.0f, 0.02f);
                   f32 a = sors_f32(&s) - 0.5f;
                   f32 b = sors_f32(&s) - 0.5f;
                   f32 c = sors_f32(&s) - 0.5f;

        situs = _situs((f32)(i % IV) * 0.8f - 1.2f + a * 0.2f,
            1.0f + (f32)(i / XVI) * 0.9f,
            (f32)(i / IV % IV) * 0.8f - 1.2f + c * 0.2f);
        situs.versio = _rotatio(_v(a, b, c));
        _ponere(t, CORPORA_MOBILE, situs, formae[i % VI], &m);
    }
}


/* ==================================================
 * SECTIONES
 * ================================================== */

interior vacuum
_sectio_casus (
    CredoContextus* contextus)
{
              Theatrum t;
                   i32 globus;
                   i32 i;
                   f64 y = 100.0;
                   f64 v = 0.0;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    globus = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 100.0f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), NIHIL);
    CREDO_F32_PROXIMUS (corpora_moles(t.mundus, t.corpora[globus])
        .moles, 523.59878f, 0.01f);
    _currere(&t, GRADUS_SECUNDAE);
    per (i = ZEPHYRUM; i < GRADUS_SECUNDAE * IV; i++)
    {
        v -= (f64)GRAVITAS / 240.0;
        y += v / 240.0;
    }
    CREDO_F32_PROXIMUS (_locus(&t, globus).y, (f32)y, 1.0e-3f);
    CREDO_F32_PROXIMUS (corpora_velocitas(t.mundus,
        t.corpora[globus]).y, (f32)v, 1.0e-3f);
    _claudere(&t);
}

interior vacuum
_sectio_strues (
    CredoContextus* contextus)
{
        Theatrum t;
    CorporaForma cubus;
             i32 i;
             i32 sopita = ZEPHYRUM;
             i32 n;
             f64 deviatio = 0.0;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    cubus = _capsa(&t, _v(0.5f, 0.5f, 0.5f));
    per (i = ZEPHYRUM; i < X; i++)
    {
        _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f + (f32)i * 1.01f,
            0.0f), cubus, NIHIL);
    }
    per (i = I; i <= GRADUS_SECUNDAE * LX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        corpora_sopita(t.mundus, &n);
        si (n > ZEPHYRUM && sopita == ZEPHYRUM)
        {
            sopita = i;
            CREDO_AEQUALIS_I32 (n, X);
        }
    }
    CREDO_VERUM (_quiescunt(&t));
    per (i = ZEPHYRUM; i < X; i++)
    {
        StereometriaVector p = _locus(&t, i + I);
                       f64 d = sqrt((f64)(p.x * p.x + p.z * p.z));

        deviatio = d > deviatio ? d : deviatio;
        /* quaeque iunctio laxitatem et paulum elastri habet */
        CREDO_F32_PROXIMUS (p.y, 0.5f + (f32)i, 0.01f * (f32)(i + I));
    }
    CREDO_VERUM (deviatio < 0.01);
    imprimere("    strues: quies post %u gradus, deviatio %.5f, "
        "summum %.4f\n", sopita, deviatio, (f64)_locus(&t, X).y);
    _claudere(&t);
}

interior vacuum
_sectio_gravis (
    CredoContextus* contextus)
{
          Theatrum t;
    CorporaMateria m = _materia(10000.0f, 0.6f, 0.0f, 0.0f);
               i32 levis;
               i32 gravis;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    levis = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 0.0f),
        _capsa(&t, _v(0.5f, 0.5f, 0.5f)), NIHIL);
    /* LXXX plus: II m latus, densitas X plex */
    gravis = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 2.0f, 0.0f),
        _capsa(&t, _v(1.0f, 1.0f, 1.0f)), &m);
    _currere(&t, GRADUS_SECUNDAE * X);
    imprimere("    gravis: levis ad %.4f, gravis ad %.4f, quies %d\n",
        (f64)_locus(&t, levis).y, (f64)_locus(&t, gravis).y,
        (integer)_quiescunt(&t));
    CREDO_F32_PROXIMUS (_locus(&t, levis).y, 0.5f, 0.05f);
    CREDO_F32_PROXIMUS (_locus(&t, gravis).y, 2.0f, 0.1f);
    CREDO_VERUM (_quiescunt(&t));
    _claudere(&t);
}

/* via per clivum post II secundas; tangens clivi 0.363970 (XX
 * gradus): tangens dimidii 0.176327 */
interior f32
_clivum_currere (
    f32 frictio)
{
              Theatrum t;
          CorporaSitus situs;
        CorporaMateria m = _materia(1000.0f, frictio, 0.0f, 0.0f);
                   i32 arca;
    StereometriaVector ab;
                   f32 via;

    _aperire(&t, NIHIL, 0.6f);
    situs         = _situs(0.0f, 20.0f, 0.0f);
    situs.versio  = _rotatio(_v(0.0f, 0.0f, 0.176327f));
    _ponere(&t, CORPORA_FIXUM, situs, _capsa(&t, _v(30.0f, 0.5f,
        5.0f)), &m);
    situs.positio = corpora_situs_punctum(&situs, _v(20.0f, 0.75f,
        0.0f));
    ab    = situs.positio;
    arca  = _ponere(&t, CORPORA_MOBILE, situs, _capsa(&t, _v(0.5f,
        0.25f, 0.5f)), &m);
    _currere(&t, GRADUS_SECUNDAE * II);
    via = stereometria_longitudo(stereometria_subtrahere(_locus(&t,
        arca), ab));
    _claudere(&t);
    redde via;
}

interior vacuum
_sectio_clivus (
    CredoContextus* contextus)
{
    f32 tenet = _clivum_currere(0.40f);
    f32 cadit = _clivum_currere(0.20f);
    /* g (sin - mu cos) t t / II */
    f32 exspectata = GRAVITAS * (0.342020f - 0.20f * 0.939693f) * 2.0f;

    (vacuum)contextus;
    imprimere("    clivus: tenet %.5f, labitur %.3f (computatum "
        "%.3f)\n", (f64)tenet, (f64)cadit, (f64)exspectata);
    CREDO_VERUM (tenet < 0.005f);
    CREDO_F32_PROXIMUS (cadit, exspectata, 0.05f);
}

interior vacuum
_sectio_tesserae (
    CredoContextus* contextus)
{
        Theatrum t;
    CorporaForma tessera;
             i32 i;
             i32 iacent = ZEPHYRUM;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    tessera = _capsa(&t, _v(0.1f, 1.0f, 0.5f));
    per (i = ZEPHYRUM; i < XII; i++)
    {
        _ponere(&t, CORPORA_MOBILE, _situs((f32)i * 0.9f, 1.0f, 0.0f),
            tessera, NIHIL);
    }
    /* sine impulsu stant */
    _currere(&t, GRADUS_SECUNDAE * II);
    CREDO_VERUM (_quiescunt(&t));
    CREDO_F32_PROXIMUS (_locus(&t, XII).y, 1.0f, 0.01f);
    CREDO_VERUM (corpora_impellere(t.mundus, t.corpora[I],
        _v(400.0f, 0.0f, 0.0f), _v(0.0f, 1.9f, 0.0f)));
    _currere(&t, GRADUS_SECUNDAE * X);
    per (i = I; i <= XII; i++)
    {
        iacent += _locus(&t, i).y < 0.8f ? I : ZEPHYRUM;
    }
    imprimere("    tesserae: iacent %u ex XII\n", iacent);
    CREDO_AEQUALIS_I32 (iacent, XII);
    _claudere(&t);
}

interior vacuum
_sectio_pyramis (
    CredoContextus* contextus)
{
        Theatrum t;
    CorporaForma cubus;
             i32 ordo;
             i32 k;
             f64 deviatio = 0.0;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    cubus = _capsa(&t, _v(0.5f, 0.5f, 0.5f));
    per (ordo = ZEPHYRUM; ordo < X; ordo++)
    {
        per (k = ZEPHYRUM; k < X - ordo; k++)
        {
            _ponere(&t, CORPORA_MOBILE, _situs((f32)k * 1.05f
                + (f32)ordo * 0.525f, 0.5f + (f32)ordo, 0.0f), cubus,
                NIHIL);
        }
    }
    _currere(&t, GRADUS_SECUNDAE * XV);
    k = I;
    per (ordo = ZEPHYRUM; ordo < X; ordo++)
    {
        i32 i;

        per (i = ZEPHYRUM; i < X - ordo; i++, k++)
        {
            StereometriaVector p = _locus(&t, k);
            StereometriaVector d = stereometria_subtrahere(p, _v((f32)i
                * 1.05f + (f32)ordo * 0.525f, 0.5f + (f32)ordo, 0.0f));
                           f64 l = (f64)stereometria_longitudo(d);

            deviatio = l > deviatio ? l : deviatio;
        }
    }
    imprimere("    pyramis: deviatio %.4f, quies %d\n", deviatio,
        (integer)_quiescunt(&t));
    CREDO_VERUM (deviatio < 0.1);
    CREDO_VERUM (_quiescunt(&t));
    _claudere(&t);
}

interior vacuum
_sectio_acervus (
    CredoContextus* contextus)
{
         Theatrum t;
    CorporaNumeri n;
              i32 i;
              i32 quies  = ZEPHYRUM;
              f32 imum   = 100.0f;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    _acervum_struere(&t, CXX, SEMEN);
    per (i = I; i <= GRADUS_SECUNDAE * XL && quies == ZEPHYRUM; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        si (i % GRADUS_SECUNDAE == ZEPHYRUM)
        {
            CREDO_VERUM (corpora_sani(t.mundus));
        }
        quies = _quiescunt(&t) ? i : ZEPHYRUM;
    }
    per (i = I; i < t.numerus; i++)
    {
        imum = _locus(&t, i).y < imum ? _locus(&t, i).y : imum;
    }
    imprimere("    penetratio in acervo quieto %.4f\n",
        (f64)_penetratio(&t));
    /* laxitas 0.005 et onus superiorum */
    CREDO_VERUM (_penetratio(&t) < 0.02f);
    corpora_numeri(t.mundus, &n);
    imprimere("    acervus: quies post %u gradus, vigilant %u, "
        "imum %.3f, paria %u\n", quies, n.vigilantia, (f64)imum,
        n.paria);
    /* minima forma dimidium 0.1 altum habet */
    CREDO_VERUM (imum > 0.08f);
    CREDO_VERUM (quies > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.paria_omissa, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.convexa, V);
    _claudere(&t);
}

interior vacuum
_sectio_volutatio (
    CredoContextus* contextus)
{
          Theatrum t;
    CorporaMateria libera     = _materia(1000.0f, 0.6f, 0.0f, 0.0f);
    CorporaMateria resistens  = _materia(1000.0f, 0.6f, 0.0f, 0.02f);
               i32 a;
               i32 b;
               i32 c;
               i32 d;
               i32 e;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &libera);
    b = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 3.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &resistens);
    c = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 6.0f),
        corpora_forma_capsula(_v(0.0f, 0.0f, -0.5f), _v(0.0f, 0.0f,
        0.5f), 0.5f), &libera);
    d = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 9.0f),
        _dolium(&t, 0.5f, 0.6f), &libera);
    /* labens: frictio in volutationem vertit, V/VII velocitatis */
    e = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, -3.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &libera);
    corpora_velocitatem_ponere(t.mundus, t.corpora[a], _v(2.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, -4.0f));
    corpora_velocitatem_ponere(t.mundus, t.corpora[b], _v(2.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, -4.0f));
    corpora_velocitatem_ponere(t.mundus, t.corpora[c], _v(2.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, -4.0f));
    corpora_velocitatem_ponere(t.mundus, t.corpora[d], _v(3.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, -6.0f));
    corpora_velocitatem_ponere(t.mundus, t.corpora[e], _v(7.0f, 0.0f,
        0.0f), _v(0.0f, 0.0f, 0.0f));
    _currere(&t, GRADUS_SECUNDAE * V);
    imprimere("    volutatio: libera %.3f, resistens %.3f, capsula "
        "%.3f, dolium %.3f, labens %.3f m/s\n", (f64)_locus(&t, a).x,
        (f64)_locus(&t, b).x, (f64)_locus(&t, c).x,
        (f64)_locus(&t, d).x, _celeritas(&t, e));
    CREDO_F32_PROXIMUS (_locus(&t, a).x, 10.0f, 0.1f);
    /* a = V/VII g longitudo / radius = 0.2803 */
    CREDO_F32_PROXIMUS (_locus(&t, b).x, 6.496f, 0.05f);
    CREDO_F32_PROXIMUS (_locus(&t, c).x, 10.0f, 0.1f);
    CREDO_F32_PROXIMUS (_locus(&t, c).z, 6.0f, 0.02f);
    CREDO_VERUM (_locus(&t, d).x > 1.0f);
    CREDO_F32_PROXIMUS (_locus(&t, d).z, 9.0f, 0.2f);
    CREDO_F32_PROXIMUS ((f32)_celeritas(&t, e), 5.0f, 0.05f);
    _currere(&t, GRADUS_SECUNDAE * IV);
    imprimere("    resistens stat ad %.3f\n", (f64)_locus(&t, b).x);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[b]));
    CREDO_F32_PROXIMUS (_locus(&t, b).x, 7.14f, 0.08f);
    _claudere(&t);
}

interior vacuum
_sectio_energia (
    CredoContextus* contextus)
{
          Theatrum t;
      CorporaMores m         = corpora_mores_ordinarii();
    CorporaMateria elastica  = _materia(1000.0f, 0.3f, 1.0f, 0.0f);
    CorporaMateria dimidia   = _materia(1000.0f, 0.3f, 0.5f, 0.0f);
               i32 a;
               i32 b;
               i32 i;
               f64 initium;
               f64 prior;
               f64 maxima_auctio  = 0.0;
               f32 summum_a       = 0.0f;
               f32 summum_b       = 0.0f;

    (vacuum)contextus;
    /* resultus: pila elastica non altius redit */
    _aperire(&t, NIHIL, 0.6f);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 4.5f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &elastica);
    b = _ponere(&t, CORPORA_MOBILE, _situs(3.0f, 4.5f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &dimidia);
    per (i = ZEPHYRUM; i < GRADUS_SECUNDAE * X; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        /* primus ictus post 0.9 s */
        si (i > LX && i < 130u)
        {
            summum_b = _locus(&t, b).y > summum_b ? _locus(&t, b).y
                : summum_b;
        }
        si (i > LX)
        {
            summum_a = _locus(&t, a).y > summum_a ? _locus(&t, a).y
                : summum_a;
        }
    }
    imprimere("    resultus: I redit ad %.3f, 0.5 ad %.3f (ex 4.5)\n",
        (f64)summum_a, (f64)summum_b);
    CREDO_VERUM (summum_a > 4.0f && summum_a < 4.55f);
    CREDO_F32_PROXIMUS (summum_b, 1.5f, 0.1f);
    _claudere(&t);

    /* infra limen resultus: pila elastica ex IV centimetris stat */
    _aperire(&t, NIHIL, 0.6f);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.54f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), &elastica);
    _currere(&t, GRADUS_SECUNDAE);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[a]));
    _claudere(&t);

    /* acervus sine resultu */
    _aperire(&t, NIHIL, 0.6f);
    _acervum_struere(&t, LX, SEMEN + I);
    initium  = _energia(&t);
    prior    = initium;
    per (i = ZEPHYRUM; i < GRADUS_SECUNDAE * X; i++)
    {
        f64 e;

        corpora_gradi(t.mundus, NIHIL);
        e = _energia(&t);
        maxima_auctio = e - prior > maxima_auctio ? e - prior
            : maxima_auctio;
        CREDO_VERUM (e <= initium * 1.0001);
        prior = e;
    }
    imprimere("    energia: ab %.0f ad %.0f J, auctio maxima gradus "
        "%.2f J\n", initium, prior, maxima_auctio);
    CREDO_VERUM (maxima_auctio < initium * 0.001);
    _claudere(&t);

    /* rotatio libera circa axem instabilem: energia non crescit */
    m.gravitas = _v(0.0f, 0.0f, 0.0f);
    _aperire(&t, &m, 0.6f);
    a = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 10.0f, 0.0f),
        _capsa(&t, _v(1.0f, 0.1f, 0.4f)), NIHIL);
    corpora_velocitatem_ponere(t.mundus, t.corpora[a], _v(0.0f, 0.0f,
        0.0f), _v(0.01f, 0.01f, 20.0f));
    initium  = _energia(&t) - (f64)corpora_moles(t.mundus,
        t.corpora[a]).moles * 98.1;
    maxima_auctio = 0.0;
    per (i = ZEPHYRUM; i < GRADUS_SECUNDAE * X; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        prior = _energia(&t) - (f64)corpora_moles(t.mundus,
            t.corpora[a]).moles * 98.1;
        maxima_auctio = prior / initium > maxima_auctio
            ? prior / initium : maxima_auctio;
    }
    imprimere("    rotatio libera: energia finalis %.3f, maxima %.5f "
        "initii\n", prior / initium, maxima_auctio);
    CREDO_VERUM (maxima_auctio < 1.001);
    CREDO_VERUM (prior / initium > 0.2);
    _claudere(&t);
}

interior vacuum
_sectio_celeria (
    CredoContextus* contextus)
{
             i32 k;
             i32 retenta      = ZEPHYRUM;
             i32 ultra_murum  = ZEPHYRUM;
             i32 i;
            Sors s;

    (vacuum)contextus;
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CC; k++)
    {
             Theatrum t;
         CorporaForma forma;
         CorporaSitus situs;
                  f32 a = sors_f32(&s);
                  f32 b = sors_f32(&s);
                  f32 c = sors_f32(&s);
                  i32 q;
                  b32 ultra = FALSUM;
        CorporaNumeri n;

        _aperire(&t, NIHIL, 0.6f);
        /* murus II centimetra crassus */
        _ponere(&t, CORPORA_FIXUM, _situs(5.0f, 5.0f, 0.0f), _capsa(&t,
            _v(0.01f, 9.9f, 9.9f)), NIHIL);
        si (k % IV == ZEPHYRUM)
        {
            forma = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.1f);
        }
        alioquin si (k % IV == I)
        {
            forma = _capsa(&t, _v(0.3f, 0.02f, 0.1f));
        }
        alioquin si (k % IV == II)
        {
            forma = _saxum(&t, &s, 0.2f);
        }
        alioquin
        {
            forma = corpora_forma_capsula(_v(-0.3f, 0.0f, 0.0f),
                _v(0.3f, 0.0f, 0.0f), 0.05f);
        }
        situs = _situs(a * 2.0f, 5.0f, 0.0f);
        situs.versio = _rotatio(_v(a, b, c));
        q = _ponere(&t, CORPORA_MOBILE, situs, forma, NIHIL);
        corpora_velocitatem_ponere(t.mundus, t.corpora[q], _v(20.0f
            + 170.0f * b, 0.0f, 20.0f * (c - 0.5f)), _v(10.0f * a,
            20.0f * b, 30.0f * c));
        per (i = ZEPHYRUM; i < XXX; i++)
        {
            StereometriaVector p;

            corpora_gradi(t.mundus, NIHIL);
            p = _locus(&t, q);
            /* supra murum aut iuxta transire licet */
            si (p.y < 14.5f && p.z > -9.5f && p.z < 9.5f)
            {
                ultra = p.x > 5.0f;
            }
        }
        ultra_murum += ultra ? I : ZEPHYRUM;
        corpora_numeri(t.mundus, &n);
        retenta += n.sistuntur > ZEPHYRUM ? I : ZEPHYRUM;
        _claudere(&t);
    }
    imprimere("    celeria: retenta %u, ultra_murum %u ex CC\n",
        retenta, ultra_murum);
    CREDO_AEQUALIS_I32 (ultra_murum, ZEPHYRUM);
    CREDO_MAIOR_I32 (retenta, C);
}

interior vacuum
_sectio_quies (
    CredoContextus* contextus)
{
                  Theatrum t;
              CorporaForma cubus;
              CorporaSitus situs;
             CorporaNumeri n;
                       i32 prima;
                       i32 summa;
                       i32 longinqua;
                       i32 raeda;
                       i32 vector;
                       i32 numerus;
                       f32 y;

    (vacuum)contextus;
    /* fulcro sublato quod super eo erat cadit; longinquum dormit */
    _aperire(&t, NIHIL, 0.6f);
    cubus      = _capsa(&t, _v(0.5f, 0.5f, 0.5f));
    prima        = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 0.5f, 0.0f),
        cubus, NIHIL);
    summa      = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 1.5f, 0.0f),
        cubus, NIHIL);
    longinqua  = _ponere(&t, CORPORA_MOBILE, _situs(9.0f, 0.5f, 0.0f),
        cubus, NIHIL);
    _currere(&t, CXX);
    CREDO_VERUM (_quiescunt(&t));
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.vigilantia, ZEPHYRUM);
    CREDO_VERUM (corpora_tollere(t.mundus, t.corpora[prima]));
    CREDO_FALSUM (corpora_quiescit(t.mundus, t.corpora[summa]));
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[longinqua]));
    _currere(&t, CXX);
    CREDO_F32_PROXIMUS (_locus(&t, summa).y, 0.5f, 0.02f);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[summa]));

    /* ictus excitat */
    situs           = _situs(9.0f, 6.0f, 0.0f);
    t.corpora[prima] = corpora_addere(t.mundus, CORPORA_MOBILE,
        &situs);
    CREDO_VERUM (corpora_formam_addere(t.mundus, t.corpora[prima],
        &cubus, NIHIL, NIHIL));
    _currere(&t, XXX);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[longinqua]));
    _currere(&t, XL);
    CREDO_FALSUM (corpora_quiescit(t.mundus, t.corpora[longinqua]));
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[summa]));

    /* solum sublatum omnia excitat */
    _currere(&t, CC);
    CREDO_VERUM (corpora_tollere(t.mundus, t.corpora[ZEPHYRUM]));
    _currere(&t, XXX);
    CREDO_VERUM (_locus(&t, summa).y < 0.0f);
    _claudere(&t);

    /* ductum onus vehit, et dormiens excitat cum moveri incipit */
    _aperire(&t, NIHIL, 0.6f);
    raeda   = _ponere(&t, CORPORA_DUCTUM, _situs(0.0f, 1.0f, 0.0f),
        _capsa(&t, _v(2.0f, 0.2f, 2.0f)), NIHIL);
    vector  = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 1.5f, 0.0f),
        _capsa(&t, _v(0.3f, 0.3f, 0.3f)), NIHIL);
    _currere(&t, CXX);
    CREDO_VERUM (corpora_quiescit(t.mundus, t.corpora[vector]));
    y = _locus(&t, vector).y;
    CREDO_VERUM (corpora_velocitatem_ponere(t.mundus,
        t.corpora[raeda], _v(1.0f, 0.5f, 0.0f), _v(0.0f, 0.0f, 0.0f)));
    _currere(&t, CXX);
    imprimere("    ductum: raeda x %.3f, onus x %.3f y %+.3f\n",
        (f64)_locus(&t, raeda).x, (f64)_locus(&t, vector).x,
        (f64)(_locus(&t, vector).y - y));
    CREDO_F32_PROXIMUS (_locus(&t, raeda).x, 2.0f, 0.001f);
    CREDO_F32_PROXIMUS (_locus(&t, vector).x, 2.0f, 0.1f);
    CREDO_F32_PROXIMUS (_locus(&t, vector).y - y, 1.0f, 0.03f);
    CREDO_FALSUM (corpora_velocitatem_ponere(t.mundus,
        t.corpora[ZEPHYRUM], _v(1.0f, 0.0f, 0.0f), _v(0.0f, 0.0f,
        0.0f)));
    corpora_sopita(t.mundus, &numerus);
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);
    _claudere(&t);
}

/* corpus formarum plurium: duae sphaerae iunctae */
interior vacuum
_sectio_compositum (
    CredoContextus* contextus)
{
          Theatrum t;
      CorporaForma globus = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f),
          0.5f);
      CorporaSitus situs  = _situs(0.0f, 0.5f, 0.0f);
      CorporaMoles moles;
      CorporaMores mores  = corpora_mores_ordinarii();
  CorporaCapacitas c      = corpora_capacitas_ordinaria();
     CorporaNumeri n;
  CorporaManubrium compositum;
               f32 m      = 523.59878f;
               i32 tabula;
               i32 pila;
               i32 k;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    compositum  = corpora_addere(t.mundus, CORPORA_MOBILE, &situs);
    situs       = _situs(0.0f, 0.0f, 0.0f);
    CREDO_VERUM (corpora_formam_addere(t.mundus, compositum, &globus,
        &situs, NIHIL));
    situs.positio.x = 2.0f;
    CREDO_VERUM (corpora_formam_addere(t.mundus, compositum, &globus,
        &situs, NIHIL));
    moles = corpora_moles(t.mundus, compositum);
    CREDO_F32_PROXIMUS (moles.moles, 2.0f * m, 0.1f);
    CREDO_F32_PROXIMUS (moles.centrum.x, 1.0f, 1.0e-4f);
    /* circa axem suum II/V m r r utrimque; transversa + m I I */
    CREDO_F32_PROXIMUS (moles.inertia.e[ZEPHYRUM], 0.2f * m, 0.1f);
    CREDO_F32_PROXIMUS (moles.inertia.e[IV], 2.2f * m, 0.5f);
    CREDO_F32_PROXIMUS (moles.inertia.e[VIII], 2.2f * m, 0.5f);
    /* origo manet ubi posita est, centrum molis aliud */
    CREDO_F32_PROXIMUS (corpora_situs(t.mundus, compositum).positio.x,
        0.0f, 1.0e-5f);
    _currere(&t, C);
    CREDO_VERUM (corpora_quiescit(t.mundus, compositum));
    CREDO_F32_PROXIMUS (corpora_situs(t.mundus, compositum).positio.y,
        0.5f, 0.01f);
    CREDO_VERUM (corpora_tollere(t.mundus, compositum));

    /* pila super tabulam quietam volvitur: nihil insulae dormit */
    pila    = _ponere(&t, CORPORA_MOBILE, _situs(20.0f, 0.7f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f), NIHIL);
    tabula  = _ponere(&t, CORPORA_MOBILE, _situs(23.0f, 0.2f, 0.0f),
        _capsa(&t, _v(5.0f, 0.2f, 1.0f)), NIHIL);
    corpora_velocitatem_ponere(t.mundus, t.corpora[pila], _v(1.0f,
        0.0f, 0.0f), _v(0.0f, 0.0f, -3.3333333f));
    _currere(&t, CXX);
    CREDO_F32_PROXIMUS (_locus(&t, pila).x, 22.0f, 0.05f);
    CREDO_FALSUM (corpora_quiescit(t.mundus, t.corpora[tabula]));
    _claudere(&t);

    /* par quod capacitas negavit, loco vacuo facto statim invenitur */
    memset(&t, ZEPHYRUM, magnitudo(t));
    c.tactus        = I;
    mores.gravitas  = _v(0.0f, 0.0f, 0.0f);
    t.piscina       = piscina_generare_dynamicum("par_omissum", 65536u);
    t.mundus        = corpora_creare(t.piscina, &c, &mores);
    CREDO_NON_NIHIL (t.mundus);
    _ponere(&t, CORPORA_FIXUM, _situs(0.0f, -1.0f, 0.0f), _capsa(&t,
        _v(10.0f, 1.0f, 10.0f)), NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _ponere(&t, CORPORA_MOBILE, _situs((f32)k * 3.0f, 0.5f, 0.0f),
            globus, NIHIL);
    }
    _currere(&t, II);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, I);
    CREDO_MAIOR_I32 (n.paria_omissa, ZEPHYRUM);
    CREDO_VERUM (corpora_tollere(t.mundus, t.corpora[I]));
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, ZEPHYRUM);
    _currere(&t, I);
    corpora_numeri(t.mundus, &n);
    CREDO_AEQUALIS_I32 (n.paria, I);
    _claudere(&t);
}

interior vacuum
_sectio_eventus (
    CredoContextus* contextus)
{
                     Theatrum  t;
                 CorporaMores  m = corpora_mores_ordinarii();
        constans CorporaIctus* ictus;
    constans CorporaManubrium* lapsa;
                          i32  globus;
                          i32  extra;
                          i32  n;
                          i32  i;
                          i32  ictuum = ZEPHYRUM;
                          i32  casuum = ZEPHYRUM;

    (vacuum)contextus;
    m.limes_cadendi = -5.0f;
    _aperire(&t, &m, 0.6f);
    globus  = _ponere(&t, CORPORA_MOBILE, _situs(0.0f, 5.5f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), NIHIL);
    extra   = _ponere(&t, CORPORA_MOBILE, _situs(60.0f, 1.0f, 0.0f),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.5f), NIHIL);
    per (i = ZEPHYRUM; i < CC; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        ictus = corpora_ictus(t.mundus, &n);
        si (n > ZEPHYRUM)
        {
            ictuum += n;
            CREDO_AEQUALIS_I32 (ictus->a.index,
                t.corpora[ZEPHYRUM].index);
            CREDO_AEQUALIS_I32 (ictus->b.index,
                t.corpora[globus].index);
            /* radix (II g V) = 9.905 */
            CREDO_F32_PROXIMUS (ictus->velocitas, 9.905f, 0.2f);
            CREDO_F32_PROXIMUS (ictus->impulsus / (523.6f * 9.905f),
                1.0f, 0.1f);
            CREDO_F32_PROXIMUS (ictus->locus.y, 0.0f, 0.1f);
            CREDO_F32_PROXIMUS (ictus->normalis.y, 1.0f, 0.001f);
        }
        lapsa = corpora_lapsa(t.mundus, &n);
        si (n > ZEPHYRUM)
        {
            casuum += n;
            CREDO_AEQUALIS_I32 (lapsa->index, t.corpora[extra].index);
        }
    }
    CREDO_AEQUALIS_I32 (ictuum, I);
    CREDO_AEQUALIS_I32 (casuum, I);
    _claudere(&t);
}

interior vacuum
_sectio_prava (
    CredoContextus* contextus)
{
             Piscina* p = piscina_generare_dynamicum("prava", 65536u);
    CorporaCapacitas  c;
        CorporaMores  m = corpora_mores_ordinarii();
       CorporaMundus* mundus;
    CorporaManubrium  h[V];
    CorporaManubrium  vetus;
        CorporaForma  globus = corpora_forma_sphaera(_v(0.0f, 0.0f,
            0.0f), 0.5f);
     CorporaConvexum solidum;
        CorporaForma cubus;
       CorporaNumeri n;
        CorporaSitus s = _situs(0.0f, 0.0f, 0.0f);
                 i32 i;

    (vacuum)contextus;
    c.corpora  = IV;
    c.formae   = III;
    c.convexa  = I;
    c.tactus   = II;
    c.eventus  = I;
    m.tempus   = 0.0f;
    CREDO_NIHIL (corpora_creare(p, &c, &m));
    CREDO_NIHIL (corpora_creare(NIHIL, &c, NIHIL));
    m       = corpora_mores_ordinarii();
    mundus  = corpora_creare(p, &c, &m);
    CREDO_NON_NIHIL (mundus);
    per (i = ZEPHYRUM; i < V; i++)
    {
        s.positio.x  = (f32)i * 0.2f;
        h[i]         = corpora_addere(mundus, CORPORA_MOBILE, &s);
    }
    CREDO_AEQUALIS_I32 (h[IV].generatio, ZEPHYRUM);
    corpora_convexum_capsa(_v(0.5f, 0.5f, 0.5f), &solidum);
    cubus = corpora_forma_convexum(&solidum);
    CREDO_VERUM (corpora_formam_addere(mundus, h[ZEPHYRUM], &cubus,
        NIHIL, NIHIL));
    CREDO_VERUM (corpora_formam_addere(mundus, h[I], &cubus, NIHIL,
        NIHIL));
    CREDO_VERUM (corpora_formam_addere(mundus, h[II], &globus, NIHIL,
        NIHIL));
    CREDO_FALSUM (corpora_formam_addere(mundus, h[III], &globus, NIHIL,
        NIHIL));
    /* solidum aliud: tabula convexorum plena */
    CREDO_VERUM (corpora_tollere(mundus, h[II]));
    corpora_convexum_capsa(_v(0.4f, 0.5f, 0.5f), &solidum);
    CREDO_FALSUM (corpora_formam_addere(mundus, h[III], &cubus, NIHIL,
        NIHIL));
    CREDO_VERUM (corpora_formam_addere(mundus, h[III], &globus, NIHIL,
        NIHIL));
    corpora_numeri(mundus, &n);
    CREDO_AEQUALIS_I32 (n.convexa, I);
    CREDO_AEQUALIS_I32 (n.formae, III);
    /* manubrium vetus locum novum non tangit */
    vetus = h[II];
    h[II] = corpora_addere(mundus, CORPORA_MOBILE, &s);
    CREDO_AEQUALIS_I32 (h[II].index, vetus.index);
    CREDO_FALSUM (corpora_vivit(mundus, vetus));
    CREDO_FALSUM (corpora_tollere(mundus, vetus));
    CREDO_FALSUM (corpora_excitare(mundus, vetus));
    CREDO_VERUM (corpora_vivit(mundus, h[II]));
    /* tria paria, duo loci: unum numeratur, nihil frangitur */
    per (i = ZEPHYRUM; i < CC; i++)
    {
        corpora_gradi(mundus, NIHIL);
        CREDO_VERUM (corpora_sani(mundus));
    }
    corpora_numeri(mundus, &n);
    CREDO_MAIOR_I32 (n.paria_omissa, ZEPHYRUM);
    s.positio.x = (f32)sqrt(-1.0 * (f64)(s.positio.x + 1.0f));
    CREDO_FALSUM (corpora_situm_ponere(mundus, h[ZEPHYRUM], &s));
    corpora_vacare(mundus);
    CREDO_FALSUM (corpora_vivit(mundus, h[ZEPHYRUM]));
    CREDO_VERUM (corpora_sani(mundus));
    corpora_gradi(mundus, NIHIL);
    piscina_destruere(p);
}

interior vacuum
_sectio_status (
    CredoContextus* contextus)
{
            Theatrum  t;
      memoriae_index  octeti;
insignatus character* status;
                 i32  digesta[IV];
                 i32  k;
        CorporaSitus  s = _situs(0.0f, 9.0f, 0.0f);

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    _acervum_struere(&t, C, SEMEN + II);
    octeti  = corpora_status_magnitudo(t.mundus);
    status  = (insignatus character*)piscina_allocare(t.piscina,
        octeti);
    _currere(&t, XC);
    CREDO_FALSUM (corpora_servare(t.mundus, status, octeti - I));
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    digesta[ZEPHYRUM] = corpora_digestum(t.mundus);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _currere(&t, C);
        /* corpora sublata et addita quoque eadem redeunt */
        corpora_tollere(t.mundus, t.corpora[VII]);
        corpora_addere(t.mundus, CORPORA_MOBILE, &s);
        _currere(&t, CC);
        digesta[k + I] = corpora_digestum(t.mundus);
        CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
        CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus),
            digesta[ZEPHYRUM]);
        CREDO_VERUM (corpora_sani(t.mundus));
    }
    CREDO_AEQUALIS_I32 (digesta[I], digesta[II]);
    CREDO_INAEQUALITAS_I32 (digesta[I], digesta[ZEPHYRUM]);
    /* prava recusantur, mundus intactus */
    CREDO_FALSUM (corpora_restituere(t.mundus, status, octeti - I));
    status[octeti / II] ^= I;
    CREDO_FALSUM (corpora_restituere(t.mundus, status, octeti));
    status[octeti / II]  ^= I;
    status[IV]           ^= I;
    CREDO_FALSUM (corpora_restituere(t.mundus, status, octeti));
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digesta[ZEPHYRUM]);
    _claudere(&t);
}

/* acervi quattuor seiuncti: insulae plures */
interior i32
_fila_currere (
    s32 operarii,
    b32 cum_filis,
    i32 gradus)
{
    Theatrum  t;
    Opifices* o = NIHIL;
         i32  digestum;
         i32  i;

    _aperire(&t, NIHIL, 0.6f);
    _acervum_struere(&t, CC, SEMEN + III);
    per (i = I; i < t.numerus; i++)
    {
        CorporaSitus s = corpora_situs(t.mundus, t.corpora[i]);

        s.positio.x += (f32)(i % IV) * 8.0f - 12.0f;
        corpora_situm_ponere(t.mundus, t.corpora[i], &s);
    }
    si (cum_filis)
    {
        o = opifices_creare(operarii, t.piscina);
    }
    per (i = ZEPHYRUM; i < gradus; i++)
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
    i32 sine = _fila_currere(ZEPHYRUM, FALSUM, CCC);

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_fila_currere(ZEPHYRUM, VERUM, CCC), sine);
    CREDO_AEQUALIS_I32 (_fila_currere(I, VERUM, CCC), sine);
    CREDO_AEQUALIS_I32 (_fila_currere(II, VERUM, CCC), sine);
    CREDO_AEQUALIS_I32 (_fila_currere(IV, VERUM, CCC), sine);
    CREDO_AEQUALIS_I32 (_fila_currere(VIII, VERUM, CCC), sine);
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 digestum;

    (vacuum)contextus;
    _aperire(&t, NIHIL, 0.6f);
    _acervum_struere(&t, CC, SEMEN + IV);
    _currere(&t, 900u);
    digestum = corpora_digestum(t.mundus)
        ^ _fila_currere(II, VERUM, CC);
    _claudere(&t);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "casus", _sectio_casus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "strues", _sectio_strues, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gravis", _sectio_gravis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus", _sectio_clivus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tesserae", _sectio_tesserae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pyramis", _sectio_pyramis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acervus", _sectio_acervus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volutatio", _sectio_volutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "energia", _sectio_energia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeria", _sectio_celeria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "compositum", _sectio_compositum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eventus", _sectio_eventus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fila", _sectio_fila, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora", SECTIONES);
}
