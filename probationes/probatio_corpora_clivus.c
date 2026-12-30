/* probatio_corpora_clivus.c - solum inaequale (corpora_clivus.h)
 *
 * Reticulum planum contra solum planum; solida fortuita contra iudicem
 * qui superficiem minutatim metitur; deinde mundi: clivi tenentes et
 * labentes, commissurae, vallis, iugum, celeritas, status, bita.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_clivus.h"
#include "corpora_forma.h"
#include "corpora_iter.h"
#include "corpora_vis.h"
#include "credo.h"
#include "opifices.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEMEN            0xC11Au
#define MARGO            0.02f
#define LATUS_TABULAE    LXV
#define ACERVUS          LX
#define FORTUITA         M
#define CELERES          CD
#define ITINERA          CD
#define BITORUM_DIGESTUM 0xFE031D30u

nomen structura {
             Piscina* piscina;
       CorporaMundus* mundus;
       CorporaClivus* clivus;
                 s16  numeri[LATUS_TABULAE * LATUS_TABULAE];
                  i8  genera[(LATUS_TABULAE - I) * (LATUS_TABULAE - I)];
    CorporaManubrium  corpora[ACERVUS];
} Theatrum;

/* parametri functionum altitudinis */
nomen structura {
    f32 a;             /* clivus secundum x, per nodum */
    f32 b;             /* secundum z */
    f32 fluctus;
    f32 vallis;        /* quadrata */
    f32 iugum;         /* |x| */
} Terra;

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
    StereometriaVector p)
{
    CorporaSitus s = corpora_situs_identitas();

    s.positio = p;
    redde s;
}

/* ruga: numeri integri mixti, sine functionibus mathematicis */
interior f32
_ruga (
    s32 x,
    s32 z)
{
    i32 h = (i32)x * 0x9E3779B1u ^ (i32)z * 0x85EBCA77u;

    h ^= h >> XV;
    h *= 0x2C1B3C6Du;
    h ^= h >> XII;
    redde (f32)(h & 0x3FFu) / 1023.0f - 0.5f;
}

interior f32
_altitudo_terrae (
    vacuum* datum,
       s32  x,
       s32  z)
{
    constans Terra* t    = (constans Terra*)datum;
               f32  f_x  = (f32)x;
               f32  f_z  = (f32)z;

    redde t->a * f_x + t->b * f_z + t->fluctus * _ruga(x, z)
        + t->vallis * (f_x * f_x + f_z * f_z)
        - t->iugum * (f_x < 0.0f ? -f_x : f_x);
}

interior CorporaClivus*
_clivum (
    Piscina* piscina,
      Terra* terra,
        f32  latus,
        i32  tesserae)
{
    CorporaClivusFons f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.latus     = latus;
    f.altitudo  = _altitudo_terrae;
    f.datum     = terra;
    redde corpora_clivus_creare(piscina, &f, tesserae);
}

interior Terra
_terra (
    vacuum)
{
    Terra t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    redde t;
}

/* mundus cum clivo, aut (@terra NIHIL) solo plano */
interior vacuum
_aperire (
    Theatrum* t,
       Terra* terra,
         f32  latus,
         f32  frictio,
         i32  tesserae)
{
       CorporaCapacitas c        = corpora_capacitas_ordinaria();
      CorporaCliviMores mores;
       CorporaSoliMores soli     = corpora_solum_ordinarium();
         CorporaMateria materia  = corpora_materia_ordinaria();

    memset(t, ZEPHYRUM, magnitudo(*t));
    c.corpora  = CXXVIII;
    c.formae   = CXXVIII;
    c.convexa  = CXXVIII;
    c.tactus   = 4096u;
    t->piscina  = piscina_generare_dynamicum("probatio_corpora_clivus",
        1048576u);
    t->mundus   = corpora_creare(t->piscina, &c, NIHIL);
    CREDO_NECESSE (t->mundus != NIHIL);
    materia.frictio = frictio;
    si (!terra)
    {
        soli.materia = materia;
        CREDO_VERUM (corpora_solum_ponere(t->mundus, &soli));
        redde;
    }
    t->clivus = _clivum(t->piscina, terra, latus, tesserae);
    CREDO_NECESSE (t->clivus != NIHIL);
    mores.clivus      = t->clivus;
    mores.materiae    = &materia;
    mores.materiarum  = I;
    CREDO_VERUM (corpora_clivum_ponere(t->mundus, &mores));
}

interior vacuum
_claudere (
    Theatrum* t)
{
    piscina_destruere(t->piscina);
}

interior CorporaManubrium
_addere (
           Theatrum* t,
       CorporaSitus  situs,
       CorporaForma  forma,
                f32  frictio)
{
      CorporaMateria m = corpora_materia_ordinaria();
    CorporaManubrium c = corpora_addere(t->mundus, CORPORA_MOBILE,
        &situs);

    m.frictio = frictio;
    CREDO_VERUM (corpora_formam_addere(t->mundus, c, &forma, NIHIL,
        &m));
    redde c;
}

/* cylindrus XII laterum, axis y: dolium */
interior vacuum
_dolium (
                f32  radius,
                f32  dimidium,
    CorporaConvexum* solidum)
{
    hic_manens constans f32 GYRUS[XII][II] = {
        { 1.0f, 0.0f }, { 0.8660254f, 0.5f }, { 0.5f, 0.8660254f },
        { 0.0f, 1.0f }, { -0.5f, 0.8660254f }, { -0.8660254f, 0.5f },
        { -1.0f, 0.0f }, { -0.8660254f, -0.5f }, { -0.5f, -0.8660254f },
        { 0.0f, -1.0f }, { 0.5f, -0.8660254f }, { 0.8660254f, -0.5f }
    };
    StereometriaVector p[XXIV];
                   i32 i;

    per (i = ZEPHYRUM; i < XII; i++)
    {
        p[i]        = _v(GYRUS[i][ZEPHYRUM] * radius, -dimidium,
            GYRUS[i][I] * radius);
        p[i + XII]  = _v(p[i].x, dimidium, p[i].z);
    }
    CREDO_VERUM (corpora_convexum_struere(p, XXIV, solidum)
        == CORPORA_CONVEXUM_BONUM);
}

/* versio fortuita: numeri ordine certo */
interior StereometriaQuaternio
_versio (
    Sors* s)
{
    StereometriaQuaternio q;
                      f32 l;

    q.x = sors_f32(s) - 0.5f;
    q.y = sors_f32(s) - 0.5f;
    q.z = sors_f32(s) - 0.5f;
    q.w = sors_f32(s) - 0.5f;
    l    = (f32)sqrt((f64)(q.x * q.x + q.y * q.y + q.z * q.z
        + q.w * q.w)) + 1.0e-6f;
    q.x /= l;
    q.y /= l;
    q.z /= l;
    q.w /= l;
    si (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w < 0.995f)
    {
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
    }
    redde q;
}


/* ==================================================
 * MODULUS IPSE
 * ================================================== */

interior vacuum
_sectio_reticulum (
    CredoContextus* contextus)
{
               Piscina* p     = piscina_generare_dynamicum("reticulum",
                   1048576u);
                  Terra  terra = _terra();
          CorporaClivus* a;
          CorporaClivus* b;
    CorporaClivusTabula  t;
                    s16  numeri[XII];
                     i8  genera[VI];
     StereometriaVector  n;
                   Sors  s;
                    i32  k;

    (vacuum)contextus;
    /* planum inclinatum: ubique idem, etiam in negativis */
    terra.a  = 0.5f;
    terra.b  = -0.25f;
    a        = _clivum(p, &terra, 0.5f, IV);
    CREDO_NECESSE (a != NIHIL);
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 x = (sors_f32(&s) - 0.5f) * 200.0f;
        f32 z = (sors_f32(&s) - 0.5f) * 200.0f;

        CREDO_F32_PROXIMUS (corpora_clivus_altitudo(a, x, z, &n),
            x - 0.5f * z, 1.0e-4f);
        CREDO_F32_PROXIMUS (n.x, -1.0f / 1.5f, 1.0e-5f);
        CREDO_F32_PROXIMUS (n.z, 0.5f / 1.5f, 1.0e-5f);
    }
    /* tesserae paucae: eadem bita, plures impletiones */
    terra.fluctus = 2.0f;
    corpora_clivus_oblivisci(a);
    b = _clivum(p, &terra, 0.5f, ZEPHYRUM);
    CREDO_NECESSE (b != NIHIL);
    per (k = ZEPHYRUM; k < D; k++)
    {
        f32 x = (sors_f32(&s) - 0.5f) * 60.0f;
        f32 z = (sors_f32(&s) - 0.5f) * 60.0f;

        CREDO_VERUM (corpora_clivus_altitudo(a, x, z, NIHIL)
            == corpora_clivus_altitudo(b, x, z, NIHIL));
    }
    CREDO_VERUM (corpora_clivus_impletae(a)
        > corpora_clivus_impletae(b));
    CREDO_MINOR_I32 (corpora_clivus_impletae(b), LXXXII);
    /* altitudines mutatae: post oblivionem videntur */
    terra.fluctus  = 0.0f;
    terra.a        = 0.0f;
    terra.b        = 0.0f;
    corpora_clivus_oblivisci(b);
    CREDO_F32_PROXIMUS (corpora_clivus_altitudo(b, 3.0f, 4.0f, NIHIL),
        0.0f, 0.0f);
    /* tabula III x IV numeris; ora ultra se plana; genera */
    memset(&t, ZEPHYRUM, magnitudo(t));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        numeri[k] = (s16)((k % III) * X);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        genera[k] = (i8)k;
    }
    t.columnae  = III;
    t.ordines   = IV;
    t.numeri    = numeri;
    t.scala     = 0.1f;
    t.imum      = 5.0f;
    t.genera    = genera;
    a           = corpora_clivus_tabulae(p, 10.0f, 20.0f, 2.0f, &t);
    CREDO_NECESSE (a != NIHIL);
    CREDO_F32_PROXIMUS (corpora_clivus_altitudo(a, 11.0f, 21.0f, &n),
        5.5f, 1.0e-5f);
    CREDO_F32_PROXIMUS (corpora_clivus_altitudo(a, -90.0f, 21.0f, &n),
        5.0f, 1.0e-5f);
    CREDO_F32_PROXIMUS (n.y, 1.0f, 0.0f);
    CREDO_F32_PROXIMUS (corpora_clivus_altitudo(a, 90.0f, 21.0f, NIHIL),
        7.0f, 1.0e-5f);
    CREDO_AEQUALIS_I32 (corpora_clivus_genus(a, 13.0f, 23.0f), III);
    CREDO_AEQUALIS_I32 (corpora_clivus_genus(a, 90.0f, 90.0f), V);
    CREDO_AEQUALIS_I32 (corpora_clivus_genus(a, -9.0f, -9.0f),
        ZEPHYRUM);
    /* prava */
    t.columnae = I;
    CREDO_NIHIL (corpora_clivus_tabulae(p, 0.0f, 0.0f, 1.0f, &t));
    t.columnae  = III;
    t.scala     = 0.0f;
    CREDO_NIHIL (corpora_clivus_tabulae(p, 0.0f, 0.0f, 1.0f, &t));
    t.scala     = 1.0f;
    CREDO_NIHIL (corpora_clivus_tabulae(p, 0.0f, 0.0f, 0.0f, &t));
    CREDO_NIHIL (_clivum(p, &terra, -1.0f, ZEPHYRUM));
    piscina_destruere(p);
}

/* quam alte punctum profundissimum solidi sub superficie sit (f64:
 * iudex numerat, non modulus): anguli solidi, et nodi costaeque soli
 * intra solidum */
interior f64
_sub_superficie (
               CorporaClivus* c,
                         f32  latus,
    constans CorporaConvexum* k,
       constans CorporaSitus* situs)
{
               CorporaForma f = corpora_forma_convexum(k);
               CorporaCapsa capsa;
                        f64 pessima = -1.0e9;
                        s32 x;
                        s32 z;
                        s32 x1;
                        s32 z1;
                        i32 i;
    hic_manens constans f32 PARTES = 0.125f;

    capsa = corpora_forma_capsa(&f, situs, 0.0f);
    per (i = ZEPHYRUM; i < k->angulorum; i++)
    {
        StereometriaVector p = corpora_situs_punctum(situs,
            k->anguli[i]);
        StereometriaVector n;
                       f64 d;

        d        = ((f64)corpora_clivus_altitudo(c, p.x, p.z, &n)
            - (f64)p.y) * (f64)n.y;
        pessima  = d > pessima ? d : pessima;
    }
    x1 = (s32)ceil((f64)(capsa.summum.x / (latus * PARTES)));
    z1 = (s32)ceil((f64)(capsa.summum.z / (latus * PARTES)));
    per (z = (s32)floor((f64)(capsa.imum.z / (latus * PARTES)));
        z <= z1; z++)
    {
        per (x = (s32)floor((f64)(capsa.imum.x / (latus * PARTES)));
            x <= x1; x++)
        {
            StereometriaVector p;
                           f64 interius = 1.0e9;

            p    = _v((f32)x * latus * PARTES, 0.0f, (f32)z * latus
                * PARTES);
            p.y  = corpora_clivus_altitudo(c, p.x, p.z, NIHIL);
            per (i = ZEPHYRUM; i < k->facierum; i++)
            {
                StereometriaVector n = stereometria_quaternio_vertere(
                    situs->versio, k->facies[i].normalis);
                f64 d = (f64)k->facies[i].distantia
                    - (f64)stereometria_productum(n,
                    stereometria_subtrahere(p, situs->positio));

                interius = d < interius ? d : interius;
            }
            pessima = interius > pessima ? interius : pessima;
        }
    }
    redde pessima;
}

interior vacuum
_sectio_iudex (
    CredoContextus* contextus)
{
          Piscina* p      = piscina_generare_dynamicum("iudex",
              1048576u);
            Terra  terra  = _terra();
    CorporaClivus* c;
             Sors  s;
              i32  manent     = ZEPHYRUM;
              i32  ficta      = ZEPHYRUM;
              i32  omissa     = ZEPHYRUM;
              i32  tangentia  = ZEPHYRUM;
              f64  pessima    = 0.0;
              i32  i;

    (vacuum)contextus;
    terra.fluctus  = 1.2f;
    c              = _clivum(p, &terra, 1.0f, ZEPHYRUM);
    CREDO_NECESSE (c != NIHIL);
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    per (i = ZEPHYRUM; i < FORTUITA; i++)
    {
          CorporaConvexum k;
             CorporaForma f;
             CorporaSitus situs;
        CorporaSoliTactus t;
                      f64 iudicium;
                      f32 x       = 0.15f + sors_f32(&s) * 0.9f;
                      f32 y       = 0.15f + sors_f32(&s) * 0.9f;
                      f32 z       = 0.15f + sors_f32(&s) * 0.9f;
                      f32 maxima  = -1.0f;
                      i32 n;

        si (i % II)
        {
            corpora_convexum_capsa(_v(x, y, z), &k);
        }
        alioquin
        {
            _dolium(x, y, &k);
        }
        f                = corpora_forma_convexum(&k);
        situs.versio     = _versio(&s);
        situs.positio.x  = (sors_f32(&s) - 0.5f) * 20.0f;
        situs.positio.z  = (sors_f32(&s) - 0.5f) * 20.0f;
        situs.positio.y  = 0.1f + sors_f32(&s) * 1.2f;
        iudicium         = _sub_superficie(c, 1.0f, &k, &situs);
        corpora_clivus_quaerere(c, &f, &situs, NIHIL, 0.0f, &t);
        per (n = ZEPHYRUM; n < t.punctorum; n++)
        {
            CREDO_VERUM (t.puncta[n].normalis.y > 0.0f);
            maxima = t.puncta[n].profunditas > maxima
                ? t.puncta[n].profunditas : maxima;
        }
        tangentia  += maxima > 0.0f ? I : ZEPHYRUM;
        omissa     += iudicium > 0.002 && !(maxima > 0.0f) ? I
            : ZEPHYRUM;
        /* iudex cella octava metitur: profunda sola certa sunt */
        ficta      += iudicium < -0.05 && maxima > 0.05f ? I : ZEPHYRUM;
        /* expellere: per tactum profundissimum quemque */
        per (n = ZEPHYRUM; n < LX; n++)
        {
            i32 q;
            i32 pessimus = ZEPHYRUM;

            corpora_clivus_quaerere(c, &f, &situs, NIHIL, 0.0f, &t);
            per (q = I; q < t.punctorum; q++)
            {
                pessimus = t.puncta[q].profunditas
                    > t.puncta[pessimus].profunditas ? q : pessimus;
            }
            si (   t.punctorum == ZEPHYRUM
                || t.puncta[pessimus].profunditas < 1.0e-4f)
            {
                frange;
            }
            situs.positio = stereometria_addere(situs.positio,
                stereometria_scalare(t.puncta[pessimus].normalis,
                t.puncta[pessimus].profunditas));
        }
        iudicium  = _sub_superficie(c, 1.0f, &k, &situs);
        pessima   = iudicium > pessima ? iudicium : pessima;
        manent    += iudicium > 0.01 ? I : ZEPHYRUM;
    }
    imprimere("\n    iudex: tangentia %u, omissa %u, ficta %u, post "
        "expulsionem manent %u (max %.5f)\n", tangentia, omissa, ficta,
        manent, pessima);
    CREDO_VERUM (tangentia > CD);
    CREDO_AEQUALIS_I32 (omissa, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (ficta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (manent, ZEPHYRUM);
    piscina_destruere(p);
}


/* ==================================================
 * MUNDI
 * ================================================== */

/* quattuor formae in solo plano et in reticulo plano: idem motus */
interior vacuum
_sectio_planum (
    CredoContextus* contextus)
{
           Theatrum a;
           Theatrum b;
              Terra terra = _terra();
    CorporaConvexum capsa;
    CorporaConvexum dolium;
       CorporaForma formae[IV];
                f32 maxima = 0.0f;
                i32 k;
                i32 i;

    (vacuum)contextus;
    corpora_convexum_capsa(_v(0.5f, 0.3f, 0.4f), &capsa);
    _dolium(0.4f, 0.5f, &dolium);
    formae[ZEPHYRUM]  = corpora_forma_convexum(&capsa);
    formae[I]         = corpora_forma_convexum(&dolium);
    formae[II]        = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f),
        0.35f);
    formae[III]       = corpora_forma_capsula(_v(-0.4f, 0.0f, 0.0f),
        _v(0.4f, 0.0f, 0.0f), 0.25f);
    _aperire(&a, NIHIL, 1.0f, 0.6f, ZEPHYRUM);
    _aperire(&b, &terra, 0.37f, 0.6f, ZEPHYRUM);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
            Theatrum* t = k < IV ? &a : &b;
        CorporaSitus  s = _situs(_v(0.11f, 1.2f, (f32)(k
            % IV) * 4.0f));

        s.versio = stereometria_quaternio_ex_axe(_v(0.3f, 0.8f,
            0.5196152f), 0.4f);
        t->corpora[k % IV] = _addere(t, s, formae[k % IV], 0.6f);
        CREDO_VERUM (corpora_velocitatem_ponere(t->mundus,
            t->corpora[k % IV], _v(4.0f, 0.0f, 0.3f), _v(0.0f, 1.0f,
            0.0f)));
    }
    per (i = ZEPHYRUM; i < DC; i++)
    {
        corpora_gradi(a.mundus, NIHIL);
        corpora_gradi(b.mundus, NIHIL);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 d = stereometria_longitudo(stereometria_subtrahere(
                corpora_situs(a.mundus, a.corpora[k]).positio,
                corpora_situs(b.mundus, b.corpora[k]).positio));

            maxima = d > maxima ? d : maxima;
        }
    }
    imprimere("\n    planum: differentia maxima %.6f m\n",
        (f64)maxima);
    /* idem ad ultimum bitum: eadem puncta eodem ordine */
    CREDO_VERUM (maxima == 0.0f);
    _claudere(&a);
    _claudere(&b);
}

/* capsa in clivo: @frictio, tangens clivi. Redde: viam post II s */
interior f32
_labi (
    f32 tangens,
    f32 frictio,
    b32 obliquus)
{
           Theatrum t;
              Terra terra = _terra();
    CorporaConvexum k;
       CorporaSitus s;
 StereometriaVector n;
 StereometriaVector ante;
 StereometriaVector post;
                f32 l = (f32)sqrt((f64)(1.0f + tangens * tangens));
                i32 i;

    terra.a = obliquus ? tangens * 0.6f * 0.8f : tangens * 0.8f;
    terra.b = obliquus ? tangens * 0.8f * 0.8f : 0.0f;
    _aperire(&t, &terra, 0.8f, frictio, ZEPHYRUM);
    corpora_convexum_capsa(_v(0.6f, 0.25f, 0.5f), &k);
    n = _v(-terra.a / 0.8f / l, 1.0f / l, -terra.b / 0.8f / l);
    s = _situs(stereometria_scalare(n, 0.25f));
    /* a sursum ad normalem */
    s.versio = stereometria_quaternio_ex_axe(stereometria_normalizare(
        stereometria_crux(_v(0.0f, 1.0f, 0.0f), n)),
        (f32)atan((f64)tangens));
    t.corpora[ZEPHYRUM] = _addere(&t, s, corpora_forma_convexum(&k),
        frictio);
    per (i = ZEPHYRUM; i < LX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    ante = corpora_situs(t.mundus, t.corpora[ZEPHYRUM]).positio;
    per (i = ZEPHYRUM; i < CXX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    post = corpora_situs(t.mundus, t.corpora[ZEPHYRUM]).positio;
    _claudere(&t);
    redde stereometria_longitudo(stereometria_subtrahere(post, ante));
}

interior vacuum
_sectio_clivi (
    CredoContextus* contextus)
{
    f32 via;
    f32 speratum;

    (vacuum)contextus;
    CREDO_VERUM (_labi(0.5f, 0.6f, FALSUM) < 0.002f);
    CREDO_VERUM (_labi(0.5f, 0.6f, VERUM) < 0.002f);
    CREDO_VERUM (_labi(0.7f, 0.6f, FALSUM) > 0.5f);
    /* a = g (sin - mu cos); v0 = a t post I s; via II s */
    speratum  = 9.81f * (0.7f - 0.3f) / (f32)sqrt(1.49);
    speratum  = speratum * 1.0f * 2.0f + 0.5f * speratum * 4.0f;
    via       = _labi(0.7f, 0.3f, FALSUM);
    CREDO_F32_PROXIMUS (via / speratum, 1.0f, 0.03f);
    via       = _labi(0.7f, 0.3f, VERUM);
    CREDO_F32_PROXIMUS (via / speratum, 1.0f, 0.03f);
}

/* pila per commissuras: linea et energia */
interior vacuum
_sectio_commissurae (
    CredoContextus* contextus)
{
              Theatrum t;
                 Terra terra = _terra();
    StereometriaVector p;
    StereometriaVector v;
                   f32 maxima  = 0.0f;
                   f32 altum   = 0.0f;
                   i32 i;

    (vacuum)contextus;
    /* planum: per diagonales et ordines, X m/s */
    _aperire(&t, &terra, 0.5f, 0.6f, ZEPHYRUM);
    t.corpora[ZEPHYRUM] = _addere(&t, _situs(_v(0.0f, 0.3f, 0.0f)),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f), 0.6f);
    CREDO_VERUM (corpora_velocitatem_ponere(t.mundus,
        t.corpora[ZEPHYRUM], _v(9.0f, 0.0f, 4.0f), _v(4.0f / 0.3f, 0.0f,
        -9.0f / 0.3f)));
    per (i = ZEPHYRUM; i < DC; i++)
    {
        f32 d;

        corpora_gradi(t.mundus, NIHIL);
        p       = corpora_situs(t.mundus, t.corpora[ZEPHYRUM]).positio;
        d       = (f32)fabs((f64)(p.x * 4.0f - p.z * 9.0f)) / 9.848858f;
        maxima  = d > maxima ? d : maxima;
        d       = (f32)fabs((f64)(p.y - 0.3f));
        altum   = d > altum ? d : altum;
    }
    v = corpora_velocitas(t.mundus, t.corpora[ZEPHYRUM]);
    imprimere("\n    pila per C m: a linea %.5f m, altitudo %.5f m, "
        "celeritas %.5f\n", (f64)maxima, (f64)altum,
        (f64)(stereometria_longitudo(v) / 9.848858f));
    CREDO_VERUM (maxima < 0.001f);
    CREDO_VERUM (altum < 0.006f);
    /* volutatio materiae eam paulum tardat, ut in solo plano */
    CREDO_F32_PROXIMUS (stereometria_longitudo(v) / 9.848858f, 1.0f,
        0.003f);
    CREDO_VERUM (p.x > 85.0f);
    _claudere(&t);
    /* clivus obliquus: recta deorsum, v^2 = 2 g h / 1.4 */
    terra.a = 0.06f;
    terra.b = 0.11f;
    _aperire(&t, &terra, 0.5f, 0.6f, ZEPHYRUM);
    p = stereometria_normalizare(_v(-0.12f, 1.0f, -0.22f));
    t.corpora[ZEPHYRUM] = _addere(&t, _situs(stereometria_scalare(p,
        0.3f)), corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f),
        0.6f);
    per (i = ZEPHYRUM; i < CD; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    v  = corpora_velocitas(t.mundus, t.corpora[ZEPHYRUM]);
    p  = stereometria_subtrahere(corpora_situs(t.mundus,
        t.corpora[ZEPHYRUM]).positio, stereometria_scalare(p, 0.3f));
    imprimere("    clivus: descensus %.2f m, energia %.4f, latus %.5f "
        "m\n", (f64)-p.y, (f64)(stereometria_productum(v, v) * 1.4f
        / (2.0f * 9.81f * -p.y)), (f64)((p.x * 0.22f - p.z * 0.12f)
        / 0.2505993f));
    CREDO_VERUM (p.y < -5.0f);
    CREDO_F32_PROXIMUS (stereometria_productum(v, v) * 1.4f / (2.0f
        * 9.81f * -p.y), 1.0f, 0.02f);
    CREDO_F32_PROXIMUS ((p.x * 0.22f - p.z * 0.12f) / 0.2505993f, 0.0f,
        0.01f);
    _claudere(&t);
}

interior vacuum
_acervum_struere (
    Theatrum* t,
         i64  semen)
{
    Sors s;
     i32 i;

    sors_seminare(&s, semen, ZEPHYRUM);
    per (i = ZEPHYRUM; i < ACERVUS; i++)
    {
        CorporaConvexum k;
           CorporaForma f;
           CorporaSitus situs;

        situs.versio     = _versio(&s);
        situs.positio.x  = (sors_f32(&s) - 0.5f) * 6.0f;
        situs.positio.z  = (sors_f32(&s) - 0.5f) * 6.0f;
        situs.positio.y  = 3.0f + (f32)i * 0.3f;
        si (i % IV == ZEPHYRUM)
        {
            _dolium(0.4f, 0.5f, &k);
            f = corpora_forma_convexum(&k);
        }
        alioquin si (i % IV == I)
        {
            corpora_convexum_capsa(_v(0.4f, 0.3f, 0.5f), &k);
            f = corpora_forma_convexum(&k);
        }
        alioquin si (i % IV == II)
        {
            f = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.35f);
        }
        alioquin
        {
            f = corpora_forma_capsula(_v(0.0f, -0.4f, 0.0f), _v(0.0f,
                0.4f, 0.0f), 0.25f);
        }
        t->corpora[i] = _addere(t, situs, f, 0.6f);
    }
}

interior vacuum
_vallem_aperire (
    Theatrum* t,
       Terra* terra)
{
    *terra          = _terra();
    terra->vallis   = 0.05f;
    terra->fluctus  = 0.3f;
    _aperire(t, terra, 0.7f, 0.6f, ZEPHYRUM);
}

interior i32
_vallem_currere (
    s32 operarii,
    b32 cum_filis,
    i32 gradus)
{
    Theatrum  t;
       Terra  terra;
    Opifices* o = NIHIL;
         i32  digestum;
         i32  i;

    _vallem_aperire(&t, &terra);
    _acervum_struere(&t, SEMEN);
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
_sectio_vallis (
    CredoContextus* contextus)
{
         Theatrum t;
            Terra terra;
    CorporaNumeri n;
              i32 i;
              f32 imum = 1.0f;

    (vacuum)contextus;
    _vallem_aperire(&t, &terra);
    _acervum_struere(&t, SEMEN);
    per (i = ZEPHYRUM; i < MMM; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        corpora_numeri(t.mundus, &n);
        si (n.vigilantia == ZEPHYRUM && i > CCC)
        {
            frange;
        }
    }
    CREDO_VERUM (corpora_sani(t.mundus));
    per (i = ZEPHYRUM; i < ACERVUS; i++)
    {
        StereometriaVector p = corpora_situs(t.mundus,
            t.corpora[i]).positio;
        f32 h = p.y - corpora_clivus_altitudo(t.clivus, p.x, p.z,
            NIHIL);

        imum = h < imum ? h : imum;
    }
    imprimere("\n    vallis: gradus %u, vigilant %u, centrum imum %.3f "
        "supra solum, tesserae %u\n", n.gradus, n.vigilantia,
        (f64)imum, corpora_clivus_impletae(t.clivus));
    CREDO_AEQUALIS_I32 (n.vigilantia, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.paria_omissa, ZEPHYRUM);
    CREDO_VERUM (imum > 0.18f);
    _claudere(&t);
}

interior vacuum
_sectio_iugum (
    CredoContextus* contextus)
{
           Theatrum t;
              Terra terra = _terra();
    CorporaConvexum k;
 StereometriaVector p;
                i32 i;

    (vacuum)contextus;
    /* tectum: iugum secundum z in x = 0; tabula in eo librata */
    terra.iugum = 0.5f;
    _aperire(&t, &terra, 1.0f, 0.8f, ZEPHYRUM);
    corpora_convexum_capsa(_v(1.5f, 0.1f, 1.7f), &k);
    t.corpora[ZEPHYRUM]  = _addere(&t, _situs(_v(0.0f, 0.1f, 0.3f)),
        corpora_forma_convexum(&k), 0.8f);
    /* capsula trans iugum; pila in ipso iugo ad latus pellitur */
    t.corpora[I]         = _addere(&t, _situs(_v(0.0f, 0.25f, 6.5f)),
        corpora_forma_capsula(_v(-0.8f, 0.0f, 0.0f), _v(0.8f, 0.0f,
        0.0f), 0.25f), 0.8f);
    t.corpora[II]        = _addere(&t, _situs(_v(0.05f, 0.35f, 12.5f)),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f), 0.8f);
    per (i = ZEPHYRUM; i < LX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    p = corpora_situs(t.mundus, t.corpora[ZEPHYRUM]).positio;
    CREDO_F32_PROXIMUS (p.y, 0.1f, 0.012f);
    CREDO_F32_PROXIMUS (p.x, 0.0f, 0.01f);
    p = corpora_situs(t.mundus, t.corpora[I]).positio;
    CREDO_F32_PROXIMUS (p.y, 0.25f, 0.012f);
    per (i = ZEPHYRUM; i < CLXXX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    p = corpora_situs(t.mundus, t.corpora[II]).positio;
    CREDO_VERUM (p.x > 2.0f);
    /* superficies dextra: 0.3 per normalem */
    CREDO_F32_PROXIMUS ((p.y + 0.5f * p.x) / 1.118034f, 0.3f, 0.012f);
    _claudere(&t);
    /* cacumen: tabula in puncto uno */
    terra         = _terra();
    terra.vallis  = -0.3f;
    _aperire(&t, &terra, 1.0f, 0.8f, ZEPHYRUM);
    corpora_convexum_capsa(_v(0.9f, 0.1f, 0.9f), &k);
    {
             CorporaForma f = corpora_forma_convexum(&k);
             CorporaSitus s = _situs(_v(0.2f, 0.099f, 0.1f));
        CorporaSoliTactus c;

        CREDO_VERUM (corpora_clivus_quaerere(t.clivus, &f, &s, NIHIL,
            0.0f, &c));
        CREDO_AEQUALIS_I32 (c.punctorum, I);
        CREDO_F32_PROXIMUS (c.puncta[ZEPHYRUM].profunditas, 0.001f,
            1.0e-5f);
        CREDO_F32_PROXIMUS (c.puncta[ZEPHYRUM].normalis.y, 1.0f,
            1.0e-6f);
        CREDO_F32_PROXIMUS (c.puncta[ZEPHYRUM].locus.x, 0.0f, 1.0e-5f);
    }
    t.corpora[ZEPHYRUM] = _addere(&t, _situs(_v(0.0f, 0.5f, 0.0f)),
        corpora_forma_convexum(&k), 0.8f);
    per (i = ZEPHYRUM; i < LX; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
        p = corpora_situs(t.mundus, t.corpora[ZEPHYRUM]).positio;
        CREDO_VERUM (p.y > 0.05f || p.x * p.x + p.z * p.z > 0.3f);
    }
    _claudere(&t);
}

interior vacuum
_sectio_celeres (
    CredoContextus* contextus)
{
               Terra terra = _terra();
                Sors s;
                 i32 perdita = ZEPHYRUM;
                 f32 pessima = 0.0f;
                 i32 i;

    (vacuum)contextus;
    terra.fluctus = 1.5f;
    sors_seminare(&s, SEMEN + I, ZEPHYRUM);
    per (i = ZEPHYRUM; i < CELERES; i += L)
    {
        Theatrum t;
             i32 k;
             i32 g;

        _aperire(&t, &terra, 1.0f, 0.6f, ZEPHYRUM);
        per (k = ZEPHYRUM; k < L; k++)
        {
               CorporaConvexum solidum;
            StereometriaVector v;
                           f32 celeritas = 20.0f + sors_f32(&s)
                               * 170.0f;
                  CorporaForma f;
                  CorporaSitus situs;

            situs.versio     = _versio(&s);
            situs.positio.x  = (f32)(k % X) * 4.0f;
            situs.positio.z  = (f32)(k / X) * 4.0f;
            situs.positio.y  = 2.0f + sors_f32(&s) * 6.0f;
            si (k % III == ZEPHYRUM)
            {
                corpora_convexum_capsa(_v(0.1f, 0.15f, 0.2f), &solidum);
                f = corpora_forma_convexum(&solidum);
            }
            alioquin si (k % III == I)
            {
                f = corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.1f);
            }
            alioquin
            {
                f = corpora_forma_capsula(_v(0.0f, -0.2f, 0.0f),
                    _v(0.0f, 0.2f, 0.0f), 0.08f);
            }
            v.x = sors_f32(&s) - 0.5f;
            v.y = -sors_f32(&s) * 0.9f - 0.05f;
            v.z = sors_f32(&s) - 0.5f;
            v             =
                stereometria_scalare(stereometria_normalizare(v),
                celeritas);
            t.corpora[k]  = _addere(&t, situs, f, 0.6f);
            CREDO_VERUM (corpora_velocitatem_ponere(t.mundus,
                t.corpora[k], v, _v(3.0f, 5.0f, 1.0f)));
        }
        per (g = ZEPHYRUM; g < CLXXX; g++)
        {
            corpora_gradi(t.mundus, NIHIL);
            per (k = ZEPHYRUM; k < L; k++)
            {
                StereometriaVector p = corpora_situs(t.mundus,
                    t.corpora[k]).positio;
                f32 d = corpora_clivus_altitudo(t.clivus, p.x, p.z,
                    NIHIL) - p.y;

                pessima = d > pessima ? d : pessima;
                si (g == CLXXIX && d > 0.0f)
                {
                    perdita++;
                }
            }
        }
        _claudere(&t);
    }
    imprimere("\n    celeres: perdita %u ex %u, centrum infimum %.4f m "
        "sub solo\n", perdita, (i32)CELERES, (f64)pessima);
    CREDO_AEQUALIS_I32 (perdita, ZEPHYRUM);
    CREDO_VERUM (pessima < 0.05f);
    /* supra iugum volans: planum adversi lateris ultra iugum productum
     * nihil est */
    {
                  Theatrum t;
           CorporaConvexum k;
        StereometriaVector v;

        terra        = _terra();
        terra.iugum  = 1.0f;
        terra.b      = 0.5f;
        _aperire(&t, &terra, 1.0f, 0.6f, ZEPHYRUM);
        corpora_convexum_capsa(_v(0.1f, 0.1f, 0.1f), &k);
        t.corpora[ZEPHYRUM] = _addere(&t, _situs(_v(-2.6f, 0.6f, 0.4f)),
            corpora_forma_convexum(&k), 0.6f);
        CREDO_VERUM (corpora_velocitatem_ponere(t.mundus,
            t.corpora[ZEPHYRUM], _v(120.0f, 0.0f, 0.0f), _v(0.0f, 0.0f,
            0.0f)));
        corpora_gradi(t.mundus, NIHIL);
        corpora_gradi(t.mundus, NIHIL);
        v = corpora_velocitas(t.mundus, t.corpora[ZEPHYRUM]);
        CREDO_VERUM (v.x > 119.0f && v.y < 0.0f);
        _claudere(&t);
    }
}

/* iter sphaerae contra iudicem qui passibus minimis it */
interior vacuum
_sectio_iter (
    CredoContextus* contextus)
{
         Theatrum t;
            Terra terra = _terra();
             Sors s;
              i32 tangunt  = ZEPHYRUM;
              i32 mala     = ZEPHYRUM;
              i32 i;

    (vacuum)contextus;
    terra.fluctus = 1.5f;
    _aperire(&t, &terra, 1.0f, 0.6f, ZEPHYRUM);
    sors_seminare(&s, SEMEN + II, ZEPHYRUM);
    per (i = ZEPHYRUM; i < ITINERA; i++)
    {
        StereometriaVector a;
        StereometriaVector d;
           CorporaOffensio o;
               CorporaIter iter;
                       f32 radius    = 0.05f + sors_f32(&s) * 0.3f;
                       f32 iudicium  = 2.0f;
                       b32 tangit;
                       i32 k;

        a.x = sors_f32(&s) * 10.0f;
        a.z = sors_f32(&s) * 10.0f;
        a.y = 1.5f + sors_f32(&s) * 2.0f;
        d.x = (sors_f32(&s) - 0.5f) * 16.0f;
        d.z = (sors_f32(&s) - 0.5f) * 16.0f;
        d.y = -sors_f32(&s) * 4.0f;
        memset(&iter, ZEPHYRUM, magnitudo(iter));
        iter.a       = a;
        iter.b       = stereometria_addere(a, d);
        iter.radius  = radius;
        tangit       = corpora_iter_quaerere(t.mundus, &iter, NIHIL,
            ZEPHYRUM, &o);
        per (k = ZEPHYRUM; k <= MM; k++)
        {
             CorporaForma f = corpora_forma_sphaera(
                 stereometria_addere(a, stereometria_scalare(d, (f32)k
                 / 2000.0f)), radius);
                 CorporaSitus nullus = corpora_situs_identitas();
            CorporaSoliTactus x;

            si (   corpora_clivus_quaerere(t.clivus, &f, &nullus, NIHIL,
                    0.0f, &x)
                && x.puncta[ZEPHYRUM].profunditas > 1.0e-4f)
            {
                iudicium = (f32)k / 2000.0f;
                frange;
            }
        }
        tangunt += tangit ? I : ZEPHYRUM;
        si (   (tangit ? o.pars : 2.0f) > iudicium + 0.003f
            || (tangit && iudicium < 2.0f && o.pars < iudicium - 0.02f)
            || (tangit && iudicium > 1.0f && o.pars < 0.97f))
        {
            mala++;
            imprimere("\n    iter %u: %.4f contra %.4f", i, (f64)(tangit
                ? o.pars : 2.0f), (f64)iudicium);
        }
        si (tangit)
        {
            CREDO_VERUM (o.genus == CORPORA_OFFENDIT_SOLUM);
            CREDO_VERUM (o.normalis.y > 0.0f);
        }
    }
    imprimere("\n    itinera: tangunt %u ex %u, mala %u\n", tangunt,
        (i32)ITINERA, mala);
    CREDO_VERUM (tangunt > C && tangunt < ITINERA - XX);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);
    _claudere(&t);
    /* post iugum: linea non patet, vis non pervenit */
    terra        = _terra();
    terra.iugum  = 1.0f;
    _aperire(&t, &terra, 1.0f, 0.6f, ZEPHYRUM);
    CREDO_FALSUM (corpora_linea_patet(t.mundus, _v(-2.0f, -1.5f, 0.0f),
        _v(2.0f, -1.5f, 0.0f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(-2.0f, 0.1f, 0.0f),
        _v(2.0f, 0.1f, 0.0f)));
    t.corpora[ZEPHYRUM]  = _addere(&t, _situs(_v(2.0f, -1.5f, 0.0f)),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f), 0.6f);
    t.corpora[I]         = _addere(&t, _situs(_v(-2.0f, -1.5f, 3.0f)),
        corpora_forma_sphaera(_v(0.0f, 0.0f, 0.0f), 0.3f), 0.6f);
    {
        CorporaVis vis = corpora_vis_ordinaria(_v(-2.0f, -1.5f, 0.0f),
            8.0f, 100.0f);
        CorporaVisTactus tactus;

        CREDO_FALSUM (corpora_vis_tangit(t.mundus, &vis,
            t.corpora[ZEPHYRUM], &tactus));
        CREDO_VERUM (corpora_vis_tangit(t.mundus, &vis, t.corpora[I],
            &tactus));
    }
    _claudere(&t);
}

interior vacuum
_sectio_status (
    CredoContextus* contextus)
{
          Theatrum  t;
          Theatrum  u;
             Terra  terra;
     CorporaMundus* nudus;
            vacuum* status;
    memoriae_index  octeti;
               i32  digestum;
               i32  i;

    (vacuum)contextus;
    _vallem_aperire(&t, &terra);
    _acervum_struere(&t, SEMEN);
    per (i = ZEPHYRUM; i < CL; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    octeti = corpora_status_magnitudo(t.mundus);
    status = piscina_allocare(t.piscina, octeti);
    CREDO_NECESSE (status != NIHIL);
    CREDO_VERUM (corpora_servare(t.mundus, status, octeti));
    per (i = ZEPHYRUM; i < CC; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    digestum = corpora_digestum(t.mundus);
    /* idem mundus, tesseris oblitis */
    CREDO_VERUM (corpora_restituere(t.mundus, status, octeti));
    corpora_clivus_oblivisci(t.clivus);
    per (i = ZEPHYRUM; i < CC; i++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    CREDO_AEQUALIS_I32 (corpora_digestum(t.mundus), digestum);
    /* mundus alius, tesserae IV solae */
    _aperire(&u, &terra, 0.7f, 0.6f, IV);
    CREDO_VERUM (corpora_restituere(u.mundus, status, octeti));
    per (i = ZEPHYRUM; i < CC; i++)
    {
        corpora_gradi(u.mundus, NIHIL);
    }
    CREDO_AEQUALIS_I32 (corpora_digestum(u.mundus), digestum);
    CREDO_AEQUALIS_I32 ((i32)corpora_restitutionis_causa(u.mundus,
        status, octeti), (i32)CORPORA_RESTITUTIO_LICET);
    /* altitudines aliae recusantur, mundo intacto */
    {
        Theatrum v;
           Terra aliena = terra;

        aliena.vallis += 0.0001f;
        _aperire(&v, &aliena, 0.7f, 0.6f, ZEPHYRUM);
        digestum = corpora_digestum(v.mundus);
        CREDO_AEQUALIS_I32 ((i32)corpora_restitutionis_causa(v.mundus,
            status, octeti), (i32)CORPORA_RESTITUTIO_CLIVUS_ALIUS);
        CREDO_FALSUM (corpora_restituere(v.mundus, status, octeti));
        CREDO_AEQUALIS_I32 (corpora_digestum(v.mundus), digestum);
        _claudere(&v);
    }
    /* mundus sine clivo statum recusat */
    {
        CorporaCapacitas c = corpora_capacitas_ordinaria();

        c.corpora  = CXXVIII;
        c.formae   = CXXVIII;
        c.convexa  = CXXVIII;
        c.tactus   = 4096u;
        nudus      = corpora_creare(u.piscina, &c, NIHIL);
        CREDO_NECESSE (nudus != NIHIL);
        CREDO_FALSUM (corpora_restituere(nudus, status, octeti));
        CREDO_AEQUALIS_I32 ((i32)corpora_restitutionis_causa(nudus,
            status, octeti), (i32)CORPORA_RESTITUTIO_SINE_CLIVO);
    }
    _claudere(&u);
    _claudere(&t);
}

/* tabula mutata, materia mutata, status vetus sine summa */
interior vacuum
_sectio_clivus_servatus (
    CredoContextus* contextus)
{
               Piscina* piscina = piscina_generare_dynamicum(
                   "probatio_clivus_servatus", 1048576u);
           CorporaMundus* mundus;
       CorporaCliviMores  mores;
     CorporaClivusTabula  tabula;
          CorporaMateria  materia = corpora_materia_ordinaria();
                     f32  altitudines[XXX];
                      i8  genera[XX];
    insignatus character* status;
          memoriae_index  octeti;
                     i32  versio  = II;
                     i32  k;

    (vacuum)contextus;
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    memset(genera, ZEPHYRUM, magnitudo(genera));
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        altitudines[k] = 0.1f * (f32)(k % IV);
    }
    tabula.columnae     = VI;
    tabula.ordines      = V;
    tabula.altitudines  = altitudines;
    tabula.genera       = genera;
    mundus              = corpora_creare(piscina, NIHIL, NIHIL);
    mores.clivus        = corpora_clivus_tabulae(piscina, 0.0f, 0.0f,
        1.0f, &tabula);
    mores.materiae    = &materia;
    mores.materiarum  = I;
    CREDO_NECESSE (mundus != NIHIL && mores.clivus != NIHIL);
    /* sine clivo status idem est ac ante summam clivi */
    octeti = corpora_status_magnitudo(mundus);
    status = (insignatus character*)piscina_allocare(piscina, octeti);
    CREDO_NECESSE (status != NIHIL);
    CREDO_VERUM (corpora_servare(mundus, status, octeti));
    memcpy(&k, status + magnitudo(i32), magnitudo(k));
    CREDO_AEQUALIS_I32 (k, versio);
    CREDO_VERUM (corpora_clivum_ponere(mundus, &mores));
    CREDO_VERUM (corpora_servare(mundus, status, octeti));

#define IUDICATUR(causa) \
    CREDO_AEQUALIS_I32 ((i32)corpora_restitutionis_causa(mundus, \
        status, octeti), (i32)(causa))

    IUDICATUR(CORPORA_RESTITUTIO_LICET);
    /* altitudo una, a corporibus procul (nullum adest) */
    altitudines[XXIX] += 0.001f;
    corpora_clivus_oblivisci(mores.clivus);
    IUDICATUR(CORPORA_RESTITUTIO_CLIVUS_ALIUS);
    CREDO_FALSUM (corpora_restituere(mundus, status, octeti));
    altitudines[XXIX] = 0.1f * (f32)(XXIX % IV);
    corpora_clivus_oblivisci(mores.clivus);
    IUDICATUR(CORPORA_RESTITUTIO_LICET);
    genera[XIX] = I;
    corpora_clivus_oblivisci(mores.clivus);
    IUDICATUR(CORPORA_RESTITUTIO_CLIVUS_ALIUS);
    genera[XIX] = ZEPHYRUM;
    corpora_clivus_oblivisci(mores.clivus);
    materia.frictio += 0.01f;
    CREDO_VERUM (corpora_clivum_ponere(mundus, &mores));
    IUDICATUR(CORPORA_RESTITUTIO_CLIVUS_ALIUS);
    /* status ante summam servatus accipitur */
    memcpy(status + magnitudo(i32), &versio, magnitudo(versio));
    IUDICATUR(CORPORA_RESTITUTIO_LICET);
    CREDO_VERUM (corpora_restituere(mundus, status, octeti));
    status[octeti - I] ^= I;
    IUDICATUR(CORPORA_RESTITUTIO_CORRUPTA);
    CREDO_AEQUALIS_I32 ((i32)corpora_restitutionis_causa(mundus,
        status, octeti - I), (i32)CORPORA_RESTITUTIO_ALIENA);
#undef IUDICATUR
    piscina_destruere(piscina);
}

interior vacuum
_sectio_regulae (
    CredoContextus* contextus)
{
             Theatrum t;
                Terra terra  = _terra();
     CorporaSoliMores soli   = corpora_solum_ordinarium();
    CorporaCliviMores mores;
  CorporaClivusTabula tabula;
       CorporaMateria materiae[II];
      CorporaConvexum k;
                  f32 via[II];
                  i32 i;

    (vacuum)contextus;
    /* foramen in clivo recusatur, cum causa */
    _aperire(&t, &terra, 1.0f, 0.6f, ZEPHYRUM);
    CREDO_FALSUM (corpora_foramen_petere(t.mundus, 0.0f, 0.0f, 1.0f));
    CREDO_VERUM (corpora_foramen_causa(t.mundus)
        == CORPORA_FORAMEN_IN_CLIVO);
    CREDO_FALSUM (corpora_solum_ponere(t.mundus, &soli));
    CREDO_VERUM (corpora_clivum_ponere(t.mundus, NIHIL));
    CREDO_VERUM (corpora_foramen_causa(t.mundus)
        == CORPORA_FORAMEN_SINE_SOLO);
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &soli));
    CREDO_VERUM (corpora_foramen_causa(t.mundus)
        == CORPORA_FORAMEN_LICET);
    CREDO_VERUM (corpora_foramen_petere(t.mundus, 0.0f, 0.0f, 1.0f));
    /* genera: cellae x < 32 glacies, ceterae asperae */
    memset(&mores, ZEPHYRUM, magnitudo(mores));
    CREDO_FALSUM (corpora_clivum_ponere(t.mundus, &mores));
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    per (i = ZEPHYRUM; i < (LATUS_TABULAE - I) * (LATUS_TABULAE - I);
        i++)
    {
        t.genera[i] = i % (LATUS_TABULAE - I) < XXXII ? (i8)I
            : (i8)ZEPHYRUM;
    }
    tabula.columnae  = LATUS_TABULAE;
    tabula.ordines   = LATUS_TABULAE;
    tabula.numeri    = t.numeri;
    tabula.scala     = 0.01f;
    tabula.genera    = t.genera;
    mores.clivus     = corpora_clivus_tabulae(t.piscina, -32.0f, -32.0f,
        1.0f, &tabula);
    CREDO_NECESSE (mores.clivus != NIHIL);
    materiae[ZEPHYRUM]   = corpora_materia_ordinaria();
    materiae[I]          = materiae[ZEPHYRUM];
    materiae[I].frictio  = 0.02f;
    mores.materiae       = materiae;
    mores.materiarum     = II;
    CREDO_FALSUM (corpora_clivum_ponere(t.mundus, &mores));
    CREDO_VERUM (corpora_solum_ponere(t.mundus, NIHIL));
    CREDO_VERUM (corpora_clivum_ponere(t.mundus, &mores));
    corpora_convexum_capsa(_v(0.4f, 0.3f, 0.4f), &k);
    per (i = ZEPHYRUM; i < II; i++)
    {
        t.corpora[i] = _addere(&t, _situs(_v(i == ZEPHYRUM ? 10.0f
            : -10.0f, 0.5f, -20.0f)), corpora_forma_convexum(&k), 0.6f);
        CREDO_VERUM (corpora_velocitatem_ponere(t.mundus, t.corpora[i],
            _v(0.0f, -2.0f, 5.0f), _v(0.0f, 0.0f, 0.0f)));
    }
    {
        b32 aspera   = FALSUM;
        b32 glacies  = FALSUM;
        i32 g;

        per (g = ZEPHYRUM; g < CXX; g++)
        {
            constans CorporaIctus* ictus;
                              i32  numerus;

            corpora_gradi(t.mundus, NIHIL);
            ictus = corpora_ictus(t.mundus, &numerus);
            per (i = ZEPHYRUM; i < numerus; i++)
            {
                i32 genus = corpora_superficies(t.mundus,
                    ictus[i].locus);

                CREDO_AEQUALIS_I32 (genus, ictus[i].locus.x < 0.0f ? I
                    : ZEPHYRUM);
                glacies  = glacies || genus == I;
                aspera   = aspera || genus == ZEPHYRUM;
            }
        }
        CREDO_VERUM (aspera && glacies);
    }
    per (i = ZEPHYRUM; i < II; i++)
    {
        via[i] = corpora_situs(t.mundus, t.corpora[i]).positio.z
            + 20.0f;
    }
    CREDO_VERUM (via[ZEPHYRUM] < 3.5f && via[I] > 6.0f);
    _claudere(&t);
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    i32 sine = _vallem_currere(ZEPHYRUM, FALSUM, CCC);

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_vallem_currere(I, VERUM, CCC), sine);
    CREDO_AEQUALIS_I32 (_vallem_currere(IV, VERUM, CCC), sine);
    si (sine != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", sine);
    }
    CREDO_AEQUALIS_I32 (sine, BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "reticulum", _sectio_reticulum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudex", _sectio_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "planum", _sectio_planum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivi", _sectio_clivi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "commissurae", _sectio_commissurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vallis", _sectio_vallis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iugum", _sectio_iugum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeres", _sectio_celeres, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "clivus servatus", _sectio_clivus_servatus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "regulae", _sectio_regulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_clivus", SECTIONES);
}
