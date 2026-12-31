/* probatio_dictum.c - dispositio dictorum: verba, lectiones, glossae,
 * lineae; et tabulae ex quibus dicta veniunt */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "dicta_tabula.h"
#include "dictum.h"
#include "filum.h"
#include "fusura.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define SEDES  "linguae/iaponica/"
#define P      ((s32)ATRAMENTUM_PIXELUM)

hic_manens      Fusura fons;
hic_manens DictaTabula tabula;

interior chorda
_ch (
    constans character* textus)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)textus;
    c.mensura  = (i32)strlen(textus);
    redde c;
}

interior DictumForma
_forma (
    i32 latitudo)
{
    DictumForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.fons              = &fons;
    f.fons_glossae      = &fons;
    f.pixela            = XXXII;
    f.pixela_lectionis  = XIV;
    f.pixela_glossae    = XVII;
    f.latitudo          = latitudo;
    redde f;
}

interior vacuum
_omnia_invenire (
    b32 inventa)
{
    i32 k;

    per (k = ZEPHYRUM; k < tabula.verborum; k++)
    {
        tabula.verba[k].inventum = inventa;
    }
}

interior b32
_componere (
                Dictum* d,
    constans character* textus,
                   i32  latitudo,
               Piscina* piscina)
{
    DictumForma f = _forma(latitudo);

    redde dictum_componere(d, _ch(textus), tabula.verba,
        tabula.verborum, &f, piscina);
}

interior i32
_numerare (
    constans Dictum* d,
                i32  genus)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < d->glypharum; k++)
    {
        n += d->glyphae[k].genus == genus ? I : ZEPHYRUM;
    }
    redde n;
}

/* octetus ubi linea @linea incipit (glypha prima eius) */
interior i32
_initium_lineae (
    constans Dictum* d,
                i32  linea)
{
    s32 y      = -I;
    i32 n      = ZEPHYRUM;
    i32 prior  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < d->glypharum; k++)
    {
        constans DictumGlypha* g = &d->glyphae[k];

        si (g->genus != DICTUM_SCRIPTURA)
        {
            perge;
        }
        si (g->y != y)
        {
            si (n == linea)
            {
                redde prior;
            }
            n++;
            y = g->y;
        }
        prior = g->finis;
    }
    redde d->nudus.mensura;
}

interior vacuum
_probare_tabulam (
    CredoContextus* c)
{
    DictaTabula t;
            i32 mala;

    CREDO_AEQUALIS_I32(tabula.verborum, XLII);
    CREDO_AEQUALIS_I32(tabula.linearum, VII);
    CREDO_VERUM(chorda_aequalis(tabula.verba[XIII].sensus,
        _ch("high; expensive")));
    CREDO_AEQUALIS_S32(dicta_verbum_invenire(&tabula, _ch("antrum")),
        VII);
    CREDO_AEQUALIS_S32(dicta_verbum_invenire(&tabula, _ch("antru")),
        -I);
    /* commentum, linea vacua, CRLF, sine LF in fine */
    CREDO_VERUM(dicta_tabulam_legere(&t, _ch("# x\n\na\tb\r\nc\t"),
        _ch(""), &mala, c->piscina));
    CREDO_AEQUALIS_I32(t.verborum, II);
    CREDO_VERUM(chorda_aequalis(t.verba[ZEPHYRUM].sensus, _ch("b")));
    CREDO_AEQUALIS_I32(t.verba[I].sensus.mensura, ZEPHYRUM);
    CREDO_FALSUM(dicta_tabulam_legere(&t, _ch("a\tb\n"),
        _ch("c\td\ne\n"), &mala, c->piscina));
    CREDO_AEQUALIS_I32(mala, III);
}

interior vacuum
_probare_notas (
    CredoContextus* c)
{
    Dictum d;

    _omnia_invenire(FALSUM);
    /* [corvus|カラス]の[|下|した] */
    CREDO_VERUM(_componere(&d, "[corvus|\xE3\x82\xAB\xE3\x83\xA9\xE3"
        "\x82\xB9]\xE3\x81\xAE[|\xE4\xB8\x8B|\xE3\x81\x97\xE3\x81\x9F]",
        M, c->piscina));
    CREDO_AEQUALIS_I32(d.nudus.mensura, XV);
    CREDO_AEQUALIS_I32(d.locorum, II);
    CREDO_AEQUALIS_I32(d.linearum, I);
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_SCRIPTURA), V);
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_LECTIO), II);
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_GLOSSA), ZEPHYRUM);
    CREDO_AEQUALIS_S32(d.loci[ZEPHYRUM].verbum, VI);
    CREDO_AEQUALIS_S32(d.loci[I].verbum, -I);
    CREDO_AEQUALIS_S32(d.loci[ZEPHYRUM].x, ZEPHYRUM);
    CREDO_AEQUALIS_I32(d.loci[ZEPHYRUM].latitudo, XCVI);
    CREDO_AEQUALIS_S32(d.loci[I].x, CXXVIII);
    CREDO_FALSUM(d.totum_notum);
    tabula.verba[VI].inventum = VERUM;
    CREDO_VERUM(_componere(&d, "[corvus|x][|y|z]", M, c->piscina));
    CREDO_VERUM(d.totum_notum);
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_GLOSSA), IV);

    /* [emere|買います|かいます]: sola か supra */
    CREDO_VERUM(_componere(&d, "[emere|\xE8\xB2\xB7\xE3\x81\x84\xE3\x81"
        "\xBE\xE3\x81\x99|\xE3\x81\x8B\xE3\x81\x84\xE3\x81\xBE\xE3\x81"
        "\x99]", M, c->piscina));
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_LECTIO), I);
    CREDO_AEQUALIS_I32(d.latitudo, CXXVIII);
    /* lectio tota eadem: nulla supra */
    CREDO_VERUM(_componere(&d, "[a|\xE3\x81\x8B|\xE3\x81\x8B]", M,
        c->piscina));
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_LECTIO), ZEPHYRUM);

    /* formae malae aut nudae */
    CREDO_FALSUM(_componere(&d, "a[b|c", M, c->piscina));
    CREDO_VERUM(_componere(&d, "", M, c->piscina));
    CREDO_AEQUALIS_I32(d.linearum, ZEPHYRUM);
    CREDO_VERUM(_componere(&d, "[]", M, c->piscina));
    CREDO_VERUM(_componere(&d, "[glans]", M, c->piscina));
    CREDO_AEQUALIS_I32(d.nudus.mensura, V);
    CREDO_AEQUALIS_S32(d.loci[ZEPHYRUM].verbum, VIII);
}

/* linea eadem manet quodcumque verbum invenitur; glossae se non
 * tangunt; nihil extra latitudinem */
interior vacuum
_probare_stabilitatem (
    CredoContextus* c)
{
    i32 l;
    i32 latitudo;
    i32 motae     = ZEPHYRUM;
    i32 tactae    = ZEPHYRUM;
    i32 exeuntes  = ZEPHYRUM;

    per (l = ZEPHYRUM; l < tabula.linearum; l++)
    {
        per (latitudo = CC; latitudo < DCC; latitudo += XIII)
        {
            DictumForma f = _forma(latitudo);
                 Dictum clausa;
                 Dictum aperta;
                    i32 j = ZEPHYRUM;
                    i32 k;
                    s32 y      = -I;
                    s32 finis  = -I;
                    i32 verbi  = ZEPHYRUM;

            _omnia_invenire(FALSUM);
            motae += dictum_componere(&clausa,
                tabula.lineae[l].textus, tabula.verba, tabula.verborum,
                &f, c->piscina) ? ZEPHYRUM : I;
            _omnia_invenire(VERUM);
            motae += dictum_componere(&aperta,
                tabula.lineae[l].textus, tabula.verba, tabula.verborum,
                &f, c->piscina) ? ZEPHYRUM : I;
            motae += clausa.latitudo != aperta.latitudo
                || clausa.altitudo != aperta.altitudo ? I : ZEPHYRUM;
            exeuntes += aperta.latitudo > latitudo ? I : ZEPHYRUM;
            per (k = ZEPHYRUM; k < aperta.glypharum; k++)
            {
                constans DictumGlypha* g = &aperta.glyphae[k];

                si (g->genus == DICTUM_GLOSSA)
                {
                    /* verbum novum eadem linea: spatium inter */
                    si (   g->y == y && g->finis != verbi && g->x
                        < finis + P * II)
                    {
                        tactae++;
                    }
                    y         = g->y;
                    verbi     = g->finis;
                    finis     = g->x;
                    exeuntes  += g->x < ZEPHYRUM ? I : ZEPHYRUM;
                    perge;
                }
                motae += j >= clausa.glypharum
                    || memcmp(g, &clausa.glyphae[j], magnitudo(*g))
                        != ZEPHYRUM ? I : ZEPHYRUM;
                j++;
            }
            motae += j != clausa.glypharum ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(motae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(tactae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(exeuntes, ZEPHYRUM);
}

/* rupturae ad locutiones: verbum particulas suas tenet */
interior vacuum
_probare_lineas (
    CredoContextus* c)
{
    Dictum d;

    _omnia_invenire(VERUM);
    /* どんぐり24個です。|買いますか。 */
    CREDO_VERUM(_componere(&d, "[glans|\xE3\x81\xA9\xE3\x82\x93\xE3\x81"
        "\x90\xE3\x82\x8A]24[|\xE5\x80\x8B|\xE3\x81\x93]\xE3\x81\xA7"
        "\xE3\x81\x99\xE3\x80\x82[emere|\xE8\xB2\xB7\xE3\x81\x84\xE3"
        "\x81\xBE\xE3\x81\x99|\xE3\x81\x8B\xE3\x81\x84\xE3\x81\xBE\xE3"
        "\x81\x99]\xE3\x81\x8B\xE3\x80\x82", CDXXX, c->piscina));
    CREDO_AEQUALIS_I32(d.linearum, II);
    CREDO_AEQUALIS_I32(_initium_lineae(&d, I), XXVI);
    CREDO_AEQUALIS_I32(d.loci[II].linea, I);
    CREDO_AEQUALIS_S32(d.loci[II].x, ZEPHYRUM);
    /* angustissima: vi rumpitur, nihil perit */
    CREDO_VERUM(_componere(&d, "abc def\nghi", I, c->piscina));
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_SCRIPTURA), IX);
    CREDO_AEQUALIS_I32(d.linearum, IX);
    CREDO_VERUM(_componere(&d, "abc def\nghi", M, c->piscina));
    CREDO_AEQUALIS_I32(d.linearum, II);
}

/* sinistrorsum: imago speculi, glypha prima dextra */
interior vacuum
_probare_sinistrorsum (
    CredoContextus* c)
{
    DictumForma f = _forma(CCC);
         Dictum d;
         Dictum e;

    _omnia_invenire(VERUM);
    CREDO_VERUM(dictum_componere(&d, _ch("ab [glans|cd]"),
        tabula.verba, tabula.verborum, &f, c->piscina));
    f.sinistrorsum = VERUM;
    CREDO_VERUM(dictum_componere(&e, _ch("ab [glans|cd]"),
        tabula.verba, tabula.verborum, &f, c->piscina));
    CREDO_AEQUALIS_I32(d.glypharum, e.glypharum);
    CREDO_VERUM(e.glyphae[ZEPHYRUM].x > e.glyphae[I].x);
    CREDO_VERUM(e.glyphae[ZEPHYRUM].x > CCL * P);
    /* pixela integra: rotundatio unum differre potest */
    CREDO_VERUM(e.loci[ZEPHYRUM].x + (s32)e.loci[ZEPHYRUM].latitudo
        + d.loci[ZEPHYRUM].x >= (s32)CCC - I);
    CREDO_VERUM(e.loci[ZEPHYRUM].x + (s32)e.loci[ZEPHYRUM].latitudo
        + d.loci[ZEPHYRUM].x <= (s32)CCC);
}

/* soni: discendo nihil movetur; in zona supra litteras nec inter se
 * nec lectiones tangunt */
interior vacuum
_probare_sonos (
    CredoContextus* c)
{
      KanaScita nulla;
      KanaScita omnia;
            i32 l;
            i32 latitudo;
            i32 k;
            i32 motae     = ZEPHYRUM;
            i32 tactae    = ZEPHYRUM;
            i32 sonantes  = ZEPHYRUM;
         Dictum d;
    DictumForma forma;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    memset(&omnia, 0xFF, magnitudo(omnia));
    _omnia_invenire(VERUM);
    per (l = ZEPHYRUM; l < tabula.linearum; l++)
    {
        per (latitudo = CC; latitudo < DCC; latitudo += XIII)
        {
            Dictum a;
            Dictum b;
               i32 j = ZEPHYRUM;

            forma                 = _forma(latitudo);
            forma.pixela_soni     = XIII;
            forma.soni_lectionis  = (latitudo & I) != ZEPHYRUM;
            forma.kana            = &nulla;
            motae += dictum_componere(&a, tabula.lineae[l].textus,
                tabula.verba, tabula.verborum, &forma, c->piscina)
                ? ZEPHYRUM : I;
            forma.kana = &omnia;
            motae += dictum_componere(&b, tabula.lineae[l].textus,
                tabula.verba, tabula.verborum, &forma, c->piscina)
                ? ZEPHYRUM : I;
            motae += a.latitudo != b.latitudo || a.altitudo
                != b.altitudo || a.sonorum != b.sonorum ? I : ZEPHYRUM;
            per (k = ZEPHYRUM; k < b.glypharum; k++)
            {
                constans DictumGlypha* g = &b.glyphae[k];
                                  i32  n;

                si (g->genus < DICTUM_SONUS)
                {
                    motae += j >= a.glypharum || memcmp(g,
                        &a.glyphae[j], magnitudo(*g)) != ZEPHYRUM ? I
                        : ZEPHYRUM;
                    j++;
                    perge;
                }
                /* glyphae zonae eiusdem se non tegunt */
                sonantes++;
                per (n = ZEPHYRUM; n < b.glypharum; n++)
                {
                    constans DictumGlypha* h = &b.glyphae[n];

                    tactae += n != k && h->y == g->y && h->x >= g->x
                        && h->x < g->x + III * P ? I : ZEPHYRUM;
                }
            }
            motae += j != a.glypharum ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_I32(motae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(tactae, ZEPHYRUM);
    CREDO_VERUM(sonantes > M);

    /* ここは{wa}: sonus notatus, in textu nudo nihil relinquit */
    forma              = _forma(M);
    forma.pixela_soni  = XIII;
    forma.kana         = &omnia;
    CREDO_VERUM(dictum_componere(&d, _ch("\xE3\x81\x93\xE3\x81\xAF"
        "{wa}[a|\xE3\x81\xAF{wa}\xE3\x81\xAF]"), NIHIL, ZEPHYRUM,
        &forma, c->piscina));
    CREDO_AEQUALIS_I32(d.nudus.mensura, XII);
    CREDO_AEQUALIS_I32(d.sonorum, IV);
    CREDO_VERUM(chorda_aequalis(d.soni[I].sonus, _ch("wa")));
    CREDO_VERUM(chorda_aequalis(d.soni[II].sonus, _ch("wa")));
    CREDO_VERUM(chorda_aequalis(d.soni[III].sonus, _ch("ha")));
    CREDO_AEQUALIS_S32(d.soni[I].x, XXXII);
    /* は ignota: notatus quoque tacet */
    forma.kana = &nulla;
    CREDO_VERUM(dictum_componere(&d, _ch("\xE3\x81\xAF{wa}"), NIHIL,
        ZEPHYRUM, &forma, c->piscina));
    CREDO_AEQUALIS_I32(_numerare(&d, DICTUM_SONUS), ZEPHYRUM);
    CREDO_VERUM(d.soni[ZEPHYRUM].ignotum >= ZEPHYRUM);
    CREDO_FALSUM(dictum_componere(&d, _ch("a{b"), NIHIL, ZEPHYRUM,
        &forma, c->piscina));
}

/* octeti fortuiti: nihil frangitur, glyphae intra fines */
interior vacuum
_probare_quodlibet (
    CredoContextus* c)
{
    hic_manens constans character SIGNA[] =
        "[]||[]{} a9\n\xE3\x81\xA3\xE3\x82\x83\xE3\x81\x8B\xE3\x80\x82\xFF\x80\xD7\x90glans";
     Piscina* p     = piscina_generare_dynamicum("quodlibet", M * M);
         i32  sors  = 0x2545F491u;
         i32  n;
         i32  boni = ZEPHYRUM;
         i32  mali = ZEPHYRUM;
   KanaScita  scita;

    memset(&scita, 0xFF, magnitudo(scita));
    _omnia_invenire(VERUM);
    per (n = ZEPHYRUM; n < XX * M; n++)
    {
          character textus[LXIV];
             Dictum d;
        DictumForma f = _forma(n % CCC);
             chorda t;
                i32 k;

        t.datum    = (i8*)textus;
        t.mensura  = n % LXIV;
        per (k = ZEPHYRUM; k < t.mensura; k++)
        {
            sors       ^= sors << XIII;
            sors       ^= sors >> XVII;
            sors       ^= sors << V;
            textus[k]  = SIGNA[sors % (magnitudo(SIGNA) - I)];
        }
        f.sinistrorsum    = (n & I) != ZEPHYRUM;
        f.kana            = &scita;
        f.pixela_soni     = XIII;
        f.soni_lectionis  = VERUM;
        piscina_vacare(p);
        si (dictum_componere(&d, t, tabula.verba, tabula.verborum, &f,
            p))
        {
            boni++;
            mali += d.nudus.mensura > t.mensura ? I : ZEPHYRUM;
        }
    }
    piscina_destruere(p);
    (vacuum)c;
    CREDO_VERUM(boni > M);
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula", _probare_tabulam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "notae", _probare_notas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stabilitas", _probare_stabilitatem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lineae", _probare_lineas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sinistrorsum", _probare_sinistrorsum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "soni", _probare_sonos, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quodlibet", _probare_quodlibet, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    Piscina* p = piscina_generare_dynamicum("probatio_dictum", M * M);
     chorda  f = filum_legere_totum(SEDES "iaponica.otf", p);
        i32  mala;
        s32  exitus;

    si (   fusura_aperire(&fons, f.datum, f.mensura, ZEPHYRUM)
           != FUSURA_BONA
        || !dicta_tabulam_legere(&tabula, filum_legere_totum(
            SEDES "verba.tsv", p), filum_legere_totum(SEDES "dicta.tsv",
            p), &mala, p))
    {
        fprintf(stderr, "fixa desunt: " SEDES "\n");
        redde I;
    }
    exitus = credo_suitam_currere("dictum", SECTIONES);
    piscina_destruere(p);
    redde exitus;
}
