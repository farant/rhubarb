/* probatio_index_ludi.c - indices ludi: claves, mus, moderamen */
#include "latina.h"
#include "credo.h"
#include "delineare_mandata.h"
#include "index_ludi.h"
#include "piscina.h"
#include <string.h>

nomen enumeratio {
    ACTIO_INDICIS = ZEPHYRUM,
    ACTIO_PAUSA   = INDEX_ACTIONES,
    ACTIONES
} Actio;

nomen enumeratio {
    IUSSUM_NULLUM = ZEPHYRUM,
    IUSSUM_LUDE,
    IUSSUM_SONUS,
    IUSSUM_EXI,
    IUSSUM_REDI
} Iussum;

hic_manens constans Ligamen TABULA[] = {
    INDEX_LUDI_LIGAMINA(ACTIO_INDICIS),
    { ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM }
};

interior vacuum
_ligamina (
    Ligamina* l)
{
    CREDO_VERUM(ligamina_initiare(l, TABULA, (i32)(magnitudo(TABULA)
        / magnitudo(TABULA[ZEPHYRUM])), ACTIONES));
}

interior vacuum
_clavis (
    Ligamina* l,
    clavis_t  clavis,
         b32  pressa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = pressa ? EVENTUS_CLAVIS_DEPRESSUS
        : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.clavis = clavis;
    (vacuum)ligamina_eventum_accipere(l, &e);
}

/* pressa et soluta, deinde quadrum unum */
interior IndexEventus
_tangere (
    IndexLudi* p,
     Ligamina* l,
     clavis_t  clavis)
{
    _clavis(l, clavis, VERUM);
    _clavis(l, clavis, FALSUM);
    redde index_ludi_curare(p, l, ACTIO_INDICIS, 16);
}

interior vacuum
_paginam (
    IndexLudi* p)
{
    index_ludi_incipere(p, "Tiro", IUSSUM_REDI);
    (vacuum)index_ludi_scriptum(p, "A line to read");
    (vacuum)index_ludi_bullam(p, IUSSUM_LUDE, "Play");
    (vacuum)index_ludi_valorem(p, IUSSUM_SONUS, "Sound", "8");
    (vacuum)index_ludi_bullam(p, IUSSUM_EXI, "Quit");
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
       IndexLudi p;
        Ligamina l;
    IndexEventus e;

    (vacuum)c;
    _ligamina(&l);
    _paginam(&p);
    CREDO_GRADUS("cursor scriptum transit");
    CREDO_AEQUALIS_I32(p.electa, I);
    e = _tangere(&p, &l, CLAVIS_REDITUS);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_LUDE);
    CREDO_GRADUS("in circulum, scripto omisso");
    e = _tangere(&p, &l, CLAVIS_SURSUM);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    CREDO_AEQUALIS_I32(p.electa, III);
    (vacuum)_tangere(&p, &l, CLAVIS_DEORSUM);
    CREDO_AEQUALIS_I32(p.electa, I);
    CREDO_GRADUS("latera bullam non agunt, valorem mutant");
    e = _tangere(&p, &l, CLAVIS_DEXTER);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    (vacuum)_tangere(&p, &l, CLAVIS_DEORSUM);
    e = _tangere(&p, &l, CLAVIS_SINISTER);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_SONUS);
    CREDO_AEQUALIS_S32(e.directio, -1);
    e = _tangere(&p, &l, CLAVIS_REDITUS);
    CREDO_AEQUALIS_S32(e.directio, 1);
    CREDO_GRADUS("redire");
    e = _tangere(&p, &l, CLAVIS_EFFUGIUM);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_REDI);
    index_ludi_eligere(&p, IUSSUM_EXI);
    CREDO_AEQUALIS_I32(p.electa, III);
    index_ludi_eligere(&p, XC);
    CREDO_AEQUALIS_I32(p.electa, III);
}

interior vacuum
_sectio_iteratio (
    CredoContextus* c)
{
    IndexLudi p;
     Ligamina l;
          i32 motus = ZEPHYRUM;
          i32 k;

    (vacuum)c;
    _ligamina(&l);
    index_ludi_incipere(&p, "Long", ZEPHYRUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        CREDO_VERUM(index_ludi_bullam(&p, k + I, "x"));
    }
    _clavis(&l, CLAVIS_DEORSUM, VERUM);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)index_ludi_curare(&p, &l, ACTIO_INDICIS, 16);
    }
    CREDO_GRADUS("CCCXX ms: ictus solus");
    CREDO_AEQUALIS_I32(p.electa, I);
    per (k = ZEPHYRUM; k < L; k++)
    {
        i32 prius = p.electa;

        (vacuum)index_ludi_curare(&p, &l, ACTIO_INDICIS, 16);
        motus += p.electa != prius ? I : ZEPHYRUM;
    }
    CREDO_VERUM(motus >= V && motus <= VII);
    CREDO_GRADUS("electa semper videtur");
    CREDO_VERUM(p.electa >= p.prima && p.electa < p.prima
        + INDEX_LUDI_VISAE);
    _clavis(&l, CLAVIS_DEORSUM, FALSUM);
    motus = p.electa;
    per (k = ZEPHYRUM; k < L; k++)
    {
        (vacuum)index_ludi_curare(&p, &l, ACTIO_INDICIS, 16);
    }
    CREDO_AEQUALIS_I32(p.electa, motus);
}

interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
       IndexLudi p;
        Ligamina l;
    IndexEventus e;

    (vacuum)c;
    _ligamina(&l);
    _paginam(&p);
    CREDO_GRADUS("eadem clavis: pausa et redire; ictus semel agit");
    _clavis(&l, CLAVIS_EFFUGIUM, VERUM);
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_PAUSA));
    index_ludi_ictus_devorare(&l);
    e = index_ludi_curare(&p, &l, ACTIO_INDICIS, 16);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    CREDO_GRADUS("tenta manet");
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_PAUSA));
}

interior vacuum
_sectio_mus (
    CredoContextus* c)
{
       IndexLudi p;
    IndexEventus e;
             s32 y;

    (vacuum)c;
    _paginam(&p);
    /* linea k: y = 56 + 14 k */
    y = 56 + 14 * 3 + 4;
    index_ludi_murem_movere(&p, 160, y);
    CREDO_AEQUALIS_I32(p.electa, III);
    index_ludi_murem_premere(&p, 160, y);
    e = index_ludi_murem_solvere(&p, 160, y);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_EXI);
    CREDO_GRADUS("alibi soluta: nihil");
    index_ludi_murem_premere(&p, 160, y);
    e = index_ludi_murem_solvere(&p, 160, y - 28);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    CREDO_GRADUS("sine pressione: nihil");
    e = index_ludi_murem_solvere(&p, 160, y);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    CREDO_GRADUS("scriptum et extra: nihil");
    index_ludi_murem_premere(&p, 160, 58);
    e = index_ludi_murem_solvere(&p, 160, 58);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    index_ludi_murem_premere(&p, -1, -1);
    e = index_ludi_murem_solvere(&p, -1, -1);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    CREDO_GRADUS("valor: sinistra minuit, dextra auget");
    y = 56 + 14 * 2 + 4;
    index_ludi_murem_premere(&p, 180, y);
    CREDO_AEQUALIS_S32(index_ludi_murem_solvere(&p, 180, y).directio,
        -1);
    index_ludi_murem_premere(&p, 250, y);
    CREDO_AEQUALIS_S32(index_ludi_murem_solvere(&p, 250, y).directio,
        1);
}

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
            IndexLudi  p;
             Ligamina  l;
              Piscina* piscina = piscina_generare_dynamicum("index",
                  M * M);
      TabulaPixelorum* tabula;
         IndexEventus  e;
            character  longus_textus[CCLVI];
                  i32  k;

    (vacuum)c;
    _ligamina(&l);
    CREDO_GRADUS("pagina vacua");
    index_ludi_incipere(&p, "", ZEPHYRUM);
    e = _tangere(&p, &l, CLAVIS_REDITUS);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    e = _tangere(&p, &l, CLAVIS_DEORSUM);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    e = _tangere(&p, &l, CLAVIS_EFFUGIUM);
    CREDO_AEQUALIS_I32(e.iussum, IUSSUM_NULLUM);
    memset(longus_textus, 'm', magnitudo(longus_textus) - I);
    longus_textus[magnitudo(longus_textus) - I] = '\0';
    CREDO_GRADUS("pagina plena, textus nimius");
    index_ludi_incipere(&p, longus_textus, ZEPHYRUM);
    per (k = ZEPHYRUM; k < INDEX_LUDI_LINEAE; k++)
    {
        CREDO_VERUM(index_ludi_valorem(&p, k + I, longus_textus,
            longus_textus));
    }
    CREDO_FALSUM(index_ludi_bullam(&p, C, "x"));
    CREDO_VERUM(strlen(p.titulus) == INDEX_LUDI_TEXTUS - I);
    tabula = tabula_pixelorum_creare_nuda(piscina, INDEX_LUDI_LATITUDO,
        INDEX_LUDI_ALTITUDO);
    CREDO_NON_NIHIL(tabula);
    per (k = ZEPHYRUM; k < INDEX_LUDI_LINEAE; k++)
    {
        index_ludi_eligere(&p, k + I);
        index_ludi_pingere(&p, tabula, piscina);
    }
    piscina_destruere(piscina);
}

/* linea per textum: verba probationum */
interior vacuum
_sectio_petere (
    CredoContextus* c)
{
       IndexLudi p;
    IndexEventus e;

    (vacuum)c;
    index_ludi_incipere(&p, "Proba", ZEPHYRUM);
    (vacuum)index_ludi_scriptum(&p, "Playing is fun");
    (vacuum)index_ludi_bullam(&p, V, "Play");
    (vacuum)index_ludi_valorem(&p, VI, "Music", "5");
    e = index_ludi_petere(&p, "Pl");
    CREDO_AEQUALIS_I32(e.iussum, V);
    CREDO_AEQUALIS_S32(e.directio, 0);
    e = index_ludi_petere(&p, "Music");
    CREDO_AEQUALIS_I32(e.iussum, VI);
    CREDO_AEQUALIS_S32(e.directio, 1);
    CREDO_AEQUALIS_I32(p.electa, II);
    e = index_ludi_petere(&p, "Quit");
    CREDO_AEQUALIS_I32(e.iussum, ZEPHYRUM);
    CREDO_AEQUALIS_I32(p.electa, II);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iteratio", _sectio_iteratio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mus", _sectio_mus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "petere", _sectio_petere, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("index_ludi", SECTIONES);
}
