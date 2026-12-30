/* probatio_terrenum_longinqua.c - Probationes terrae longinquae
 * (terrenum_longinqua.h, terrenum_statuam_longinquam_struere,
 * terrenum_tesserae_quadratum_vivum): statua lata, copia tesserarum
 * latarum cum et sine ordine operum, foramen tesserarum propinquarum.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "statua.h"
#include "statua_pictura.h"
#include "terrenum.h"
#include "terrenum_statua.h"
#include "terrenum_tesserae.h"
#include "terrenum_longinqua.h"
#include "opifices.h"
#include "stamen.h"
#include <math.h>
#include <string.h>

#define LATUS TERRENUM_LONGINQUA_LATUS

/* quid dimissio audivit (contextus dimissionis) */
nomen structura {
    i32 auditae;
    i32 sine_statua;
} Auditor;

interior vacuum
_dimissio (
             vacuum* ctx,
    constans Statua* statua)
{
    Auditor* a = (Auditor*)ctx;

    a->auditae++;
    /* statua adhuc viva et integra esse debet */
    si (!statua || statua->nodorum == ZEPHYRUM || !statua->positiones)
    {
        a->sine_statua++;
    }
}

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

/* nota statuae: summa octetorum positionum (ordo valet) */
interior i32
_nota (
    constans Statua* s)
{
       constans i8* p = (constans i8*)s->positiones;
    memoriae_index  n = (memoriae_index)s->verticum * III
        * magnitudo(f32);
    memoriae_index k;
               i32 nota = ZEPHYRUM;

    per (k = ZEPHYRUM; k < n; k++)
    {
        nota = nota * XXXI + p[k];
    }
    redde nota;
}

/* statua locatarum cuius angulus minimus (x0, z0) est, aut NIHIL */
interior constans Statua*
_statua_anguli (
    constans StatuaLocata* locatae,
                      i32  numerus,
                      f32  x0,
                      f32  z0)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s          = locatae[k].statua;
                    f32  minimum_x  = 1.0e30f;
                    f32  minimum_z  = 1.0e30f;

        per (j = ZEPHYRUM; j < s->verticum; j++)
        {
            f32 x = s->positiones[(memoriae_index)j * III];
            f32 z = s->positiones[(memoriae_index)j * III + II];

            minimum_x = x < minimum_x ? x : minimum_x;
            minimum_z = z < minimum_z ? z : minimum_z;
        }
        si (   _absolutum(minimum_x - x0) < 0.01f
            && _absolutum(minimum_z - z0) < 0.01f)
        {
            redde s;
        }
    }
    redde NIHIL;
}


    /* ==================================================
     * STATUA LATA
     * ================================================== */

interior vacuum
_sectio_statua (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua statua",
        (memoriae_index)IV * MXXIV * MXXIV);
              TerrenumRegio r = ambulator_regio(II,
                  TERRENUM_PLAGA_PINETUM);
                     Statua* s;
                     Statua* alta;
                     Statua* prope;
     constans StatuaMateria* m;
                constans i8* p;
                        f32  rgb[III];
                        f32  x0          = -256.0f;
                        f32  z0          = 128.0f;
                        f32  passus      = LATUS / 16.0f;
                        i32  pravae      = ZEPHYRUM;
                        i32  extra       = ZEPHYRUM;
                        i32  dispares    = ZEPHYRUM;
                        i32  longinquae  = ZEPHYRUM;
                        i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);

    CREDO_GRADUS ("argumenta prava");
    CREDO_NIHIL (terrenum_statuam_longinquam_struere(NIHIL, x0, z0,
        LATUS, XVI, LXIV, 1.0f, piscina));
    CREDO_NIHIL (terrenum_statuam_longinquam_struere(&r, x0, z0,
        LATUS, ZEPHYRUM, LXIV, 1.0f, piscina));
    CREDO_NIHIL (terrenum_statuam_longinquam_struere(&r, x0, z0,
        LATUS, XVI, ZEPHYRUM, 1.0f, piscina));
    CREDO_NIHIL (terrenum_statuam_longinquam_struere(&r, x0, z0,
        0.0f, XVI, LXIV, 1.0f, piscina));

    CREDO_GRADUS ("pars una, solum solum");
    /* regio planum aquae et res HABET: statua lata neutrum fert */
    CREDO_FALSUM (r.sine_plano_aquae);
    s = terrenum_statuam_longinquam_struere(&r, x0, z0, LATUS, XVI,
        LXIV, 1.0f, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->partium, I);
    CREDO_AEQUALIS_I32 (s->indicum, (i32)(XVI * XVI * VI));
    CREDO_AEQUALIS_I32 (s->verticum, (i32)(XVI * XVI * VI));
    CREDO_VERUM (s->unitates_mundi);

    CREDO_GRADUS ("materia longinqua, nivalis, viridis");
    m = &s->materiae[s->partes[ZEPHYRUM].materia];
    CREDO_VERUM (m->longinqua);
    CREDO_VERUM (m->nivalis);
    CREDO_VERUM (m->viridis);
    CREDO_AEQUALIS_S32 (m->textura, ZEPHYRUM);

    CREDO_GRADUS ("vertices in craticula lata, altitudo demissa");
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 x       = s->positiones[(memoriae_index)k * III];
        f32 y       = s->positiones[(memoriae_index)k * III + I];
        f32 z       = s->positiones[(memoriae_index)k * III + II];
        f32 ordo_x  = (x - x0) / passus;
        f32 ordo_z  = (z - z0) / passus;

        si (   x < x0 - 0.01f || x > x0 + LATUS + 0.01f
            || z < z0 - 0.01f || z > z0 + LATUS + 0.01f
            || _absolutum(ordo_x - (f32)floor((f64)ordo_x + 0.5))
                > 0.001f
            || _absolutum(ordo_z - (f32)floor((f64)ordo_z + 0.5))
                > 0.001f)
        {
            extra++;
        }
        si (_absolutum(y - (terrenum_altitudo(&r, x, z) - 1.0f))
            > 0.01f)
        {
            pravae++;
        }
    }
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);

    CREDO_GRADUS ("demissio: vertices tantum descendunt");
    alta = terrenum_statuam_longinquam_struere(&r, x0, z0, LATUS, XVI,
        LXIV, 0.0f, piscina);
    CREDO_NECESSE (alta != NIHIL);
    CREDO_AEQUALIS_I32 (alta->verticum, s->verticum);
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        si (_absolutum(alta->positiones[(memoriae_index)k * III + I]
            - s->positiones[(memoriae_index)k * III + I] - 1.0f)
            > 0.001f)
        {
            dispares++;
        }
    }
    CREDO_AEQUALIS_I32 (dispares, ZEPHYRUM);

    CREDO_GRADUS ("textura: texela data, color ex generatore");
    CREDO_AEQUALIS_I32 (s->texturarum, I);
    CREDO_VERUM (s->texturae[ZEPHYRUM].latitudo == LXIV);
    CREDO_VERUM (s->texturae[ZEPHYRUM].altitudo == LXIV);
    terrenum_color_soli(&r, x0 + 10.5f * LATUS / 64.0f,
        z0 + 20.5f * LATUS / 64.0f, rgb);
    p = s->texturae[ZEPHYRUM].pixela
        + ((memoriae_index)XX * LXIV + X) * IV;
    CREDO_AEQUALIS_I32 (p[ZEPHYRUM], (i32)(rgb[ZEPHYRUM] + 0.5f));
    CREDO_AEQUALIS_I32 (p[I], (i32)(rgb[I] + 0.5f));
    CREDO_AEQUALIS_I32 (p[II], (i32)(rgb[II] + 0.5f));
    CREDO_AEQUALIS_I32 (p[III], 255);
    s = terrenum_statuam_longinquam_struere(&r, x0, z0, LATUS, VIII,
        XXXII, 1.0f, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->indicum, (i32)(VIII * VIII * VI));
    CREDO_VERUM (s->texturae[ZEPHYRUM].latitudo == XXXII);

    CREDO_GRADUS ("statua propinqua: nulla materia longinqua");
    prope = terrenum_statuam_struere(&r, 0.0f, 0.0f, 32.0f, 1.0f,
        piscina);
    CREDO_NECESSE (prope != NIHIL);
    per (k = ZEPHYRUM; k < prope->materiarum; k++)
    {
        si (prope->materiae[k].longinqua)
        {
            longinquae++;
        }
    }
    CREDO_AEQUALIS_I32 (longinquae, ZEPHYRUM);
    CREDO_VERUM (prope->texturae[ZEPHYRUM].latitudo == LXIV);
    /* planum aquae suum habet (regio id non vetat) */
    CREDO_VERUM (prope->partium > I);

    piscina_destruere(piscina);
}


    /* ==================================================
     * COPIA sine ordine operum
     * ================================================== */

interior vacuum
_sectio_copia (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua copia",
        (memoriae_index)IV * MXXIV * MXXIV);
              TerrenumRegio r = ambulator_regio(II,
                  TERRENUM_PLAGA_PINETUM);
          TerrenumLonginqua* t;
    TerrenumLonginquaNumeri  n;
               StatuaLocata  locatae[XVI];
                    Auditor  auditor;
                        i32  k;
                        i32  structae;
                        s32  dx;
                        s32  d_z;
                        f32  quadratum[IV];
                        i32  vivae     = ZEPHYRUM;
                        i32  integrae  = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));

    CREDO_GRADUS ("index");
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(127.9f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(128.0f), I);
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(-0.1f), -I);
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(-128.0f), -I);
    CREDO_AEQUALIS_S32 (terrenum_longinqua_index(-128.1f), -II);

    CREDO_GRADUS ("argumenta prava");
    CREDO_NIHIL (terrenum_longinqua_creare(NIHIL, I, piscina));
    CREDO_NIHIL (terrenum_longinqua_creare(&r, I, NIHIL));
    CREDO_NIHIL (terrenum_longinqua_creare(&r, ZEPHYRUM, piscina));
    CREDO_NIHIL (terrenum_longinqua_creare(&r,
        TERRENUM_LONGINQUA_RADIUS_MAXIMUS + I, piscina));
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(NIHIL, 0.0f, 0.0f),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(NIHIL, locatae,
        XVI), ZEPHYRUM);
    CREDO_FALSUM (terrenum_longinqua_vivit(NIHIL, ZEPHYRUM, ZEPHYRUM));
    memset(&n, 0xff, magnitudo(n));
    terrenum_longinqua_numeri(NIHIL, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    terrenum_longinqua_destruere(NIHIL);
    terrenum_longinqua_opifices_ponere(NIHIL, NIHIL);
    terrenum_longinqua_dimissionem_ponere(NIHIL, _dimissio, &auditor);

    CREDO_GRADUS ("una per vocatum, media primum");
    t = terrenum_longinqua_creare(&r, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_longinqua_dimissionem_ponere(t, _dimissio, &auditor);
    CREDO_FALSUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));
    CREDO_FALSUM (terrenum_longinqua_quadratum_vivum(NIHIL, 10.0f,
        10.0f, quadratum));
    CREDO_FALSUM (terrenum_longinqua_quadratum_vivum(t, 10.0f, 10.0f,
        quadratum));
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t, 10.0f, 10.0f), I);
    /* media sola: anulus primus nondum plenus */
    CREDO_VERUM (terrenum_longinqua_quadratum_vivum(t, 10.0f, 10.0f,
        quadratum));
    CREDO_VERUM (quadratum[ZEPHYRUM] == 0.0f && quadratum[I] == 0.0f);
    CREDO_VERUM (quadratum[II] == LATUS && quadratum[III] == LATUS);
    CREDO_VERUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, I);

    CREDO_GRADUS ("anulus plenus: novem, deinde nulla");
    structae = I;
    per (k = ZEPHYRUM; k < XX; k++)
    {
        structae += terrenum_longinqua_curare(t, 10.0f, 10.0f);
    }
    CREDO_AEQUALIS_I32 (structae, IX);
    CREDO_VERUM (terrenum_longinqua_quadratum_vivum(t, 10.0f, 10.0f,
        quadratum));
    CREDO_VERUM (quadratum[ZEPHYRUM] == -LATUS
        && quadratum[I] == -LATUS);
    CREDO_VERUM (quadratum[II] == 2.0f * LATUS
        && quadratum[III] == 2.0f * LATUS);
    per (d_z = -I; d_z <= I; d_z++)
    {
        per (dx = -I; dx <= I; dx++)
        {
            si (terrenum_longinqua_vivit(t, dx, d_z))
            {
                vivae++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (vivae, IX);
    CREDO_FALSUM (terrenum_longinqua_vivit(t, II, ZEPHYRUM));
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, IX);
    CREDO_AEQUALIS_I32 (n.structae, IX);
    CREDO_AEQUALIS_I32 (n.pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.defectae, ZEPHYRUM);

    CREDO_GRADUS ("locatae: tot quot vivae, capacitas servata");
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, locatae, XVI),
        IX);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        si (   locatae[k].statua && locatae[k].matrices
            && locatae[k].sphaerae
            && locatae[k].statua->partium == I)
        {
            integrae++;
        }
    }
    CREDO_AEQUALIS_I32 (integrae, IX);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, locatae, IV),
        IV);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, NIHIL, IV),
        ZEPHYRUM);
    CREDO_NON_NIHIL (_statua_anguli(locatae, IX, -LATUS, -LATUS));

    CREDO_GRADUS ("motus: ultra radium plus I dimittuntur");
    /* media (3, 0): columnae -1 et 0 absunt IV et III: dimissae;
     * columna 1 abest II: manet. Vocatus unam struit: mediam */
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t,
        10.0f + 3.0f * LATUS, 10.0f), I);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.dimissae, VI);
    CREDO_AEQUALIS_I32 (n.vivae, IV);
    CREDO_AEQUALIS_I32 (auditor.auditae, VI);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    CREDO_VERUM (terrenum_longinqua_vivit(t, III, ZEPHYRUM));
    CREDO_VERUM (terrenum_longinqua_vivit(t, I, -I));
    CREDO_FALSUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));

    CREDO_GRADUS ("destructio: omnes dimissae et auditae");
    terrenum_longinqua_destruere(t);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.dimissae, n.structae);
    CREDO_AEQUALIS_I32 (auditor.auditae, n.structae);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);

    piscina_destruere(piscina);
}


    /* ==================================================
     * COPIA cum ordine operum
     * ================================================== */

interior vacuum
_sectio_opifices (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua opifices",
        (memoriae_index)IV * MXXIV * MXXIV);
              TerrenumRegio r = ambulator_regio(VII,
                  TERRENUM_PLAGA_PINETUM);
          TerrenumLonginqua* t;
          TerrenumLonginqua* sola;
    TerrenumLonginquaNumeri  n;
               StatuaLocata  locatae[XXXII];
            constans Statua* per_opus;
            constans Statua* in_vocatu;
                   Opifices* o;
                 StamenSera* sera    = stamen_sera_creare();
               StamenSignum* signum  = stamen_signum_creare();
                    Auditor  auditor;
                        i32  pendentes_maximae = ZEPHYRUM;
                        i32  numerus;
                        i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (sera != NIHIL);
    CREDO_NECESSE (signum != NIHIL);
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    o = opifices_creare(II, piscina);
    CREDO_NECESSE (o != NIHIL);

    CREDO_GRADUS ("anulus per operarios: numquam plus limite simul");
    t = terrenum_longinqua_creare(&r, II, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_longinqua_dimissionem_ponere(t, _dimissio, &auditor);
    terrenum_longinqua_opifices_ponere(t, o);
    per (k = ZEPHYRUM; k < 20000; k++)
    {
        (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
        terrenum_longinqua_numeri(t, &n);
        si (n.pendentes > pendentes_maximae)
        {
            pendentes_maximae = n.pendentes;
        }
        si (n.vivae == XXV && n.pendentes == ZEPHYRUM)
        {
            frange;
        }
        stamen_sera_claudere(sera);
        (vacuum)stamen_signum_exspectare(signum, sera, II);
        stamen_sera_aperire(sera);
    }
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, XXV);
    CREDO_AEQUALIS_I32 (n.structae, XXV);
    CREDO_AEQUALIS_I32 (n.defectae, ZEPHYRUM);
    CREDO_VERUM (pendentes_maximae >= I);
    CREDO_VERUM (pendentes_maximae <= TERRENUM_LONGINQUA_OPERA);

    CREDO_GRADUS ("per opus et in vocatu: eadem ad octetum");
    numerus = terrenum_longinqua_locatas(t, locatae, XXXII);
    CREDO_AEQUALIS_I32 (numerus, XXV);
    per_opus = _statua_anguli(locatae, numerus, 0.0f, 0.0f);
    CREDO_NECESSE (per_opus != NIHIL);
    sola = terrenum_longinqua_creare(&r, I, piscina);
    CREDO_NECESSE (sola != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(sola, 10.0f, 10.0f),
        I);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(sola, locatae,
        XXXII), I);
    in_vocatu = locatae[ZEPHYRUM].statua;
    CREDO_AEQUALIS_I32 (in_vocatu->verticum, per_opus->verticum);
    CREDO_AEQUALIS_I32 (_nota(in_vocatu), _nota(per_opus));
    terrenum_longinqua_destruere(sola);

    CREDO_GRADUS ("procul: omnes dimissae, opera nova mittuntur");
    (vacuum)terrenum_longinqua_curare(t, 9000.0f, 9000.0f);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.dimissae, XXV);
    CREDO_AEQUALIS_I32 (auditor.auditae, XXV);
    CREDO_AEQUALIS_I32 (n.pendentes, TERRENUM_LONGINQUA_OPERA);

    CREDO_GRADUS ("redit ante messem: opera pendentia abiciuntur");
    (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.pendentes, TERRENUM_LONGINQUA_OPERA);
    CREDO_FALSUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));

    CREDO_GRADUS ("destructio cum operibus pendentibus");
    terrenum_longinqua_destruere(t);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    opifices_destruere(o);
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
    piscina_destruere(piscina);
}


    /* ==================================================
     * FORAMEN: quadratum vivum tesserarum propinquarum
     * ================================================== */

interior vacuum
_sectio_quadratum (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua foramen",
        (memoriae_index)IV * MXXIV * MXXIV);
       TerrenumRegio  r = ambulator_regio(II, TERRENUM_PLAGA_PINETUM);
    TerrenumTesserae* t;
                 f32  x0 = 7.0f;
                 f32  z0 = 7.0f;
                 f32  x1 = 7.0f;
                 f32  z1 = 7.0f;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    t = terrenum_tesserae_creare(&r, II, I, piscina);
    CREDO_NECESSE (t != NIHIL);

    CREDO_GRADUS ("nulla tessera: nullum quadratum, exitus intacti");
    CREDO_FALSUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, 7.0f, 0.0001f);
    CREDO_FALSUM (terrenum_tesserae_quadratum_vivum(NIHIL, 10.0f,
        10.0f, &x0, &z0, &x1, &z1));
    CREDO_FALSUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        NIHIL, &z0, &x1, &z1));

    CREDO_GRADUS ("media sola: tessera una");
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 10.0f, 10.0f, I),
        I);
    CREDO_VERUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z0, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (x1, 32.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z1, 32.0f, 0.0001f);

    CREDO_GRADUS ("novem vivae: quadratum trium");
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 10.0f, 10.0f,
        VIII), VIII);
    CREDO_VERUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, -32.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z0, -32.0f, 0.0001f);
    CREDO_F32_PROXIMUS (x1, 64.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z1, 64.0f, 0.0001f);

    CREDO_GRADUS ("una ex anulo exteriore deest: adhuc trium");
    CREDO_AEQUALIS_I32 (terrenum_tesserae_curare(t, 10.0f, 10.0f,
        XV), XV);
    CREDO_VERUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, -32.0f, 0.0001f);
    CREDO_F32_PROXIMUS (x1, 64.0f, 0.0001f);

    CREDO_GRADUS ("omnes XXV: quadratum quinque");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        (vacuum)terrenum_tesserae_curare(t, 10.0f, 10.0f, IX);
    }
    CREDO_VERUM (terrenum_tesserae_quadratum_vivum(t, 10.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, -64.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z0, -64.0f, 0.0001f);
    CREDO_F32_PROXIMUS (x1, 96.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z1, 96.0f, 0.0001f);

    CREDO_GRADUS ("punctum in tessera vicina: quadratum circa EAM");
    /* media (1, 0): radius II columnam 3 poscit, quae abest */
    CREDO_VERUM (terrenum_tesserae_quadratum_vivum(t, 42.0f, 10.0f,
        &x0, &z0, &x1, &z1));
    CREDO_F32_PROXIMUS (x0, 0.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z0, -32.0f, 0.0001f);
    CREDO_F32_PROXIMUS (x1, 96.0f, 0.0001f);
    CREDO_F32_PROXIMUS (z1, 64.0f, 0.0001f);
    CREDO_FALSUM (terrenum_tesserae_quadratum_vivum(t, 500.0f, 10.0f,
        &x0, &z0, &x1, &z1));

    terrenum_tesserae_destruere(t);
    piscina_destruere(piscina);
}


    /* ==================================================
     * FORMAE POSITAE: copia longinqua formas REGIONIS non gerit;
     * suas per terrenum_longinqua_formas_ponere accipit
     * ================================================== */

interior f32
_tumulus (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 90.0f;
}

/* copiam radii I implere (IX tesserae) et notas omnium miscere */
interior i32
_copiam_implere (
    TerrenumLonginqua* t)
{
               StatuaLocata locatae[IX];
    TerrenumLonginquaNumeri n;
                        i32 mixta = ZEPHYRUM;
                        i32 k;

    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)terrenum_longinqua_curare(t, 64.0f, 64.0f);
        terrenum_longinqua_numeri(t, &n);
        si (n.vivae == IX)
        {
            frange;
        }
    }
    n.vivae = terrenum_longinqua_locatas(t, locatae, IX);
    per (k = ZEPHYRUM; k < n.vivae; k++)
    {
        mixta ^= _nota(locatae[k].statua);
    }
    redde n.vivae == IX ? mixta : ZEPHYRUM;
}

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua formae",
        (memoriae_index)IV * MXXIV * MXXIV);
        TerrenumRegio nuda = ambulator_regio(II,
            TERRENUM_PLAGA_PINETUM);
        TerrenumRegio  formata = nuda;
    TerrenumLonginqua* t;
    TerrenumLonginqua* u;
         StatuaLocata  locata;
                  i32  nota_nudae;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    formata.formae[ZEPHYRUM].altitudo  = _tumulus;
    formata.formae[ZEPHYRUM].x         = 64.0f;
    formata.formae[ZEPHYRUM].z         = 64.0f;
    formata.formae[ZEPHYRUM].radius    = 40.0f;
    formata.formae[ZEPHYRUM].margo     = 10.0f;

    CREDO_GRADUS ("forma terram propinquam mutat");
    CREDO_VERUM (_absolutum(terrenum_altitudo(&formata, 64.0f, 64.0f)
        - terrenum_altitudo(&nuda, 64.0f, 64.0f)) > 1.0f);

    CREDO_GRADUS ("copia longinqua formam non gerit");
    t = terrenum_longinqua_creare(&nuda, I, piscina);
    u = terrenum_longinqua_creare(&formata, I, piscina);
    CREDO_NECESSE (t != NIHIL && u != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t, 64.0f, 64.0f), I);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(u, 64.0f, 64.0f), I);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, &locata, I), I);
    nota_nudae = _nota(locata.statua);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(u, &locata, I), I);
    CREDO_AEQUALIS_I32 (_nota(locata.statua), nota_nudae);
    /* regio vocantis non mutata */
    CREDO_VERUM (formata.formae[ZEPHYRUM].altitudo == _tumulus);

    CREDO_GRADUS ("formas_ponere: tessera tacta sola denuo struitur");
    {
        TerrenumLonginquaNumeri n;
                  TerrenumForma formae[TERRENUM_LONGINQUA_FORMAE + II];
                            i32 nuda_mixta;
                            i32 cum_forma;
                            i32 k;

        nuda_mixta = _copiam_implere(t);
        CREDO_VERUM (nuda_mixta != ZEPHYRUM);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, IX);
        /* forma intra tesseram (0, 0): XIV .. CXIV */
        terrenum_longinqua_formas_ponere(t, formata.formae, I);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, VIII);
        CREDO_FALSUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));
        CREDO_VERUM (terrenum_longinqua_vivit(t, I, ZEPHYRUM));
        CREDO_VERUM (terrenum_longinqua_vivit(t, -I, -I));
        cum_forma = _copiam_implere(t);
        CREDO_VERUM (cum_forma != ZEPHYRUM);
        CREDO_VERUM (cum_forma != nuda_mixta);
        /* tumulus XC altus in statua est */
        {
            StatuaLocata locatae[IX];
                     b32 altus = FALSUM;
                     i32 j;

            n.vivae = terrenum_longinqua_locatas(t, locatae, IX);
            per (k = ZEPHYRUM; k < n.vivae; k++)
            {
                constans Statua* s = locatae[k].statua;

                per (j = ZEPHYRUM; j < s->verticum; j++)
                {
                    si (s->positiones[j * III + I] > 80.0f)
                    {
                        altus = VERUM;
                    }
                }
            }
            CREDO_VERUM (altus);
        }

        CREDO_GRADUS ("eaedem formae iterum: nihil dimittitur");
        terrenum_longinqua_formas_ponere(t, formata.formae, I);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, IX);
        CREDO_AEQUALIS_I32 (_copiam_implere(t), cum_forma);

        CREDO_GRADUS ("forma in margine duas tesseras tangit");
        formae[ZEPHYRUM]  = formata.formae[ZEPHYRUM];
        formae[I]         = formata.formae[ZEPHYRUM];
        /* centrum in tessera (0, -I); margo solus (I, -I) tangit */
        formae[I].x       = 110.0f;
        formae[I].z       = -64.0f;
        formae[I].radius  = 20.0f;
        formae[I].margo   = 5.0f;
        terrenum_longinqua_formas_ponere(t, formae, II);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, VII);
        CREDO_VERUM (terrenum_longinqua_vivit(t, ZEPHYRUM, ZEPHYRUM));
        CREDO_FALSUM (terrenum_longinqua_vivit(t, ZEPHYRUM, -I));
        CREDO_FALSUM (terrenum_longinqua_vivit(t, I, -I));
        CREDO_VERUM (_copiam_implere(t) != cum_forma);

        CREDO_GRADUS ("formae sublatae: terra nuda redit");
        terrenum_longinqua_formas_ponere(t, NIHIL, V);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, VI);
        CREDO_AEQUALIS_I32 (_copiam_implere(t), nuda_mixta);

        CREDO_GRADUS ("nimis multae: supervacuae neglectae; NIHIL");
        per (k = ZEPHYRUM; k < TERRENUM_LONGINQUA_FORMAE + II; k++)
        {
            formae[k]    = formata.formae[ZEPHYRUM];
            /* procul a copia: nulla tessera tangitur */
            formae[k].x  = 5000.0f + (f32)k * 200.0f;
        }
        terrenum_longinqua_formas_ponere(t, formae,
            TERRENUM_LONGINQUA_FORMAE + II);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, IX);
        terrenum_longinqua_formas_ponere(NIHIL, formae, I);
        /* forma sine functione altitudinis nihil tangit */
        formae[ZEPHYRUM]           = formata.formae[ZEPHYRUM];
        formae[ZEPHYRUM].altitudo  = NIHIL;
        terrenum_longinqua_formas_ponere(t, formae, I);
        terrenum_longinqua_numeri(t, &n);
        CREDO_AEQUALIS_I32 (n.vivae, IX);
    }

    terrenum_longinqua_destruere(t);
    terrenum_longinqua_destruere(u);
    piscina_destruere(piscina);
}


    /* ==================================================
     * ARBORES LONGINQUAE: statua
     * ================================================== */

#define MATERIA_ARBORIS  TERRENUM_STATUAE_MATERIA_LONGINQUA

/* tabula probationis: omnia genera, altitudo X, coma II; genus
 * ZEPHYRUM (pinus) conicum */
interior TerrenumArboresLonginquae
_tabula (
    i32 maximae)
{
    TerrenumArboresLonginquae t;
                          i32 g;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.maximae = maximae;
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        t.genera[g].adest               = VERUM;
        t.genera[g].conica              = g == ZEPHYRUM;
        t.genera[g].altitudo[ZEPHYRUM]  = 10.0f;
        t.genera[g].altitudo[I]         = 10.0f;
        t.genera[g].latitudo[ZEPHYRUM]  = 2.0f;
        t.genera[g].latitudo[I]         = 2.0f;
        t.genera[g].color[ZEPHYRUM]     = 0.1f * (f32)(g + I);
        t.genera[g].color[I]            = 0.5f;
        t.genera[g].color[II]           = 0.25f;
    }
    redde t;
}

/* arbores cellarum rerum in quadrato, per genus */
interior i32
_arbores_numerare (
    constans TerrenumRegio* r,
                       f32  x0,
                       f32  z0,
                       i32* genera)
{
    s32 cx_primus   = (s32)floor((f64)(x0 / TERRENUM_CELLA));
    s32 c_z_primus  = (s32)floor((f64)(z0 / TERRENUM_CELLA));
    s32 cellae      = (s32)(LATUS / TERRENUM_CELLA) + II;
    i32 summa       = ZEPHYRUM;
    s32 cx;
    s32 c_z;

    memset(genera, ZEPHYRUM,
        TERRENUM_ARBORES_MAXIMAE * magnitudo(i32));
    per (c_z = c_z_primus; c_z < c_z_primus + cellae; c_z++)
    {
        per (cx = cx_primus; cx < cx_primus + cellae; cx++)
        {
            TerrenumRes res;

            si (   terrenum_res_cellae(r, cx, c_z, &res)
                && res.genus == TERRENUM_RES_ARBOR
                && res.arbor < AMBULATOR_SPECIERUM
                && res.x     >= x0 && res.x < x0 + LATUS
                && res.z     >= z0 && res.z < z0 + LATUS)
            {
                genera[res.arbor]++;
                summa++;
            }
        }
    }
    redde summa;
}

/* pars statuae cuius materia data est, aut NIHIL */
interior constans StatuaPars*
_pars_materiae (
    constans Statua* s,
                s32  materia)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        si (s->partes[k].materia == materia)
        {
            redde &s->partes[k];
        }
    }
    redde NIHIL;
}

/* triangula partis materiae datae; ZEPHYRUM si pars abest */
interior i32
_triangula_materiae (
    constans Statua* s,
                s32  materia)
{
    constans StatuaPars* p = _pars_materiae(s, materia);

    redde p ? p->indicum / III : ZEPHYRUM;
}

interior vacuum
_sectio_arbores (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua arbores",
        (memoriae_index)VIII * MXXIV * MXXIV);
                TerrenumRegio r = ambulator_regio(VII,
                    TERRENUM_PLAGA_PINETUM);
    TerrenumArboresLonginquae  tabula = _tabula(MM);
    TerrenumArboresLonginquae  altera;
                       Statua* nuda;
                       Statua* s;
                       Statua* iterum;
                       Statua* rara;
          constans StatuaPars* p;
                          i32  genera[TERRENUM_ARBORES_MAXIMAE];
                          f32  x0       = 0.0f;
                          f32  z0       = 0.0f;
                          i32  arbores  = ZEPHYRUM;
                          i32  conicae;
                          i32  glebae;
                          i32  pravae          = ZEPHYRUM;
                          i32  deorsum         = ZEPHYRUM;
                          i32  extra           = ZEPHYRUM;
                          i32  pedes           = ZEPHYRUM;
                          i32  altae           = ZEPHYRUM;
                          f32  latissima       = 0.0f;
                          f32  latissima_rara  = 0.0f;
                          s32  tx;
                          s32  t_z;
                          i32  g;
                          i32  k;
                          i32  j;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);

    CREDO_GRADUS ("quadratum cum pinis et arboribus aliis");
    per (t_z = -IV; t_z <= IV && arbores == ZEPHYRUM; t_z++)
    {
        per (tx = -IV; tx <= IV; tx++)
        {
            i32 n = _arbores_numerare(&r, (f32)tx * LATUS,
                (f32)t_z * LATUS, genera);

            si (   n                    >= XL && genera[ZEPHYRUM] >= X
                && n - genera[ZEPHYRUM] >= X)
            {
                x0       = (f32)tx * LATUS;
                z0       = (f32)t_z * LATUS;
                arbores  = n;
                frange;
            }
        }
    }
    CREDO_NECESSE (arbores >= XL);
    (vacuum)_arbores_numerare(&r, x0, z0, genera);
    conicae  = genera[ZEPHYRUM];
    glebae   = arbores - conicae;

    CREDO_GRADUS ("sine tabula aut maximis nullis: ut statua nuda");
    nuda = terrenum_statuam_longinquam_struere(&r, x0, z0, LATUS,
        XVI, LXIV, 1.0f, piscina);
    CREDO_NECESSE (nuda != NIHIL);
    s = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, NIHIL, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->verticum, nuda->verticum);
    CREDO_AEQUALIS_I32 (s->materiarum, MATERIA_ARBORIS);
    CREDO_AEQUALIS_I32 (s->partium, I);
    altera = _tabula(ZEPHYRUM);
    s = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->verticum, nuda->verticum);
    CREDO_AEQUALIS_I32 (s->materiarum, MATERIA_ARBORIS);

    CREDO_GRADUS ("cum tabula: forma una per arborem cellarum");
    s = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &tabula, piscina);
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_I32 (s->materiarum,
        MATERIA_ARBORIS + AMBULATOR_SPECIERUM);
    /* conus IV triangula, gleba XVI */
    CREDO_AEQUALIS_I32 (_triangula_materiae(s, MATERIA_ARBORIS),
        conicae * IV);
    per (g = I; g < AMBULATOR_SPECIERUM; g++)
    {
        CREDO_AEQUALIS_I32 (_triangula_materiae(s,
            (s32)(MATERIA_ARBORIS + g)), genera[g] * XVI);
    }
    CREDO_AEQUALIS_I32 (s->verticum, nuda->verticum
        + conicae * XII + glebae * XLVIII);
    /* solum non mutatum */
    CREDO_OCTETI_AEQUALES (s->positiones, nuda->positiones,
        (memoriae_index)nuda->verticum * III * magnitudo(f32));

    CREDO_GRADUS ("materiae: longinquae, unilaterales, colore tabulae");
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        constans StatuaMateria* m
            = &s->materiae[MATERIA_ARBORIS + g];

        si (   !m->longinqua || m->bilateralis || m->textura >= ZEPHYRUM
            || m->nivalis || m->limen_alpha >= 0.0f
            || _absolutum(m->color[ZEPHYRUM] - 0.1f * (f32)(g + I))
                > 1.0e-6f
            || _absolutum(m->color[I] - 0.5f) > 1.0e-6f
            || _absolutum(m->color[II] - 0.25f) > 1.0e-6f
            || _absolutum(m->color[III] - 1.0f) > 1.0e-6f)
        {
            pravae++;
        }
    }
    CREDO_AEQUALIS_I32 (pravae, ZEPHYRUM);

    CREDO_GRADUS ("normales sursum inclinatae, formae prope quadratum");
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        p = _pars_materiae(s, (s32)(MATERIA_ARBORIS + g));
        si (!p)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < p->indicum; k++)
        {
            memoriae_index v
                = (memoriae_index)s->indices[p->index_primus + k];
                       f32 x = s->positiones[v * III];
                       f32 z = s->positiones[v * III + II];

            si (!(s->normales[v * III + I] > 0.2f))
            {
                deorsum++;
            }
            /* coma marginem radio suo excedere potest (II * 1.12) */
            si (   x < x0 - 2.3f || x > x0 + LATUS + 2.3f
                || z < z0 - 2.3f || z > z0 + LATUS + 2.3f)
            {
                extra++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (deorsum, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);

    CREDO_GRADUS ("conus: pes in solo demisso, altitudo tabulae");
    p = _pars_materiae(s, (s32)MATERIA_ARBORIS);
    CREDO_NECESSE (p != NIHIL);
    per (k = ZEPHYRUM; k + XII <= p->indicum; k += XII)
    {
        f32 summum      = -1.0e30f;
        f32 imum        = 1.0e30f;
        f32 apex_x      = 0.0f;
        f32 apex_z      = 0.0f;
        f32 latus_coni  = 0.0f;
        f32 altitudo;
        f32 solum;

        per (j = ZEPHYRUM; j < XII; j++)
        {
            memoriae_index v = (memoriae_index)s->indices[
                p->index_primus + k + j];
                       f32 y = s->positiones[v * III + I];

            si (y > summum)
            {
                summum = y;
                apex_x = s->positiones[v * III];
                apex_z = s->positiones[v * III + II];
            }
            imum = y < imum ? y : imum;
        }
        per (j = ZEPHYRUM; j < XII; j++)
        {
            memoriae_index v = (memoriae_index)s->indices[
                p->index_primus + k + j];
                       f32 d = _absolutum(s->positiones[v * III]
                           - apex_x);

            latus_coni = d > latus_coni ? d : latus_coni;
        }
        latissima = latus_coni > latissima ? latus_coni : latissima;
        /* pes coni decima pars altitudinis supra solum */
        altitudo  = (summum - imum) / 0.9f;
        solum     = terrenum_altitudo(&r, apex_x, apex_z) - 1.0f;
        si (_absolutum(imum - (solum + 0.1f * altitudo)) < 0.02f)
        {
            pedes++;
        }
        /* altitudo X per scalam 0.88 .. 1.12 */
        si (altitudo > 8.79f && altitudo < 11.21f)
        {
            altae++;
        }
    }
    CREDO_AEQUALIS_I32 (pedes, conicae);
    CREDO_AEQUALIS_I32 (altae, conicae);
    /* radius II per scalam, sine amplificatione */
    CREDO_VERUM (latissima > 1.2f && latissima < 2.25f);

    CREDO_GRADUS ("bis structa: eadem ad octetum");
    iterum = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &tabula, piscina);
    CREDO_NECESSE (iterum != NIHIL);
    CREDO_AEQUALIS_I32 (iterum->verticum, s->verticum);
    CREDO_AEQUALIS_I32 (_nota(iterum), _nota(s));

    CREDO_GRADUS ("genus absens: sine parte, cetera manent");
    altera                         = tabula;
    altera.genera[ZEPHYRUM].adest  = FALSUM;
    iterum = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (iterum != NIHIL);
    CREDO_NIHIL (_pars_materiae(iterum, (s32)MATERIA_ARBORIS));
    CREDO_AEQUALIS_I32 (iterum->verticum, nuda->verticum
        + glebae * XLVIII);
    CREDO_AEQUALIS_I32 (iterum->materiarum,
        MATERIA_ARBORIS + AMBULATOR_SPECIERUM);

    CREDO_GRADUS ("nuda et nivalis: in materia");
    altera                     = tabula;
    altera.genera[I].nuda      = VERUM;
    altera.genera[II].nivalis  = VERUM;
    iterum = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (iterum != NIHIL);
    CREDO_VERUM (iterum->materiae[MATERIA_ARBORIS + I].color[III]
        == 0.0f);
    CREDO_VERUM (iterum->materiae[MATERIA_ARBORIS + I].limen_alpha
        > 0.0f);
    CREDO_VERUM (iterum->materiae[MATERIA_ARBORIS + II].nivalis);
    CREDO_FALSUM (iterum->materiae[MATERIA_ARBORIS + I].nivalis);
    CREDO_AEQUALIS_I32 (iterum->verticum, s->verticum);

    CREDO_GRADUS ("aetas: arbor vetus altior");
    altera                               = tabula;
    altera.genera[ZEPHYRUM].altitudo[I]  = 30.0f;
    iterum = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (iterum != NIHIL);
    CREDO_INAEQUALITAS_I32 (_nota(iterum), _nota(s));

    CREDO_GRADUS ("maximae paucae: rariores, comae latiores");
    altera = _tabula(X);
    rara = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (rara != NIHIL);
    k = ZEPHYRUM;
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        k += _triangula_materiae(rara, (s32)(MATERIA_ARBORIS + g))
            / (g == ZEPHYRUM ? IV : XVI);
    }
    CREDO_VERUM (k >= V);
    CREDO_VERUM (k <= X);
    /* servatae per quadratum sparsae, non ordines primi cellarum */
    {
        f32 z_minimum = 1.0e30f;
        f32 z_maximum = -1.0e30f;

        per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
        {
            p = _pars_materiae(rara, (s32)(MATERIA_ARBORIS + g));
            per (j = ZEPHYRUM; p && j < p->indicum; j++)
            {
                f32 z = rara->positiones[(memoriae_index)
                    rara->indices[p->index_primus + j] * III + II];

                z_minimum = z < z_minimum ? z : z_minimum;
                z_maximum = z > z_maximum ? z : z_maximum;
            }
        }
        CREDO_VERUM (z_maximum - z_minimum > LATUS * 0.4f);
    }
    /* amplificatio ad summum II: radius coni (ab apice) ultra III;
     * sine ea summum 2.24. Omnia genera conica: XII vertices per
     * arborem */
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        altera.genera[g].conica = VERUM;
    }
    rara = terrenum_statuam_longinquam_arboream_struere(&r, x0, z0,
        LATUS, XVI, LXIV, 1.0f, &altera, piscina);
    CREDO_NECESSE (rara != NIHIL);
    latissima_rara = 1.0e30f;
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        p = _pars_materiae(rara, (s32)(MATERIA_ARBORIS + g));
        per (k = ZEPHYRUM; p && k + XII <= p->indicum; k += XII)
        {
            f32 summum = -1.0e30f;
            f32 apex_x = 0.0f;
            f32 radius = 0.0f;

            per (j = ZEPHYRUM; j < XII; j++)
            {
                memoriae_index v = (memoriae_index)rara->indices[
                    p->index_primus + k + j];

                si (rara->positiones[v * III + I] > summum)
                {
                    summum = rara->positiones[v * III + I];
                    apex_x = rara->positiones[v * III];
                }
            }
            per (j = ZEPHYRUM; j < XII; j++)
            {
                memoriae_index v = (memoriae_index)rara->indices[
                    p->index_primus + k + j];
                           f32 d = _absolutum(
                               rara->positiones[v * III] - apex_x);

                radius = d > radius ? d : radius;
            }
            /* minima inter arbores: quaeque amplificata */
            latissima_rara = radius < latissima_rara
                ? radius : latissima_rara;
        }
    }
    /* radius per x solum: angulus quadrati cinguli quilibet, ergo
     * saltem radius per radicem dimidii: 3.52 * 0.707 */
    CREDO_VERUM (latissima_rara > 2.3f);
    CREDO_VERUM (latissima_rara < 4.6f);

    piscina_destruere(piscina);
}


    /* ==================================================
     * ARBORES LONGINQUAE: copia
     * ================================================== */

/* VERUM si materiae arboreae statuae colorem tabulae gerunt */
interior b32
_tincta (
                       constans Statua* s,
    constans TerrenumArboresLonginquae* t)
{
    i32 g;

    si (s->materiarum < MATERIA_ARBORIS + AMBULATOR_SPECIERUM)
    {
        redde FALSUM;
    }
    per (g = ZEPHYRUM; g < AMBULATOR_SPECIERUM; g++)
    {
        constans StatuaMateria* m
            = &s->materiae[MATERIA_ARBORIS + g];

        si (   m->color[ZEPHYRUM]      != t->genera[g].color[ZEPHYRUM]
            || m->color[I]             != t->genera[g].color[I]
            || m->color[II]            != t->genera[g].color[II]
            || !m->nivalis             != !t->genera[g].nivalis
            || (m->color[III] == 0.0f) != !!t->genera[g].nuda)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sectio_arbores_copiae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua silva",
        (memoriae_index)VIII * MXXIV * MXXIV);
                TerrenumRegio r = ambulator_regio(VII,
                    TERRENUM_PLAGA_PINETUM);
    TerrenumArboresLonginquae  tabula = _tabula(MM);
    TerrenumArboresLonginquae  hiems;
    TerrenumArboresLonginquae  altera;
            TerrenumLonginqua* t;
      TerrenumLonginquaNumeri  n;
                 StatuaLocata  locatae[XVI];
              constans Statua* priores[XVI];
                     Opifices* o;
                   StamenSera* sera    = stamen_sera_creare();
                 StamenSignum* signum  = stamen_signum_creare();
                      Auditor  auditor;
                          i32  arboreae  = ZEPHYRUM;
                          i32  tinctae   = ZEPHYRUM;
                          i32  eaedem    = ZEPHYRUM;
                          i32  numerus;
                          i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (sera != NIHIL);
    CREDO_NECESSE (signum != NIHIL);
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));

    CREDO_GRADUS ("NIHIL: nihil fit");
    terrenum_longinqua_arbores_ponere(NIHIL, &tabula);

    CREDO_GRADUS ("tabula ante curare: tesserae arboreae");
    t = terrenum_longinqua_creare(&r, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_longinqua_dimissionem_ponere(t, _dimissio, &auditor);
    terrenum_longinqua_arbores_ponere(t, &tabula);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    }
    numerus = terrenum_longinqua_locatas(t, locatae, XVI);
    CREDO_AEQUALIS_I32 (numerus, IX);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        priores[k] = locatae[k].statua;
        si (locatae[k].statua->partium > I)
        {
            arboreae++;
        }
        si (_tincta(locatae[k].statua, &tabula))
        {
            tinctae++;
        }
    }
    CREDO_VERUM (arboreae >= I);
    CREDO_AEQUALIS_I32 (tinctae, IX);

    CREDO_GRADUS ("colores soli mutati: nihil restruitur, materiae"
        " mutantur");
    hiems                                   = tabula;
    hiems.genera[ZEPHYRUM].color[ZEPHYRUM]  = 0.9f;
    hiems.genera[ZEPHYRUM].nivalis          = VERUM;
    hiems.genera[I].nuda                    = VERUM;
    hiems.genera[II].color[II]              = 0.7f;
    terrenum_longinqua_arbores_ponere(t, &hiems);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, IX);
    CREDO_AEQUALIS_I32 (n.structae, IX);
    CREDO_AEQUALIS_I32 (auditor.auditae, ZEPHYRUM);
    numerus = terrenum_longinqua_locatas(t, locatae, XVI);
    tinctae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (locatae[k].statua == priores[k])
        {
            eaedem++;
        }
        si (_tincta(locatae[k].statua, &hiems))
        {
            tinctae++;
        }
    }
    CREDO_AEQUALIS_I32 (eaedem, IX);
    CREDO_AEQUALIS_I32 (tinctae, IX);
    CREDO_VERUM (locatae[ZEPHYRUM].statua->materiae[
        MATERIA_ARBORIS + I].limen_alpha > 0.0f);
    CREDO_VERUM (locatae[ZEPHYRUM].statua->materiae[
        MATERIA_ARBORIS].limen_alpha < 0.0f);

    CREDO_GRADUS ("eadem tabula iterum: nihil mutatur");
    terrenum_longinqua_arbores_ponere(t, &hiems);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, IX);
    CREDO_AEQUALIS_I32 (auditor.auditae, ZEPHYRUM);

    CREDO_GRADUS ("mensura mutata: omnes dimissae, deinde restructae");
    altera                         = hiems;
    altera.genera[II].altitudo[I]  = 14.0f;
    terrenum_longinqua_arbores_ponere(t, &altera);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (auditor.auditae, IX);
    CREDO_AEQUALIS_I32 (auditor.sine_statua, ZEPHYRUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    }
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, IX);
    CREDO_AEQUALIS_I32 (n.structae, XVIII);

    CREDO_GRADUS ("forma conica, genus absens, maximae: mensurae sunt");
    altera.genera[I].conica = VERUM;
    terrenum_longinqua_arbores_ponere(t, &altera);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    altera.genera[III].adest = FALSUM;
    terrenum_longinqua_arbores_ponere(t, &altera);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    altera.maximae = C;
    terrenum_longinqua_arbores_ponere(t, &altera);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);

    CREDO_GRADUS ("tabula NIHIL: tesserae sine arboribus");
    (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    terrenum_longinqua_arbores_ponere(t, NIHIL);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t, 10.0f, 10.0f), I);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, locatae, XVI),
        I);
    CREDO_AEQUALIS_I32 (locatae[ZEPHYRUM].statua->partium, I);
    CREDO_AEQUALIS_I32 (locatae[ZEPHYRUM].statua->materiarum,
        MATERIA_ARBORIS);
    /* NIHIL iterum: tabula vacua eadem, nihil dimittitur */
    terrenum_longinqua_arbores_ponere(t, NIHIL);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.vivae, I);
    terrenum_longinqua_destruere(t);

    CREDO_GRADUS ("color dum opus pendet mutatus: recepta colorem"
        " novum gerit");
    o = opifices_creare(II, piscina);
    CREDO_NECESSE (o != NIHIL);
    t = terrenum_longinqua_creare(&r, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    terrenum_longinqua_opifices_ponere(t, o);
    terrenum_longinqua_arbores_ponere(t, &tabula);
    (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.pendentes, TERRENUM_LONGINQUA_OPERA);
    terrenum_longinqua_arbores_ponere(t, &hiems);
    terrenum_longinqua_numeri(t, &n);
    /* colores soli: opera pendentia manent */
    CREDO_AEQUALIS_I32 (n.pendentes + n.vivae,
        TERRENUM_LONGINQUA_OPERA);
    per (k = ZEPHYRUM; k < 20000; k++)
    {
        (vacuum)terrenum_longinqua_curare(t, 10.0f, 10.0f);
        terrenum_longinqua_numeri(t, &n);
        si (n.vivae == IX && n.pendentes == ZEPHYRUM)
        {
            frange;
        }
        stamen_sera_claudere(sera);
        (vacuum)stamen_signum_exspectare(signum, sera, II);
        stamen_sera_aperire(sera);
    }
    numerus = terrenum_longinqua_locatas(t, locatae, XVI);
    CREDO_AEQUALIS_I32 (numerus, IX);
    tinctae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (_tincta(locatae[k].statua, &hiems))
        {
            tinctae++;
        }
    }
    CREDO_AEQUALIS_I32 (tinctae, IX);

    CREDO_GRADUS ("mensura dum opera pendent mutata: opera abiecta");
    (vacuum)terrenum_longinqua_curare(t, 9000.0f, 9000.0f);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.pendentes, TERRENUM_LONGINQUA_OPERA);
    terrenum_longinqua_arbores_ponere(t, &altera);
    terrenum_longinqua_numeri(t, &n);
    CREDO_AEQUALIS_I32 (n.pendentes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (n.vivae, ZEPHYRUM);

    terrenum_longinqua_destruere(t);
    opifices_destruere(o);
    stamen_signum_destruere(signum);
    stamen_sera_destruere(sera);
    piscina_destruere(piscina);
}


    /* ==================================================
     * FORAMEN LENE
     * ================================================== */

/* HORIZON: copia cum mensura lata; materiae horizontis, silva in
 * textura obscurata */
interior vacuum
_sectio_horizon (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua horizon",
        (memoriae_index)IV * MXXIV * MXXIV);
               TerrenumRegio r = ambulator_regio(II,
                   TERRENUM_PLAGA_PINETUM);
    TerrenumLonginquaMensura  m;
           TerrenumLonginqua* t;
           TerrenumLonginqua* ordinaria;
                StatuaLocata  locatae[XVI];
                         i32  k;
                         i32  horizontis  = ZEPHYRUM;
                         i32  longinquae  = ZEPHYRUM;
                         f32  x_minimum   = 1.0e9f;
                         f32  x_maximum   = -1.0e9f;
                         f32  obscura     = 0.0f;
                         f32  clara       = 0.0f;
                         s32  obscurae    = ZEPHYRUM;
                         s32  clarae      = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.latus       = 1024.0f;
    m.facies      = XVI;
    m.pixela      = XXXII;
    m.demissio    = 4.0f;
    m.horizontis  = VERUM;

    CREDO_GRADUS ("mensura prava reicitur");
    CREDO_NIHIL (terrenum_longinqua_creare_mensura(&r, I, piscina,
        NIHIL));
    m.latus = 0.0f;
    CREDO_NIHIL (terrenum_longinqua_creare_mensura(&r, I, piscina, &m));
    m.latus   = 1024.0f;
    m.facies  = ZEPHYRUM;
    CREDO_NIHIL (terrenum_longinqua_creare_mensura(&r, I, piscina, &m));
    m.facies = XVI;
    m.pixela = ZEPHYRUM;
    CREDO_NIHIL (terrenum_longinqua_creare_mensura(&r, I, piscina, &m));
    m.pixela = XXXII;
    CREDO_VERUM (terrenum_longinqua_latus(NIHIL) == 0.0f);

    CREDO_GRADUS ("tessera horizontis: latus datum, circa punctum,"
        " materiae horizontis non longinquae");
    t = terrenum_longinqua_creare_mensura(&r, I, piscina, &m);
    CREDO_NECESSE (t != NIHIL);
    CREDO_VERUM (terrenum_longinqua_latus(t) == 1024.0f);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t, 1500.0f, -200.0f),
        I);
    CREDO_VERUM (terrenum_longinqua_vivit(t, I, -I));
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(t, locatae, XVI), I);
    {
        constans Statua* s = locatae[ZEPHYRUM].statua;
         constans Imago* imago;

        CREDO_NECESSE (s != NIHIL && s->texturarum > ZEPHYRUM);
        per (k = ZEPHYRUM; k < s->materiarum; k++)
        {
            horizontis += s->materiae[k].horizontis ? I : ZEPHYRUM;
            longinquae += s->materiae[k].longinqua ? I : ZEPHYRUM;
        }
        per (k = ZEPHYRUM; k < s->verticum; k++)
        {
            f32 x = s->positiones[k * III];

            x_minimum = x < x_minimum ? x : x_minimum;
            x_maximum = x > x_maximum ? x : x_maximum;
        }
        CREDO_AEQUALIS_I32 (horizontis, s->materiarum);
        CREDO_AEQUALIS_I32 (longinquae, ZEPHYRUM);
        CREDO_VERUM (x_minimum >= 1023.0f && x_minimum <= 1025.0f);
        CREDO_VERUM (x_maximum >= 2047.0f && x_maximum <= 2049.0f);

        CREDO_GRADUS ("silva in textura: texela in silva densa"
            " obscuriora quam extra silvam");
        imago = &s->texturae[ZEPHYRUM];
        per (k = ZEPHYRUM; k < imago->latitudo * imago->altitudo; k++)
        {
            f32 x = 1024.0f + ((f32)(k % imago->latitudo) + 0.5f)
                * 1024.0f / (f32)imago->latitudo;
            f32 z = -1024.0f + ((f32)(k / imago->latitudo) + 0.5f)
                * 1024.0f / (f32)imago->altitudo;
            f32 d = terrenum_silva(&r, x, z);
            f32 v = (f32)imago->pixela[k * IV]
                + (f32)imago->pixela[k * IV + I]
                + (f32)imago->pixela[k * IV + II];

            si (d > 0.5f)
            {
                obscura += v;
                obscurae++;
            }
            alioquin si (d <= 0.0f)
            {
                clara += v;
                clarae++;
            }
        }
        CREDO_MAIOR_S32 (obscurae, X);
        CREDO_MAIOR_S32 (clarae, X);
        CREDO_VERUM (obscura / (f32)obscurae
            < 0.75f * clara / (f32)clarae);
    }
    terrenum_longinqua_destruere(t);

    CREDO_GRADUS ("copia ordinaria: materiae longinquae manent");
    ordinaria = terrenum_longinqua_creare(&r, I, piscina);
    CREDO_NECESSE (ordinaria != NIHIL);
    CREDO_VERUM (terrenum_longinqua_latus(ordinaria)
        == TERRENUM_LONGINQUA_LATUS);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(ordinaria, 10.0f,
        10.0f), I);
    CREDO_AEQUALIS_I32 (terrenum_longinqua_locatas(ordinaria, locatae,
        XVI), I);
    CREDO_VERUM (
        locatae[ZEPHYRUM].statua->materiae[ZEPHYRUM].longinqua);
    CREDO_FALSUM (
        locatae[ZEPHYRUM].statua->materiae[ZEPHYRUM].horizontis);
    terrenum_longinqua_destruere(ordinaria);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_foramen_lene (
    CredoContextus* c)
{
    f32 f[IV];
    f32 meta[IV];
    f32 vacuum_foramen[IV];
    i32 k;

    (vacuum)c;
    memset(vacuum_foramen, ZEPHYRUM, magnitudo(vacuum_foramen));
    meta[ZEPHYRUM]  = -100.0f;
    meta[I]         = -50.0f;
    meta[II]        = 100.0f;
    meta[III]       = 150.0f;

    CREDO_GRADUS ("NIHIL: nihil fit");
    terrenum_longinqua_foramen_lenire(NIHIL, meta, 1.0f, 1.0f);
    memcpy(f, meta, magnitudo(f));
    terrenum_longinqua_foramen_lenire(f, NIHIL, 1.0f, 1.0f);
    CREDO_OCTETI_AEQUALES (f, meta, magnitudo(f));

    CREDO_GRADUS ("foramen vacuum: statim meta");
    memset(f, ZEPHYRUM, magnitudo(f));
    terrenum_longinqua_foramen_lenire(f, meta, 1.0f, 1.0f);
    CREDO_OCTETI_AEQUALES (f, meta, magnitudo(f));

    CREDO_GRADUS ("meta vacua: statim vacuum");
    terrenum_longinqua_foramen_lenire(f, vacuum_foramen, 1.0f, 1.0f);
    CREDO_OCTETI_AEQUALES (f, vacuum_foramen, magnitudo(f));

    CREDO_GRADUS ("meta crescit: latera passu eunt, non ultra metam");
    f[ZEPHYRUM]  = -68.0f;
    f[I]         = -18.0f;
    f[II]        = 68.0f;
    f[III]       = 118.0f;
    terrenum_longinqua_foramen_lenire(f, meta, 10.0f, 24.0f);
    CREDO_VERUM (f[ZEPHYRUM] == -78.0f);
    CREDO_VERUM (f[I] == -28.0f);
    CREDO_VERUM (f[II] == 78.0f);
    CREDO_VERUM (f[III] == 128.0f);
    per (k = ZEPHYRUM; k < X; k++)
    {
        terrenum_longinqua_foramen_lenire(f, meta, 10.0f, 24.0f);
    }
    CREDO_OCTETI_AEQUALES (f, meta, magnitudo(f));

    CREDO_GRADUS ("meta movetur: latus extra metam lente redit");
    /* meta XXXII in x mota: latus minimum XXXII extra, sed extra
     * XXIV tantum licet: saltat ad metam - XXIV, deinde passibus */
    meta[ZEPHYRUM]  = -68.0f;
    meta[II]        = 132.0f;
    terrenum_longinqua_foramen_lenire(f, meta, 2.0f, 24.0f);
    CREDO_VERUM (f[ZEPHYRUM] == -92.0f);
    CREDO_VERUM (f[II] == 102.0f);
    CREDO_VERUM (f[I] == -50.0f);
    CREDO_VERUM (f[III] == 150.0f);
    terrenum_longinqua_foramen_lenire(f, meta, 2.0f, 24.0f);
    CREDO_VERUM (f[ZEPHYRUM] == -90.0f);
    CREDO_VERUM (f[II] == 104.0f);

    CREDO_GRADUS ("latus maximum extra metam item coercetur");
    meta[III] = 100.0f;
    terrenum_longinqua_foramen_lenire(f, meta, 2.0f, 24.0f);
    CREDO_VERUM (f[III] == 124.0f);

    CREDO_GRADUS ("passus et extra negativi: ut nulli");
    memcpy(f, meta, magnitudo(f));
    f[ZEPHYRUM] = -60.0f;
    terrenum_longinqua_foramen_lenire(f, meta, -5.0f, -5.0f);
    CREDO_VERUM (f[ZEPHYRUM] == -60.0f);
    f[ZEPHYRUM] = -70.0f;
    terrenum_longinqua_foramen_lenire(f, meta, 0.0f, -5.0f);
    CREDO_VERUM (f[ZEPHYRUM] == -68.0f);

    CREDO_GRADUS ("meta procul: foramen inversum fieret, statim meta");
    meta[ZEPHYRUM]  = 1000.0f;
    meta[II]        = 1200.0f;
    terrenum_longinqua_foramen_lenire(f, meta, 2.0f, 24.0f);
    CREDO_OCTETI_AEQUALES (f, meta, magnitudo(f));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "statuam", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copiam", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opifices", _sectio_opifices, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quadratum", _sectio_quadratum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formas", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arbores", _sectio_arbores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "silvam", _sectio_arbores_copiae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "horizontem", _sectio_horizon, NIHIL, NIHIL, NIHIL, NIHIL },
    { "foramen", _sectio_foramen_lene, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_longinqua", SECTIONES);
}
