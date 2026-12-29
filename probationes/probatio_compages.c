/* probatio_compages.c - partes rei: solidum et pictura ex eisdem
 * punctis, fines recusati, moles, sphaera quae omnia tegit */

#include "latina.h"
#include "compages.h"
#include "corpora.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_formae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_prope (
    f32 a,
    f32 b,
    f32 laxitas)
{
    redde a - b < laxitas && b - a < laxitas;
}

/* moles partis, densitate I: volumen */
interior f32
_volumen (
    constans CompagesPars* pars,
                      f32  mensura)
{
    CorporaConvexum c;
       CorporaForma forma;
       CorporaMoles moles;

    CREDO_AEQUALIS_I32 ((i32)compages_pars_forma(pars, mensura, &c,
        &forma), (i32)CORPORA_CONVEXUM_BONUM);
    CREDO_VERUM (corpora_moles_formae(&forma, 1.0f, &moles));
    redde moles.moles;
}

interior vacuum
_sectio_partium (
    Piscina* piscina)
{
    CompagesStructor s;
            Compages c;
                 s32 m;

    imprimere("--- partes ---\n");
    CREDO_VERUM (compages_incipere(&s, piscina));
    m = compages_materia(&s, 200.0f, 100.0f, 50.0f);
    compages_capsam(&s, COMPAGES_UTRUMQUE, m, _v(0.0f, 1.0f, 0.0f),
        _v(2.0f, 1.0f, 3.0f));
    compages_trabem(&s, COMPAGES_UTRUMQUE, m, _v(-1.0f, 0.0f, 0.0f),
        _v(1.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 1.0f), 0.5f, 0.25f);
    compages_conum(&s, COMPAGES_UTRUMQUE, m, _v(0.0f, 0.0f, 0.0f), 1.0f,
        _v(0.0f, 1.0f, 0.0f), 1.0f, XVI);
    compages_conum(&s, COMPAGES_UTRUMQUE, m, _v(0.0f, 0.0f, 0.0f), 1.0f,
        _v(0.0f, 1.0f, 0.0f), 0.0f, XVI);
    compages_sphaeram(&s, COMPAGES_UTRUMQUE, m, _v(0.0f, 3.0f, 0.0f),
        0.5f);
    compages_glebam(&s, COMPAGES_UTRUMQUE, m, _v(0.0f, 0.0f, 0.0f),
        _v(1.0f, 1.0f, 1.0f), 0.0f, ZEPHYRUM);
    compages_glebam(&s, COMPAGES_PICTA, m, _v(9.0f, 0.0f, 0.0f),
        _v(1.0f, 1.0f, 1.0f), 0.3f, VII);
    CREDO_NECESSE (compages_finire(&s, &c));
    CREDO_AEQUALIS_I32 (c.partium, VI);
    CREDO_VERUM (_prope(_volumen(&c.partes[ZEPHYRUM], 1.0f), 6.0f,
        0.001f));
    CREDO_VERUM (_prope(_volumen(&c.partes[I], 1.0f), 0.25f, 0.001f));
    /* prisma XVI laterum: 8 sin(pi / 8) */
    CREDO_VERUM (_prope(_volumen(&c.partes[II], 1.0f), 3.0615f,
        0.001f));
    CREDO_VERUM (_prope(_volumen(&c.partes[III], 1.0f), 1.0205f,
        0.001f));
    CREDO_VERUM (_prope(_volumen(&c.partes[IV], 1.0f), 0.5236f,
        0.001f));
    CREDO_VERUM (_prope(_volumen(&c.partes[V], 1.0f), 2.5362f,
        0.001f));
    /* mensura: volumen cubo eius */
    CREDO_VERUM (_prope(_volumen(&c.partes[ZEPHYRUM], 0.5f), 0.75f,
        0.001f));
    /* picta sola nec latitudinem nec altitudinem mutat */
    CREDO_VERUM (_prope(c.altitudo, 3.5f, 0.0001f));
    CREDO_VERUM (_prope(c.latitudo, (f32)sqrt(3.25), 0.0001f));
    CREDO_VERUM (_prope(c.extensio, 3.5f, 0.0001f));
}

interior vacuum
_sectio_finium (
    Piscina* piscina)
{
    CompagesStructor s;
            Compages c;
                 s32 m;
                 i32 k;

    imprimere("--- fines ---\n");
    CREDO_VERUM (compages_incipere(&s, piscina));
    CREDO_FALSUM (compages_finire(&s, &c));
    CREDO_VERUM (compages_incipere(&s, piscina));
    m = compages_materia(&s, 9.0f, 9.0f, 9.0f);
    per (k = ZEPHYRUM; k <= COMPAGES_PARTES_MAXIMAE; k++)
    {
        compages_sphaeram(&s, COMPAGES_OCCULTA, m, _v(0.0f, 0.0f, 0.0f),
            0.1f);
    }
    CREDO_FALSUM (compages_finire(&s, &c));
}

/* quaeque forma ludi: partes bonae; sphaera et circulus omnia tegunt;
 * quod tangitur etiam videtur */
interior vacuum
_sectio_formarum (
    Piscina* piscina)
{
    VoragoForma f;
            i32 k;
            i32 j;
            i32 n;

    imprimere("--- formae ---\n");
    per (k = ZEPHYRUM; vorago_formae_titulus(k); k++)
    {
        f32 altitudo  = 0.0f;
        b32 intra     = VERUM;
        b32 bonae     = VERUM;

        CREDO_NECESSE (vorago_formam_struere(vorago_formae_titulus(k),
            &f, piscina));
        per (j = ZEPHYRUM; j < f.partium; j++)
        {
            constans CompagesPars* p = &f.partes[j];

            bonae = bonae && _volumen(p, 1.0f) > 0.0f
                && p->densitas > 0.0f;
            per (n = ZEPHYRUM; n < p->numerus; n++)
            {
                StereometriaVector v = p->puncta[n];
                               f32 plana = (f32)sqrt((f64)(v.x * v.x
                                   + v.z * v.z)) + p->radius;

                intra = intra && plana <= f.latitudo + 0.0001f
                    && stereometria_longitudo(v) + p->radius
                        <= f.extensio + 0.0001f
                    && (f.genus != VORAGO_COMPOSITA
                    || stereometria_longitudo(stereometria_subtrahere(v,
                    f.medium)) + p->radius <= f.ambitus + 0.0001f);
                altitudo = v.y + p->radius > altitudo
                    ? v.y + p->radius : altitudo;
            }
        }
        si (!intra || !bonae)
        {
            imprimere("  %s\n", f.titulus);
        }
        CREDO_VERUM (intra && bonae && altitudo > 0.0f);
        CREDO_VERUM (f.densitas > 0.0f && f.statua != NIHIL);
    }
    CREDO_FALSUM (vorago_formam_struere("nemo", &f, piscina));
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_compages", M * M);
    credo_aperire(piscina);
    _sectio_partium(piscina);
    _sectio_finium(piscina);
    _sectio_formarum(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
