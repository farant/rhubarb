/* probatio_vorago_sagitta.c - sagitta in margine: directiones omnes,
 * etiam post oculum; ludus totus, cuius sigillum non mutat */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_acta.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_dux.h"
#include "vorago_ludus.h"
#include "vorago_oculus.h"
#include "vorago_sagitta.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATITUDO         1280u
#define ALTITUDO         720u
#define PI               3.14159265f
#define GRADUS_MAXIMI    36000u
/* idem ac in probatio_vorago.c: sagitta ludum non mutat */
#define SIGILLUM_FINIS   0x9B4250B6u

hic_manens        VoragoCampus campus;
hic_manens         VoragoLudus ludus;
hic_manens constans VoragoSagittaeArea AREA = {
    20.0f, 60.0f, 1260.0f, 700.0f
};

interior b32
_prope (
    f32 a,
    f32 b,
    f32 error)
{
    redde a - b < error && b - a < error;
}

interior b32
_in_margine (
    constans VoragoSagitta* s)
{
    redde s->x >= AREA.sinister && s->x <= AREA.dexter
        && s->y >= AREA.summus && s->y <= AREA.imus
        && (   _prope(s->x, AREA.sinister, 0.01f)
            || _prope(s->x, AREA.dexter, 0.01f)
            || _prope(s->y, AREA.summus, 0.01f)
            || _prope(s->y, AREA.imus, 0.01f));
}

interior StatuaOculus
_oculus (
    f32 distantia)
{
    VoragoMores mores = vorago_mores_ordinarii();

    redde vorago_oculus(&mores, 0.0f, 0.0f, distantia);
}

interior vacuum
_sectio_partium (vacuum)
{
          StatuaOculus oculus = _oculus(15.0f);
    StereometriaVector medium = stereometria_vector(0.0f, 0.0f, 0.0f);
         VoragoSagitta s;
                   f32 x;
                   f32 y;
                   f32 profunditas;

    imprimere("--- partes ---\n");
    CREDO_VERUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, stereometria_vector(30.0f, 0.0f, 0.0f), &s));
    CREDO_VERUM (_prope(s.x, AREA.dexter, 0.01f));
    CREDO_VERUM (_prope(s.y, 360.0f, 0.5f));
    CREDO_VERUM (s.directio_x > 0.999f);

    CREDO_VERUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, stereometria_vector(-30.0f, 0.0f, 0.0f), &s));
    CREDO_VERUM (_prope(s.x, AREA.sinister, 0.01f));
    CREDO_VERUM (s.directio_x < -0.999f);

    CREDO_VERUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, stereometria_vector(0.0f, 0.0f, -40.0f), &s));
    CREDO_VERUM (_prope(s.y, AREA.summus, 0.01f));
    CREDO_VERUM (_prope(s.x, 640.0f, 0.5f));
    CREDO_VERUM (s.directio_y < -0.999f);

    /* post oculum: proiectio nulla est, sagitta deorsum monstrat */
    CREDO_FALSUM (statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO,
        stereometria_vector(0.0f, 0.0f, 40.0f), &x, &y, &profunditas));
    CREDO_VERUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, stereometria_vector(0.0f, 0.0f, 40.0f), &s));
    CREDO_VERUM (_prope(s.y, AREA.imus, 0.01f));
    CREDO_VERUM (_prope(s.x, 640.0f, 0.5f));
    CREDO_VERUM (s.directio_y > 0.999f);

    /* post oculum et dextrorsum: deorsum et dextrorsum */
    CREDO_VERUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, stereometria_vector(25.0f, 0.0f, 40.0f), &s));
    CREDO_VERUM (_in_margine(&s));
    CREDO_VERUM (s.directio_x > 0.2f);
    CREDO_VERUM (s.directio_y > 0.2f);
}

/* res circum foramen ducitur: sagitta sine saltu circumit */
interior vacuum
_sectio_circuli (vacuum)
{
          StatuaOculus oculus  = _oculus(12.0f);
    StereometriaVector a       = stereometria_vector(1.0f, 0.0f, -0.5f);
         VoragoSagitta prior;
         VoragoSagitta s;
                   f32 saltus  = 0.0f;
                   i32 post    = ZEPHYRUM;
                   i32 bona    = ZEPHYRUM;
                   i32 rectae  = ZEPHYRUM;
                   i32 visae   = ZEPHYRUM;
                   i32 k;

    imprimere("--- circulus ---\n");
    memset(&prior, ZEPHYRUM, magnitudo(prior));
    per (k = ZEPHYRUM; k <= 720u; k++)
    {
                       f32 angulus = (f32)k * PI / 360.0f;
        StereometriaVector ad = stereometria_vector(
            a.x + 30.0f * (f32)cos((f64)angulus), 0.0f,
            a.z + 30.0f * (f32)sin((f64)angulus));
                       f32 x;
                       f32 y;
                       f32 basis_x;
                       f32 basis_y;
                       f32 profunditas;

        si (!vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO, &AREA,
            a, ad, &s))
        {
            perge;
        }
        bona += (i32)_in_margine(&s);
        si (k > ZEPHYRUM)
        {
            f32 d = (f32)fabs((f64)(s.x - prior.x))
                + (f32)fabs((f64)(s.y - prior.y));

            saltus = d > saltus ? d : saltus;
        }
        prior = s;
        si (!statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO, ad, &x,
            &y, &profunditas))
        {
            post++;
            perge;
        }
        /* ante oculum: sagitta recta ad locum pictum rei spectat */
        (vacuum)statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO, a,
            &basis_x, &basis_y, &profunditas);
        {
            f32 vx  = x - basis_x;
            f32 vy  = y - basis_y;
            f32 l   = (f32)sqrt((f64)(vx * vx + vy * vy));

            visae++;
            rectae += (vx * s.directio_x + vy * s.directio_y) / l
                > 0.9999f;
        }
    }
    imprimere("    post oculum %u, saltus maximus %.1f pixela\n", post,
        (f64)saltus);
    CREDO_AEQUALIS_I32 (bona, 721u);
    CREDO_MAIOR_I32 (post, C);
    CREDO_MAIOR_I32 (visae, C);
    CREDO_AEQUALIS_I32 (rectae, visae);
    CREDO_VERUM (saltus < 60.0f);
}

/* foramen procul a medio picturae: index est particula eiusdem lineae
 * proxima foramini, quae semper ante oculum est */
interior vacuum
_sectio_lateris (vacuum)
{
          StatuaOculus oculus  = _oculus(12.0f);
    StereometriaVector a       = stereometria_vector(4.0f, 0.0f, -3.0f);
         VoragoSagitta s;
                   f32 x;
                   f32 y;
                   f32 basis_x;
                   f32 basis_y;
                   f32 profunditas;
                   i32 post    = ZEPHYRUM;
                   i32 rectae  = ZEPHYRUM;
                   i32 k;

    imprimere("--- latus ---\n");
    CREDO_VERUM (statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO, a,
        &basis_x, &basis_y, &profunditas));
    per (k = ZEPHYRUM; k < 360u; k++)
    {
                       f32 angulus  = (f32)k * PI / 180.0f;
                       f32 iter_x   =
                           40.0f * (f32)cos((f64)angulus);
                       f32 iter_z   =
                           40.0f * (f32)sin((f64)angulus);
        StereometriaVector ad = stereometria_vector(a.x + iter_x, 0.0f,
            a.z + iter_z);
                       f32 l;

        si (   statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO, ad,
                &x, &y, &profunditas)
            || !vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
                &AREA, a, ad, &s))
        {
            perge;
        }
        post++;
        ad = stereometria_vector(a.x + iter_x * 0.01f, 0.0f,
            a.z + iter_z * 0.01f);
        (vacuum)statua_oculus_proicere(&oculus, LATITUDO, ALTITUDO, ad,
            &x, &y, &profunditas);
        x       -= basis_x;
        y       -= basis_y;
        l       = (f32)sqrt((f64)(x * x + y * y));
        rectae  += (x * s.directio_x + y * s.directio_y) / l > 0.999f;
    }
    imprimere("    post oculum %u, rectae %u\n", post, rectae);
    CREDO_MAIOR_I32 (post, L);
    CREDO_AEQUALIS_I32 (rectae, post);
}

interior vacuum
_sectio_pravorum (vacuum)
{
          StatuaOculus oculus   = _oculus(12.0f);
    StereometriaVector medium   = stereometria_vector(0.0f, 0.0f, 0.0f);
    StereometriaVector ad       = stereometria_vector(9.0f, 0.0f, 0.0f);
    VoragoSagittaeArea inversa  = AREA;
         VoragoSagitta s;

    imprimere("--- prava ---\n");
    inversa.dexter = 0.0f;
    CREDO_FALSUM (vorago_sagittam_ponere(NIHIL, LATITUDO, ALTITUDO,
        &AREA, medium, ad, &s));
    CREDO_FALSUM (vorago_sagittam_ponere(&oculus, ZEPHYRUM, ALTITUDO,
        &AREA, medium, ad, &s));
    CREDO_FALSUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &inversa, medium, ad, &s));
    CREDO_FALSUM (vorago_sagittam_ponere(&oculus, LATITUDO, ALTITUDO,
        &AREA, medium, medium, &s));
}

/* restat, et centrum eius in pictura est? */
interior b32
_videtur (
    constans StatuaOculus* oculus,
                      i32  k)
{
    f32 x;
    f32 y;
    f32 profunditas;

    redde !ludus.cibi[k].devoratus
        && statua_oculus_proicere(oculus, LATITUDO, ALTITUDO,
            corpora_situs(ludus.mundus, ludus.corpora[k]).positio, &x,
            &y, &profunditas)
        && x >= 0.0f && x <= (f32)LATITUDO
        && y >= 0.0f && y <= (f32)ALTITUDO;
}

interior f32
_distantia (
    i32 k)
{
    StereometriaVector p = corpora_situs(ludus.mundus,
        ludus.corpora[k]).positio;
    f32 x = p.x - ludus.fauces.x;
    f32 z = p.z - ludus.fauces.z;

    redde x * x + z * z;
}

interior vacuum
_sectio_ludi (
    Piscina* piscina)
{
    VoragoDux dux;
          i32 monstrata  = ZEPHYRUM;
          i32 nimis      = ZEPHYRUM;    /* aliqua tamen videtur */
          i32 longinqua  = ZEPHYRUM;    /* alia propior est */
          i32 multae     = ZEPHYRUM;
          i32 primus     = ZEPHYRUM;

    imprimere("--- ludus ---\n");
    memset(&dux, ZEPHYRUM, magnitudo(dux));
    CREDO_NECESSE (vorago_campus_legere(vorago_campi_textus(ZEPHYRUM),
        &campus, piscina));
    CREDO_NECESSE (vorago_ludus_creare(&ludus, &campus, NIHIL,
        piscina));
    CREDO_AEQUALIS_I32 (ludus.mores.sagittae_reliquae, V);
    dum (!ludus.vicit && ludus.gradus < GRADUS_MAXIMI)
    {
        VoragoVoluntas v = vorago_acta_rotundare(vorago_dux_voluntas(
            &dux, &ludus));
          StatuaOculus oculus;
         VoragoSagitta s;
                   i32 k;

        (vacuum)vorago_ludus_gradi(&ludus, &v, NIHIL);
        oculus = vorago_oculus(&ludus.mores, ludus.oculus_x,
            ludus.oculus_z, ludus.oculus_distantia);
        si (!vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
            ALTITUDO, &AREA, &s))
        {
            perge;
        }
        primus = monstrata == ZEPHYRUM ? ludus.gradus : primus;
        monstrata++;
        multae += ludus.reliquae > V;
        per (k = ZEPHYRUM; k < campus.numerus; k++)
        {
            nimis += (i32)_videtur(&oculus, k);
            longinqua += !ludus.cibi[k].devoratus
                && _distantia(k) < _distantia(s.res);
        }
    }
    imprimere("    sagitta in gradibus %u, primum %u\n", monstrata,
        primus);
    CREDO_VERUM (ludus.vicit);
    CREDO_MAIOR_I32 (monstrata, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (nimis, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (longinqua, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (multae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (vorago_ludus_sigillum(&ludus), SIGILLUM_FINIS);
}

/* oculus alio versus: res omnes extra picturam sunt */
interior vacuum
_sectio_quando (vacuum)
{
     StatuaOculus oculus;
    VoragoSagitta s;
              i32 k;

    imprimere("--- quando ---\n");
    vorago_ludus_incipere(&ludus);
    oculus = vorago_oculus(&ludus.mores, 0.0f, -90.0f, 12.0f);
    CREDO_FALSUM (vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
        ALTITUDO, &AREA, &s));
    per (k = V; k < campus.numerus; k++)
    {
        ludus.cibi[k].devoratus = VERUM;
    }
    ludus.reliquae = V;
    ludus.fauces.z = -90.0f;
    CREDO_VERUM (vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
        ALTITUDO, &AREA, &s));
    CREDO_MINOR_I32 (s.res, V);
    CREDO_VERUM (s.directio_y > 0.5f);

    /* una in medio visu: nulla sagitta */
    oculus = vorago_oculus(&ludus.mores, campus.res[II].x,
        campus.res[II].z, 6.0f);
    CREDO_FALSUM (vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
        ALTITUDO, &AREA, &s));

    oculus = vorago_oculus(&ludus.mores, 0.0f, -90.0f, 12.0f);
    ludus.mores.sagittae_reliquae = IV;
    CREDO_FALSUM (vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
        ALTITUDO, &AREA, &s));
    ludus.mores.sagittae_reliquae  = V;
    ludus.reliquae                 = ZEPHYRUM;
    CREDO_FALSUM (vorago_sagittam_quaerere(&ludus, &oculus, LATITUDO,
        ALTITUDO, &AREA, &s));
}

s32
principale (vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("vorago_sagitta",
        M * M * XVI);
        b32 praeteritus;

    credo_aperire(piscina);
    _sectio_partium();
    _sectio_circuli();
    _sectio_lateris();
    _sectio_pravorum();
    _sectio_ludi(piscina);
    _sectio_quando();
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
