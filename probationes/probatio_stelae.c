/* probatio_stelae.c - lapides scripti in mundo: loca ex semine, index,
 * litterae electae, notae servatae */

#include "latina.h"
#include "ambulator_silva.h"
#include "castra.h"
#include "credo.h"
#include "ductus.h"
#include "eruditio.h"
#include "fixus.h"
#include "hortus.h"
#include "oppidum_locus.h"
#include "piscina.h"
#include "stelae.h"
#include "stelae_notae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS   IV            /* cellae -IV .. III */

interior i32
_signum (
    i32 runa)
{
    redde hortus_signum_runae(runa);
}

interior StelaeId
_id (
    s32 x,
    s32 z,
    i32 castrorum)
{
    StelaeId id;

    id.terrenum   = VII;
    id.orbis      = CCLVI;
    id.cella_x    = x;
    id.cella_z    = z;
    id.castrorum  = castrorum;
    redde id;
}

interior f64
_distantia (
     constans Stela* s,
    constans Castra* c)
{
    f64 d_x = (f64)(s->x - c->x);
    f64 d_z = (f64)(s->z - c->z);

    redde sqrt(d_x * d_x + d_z * d_z);
}

/* arbores et saxa quae inter oculum et faciem pendeant */
interior i32
_impedimenta (
    constans TerrenumRegio* regio,
            constans Stela* s)
{
    s32 cx    = (s32)floor((f64)(s->x / TERRENUM_CELLA));
    s32 c_z   = (s32)floor((f64)((s->z + 2.0f) / TERRENUM_CELLA));
    i32 mala  = ZEPHYRUM;
    s32 i;
    s32 j;

    per (j = -III; j <= III; j++)
    {
        per (i = -III; i <= III; i++)
        {
            TerrenumRes res;
                    f64 d_x;
                    f64 d_z;
                    f64 d;

            si (!terrenum_res_cellae(regio, cx + i, c_z + j, &res))
            {
                perge;
            }
            d_x = (f64)(res.x - s->x);
            d_z = (f64)(res.z - s->z) - 2.0;
            d    = res.genus == TERRENUM_RES_SAXUM ? 0.9
                + (f64)terrenum_saxi_radius(regio, cx + i, c_z + j,
                    res.scala) : res.genus == TERRENUM_RES_ARBOR
                && terrenum_species(regio, res.arbor)->procul
                ? 4.0 : 0.0;
            mala += d_x * d_x + d_z * d_z < d * d ? I : ZEPHYRUM;
        }
    }
    redde mala;
}

/* loca: apta, in cella sua, eadem semper, a castris procul */
interior vacuum
probare_loca (
    vacuum)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      StelaeMores mores = stelae_mores_ordinarii();
      CastraMores mercatorum = castra_mores_ordinarii();
              i32 locorum[STELAE_LOCI];
              i32 numerus     = ZEPHYRUM;
              i32 castrorum   = ZEPHYRUM;
              i32 iuxta       = ZEPHYRUM;
              i32 mala        = ZEPHYRUM;
              i32 impedita    = ZEPHYRUM;
              i32 inaequalia  = ZEPHYRUM;
              s32 i;
              s32 j;

    memset(locorum, ZEPHYRUM, magnitudo(locorum));
    per (j = -LATUS; j < LATUS; j++)
    {
        per (i = -LATUS; i < LATUS; i++)
        {
            Castra castra;
             Stela s;
             Stela iterum;
               b32 adsunt = castra_cellae(VII, mercatorum, &regio, i, j,
                   &castra);
               b32 inventa = stela_cellae(VII, mores, &regio, adsunt
                   ? &castra : NIHIL, i, j, &s);
               f32 y;

            si (   stela_cellae(VII, mores, &regio, adsunt ? &castra
                       : NIHIL, i, j, &iterum) != inventa
                || memcmp(&s, &iterum, magnitudo(s)) != ZEPHYRUM)
            {
                inaequalia++;
            }
            si (inventa)
            {
                numerus++;
                locorum[s.locus]++;
                impedita += _impedimenta(&regio, &s);
                mala += !stelae_locus_aptus(&regio, s.x, s.z, &y)
                    || y != s.y || s.castrorum
                    || floor((f64)(s.x / STELARUM_CELLA)) != (f64)i
                    || floor((f64)(s.z / STELARUM_CELLA)) != (f64)j
                    || (adsunt && _distantia(&s, &castra) < 16.9)
                    ? I : ZEPHYRUM;
            }
            si (!adsunt)
            {
                perge;
            }
            castrorum++;
            si (stela_castrorum(&regio, &castra, i, j, &s))
            {
                f64 d = _distantia(&s, &castra);

                iuxta++;
                impedita += _impedimenta(&regio, &s);
                mala += !s.castrorum || s.locus != STELAE_AD_CASTRA
                    || d < 6.3 || d > 10.9 ? I : ZEPHYRUM;
            }
        }
    }
    imprimere("    cellae 64, lapides %u: aqua %u collis %u silva %u"
        " pratum %u castellum %u antrum %u; castra %u, iuxta %u\n",
        numerus, locorum[STELAE_AD_AQUAM], locorum[STELAE_IN_COLLE],
        locorum[STELAE_AD_SILVAM], locorum[STELAE_IN_PRATO],
        locorum[STELAE_AD_CASTELLUM], locorum[STELAE_AD_ANTRUM],
        castrorum, iuxta);
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_I32(impedita, ZEPHYRUM);
    CREDO_AEQUALIS_I32(inaequalia, ZEPHYRUM);
    CREDO_VERUM(numerus >= XXX);
    CREDO_VERUM(numerus <= LVI);
    CREDO_VERUM(numerus - locorum[STELAE_IN_PRATO] > numerus / II);
    CREDO_VERUM(iuxta * IV >= castrorum * III);
}

/* index idem dicit ac cella sola, et ambulantem sequitur */
interior vacuum
probare_index (
    vacuum)
{
    TerrenumRegio regio = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
      CastraIndex castra;
      StelaeIndex index;
              i32 mala  = ZEPHYRUM;
              i32 k;
              i32 j;
              i32 iter;

    castra_indicem_incipere(&castra, VII);
    stelarum_indicem_incipere(&index, VII);
    CREDO_VERUM(!stelarum_indicem_curare(&index, &regio, &castra, 0.0f,
        0.0f));
    CREDO_VERUM(!index.quaeritur);     /* castra nondum lecta */
    CREDO_VERUM(stela_proxima(&index, 0.0f, 0.0f) == NIHIL);
    per (iter = ZEPHYRUM; iter < II; iter++)
    {
        f32 x = (f32)iter * 300.0f + 40.0f;

        per (k = ZEPHYRUM; k < CD; k++)
        {
            (vacuum)castra_indicem_curare(&castra, &regio, x, 40.0f);
            (vacuum)stelarum_indicem_curare(&index, &regio, &castra, x,
                40.0f);
        }
        CREDO_VERUM(stelarum_index_quietus(&index));
        CREDO_VERUM(stela_proxima(&index, x, 40.0f) != NIHIL);
        per (k = ZEPHYRUM; k < STELARUM_VICINA; k++)
        {
            StelaeCella* c = &index.cellae[k];
                 Castra  sua;
                  Stela  s;
                    b32  adsunt = castra_cellae(VII, castra.mores,
                        &regio, c->cella_x, c->cella_z, &sua);
                    b32 inventa = stela_cellae(VII, index.mores, &regio,
                        adsunt ? &sua : NIHIL, c->cella_x, c->cella_z,
                        &s);

            j = inventa ? I : ZEPHYRUM;
            mala += inventa && memcmp(&s, &c->stelae[ZEPHYRUM],
                magnitudo(s)) != ZEPHYRUM ? I : ZEPHYRUM;
            si (   adsunt && stela_castrorum(&regio, &sua, c->cella_x,
                c->cella_z, &s))
            {
                mala += memcmp(&s, &c->stelae[j], magnitudo(s))
                    != ZEPHYRUM ? I : ZEPHYRUM;
                j++;
            }
            mala += c->numerus != j ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
}

/* ordo usus, locus, castra, katakana */
interior vacuum
probare_electio (
    vacuum)
{
     StelaeNotae n;
        Eruditio e;
             i32 k;
             i32 katakana = ZEPHYRUM;

    stelae_notas_incipere(&n);
    eruditio_incipere(&e);
    /* か ad aquam inter primas VIII est; ad castra す */
    CREDO_AEQUALIS_I32(stelae_signum_eligere(&n, &e, STELAE_AD_AQUAM),
        _signum(0x3053));
    CREDO_AEQUALIS_I32(stelae_signum_eligere(&n, &e, STELAE_AD_CASTRA),
        _signum(0x3059));
    CREDO_AEQUALIS_I32(stelae_signum_eligere(&n, &e, STELAE_AD_SILVAM),
        _signum(0x3059));              /* nulla convenit: prima */
    CREDO_AEQUALIS_I32(stelae_signum_eligere(&n, &e, STELAE_IN_COLLE),
        _signum(0x3044));

    /* iter totum: omnes XCII semel, deinde glandes */
    per (k = ZEPHYRUM; k < XCII; k++)
    {
                   StelaeId  id    = _id((s32)k, -(s32)k, k % II);
        constans StelaeNota* nota  = stelam_aperire(&n, &e, &id,
            (StelaeLocus)(k % STELAE_LOCI));
                       i32 signum = nota->signum;

        CREDO_FALSUM(eruditio_signum_notum(&e, LINGUA_IAPONICA,
            signum));
        CREDO_AEQUALIS_I32(nota->perfecta, ZEPHYRUM);
        katakana += k < XXX && signum >= KANA_PER_SCRIPTURAM ? I
            : ZEPHYRUM;
        CREDO_VERUM(stelam_perficere(&n, &e, &id)
            == STELAE_LITTERA_NOVA);
        CREDO_VERUM(stelam_perficere(&n, &e, &id) == STELAE_EXERCITA);
    }
    CREDO_AEQUALIS_I32(eruditio_signa_numerare(&e, LINGUA_IAPONICA),
        XCII);
    CREDO_AEQUALIS_I32(katakana, V);
    {
                   StelaeId  id    = _id(C, C, ZEPHYRUM);
        constans StelaeNota* nota  = stelam_aperire(&n, &e, &id,
            STELAE_IN_PRATO);

        CREDO_VERUM(stelae_runa_signi(nota->signum) != ZEPHYRUM);
        CREDO_VERUM(stelam_perficere(&n, &e, &id) == STELAE_GLANS);
        CREDO_VERUM(stelam_perficere(&n, &e, &id) == STELAE_EXERCITA);
    }
}

/* aperta sed relicta litteram suam tenet; alius lapis eam non capit */
interior vacuum
probare_reservata (
    vacuum)
{
    StelaeNotae n;
       Eruditio e;
       StelaeId a = _id(I, I, ZEPHYRUM);
       StelaeId b = _id(I, I, I);
            i32 prima;

    stelae_notas_incipere(&n);
    eruditio_incipere(&e);
    CREDO_VERUM(stelae_nota(&n, &a) == NIHIL);
    prima = stelam_aperire(&n, &e, &a, STELAE_AD_CASTRA)->signum;
    CREDO_VERUM(stelam_aperire(&n, &e, &b, STELAE_AD_CASTRA)->signum
        != prima);
    CREDO_AEQUALIS_I32(stelam_aperire(&n, &e, &a,
        STELAE_AD_AQUAM)->signum, prima);
    CREDO_AEQUALIS_I32(n.numerus, II);
}

/* tabula plena: vetustissima perfecta cedit, aperta manet */
interior vacuum
probare_plena (
    vacuum)
{
    hic_manens character textus[STELAE_NOTAE_LITTERAE];
             StelaeNotae n;
             StelaeNotae lectae;
                Eruditio e;
                StelaeId id;
                  chorda t;
                     i32 k;

    stelae_notas_incipere(&n);
    eruditio_incipere(&e);
    per (k = ZEPHYRUM; k < STELAE_NOTARUM + III; k++)
    {
        id = _id(-(s32)k, 2000000000 - (s32)k, k % II);
        (vacuum)stelam_aperire(&n, &e, &id, STELAE_IN_PRATO);
        si (k > ZEPHYRUM)
        {
            (vacuum)stelam_perficere(&n, &e, &id);
        }
    }
    CREDO_AEQUALIS_I32(n.numerus, STELAE_NOTARUM);
    id = _id(ZEPHYRUM, 2000000000, ZEPHYRUM);
    CREDO_VERUM(stelae_nota(&n, &id) != NIHIL);
    id = _id(-I, 1999999999, I);
    CREDO_VERUM(stelae_nota(&n, &id) == NIHIL);

    stelae_notas_scribere(&n, textus);
    CREDO_VERUM(strlen(textus) < STELAE_NOTAE_LITTERAE);
    t.datum    = (i8*)textus;
    t.mensura  = (i32)strlen(textus);
    stelae_notas_legere(&lectae, t);
    CREDO_VERUM(memcmp(&n, &lectae, magnitudo(n)) == ZEPHYRUM);
}

/* textus laesus: bona manent */
interior vacuum
probare_textus (
    vacuum)
{
    character textus[] = "7:256:-3:12:0:5:1,x,7:256:1,"
        "7:256:9:9:0:255:1,7:256:9:9:2:5:1,,7:256:-3:12:0:7:1,"
        "7:0:4:-5:1:7:0,99999999999:0:0:0:0:5:1,7:256:1:1:0:5";
    StelaeNotae n;
         chorda t;

    t.datum    = (i8*)textus;
    t.mensura  = (i32)strlen(textus);
    stelae_notas_legere(&n, t);
    CREDO_AEQUALIS_I32(n.numerus, II);
    CREDO_AEQUALIS_S32(n.notae[ZEPHYRUM].id.cella_x, -III);
    CREDO_AEQUALIS_I32(n.notae[ZEPHYRUM].signum, V);
    CREDO_AEQUALIS_I32(n.notae[I].id.castrorum, I);
    CREDO_AEQUALIS_I32(n.notae[I].perfecta, ZEPHYRUM);
    t.mensura = ZEPHYRUM;
    stelae_notas_legere(&n, t);
    CREDO_AEQUALIS_I32(n.numerus, ZEPHYRUM);
}

/* insula vetus et nova, idem semen et latus: lapis in cella eadem
 * alius est; nota vetus servata adhuc valet */
interior vacuum
probare_insulas (
    vacuum)
{
    hic_manens constans character VETUS[] = "7:256:0:5:0:5:1,";
                        character textus[CXXVIII];
                      StelaeNotae n;
                      StelaeNotae lectae;
                         Eruditio e;
                         StelaeId id = _id(ZEPHYRUM, V, ZEPHYRUM);
                           chorda t;

    CREDO_AEQUALIS_S32(stelae_orbis_clavis(CCLVI, FALSUM), CCLVI);
    CREDO_AEQUALIS_S32(stelae_orbis_clavis(CCLVI, VERUM),
        -(s32)CCLVI);
    CREDO_AEQUALIS_S32(stelae_orbis_clavis(ZEPHYRUM, FALSUM), ZEPHYRUM);
    strcpy(textus, VETUS);
    t.datum    = (i8*)textus;
    t.mensura  = (i32)strlen(textus);
    stelae_notas_legere(&n, t);
    eruditio_incipere(&e);
    id.orbis = stelae_orbis_clavis(CCLVI, FALSUM);
    CREDO_NON_NIHIL(stelae_nota(&n, &id));
    id.orbis = stelae_orbis_clavis(CCLVI, VERUM);
    CREDO_NIHIL(stelae_nota(&n, &id));
    (vacuum)stelam_aperire(&n, &e, &id, STELAE_IN_PRATO);
    (vacuum)stelam_perficere(&n, &e, &id);
    CREDO_AEQUALIS_I32(n.numerus, II);
    stelae_notas_scribere(&n, textus);
    CREDO_NON_NIHIL(strstr(textus, VETUS));
    CREDO_NON_NIHIL(strstr(textus, "7:-256:0:5:0:"));
    t.mensura = (i32)strlen(textus);
    stelae_notas_legere(&lectae, t);
    CREDO_VERUM(memcmp(&n, &lectae, magnitudo(n)) == ZEPHYRUM);
}

/* verbum quodque a littera sua incipit */
interior vacuum
probare_verba (
    vacuum)
{
    i32 k;
    i32 numerus  = ZEPHYRUM;
    i32 mala     = ZEPHYRUM;

    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
                          i32  runa  = ductus_litterae[k].runa;
        constans StelaeVerbum* v     = stelae_verbum(runa);
                       chorda  c;

        mala += stelae_runa_signi(_signum(runa)) != runa ? I : ZEPHYRUM;
        si (!v)
        {
            perge;
        }
        numerus++;
        c.datum    = (i8*)(memoriae_index)v->verbum;
        c.mensura  = (i32)strlen(v->verbum);
        mala += !ductus_textus(c) || ductus_textus(c)->runa != runa ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numerus, XLIV);
}

/* vites litteras tangunt, non loca: cellae lectae manent */
interior vacuum
probare_mores (vacuum)
{
    StelaeIndex index;
    StelaeMores mores = stelae_mores_ordinarii();

    CREDO_VERUM(mores.pampini > 0.2f && mores.pampini < 0.3f);
    stelarum_indicem_incipere(&index, VII);
    stelae_mores_ponere(&index, &mores);
    index.cellae[ZEPHYRUM].lecta  = VERUM;
    mores.pampini                 = 1.0f;
    stelae_mores_ponere(&index, &mores);
    CREDO_VERUM(index.mores.pampini >= 1.0f);
    CREDO_VERUM(index.cellae[ZEPHYRUM].lecta);
    mores.pars = 0.5f;
    stelae_mores_ponere(&index, &mores);
    CREDO_FALSUM(index.cellae[ZEPHYRUM].lecta);
}

/* oppidum in clivo: lapis nec in viis eius nec in domibus stat, sed in
 * agris circa id stare potest */
interior vacuum
probare_oppidum (
    vacuum)
{
    i32 semen;
    i32 apta     = ZEPHYRUM;
    i32 in_via   = ZEPHYRUM;
    i32 in_domo  = ZEPHYRUM;

    imprimere("--- Probans oppidum ---\n");
    per (semen = I; semen <= X; semen++)
    {
                 Piscina* piscina = piscina_generare_dynamicum(
                     "stelae_oppidi", 1048576);
           TerrenumRegio regio   = ambulator_regio(VII,
               TERRENUM_PLAGA_PINETUM);
        OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();
            OppidumLocus locus;
                     s32 i;
                     s32 j;

        memset(&locus, ZEPHYRUM, magnitudo(locus));
        praecepta.semen = semen;
        CREDO_VERUM (oppidum_locum_ponere(piscina, &praecepta, semen,
            ZEPHYRUM, &regio, &locus));
        per (j = -XXX; j <= CCXL; j += III)
        {
            per (i = -CCXL; i <= CCXL; i += III)
            {
                f32 x = OPPIDUM_LOCUS_X + (f32)i;
                f32 z = OPPIDUM_LOCUS_Z + (f32)j;
                f32 y;

                si (!stelae_locus_aptus(&regio, x, z, &y))
                {
                    perge;
                }
                apta++;
                in_via += oppidum_tritum(locus.oppidum, i
                    * OPPIDUM_UNITAS, j * OPPIDUM_UNITAS)
                    > FIXUS_UNUM / II;
                in_domo += oppidum_spatium(locus.oppidum, i
                    * OPPIDUM_UNITAS, j * OPPIDUM_UNITAS)
                    < OPPIDUM_UNITAS;
            }
        }
        piscina_destruere(piscina);
    }
    imprimere("oppidum: %u loca apta, %u in viis, %u in domibus\n",
        apta, in_via, in_domo);
    CREDO_VERUM (apta > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (in_via, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (in_domo, ZEPHYRUM);
}

s32
principale (
    vacuum)
{
    Piscina* piscina = piscina_generare_dynamicum("probatio_stelae",
        1048576);
        b32 praeteritus;

    credo_aperire(piscina);
    probare_loca();
    probare_index();
    probare_mores();
    probare_electio();
    probare_reservata();
    probare_plena();
    probare_textus();
    probare_insulas();
    probare_verba();
    probare_oppidum();
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
