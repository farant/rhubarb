/* probatio_tormentum.c - Tormentum: arcus et status.
 *
 * Arcus: elevatio altior, meta attingitur, meta propinqua arcum
 * altiorem habet, limites. Status: dirigere, numerare, volare,
 * refectio, desinere. */

#include "latina.h"
#include "credo.h"
#include "tormentum.h"
#include <math.h>

#define CELERITAS TORMENTUM_CELERITAS
#define GRAVITAS  TORMENTUM_GRAVITAS

interior vacuum
_sectio_arcus (
    CredoContextus* c)
{
    TormentumIactus a;
    TormentumIactus b;
                f32 x = 0.0f;
                f32 y = 0.0f;
                f32 z = 0.0f;

    (vacuum)c;
    /* solum planum, L unitates versus +x: finis arcus est meta */
    CREDO_VERUM (tormentum_iactum_computare(1.0f, 2.0f, 3.0f, 76.0f,
        2.0f, 3.0f, CELERITAS, GRAVITAS, &a));
    CREDO_F32_PROXIMUS (a.distantia, 75.0f, 0.001f);
    CREDO_F32_PROXIMUS (a.directio_x, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (a.directio_z, 0.0f, 0.0001f);
    /* elevatio ALTIOR: sin(2 e) = g d / v^2 = 0.5 (d LXXV), e = 75 */
    CREDO_F32_PROXIMUS (a.elevatio, 75.0f, 0.01f);
    CREDO_F32_PROXIMUS (a.celeritas_plana * a.celeritas_plana
        + a.celeritas_sursum * a.celeritas_sursum,
        CELERITAS * CELERITAS, 0.5f);
    tormentum_iactus_locus(&a, a.tempus, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, 76.0f, 0.01f);
    CREDO_F32_PROXIMUS (y, 2.0f, 0.02f);
    CREDO_F32_PROXIMUS (z, 3.0f, 0.01f);
    /* initium et tempora extra fines */
    tormentum_iactus_locus(&a, 0.0f, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, 1.0f, 0.0001f);
    CREDO_F32_PROXIMUS (y, 2.0f, 0.0001f);
    tormentum_iactus_locus(&a, -5.0f, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, 1.0f, 0.0001f);
    tormentum_iactus_locus(&a, 1000.0f, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, 76.0f, 0.01f);
    /* summum in medio tempore, et est quod 'summum' dicit */
    tormentum_iactus_locus(&a, a.tempus * 0.5f, &x, &y, &z);
    CREDO_F32_PROXIMUS (y, a.summum, 0.02f);
    CREDO_F32_PROXIMUS (x, 38.5f, 0.01f);
    CREDO_VERUM (a.summum > 60.0f);

    /* meta propinqua: arcus altior et diutior; longinqua planior */
    CREDO_VERUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 20.0f, CELERITAS, GRAVITAS, &b));
    CREDO_VERUM (b.elevatio > a.elevatio);
    CREDO_VERUM (b.summum > a.summum);
    CREDO_VERUM (b.tempus > a.tempus);
    CREDO_F32_PROXIMUS (b.directio_z, 1.0f, 0.0001f);
    CREDO_VERUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 142.0f, CELERITAS, GRAVITAS, &b));
    CREDO_VERUM (b.elevatio < a.elevatio && b.elevatio >= 45.0f);
    CREDO_VERUM (b.summum < a.summum);

    /* meta altior et humilior attinguntur */
    CREDO_VERUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 30.0f,
        12.0f, 40.0f, CELERITAS, GRAVITAS, &b));
    tormentum_iactus_locus(&b, b.tempus, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, 30.0f, 0.02f);
    CREDO_F32_PROXIMUS (y, 12.0f, 0.03f);
    CREDO_F32_PROXIMUS (z, 40.0f, 0.02f);
    CREDO_VERUM (tormentum_iactum_computare(0.0f, 10.0f, 0.0f, -60.0f,
        -4.0f, 0.0f, CELERITAS, GRAVITAS, &b));
    tormentum_iactus_locus(&b, b.tempus, &x, &y, &z);
    CREDO_F32_PROXIMUS (x, -60.0f, 0.02f);
    CREDO_F32_PROXIMUS (y, -4.0f, 0.03f);

    /* limites: iactus maximus in plano v^2 / g = CL */
    CREDO_F32_PROXIMUS (tormentum_iactus_maximus(CELERITAS, GRAVITAS,
        0.0f), 150.0f,
        0.01f);
    CREDO_VERUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 149.9f,
        0.0f, 0.0f, CELERITAS, GRAVITAS, &b));
    CREDO_F32_PROXIMUS (b.elevatio, 45.0f, 2.0f);
    b.distantia = -1.0f;
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 150.5f,
        0.0f, 0.0f, CELERITAS, GRAVITAS, &b));
    CREDO_VERUM (b.distantia == -1.0f);
    /* meta altior minus longe attingitur; humilior longius */
    CREDO_VERUM (tormentum_iactus_maximus(CELERITAS, GRAVITAS, 10.0f)
        < 150.0f);
    CREDO_VERUM (tormentum_iactus_maximus(CELERITAS, GRAVITAS, -10.0f)
        > 150.0f);
    CREDO_VERUM (tormentum_iactus_maximus(CELERITAS, GRAVITAS, 80.0f)
        == 0.0f);
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 142.0f,
        10.0f, 0.0f, CELERITAS, GRAVITAS, &b));
    /* argumenta prava */
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 0.0f,
        5.0f, 0.0f, CELERITAS, GRAVITAS, &b));
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 9.0f,
        0.0f, 0.0f, 0.0f, GRAVITAS, &b));
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 9.0f,
        0.0f, 0.0f, CELERITAS, 0.0f, &b));
    CREDO_FALSUM (tormentum_iactum_computare(0.0f, 0.0f, 0.0f, 9.0f,
        0.0f, 0.0f, CELERITAS, GRAVITAS, NIHIL));
    CREDO_VERUM (tormentum_iactus_maximus(0.0f, GRAVITAS, 0.0f)
        == 0.0f);
}

interior s32
_gradi_multi (
    Tormentum* t,
          i32  n,
          f32  dt,
          s32  eventus)
{
    i32 k;
    s32 visi = ZEPHYRUM;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (tormentum_gradi(t, dt) == eventus)
        {
            visi++;
        }
    }
    redde visi;
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    Tormentum t;
          f32 x = 0.0f;
          f32 y = 0.0f;
          f32 z = 0.0f;

    (vacuum)c;
    tormentum_initiare(&t);
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_QUIES);
    CREDO_FALSUM (tormentum_locus(&t, &x, &y, &z));
    CREDO_FALSUM (tormentum_confirmare(&t));
    CREDO_FALSUM (tormentum_desinere(&t));
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), ZEPHYRUM);

    /* incipere: meta XL ante faciem (90 = +x); nondum licet */
    CREDO_VERUM (tormentum_incipere(&t, 10.0f, 1.0f, 20.0f, 90.0f));
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_DIRIGIT);
    CREDO_F32_PROXIMUS (t.meta_x, 50.0f, 0.001f);
    CREDO_F32_PROXIMUS (t.meta_z, 20.0f, 0.001f);
    CREDO_FALSUM (t.iactus_valet);
    CREDO_FALSUM (tormentum_confirmare(&t));
    CREDO_FALSUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    CREDO_VERUM (tormentum_locus(&t, &x, &y, &z));
    CREDO_F32_PROXIMUS (x, 10.0f, 0.0001f);
    /* solum datum: arcus valet; solum vetitum: non valet */
    tormentum_solum_dare(&t, 1.0f, VERUM);
    CREDO_VERUM (t.iactus_valet);
    CREDO_F32_PROXIMUS (t.iactus.distantia, 40.0f, 0.001f);
    tormentum_solum_dare(&t, 1.0f, FALSUM);
    CREDO_FALSUM (t.iactus_valet);
    CREDO_FALSUM (tormentum_confirmare(&t));
    /* meta mota: iterum non licet donec solum datur */
    tormentum_solum_dare(&t, 1.0f, VERUM);
    tormentum_metam_movere(&t, 0.0f, 10.0f);
    CREDO_F32_PROXIMUS (t.meta_z, 30.0f, 0.001f);
    CREDO_FALSUM (t.iactus_valet);
    /* distantia coercetur: maxima XCV, minima XV */
    tormentum_metam_movere(&t, 500.0f, 0.0f);
    x = t.meta_x - 10.0f;
    z = t.meta_z - 20.0f;
    CREDO_F32_PROXIMUS ((f32)sqrt((f64)(x * x + z * z)),
        TORMENTUM_DISTANTIA_MAXIMA, 0.01f);
    tormentum_metam_movere(&t, 10.0f - t.meta_x + 1.0f,
        20.0f - t.meta_z);
    CREDO_F32_PROXIMUS (t.meta_x, 10.0f + TORMENTUM_DISTANTIA_MINIMA,
        0.01f);
    CREDO_F32_PROXIMUS (t.meta_z, 20.0f, 0.01f);
    /* in originem ipsam: directio prior, distantia minima */
    tormentum_metam_movere(&t, 10.0f - t.meta_x, 0.0f);
    CREDO_F32_PROXIMUS (t.meta_x, 10.0f + TORMENTUM_DISTANTIA_MINIMA,
        0.01f);
    /* meta nimis alta: solum licet, arcus non attingit */
    tormentum_metam_movere(&t, 500.0f, 0.0f);
    tormentum_solum_dare(&t, 30.0f, VERUM);
    CREDO_VERUM (t.meta_licet);
    CREDO_FALSUM (t.iactus_valet);

    /* desinere dum dirigit: quies sine refectione */
    CREDO_VERUM (tormentum_desinere(&t));
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_QUIES);
    CREDO_VERUM (t.refectio_restat == 0.0f);
    tormentum_metam_movere(&t, 5.0f, 5.0f);
    tormentum_solum_dare(&t, 0.0f, VERUM);
    CREDO_FALSUM (t.iactus_valet);

    /* numeratio: III, II, I, deinde emissum semel */
    CREDO_VERUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    tormentum_solum_dare(&t, 0.0f, VERUM);
    CREDO_VERUM (tormentum_confirmare(&t));
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_NUMERAT);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), III);
    tormentum_metam_movere(&t, 9.0f, 9.0f);
    CREDO_F32_PROXIMUS (t.meta_z, 40.0f, 0.001f);
    CREDO_AEQUALIS_S32 (_gradi_multi(&t, L, 0.01f,
        TORMENTUM_EVENTUS_EMISSUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), III);
    (vacuum)_gradi_multi(&t, C, 0.01f, TORMENTUM_EVENTUS_EMISSUM);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), II);
    (vacuum)_gradi_multi(&t, C, 0.01f, TORMENTUM_EVENTUS_EMISSUM);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), I);
    /* desinere dum numerat licet */
    CREDO_VERUM (tormentum_desinere(&t));
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_QUIES);
    CREDO_VERUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    tormentum_solum_dare(&t, 0.0f, VERUM);
    CREDO_VERUM (tormentum_confirmare(&t));
    CREDO_AEQUALIS_S32 (_gradi_multi(&t, CCCV, 0.01f,
        TORMENTUM_EVENTUS_EMISSUM), I);
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_VOLAT);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&t), ZEPHYRUM);
    /* volatus: non desinitur; ascendens non abrumpitur */
    CREDO_FALSUM (tormentum_desinere(&t));
    CREDO_FALSUM (tormentum_descendit(&t));
    CREDO_FALSUM (tormentum_abrumpere(&t));
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_VOLAT);

    CREDO_FALSUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    (vacuum)_gradi_multi(&t, C, 0.01f, TORMENTUM_EVENTUS_ADVENIT);
    CREDO_VERUM (tormentum_locus(&t, &x, &y, &z));
    CREDO_VERUM (y > 10.0f);
    CREDO_VERUM (z > 5.0f && z < 35.0f);
    CREDO_F32_PROXIMUS (x, 0.0f, 0.001f);
    CREDO_AEQUALIS_S32 (_gradi_multi(&t, D, 0.01f,
        TORMENTUM_EVENTUS_ADVENIT), I);
    CREDO_AEQUALIS_S32 (t.status, TORMENTUM_QUIES);
    tormentum_iactus_locus(&t.iactus, t.tempus_volatus, &x, &y, &z);
    CREDO_F32_PROXIMUS (z, 40.0f, 0.01f);
    CREDO_F32_PROXIMUS (y, 0.0f, 0.03f);

    /* DESCENDENS abrumpitur: quies et refectio; ascendens et quiescens
     * non */
    {
        Tormentum u;

        tormentum_initiare(&u);
        CREDO_FALSUM (tormentum_descendit(&u));
        CREDO_FALSUM (tormentum_abrumpere(&u));
        CREDO_FALSUM (tormentum_descendit(NIHIL));
        CREDO_FALSUM (tormentum_abrumpere(NIHIL));
        CREDO_VERUM (tormentum_incipere(&u, 0.0f, 0.0f, 0.0f, 0.0f));
        tormentum_solum_dare(&u, 0.0f, VERUM);
        CREDO_VERUM (tormentum_confirmare(&u));
        (vacuum)_gradi_multi(&u, CCCV, 0.01f,
            TORMENTUM_EVENTUS_EMISSUM);
        /* dimidium temporis: summum; paulo ante ascendit */
        (vacuum)tormentum_gradi(&u, u.iactus.tempus * 0.5f - 0.2f);
        CREDO_FALSUM (tormentum_descendit(&u));
        (vacuum)tormentum_gradi(&u, 0.3f);
        CREDO_VERUM (tormentum_descendit(&u));
        CREDO_VERUM (tormentum_abrumpere(&u));
        CREDO_AEQUALIS_S32 (u.status, TORMENTUM_QUIES);
        CREDO_F32_PROXIMUS (u.refectio_restat, TORMENTUM_REFECTIO,
            0.0001f);
        CREDO_FALSUM (tormentum_abrumpere(&u));
    }
    /* refectio: interim incipere non licet */
    CREDO_VERUM (t.refectio_restat > 3.0f);
    CREDO_FALSUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    (vacuum)_gradi_multi(&t, DCCCX, 0.01f, TORMENTUM_EVENTUS_NULLUS);
    CREDO_VERUM (t.refectio_restat == 0.0f);
    CREDO_VERUM (tormentum_incipere(&t, 0.0f, 0.0f, 0.0f, 0.0f));
    /* gradus nullius temporis et NIHIL */
    CREDO_AEQUALIS_S32 (tormentum_gradi(&t, 0.0f),
        TORMENTUM_EVENTUS_NULLUS);
    CREDO_AEQUALIS_S32 (tormentum_gradi(NIHIL, 1.0f),
        TORMENTUM_EVENTUS_NULLUS);
    CREDO_FALSUM (tormentum_incipere(NIHIL, 0.0f, 0.0f, 0.0f, 0.0f));
    tormentum_initiare(NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arcus", _sectio_arcus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("tormentum", SECTIONES);
}
