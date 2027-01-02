/* probatio_mundus_oculus.c - mundus ex oculo libero (mundus_oculus.h)
 *
 * Locus fictus: solum XV tegularum denarum (x, z in [0, 40], y 0;
 * tegula ultima x [30, 40] z [30, 40] deest) et moles solida alta V
 * super x [18, 22] z [22, 30].
 *
 * situs: situs ordinarius; gyrus post corpus. ponere: oculus post
 * scopum, solum et moles eum impediunt, nimis prope tollitur. quadrum:
 * locus et corpus in pictura una, tectum, partes extra visum
 * praeteritae pictura eadem manente, redactio, lux in mundo fixa,
 * argumenta mala.
 */

#include "latina.h"
#include "piscina.h"
#include "thema.h"
#include "dithering.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_pictura.h"
#include "filum.h"
#include "statua_glb.h"
#include "mundus_solum.h"
#include "mundus.h"
#include "mundus_pictura.h"
#include "mundus_oculus.h"
#include "credo.h"
#include "mundus_locus_fictus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define VIA_FUNGI   "probationes/fixa/statuae/fungus.glb"
#define FUNDUS      0x55
#define LATITUDO    CLX
#define ALTITUDO    CXX
#define TEGULAE     XV

nomen structura {
              Statua* locus;
    MundusOculiLocus* paratus;
              Mundus  mundus;
        MundusCorpus  corpus;
         MundusForma  forma;
                 b32  activi[XVI];
} Theatrum;

/* locus: tegulae X x X et moles */
interior Statua*
_locus (
    CredoContextus* c)
{
    LociFictiQuadratum q[TEGULAE + I];
                   i32 k;

    per (k = ZEPHYRUM; k < TEGULAE; k++)
    {
        q[k] = loci_ficti_quadratum((f32)(k % IV) * 10.0f,
            (f32)(k % IV) * 10.0f + 10.0f, (f32)(k / IV) * 10.0f,
            (f32)(k / IV) * 10.0f + 10.0f, 0.0f, 0.0f,
            LOCI_FICTI_GRESSIBILE);
    }
    q[TEGULAE] = loci_ficti_quadratum(18.0f, 22.0f, 22.0f, 30.0f, 5.0f,
        5.0f, STATUA_SIGNUM_SOLIDUM);
    redde loci_ficti_statua(c, q, TEGULAE + I);
}

interior Theatrum*
_theatrum (
    CredoContextus* c,
               f32  x,
               f32  z)
{
         Theatrum* t = (Theatrum*)loci_ficti_memoria(c,
             magnitudo(Theatrum));
    StatuaFructus f;

    /* locus fictus communis hic non adhibetur */
    (vacuum)loci_ficti_locus;
    thema_initiare();
    dithering_praeparare_omnes(t->activi);
    t->locus            = _locus(c);
    t->paratus          = mundus_oculi_locus_creare(t->locus,
        c->piscina);
    t->mundus.solum     = mundus_solum_struere(t->locus, c->piscina);
    t->mundus.corpora   = &t->corpus;
    t->mundus.corporum  = I;
    f = statua_glb_legere(filum_legere_totum(VIA_FUNGI, c->piscina),
        c->piscina);
    CREDO_NECESSE (f.successus);
    t->forma          = mundus_forma(f.statua, c->piscina);
    t->corpus.radius  = MUNDUS_CORPORIS_RADIUS;
    CREDO_NECESSE (t->paratus != NIHIL);
    CREDO_NECESSE (t->mundus.solum != NIHIL);
    CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus, x, z));
    redde t;
}

interior vacuum
_sectio_situs (
    CredoContextus* c)
{
      MundusOculiSitus s = mundus_oculi_situs(33.0f);
    StereometriaVector axis;
                   f32 facies;
                   i32 k;

    (vacuum)c;
    CREDO_F32_PROXIMUS (s.gyrus, 33.0f, 0.0001f);
    CREDO_F32_PROXIMUS (s.inclinatio, MUNDUS_OCULI_INCLINATIO, 0.0001f);
    CREDO_F32_PROXIMUS (s.distantia, MUNDUS_OCULI_DISTANTIA, 0.0001f);
    CREDO_F32_PROXIMUS (s.campus, MUNDUS_OCULI_CAMPUS, 0.0001f);
    /* oculus post corpus eodem spectat quo corpus: facies f est
     * (sin f, 0, cos f) */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        facies  = (f32)k * 45.0f + 10.0f;
        axis    = statua_oculi_axis(mundus_oculi_gyrus_post(facies),
            0.0f);
        CREDO_F32_PROXIMUS (axis.x,
            (f32)sin((f64)facies * 3.14159265358979 / 180.0), 0.0001f);
        CREDO_F32_PROXIMUS (axis.z,
            (f32)cos((f64)facies * 3.14159265358979 / 180.0), 0.0001f);
    }
}

/* scopus in medium picturae LXIV x LXIV cadit */
interior vacuum
_scopus_in_medio (
           CredoContextus* c,
    constans StatuaOculus* o,
                      f32  x,
                      f32  y,
                      f32  z)
{
    f32 px  = 0.0f;
    f32 py  = 0.0f;
    f32 d   = 0.0f;

    (vacuum)c;
    CREDO_VERUM (statua_oculus_proicere(o, LXIV, LXIV,
        stereometria_vector(x, y, z), &px, &py, &d));
    CREDO_F32_PROXIMUS (px, 32.0f, 0.01f);
    CREDO_F32_PROXIMUS (py, 32.0f, 0.01f);
}

/* NATANS: scopus supra aquam, ergo distantia plena; in vado et in
 * solo oculus idem ac sine aqua */
interior vacuum
_sectio_natans (
    CredoContextus* c)
{
            Theatrum* t      = _theatrum(c, 20.0f, 10.0f);
            Theatrum* sicca  = _theatrum(c, 20.0f, 10.0f);
         MundusSolum* solum;
    MundusOculiSitus  s  = mundus_oculi_situs(180.0f);
        StatuaOculus  a;
        StatuaOculus  b;
                 f32  prior   = 0.0f;
                 f32  saltus  = 0.0f;
                 i32  cellae;
                 i32  k;

    /* aqua ubique: superficies 0, fundus -5 */
    solum = mundus_solum_struere(t->locus, c->piscina);
    cellae = solum->latitudo * solum->altitudo;
    t->mundus.solum = solum;
    solum->fundi = (f32*)loci_ficti_memoria(c, cellae * magnitudo(f32));
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        si (solum->genera[k] == MUNDUS_SOLUM_GRESSIBILE)
        {
            solum->genera[k]  = MUNDUS_SOLUM_AQUA;
            solum->fundi[k]   = -5.0f;
        }
    }

    CREDO_GRADUS("natans: distantia plena, etiam paulum sursum");
    t->corpus.y = -MUNDUS_NATANDI_PROFUNDUM;
    CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
        ZEPHYRUM, 2.0f, &s), MUNDUS_OCULI_DISTANTIA, 0.0001f);
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &a));
    _scopus_in_medio(c, &a, 20.0f, MUNDUS_OCULI_SUPRA_AQUAM, 10.0f);
    s.inclinatio = MUNDUS_OCULI_INCLINATIO_INFIMA;
    CREDO_VERUM (mundus_oculi_distantia_libera(&t->mundus, ZEPHYRUM,
        2.0f, &s) > 5.0f);
    s.inclinatio = MUNDUS_OCULI_INCLINATIO;

    CREDO_GRADUS("altus scopus non tollitur");
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 4.0f, &s,
        &a));
    _scopus_in_medio(c, &a, 20.0f, 3.0f - MUNDUS_NATANDI_PROFUNDUM,
        10.0f);

    CREDO_GRADUS("usque ad vadum idem ac in solo; inde sine saltu");
    per (k = ZEPHYRUM; k <= 130; k++)
    {
        f32 y = -(f32)k * 0.01f;

        t->corpus.y      = y;
        sicca->corpus.y  = y;
        CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f,
            &s, &a));
        CREDO_VERUM (mundus_oculum_ponere(&sicca->mundus, ZEPHYRUM,
            2.0f, &s, &b));
        si (k < 90)
        {
            CREDO_VERUM (   a.locus.x == b.locus.x
                && a.locus.y == b.locus.y && a.locus.z == b.locus.z
                && a.inclinatio == b.inclinatio);
        }
        si (k > ZEPHYRUM)
        {
            f32 d = (f32)fabs((f64)(a.locus.y - prior));

            saltus = d > saltus ? d : saltus;
        }
        prior = a.locus.y;
    }
    imprimere("    natans: saltus maximus %.4f per 0.01 profundi\n",
        (f64)saltus);
    CREDO_VERUM (saltus < 0.05f);
}

interior vacuum
_sectio_ponere (
    CredoContextus* c)
{
              Theatrum* t = _theatrum(c, 20.0f, 20.0f);
      MundusOculiSitus  s = mundus_oculi_situs(0.0f);
          StatuaOculus  o;
          StatuaOculus  intactus;
    StereometriaVector  lux = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
                   f32 y = 0.0f;

    /* superficies cellae */
    CREDO_VERUM (mundus_solum_summum(t->mundus.solum, 20.0f, 20.0f,
        &y));
    CREDO_F32_PROXIMUS (y, 0.0f, 0.0001f);
    CREDO_VERUM (mundus_solum_summum(t->mundus.solum, 20.0f, 25.0f,
        &y));
    CREDO_F32_PROXIMUS (y, 5.0f, 0.0001f);
    y = 77.0f;
    CREDO_FALSUM (mundus_solum_summum(t->mundus.solum, -1.0f, 20.0f,
        &y));
    CREDO_FALSUM (mundus_solum_summum(t->mundus.solum, 20.0f, 41.0f,
        &y));
    /* tegula quae deest: cella intra tabulam, sed NIHIL */
    CREDO_FALSUM (mundus_solum_summum(t->mundus.solum, 35.0f, 35.0f,
        &y));
    CREDO_F32_PROXIMUS (y, 77.0f, 0.0001f);
    CREDO_FALSUM (mundus_solum_summum(NIHIL, 20.0f, 20.0f, &y));
    CREDO_FALSUM (mundus_solum_summum(t->mundus.solum, 20.0f, 20.0f,
        NIHIL));

    /* liber: gyrus CLXXX ad +z spectat, oculus ad -z retro. Scopus
     * (20, 1.5, 20); axis (0, -sin 18, cos 18); distantia VII */
    s.gyrus = 180.0f;
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_F32_PROXIMUS (o.locus.x, 20.0f, 0.001f);
    CREDO_F32_PROXIMUS (o.locus.y, 1.5f + 7.0f * 0.309017f, 0.001f);
    CREDO_F32_PROXIMUS (o.locus.z, 20.0f - 7.0f * 0.951057f, 0.001f);
    CREDO_F32_PROXIMUS (o.gyrus, 180.0f, 0.0001f);
    CREDO_F32_PROXIMUS (o.inclinatio, 18.0f, 0.0001f);
    CREDO_F32_PROXIMUS (o.campus, MUNDUS_OCULI_CAMPUS, 0.0001f);
    CREDO_F32_PROXIMUS (o.prope, MUNDUS_OCULI_PROPE, 0.0001f);
    CREDO_VERUM (o.illuminatum);
    CREDO_F32_PROXIMUS (o.lux.x, lux.x, 0.0001f);
    CREDO_F32_PROXIMUS (o.lux.y, lux.y, 0.0001f);
    CREDO_F32_PROXIMUS (o.lux.z, lux.z, 0.0001f);
    CREDO_VERUM (stereometria_longitudo(o.lux) > 0.9f);
    _scopus_in_medio(c, &o, 20.0f, 1.5f, 20.0f);
    /* altitudo corporis scopum movet */
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 4.0f, &s,
        &o));
    _scopus_in_medio(c, &o, 20.0f, 3.0f, 20.0f);

    /* inclinatio ad maximam cogitur */
    s.inclinatio = 89.0f;
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_F32_PROXIMUS (o.inclinatio, MUNDUS_OCULI_INCLINATIO_MAXIMA,
        0.0001f);

    /* in punctum datum: sine corpore, sine impedimentis */
    s.inclinatio  = 30.0f;
    s.distantia   = 50.0f;
    CREDO_VERUM (mundus_oculum_in_punctum(stereometria_vector(7.0f,
        -3.0f, 9.0f), &s, &o));
    _scopus_in_medio(c, &o, 7.0f, -3.0f, 9.0f);
    /* L unitates a scopo, XXX gradus deorsum: XXV supra scopum */
    CREDO_F32_PROXIMUS (o.locus.y, -3.0f + 25.0f, 0.001f);
    CREDO_F32_PROXIMUS ((o.locus.x - 7.0f) * (o.locus.x - 7.0f)
        + (o.locus.z - 9.0f) * (o.locus.z - 9.0f), 1875.0f, 0.05f);
    CREDO_F32_PROXIMUS (o.gyrus, s.gyrus, 0.0001f);
    CREDO_F32_PROXIMUS (o.campus, s.campus, 0.0001f);
    CREDO_VERUM (o.prope == MUNDUS_OCULI_PROPE);
    s.inclinatio = 89.0f;
    CREDO_VERUM (mundus_oculum_in_punctum(stereometria_vector(0.0f,
        0.0f, 0.0f), &s, &o));
    CREDO_F32_PROXIMUS (o.inclinatio, MUNDUS_OCULI_INCLINATIO_MAXIMA,
        0.0001f);
    CREDO_FALSUM (mundus_oculum_in_punctum(stereometria_vector(0.0f,
        0.0f, 0.0f), NIHIL, &o));
    CREDO_FALSUM (mundus_oculum_in_punctum(stereometria_vector(0.0f,
        0.0f, 0.0f), &s, NIHIL));
    s.distantia = 0.0f;
    CREDO_FALSUM (mundus_oculum_in_punctum(stereometria_vector(0.0f,
        0.0f, 0.0f), &s, &o));
    s.distantia = MUNDUS_OCULI_DISTANTIA;

    /* solum impedit: inclinatio -V (paulum sursum), distantia XVI,
     * linea retro descendit: y = 1.5 - d * sin 5 < 0.5 ultra d =
     * 11.4737; locus impedimenti per bisectionem quaeritur: liberum
     * ultimum intra 4 mm citra eum */
    s.inclinatio  = -5.0f;
    s.distantia   = 16.0f;
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_F32_PROXIMUS (o.locus.y, 1.5f - 11.472f * 0.087156f, 0.002f);
    CREDO_F32_PROXIMUS (o.locus.z, 20.0f - 11.472f * 0.996195f,
        0.004f);
    CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
        ZEPHYRUM, 2.0f, &s), 11.472f, 0.003f);
    CREDO_VERUM (mundus_oculi_distantia_libera(&t->mundus, ZEPHYRUM,
        2.0f, &s) <= 11.4738f);
    CREDO_F32_PROXIMUS (o.inclinatio, -5.0f, 0.0001f);
    CREDO_VERUM (o.locus.y >= MUNDUS_OCULI_SUPRA_SOLUM);
    _scopus_in_medio(c, &o, 20.0f, 1.5f, 20.0f);
    s.distantia = MUNDUS_OCULI_DISTANTIA;

    /* SURSUM: infra IMAM locus idem manet, visus solus ascendit,
     * continue, usque ad -MAXIMAM */
    {
        StatuaOculus infima;
                 i32 k;

        s.inclinatio = MUNDUS_OCULI_INCLINATIO_INFIMA;
        CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f,
            &s, &infima));
        per (k = V; k <= XC; k++)
        {
            f32 petita = k < LXXX ? -(f32)k
                : -MUNDUS_OCULI_INCLINATIO_MAXIMA;

            s.inclinatio = -(f32)k;
            CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM,
                2.0f, &s, &o));
            CREDO_F32_PROXIMUS (o.inclinatio, petita, 0.001f);
            CREDO_VERUM (   o.locus.x == infima.locus.x
                && o.locus.y == infima.locus.y
                && o.locus.z == infima.locus.z);
        }
    }

    /* moles impedit: gyrus 0 ad -z spectat, oculus ad +z retro, moles
     * a z = 22. z = 20 + d * cos 18 >= 22 ultra d = 2.1029; liberum
     * ultimum intra 4 mm citra (supra distantiam minimam) */
    s = mundus_oculi_situs(0.0f);
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_F32_PROXIMUS (o.locus.z, 20.0f + 2.101f * 0.951057f, 0.004f);
    CREDO_F32_PROXIMUS (o.locus.y, 1.5f + 2.101f * 0.309017f, 0.002f);
    CREDO_VERUM (o.locus.z < 22.0f);
    CREDO_F32_PROXIMUS (o.inclinatio, 18.0f, 0.0001f);

    /* DISTANTIA LIBERA: nihil impedit: distantia plena; argumenta
     * prava: 0. Corpus paulatim ad molem it: distantia libera
     * paulatim decrescit, numquam gradatim salit (ante bisectionem
     * saltus 0.25 erant) */
    {
        MundusOculiSitus liber = mundus_oculi_situs(180.0f);
                     f32 prior;
                     f32 nunc;
                     f32 saltus = 0.0f;
                     i32 k;

        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            ZEPHYRUM, 2.0f, &liber), MUNDUS_OCULI_DISTANTIA, 0.0001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(NIHIL,
            ZEPHYRUM, 2.0f, &liber), 0.0f, 0.0001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            I, 2.0f, &liber), 0.0f, 0.0001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            ZEPHYRUM, 2.0f, NIHIL), 0.0f, 0.0001f);
        liber.distantia = 0.0f;
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            ZEPHYRUM, 2.0f, &liber), 0.0f, 0.0001f);
        prior = mundus_oculi_distantia_libera(&t->mundus, ZEPHYRUM,
            2.0f, &s);
        per (k = I; k <= L; k++)
        {
            CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus,
                20.0f, 20.0f + (f32)k * 0.01f));
            nunc = mundus_oculi_distantia_libera(&t->mundus, ZEPHYRUM,
                2.0f, &s);
            si (prior - nunc > saltus)
            {
                saltus = prior - nunc;
            }
            CREDO_VERUM (nunc <= prior + 0.005f);
            prior = nunc;
        }
        imprimere("    distantia libera: saltus maximus %.4f per"
            " gradum corporis 0.01\n", (f64)saltus);
        CREDO_VERUM (saltus < 0.02f);
        CREDO_F32_PROXIMUS (prior, 1.5f / 0.951057f, 0.006f);
        CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus,
            20.0f, 20.0f));
    }

    /* SCANDENS: scopus sub mole ipsa (z 22.3, moles a 22); oculus
     * retro ad -z aerem videt. Qui non scandit impeditur, qui scandit
     * distantiam plenam habet; murus ultra SCANDENTIS semper valet */
    {
        MundusOculiSitus retro = mundus_oculi_situs(180.0f);

        t->corpus.z = 22.3f;
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            ZEPHYRUM, 2.0f, &retro), 0.0f, 0.0001f);
        t->corpus.scandit = VERUM;
        CREDO_F32_PROXIMUS (mundus_oculi_distantia_libera(&t->mundus,
            ZEPHYRUM, 2.0f, &retro), MUNDUS_OCULI_DISTANTIA, 0.0001f);
        t->corpus.scandit = FALSUM;
        CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus,
            20.0f, 20.0f));
    }

    /* LENITIO: propius statim; longius leniter, numquam ultra
     * liberam; post tempus REDITUS circa 63 centesimas itineris;
     * tempus non positivum: manet; multis quadris ad liberam venit */
    {
        f32 d;
        i32 k;

        CREDO_F32_PROXIMUS (mundus_oculi_distantiam_lenire(7.0f, 3.0f,
            0.016f), 3.0f, 0.0001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantiam_lenire(3.0f, 3.0f,
            0.016f), 3.0f, 0.0001f);
        d = mundus_oculi_distantiam_lenire(3.0f, 7.0f, 0.016f);
        CREDO_VERUM (d > 3.0f);
        CREDO_VERUM (d < 3.4f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantiam_lenire(3.0f, 7.0f,
            MUNDUS_OCULI_REDITUS), 3.0f + 4.0f * 0.632121f, 0.001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantiam_lenire(3.0f, 7.0f,
            0.0f), 3.0f, 0.0001f);
        CREDO_F32_PROXIMUS (mundus_oculi_distantiam_lenire(3.0f, 7.0f,
            -1.0f), 3.0f, 0.0001f);
        d = 3.0f;
        per (k = ZEPHYRUM; k < CC; k++)
        {
            f32 novum = mundus_oculi_distantiam_lenire(d, 7.0f, 0.016f);

            CREDO_VERUM (novum >= d);
            CREDO_VERUM (novum <= 7.0f);
            d = novum;
        }
        CREDO_F32_PROXIMUS (d, 7.0f, 0.01f);
    }

    /* corpus propius moli altae (z = 21): liberum ultimum d = I, minus
     * quam minima. Supra molem sublatus oculus corpus non videret
     * (moles interposita): ergo super corpus scandit, et ante molem
     * manet */
    CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus, 20.0f,
        21.0f));
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_VERUM (o.locus.z < 22.0f || o.locus.y > 5.0f);
    CREDO_VERUM (o.locus.y > 1.5f + 1.5f);
    CREDO_VERUM (o.inclinatio > 45.0f);
    CREDO_F32_PROXIMUS (o.gyrus, 0.0f, 0.0001f);
    _scopus_in_medio(c, &o, 20.0f, 1.5f, 21.0f);
    /* ibidem sursum: oculus supra molem stat et deorsum directus est;
     * visus inde sine saltu ascendit et caelum tamen attingit */
    {
        f32 prior = 90.0f;
        i32 k;

        per (k = V; k <= LXXX; k++)
        {
            s.inclinatio = -(f32)k;
            CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM,
                2.0f, &s, &o));
            CREDO_VERUM (o.locus.z < 22.0f || o.locus.y > 5.0f);
            CREDO_VERUM (o.inclinatio < prior);
            CREDO_VERUM (k == V || prior - o.inclinatio < 2.0f);
            prior = o.inclinatio;
        }
        CREDO_F32_PROXIMUS (prior, -MUNDUS_OCULI_INCLINATIO_MAXIMA,
            0.0001f);
        s = mundus_oculi_situs(0.0f);
    }

    /* extra locum nihil impedit: corpus ad marginem, oculus extra */
    CREDO_VERUM (mundus_corpus_ponere(&t->mundus, &t->corpus, 5.0f,
        38.0f));
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_F32_PROXIMUS (o.locus.z, 38.0f + 7.0f * 0.951057f, 0.001f);

    /* mala: nihil scribitur */
    memset(&o, 0x5A, magnitudo(o));
    intactus = o;
    CREDO_FALSUM (mundus_oculum_ponere(NIHIL, ZEPHYRUM, 2.0f, &s, &o));
    CREDO_FALSUM (mundus_oculum_ponere(&t->mundus, I, 2.0f, &s, &o));
    CREDO_FALSUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f,
        NIHIL, &o));
    CREDO_FALSUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        NIHIL));
    s.distantia = 0.0f;
    CREDO_FALSUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM, 2.0f, &s,
        &o));
    CREDO_VERUM (memcmp(&o, &intactus, magnitudo(o)) == ZEPHYRUM);
}

/* pixela quorum tectum 'valor' est; fines x in *minimum, *maximum */
interior i32
_tecta (
    constans StatuaScaenaPictura* p,
                              i8  valor,
                             i32* minimum,
                             i32* maximum)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < p->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < p->latitudo; x++)
        {
            si (p->tectum[(memoriae_index)y * p->latitudo + x] != valor)
            {
                perge;
            }
            si (minimum && (numerus == ZEPHYRUM || x < *minimum))
            {
                *minimum = x;
            }
            si (maximum && (numerus == ZEPHYRUM || x > *maximum))
            {
                *maximum = x;
            }
            numerus++;
        }
    }
    redde numerus;
}

/* murus humilis iuxta oculum (lorica scalarum): oculus super eum
 * tollitur, sine saltu dum accedit; muri altiores nihil mutant */
interior f32
_iuxta_murum (
    CredoContextus* c,
               f32  altitudo,
               f32* maximus)
{
    LociFictiQuadratum  q[TEGULAE + I];
                Mundus  m;
          MundusCorpus  corpus;
      MundusOculiSitus  s = mundus_oculi_situs(180.0f);
          StatuaOculus  o;
                Statua* locus;
                   f32  prior = -1.0f;
                   i32  k;

    per (k = ZEPHYRUM; k < TEGULAE; k++)
    {
        q[k] = loci_ficti_quadratum((f32)(k % IV) * 10.0f,
            (f32)(k % IV) * 10.0f + 10.0f, (f32)(k / IV) * 10.0f,
            (f32)(k / IV) * 10.0f + 10.0f, 0.0f, 0.0f,
            LOCI_FICTI_GRESSIBILE);
    }
    q[TEGULAE] = loci_ficti_quadratum(20.5f, 21.0f, 2.0f, 28.0f,
        altitudo, altitudo, STATUA_SIGNUM_SOLIDUM);
    locus = loci_ficti_statua(c, q, TEGULAE + I);
    memset(&m, ZEPHYRUM, magnitudo(m));
    memset(&corpus, ZEPHYRUM, magnitudo(corpus));
    m.solum     = mundus_solum_struere(locus, c->piscina);
    m.corpora   = &corpus;
    m.corporum  = I;
    CREDO_NECESSE (m.solum != NIHIL);
    corpus.radius = MUNDUS_CORPORIS_RADIUS;
    CREDO_VERUM (mundus_corpus_ponere(&m, &corpus, 18.5f, 20.0f));
    *maximus = 0.0f;
    per (k = ZEPHYRUM; k <= CLXXX; k++)
    {
        corpus.x = 18.5f + (f32)k * 0.01f;
        CREDO_VERUM (mundus_oculum_ponere(&m, ZEPHYRUM, 2.0f, &s, &o));
        _scopus_in_medio(c, &o, corpus.x, 1.5f, 20.0f);
        si (   prior >= 0.0f && (f32)fabs((f64)(o.locus.y - prior))
            > *maximus)
        {
            *maximus = (f32)fabs((f64)(o.locus.y - prior));
        }
        prior = o.locus.y;
    }
    redde prior;
}

interior vacuum
_sectio_muri (
    CredoContextus* c)
{
    f32 libera   = 1.5f + 7.0f * 0.309017f;
    f32 maximus  = 0.0f;

    CREDO_F32_PROXIMUS (_iuxta_murum(c, 2.0f, &maximus), libera,
        0.001f);
    CREDO_VERUM (_iuxta_murum(c, 4.0f, &maximus) > 4.1f);
    CREDO_VERUM (maximus < 0.05f);
    CREDO_F32_PROXIMUS (_iuxta_murum(c, 6.0f, &maximus), libera,
        0.001f);
}

interior vacuum
_sectio_quadrum (
    CredoContextus* c)
{
               Theatrum* t = _theatrum(c, 20.0f, 12.0f);
       MundusOculiSitus  s;
           StatuaOculus  o;
           StatuaLocata  l[II];
     StereometriaMatrix* quies;
    StatuaScaenaPictura  p;
    StatuaScaenaPictura  q;
         memoriae_index  pixela = (memoriae_index)LATITUDO * ALTITUDO;
         memoriae_index  k;
                     i8* indices;
                     i8* iterum;
                    i32  minimum = ZEPHYRUM;
                    i32  maximum = ZEPHYRUM;
                    i32  corporis;
                    i32  loci;
                    i32  vacua;
                     i8  solum_a[IV];

    /* corpus ad (20, 12) ad +z spectat (facies 0); oculus post */
    s = mundus_oculi_situs(mundus_oculi_gyrus_post(t->corpus.facies));
    CREDO_F32_PROXIMUS (s.gyrus, 180.0f, 0.0001f);
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM,
        t->forma.altitudo, &s, &o));
    CREDO_VERUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &p, c->piscina));
    corporis = _tecta(&p, (i8)MUNDUS_OCULI_TECTUM_CORPORIS, &minimum,
        &maximum);
    loci   = _tecta(&p, (i8)MUNDUS_OCULI_TECTUM_LOCI, NIHIL, NIHIL);
    vacua  = _tecta(&p, ZEPHYRUM, NIHIL, NIHIL);
    imprimere("  corpus %u pixela (x %u..%u), locus %u, vacua %u;"
        " partes pictae %u, praeteritae %u\n", (insignatus)corporis,
        (insignatus)minimum, (insignatus)maximum, (insignatus)loci,
        (insignatus)vacua, (insignatus)p.partes_pictae,
        (insignatus)p.partes_praeteritae);
    CREDO_MAIOR_I32 (corporis, C);
    CREDO_MAIOR_I32 (loci, M);
    CREDO_MAIOR_I32 (vacua, C);
    CREDO_AEQUALIS_I32 (corporis + loci + vacua, (i32)pixela);
    /* corpus circa medium horizontale; scopus in medio corpus tegit */
    CREDO_VERUM ((minimum + maximum) / II > LATITUDO / II - V);
    CREDO_VERUM ((minimum + maximum) / II < LATITUDO / II + V);
    CREDO_AEQUALIS_I32 (p.tectum[(ALTITUDO / II) * LATITUDO
        + LATITUDO / II], MUNDUS_OCULI_TECTUM_CORPORIS);
    CREDO_VERUM (p.profunditas[(ALTITUDO / II) * LATITUDO
        + LATITUDO / II] > 6.0f);
    CREDO_VERUM (p.profunditas[(ALTITUDO / II) * LATITUDO
        + LATITUDO / II] < 7.5f);
    /* caelum summum, solum imum */
    CREDO_AEQUALIS_I32 (p.tectum[LATITUDO / II], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (p.tectum[(ALTITUDO - I) * LATITUDO
        + LATITUDO / II], MUNDUS_OCULI_TECTUM_LOCI);
    /* tegulae duae in angulis iuxta oculum praeteritae (ceterae
     * visum attingunt); moles in visu */
    CREDO_AEQUALIS_I32 (p.partes_praeteritae, II);
    CREDO_MAIOR_I32 (p.partes_pictae, III);

    /* pictura eadem ac pictor nudus sine sphaeris */
    quies = (StereometriaMatrix*)loci_ficti_memoria(c,
        ((memoriae_index)t->locus->nodorum + I)
            * magnitudo(StereometriaMatrix));
    statua_positura(t->locus, -I, 0.0f, quies);
    l[ZEPHYRUM].statua    = t->locus;
    l[ZEPHYRUM].matrices  = quies;
    l[ZEPHYRUM].sphaerae  = NIHIL;
    l[ZEPHYRUM].locatio   = stereometria_identitas();
    CREDO_VERUM (mundus_corpus_locare(&t->corpus, &t->forma, &l[I],
        c->piscina));
    CREDO_VERUM (statua_scaenam_pingere_oculo(l, II, &o, LATITUDO,
        ALTITUDO, &q, c->piscina));
    CREDO_AEQUALIS_I32 (q.partes_praeteritae, ZEPHYRUM);
    CREDO_VERUM (memcmp(p.rgba, q.rgba, pixela * IV) == ZEPHYRUM);
    CREDO_VERUM (memcmp(p.profunditas, q.profunditas,
        pixela * magnitudo(f32)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        si (p.tectum[k] != q.tectum[k])
        {
            frange;
        }
    }
    CREDO_VERUM (k == pixela);

    /* redactio: fundus ubi nihil, paletta alibi; determinata; gradus
     * ambo simul idem */
    indices  = (i8*)loci_ficti_memoria(c, pixela);
    iterum   = (i8*)loci_ficti_memoria(c, pixela);
    CREDO_VERUM (mundus_oculi_picturam_redigere(&p, t->activi, FUNDUS,
        indices, c->piscina));
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        si (p.tectum[k] ? indices[k] >= XVI : indices[k] != FUNDUS)
        {
            frange;
        }
    }
    CREDO_VERUM (k == pixela);
    CREDO_VERUM (mundus_oculi_quadrum_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, t->activi, FUNDUS, LATITUDO, ALTITUDO, iterum,
        c->piscina));
    CREDO_VERUM (memcmp(indices, iterum, pixela) == ZEPHYRUM);

    /* lux in mundo fixa: solum planum claritatem tenet dum
     * inclinatio mutatur (lux visui affixa eam mutaret) */
    memcpy(solum_a, &p.rgba[((memoriae_index)(ALTITUDO - I) * LATITUDO
        + LATITUDO / II) * IV], IV);
    s.inclinatio = 50.0f;
    CREDO_VERUM (mundus_oculum_ponere(&t->mundus, ZEPHYRUM,
        t->forma.altitudo, &s, &o));
    CREDO_VERUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_AEQUALIS_I32 (q.tectum[(ALTITUDO - I) * LATITUDO
        + LATITUDO / II], MUNDUS_OCULI_TECTUM_LOCI);
    k = ((memoriae_index)(ALTITUDO - I) * LATITUDO + LATITUDO / II)
        * IV;
    CREDO_VERUM (q.rgba[k] + I >= solum_a[ZEPHYRUM]
        && q.rgba[k] <= solum_a[ZEPHYRUM] + I);
    CREDO_VERUM (solum_a[ZEPHYRUM] < 250);

    /* corpus cuius forma extra fines est non pingitur */
    t->corpus.forma = VII;
    CREDO_VERUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_AEQUALIS_I32 (_tecta(&q, (i8)MUNDUS_OCULI_TECTUM_CORPORIS,
        NIHIL, NIHIL), ZEPHYRUM);
    t->corpus.forma = ZEPHYRUM;

    /* mala */
    CREDO_VERUM (mundus_oculi_locus_creare(NIHIL, c->piscina) == NIHIL);
    CREDO_VERUM (mundus_oculi_locus_creare(t->locus, NIHIL) == NIHIL);
    {
        StatuaLocata locatae[IV];
                 s32 corpora[IV];
                 i32 numerus;

        /* scaena extracta: locus primus, deinde corpora ordine */
        numerus = mundus_oculi_locatas_parare(t->paratus, &t->mundus,
            &t->forma, I, locatae, IV, corpora, c->piscina);
        CREDO_AEQUALIS_I32 (numerus, t->mundus.corporum + I);
        CREDO_AEQUALIS_S32 (corpora[ZEPHYRUM], -I);
        CREDO_AEQUALIS_S32 (corpora[I], ZEPHYRUM);
        CREDO_VERUM (locatae[ZEPHYRUM].statua != NIHIL);
        CREDO_VERUM (locatae[ZEPHYRUM].sphaerae != NIHIL);
        CREDO_F32_PROXIMUS (locatae[ZEPHYRUM].locatio.e[XII], 0.0f,
            0.0001f);
        CREDO_VERUM (locatae[I].statua == t->forma.statua);
        CREDO_F32_PROXIMUS (locatae[I].locatio.e[XII],
            t->mundus.corpora[ZEPHYRUM].x, 0.0001f);
        /* capacitas I: locus solus; argumenta prava: nihil */
        CREDO_AEQUALIS_I32 (mundus_oculi_locatas_parare(t->paratus,
            &t->mundus, &t->forma, I, locatae, I, NIHIL, c->piscina),
            I);
        CREDO_AEQUALIS_I32 (mundus_oculi_locatas_parare(t->paratus,
            &t->mundus, &t->forma, I, locatae, ZEPHYRUM, NIHIL,
            c->piscina), ZEPHYRUM);
        CREDO_AEQUALIS_I32 (mundus_oculi_locatas_parare(NIHIL,
            &t->mundus, &t->forma, I, locatae, IV, NIHIL, c->piscina),
            ZEPHYRUM);
        CREDO_AEQUALIS_I32 (mundus_oculi_locatas_parare(t->paratus,
            &t->mundus, &t->forma, I, NIHIL, IV, NIHIL, c->piscina),
            ZEPHYRUM);
        CREDO_AEQUALIS_I32 (mundus_oculi_locatas_parare(t->paratus,
            &t->mundus, &t->forma, I, locatae, IV, NIHIL, NIHIL),
            ZEPHYRUM);
    }
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(NIHIL, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(t->paratus, NIHIL,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        NIHIL, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, NIHIL, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, NIHIL, c->piscina));
    o.prope = 0.0f;
    CREDO_FALSUM (mundus_oculi_scaenam_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, LATITUDO, ALTITUDO, &q, c->piscina));
    CREDO_FALSUM (mundus_oculi_picturam_redigere(NIHIL, t->activi,
        FUNDUS, indices, c->piscina));
    CREDO_FALSUM (mundus_oculi_picturam_redigere(&p, NIHIL, FUNDUS,
        indices, c->piscina));
    CREDO_FALSUM (mundus_oculi_picturam_redigere(&p, t->activi, FUNDUS,
        NIHIL, c->piscina));
    CREDO_FALSUM (mundus_oculi_quadrum_pingere(t->paratus, &t->mundus,
        &t->forma, I, &o, t->activi, FUNDUS, LATITUDO, ALTITUDO, NIHIL,
        c->piscina));
    /* pictura vacua: nihil scribitur */
    memset(&q, ZEPHYRUM, magnitudo(q));
    indices[ZEPHYRUM] = 0x77;
    CREDO_VERUM (mundus_oculi_picturam_redigere(&q, t->activi, FUNDUS,
        indices, c->piscina));
    CREDO_AEQUALIS_I32 (indices[ZEPHYRUM], 0x77);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "situs", _sectio_situs, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ponere", _sectio_ponere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "muri", _sectio_muri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "natans", _sectio_natans, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quadrum", _sectio_quadrum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundus_oculus", SECTIONES);
}
