/* probatio_pictura_constitutio.c - pictura simplex in tabula communi */
#include "latina.h"
#include "constitutio.h"
#include "credo.h"
#include "pictura_constitutio.h"
#include <string.h>

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
          Constitutio* tabula  = constitutio_creare(c->piscina);
         PicturaMores  mores   = pictura_mores_ordinarii();
    ConstitutioAuctor  a;
     ConstitutioCausa  causa;

    CREDO_GRADUS("ordinarie plena");
    CREDO_NECESSE(pictura_constitutio_instituere(tabula, &mores,
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, VERUM);
    CREDO_FALSUM(mores.tuber);

    CREDO_GRADUS("homo eam mutat");
    a.auctor        = chorda_ex_literis("probatio", c->piscina);
    a.additamentum  = chorda_ex_literis("", c->piscina);
    a.tempus        = I;
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_TUBERIS_VALOR, constitutio_valor_veritas(VERUM),
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(mores.tuber);

    CREDO_GRADUS("conclavia: lumen, et claritas intra fines");
    CREDO_VERUM(mores.lumen);
    CREDO_VERUM(mores.claritas == 0.25f);
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_CLARITATIS_VALOR, constitutio_valor_fractus(0.75f),
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(mores.claritas == 0.75f);
    CREDO_FALSUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_CLARITATIS_VALOR, constitutio_valor_fractus(1.5f),
        &causa));
    CREDO_GRADUS("acumen: solum in schirmate densissimo");
    CREDO_VERUM(mores.acumen == 0.85f);
    CREDO_VERUM(pictura_acuminis_scala(&mores, 2880, 1864) == 0.85f);
    CREDO_VERUM(pictura_acuminis_scala(&mores, 2560, 1440) == 1.0f);
    CREDO_VERUM(pictura_acuminis_scala(&mores, 1920, 1080) == 1.0f);
    CREDO_VERUM(pictura_acuminis_scala(&mores, ZEPHYRUM, ZEPHYRUM)
        == 1.0f);
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_ACUMINIS_VALOR, constitutio_valor_fractus(1.0f),
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(pictura_acuminis_scala(&mores, 2880, 1864) == 1.0f);

    CREDO_GRADUS("clavis: tres gradus in orbem");
    CREDO_VERUM(pictura_acumen_proximum(1.0f) == 0.85f);
    CREDO_VERUM(pictura_acumen_proximum(0.85f) == 0.75f);
    CREDO_VERUM(pictura_acumen_proximum(0.75f) == 1.0f);

    CREDO_GRADUS("nox: ordinarie lux redit; simplex solum fulget");
    CREDO_AEQUALIS_S32(mores.nox, III);
    CREDO_VERUM(mores.antrum);
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_NOCTIS_VALOR, constitutio_valor_numerus(ZEPHYRUM),
        &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_AEQUALIS_S32(pictura_noctis_gradus(&mores, FALSUM), ZEPHYRUM);
    CREDO_AEQUALIS_S32(pictura_noctis_gradus(&mores, VERUM), ZEPHYRUM);
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_NOCTIS_VALOR, constitutio_valor_numerus(III), &causa));
    CREDO_FALSUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        PICTURA_NOCTIS_VALOR, constitutio_valor_numerus(IV), &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_AEQUALIS_S32(pictura_noctis_gradus(&mores, FALSUM), III);
    CREDO_AEQUALIS_S32(pictura_noctis_gradus(&mores, VERUM), I);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_qualitas (
    CredoContextus* c)
{
    StatuaPictrixQualitas o = statua_pictrix_qualitas_ordinaria();
    StatuaPictrixQualitas q = pictura_tuberis_qualitas();
             PicturaMores m;

    (vacuum)c;
    CREDO_GRADUS("ubique vilior quam ordinaria, sed umbrae manent");
    CREDO_VERUM(q.scala < o.scala);
    CREDO_MINOR_I32(q.umbrarum_latus, o.umbrarum_latus);
    CREDO_MAIOR_I32(q.umbrarum_latus, ZEPHYRUM);
    CREDO_VERUM(q.umbrarum_ratio < o.umbrarum_ratio);
    CREDO_MAIOR_I32(q.texturae_latus, ZEPHYRUM);
    CREDO_VERUM(q.sine_acie && q.sine_tabulis && q.umbrator_simplex);

    CREDO_GRADUS("media: solum scala et acies a plena differunt");
    q = pictura_media_qualitas();
    CREDO_VERUM(q.scala == 0.75f && q.sine_acie);
    q.scala      = o.scala;
    q.sine_acie  = o.sine_acie;
    CREDO_AEQUALIS_I32(memcmp(&q, &o, magnitudo(q)) != ZEPHYRUM,
        ZEPHYRUM);

    CREDO_GRADUS("media levis: inter simplicem et mediam");
    q = pictura_media_levis_qualitas();
    CREDO_VERUM(q.scala == 0.75f && q.sine_acie);
    CREDO_FALSUM(q.sine_tabulis || q.umbrator_simplex);
    CREDO_MINOR_I32(q.umbrarum_latus, o.umbrarum_latus);
    CREDO_MAIOR_I32(q.umbrarum_latus,
        pictura_tuberis_qualitas().umbrarum_latus);
    CREDO_VERUM(q.res_minima > o.res_minima);

    CREDO_GRADUS("gradus: simplex, media, plena, simplex");
    m = pictura_mores_ordinarii();
    CREDO_VERUM(pictura_qualitas_morum(&m).scala == o.scala);
    pictura_gradum_proximum(&m.tuber, &m.media);
    CREDO_VERUM(m.tuber && !m.media);
    CREDO_VERUM(pictura_qualitas_morum(&m).umbrator_simplex);
    pictura_gradum_proximum(&m.tuber, &m.media);
    CREDO_VERUM(!m.tuber && m.media);
    CREDO_VERUM(pictura_qualitas_morum(&m).scala == 0.75f);
    pictura_gradum_proximum(&m.tuber, &m.media);
    CREDO_VERUM(!m.tuber && !m.media);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "qualitas", _sectio_qualitas, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pictura_constitutio", SECTIONES);
}
