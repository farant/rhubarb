/* probatio_scidularium.c - folia vertuntur, indices leguntur, facies
 * scidularum componuntur (sine fenestra) */
#include "latina.h"
#include "bibliotheca_rerum.h"
#include "lectiones.h"
#include "chorda.h"
#include "credo.h"
#include "piscina.h"
#include "scidularium_imago.h"
#include "scidularium_index.h"
#include "scidularium_liber.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define FOLIA   VI
#define GRADUS  (1.0f / 60.0f)

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

/* quaeque scaena: folia in ordine, intra fines, supra tabulam */
interior b32
_sanum (
    constans Liber* l)
{
    LiberPunctum p[LIBRI_CURVAE_PUNCTA];
             i32 k;
             i32 j;

    per (k = ZEPHYRUM; k < l->foliorum; k++)
    {
        f32 v;

        si (   !(l->folia[k].positio >= 0.0f)
            || !(l->folia[k].positio <= 1.0f)
            || (k > ZEPHYRUM && l->folia[k].positio
                > l->folia[k - I].positio + 0.0001f))
        {
            redde FALSUM;
        }
        per (v = -1.0f; v < 1.5f; v += 1.0f)
        {
            liber_curva(l, k, v, p);
            per (j = ZEPHYRUM; j < LIBRI_CURVAE_PUNCTA; j++)
            {
                si (   !(p[j].y > 0.2f) || !(_abs(p[j].dx * p[j].dx
                    + p[j].dy * p[j].dy - 1.0f) < 0.001f))
                {
                    redde FALSUM;
                }
            }
        }
    }
    redde VERUM;
}

/* donec quiescat; redde quadra, 0 si insanum aut sine fine */
interior i32
_quiescere (
    Liber* l)
{
    i32 k;

    per (k = I; k < 1200u; k++)
    {
        liber_gradi(l, GRADUS);
        si (!_sanum(l))
        {
            redde ZEPHYRUM;
        }
        si (liber_quiescit(l))
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_sectio_versio (
    CredoContextus* c)
{
    Liber l;
      i32 quadra;
      i32 cadentia = ZEPHYRUM;
      i32 k;

    (vacuum)c;
    CREDO_GRADUS("liber clausus aperitur, tegumentum sonat");
    CREDO_FALSUM(liber_initiare(&l, ZEPHYRUM));
    CREDO_FALSUM(liber_initiare(&l, LIBRI_FOLIA_MAXIMA + I));
    CREDO_NECESSE(liber_initiare(&l, FOLIA));
    CREDO_VERUM(liber_quiescit(&l));
    liber_petere(&l, ZEPHYRUM);
    CREDO_FALSUM(liber_quiescit(&l));
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.eventuum == I && l.eventus[ZEPHYRUM].genus
        == LIBRI_EVENTUS_TEGUMENTUM);

    CREDO_GRADUS("folium unum: inter tertiam et duas secundas partes");
    l.eventuum = ZEPHYRUM;
    liber_petere(&l, I);
    quadra = _quiescere(&l);
    CREDO_VERUM(quadra > XX && quadra < LX);
    CREDO_VERUM(l.folia[ZEPHYRUM].positio == 1.0f);
    CREDO_VERUM(l.folia[I].positio == 0.0f);
    CREDO_VERUM(l.eventuum == II && l.eventus[ZEPHYRUM].genus
        == LIBRI_EVENTUS_VERTITUR && l.eventus[I].genus
        == LIBRI_EVENTUS_CADIT);

    CREDO_GRADUS("plura simul in aere, et in medio conversa");
    l.eventuum = ZEPHYRUM;
    liber_petere(&l, FOLIA);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        liber_gradi(&l, GRADUS);
        CREDO_NECESSE(_sanum(&l));
    }
    liber_petere(&l, II);
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.folia[I].positio == 1.0f);
    CREDO_VERUM(l.folia[II].positio == 0.0f);
    per (k = ZEPHYRUM; k < l.eventuum; k++)
    {
        cadentia += l.eventus[k].genus == LIBRI_EVENTUS_CADIT ? I
            : ZEPHYRUM;
    }
    CREDO_VERUM(cadentia >= I);

    CREDO_GRADUS("clauditur: folia redeunt, deinde tegumentum");
    liber_claudere(&l);
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.tegumentum == 0.0f && l.folia[ZEPHYRUM].positio
        == 0.0f);

    CREDO_GRADUS("quadrum longum idem finit");
    liber_petere(&l, III);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        liber_gradi(&l, 0.25f);
        CREDO_NECESSE(_sanum(&l));
    }
    CREDO_VERUM(liber_quiescit(&l));
}

interior vacuum
_sectio_manus (
    CredoContextus* c)
{
    Liber l;
      i32 k;

    (vacuum)c;
    CREDO_NECESSE(liber_initiare(&l, FOLIA));
    CREDO_GRADUS("clausum prehendi non potest, nec quod deest");
    CREDO_FALSUM(liber_prehendere(&l, VERUM, VERUM));
    liber_ponere(&l, ZEPHYRUM, VERUM);
    CREDO_FALSUM(liber_prehendere(&l, FALSUM, VERUM));
    liber_ponere(&l, FOLIA, VERUM);
    CREDO_FALSUM(liber_prehendere(&l, VERUM, VERUM));

    CREDO_GRADUS("folium manum sequitur et in ea manet");
    liber_ponere(&l, II, VERUM);
    CREDO_NECESSE(liber_prehendere(&l, VERUM, VERUM));
    CREDO_FALSUM(liber_prehendere(&l, FALSUM, VERUM));
    per (k = ZEPHYRUM; k < LX; k++)
    {
        liber_trahere(&l, 0.3f);
        liber_gradi(&l, GRADUS);
        CREDO_NECESSE(_sanum(&l));
    }
    CREDO_VERUM(_abs(l.folia[II].positio - 0.3f) < 0.01f);
    CREDO_FALSUM(liber_quiescit(&l));

    CREDO_GRADUS("lente demissum redit");
    liber_demittere(&l);
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.apertura == II && l.folia[II].positio == 0.0f);

    CREDO_GRADUS("iactum transit etsi medium non attigit");
    CREDO_NECESSE(liber_prehendere(&l, VERUM, FALSUM));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        liber_trahere(&l, (f32)k * 0.035f);
        liber_gradi(&l, GRADUS);
    }
    CREDO_VERUM(l.folia[II].positio < 0.5f);
    liber_demittere(&l);
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.apertura == III);

    CREDO_GRADUS("ex sinistra retro");
    CREDO_NECESSE(liber_prehendere(&l, FALSUM, VERUM));
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        liber_trahere(&l, 0.1f);
        liber_gradi(&l, GRADUS);
    }
    liber_demittere(&l);
    CREDO_VERUM(_quiescere(&l) > ZEPHYRUM);
    CREDO_VERUM(l.apertura == II);
}

interior vacuum
_sectio_loci (
    CredoContextus* c)
{
    Liber l;
      f32 s0;
      f32 s1;
      f32 z0;
      f32 z1;
      i32 k;

    (vacuum)c;
    CREDO_NECESSE(liber_initiare(&l, FOLIA));
    liber_ponere(&l, I, VERUM);

    CREDO_GRADUS("loculi intra folium, sinister a sinistra");
    per (k = ZEPHYRUM; k < LIBRI_LOCULI * II; k++)
    {
        liber_loculus(k >= LIBRI_LOCULI, k % LIBRI_LOCULI, &s0, &s1,
            &z0, &z1);
        CREDO_VERUM(s0 > 1.4f && s1 < LIBRI_FOLII_LATITUDO
            && z0 > -LIBRI_FOLII_DIMIDIUM && z1
            < LIBRI_FOLII_DIMIDIUM);
    }
    liber_loculus(VERUM, ZEPHYRUM, &s0, &s1, &z0, &z1);
    CREDO_VERUM(liber_punctum(&l, ZEPHYRUM, s0, z0).x
        < liber_punctum(&l, ZEPHYRUM, 2.0f, z0).x);
    CREDO_VERUM(liber_punctum(&l, I, 10.0f, 0.0f).x > 5.0f);

    CREDO_GRADUS("electio trans dorsum et trans marginem");
    k = liber_locum_accommodare(&l, ZEPHYRUM);
    CREDO_VERUM(k == VIII);
    CREDO_VERUM(liber_locum_movere(&l, VIII, -1, ZEPHYRUM) == V);
    CREDO_VERUM(liber_locum_movere(&l, VIII, ZEPHYRUM, 1) == X);
    k = liber_locum_movere(&l, XI, 1, ZEPHYRUM);
    CREDO_VERUM(k == XIV && l.apertura == II);
    k = liber_locum_movere(&l, k, -1, ZEPHYRUM);
    CREDO_VERUM(k == XI && l.apertura == I);
    liber_ponere(&l, ZEPHYRUM, VERUM);
    CREDO_VERUM(liber_locum_movere(&l, ZEPHYRUM, -1, ZEPHYRUM)
        == ZEPHYRUM);
    liber_ponere(&l, FOLIA, VERUM);
    k = FOLIA * VIII - I;
    CREDO_VERUM(liber_locus_patet(&l, k));
    CREDO_VERUM(liber_locum_movere(&l, k, 1, ZEPHYRUM) == k);
}

interior b32
_recusatur (
               Piscina* piscina,
    constans character* corpus,
    constans character* causa)
{
    ScidulariumIndex* index  = (ScidulariumIndex*)piscina_allocare(
        piscina, magnitudo(ScidulariumIndex));
            character textus[1024];

    strcpy(textus, "<scidularium lingua=\"x\" titulus=\"X\" fons=\"f\""
        " folia=\"1\" corium=\"0 0 0\" charta=\"1 1 1\">");
    strcat(textus, corpus);
    strcat(textus, "</scidularium>");
    si (scidularium_indicem_ex_textu(index, chorda_ex_literis(textus,
        piscina), piscina))
    {
        imprimere("acceptum: %s\n", corpus);
        redde FALSUM;
    }
    si (!strstr(index->causa, causa))
    {
        imprimere("causa alia: %s\n", index->causa);
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    ScidulariumIndex* latina   = (ScidulariumIndex*)piscina_allocare(
        c->piscina, magnitudo(ScidulariumIndex));
    ScidulariumIndex* iaponica = (ScidulariumIndex*)piscina_allocare(
        c->piscina, magnitudo(ScidulariumIndex));
     constans Scidula* s;
            character  via[SCIDULARII_VIA];
                  i32  p;
                  i32  k;

    CREDO_GRADUS("indices leguntur");
    si (   !scidularium_indicem_legere(latina, "scidulae/latina.stml",
            c->piscina)
        || !scidularium_indicem_legere(iaponica,
            "scidulae/iaponica.stml", c->piscina))
    {
        imprimere("%s %s\n", latina->causa, iaponica->causa);
        CREDO_CULPA("index non legitur");
        redde;
    }
    s = scidularium_scidula(latina, ZEPHYRUM);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_LITERAE_AEQUALES(s->id, "malum");
    CREDO_NIHIL(scidularium_scidula(latina, latina->paginarum * IV));

    CREDO_GRADUS("ordo thematum et verborum in ambobus idem");
    CREDO_VERUM(latina->paginarum == iaponica->paginarum);
    per (p = ZEPHYRUM; p < latina->paginarum; p++)
    {
        CREDO_LITERAE_AEQUALES(latina->themata[p],
            iaponica->themata[p]);
        per (k = ZEPHYRUM; k < SCIDULARII_LOCULI; k++)
        {
            CREDO_LITERAE_AEQUALES(latina->loculi[p][k].id,
                iaponica->loculi[p][k].id);
        }
    }

    CREDO_GRADUS("Cambrica: verba eadem, sensus idem, dictum verbum "
        "suum continet");
    si (!scidularium_indicem_legere(iaponica, "scidulae/cambrica.stml",
        c->piscina))
    {
        imprimere("%s\n", iaponica->causa);
        CREDO_CULPA("index Cambricus non legitur");
        redde;
    }
    CREDO_LITERAE_AEQUALES(iaponica->lingua, "cambrica");
    CREDO_VERUM(latina->paginarum == iaponica->paginarum);
    per (k = ZEPHYRUM; k < latina->paginarum * SCIDULARII_LOCULI; k++)
    {
        constans Scidula* a = scidularium_scidula(latina, k);
        constans Scidula* b = scidularium_scidula(iaponica, k);
               character  nota[XL];

        CREDO_LITERAE_AEQUALES(a->id, b->id);
        CREDO_LITERAE_AEQUALES(a->sensus, b->sensus);
        sprintf(nota, "[%s|", b->id);
        CREDO_VERUM(strncmp(b->forma, b->scriptura,
            strlen(b->scriptura)) == ZEPHYRUM);
        CREDO_VERUM(b->dictum[ZEPHYRUM] == '\0'
            || strstr(b->dictum, nota) != NIHIL);
    }
    CREDO_VERUM(scidularium_indicem_legere(iaponica,
        "scidulae/iaponica.stml", c->piscina));

    CREDO_GRADUS("via picturae ex sensu");
    CREDO_VERUM(scidularium_viam_picturae(latina, s, II, via));
    CREDO_LITERAE_AEQUALES(via, "latina/latin-apple-2.png");
    per (k = ZEPHYRUM; k < iaponica->paginarum * IV; k++)
    {
        s = scidularium_scidula(iaponica, k);
        CREDO_VERUM(s->id[ZEPHYRUM] == '\0'
            || scidularium_viam_picturae(iaponica, s, I, via));
    }

    CREDO_GRADUS("prava recusantur, causa dicta");
    CREDO_VERUM(_recusatur(c->piscina, "<pagina thema=\"a\"/>"
        "<pagina thema=\"b\"/><pagina thema=\"c\"/>", "pagina"));
    CREDO_VERUM(_recusatur(c->piscina, "<pagina thema=\"a\">"
        "<scidula id=\"q\" status=\"rapta\"/></pagina>", "status"));
    CREDO_VERUM(_recusatur(c->piscina, "<pagina thema=\"a\">"
        "<scidula id=\"q\" status=\"inventa\"/></pagina>",
        "scriptura"));
    CREDO_VERUM(_recusatur(c->piscina, "<pagina thema=\"a\">"
        "<scidula id=\"q\" status=\"visa\"/></pagina>", "umbra"));
    CREDO_VERUM(_recusatur(c->piscina, "<pagina thema=\"a\">"
        "<scidula id=\"q\" status=\"visa\" umbra=\"../x.png\"/>"
        "</pagina>", "inside"));
}

/* fontes omnes litteras indicis habent */
interior i32
_runae_desunt (
    constans ScidulariumTypi* typi,
   constans ScidulariumIndex* index)
{
    i32 desunt = ZEPHYRUM;
    i32 locus;

    per (locus = ZEPHYRUM; locus < index->paginarum * IV; locus++)
    {
        constans Scidula* s = scidularium_scidula(index, locus);
                     s32  r[VII];
                     i32  k;

        r[ZEPHYRUM] = scidularii_runa_deest(&typi->lingua,
            s->scriptura);
        r[I]    = scidularii_runa_deest(&typi->lingua, s->forma);
        r[II]   = scidularii_runa_deest(&typi->anglica, s->lectio);
        r[III]  = scidularii_runa_deest(&typi->lingua, s->dictum);
        r[IV]   = scidularii_runa_deest(&typi->anglica, s->sensus);
        r[V]    = scidularii_runa_deest(&typi->anglica,
            s->dicti_sensus);
        r[VI]   = scidularii_runa_deest(&typi->anglica, s->dicti_quis);
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (r[k] != ZEPHYRUM)
            {
                imprimere("%s %s: U+%04X deest (%u)\n", index->lingua,
                    s->id, (insignatus integer)r[k], k);
                desunt++;
            }
        }
    }
    redde desunt;
}

interior vacuum
_sectio_facies (
    CredoContextus* c)
{
     constans character* VIAE[III];
       ScidulariumIndex* index = (ScidulariumIndex*)piscina_allocare(
           c->piscina, magnitudo(ScidulariumIndex));
      ScidulariumTypi* typi  = (ScidulariumTypi*)piscina_allocare(
          c->piscina, magnitudo(ScidulariumTypi));
                   i8* pixela;
                Imago  pictura;
                  i32  k;
     BibliothecaRerum  res;
            character  fons[BIBLIOTHECA_RERUM_VIA_MAXIMA];
                  b32  plenus;

    (vacuum)bibliotheca_rerum_aperire(&res, NIHIL, lectiones_ambitus(
        BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    VIAE[ZEPHYRUM] = "scidulae/latina.stml";
    VIAE[I] = "scidulae/iaponica.stml";
    VIAE[II] = "scidulae/cambrica.stml";
    pixela = (i8*)piscina_allocare(c->piscina, 128u * 192u * IV);
    pictura.latitudo = 90u;
    pictura.altitudo = 120u;
    pictura.pixela    = (i8*)piscina_allocare(c->piscina, 90u * 120u
        * IV);
    per (k = ZEPHYRUM; k < 90u * 120u; k++)
    {
        pictura.pixela[k * IV]        = CC;
        pictura.pixela[k * IV + I]    = XL;
        pictura.pixela[k * IV + II]   = X;
        pictura.pixela[k * IV + III]  = CCLV;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        constans Scidula* s;
                     i32  i;
                     i32  atra   = ZEPHYRUM;
                     i32  aurea  = ZEPHYRUM;
                      i8* p;

        CREDO_NECESSE(scidularium_indicem_legere(index, VIAE[k],
            c->piscina));
        plenus = index->fons_plenus[ZEPHYRUM] == ZEPHYRUM
            || bibliotheca_rerum_invenire(&res,
                BIBLIOTHECA_RERUM_COMMUNIA, index->fons_plenus, NIHIL,
                fons, (i32)magnitudo(fons));
        CREDO_NECESSE(scidularii_typos_aperire(typi, plenus
            && index->fons_plenus[ZEPHYRUM] != ZEPHYRUM ? fons
            : index->fons, "linguae/latina/latina.ttf", c->piscina));
        CREDO_GRADUS("fons omnes litteras habet");
        si (plenus)
        {
            CREDO_VERUM(_runae_desunt(typi, index) == ZEPHYRUM);
        }
        alioquin
        {
            /* fons plenus extra arborem est */
            imprimere("%s: fons plenus deest, litterae non iudicatae\n",
                index->lingua);
        }

        CREDO_GRADUS("frons: pictura non mutata, verbum infra");
        s = scidularium_scidula(index, k == ZEPHYRUM ? IV : k == I
            ? III : V);
        CREDO_VERUM(s->lamina);
        CREDO_NECESSE(scidulae_frontem_componere(typi, index, s,
            &pictura, 128u, pixela, c->piscina));
        p = pixela + (80u * 128u + 64u) * IV;
        CREDO_VERUM(p[ZEPHYRUM] == CC && p[I] == XL && p[II] == X
            && p[III] == CCLV);
        per (i = 165u * 128u; i < 190u * 128u; i++)
        {
            aurea += pixela[i * IV + III] < CXXVII ? I : ZEPHYRUM;
        }
        CREDO_VERUM(aurea > XX);

        CREDO_GRADUS("sine pictura tamen scidula est");
        CREDO_VERUM(scidulae_frontem_componere(typi, index, s, NIHIL,
            128u, pixela, c->piscina));

        CREDO_GRADUS("pictura latior desecatur, non comprimitur");
        {
            Imago lata;
              i32 x;

            lata.latitudo = 120u;
            lata.altitudo = 120u;
            lata.pixela    = (i8*)piscina_allocare(c->piscina, 120u
                * 120u * IV);
            per (i = ZEPHYRUM; i < 120u * 120u; i++)
            {
                x = i % 120u;
                lata.pixela[i * IV]        = x < X || x >= 110u
                    ? ZEPHYRUM : CC;
                lata.pixela[i * IV + I]    = ZEPHYRUM;
                lata.pixela[i * IV + II]   = ZEPHYRUM;
                lata.pixela[i * IV + III]  = CCLV;
            }
            CREDO_NECESSE(scidulae_frontem_componere(typi, index, s,
                &lata, 128u, pixela, c->piscina));
            /* margo V pixelorum; margines atri quindenis absunt */
            CREDO_VERUM(pixela[(80u * 128u + 7u) * IV] == CC);
            CREDO_VERUM(pixela[(80u * 128u + 120u) * IV] == CC);
        }

        CREDO_GRADUS("tergum scriptum");
        CREDO_NECESSE(scidulae_tergum_componere(typi, index, s, 128u,
            pixela, c->piscina));
        per (i = ZEPHYRUM; i < 128u * 192u; i++)
        {
            atra += pixela[i * IV] < CL ? I : ZEPHYRUM;
        }
        CREDO_VERUM(atra > C);
        CREDO_VERUM(scidulae_vacuam_componere(index, &pictura, 128u,
            pixela, c->piscina));
        scidularii_typos_claudere(typi);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "versio", _sectio_versio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manus", _sectio_manus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "facies", _sectio_facies, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scidularium", SECTIONES);
}
