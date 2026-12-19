/* probatio_terrenum.c - Probationes soli generati (terrenum.h,
 * terrenum_statua.h)
 *
 * Bibliotheca ADUMBRATIO est: numeri terrae nondum fixi sunt, ergo
 * hic PROPRIETATES probantur (puritas, continuitas, pondera, res
 * intra cellas suas, statua quam mundus ambulare potest), non
 * valores certi seminis.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "statua.h"
#include "mundus_solum.h"
#include "terrenum.h"
#include "terrenum_statua.h"
#include <stdio.h>

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}


    /* ==================================================
     * PURITAS: idem semen et locus, idem valor
     * ================================================== */

interior vacuum
_sectio_puritas (
    CredoContextus* c)
{
    TerrenumRegio a = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio b = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio d = terrenum_regio(VIII, TERRENUM_PLAGA_PINETUM);
              f32 prima[XVI];
              i32 pares     = ZEPHYRUM;
              i32 diversae  = ZEPHYRUM;
              i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        prima[k] = terrenum_altitudo(&a, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f);
    }
    /* ordine inverso, regione altera eiusdem seminis */
    per (k = XV; ; k--)
    {
        f32 h = terrenum_altitudo(&b, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f);

        si (h == prima[k])
        {
            pares++;
        }
        si (terrenum_altitudo(&d, (f32)k * 17.3f,
            (f32)k * 9.1f + 3.0f) != prima[k])
        {
            diversae++;
        }
        si (k == ZEPHYRUM)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (pares, XVI);
    /* semen aliud terram aliam dat (fere ubique) */
    CREDO_VERUM (diversae >= XII);
}


    /* ==================================================
     * PLAGAE
     * ================================================== */

interior vacuum
_sectio_plagae (
    CredoContextus* c)
{
    TerrenumRegio pinetum = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumRegio palus = terrenum_regio(II, TERRENUM_PLAGA_PALUS);
    TerrenumRegio ignota = terrenum_regio(II, 99U);
              f32 maxima_pineti = -1.0e9f;
              f32 maxima_paludis = -1.0e9f;
              i32 x;
              i32 z;

    (vacuum)c;
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGA_PINETUM)
        != NIHIL);
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGA_PALUS)
        != NIHIL);
    CREDO_VERUM (terrenum_plagae_titulus(TERRENUM_PLAGAE_NUMERUS)
        == NIHIL);
    /* plaga ignota pinetum fit */
    CREDO_AEQUALIS_I32 (ignota.plaga, TERRENUM_PLAGA_PINETUM);
    CREDO_VERUM (pinetum.minorum_numerus >= II);
    CREDO_VERUM (palus.minorum_numerus >= II);
    CREDO_VERUM (pinetum.minorum_numerus <= TERRENUM_MINORES_MAXIMAE);

    per (z = ZEPHYRUM; z < XXXII; z++)
    {
        per (x = ZEPHYRUM; x < XXXII; x++)
        {
            f32 a = terrenum_altitudo(&pinetum, (f32)x * 8.0f,
                (f32)z * 8.0f);
            f32 b = terrenum_altitudo(&palus, (f32)x * 8.0f,
                (f32)z * 8.0f);

            si (a > maxima_pineti)
            {
                maxima_pineti = a;
            }
            si (b > maxima_paludis)
            {
                maxima_paludis = b;
            }
        }
    }
    /* palus plana est, pinetum montuosum */
    CREDO_VERUM (maxima_paludis < 8.0f);
    CREDO_VERUM (maxima_pineti > 10.0f);
}


    /* ==================================================
     * CONTINUITAS: solum inter formulas mixtas non scinditur
     * ================================================== */

interior vacuum
_sectio_continuitas (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r       = terrenum_regio(II, plaga);
                  f32 saltus  = 0.0f;
                  i32 k;

        /* linea obliqua per regionem totam, passu 0.05 */
        per (k = ZEPHYRUM; k < 6000U; k++)
        {
            f32 x = (f32)k * 0.05f;
            f32 z = (f32)k * 0.031f + 20.0f;
            f32 d = _absolutum(terrenum_altitudo(&r, x + 0.05f,
                z + 0.031f) - terrenum_altitudo(&r, x, z));

            si (d > saltus)
            {
                saltus = d;
            }
        }
        /* passus 0.06 unitatum: saltus supra 0.5 scissura esset */
        CREDO_VERUM (saltus < 0.5f);
    }
}


    /* ==================================================
     * PONDERA plagarum minorum
     * ================================================== */

interior vacuum
_sectio_pondera (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r              = terrenum_regio(II, plaga);
        TerrenumRegio nuda           = r;
                  i32 prava          = ZEPHYRUM;
                  i32 minores_visae  = ZEPHYRUM;
                  i32 x;
                  i32 z;

        nuda.minorum_numerus = ZEPHYRUM;
        per (z = ZEPHYRUM; z < XL; z++)
        {
            per (x = ZEPHYRUM; x < XL; x++)
            {
                f32 p[TERRENUM_MINORES_MAXIMAE + I];
                f32 summa  = 0.0f;
                f32 w_x    = (f32)x * 6.4f;
                f32 w_z    = (f32)z * 6.4f;
                i32 k;

                terrenum_pondera(&r, w_x, w_z, p);
                per (k = ZEPHYRUM; k <= TERRENUM_MINORES_MAXIMAE; k++)
                {
                    si (p[k] < 0.0f || p[k] > 1.0f)
                    {
                        prava++;
                    }
                    summa += p[k];
                }
                si (_absolutum(summa - 1.0f) > 0.001f)
                {
                    prava++;
                }
                si (p[ZEPHYRUM] < 0.5f)
                {
                    minores_visae++;
                }
                /* sine minoribus: principalis sola */
                terrenum_pondera(&nuda, w_x, w_z, p);
                si (p[ZEPHYRUM] != 1.0f)
                {
                    prava++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        /* minores re vera partem regionis tenent */
        CREDO_VERUM (minores_visae > XL);
        CREDO_VERUM (minores_visae < 1200U);
    }
}


    /* ==================================================
     * RES: intra cellam suam, supra aquam, generis noti
     * ================================================== */

interior vacuum
_sectio_res (
    CredoContextus* c)
{
    i32 plaga;

    (vacuum)c;
    per (plaga = ZEPHYRUM; plaga < TERRENUM_PLAGAE_NUMERUS; plaga++)
    {
        TerrenumRegio r = terrenum_regio(II, plaga);
                  i32 numeri[V];
                  i32 prava = ZEPHYRUM;
                  s32 cx;
                  s32 c_z;
                  i32 k;

        per (k = ZEPHYRUM; k < V; k++)
        {
            numeri[k] = ZEPHYRUM;
        }
        per (c_z = ZEPHYRUM; c_z < C; c_z++)
        {
            per (cx = ZEPHYRUM; cx < C; cx++)
            {
                TerrenumRes res;
                TerrenumRes iterum;
                        b32 est = terrenum_res_cellae(&r, cx, c_z,
                            &res);
                        f32 y;

                si (   est != terrenum_res_cellae(&r, cx, c_z, &iterum)
                    || res.genus != iterum.genus || res.x != iterum.x
                    || res.z != iterum.z)
                {
                    prava++;
                }
                si (!est)
                {
                    si (res.genus != TERRENUM_RES_NULLA)
                    {
                        prava++;
                    }
                    perge;
                }
                si (   res.genus < TERRENUM_RES_ARBOR
                    || res.genus > TERRENUM_RES_FLOS)
                {
                    prava++;
                    perge;
                }
                numeri[res.genus]++;
                si (   res.x < (f32)cx * TERRENUM_CELLA
                    || res.x > (f32)(cx + I) * TERRENUM_CELLA
                    || res.z < (f32)c_z * TERRENUM_CELLA
                    || res.z > (f32)(c_z + I) * TERRENUM_CELLA
                    || !(res.scala > 0.0f))
                {
                    prava++;
                }
                y = terrenum_altitudo(&r, res.x, res.z);
                /* harundines solae in aqua stant */
                si (   res.genus != TERRENUM_RES_HARUNDO
                    && y < r.aqua + 0.2f)
                {
                    prava++;
                }
            }
        }
        CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
        CREDO_VERUM (numeri[TERRENUM_RES_ARBOR] > C);
        si (plaga == TERRENUM_PLAGA_PALUS)
        {
            CREDO_VERUM (numeri[TERRENUM_RES_HARUNDO] > C);
            CREDO_AEQUALIS_I32 (numeri[TERRENUM_RES_FLOS], ZEPHYRUM);
        }
        alioquin
        {
            CREDO_VERUM (numeri[TERRENUM_RES_SAXUM] > X);
            CREDO_VERUM (numeri[TERRENUM_RES_FLOS] > X);
        }
    }
}


    /* ==================================================
     * COLOR soli
     * ================================================== */

interior vacuum
_sectio_color (
    CredoContextus* c)
{
    TerrenumRegio r      = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
              i32 prava  = ZEPHYRUM;
              i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        f32 rgb[III];
        i32 j;

        terrenum_color_soli(&r, (f32)k * 1.3f, (f32)k * 0.9f, rgb);
        per (j = ZEPHYRUM; j < III; j++)
        {
            si (!(rgb[j] >= 0.0f && rgb[j] <= 255.0f))
            {
                prava++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (prava, ZEPHYRUM);
}


    /* ==================================================
     * STATUA: regio ut locus quem mundus ambulat
     * ================================================== */

interior vacuum
_sectio_statua (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("terrenum",
        (memoriae_index)XVI * MXXIV * MXXIV);
    TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
           Statua* statua;
      MundusSolum* solum;
              i32  gressibiles  = ZEPHYRUM;
              i32  aquae        = ZEPHYRUM;
              i32  solidae      = ZEPHYRUM;
              i32  deorsum      = ZEPHYRUM;
              i32  k;

    (vacuum)c;
    CREDO_VERUM (piscina != NIHIL);
    si (!piscina)
    {
        redde;
    }
    /* argumenta prava */
    CREDO_VERUM (terrenum_statuam_struere(NIHIL, 0.0f, 0.0f, 32.0f,
        1.0f, piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 0.0f, 1.0f,
        piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 32.0f, 0.0f,
        piscina) == NIHIL);
    CREDO_VERUM (terrenum_statuam_struere(&r, 0.0f, 0.0f, 32.0f, 1.0f,
        NIHIL) == NIHIL);

    /* quadratum LXIV unitatum circa litus (semen II: terra et aqua) */
    statua = terrenum_statuam_struere(&r, 96.0f, 96.0f, 64.0f, 1.0f,
        piscina);
    CREDO_VERUM (statua != NIHIL);
    si (!statua)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_AEQUALIS_I32 (statua->nodorum, TERRENUM_STATUAE_NODI);
    CREDO_AEQUALIS_I32 (statua->indicum % III, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (statua->verticum, statua->indicum);
    CREDO_VERUM (statua->unitates_mundi);
    CREDO_AEQUALIS_I32 (statua->texturarum, I);
    /* pars prima solum est: LXIV * LXIV facies, binis triangulis */
    CREDO_AEQUALIS_I32 (statua->partes[ZEPHYRUM].indicum,
        LXIV * LXIV * VI);
    /* facies soli sursum spectant */
    per (k = ZEPHYRUM; k < statua->partes[ZEPHYRUM].indicum; k++)
    {
        si (!(statua->normales[(memoriae_index)k * III + I] > 0.0f))
        {
            deorsum++;
        }
    }
    CREDO_AEQUALIS_I32 (deorsum, ZEPHYRUM);
    per (k = ZEPHYRUM; k < TERRENUM_STATUAE_NODI; k++)
    {
        CREDO_VERUM (terrenum_statuae_nodi_titulus(k) != NIHIL);
    }
    CREDO_VERUM (terrenum_statuae_nodi_titulus(TERRENUM_STATUAE_NODI)
        == NIHIL);

    /* quattuor quadrata vicina idem ac unum magnum ferunt: quaeque
     * res in uno solo est (nec bis nec numquam). Triangula: solum et
     * res eadem; aqua II per quadratum, ergo VI plura */
    {
        /* in silva (semen II): res multae in commissuris */
        Statua* magna = terrenum_statuam_struere(&r, 0.0f, 160.0f,
            64.0f, 1.0f, piscina);
        i32 summa = ZEPHYRUM;
        i32 q;

        CREDO_VERUM (magna != NIHIL);
        /* res re vera adsunt: plus quam solum et aqua */
        CREDO_VERUM (magna && magna->indicum
            > (LXIV * LXIV * II + II + CC) * III);

        per (q = ZEPHYRUM; q < IV; q++)
        {
            Statua* pars = terrenum_statuam_struere(&r,
                (f32)(q % II) * 32.0f,
                160.0f + (f32)(q / II) * 32.0f, 32.0f, 1.0f, piscina);

            CREDO_VERUM (pars != NIHIL);
            summa += pars ? pars->indicum : ZEPHYRUM;
        }
        CREDO_AEQUALIS_I32 (summa,
            (magna ? magna->indicum : ZEPHYRUM) + VI * III);
    }

    /* sine plano aquae (pictor aquam ipse pingit): duo triangula
     * minus, cetera eadem; ordinarie planum adest */
    {
        TerrenumRegio  sicca = r;
               Statua* nuda;

        CREDO_FALSUM (r.sine_plano_aquae);
        sicca.sine_plano_aquae = VERUM;
        nuda = terrenum_statuam_struere(&sicca, 0.0f, 160.0f, 64.0f,
            1.0f, piscina);
        CREDO_VERUM (nuda != NIHIL);
        si (nuda)
        {
            Statua* plena = terrenum_statuam_struere(&r, 0.0f, 160.0f,
                64.0f, 1.0f, piscina);

            CREDO_VERUM (plena != NIHIL);
            CREDO_AEQUALIS_I32 (nuda->indicum + II * III,
                plena ? plena->indicum : ZEPHYRUM);
        }
    }

    /* tabula gressus ut mundus eam struit */
    solum = mundus_solum_struere(statua, piscina);
    CREDO_VERUM (solum != NIHIL);
    si (solum)
    {
        per (k = ZEPHYRUM; k < solum->latitudo * solum->altitudo; k++)
        {
            si (solum->genera[k] == MUNDUS_SOLUM_GRESSIBILE)
            {
                gressibiles++;
            }
            alioquin si (solum->genera[k] == MUNDUS_SOLUM_AQUA)
            {
                aquae++;
            }
            alioquin si (solum->genera[k] == MUNDUS_SOLUM_SOLIDUM)
            {
                solidae++;
            }
        }
        /* terra ambulatur, aqua obstat, trunci et saxa obstant */
        CREDO_VERUM (gressibiles > M);
        CREDO_VERUM (aquae > M);
        CREDO_VERUM (solidae > X);
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "puritatem", _sectio_puritas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagas", _sectio_plagae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "continuitatem", _sectio_continuitas, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "pondera", _sectio_pondera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _sectio_res, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colorem", _sectio_color, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuam", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum", SECTIONES);
}
