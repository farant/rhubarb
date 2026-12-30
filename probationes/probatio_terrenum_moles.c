/* probatio_terrenum_moles.c - Probationes rupis vestitae
 * (terrenum_moles.h)
 *
 * Numeri formae nondum fixi sunt: PROPRIETATES probantur (petra
 * solum ubi rupes est, intra tesseram, prope parietem, non sepulta,
 * eadem bis), non valores certi seminis.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "terrenum.h"
#include "terrenum_moles.h"
#include <math.h>
#include <string.h>

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

/* tessera (latus XXXII) in qua costa craticulae saltum saltem V
 * habet; FALSUM si nulla intra XII x XII */
interior b32
_tesseram_rupis_invenire (
    constans TerrenumRegio* r,
                       f32* x0,
                       f32* z0)
{
    i32 tx;
    i32 t_z;
    i32 x;
    i32 z;

    per (t_z = ZEPHYRUM; t_z < XII; t_z++)
    {
        per (tx = ZEPHYRUM; tx < XII; tx++)
        {
            per (z = IV; z < XXVIII; z += II)
            {
                per (x = IV; x < XXVIII; x++)
                {
                    f32 locus_x = (f32)(tx * XXXII + x);
                    f32 locus_z = (f32)(t_z * XXXII + z);

                    si (_absolutum(terrenum_altitudo(r, locus_x + 1.0f,
                            locus_z)
                        - terrenum_altitudo(r, locus_x, locus_z))
                        >= 5.0f)
                    {
                        *x0 = (f32)(tx * XXXII);
                        *z0 = (f32)(t_z * XXXII);
                        redde VERUM;
                    }
                }
            }
        }
    }
    redde FALSUM;
}

/* solum altissimum (aut, signo negativo, infimum) intra quadratum
 * lateris 2 x radius circa locum (passu dimidio) */
interior f32
_solum_extremum (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z,
                       f32  radius,
                       f32  signum)
{
    f32 maxima = -1.0e9f;
    f32 dx;
    f32 d_z;

    per (d_z = -radius; d_z <= radius; d_z += 0.5f)
    {
        per (dx = -radius; dx <= radius; dx += 0.5f)
        {
            f32 h = signum * terrenum_altitudo(r, x + dx, z + d_z);

            maxima = h > maxima ? h : maxima;
        }
    }
    redde signum * maxima;
}


    /* ==================================================
     * RECUSATIONES et terra sine rupibus
     * ================================================== */

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
                   Piscina* piscina = piscina_generare_dynamicum(
                       "probatio_terrenum_moles", MXXIV * MXXIV);
             TerrenumRegio pinetum = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
             TerrenumRegio palus = ambulator_regio(VII,
                 TERRENUM_PLAGA_PALUS);
        TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
    TerrenumMolesReticulum moles;

    (vacuum)c;
    CREDO_FALSUM (terrenum_molem_struere(NIHIL, 0.0f, 0.0f, 32.0f,
        NIHIL, piscina, &moles));
    CREDO_FALSUM (terrenum_molem_struere(&pinetum, 0.0f, 0.0f, 32.0f,
        NIHIL, NIHIL, &moles));
    CREDO_FALSUM (terrenum_molem_struere(&pinetum, 0.0f, 0.0f, 32.0f,
        NIHIL, piscina, NIHIL));
    CREDO_FALSUM (terrenum_molem_struere(&pinetum, 0.0f, 0.0f, 0.0f,
        NIHIL, piscina, &moles));
    forma.cella = 0.0f;
    CREDO_FALSUM (terrenum_molem_struere(&pinetum, 0.0f, 0.0f, 32.0f,
        &forma, piscina, &moles));

    /* palus rupes non habet: bene, sine triangulis */
    moles.triangula = XCIX;
    CREDO_VERUM (terrenum_molem_struere(&palus, 64.0f, 64.0f, 32.0f,
        NIHIL, piscina, &moles));
    CREDO_AEQUALIS_I32 (moles.triangula, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (moles.cellulae, ZEPHYRUM);

    piscina_destruere(piscina);
}


    /* ==================================================
     * MOLES: tessera cum rupe
     * ================================================== */

interior vacuum
_sectio_moles (
    CredoContextus* c)
{
                   Piscina* piscina = piscina_generare_dynamicum(
                       "probatio_terrenum_moles", MXXIV * MXXIV);
             TerrenumRegio regio = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
        TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
    TerrenumMolesReticulum moles;
    TerrenumMolesReticulum altera;
    TerrenumMolesReticulum plana;
                       f32 x0         = 0.0f;
                       f32 z0         = 0.0f;
                       i32 extra      = ZEPHYRUM;
                       i32 sepulta    = ZEPHYRUM;
                       i32 alta       = ZEPHYRUM;
                       i32 prava      = ZEPHYRUM;
                       i32 eminentia  = ZEPHYRUM;
                       i32 k;
                       i32 q;

    (vacuum)c;
    CREDO_NECESSE (_tesseram_rupis_invenire(&regio, &x0, &z0));
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, NIHIL,
        piscina, &moles));
    CREDO_VERUM (moles.triangula > C);
    CREDO_VERUM (moles.cellulae > X);
    CREDO_VERUM (moles.puncta > M);
    CREDO_NECESSE_NON_NIHIL (moles.anguli);

    per (k = ZEPHYRUM; k < moles.triangula; k++)
    {
        constans StereometriaVector* t = moles.anguli + k * III;
                                f32  mx = (t[ZEPHYRUM].x + t[I].x
                                    + t[II].x) / 3.0f;
                                f32 m_z = (t[ZEPHYRUM].z + t[I].z
                                    + t[II].z) / 3.0f;
                                b32 sub_solo = VERUM;

        /* medium intra tesseram */
        si (   mx < x0 || m_z < z0 || mx >= x0 + 32.0f
            || m_z >= z0 + 32.0f)
        {
            extra++;
        }
        per (q = ZEPHYRUM; q < III; q++)
        {
            si (   !(t[q].y > -1000.0f && t[q].y < 1000.0f)
                || !(t[q].x > x0 - 4.0f && t[q].x < x0 + 36.0f)
                || !(t[q].z > z0 - 4.0f && t[q].z < z0 + 36.0f))
            {
                prava++;
            }
            /* solum pictum facies inter puncta craticulae est: in
             * pariete inter imum et summum eius iacet, ergo cum
             * infimo vicino confertur */
            si (t[q].y >= _solum_extremum(&regio, t[q].x, t[q].z,
                1.0f, -1.0f) - 0.45f)
            {
                sub_solo = FALSUM;
            }
            /* petra supra solum locale: quanto */
            si (t[q].y > terrenum_altitudo(&regio, t[q].x, t[q].z)
                + 1.0f)
            {
                eminentia++;
            }
        }
        si (sub_solo)
        {
            sepulta++;
        }
        /* nihil altius quam solum altissimum intra IV unitates (et
         * dimidia cella reticuli) */
        si (   k % VII == ZEPHYRUM
            && t[ZEPHYRUM].y > _solum_extremum(&regio, t[ZEPHYRUM].x,
                t[ZEPHYRUM].z, 4.0f, 1.0f) + 0.5f)
        {
            alta++;
        }
    }
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sepulta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (alta, ZEPHYRUM);
    /* petra ante parietem stat: pars verticum plus quam unitatem
     * supra solum suum */
    CREDO_VERUM (eminentia > L);

    /* eadem bis */
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, NIHIL,
        piscina, &altera));
    CREDO_AEQUALIS_I32 (altera.triangula, moles.triangula);
    CREDO_AEQUALIS_I32 (altera.cellulae, moles.cellulae);
    CREDO_VERUM (memcmp(altera.anguli, moles.anguli,
        (memoriae_index)moles.triangula * III
        * magnitudo(StereometriaVector)) == ZEPHYRUM);

    /* forma: sine prominentia nulla cellula ante faciem additur et
     * cellulae pauciores; sine rimis reticulum aliud */
    forma.prominentia = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_AEQUALIS_I32 (plana.prominentes, ZEPHYRUM);
    CREDO_VERUM (plana.cellulae <= moles.cellulae);
    CREDO_VERUM (plana.cellulae + moles.prominentes == moles.cellulae);
    forma            = terrenum_moles_forma_ordinaria();
    forma.iuncturae  = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_AEQUALIS_I32 (plana.cellulae, moles.cellulae);
    CREDO_VERUM (plana.triangula != moles.triangula);

    /* cursus: sine eo (columnae rectae) cellulae aliae servantur */
    forma = terrenum_moles_forma_ordinaria();
    CREDO_VERUM (forma.cursus > 0.5f);
    forma.cursus = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_VERUM (plana.triangula > C);
    CREDO_VERUM (plana.cellulae != moles.cellulae
        || plana.triangula != moles.triangula);

    /* ora attrita, laminae, inclinatio */
    CREDO_VERUM (moles.remotae > ZEPHYRUM);
    CREDO_VERUM (moles.tenues > ZEPHYRUM);
    forma      = terrenum_moles_forma_ordinaria();
    forma.ora  = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_AEQUALIS_I32 (plana.remotae, ZEPHYRUM);
    CREDO_VERUM (plana.cellulae > moles.cellulae);
    forma          = terrenum_moles_forma_ordinaria();
    forma.laminae  = FALSUM;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_AEQUALIS_I32 (plana.tenues, ZEPHYRUM);
    CREDO_VERUM (plana.cellulae > moles.cellulae);
    /* sine inclinatione pes minus prominet: cellulae pauciores */
    forma             = terrenum_moles_forma_ordinaria();
    forma.inclinatio  = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &plana));
    CREDO_VERUM (plana.cellulae < moles.cellulae);

    piscina_destruere(piscina);
}


    /* ==================================================
     * APERTURA: via ostii per molem
     * ================================================== */

/* triangula quorum medium altius quam @intus in apertura iacet, et
 * quae longe extra eam (octo unitates) */
interior vacuum
_numerare (
    constans TerrenumMolesReticulum* moles,
          constans TerrenumApertura* a,
                                i32* intra,
                                i32* extra)
{
    i32 k;

    *intra = ZEPHYRUM;
    *extra = ZEPHYRUM;
    per (k = ZEPHYRUM; k < moles->triangula; k++)
    {
        constans StereometriaVector* t = moles->anguli + k * III;
                                f32  d = terrenum_aperturae_altitudo(a,
                                    (t[ZEPHYRUM].x + t[I].x + t[II].x)
                                        / 3.0f,
                                    (t[ZEPHYRUM].z + t[I].z + t[II].z)
                                        / 3.0f);

        *intra += d > 0.4f;
        *extra += d < -8.0f;
    }
}

interior vacuum
_sectio_apertura (
    CredoContextus* c)
{
                   Piscina* piscina = piscina_generare_dynamicum(
                       "probatio_terrenum_moles", MXXIV * MXXIV);
             TerrenumRegio regio = ambulator_regio(VII,
                 TERRENUM_PLAGA_PINETUM);
        TerrenumMolesForma forma = terrenum_moles_forma_ordinaria();
    TerrenumMolesReticulum moles;
    TerrenumMolesReticulum secta;
          TerrenumApertura a;
                       f32 x0         = 0.0f;
                       f32 z0         = 0.0f;
                       f32 eminentia  = 0.0f;
                       i32 intra;
                       i32 extra;
                       i32 intra_secta;
                       i32 extra_secta;
                       i32 k;

    (vacuum)c;
    CREDO_NECESSE (_tesseram_rupis_invenire(&regio, &x0, &z0));
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, NIHIL,
        piscina, &moles));
    /* via per petram quae maxime supra solum suum eminet */
    memset(&a, ZEPHYRUM, magnitudo(a));
    a.foras_x    = 1.0f;
    a.retro      = 3.0f;
    a.longitudo  = 3.0f;
    a.dimidium   = 2.0f;
    per (k = ZEPHYRUM; k < moles.triangula; k++)
    {
        constans StereometriaVector* t = moles.anguli + k * III;
                                f32  e = t->y
                                    - terrenum_altitudo(&regio, t->x,
                                        t->z);

        si (e > eminentia)
        {
            eminentia  = e;
            a.x        = t->x;
            a.z        = t->z;
        }
    }
    CREDO_VERUM (eminentia > 2.0f);
    _numerare(&moles, &a, &intra, &extra);
    CREDO_VERUM (intra > X);
    CREDO_VERUM (extra > C);

    forma.aperturae    = &a;
    forma.aperturarum  = I;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &secta));
    _numerare(&secta, &a, &intra_secta, &extra_secta);
    /* via vacua, petra longinqua eadem */
    CREDO_AEQUALIS_I32 (intra_secta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (extra_secta, extra);
    CREDO_VERUM (secta.triangula > C);

    /* numerus 0: tabula non legitur */
    forma.aperturarum = ZEPHYRUM;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &secta));
    CREDO_AEQUALIS_I32 (secta.triangula, moles.triangula);
    piscina_destruere(piscina);
}

/* SCHISTUS (terrenum_petra.h): petra per triangulum notatur, facies
 * foras spectant, granitum sine petris idem manet */
interior vacuum
_sectio_schistus (
    CredoContextus* c)
{
                  Piscina* piscina = piscina_generare_dynamicum(
                      "probatio_moles_schisti", M * M);
            TerrenumRegio  regio   = ambulator_regio(VII,
                TERRENUM_PLAGA_PINETUM);
           TerrenumPetrae  petrae;
       TerrenumMolesForma  forma = terrenum_moles_forma_ordinaria();
   TerrenumMolesReticulum  granitum;
   TerrenumMolesReticulum  moles;
   TerrenumMolesReticulum  iterum;
        GranitumIuncturae  iuncturae;
                      f32  x0 = 0.0f;
                      f32  z0 = 0.0f;
                      i32  numeri[TERRENUM_MOLES_GENERA];
                      i32  sursum   = ZEPHYRUM;
                      i32  deorsum  = ZEPHYRUM;
                      i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (_tesseram_rupis_invenire(&regio, &x0, &z0));
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &granitum));
    CREDO_VERUM (granitum.genera == NIHIL);

    petrae           = terrenum_petrae_ordinariae(VII);
    petrae.schistus  = 1.0f;
    CREDO_VERUM (terrenum_petrae_confinium(&petrae,
        stereometria_vector(x0, 0.0f, z0)) > 0.0f);
    forma.petrae = &petrae;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &moles));
    CREDO_NECESSE (moles.genera != NIHIL);
    terrenum_petrae_iuncturae(&petrae, &iuncturae);
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    per (k = ZEPHYRUM; k < moles.triangula; k++)
    {
        constans StereometriaVector* a = moles.anguli + k * III;
                 StereometriaVector  n = stereometria_crux(
                     stereometria_subtrahere(a[I], a[ZEPHYRUM]),
                     stereometria_subtrahere(a[II], a[ZEPHYRUM]));

        CREDO_NECESSE (moles.genera[k] < TERRENUM_MOLES_GENERA);
        numeri[moles.genera[k]]++;
        si (moles.genera[k] == TERRENUM_MOLES_LAMINA)
        {
            si (stereometria_productum(n, iuncturae.normales[II])
                > 0.0f)
            {
                sursum++;
            }
            alioquin
            {
                deorsum++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (numeri[TERRENUM_MOLES_GRANITUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri[TERRENUM_MOLES_VENA], ZEPHYRUM);
    CREDO_VERUM (numeri[TERRENUM_MOLES_LAMINA] > C);
    CREDO_VERUM (numeri[TERRENUM_MOLES_FRACTURA] > C);
    /* tabulae super se iacent: plana superiora plura patent */
    CREDO_VERUM (sursum > deorsum);

    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &iterum));
    CREDO_AEQUALIS_I32 (iterum.triangula, moles.triangula);
    CREDO_VERUM (memcmp(iterum.anguli, moles.anguli,
        (memoriae_index)moles.triangula * III
        * magnitudo(StereometriaVector)) == ZEPHYRUM);

    /* pars nulla: granitum ipsum, triangula eadem */
    petrae.schistus = 0.0f;
    CREDO_NECESSE (terrenum_molem_struere(&regio, x0, z0, 32.0f, &forma,
        piscina, &iterum));
    CREDO_AEQUALIS_I32 (iterum.triangula, granitum.triangula);
    CREDO_VERUM (memcmp(iterum.anguli, granitum.anguli,
        (memoriae_index)granitum.triangula * III
        * magnitudo(StereometriaVector)) == ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "molem", _sectio_moles, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aperturam", _sectio_apertura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "schistum", _sectio_schistus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_moles", SECTIONES);
}
