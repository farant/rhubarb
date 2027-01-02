/* probatio_pictura_qualitas.c - qualitas picturae ex textu */
#include "latina.h"
#include "pictura_qualitas.h"
#include "credo.h"
#include <string.h>

interior vacuum
_sectio_textus (
    CredoContextus* c)
{
    StatuaPictrixQualitas o = statua_pictrix_qualitas_ordinaria();
    StatuaPictrixQualitas q;

    (vacuum)c;
    CREDO_GRADUS("textus vacuus aut NIHIL: pictura plena");
    memset(&q, I, magnitudo(q));
    CREDO_VERUM(pictura_qualitatem_legere(NIHIL, &q));
    CREDO_VERUM(memcmp(&q, &o, magnitudo(q)) == ZEPHYRUM);
    memset(&q, I, magnitudo(q));
    CREDO_VERUM(pictura_qualitatem_legere("", &q));
    CREDO_VERUM(memcmp(&q, &o, magnitudo(q)) == ZEPHYRUM);
    CREDO_VERUM(q.scala == 1.0f);
    CREDO_AEQUALIS_I32(q.umbrarum_latus, 4096u);

    CREDO_GRADUS("verba omnia");
    CREDO_VERUM(pictura_qualitatem_legere("scala=0.5,umbrae=1024,"
        "umbrarum-ratio=0.25,textura=64,parva=0.5,umbra-parva=0.75,"
        "sine-acie,sine-tabulis,simplex,foci=2", &q));
    CREDO_AEQUALIS_I32(q.focorum_umbrae, II);
    CREDO_VERUM(q.scala == 0.5f);
    CREDO_AEQUALIS_I32(q.umbrarum_latus, 1024u);
    CREDO_VERUM(q.umbrarum_ratio == 0.25f);
    CREDO_AEQUALIS_I32(q.texturae_latus, 64u);
    CREDO_VERUM(q.res_minima == 0.5f);
    CREDO_VERUM(q.umbra_minima == 0.75f);
    CREDO_VERUM(q.sine_acie && q.sine_tabulis && q.umbrator_simplex);

    CREDO_GRADUS("prava negantur et ordinariam relinquunt");
    CREDO_FALSUM(pictura_qualitatem_legere("simplex,scala=2", &q));
    CREDO_VERUM(memcmp(&q, &o, magnitudo(q)) == ZEPHYRUM);
    CREDO_FALSUM(pictura_qualitatem_legere("scala=0.5x", &q));
    CREDO_FALSUM(pictura_qualitatem_legere("scala=", &q));
    CREDO_FALSUM(pictura_qualitatem_legere("scala", &q));
    CREDO_FALSUM(pictura_qualitatem_legere("ignotum", &q));
    CREDO_FALSUM(pictura_qualitatem_legere("foci=5", &q));
    CREDO_FALSUM(pictura_qualitatem_legere(
        "verbum-quod-longius-est-quam-verbum-ullum", &q));
    CREDO_FALSUM(pictura_qualitatem_legere("simplex", NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "textus", _sectio_textus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pictura_qualitas", SECTIONES);
}
