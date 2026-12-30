/* probatio_loquela.c - bulla loquentis, glyphotheca, atramentum in
 * tabula perspicua. Digestum picturae idem in omni machina */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "dicta_tabula.h"
#include "filum.h"
#include "fusura.h"
#include "glyphotheca.h"
#include "loquela.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define SEDES     "probationes/fixa/dictum/"
#define LATITUDO  1280u
#define ALTITUDO  720u
#define PIXELA    (LATITUDO * ALTITUDO)

/* picturae spectatae et probatae 2026-12-30 */
#define DIGESTUM           0xFCFF713Fu
#define DIGESTUM_SONORUM   0xDB3BBFBCu

hic_manens             i32  pixela[PIXELA];
hic_manens             i32  altera[PIXELA];
hic_manens     DictaTabula  dicta;
hic_manens          chorda  fons;

interior TabulaPixelorum
_tabula (
    i32* p)
{
    TabulaPixelorum t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    memset(p, ZEPHYRUM, PIXELA * magnitudo(i32));
    t.pixela     = p;
    t.latitudo   = LATITUDO;
    t.altitudo   = ALTITUDO;
    t.capacitas  = PIXELA;
    redde t;
}

interior i32
_digestum (
    constans i32* p)
{
    i32 d = 2166136261u;
    i32 k;

    per (k = ZEPHYRUM; k < PIXELA; k++)
    {
        d = (d ^ p[k]) * 16777619u;
    }
    redde d;
}

/* pixelum tabulae super colorem opacum */
interior i32
_super (
    i32 p,
    i32 color)
{
    i32 a = p >> XXIV;
    i32 r = ZEPHYRUM;
    i32 j;

    per (j = ZEPHYRUM; j < XXIV; j += VIII)
    {
        i32 v = ((p >> j) & 0xFFu) * a + ((color >> j) & 0xFFu)
            * (CCLV - a);

        r |= ((v + 127u) / CCLV) << j;
    }
    redde r;
}

interior i32
_maxima_differentia (
    i32 a,
    i32 b)
{
    i32 maxima = ZEPHYRUM;
    i32 j;

    per (j = ZEPHYRUM; j < XXIV; j += VIII)
    {
        s32 d = (s32)((a >> j) & 0xFFu) - (s32)((b >> j) & 0xFFu);

        d       = d < ZEPHYRUM ? -d : d;
        maxima  = (i32)d > maxima ? (i32)d : maxima;
    }
    redde maxima;
}

interior vacuum
_probare_picturam (
    CredoContextus* c)
{
            Loquela l;
          KanaScita scita;
    TabulaPixelorum t = _tabula(pixela);
    TabulaPixelorum u = _tabula(altera);
                i32 digestum;
                i32 pictae;
                i32 maxima = ZEPHYRUM;
                i32 k;

    per (k = ZEPHYRUM; k < dicta.verborum; k++)
    {
        dicta.verba[k].inventum = VERUM;
    }
    CREDO_VERUM(loquela_initiare(&l, fons, c->piscina));
    CREDO_VERUM(loquela_dicere(&l, dicta.lineae[IV].textus,
        dicta.verba, dicta.verborum, LATITUDO, ALTITUDO));
    CREDO_FALSUM(loquela_finita(&l));
    loquela_complere(&l);
    CREDO_VERUM(loquela_finita(&l));
    loquela_pingere(&l, &t, 640, 400);
    digestum = _digestum(pixela);
    imprimere("  bulla %ux%u: %08X\n", (insignatus integer)l.bulla
        .latitudo, (insignatus integer)l.bulla.altitudo,
        (insignatus integer)digestum);
    CREDO_AEQUALIS_I32(digestum, DIGESTUM);

    /* iterum: ex memoria sola, pixela eadem */
    pictae = l.glyphae.pictae;
    loquela_pingere(&l, &u, 640, 400);
    CREDO_AEQUALIS_I32(l.glyphae.pictae, pictae);
    CREDO_AEQUALIS_I32(_digestum(altera), digestum);

    /* memoria nimis parva: saepe vacatur, pixela eadem */
    glyphotheca_destruere(&l.glyphae);
    CREDO_VERUM(glyphotheca_initiare(&l.glyphae, c->piscina, IV,
        MMM));
    u = _tabula(altera);
    loquela_pingere(&l, &u, 640, 400);
    CREDO_VERUM(l.glyphae.vacationes > ZEPHYRUM);
    CREDO_AEQUALIS_I32(_digestum(altera), digestum);

    /* tabula perspicua deinde mixta = directe super scaenam picta */
    per (k = ZEPHYRUM; k < PIXELA; k++)
    {
        altera[k] = 0xFF507846u;
    }
    loquela_pingere(&l, &u, 640, 400);
    per (k = ZEPHYRUM; k < PIXELA; k++)
    {
        i32 d = _maxima_differentia(_super(pixela[k], 0x507846u),
            altera[k]);

        maxima = d > maxima ? d : maxima;
    }
    imprimere("  differentia maxima %u\n", (insignatus integer)maxima);
    CREDO_VERUM(maxima <= II);

    /* soni super kana omnia */
    memset(&scita, 0xFF, magnitudo(scita));
    l.kana = &scita;
    CREDO_VERUM(loquela_dicere(&l, dicta.lineae[III].textus,
        dicta.verba, dicta.verborum, LATITUDO, ALTITUDO));
    loquela_complere(&l);
    t = _tabula(pixela);
    loquela_pingere(&l, &t, 640, 400);
    digestum = _digestum(pixela);
    imprimere("  soni: %08X\n", (insignatus integer)digestum);
    CREDO_AEQUALIS_I32(digestum, DIGESTUM_SONORUM);
    loquela_destruere(&l);
}

/* area tegit quidquid pictum est, etiam cauda in margine */
interior vacuum
_probare_aream (
    Loquela* l)
{
    hic_manens constans s32 CAPITA[V][II] = {
        { 640, 400 }, { 3, 500 }, { 1277, 500 }, { 640, 5 },
        { -200, 710 }
    };
    TabulaPixelorum t;
                s32 x;
                s32 y;
                i32 latitudo;
                i32 altitudo;
                i32 k;
                i32 j;
                i32 extra = ZEPHYRUM;

    per (k = ZEPHYRUM; k < V; k++)
    {
        t = _tabula(pixela);
        loquela_pingere(l, &t, CAPITA[k][ZEPHYRUM], CAPITA[k][I]);
        CREDO_VERUM(loquela_area(l, &x, &y, &latitudo, &altitudo));
        per (j = ZEPHYRUM; j < PIXELA; j++)
        {
            s32 px = (s32)(j % LATITUDO);
            s32 py = (s32)(j / LATITUDO);

            extra += pixela[j] != ZEPHYRUM && (px < x || py < y
                || px >= x + (s32)latitudo || py >= y + (s32)altitudo);
        }
    }
    CREDO_AEQUALIS_I32(extra, ZEPHYRUM);
}

interior vacuum
_probare_usum (
    CredoContextus* c)
{
                Loquela  l;
        TabulaPixelorum  t = _tabula(pixela);
    constans DictumLocus* q;
                    i32  k;
                    s32  x;
                    s32  y;
                    i32  latitudo;
                    i32  altitudo;
                    i32  mali = ZEPHYRUM;

    CREDO_VERUM(loquela_initiare(&l, fons, c->piscina));
    CREDO_VERUM(loquela_dicere(&l, dicta.lineae[ZEPHYRUM].textus,
        dicta.verba, dicta.verborum, LATITUDO, ALTITUDO));
    loquela_gradui(&l, D);
    CREDO_FALSUM(loquela_finita(&l));
    /* verbum medio dicto inventum: litterae dictae manent */
    CREDO_VERUM(loquela_dicere(&l, dicta.lineae[ZEPHYRUM].textus,
        dicta.verba, dicta.verborum, LATITUDO, ALTITUDO));
    CREDO_AEQUALIS_I32((i32)l.tempus, D);
    CREDO_VERUM(loquela_mutata(&l, L, L));
    loquela_pingere(&l, &t, L, L);
    CREDO_FALSUM(loquela_mutata(&l, L, L));
    CREDO_VERUM(loquela_mutata(&l, L, LI));
    loquela_gradui(&l, M);
    CREDO_VERUM(loquela_mutata(&l, L, L));
    CREDO_VERUM(loquela_finita(&l));

    /* bulla ubique intra schirmum */
    per (y = -CC; y < DCCC; y += L)
    {
        per (x = -CCC; x < MD; x += LXX)
        {
            loquela_pingere(&l, &t, x, y);
            mali += l.bulla.x < ZEPHYRUM || l.bulla.y < ZEPHYRUM
                || l.bulla.x + (s32)l.bulla.latitudo > (s32)LATITUDO
                || l.bulla.y + (s32)l.bulla.altitudo > (s32)ALTITUDO
                ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);

    /* mus in medio verbi cuiusque id invenit */
    per (k = ZEPHYRUM; k < l.dictum.locorum; k++)
    {
        q = &l.dictum.loci[k];
        CREDO_VERUM(loquela_locus(&l, l.dictum_x + q->x
            + (s32)q->latitudo / II, l.dictum_y + q->y
            + (s32)q->altitudo / II) == q);
    }
    CREDO_NIHIL(loquela_locus(&l, l.bulla.x, l.bulla.y));
    _probare_aream(&l);

    CREDO_VERUM(loquela_dicere(&l, dicta.lineae[I].textus, dicta.verba,
        dicta.verborum, CLX, XC));
    CREDO_AEQUALIS_I32((i32)l.tempus, ZEPHYRUM);
    loquela_complere(&l);
    t.latitudo  = CLX;
    t.altitudo  = XC;
    loquela_pingere(&l, &t, LXXX, XL);
    loquela_claudere(&l);
    CREDO_VERUM(loquela_mutata(&l, LXXX, XL));
    loquela_pingere(&l, &t, LXXX, XL);
    CREDO_FALSUM(loquela_mutata(&l, LXXX, XL));
    CREDO_FALSUM(loquela_area(&l, &x, &y, &latitudo, &altitudo));
    CREDO_VERUM(loquela_finita(&l));
    loquela_destruere(&l);
    CREDO_FALSUM(loquela_initiare(&l, dicta.lineae[ZEPHYRUM].textus,
        c->piscina));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pictura", _probare_picturam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _probare_usum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    Piscina* p = piscina_generare_dynamicum("probatio_loquela", M * M);
        i32  mala;
        s32  exitus;

    fons = filum_legere_totum(SEDES "iaponica.otf", p);
    si (!dicta_tabulam_legere(&dicta, filum_legere_totum(
        SEDES "verba.tsv", p), filum_legere_totum(SEDES "dicta.tsv",
        p), &mala, p))
    {
        fprintf(stderr, "fixa desunt: " SEDES "\n");
        redde I;
    }
    exitus = credo_suitam_currere("loquela", SECTIONES);
    piscina_destruere(p);
    redde exitus;
}
