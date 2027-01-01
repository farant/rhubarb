/* probatio_otium_lusoris.c - diu stans otiatur, numquam bis idem; cum
 * agere incipit statim desinit, et nihil umquam salit */

#include "credo.h"
#include "heros.h"
#include "heros_motus.h"
#include "heros_otia.h"
#include "heros_vulpes.h"
#include "otium_lusoris.h"
#include "statua.h"
#include "statua_mensura.h"
#include "statua_pictura.h"
#include <math.h>
#include <string.h>

#define PASSUS  XVI      /* ms */

hic_manens Piscina* piscina_suitae;

hic_manens Statua* figura;
hic_manens StereometriaMatrix* quies;

interior vacuum
_figuram_parare (
    vacuum)
{
                    i32  n;
    constans HerosOtium* otia = heros_otia_generis("vulpes", &n);

    figura = heros_vulpes(piscina_suitae);
    (vacuum)heros_motus_otiosi_addere(figura, 0.0f, NIHIL, NIHIL,
        ZEPHYRUM, otia, n, piscina_suitae);
    quies = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina_suitae, (memoriae_index)figura->nodorum
            * magnitudo(StereometriaMatrix), VIII);
}

/* quadrum unum; redde quantum manus sinistra a priore moverit */
interior f32
_quadrum (
    OtiumLusoris* o,
             s64  ms,
             b32  vacat,
             f32* prior,
             b32* mutata)
{
    StatuaLocata l;
             f32 d  = 0.0f;
             i32 k;

    memset(&l, ZEPHYRUM, magnitudo(l));
    statua_positura(figura, statua_cyclum_invenire(figura, "idle",
        NIHIL), (f32)ms / 1000.0f, quies);
    l.statua    = figura;
    l.matrices  = quies;
    *mutata     = otium_lusoris_aptare(o, ms, vacat, &l);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 v = l.matrices[HEROIS_MANUS_SINISTRA].e[XII + k];

        d         += (v - prior[k]) * (v - prior[k]);
        prior[k]  = v;
    }
    redde (f32)sqrt((f64)d);
}

interior vacuum
_sectio_otiatur (
    CredoContextus* ctx)
{
    OtiumLusoris* o = otium_lusoris_creare(piscina_suitae);
             f32  prior[III];
             f32  maximum  = 0.0f;
             f32  d;
             b32  mutata;
             s32  ultimus = -I;
             s32  c;
             i32  quot    = ZEPHYRUM;
             i32  eadem   = ZEPHYRUM;
             i32  primum  = ZEPHYRUM;
             i32  k;

    (vacuum)ctx;
    memset(prior, ZEPHYRUM, magnitudo(prior));
    CREDO_NON_NIHIL(o);
    per (k = ZEPHYRUM; k < 7500; k++)
    {
        s32 ante = otium_lusoris_cyclus(o);

        d        = _quadrum(o, (s64)k * PASSUS, VERUM, prior, &mutata);
        maximum  = k && d > maximum ? d : maximum;
        c        = otium_lusoris_cyclus(o);
        si (c >= ZEPHYRUM && ante < ZEPHYRUM)
        {
            primum   = quot ? primum : k;
            eadem    += c == ultimus ? I : ZEPHYRUM;
            ultimus  = c;
            quot++;
        }
    }
    CREDO_GRADUS("post decem secundas primum, deinde iterum");
    CREDO_VERUM(primum * PASSUS >= 9900 && primum * PASSUS <= 10100);
    CREDO_VERUM(quot >= V && quot <= IX);
    CREDO_GRADUS("duo cum sint, numquam idem bis deinceps");
    CREDO_AEQUALIS_I32(eadem, ZEPHYRUM);
    CREDO_GRADUS("manus numquam salit");
    CREDO_VERUM(maximum < 0.12f);
    otium_lusoris_destruere(o);
}

interior vacuum
_sectio_desinit (
    CredoContextus* ctx)
{
    OtiumLusoris* o = otium_lusoris_creare(piscina_suitae);
             f32  prior[III];
             f32  maximum  = 0.0f;
             f32  d;
             b32  mutata;
             s64  ms  = 0;
             i32  k;

    (vacuum)ctx;
    memset(prior, ZEPHYRUM, magnitudo(prior));
    CREDO_GRADUS("iussum statim incipit");
    (vacuum)_quadrum(o, ms, VERUM, prior, &mutata);
    CREDO_FALSUM(mutata);
    CREDO_FALSUM(otium_lusoris_iubere(o, "nusquam"));
    CREDO_VERUM(otium_lusoris_iubere(o, "extendit"));
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        ms += PASSUS;
        (vacuum)_quadrum(o, ms, VERUM, prior, &mutata);
    }
    CREDO_VERUM(mutata);
    CREDO_VERUM(prior[I] > quies[HEROIS_MANUS_SINISTRA].e[XIII]
        * 1.3f);
    CREDO_GRADUS("bulla premitur: intra quartam secundae partem"
        " desinit, nihil salit");
    per (k = ZEPHYRUM; k < XV; k++)
    {
        ms       += PASSUS;
        d        = _quadrum(o, ms, FALSUM, prior, &mutata);
        maximum  = d > maximum ? d : maximum;
    }
    CREDO_FALSUM(mutata);
    CREDO_MINOR_S32(otium_lusoris_cyclus(o), ZEPHYRUM);
    CREDO_VERUM(maximum < 0.25f);
    CREDO_GRADUS("agens numquam otiatur");
    per (k = ZEPHYRUM; k < 2000; k++)
    {
        ms += PASSUS;
        (vacuum)_quadrum(o, ms, FALSUM, prior, &mutata);
        si (mutata)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32(k, 2000);
    otium_lusoris_destruere(o);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "otiatur", _sectio_otiatur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "desinit", _sectio_desinit, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    s32 exitus;

    piscina_suitae = piscina_generare_dynamicum(
        "probatio_otium_lusoris", I << XXII);
    _figuram_parare();
    exitus = credo_suitam_currere("otium_lusoris", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
