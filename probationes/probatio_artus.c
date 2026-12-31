/* probatio_artus.c - membra ad metas tensa: attingunt, ossa et fines
 * servant */

#include "artus.h"
#include "credo.h"
#include "heros.h"
#include "heros_vulpes.h"
#include "sceletus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

hic_manens           Piscina* piscina_suitae;
hic_manens          Sceletus  sceletus;
hic_manens StereometriaMatrix matrices[HEROIS_ARTICULI];

interior vacuum
_parare (vacuum)
{
    i32 k;

    si (sceletus.statua == NIHIL)
    {
        Statua* s = heros_vulpes(piscina_suitae);
        chorda* t = (chorda*)piscina_allocare(piscina_suitae,
            (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));

        per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
        {
            t[k] = chorda_ex_literis(heros_articuli_titulus(k),
                piscina_suitae);
        }
        CREDO_VERUM(sceletus_legere(&sceletus, s, t, piscina_suitae));
    }
    memcpy(matrices, sceletus.quies, magnitudo(matrices));
}

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m,
                            i32  os)
{
    constans f32* e = m[sceletus.nodi[os]].e;

    redde stereometria_vector(e[XII], e[XIII], e[XIV]);
}

interior f32
_inter (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_longitudo(stereometria_subtrahere(a, b));
}

/* ossa omnia longa ut in quiete, mensurae omnes intra fines */
interior vacuum
_sana (vacuum)
{
    SceletusHabitus h;
                i32 k;
                i32 l;

    per (k = (i32)SCELETUS_BRACCHIUM; k <= (i32)SCELETUS_TIBIA_DEXTRA;
        k++)
    {
        si (k == (i32)SCELETUS_MANUS || k == (i32)SCELETUS_MANUS_DEXTRA)
        {
            perge;
        }
        CREDO_F32_PROXIMUS(_inter(_locus(matrices, k), _locus(matrices,
            k + II)), _inter(_locus(sceletus.quies, k), _locus(
                sceletus.quies, k + II)), 0.002f);
    }
    sceletus_habitum_metiri(&sceletus, matrices, &h);
    per (k = ZEPHYRUM; k < (i32)SCELETI_MENSURAE; k++)
    {
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            constans SceletusFines* f = sceletus_fines(k);

            si (h.valet[l][k])
            {
                si (   h.mensurae[l][k] < f->minimum - 0.5f
                    || h.mensurae[l][k] > f->maximum + 0.5f)
                {
                    imprimere("  %s, latus %d: %.1f\n", f->titulus,
                        (integer)l, (f64)h.mensurae[l][k]);
                }
                CREDO_VERUM(h.mensurae[l][k] >= f->minimum - 0.5f);
                CREDO_VERUM(h.mensurae[l][k] <= f->maximum + 0.5f);
            }
        }
    }
}

interior vacuum
_sectio_bracchium (
    CredoContextus* ctx)
{
    StereometriaVector u;
    StereometriaVector m;
    StereometriaVector q;
                   f32 l;
                   i32 k;

    (vacuum)ctx;
    _parare();
    u = _locus(matrices, SCELETUS_BRACCHIUM);
    l = _inter(u, _locus(matrices, SCELETUS_ANTEBRACCHIUM)) + _inter(
        _locus(matrices, SCELETUS_ANTEBRACCHIUM), _locus(matrices,
            SCELETUS_MANUS));
    CREDO_GRADUS("ante, supra, foras: manus attingit");
    per (k = ZEPHYRUM; k < III; k++)
    {
        _parare();
        m = stereometria_addere(u, stereometria_scalare(
            stereometria_normalizare(stereometria_vector(k == II ? 1.0f
                : 0.1f, k == I ? 1.0f : 0.0f, k == ZEPHYRUM ? 1.0f
                    : 0.3f)), 0.8f * l));
        CREDO_VERUM(artus_bracchium_tendere(&sceletus, matrices,
            ZEPHYRUM, m, 1.0f));
        CREDO_VERUM(_inter(_locus(matrices, SCELETUS_MANUS), m)
            < 0.003f);
        _sana();
    }
    CREDO_GRADUS("meta longinqua: manus in via ad eam");
    _parare();
    m = stereometria_addere(u, stereometria_vector(0.0f, 0.0f, 9.0f));
    CREDO_FALSUM(artus_bracchium_tendere(&sceletus, matrices, ZEPHYRUM,
        m, 1.0f));
    q = _locus(matrices, SCELETUS_MANUS);
    CREDO_F32_PROXIMUS(_inter(q, u), l, 0.01f);
    CREDO_F32_PROXIMUS(_inter(q, m), 9.0f - l, 0.01f);
    _sana();
    CREDO_GRADUS("meta in ipso umero: cubitus non frangitur");
    _parare();
    m = stereometria_addere(u, stereometria_vector(0.0f, -0.02f,
        0.01f));
    CREDO_FALSUM(artus_bracchium_tendere(&sceletus, matrices, ZEPHYRUM,
        m, 1.0f));
    _sana();
    CREDO_GRADUS("pondus: nullum nihil, dimidium in via media");
    _parare();
    m = stereometria_addere(u, stereometria_vector(0.1f, 0.0f, 0.7f
        * l));
    (vacuum)artus_bracchium_tendere(&sceletus, matrices, ZEPHYRUM, m,
        0.0f);
    CREDO_AEQUALIS_I32((i32)memcmp(matrices, sceletus.quies,
        magnitudo(matrices)), ZEPHYRUM);
    q = stereometria_miscere(_locus(matrices, SCELETUS_MANUS), m, 0.5f);
    (vacuum)artus_bracchium_tendere(&sceletus, matrices, ZEPHYRUM, m,
        0.5f);
    CREDO_VERUM(_inter(_locus(matrices, SCELETUS_MANUS), q) < 0.003f);
    CREDO_GRADUS("bracchium alterum non tangitur");
    CREDO_AEQUALIS_I32((i32)memcmp(&matrices[HEROIS_MANUS_DEXTRA],
        &sceletus.quies[HEROIS_MANUS_DEXTRA], magnitudo(
            StereometriaMatrix)), ZEPHYRUM);
}

interior vacuum
_sectio_crura (
    CredoContextus* ctx)
{
       SceletusHabitus h;
    StereometriaVector m;
                   f32 altitudines[II];
                   f32 quies;
                   i32 k;

    (vacuum)ctx;
    CREDO_GRADUS("pes elatus: talus attingit, planta aequa");
    _parare();
    m = stereometria_addere(_locus(matrices, SCELETUS_PES_DEXTER),
        stereometria_vector(-0.05f, 0.25f, 0.25f));
    CREDO_VERUM(artus_crus_ponere(&sceletus, matrices, I, m, 1.0f));
    CREDO_VERUM(_inter(_locus(matrices, SCELETUS_PES_DEXTER), m)
        < 0.003f);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_F32_PROXIMUS(matrices[HEROIS_PES_DEXTER].e[k],
            sceletus.quies[HEROIS_PES_DEXTER].e[k], 0.002f);
    }
    _sana();
    CREDO_GRADUS("gradus scalae: uterque pes in solo suo");
    _parare();
    sceletus_habitum_metiri(&sceletus, matrices, &h);
    quies                  = h.imum[ZEPHYRUM];
    altitudines[ZEPHYRUM]  = 0.3f;
    altitudines[I]         = -0.1f;
    artus_solo_aptare(&sceletus, matrices, altitudines, NIHIL, 1.0f);
    sceletus_habitum_metiri(&sceletus, matrices, &h);
    CREDO_F32_PROXIMUS(h.imum[ZEPHYRUM] - quies, 0.3f, 0.01f);
    CREDO_F32_PROXIMUS(h.imum[I], -0.1f, 0.02f);
    _sana();
    CREDO_GRADUS("solum planum nihil mutat");
    _parare();
    altitudines[ZEPHYRUM]  = 0.0f;
    altitudines[I]         = 0.0f;
    artus_solo_aptare(&sceletus, matrices, altitudines, NIHIL, 1.0f);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        CREDO_VERUM(_inter(stereometria_vector(matrices[k].e[XII],
            matrices[k].e[XIII], matrices[k].e[XIV]),
            stereometria_vector(sceletus.quies[k].e[XII],
                sceletus.quies[k].e[XIII], sceletus.quies[k].e[XIV]))
                    < 0.02f);
    }
}

interior vacuum
_sectio_oculi (
    CredoContextus* ctx)
{
    StereometriaVector c;
       SceletusHabitus h;

    (vacuum)ctx;
    CREDO_GRADUS("meta ad sinistram: caput eo vertitur");
    _parare();
    c = _locus(matrices, SCELETUS_CAPUT);
    CREDO_VERUM(artus_spectare(&sceletus, matrices, stereometria_addere(
        c, stereometria_vector(5.0f, 0.0f, 5.0f)), 1.0f));
    sceletus_habitum_metiri(&sceletus, matrices, &h);
    CREDO_F32_PROXIMUS(h.mensurae[ZEPHYRUM][SCELETUS_CAPUT_GYRUS],
        45.0f, 1.5f);
    _sana();
    CREDO_GRADUS("meta a tergo: cervix finem servat");
    _parare();
    CREDO_FALSUM(artus_spectare(&sceletus, matrices,
        stereometria_addere(c, stereometria_vector(0.5f, 0.0f, -5.0f)),
            1.0f));
    _sana();
}

interior vacuum
_sectio_libra (
    CredoContextus* ctx)
{
       SceletusHabitus h;
    StereometriaVector pes;
    StereometriaVector alter;

    (vacuum)ctx;
    CREDO_GRADUS("in uno pede: pondus supra eum venit");
    _parare();
    (vacuum)artus_crus_ponere(&sceletus, matrices, I,
        stereometria_addere(_locus(matrices, SCELETUS_PES_DEXTER),
            stereometria_vector(0.0f, 0.3f, 0.2f)), 1.0f);
    pes    = _locus(matrices, SCELETUS_PES);
    alter  = _locus(matrices, SCELETUS_PES_DEXTER);
    CREDO_VERUM(artus_libram_tenere(&sceletus, matrices, 1.0f));
    sceletus_habitum_metiri(&sceletus, matrices, &h);
    CREDO_VERUM(fabs((f64)(h.gravitas.x - pes.x)) < 0.17);
    CREDO_VERUM(_inter(_locus(matrices, SCELETUS_PES), pes) < 0.005f);
    CREDO_VERUM(_inter(_locus(matrices, SCELETUS_PES_DEXTER), alter)
        < 0.005f);
    _sana();
    CREDO_GRADUS("corpus inclinatum: pelvis retro it");
    _parare();
    artus_os_vertere(&sceletus, matrices, SCELETUS_CORPUS,
        stereometria_quaternio_ex_axe(stereometria_vector(1.0f, 0.0f,
            0.0f), 0.8f));
    CREDO_VERUM(artus_libram_tenere(&sceletus, matrices, 1.0f));
    CREDO_VERUM(_locus(matrices, SCELETUS_CRUS).z < _locus(
        sceletus.quies, SCELETUS_CRUS).z - 0.02f);
    _sana();
    CREDO_GRADUS("sine pondere nihil mutatur");
    _parare();
    (vacuum)artus_libram_tenere(&sceletus, matrices, 0.0f);
    CREDO_AEQUALIS_I32((i32)memcmp(matrices, sceletus.quies,
        magnitudo(matrices)), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "bracchium", _sectio_bracchium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "crura", _sectio_crura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculi", _sectio_oculi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "libra", _sectio_libra, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae  = piscina_generare_dynamicum("probatio_artus",
        I << XXII);
    exitus          = credo_suitam_currere("artus", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
