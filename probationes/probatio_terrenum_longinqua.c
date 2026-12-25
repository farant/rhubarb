/* probatio_terrenum_longinqua.c - Probationes terrae longinquae
 * (terrenum_longinqua.h, terrenum_statuam_longinquam_struere,
 * terrenum_tesserae_quadratum_vivum): statua lata, copia tesserarum
 * latarum cum et sine ordine operum, foramen tesserarum propinquarum.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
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
              TerrenumRegio r = terrenum_regio(II,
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
              TerrenumRegio r = terrenum_regio(II,
                  TERRENUM_PLAGA_PINETUM);
          TerrenumLonginqua* t;
    TerrenumLonginquaNumeri  n;
               StatuaLocata  locatae[XVI];
                    Auditor  auditor;
                        i32  k;
                        i32  structae;
                        s32  dx;
                        s32  d_z;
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
    CREDO_AEQUALIS_I32 (terrenum_longinqua_curare(t, 10.0f, 10.0f), I);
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
              TerrenumRegio r = terrenum_regio(VII,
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
       TerrenumRegio  r = terrenum_regio(II, TERRENUM_PLAGA_PINETUM);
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
     * FORMAE POSITAE: copia longinqua eas NON gerit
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

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("longinqua formae",
        (memoriae_index)IV * MXXIV * MXXIV);
        TerrenumRegio nuda = terrenum_regio(II,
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

    terrenum_longinqua_destruere(t);
    terrenum_longinqua_destruere(u);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "statuam", _sectio_statua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copiam", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opifices", _sectio_opifices, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quadratum", _sectio_quadratum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "formas", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_longinqua", SECTIONES);
}
