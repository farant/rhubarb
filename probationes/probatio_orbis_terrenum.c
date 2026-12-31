/* probatio_orbis_terrenum.c - mundus latus terram regit */

#include "latina.h"
#include "credo.h"
#include "orbis_terrenum.h"
#include <math.h>

#define LATUS_INSULAE  128

interior vacuum
_sectio_iunctura (
    CredoContextus* c)
{
           OrbisMundus mundus    = orbis_mundus(VII);
         TerrenumRegio regio     = terrenum_regio(VII,
             TERRENUM_PLAGA_PINETUM);
         TerrenumRegio  sola    = regio;
    constans character* vitium  = "nondum";
                   s32  mali    = ZEPHYRUM;
                   s32  lacus   = ZEPHYRUM;
                   s32  terra   = ZEPHYRUM;
                   s32  mare    = ZEPHYRUM;
                   s32  mutata  = ZEPHYRUM;
                   s32  ripae   = ZEPHYRUM;
             OrbisRipa  ripa;
         OrbisTerrenum* o;
                   s32  j;
                   s32  k;

    mundus.formula.insulae_latus  = LATUS_INSULAE;
    regio.aqua                    = 1.5f;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, &vitium);
    CREDO_NECESSE (o != NIHIL);
    CREDO_NIHIL (vitium);
    CREDO_NECESSE (o->solum != NIHIL);

    CREDO_GRADUS ("regio fundamentum, aquam, loca ex orbe habet");
    CREDO_AEQUALIS_PTR (regio.fundamentum.datum, o);
    CREDO_AEQUALIS_PTR (regio.loca.datum, o->solum);
    CREDO_VERUM (regio.fundamentum.libra == 1.5f);
    CREDO_VERUM (regio.aqua == 0.0f);
    CREDO_AEQUALIS_I32 (regio.minorum_numerus,
        sola.minorum_numerus + VII);

    CREDO_GRADUS ("puncta: eadem quae orbis ipse dicit, alveis"
        " fluminum fossis");
    per (j = -XV; j <= XV; j++)
    {
        per (k = -XV; k <= XV; k++)
        {
            f32 x      = (f32)k * 31.0f;
            f32 z      = (f32)j * 31.0f;
            f32 plana  = orbis_aquae_planae_in(o->libra, x, z);
            f32 w[ORBIS_PLAGAE_NUMERUS];
            f32 v[ORBIS_PLAGAE_NUMERUS];
            f32 solum  = orbis_aquae_solum_in(o->aqua, x, z);
            f32 lenis  = orbis_librae_in(o->libra, x, z);
            f32 aqua   = plana;
            s32 p;

            si (orbis_ripam_quaerere(o->alvei, x, z, &ripa))
            {
                ripae++;
                solum = orbis_alvei_solum(&ripa, solum, lenis);
                /* libra inter flumen et corpora vicina */
                lenis = regio.fundamentum.libra_lenis(
                    regio.fundamentum.datum, x, z);
                aqua  = ripa.ripa <= 0.0f && ripa.libra > plana
                    ? ripa.libra : plana;
            }
            si (   regio.fundamentum.altitudo(regio.fundamentum.datum,
                       x, z) != solum
                || regio.fundamentum.libra_lenis(
                       regio.fundamentum.datum, x, z) != lenis
                || orbis_terrenum_aqua_in(o, x, z)  != aqua
                || terrenum_aqua_loci(&regio, x, z) != aqua)
            {
                mali++;
            }
            regio.loca.pondera(regio.loca.datum, x, z, w);
            orbis_soli_pondera_in(o->solum, x, z, v);
            per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
            {
                mali += w[p] != v[p] ? I : ZEPHYRUM;
            }
            mutata += terrenum_altitudo(&regio, x, z)
                != terrenum_altitudo(&sola, x, z) ? I : ZEPHYRUM;
            lacus  += plana > 0.5f ? I : ZEPHYRUM;
            mare   += plana == 0.0f ? I : ZEPHYRUM;
            terra  += plana < -100.0f ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_MAIOR_S32 (mutata, D);
    CREDO_MAIOR_S32 (ripae, ZEPHYRUM);
    CREDO_MAIOR_S32 (mare, ZEPHYRUM);
    CREDO_MAIOR_S32 (terra, ZEPHYRUM);
    CREDO_MAIOR_AUT_AEQUALIS_S32 (lacus, ZEPHYRUM);
}

/* per flumina omnia: fundus terreni subtilis sub aqua est, libra lenis
 * ibi non infra flumen est, ripae aquam tenent */
interior vacuum
_sectio_flumina (
    CredoContextus* c)
{
      OrbisMundus mundus   = orbis_mundus(VII);
    TerrenumRegio regio    = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
              s32  siccae     = ZEPHYRUM;
              s32  librae     = ZEPHYRUM;
              s32  visae      = ZEPHYRUM;
              s32  margines   = ZEPHYRUM;
              s32  pendentes  = ZEPHYRUM;
    OrbisTerrenum* o;
        OrbisRipa  ripa;
              s32  j;
              s32  k;

    mundus.formula.insulae_latus = LATUS_INSULAE;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, NIHIL);
    CREDO_NECESSE (o != NIHIL && o->flumina != NIHIL);
    CREDO_MAIOR_S32 (o->flumina->cursuum, ZEPHYRUM);
    per (j = ZEPHYRUM; j < o->flumina->cursuum; j++)
    {
        per (k = ZEPHYRUM; k + I < o->flumina->cursus[j].numerus; k++)
        {
            constans OrbisFluminisPunctum* p =
                &o->flumina->puncta[o->flumina->cursus[j].primum + k];
            f32 x = ((f32)p->x + (f32)p[I].x) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 z = ((f32)p->z + (f32)p[I].z) * 0.5f
                / (f32)ORBIS_FLUMINIS_UNITAS;

            si (!orbis_ripam_quaerere(o->alvei, x, z, &ripa))
            {
                perge;
            }
            visae++;
            {
                /* margo taeniae utrimque, ubi ripa huius fluminis est */
                f32 d_x    = (f32)(p[I].x - p->x);
                f32 d_z    = (f32)(p[I].z - p->z);
                f32 longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
                f32 semi   = ripa.dimidium + 0.9f;
                f32 libra  = ripa.libra;
                s32 l;

                per (l = -I; l <= I && longa > 1.0f; l += II)
                {
                          f32 m_x = x - d_z / longa * semi * (f32)l;
                          f32 m_z = z + d_x / longa * semi * (f32)l;
                    OrbisRipa margo;

                    si (   orbis_ripam_quaerere(o->alvei, m_x, m_z,
                               &margo)
                        && !margo.aperta && margo.ripa > 0.7f
                        && margo.libra > libra - 0.05f)
                    {
                        margines++;
                        pendentes += terrenum_altitudo(&regio, m_x, m_z)
                            < margo.libra ? I : ZEPHYRUM;
                    }
                }
            }
            siccae += terrenum_altitudo(&regio, x, z)
                > terrenum_aqua_loci(&regio, x, z) - 0.2f ? I
                : ZEPHYRUM;
            librae += regio.fundamentum.libra_lenis(
                regio.fundamentum.datum, x, z) < ripa.libra
                && ripa.ripa <= 0.0f ? I : ZEPHYRUM;
        }
    }
    CREDO_GRADUS ("in medio flumine fundus sub aqua est");
    CREDO_MAIOR_S32 (visae, C);
    CREDO_AEQUALIS_S32 (siccae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (librae, ZEPHYRUM);
    CREDO_GRADUS ("ripae supra aquam sunt: margo aquae non pendet");
    CREDO_MAIOR_S32 (margines, C);
    CREDO_AEQUALIS_S32 (pendentes, ZEPHYRUM);
}

interior vacuum
_sectio_plagae (
    CredoContextus* c)
{
      OrbisMundus mundus     = orbis_mundus(VII);
    TerrenumRegio regio      = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
              s32  inventae   = ZEPHYRUM;
    OrbisTerrenum* o;
              s32  p;

    mundus.formula.insulae_latus = LATUS_INSULAE;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, NIHIL);
    CREDO_NECESSE (o != NIHIL && o->solum != NIHIL);

    CREDO_GRADUS ("plaga latissima: medium cellae eiusdem plagae");
    per (p = ZEPHYRUM; p < ORBIS_PLAGAE_NUMERUS; p++)
    {
        f32 x        = -1.0f;
        f32 z        = -1.0f;
        s32 numerus  = orbis_terrenum_plagam_quaerere(o, p, &x, &z);
        s32 c_x;
        s32 c_z;

        CREDO_MINOR_S32 (numerus, 50);
        si (numerus == ZEPHYRUM)
        {
            CREDO_VERUM (x == -1.0f && z == -1.0f);
            perge;
        }
        inventae++;
        c_x = (s32)((x - 0.5f * (f32)ORBIS_CELLA) / (f32)ORBIS_CELLA)
            - o->solum->x0;
        c_z = (s32)((z - 0.5f * (f32)ORBIS_CELLA) / (f32)ORBIS_CELLA)
            - o->solum->z0;
        CREDO_AEQUALIS_S32 ((s32)o->solum->plaga[c_z
            * o->solum->latus + c_x], p);
    }
    CREDO_MAIOR_S32 (inventae, II);

    CREDO_GRADUS ("argumenta prava: nihil");
    {
        f32 x = 0.0f;

        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(NIHIL,
            ORBIS_PLAGA_SILVA, &x, &x), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(o,
            ORBIS_PLAGA_SILVA, NIHIL, &x), ZEPHYRUM);
        CREDO_AEQUALIS_S32 (orbis_terrenum_plagam_quaerere(o,
            ORBIS_PLAGAE_NUMERUS, &x, &x), ZEPHYRUM);
    }
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
           OrbisMundus mundus = orbis_mundus(VII);
         TerrenumRegio regio  = terrenum_regio(VII,
             TERRENUM_PLAGA_PINETUM);
    constans character* vitium = NIHIL;

    CREDO_GRADUS ("vitium: causa dicitur, regio intacta manet");
    /* fenestra nimis parva: aqua computari non potest */
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, &mundus, II, &regio,
        &vitium));
    CREDO_NON_NIHIL (vitium);
    CREDO_VERUM (regio.fundamentum.altitudo == NIHIL);
    CREDO_VERUM (regio.loca.pondera == NIHIL);
    vitium = NIHIL;
    CREDO_NIHIL (orbis_terrenum_parare(NIHIL, &mundus, LATUS_INSULAE,
        &regio,
        &vitium));
    CREDO_NON_NIHIL (vitium);
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, NIHIL, LXIV,
        &regio, NIHIL));
    CREDO_NIHIL (orbis_terrenum_parare(c->piscina, &mundus,
        LATUS_INSULAE,
        NIHIL, NIHIL));
}

interior vacuum
_sectio_clima (
    CredoContextus* c)
{
      OrbisMundus mundus = orbis_mundus(VII);
    TerrenumRegio regio  = terrenum_regio(VII,
        TERRENUM_PLAGA_PINETUM);
    OrbisTerrenum* o;
       OrbisClima  clima;
              f32  ora;
              s32  k;

    CREDO_GRADUS ("clima: sine eo frigida ubique");
    mundus.formula.insulae_latus = LATUS_INSULAE;
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &regio, NIHIL);
    CREDO_NECESSE (o != NIHIL);
    ora = 0.5f * (f32)LATUS_INSULAE * (f32)ORBIS_CELLA;
    CREDO_VERUM (regio.clima == NIHIL);
    CREDO_VERUM (terrenum_calor_in(&regio, 0.0f, ora) == 0.0f);

    CREDO_GRADUS ("clima dimidium: septentrio frigidum, ora australis"
        " calida, calor numquam extra 0 .. 1");
    orbis_terrenum_clima_dare(o, &mundus, 0.5f, &clima, &regio);
    CREDO_VERUM (orbis_terrenum_calor(&clima, 0.0f, -ora) == 0.0f);
    CREDO_VERUM (orbis_terrenum_calor(&clima, 0.0f, ora) == 1.0f);
    per (k = -X; k <= X; k++)
    {
        f32 t = terrenum_calor_in(&regio, 13.0f * (f32)k,
            ora * (f32)k * 0.1f);

        CREDO_VERUM (t >= 0.0f && t <= 1.0f);
    }

    CREDO_GRADUS ("altum frigidius quam idem locus sine monte");
    clima.altitudinis = 1.0f;
    CREDO_VERUM (orbis_aquae_solum_in(o->aqua, 0.0f, 0.0f) > 32.0f);
    clima.quota = 1.0f;
    CREDO_VERUM (orbis_terrenum_calor(&clima, 0.0f, 0.0f) == 0.0f);
    clima.quota = 0.0f;
    CREDO_VERUM (orbis_terrenum_calor(&clima, 0.0f, ora) == 0.0f);
}

/* insula ex saxis (orbis_insula.h): faucium parietes, saxa ex tabula */
interior vacuum
_sectio_insula (
    CredoContextus* c)
{
       OrbisMundus mundus  = orbis_mundus(VII);
     TerrenumRegio regio   = terrenum_regio(VII,
         TERRENUM_PLAGA_PINETUM);
     TerrenumRegio  altera    = regio;
    TerrenumPetrae  petrae    = terrenum_petrae_ordinariae(VII);
     TerrenumTofus  tofus     = terrenum_tofus_ordinarius(VII);
               s32  mali      = ZEPHYRUM;
               s32  parietes  = ZEPHYRUM;
               s32  schisti   = ZEPHYRUM;
               s32  tofi      = ZEPHYRUM;
               s32  ambo      = ZEPHYRUM;
               s32  venae     = ZEPHYRUM;
               s32  alienae   = ZEPHYRUM;
               s32  colores   = ZEPHYRUM;
   TerrenumColores  col;
     OrbisTerrenum* o;
         OrbisRipa  ripa;
               f32  directio = petrae.directio;
               s32  j;
               s32  k;

    CREDO_GRADUS ("sine insula: saxa non mutantur");
    mundus.formula.insulae_latus = LATUS_INSULAE;
    CREDO_NIHIL (orbis_terrenum_insulam_parare(c->piscina, &mundus,
        LATUS_INSULAE, &altera, NIHIL));
    o = orbis_terrenum_parare(c->piscina, &mundus, LATUS_INSULAE,
        &altera, NIHIL);
    CREDO_NECESSE (o != NIHIL);
    CREDO_NIHIL (o->insula);
    CREDO_FALSUM (orbis_terrenum_saxa_dare(o, &petrae, &tofus,
        &altera));
    CREDO_VERUM (altera.color_saxi == NIHIL && !altera.rupes_procul);
    CREDO_VERUM (petrae.tabula == NIHIL && tofus.tabula == NIHIL);
    CREDO_VERUM (petrae.directio == directio);

    CREDO_GRADUS ("insula: laminae a iugo ad meridiem cadunt");
    mundus.formula.insulae_latus = ORBIS_INSULAE_LATUS_MINIMUM;
    o = orbis_terrenum_insulam_parare(c->piscina, &mundus,
        ORBIS_INSULAE_LATUS_MINIMUM + XXXII, &regio, NIHIL);
    CREDO_NECESSE (o != NIHIL && o->insula != NIHIL);
    CREDO_VERUM (orbis_terrenum_saxa_dare(o, &petrae, &tofus,
        &regio));
    CREDO_VERUM (petrae.directio > 0.0f && petrae.directio < 180.0f);

    CREDO_GRADUS ("saxa ex tabula, faucium parietes erecti");
    per (j = -LXXX; j <= LXXX; j++)
    {
        per (k = -LXXX; k <= LXXX; k++)
        {
                           f32 x = (f32)k * 25.0f;
                           f32 z = (f32)j * 25.0f;
            StereometriaVector p;
                           f32 latum;
                           f32 solum;
                           f32 s;
                           f32 t;

            latum  = orbis_aquae_solum_in(o->aqua, x, z);
            solum  = orbis_insulae_solum_in(o->insula, x, z, latum);
            p      = stereometria_vector(x, 77.0f, z);
            s      = terrenum_petrae_confinium(&petrae, p);
            t      = terrenum_tofus_confinium(&tofus, p);

            mali += s != orbis_insulae_schistus_in(o->insula, x, z)
                || t != orbis_insulae_tofus_in(o->insula, x, z)
                ? I : ZEPHYRUM;
            schisti  += s > 0.0f ? I : ZEPHYRUM;
            tofi     += t > 0.0f ? I : ZEPHYRUM;
            ambo     += s > 0.0f && t > 0.0f ? I : ZEPHYRUM;
            /* venae solum ubi granitum propius est quam tofus */
            si (terrenum_petrae_venae(&petrae, p) < 100.0f)
            {
                venae++;
                alienae += t >= -s ? I : ZEPHYRUM;
            }
            terrenum_colores(&regio, x, z, &col);
            si (t > 6.0f)
            {
                f32 w[ORBIS_PLAGAE_NUMERUS];

                regio.loca.pondera(regio.loca.datum, x, z, w);
                colores += w[ORBIS_PLAGA_RUPES] != 0.0f ? I : ZEPHYRUM;
            }
            /* tofus fulvus, schistus canus paulum viridis */
            si (t > 6.0f)
            {
                colores += col.saxum[ZEPHYRUM] < 190.0f ? I : ZEPHYRUM;
            }
            alioquin si (s > 6.0f && t < -6.0f)
            {
                colores += col.saxum[I] <= col.saxum[ZEPHYRUM]
                    ? I : ZEPHYRUM;
            }
            parietes += solum > latum + 1.0f ? I : ZEPHYRUM;
            si (!orbis_ripam_quaerere(o->alvei, x, z, &ripa))
            {
                mali += regio.fundamentum.altitudo(
                    regio.fundamentum.datum, x, z) != solum
                    ? I : ZEPHYRUM;
            }
        }
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (ambo, ZEPHYRUM);
    CREDO_MAIOR_S32 (venae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (alienae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (colores, ZEPHYRUM);
    CREDO_MAIOR_S32 (schisti, C);
    CREDO_MAIOR_S32 (tofi, C);
    CREDO_MAIOR_S32 (parietes, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "clima", _sectio_clima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iuncturam", _sectio_iunctura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flumina", _sectio_flumina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "insulam", _sectio_insula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagas", _sectio_plagae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_terrenum", SECTIONES);
}
