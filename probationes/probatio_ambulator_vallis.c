/* probatio_ambulator_vallis.c - moles vallis graniti: exitus idem in
 * filis et sine filis; corpus tholum ascendit, in lacum intrat et
 * exit, per vallem inter moles transit. */

#include "latina.h"
#include "ambulator_vallis.h"
#include "credo.h"
#include "mundus.h"
#include "mundus_solum.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_tesserae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
    f32 summum;       /* pedes altissimi */
    f32 imum;
    f32 longissime;   /* a loco initii */
    f32 finis;
    b32 natavit;
    f32 saltus_maximus;  /* altitudo uno gradu mutata */
} Iter;

interior i64
_friatio (
    constans vacuum* datum,
     memoriae_index  octeti,
                i64  f)
{
    constans insignatus character* p =
        (constans insignatus character*)datum;
    memoriae_index k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        f = (f ^ (i64)p[k]) * (i64)1099511UL;
    }
    redde f;
}

interior i64
_vallis_friatio (
    constans AmbulatorVallis* v)
{
    i64 f = (i64)1469598103UL;
    i32 k;

    per (k = ZEPHYRUM; k < v->posita; k++)
    {
        constans Statua* s = v->opera[k].pictura;

        f = _friatio(&v->opera[k].locatio,
            magnitudo(StereometriaMatrix),
            f);
        f = _friatio(s->positiones, s->verticum * III * magnitudo(f32),
            f);
        f = _friatio(s->indices, s->indicum * magnitudo(i32), f);
    }
    redde f;
}

/* ab (x, z) versus (ad_x, ad_z) per 'secundas' ire */
interior b32
_ire (
    TerrenumTesserae* t,
                 f32  x,
                 f32  z,
                 f32  ad_x,
                 f32  ad_z,
                 f32  secundae,
                 b32  redire,     /* dimidio temporis: retro */
                Iter* iter)
{
    MundusCorpus c;
          Mundus m;
             i32 k;
             i32 gradus = (i32)(secundae * 60.0f);

    memset(iter, ZEPHYRUM, magnitudo(*iter));
    memset(&m, ZEPHYRUM, magnitudo(m));
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.radius = MUNDUS_CORPORIS_RADIUS;
    per (k = ZEPHYRUM; k < XXXII && !terrenum_tesserae_solum(t); k++)
    {
        (vacuum)terrenum_tesserae_curare(t, x, z, IX);
    }
    (vacuum)terrenum_tesserae_curare(t, x, z, IX);
    m.solum     = terrenum_tesserae_solum(t);
    m.corpora   = &c;
    m.corporum  = I;
    si (!m.solum || !mundus_corpus_ponere(&m, &c, x, z))
    {
        redde FALSUM;
    }
    iter->summum = iter->imum = c.y;
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        f32 y = c.y;
        f32 u;
        f32 w;

        c.intendit      = VERUM;
        c.currere_vult  = VERUM;
        c.intentum_x    = ad_x - c.x;
        c.intentum_z    = ad_z - c.z;
        si (redire && k > gradus / II)
        {
            c.intentum_x = x - c.x;
            c.intentum_z = z - c.z;
        }
        si (c.intentum_x * c.intentum_x + c.intentum_z * c.intentum_z
            < 1.0f)
        {
            frange;
        }
        si (k % XV == ZEPHYRUM)
        {
            (vacuum)terrenum_tesserae_curare(t, c.x, c.z, IX);
            m.solum = terrenum_tesserae_solum(t);
        }
        mundus_gradi(&m, 1.0f / 60.0f);
        u                 = c.x - x;
        w                 = c.z - z;
        u                 = (f32)sqrt((f64)(u * u + w * w));
        iter->longissime  = u > iter->longissime ? u : iter->longissime;
        iter->summum      = c.y > iter->summum ? c.y : iter->summum;
        iter->imum        = c.y < iter->imum ? c.y : iter->imum;
        iter->natavit    = iter->natavit || mundus_solum_aqua(m.solum,
            c.x, c.z, NIHIL, NIHIL);
        y = (f32)fabs((f64)(c.y - y));
        iter->saltus_maximus = y > iter->saltus_maximus ? y
            : iter->saltus_maximus;
    }
    iter->finis = c.y;
    printf("    (%.0f,%.0f)->(%.0f,%.0f): %.1f s, y %.1f..%.1f, "
        "longe %.1f, finis %.1f %.1f %.1f, gradus max %.2f%s\n",
        (duplex)x, (duplex)z, (duplex)ad_x, (duplex)ad_z,
        (duplex)k / 60.0, (duplex)iter->imum, (duplex)iter->summum,
        (duplex)iter->longissime, (duplex)c.x, (duplex)c.y,
        (duplex)c.z, (duplex)iter->saltus_maximus,
        iter->natavit ? ", natavit" : "");
    redde VERUM;
}

interior vacuum
_sectio_vallis (
    CredoContextus* c)
{
                 Piscina* piscina = piscina_generare_dynamicum(
                     "probatio_ambulator_vallis",
                     (memoriae_index)M * M);
           TerrenumRegio regio = terrenum_regio(VII,
               TERRENUM_PLAGA_PINETUM);
    TerrenumGranitiLocus  locus;
    TerrenumGranitiLocus  altera;
         AmbulatorVallis* v;
         AmbulatorVallis* w;
        TerrenumTesserae* t;
                     i64  friatio;
                    Iter  iter;

    (vacuum)c;
    CREDO_VERUM (ambulator_vallem_gignere(NIHIL, 0, piscina, NIHIL,
        NIHIL) == NIHIL);
    ambulator_vallem_destruere(NIHIL);
    CREDO_NECESSE (terrenum_graniti_locum_ponere(&regio, &locus));
    altera = locus;
    w = ambulator_vallem_gignere(&altera, 0, piscina, NIHIL, NIHIL);
    CREDO_NECESSE (w != NIHIL);
    friatio = _vallis_friatio(w);
    ambulator_vallem_destruere(w);
    CREDO_AEQUALIS_I32 (w->posita, ZEPHYRUM);
    v = ambulator_vallem_gignere(&locus, III, piscina, NIHIL, NIHIL);
    CREDO_NECESSE (v != NIHIL);
    CREDO_AEQUALIS_I32 (v->posita, TERRENUM_GRANITI_MOLES);
    CREDO_VERUM (locus.lacus_radius > 5.0f);
    CREDO_GRADUS("in filis et sine filis: octeti idem");
    CREDO_VERUM (_vallis_friatio(v) == friatio);
    CREDO_VERUM (locus.lacus_libra == altera.lacus_libra);

    t = terrenum_tesserae_creare(&regio, I, I, piscina);
    CREDO_NECESSE (t != NIHIL);
    CREDO_AEQUALIS_I32 (terrenum_tesserae_opera_ponere(t, v->opera,
        v->posita), TERRENUM_GRANITI_MOLES);

    CREDO_GRADUS("tholus ascenditur");
    CREDO_NECESSE (_ire(t, -125.0f, 30.0f, -215.0f, -30.0f, 30.0f,
        FALSUM,
        &iter));
    CREDO_VERUM (iter.summum > locus.humus + 85.0f);
    CREDO_VERUM (iter.longissime > 105.0f);
    CREDO_GRADUS("de tholo descenditur, sine casu");
    CREDO_NECESSE (_ire(t, -215.0f, -30.0f, -80.0f, 60.0f, 30.0f,
        FALSUM,
        &iter));
    CREDO_VERUM (iter.summum > locus.humus + 85.0f);
    CREDO_VERUM (iter.imum < locus.humus + 1.0f);
    CREDO_VERUM (iter.longissime > 155.0f);
    CREDO_VERUM (iter.saltus_maximus < 1.0f);
    CREDO_GRADUS("lacus tranatur, retro exitur");
    CREDO_NECESSE (_ire(t, 0.0f, -205.0f, 0.0f, -375.0f, 90.0f, VERUM,
        &iter));
    CREDO_VERUM (iter.natavit);
    CREDO_VERUM (iter.finis > locus.lacus_libra + 1.0f);
    CREDO_VERUM (iter.imum > locus.lacus_libra - 2.5f);
    CREDO_VERUM (iter.longissime > 140.0f);
    CREDO_GRADUS("tholus dimidius: facies praerupta corpus sistit");
    CREDO_NECESSE (_ire(t, 120.0f, -70.0f, 235.0f, -65.0f, 14.0f,
        FALSUM,
        &iter));
    CREDO_VERUM (iter.summum < locus.humus + 12.0f);
    CREDO_VERUM (iter.longissime > 60.0f && iter.longissime < 90.0f);
    CREDO_GRADUS("acus: in ruinam ascenditur");
    CREDO_NECESSE (_ire(t, 95.0f, 160.0f, 175.0f, 165.0f, 8.0f, FALSUM,
        &iter));
    CREDO_VERUM (iter.summum > locus.humus + 5.0f);
    CREDO_GRADUS("strues");
    CREDO_NECESSE (_ire(t, -15.0f, 28.0f, -48.0f, 28.0f, 8.0f, FALSUM,
        &iter));
    CREDO_VERUM (iter.longissime > 5.0f);
    CREDO_GRADUS("per vallem in circum");
    CREDO_NECESSE (_ire(t, 0.0f, 70.0f, 0.0f, -225.0f, 45.0f, FALSUM,
        &iter));
    CREDO_VERUM (iter.longissime > 285.0f);
    terrenum_tesserae_destruere(t);
    ambulator_vallem_destruere(v);
    CREDO_AEQUALIS_I32 (v->posita, ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vallis", _sectio_vallis, NIHIL, NIHIL, "gravis", NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_vallis", SECTIONES);
}
