/* probatio_aliger_lusor.c - persona machina volante vehitur: evocatio,
 * volatus, descensus, oculus, mores in tabula; sessor in sella
 *
 * Locus: x et z in [0, 40], planum y 0; extra tabulam terra ficta
 * eadem ubique.
 */
#include "latina.h"
#include "aliger_constitutio.h"
#include "aliger_lusor.h"
#include "chorda.h"
#include "constitutio.h"
#include "credo.h"
#include "mundus_locus_fictus.h"
#include "mundus_lusor.h"
#include "mundus_oculi_situs.h"
#include "mundus_solum.h"
#include "sessor_positura.h"
#include "statua.h"
#include "stereometria.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS    0.0166667f
#define NODI      XII

nomen structura {
    MundusLusor l;
    AligerLusor u;
            i32 emissae;
            i32 tactus;
} Theatrum;

interior b32
_procul (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    *y     = 0.0f;
    *aqua  = FALSUM;
    redde VERUM;
}

interior Theatrum*
_theatrum (
    CredoContextus* c)
{
              Theatrum* t = (Theatrum*)loci_ficti_memoria(c,
                  magnitudo(Theatrum));
    LociFictiQuadratum q[I];

    (vacuum)loci_ficti_locus;
    q[ZEPHYRUM] = loci_ficti_quadratum(0.0f, 40.0f, 0.0f, 40.0f, 0.0f,
        0.0f, LOCI_FICTI_GRESSIBILE);
    mundus_lusor_initiare(&t->l, NIHIL);
    aliger_lusor_initiare(&t->u, NIHIL);
    t->u.procul = _procul;
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q, I), c->piscina));
    t->l.oculus_liber    = VERUM;
    t->l.forma.altitudo  = 2.0f;
    (vacuum)mundus_lusor_ponere(&t->l, 20.0f, 5.0f);
    t->l.corpus.facies = 0.0f;
    redde t;
}

interior vacuum
_gradi (
    Theatrum* t,
         i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        (vacuum)aliger_lusor_curare(&t->u, &t->l, GRADUS);
        mundus_lusor_gradi(&t->l, GRADUS);
        t->emissae  += t->u.machina.emissa ? I : ZEPHYRUM;
        t->tactus   += t->u.machina.descendit ? I : ZEPHYRUM;
    }
}

interior vacuum
_sectio_volatus (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("evocata: persona statim vehitur, in solo");
    CREDO_VERUM(!aliger_lusor_prope(&t->u, &t->l));
    CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
    _gradi(t, II);
    CREDO_VERUM(aliger_lusor_vehitur(&t->u));
    CREDO_VERUM(t->l.corpus.fertur);
    CREDO_VERUM(!t->u.machina.volat);
    CREDO_VERUM(!aliger_lusor_evocare(&t->u, &t->l));

    CREDO_GRADUS("bulla saltus tenta: surgit, extra tabulam volat");
    t->l.saltus_manus = VERUM;
    _gradi(t, CCC);
    CREDO_VERUM(t->u.machina.volat);
    CREDO_VERUM(t->emissae >= I);
    CREDO_VERUM(t->l.corpus.y > 1.0f);
    CREDO_VERUM(t->l.corpus.z > 40.0f);
    CREDO_F32_PROXIMUS(t->l.corpus.x, t->u.picta.x, 0.001f);
    CREDO_F32_PROXIMUS(t->l.corpus.z, t->u.picta.z, 0.001f);
    CREDO_VERUM(aliger_lusor_recessus(&t->u) > 1.4f);

    CREDO_GRADUS("extra tabulam non dimittitur");
    CREDO_VERUM(!aliger_lusor_descendere(&t->u));
    _gradi(t, XXX);
    CREDO_VERUM(aliger_lusor_vehitur(&t->u));
}

interior vacuum
_sectio_descensus (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("in solo: persona saltat iuxta machinam, haec manet");
    CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
    _gradi(t, X);
    CREDO_VERUM(aliger_lusor_descendere(&t->u));
    _gradi(t, V);
    CREDO_VERUM(aliger_lusor_vehitur(&t->u));
    CREDO_VERUM(aliger_lusor_sedet(&t->u) < 1.0f);
    _gradi(t, XL);
    CREDO_VERUM(fabs((f64)(t->l.corpus.x - t->u.machina.x)) > 1.0);
    CREDO_VERUM(t->l.corpus.y < 0.01f);
    CREDO_VERUM(!aliger_lusor_vehitur(&t->u));
    CREDO_VERUM(!t->l.corpus.fertur);
    CREDO_VERUM(t->u.adest);
    CREDO_VERUM(aliger_lusor_prope(&t->u, &t->l));
    CREDO_VERUM(aliger_lusor_ascendere(&t->u, &t->l));

    CREDO_GRADUS("ascendens nec saltu subito nec alis ex eadem bulla");
    t->l.saltus_manus = VERUM;
    {
        f32 maximus = 0.0f;
        i32 k;

        per (k = ZEPHYRUM; k < 60; k++)
        {
            f32 x = t->l.corpus.x;
            f32 y = t->l.corpus.y;
            f32 d;

            _gradi(t, I);
            d = (f32)sqrt((f64)((t->l.corpus.x - x)
                * (t->l.corpus.x - x) + (t->l.corpus.y - y)
                * (t->l.corpus.y - y)));
            maximus = d > maximus ? d : maximus;
        }
        CREDO_VERUM(maximus < 0.25f);
    }
    CREDO_F32_PROXIMUS(aliger_lusor_sedet(&t->u), 1.0f, 0.001f);
    CREDO_VERUM(!t->u.machina.quatit && !t->u.machina.volat);
    t->l.saltus_manus = FALSUM;
    _gradi(t, II);
    t->l.saltus_manus = VERUM;
    _gradi(t, XX);
    CREDO_VERUM(t->u.machina.quatit);
    t->l.saltus_manus = FALSUM;

    CREDO_GRADUS("in aere: ante descendendum est, iussum non manet");
    t->u.machina.y = 9.0f;
    aliger_emittere(&t->u.machina, 12.0f);
    _gradi(t, II);
    CREDO_VERUM(t->u.machina.volat);
    CREDO_VERUM(!aliger_lusor_descendere(&t->u));
    _gradi(t, XL);
    CREDO_VERUM(aliger_lusor_vehitur(&t->u));

    CREDO_GRADUS("celeriter volvens frenat, deinde dimittit");
    t = _theatrum(c);
    CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
    t->u.machina.celeritas = 9.0f;
    _gradi(t, II);
    CREDO_VERUM(aliger_lusor_descendere(&t->u));
    _gradi(t, III);
    CREDO_VERUM(aliger_lusor_vehitur(&t->u));
    _gradi(t, 240);
    CREDO_VERUM(!aliger_lusor_vehitur(&t->u) && t->u.adest);
}

/* terra ficta vocationis: murus altus x > murus, aqua z < aqua */
nomen structura {
    f32 murus;
    f32 aqua;
    f32 insula;     /* > 0: extra hunc radium circa 0 abyssus -40 */
    f32 clivus;     /* altitudo per unitatem versus +x */
} Terra;

interior b32
_terra (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    constans Terra* t = (constans Terra*)datum;

    *y     = x > t->murus ? 30.0f : x * t->clivus;
    *aqua  = z < t->aqua;
    si (t->insula > 0.0f && x * x + z * z > t->insula * t->insula)
    {
        *y = -40.0f;
    }
    redde VERUM;
}

nomen structura {
    b32 advenit;
    b32 volvit;
    b32 labitur;
    f32 secundae;
    f32 saltus;      /* motus maximus per s */
    f32 infra;       /* altitudo minima supra solum */
} Adventus;

/* persona a (0, 0) celeritate @celeritas versus +z it per @it s */
interior Adventus
_advocare (
    Terra* terra,
      f32  celeritas,
      f32  it,
      f32  dt,
   Aliger* a,
      f32* z)
{
    AligerVocatio v;
     AligerCampus campus;
         Adventus r;
              f32 y;
              b32 aqua;

    memset(&r, ZEPHYRUM, magnitudo(r));
    memset(&campus, ZEPHYRUM, magnitudo(campus));
    campus.terra = _terra;
    campus.datum = terra;
    aliger_initiare(a, NIHIL);
    *z = 0.0f;
    si (!aliger_vocationem_incipere(&v, a, FALSUM, &campus, 0.0f, 0.0f,
        0.0f, 0.0f, 180.0f))
    {
        redde r;
    }
    dum (r.secundae < 30.0f && !r.advenit)
    {
        f32 x_prior = a->x;
        f32 y_prior = a->y;
        f32 z_prior = a->z;
        f32 d;

        *z  += r.secundae < it ? celeritas * dt : 0.0f;
        r.advenit = !aliger_vocationem_gradi(&v, a, &campus, 0.0f, 0.0f,
            *z, dt);
        r.secundae  += dt;
        r.volvit    = r.volvit
            || v.modus == ALIGER_VOCATIO_VOLVITUR;
        r.labitur   = r.labitur || v.modus == ALIGER_VOCATIO_LABITUR;
        d = (f32)sqrt((f64)((a->x - x_prior) * (a->x - x_prior)
            + (a->y - y_prior) * (a->y - y_prior)
            + (a->z - z_prior) * (a->z - z_prior))) / dt;
        r.saltus = d > r.saltus ? d : r.saltus;
        (vacuum)_terra(terra, a->x, a->z, &y, &aqua);
        r.infra = a->y - y < r.infra ? a->y - y : r.infra;
    }
    redde r;
}

interior vacuum
_sectio_vocatio (
    CredoContextus* c)
{
    hic_manens constans f32 GRADUS_VARII[III] = {
        0.0083333f, 0.0166667f, 0.0333333f
    };
    Adventus r;
       Terra terra;
      Aliger a;
         f32 z;
         i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 dt = GRADUS_VARII[k];

        CREDO_GRADUS("planum: a tergo volvitur et iuxta personam stat");
        terra.murus   = 1000.0f;
        terra.aqua    = -1000.0f;
        terra.insula  = 0.0f;
        terra.clivus  = 0.0f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        imprimere("  planum %.1f s, %.1f u/s, ad %.2f %.2f\n",
            (f64)r.secundae, (f64)r.saltus, (f64)a.x, (f64)a.z);
        CREDO_VERUM(r.advenit && r.volvit && !r.labitur);
        CREDO_VERUM(r.secundae < 4.0f && r.saltus < 16.0f);
        CREDO_VERUM(a.x * a.x + a.z * a.z < 9.0f);
        CREDO_VERUM(a.z < 0.0f && a.celeritas == 0.0f && !a.volat);

        CREDO_GRADUS("persona currens: machina eam assequitur");
        r = _advocare(&terra, 9.0f, 5.0f, dt, &a, &z);
        imprimere("  currens %.1f s, %.1f u/s\n", (f64)r.secundae,
            (f64)r.saltus);
        CREDO_VERUM(r.advenit);
        CREDO_VERUM(a.x * a.x + (a.z - z) * (a.z - z) < 30.0f);

        CREDO_GRADUS("in clivo arduo: iuxta personam in clivo stat");
        terra.clivus  = 1.1f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        imprimere("  arduum %.1f s, %.1f u/s, ad %.2f %.2f %.2f\n",
            (f64)r.secundae, (f64)r.saltus, (f64)a.x, (f64)a.y,
            (f64)a.z);
        CREDO_VERUM(r.advenit && r.secundae < 8.0f && !a.volat);
        CREDO_VERUM(a.x * a.x + a.z * a.z < 9.0f);
        CREDO_VERUM(a.y < 2.5f && a.y > -2.5f && r.infra > -0.01f);

        CREDO_GRADUS("in praecipitio: non venit");
        terra.clivus  = 3.0f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        CREDO_VERUM(!r.advenit && r.secundae == 0.0f);
        terra.clivus  = 0.0f;

        CREDO_GRADUS("aqua a tergo: super eam allabitur");
        terra.aqua  = -4.0f;
        r           = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        imprimere("  aqua %.1f s, %.1f u/s\n", (f64)r.secundae,
            (f64)r.saltus);
        CREDO_VERUM(r.advenit && r.secundae < 8.0f);
        CREDO_VERUM(!a.volat && !a.in_aqua && r.infra > -0.01f);

        CREDO_GRADUS("in cacumine parvo: allabitur, in summo stat");
        terra.aqua    = -1000.0f;
        terra.insula  = 5.0f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        imprimere("  cacumen %.1f s, %.1f u/s\n", (f64)r.secundae,
            (f64)r.saltus);
        CREDO_VERUM(r.advenit && r.labitur && r.secundae < 8.0f);
        CREDO_F32_PROXIMUS(a.y, 0.0f, 0.001f);
        CREDO_VERUM(r.infra > -0.01f && r.saltus < 40.0f);

        CREDO_GRADUS("in mari: in aqua iuxta personam natat");
        terra.insula  = 0.0f;
        terra.aqua    = 1000.0f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        CREDO_VERUM(r.advenit && a.in_aqua && !a.volat);

        CREDO_GRADUS("in columna: locus nullus, non venit");
        terra.aqua    = -1000.0f;
        terra.insula  = 0.5f;
        r             = _advocare(&terra, 0.0f, 0.0f, dt, &a, &z);
        CREDO_VERUM(!r.advenit && r.secundae == 0.0f);
    }
}

interior vacuum
_sectio_vocata (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         i32  k;

    CREDO_GRADUS("vocata venit, persona interim libera est");
    CREDO_VERUM(aliger_lusor_vocare(&t->u, &t->l));
    CREDO_VERUM(!aliger_lusor_vocare(&t->u, &t->l));
    CREDO_VERUM(t->u.adest && !aliger_lusor_vehitur(&t->u));
    per (k = ZEPHYRUM; k < 600
        && t->u.vocatio.modus != ALIGER_VOCATIO_QUIETA; k++)
    {
        _gradi(t, I);
        CREDO_VERUM(!t->l.corpus.fertur);
    }
    CREDO_VERUM(k < 300);
    CREDO_VERUM(aliger_lusor_prope(&t->u, &t->l));
    CREDO_VERUM(!aliger_lusor_vocare(&t->u, &t->l));

    CREDO_GRADUS("ascenditur, manet ubi relicta est, iterum vocatur");
    CREDO_VERUM(aliger_lusor_ascendere(&t->u, &t->l));
    _gradi(t, XL);
    CREDO_VERUM(t->l.corpus.fertur);
    CREDO_VERUM(aliger_lusor_descendere(&t->u));
    _gradi(t, XL);
    CREDO_VERUM(!t->l.corpus.fertur && t->u.adest);
    (vacuum)mundus_lusor_ponere(&t->l, 20.0f, 30.0f);
    _gradi(t, 120);
    CREDO_VERUM(!aliger_lusor_prope(&t->u, &t->l));
    CREDO_VERUM(aliger_lusor_vocare(&t->u, &t->l));
    _gradi(t, 480);
    CREDO_VERUM(aliger_lusor_prope(&t->u, &t->l));
}

/* locus solus: solum clivosum aut aqua, x et z in [0, 40] */
interior Theatrum*
_theatrum_loci (
    CredoContextus* c,
               f32  y0,
               f32  y1,
               i32  signa)
{
              Theatrum* t = _theatrum(c);
    LociFictiQuadratum  q[I];

    q[ZEPHYRUM] = loci_ficti_quadratum(0.0f, 40.0f, 0.0f, 40.0f, y0, y1,
        signa);
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q, I), c->piscina));
    (vacuum)mundus_lusor_ponere(&t->l, 20.0f, 20.0f);
    redde t;
}

/* FRENUM: sine iussis machina in clivo stat; primum iussum id solvit */
interior vacuum
_sectio_frenum (
    CredoContextus* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        /* clivus deorsum versus +x, quo machina spectat */
        Theatrum* t = _theatrum_loci(c, 20.0f, 0.0f,
            LOCI_FICTI_GRESSIBILE);
             f32 x;

        t->l.corpus.facies = 90.0f;
        CREDO_GRADUS("in clivo sine iussis: non movetur");
        CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
        x = t->u.machina.x;
        _gradi(t, CCC);
        CREDO_VERUM(aliger_lusor_vehitur(&t->u) && !t->u.machina.volat);
        CREDO_VERUM(fabs((f64)(t->u.machina.x - x)) < 0.05);

        CREDO_GRADUS("iussum primum solvit: deinde clivus eam ducit");
        t->l.manus_dextrorsum  = k == ZEPHYRUM ? 0.5f : 0.0f;
        t->l.manus_sursum      = k == I ? 1.0f : 0.0f;
        t->l.saltus_manus      = k == II;
        _gradi(t, VI);
        t->l.manus_dextrorsum  = 0.0f;
        t->l.manus_sursum      = 0.0f;
        t->l.saltus_manus      = FALSUM;
        _gradi(t, 40);
        CREDO_VERUM(t->u.machina.x > x + 0.5f);
    }
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    Theatrum* t = _theatrum_loci(c, 0.0f, 0.0f, STATUA_SIGNUM_AQUA);
         f64  dx;
         f64  d_z;

    CREDO_GRADUS("in aqua: persona iuxta machinam natat, non sub ea");
    t->l.corpus.x  = 20.0f;
    t->l.corpus.y  = 0.0f;
    t->l.corpus.z  = 20.0f;
    t->l.positum   = VERUM;
    CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
    _gradi(t, X);
    CREDO_VERUM(t->u.machina.in_aqua);
    CREDO_VERUM(aliger_lusor_descendere(&t->u));
    _gradi(t, 60);
    CREDO_VERUM(!aliger_lusor_vehitur(&t->u) && t->u.adest);
    dx   = (f64)(t->l.corpus.x - t->u.machina.x);
    d_z  = (f64)(t->l.corpus.z - t->u.machina.z);
    imprimere("  in aqua ad %.2f a machina\n", sqrt(dx * dx
        + d_z * d_z));
    CREDO_VERUM(sqrt(dx * dx + d_z * d_z) > 2.0);
    CREDO_VERUM(aliger_lusor_prope(&t->u, &t->l));
}

interior vacuum
_sectio_oculi (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("oculus post machinam venit");
    CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
    t->u.machina.y = 60.0f;
    aliger_emittere(&t->u.machina, 16.0f);
    t->l.oculi_gyrus       = 90.0f;
    t->l.manus_dextrorsum  = 1.0f;
    _gradi(t, 60);
    t->l.manus_dextrorsum = 0.0f;
    _gradi(t, 240);
    CREDO_VERUM(t->u.machina.volat);
    CREDO_VERUM(cos((f64)((t->l.oculi_gyrus - mundus_oculi_gyrus_post(
        t->u.machina.facies)) * STEREOMETRIA_PI / 180.0f)) > 0.95);

    CREDO_GRADUS("ad se tractus proram tollit; inversus FALSUM contra");
    t->l.manus_sursum = -1.0f;
    _gradi(t, XXX);
    CREDO_VERUM(t->u.machina.clivus > 5.0f);
    t->u.mores.inversus = FALSUM;
    _gradi(t, 60);
    CREDO_VERUM(t->u.machina.clivus < -5.0f);
}

/* OCULUS QUIETUS (Franciscus: ascendenti et quatienti oculus tremebat).
 * In ascensu aequabili corpus, quod oculus sequitur, linea recta et
 * celeritate una eat, inclinatio oculi stet: ictus alarum et tempora
 * quadrorum inaequalia in oculum non perveniant */
interior vacuum
_sectio_oculus_quietus (
    CredoContextus* c)
{
    hic_manens constans f32 TEMPORA[V][III] = {
        { 0.0333333f, 0.0333333f, 0.0333333f },
        { 0.0166667f, 0.0166667f, 0.0166667f },
        { 0.0160000f, 0.0170000f, 0.0170000f },
        { 0.0070000f, 0.0070000f, 0.0060000f },
        { 0.0160000f, 0.0330000f, 0.0170000f }
    };
    hic_manens constans f32 BACULI[III] = { 0.0f, 0.45f, 1.0f };
                        i32 b;
                        i32 q;

    per (b = ZEPHYRUM; b < III; b++)
    {
        per (q = ZEPHYRUM; q < V; q++)
        {
            Theatrum* t             = _theatrum(c);
                 f32  tempus        = 0.0f;
                 f32  tremor        = 0.0f;
                 f32  saltus        = 0.0f;
                 f32  imus          = 90.0f;
                 f32  summus        = -90.0f;
                 f32  prior_planum  = 0.0f;
                 f32  prior_sursum  = 0.0f;
                 i32  k;

            CREDO_VERUM(aliger_lusor_evocare(&t->u, &t->l));
            t->u.machina.y = 60.0f;
            aliger_emittere(&t->u.machina, 14.0f);
            t->l.manus_sursum = -BACULI[b];
            t->l.saltus_manus = VERUM;
            per (k = ZEPHYRUM; tempus < 26.0f; k++)
            {
                f32 dt  = TEMPORA[q][k % III];
                f32 y   = t->l.corpus.y;
                f32 z   = t->l.corpus.z;
                f32 planum;
                f32 sursum;

                (vacuum)aliger_lusor_curare(&t->u, &t->l, dt);
                mundus_lusor_gradi(&t->l, dt);
                tempus += dt;
                planum = (t->l.corpus.z - z) / dt;
                sursum = (t->l.corpus.y - y) / dt;
                si (tempus > 20.0f)
                {
                    f32 d = (f32)fabs((f64)(planum - prior_planum));
                    f32 e = (f32)fabs((f64)(sursum - prior_sursum));

                    tremor = d > tremor ? d : tremor;
                    saltus = e > saltus ? e : saltus;
                    summus   = t->l.oculi_inclinatio > summus
                        ? t->l.oculi_inclinatio : summus;
                    imus     = t->l.oculi_inclinatio < imus
                        ? t->l.oculi_inclinatio : imus;
                }
                prior_planum = planum;
                prior_sursum = sursum;
            }
            imprimere("  baculus %.2f, dt %.1f/%.1f/%.1f ms: ante"
                " +-%.3f, sursum +-%.3f u/s per quadrum, inclinatio"
                " %.3f gradus\n", (f64)BACULI[b],
                (f64)(TEMPORA[q][ZEPHYRUM] * 1000.0f),
                (f64)(TEMPORA[q][I] * 1000.0f),
                (f64)(TEMPORA[q][II] * 1000.0f), (f64)tremor,
                (f64)saltus, (f64)(summus - imus));
            CREDO_VERUM(t->u.machina.volat && t->u.machina.quatit);
            CREDO_VERUM(tremor < 0.1f);
            CREDO_VERUM(saltus < 0.1f);
            CREDO_VERUM(summus - imus < 0.2f);
        }
    }
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
         Constitutio* tabula  = constitutio_creare(c->piscina);
    AligerLusorMores  mores   = aliger_lusor_mores_ordinarii();
    ConstitutioCausa  causa;

    CREDO_GRADUS("tabula communis mores machinae legit");
    CREDO_VERUM(aliger_constitutio_instituere(tabula, &mores, &causa));
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula,
        constitutio_ansa(tabula, "aliger.celeritas",
            CONSTITUTIO_FRACTUS, &causa)), mores.motus.celeritas,
        0.001f);
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula,
        constitutio_ansa(tabula, "aliger.levatio",
            CONSTITUTIO_FRACTUS, &causa)), mores.motus.levatio, 0.001f);
    constitutio_destruere(tabula);
}

/* persona ficta: ossa sola, sine reticulis */
interior Statua*
_persona (
    CredoContextus* c,
            chorda* tituli)
{
    hic_manens constans structura {
        constans character* titulus;
                       s32  parens;
                       f32  x;
                       f32  y;
                       f32  z;
    } OSSA[NODI] = {
        { "root",        -1,  0.00f,  0.00f, 0.0f },
        { "thigh_l",      0,  0.15f,  0.90f, 0.0f },
        { "shin_l",       1,  0.00f, -0.40f, 0.0f },
        { "foot_l",       2,  0.00f, -0.42f, 0.0f },
        { "leg_r",        0, -0.15f,  0.90f, 0.0f },
        { "foot_r",       4,  0.00f, -0.82f, 0.0f },
        { "torso",        0,  0.00f,  1.00f, 0.0f },
        { "arm_l",        6,  0.25f,  0.50f, 0.0f },
        { "paw_l",        7,  0.05f, -0.60f, 0.0f },
        { "upper_arm_r",  6, -0.25f,  0.50f, 0.0f },
        { "forearm_r",    9,  0.00f, -0.32f, 0.0f },
        { "hand_r",      10,  0.00f, -0.32f, 0.0f }
    };
    Statua* s = (Statua*)loci_ficti_memoria(c, magnitudo(Statua));
       i32  n;

    s->nodi     = (StatuaNodus*)loci_ficti_memoria(c, NODI
        * magnitudo(StatuaNodus));
    s->nodorum  = NODI;
    per (n = ZEPHYRUM; n < NODI; n++)
    {
        s->nodi[n].parens  = OSSA[n].parens;
        s->nodi[n].rete    = -I;
        s->nodi[n].translatio   = stereometria_vector(OSSA[n].x,
            OSSA[n].y, OSSA[n].z);
        s->nodi[n].rotatio = stereometria_quaternio_identitas();
        s->nodi[n].scala = stereometria_vector(1.0f, 1.0f, 1.0f);
        tituli[n] = chorda_ex_literis(OSSA[n].titulus, c->piscina);
    }
    CREDO_VERUM(statua_finire(s, c->piscina));
    s->radius = 1.0f;
    redde s;
}

interior f32
_distantia (
    constans StatuaLocata* l,
                      i32  nodus,
       StereometriaVector  meta)
{
    StereometriaVector v = stereometria_punctum_transformare(l->locatio,
        stereometria_vector(l->matrices[nodus].e[XII],
            l->matrices[nodus].e[XIII], l->matrices[nodus].e[XIV]),
        NIHIL);

    redde stereometria_longitudo(stereometria_subtrahere(v, meta));
}

interior vacuum
_sectio_sessor (
    CredoContextus* c)
{
                chorda  tituli[NODI];
                Statua* s = _persona(c, tituli);
        SessorPositura* p = sessor_posituram_creare(c->piscina);
           SessorSedes  sedes;
          StatuaLocata  l;
    StereometriaMatrix  quies[NODI];
                   f32  facies  = 35.0f;
                   f32  r       = facies * STEREOMETRIA_PI / 180.0f;
                   i32  k;

    CREDO_VERUM(p != NIHIL);
    CREDO_VERUM(sessor_posituram_personae(p, s, tituli) == IV);
    statua_positura(s, -I, 0.0f, quies);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = s;
    l.matrices  = quies;
    l.locatio   = stereometria_multiplicare(stereometria_translatio(
        stereometria_vector(5.0f, 3.0f, 7.0f)),
        stereometria_rotatio_y(r));
    memset(&sedes, ZEPHYRUM, magnitudo(sedes));
    sedes.vehiculum  = l.locatio;
    sedes.pronum     = 10.0f;
    sedes.sella     = stereometria_punctum_transformare(l.locatio,
        stereometria_vector(0.0f, 1.2f, 0.0f), NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k == ZEPHYRUM ? 0.2f : -0.2f;

        sedes.pedes[k] = stereometria_punctum_transformare(l.locatio,
            stereometria_vector(x, 0.6f, k == ZEPHYRUM ? 0.35f : 0.2f),
            NIHIL);
        sedes.manus[k] = stereometria_punctum_transformare(l.locatio,
            stereometria_vector(x * 1.5f, 1.5f, 0.45f), NIHIL);
    }
    CREDO_GRADUS("mixtio: 0 nihil mutat, paulum paene nihil");
    {
        StatuaLocata m = l;
        StatuaLocata n = l;

        sessor_posituram_locare(p, &sedes, facies, 0.0f, &m);
        CREDO_VERUM(m.matrices == l.matrices);
        sessor_posituram_locare(p, &sedes, facies, 0.001f, &n);
        CREDO_VERUM(_distantia(&n, III,
            stereometria_punctum_transformare(
            l.locatio, stereometria_vector(quies[III].e[XII],
                quies[III].e[XIII], quies[III].e[XIV]), NIHIL))
                    < 0.01f);
    }
    sessor_posituram_locare(p, &sedes, facies, 1.0f, &l);

    CREDO_GRADUS("pedes in pedalibus, manus in ansis");
    CREDO_VERUM(_distantia(&l, III, sedes.pedes[ZEPHYRUM]) < 0.02f);
    CREDO_VERUM(_distantia(&l, V, sedes.pedes[I]) < 0.02f);
    CREDO_VERUM(_distantia(&l, VIII, sedes.manus[ZEPHYRUM]) < 0.02f);
    CREDO_VERUM(_distantia(&l, XI, sedes.manus[I]) < 0.02f);

    CREDO_GRADUS("genu ante coxam flectitur");
    CREDO_VERUM(l.matrices[II].e[XIV] > l.matrices[I].e[XIV] + 0.1f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "volatus", _sectio_volatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "descensus", _sectio_descensus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vocatio", _sectio_vocatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vocata", _sectio_vocata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frenum", _sectio_frenum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculi", _sectio_oculi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus_quietus", _sectio_oculus_quietus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sessor", _sectio_sessor, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aliger_lusor", SECTIONES);
}
