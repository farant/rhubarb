/* probatio_commentarius.c - commentarius quadrorum: causa quadri tardi,
 * plagula, titulus, anulus, unio chartae, effusio, plagulae veteres,
 * et sumptus spatii unius. Quadra vera breviter dormiunt: limites
 * laxi, ne machina onerata probationem frangat.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "commentarius.h"
#include "commentarius_graphum.h"
#include "commentarius_onus.h"
#include "delineare_mandata.h"
#include "opifices.h"
#include "onus_machinae.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define SEDES "build/probatio_commentarius"

interior vacuum
_laborare (
    f64 ms)
{
    f64 pulsus_per_ms = fenestra_tempus_obtinere_frequentiam()
        / 1000.0;
    i64 finis = fenestra_tempus_obtinere_pulsus()
        + (i64)(ms * pulsus_per_ms);

    dum (fenestra_tempus_obtinere_pulsus() < finis)
    {
    }
}

interior Commentarius*
_creare (
               Piscina* piscina,
    constans character* directorium)
{
    CommentariiOptiones o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.ludus        = "Proba/Tio";
    o.directorium  = directorium;
    o.nota         = "suita";
    redde commentarius_creare(&o, piscina);
}

/* @numerus quadra fere 2 ms, spatium "solitum" in quoque */
interior vacuum
_quadra_agere (
    Commentarius* c,
             i32  numerus)
{
    CommentariiLinea* l = commentarius_linea_domini(c);
                 i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        commentarius_quadrum(c);
        commentarius_incipere(l, "solitum");
        _laborare(2.0);
        commentarius_finire(l);
    }
}

interior chorda
_plagulam_legere (
    Commentarius* c,
         Piscina* piscina)
{
    chorda vacua;

    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    redde commentarius_via(c)
        ? filum_legere_totum(commentarius_via(c), piscina) : vacua;
}

interior b32
_continet (
                chorda  textus,
    constans character* acus)
{
    i32 n = (i32)strlen(acus);
    i32 k;

    per (k = ZEPHYRUM; k + n <= textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, acus, (memoriae_index)n)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* longissimum quadrum causae  imputatum; 0.0 si nullum. Machina
 * onerata quadra aliena tarda addit: ergo per titulum, non per locum */
interior f64
_longissimum_causae (
    constans Commentarius* c,
       constans character* titulus)
{
    CommentariiCausa causa;
                 i32 k;

    per (k = ZEPHYRUM; commentarius_causa(c, k, &causa); k++)
    {
        si (strcmp(causa.titulus, titulus) == ZEPHYRUM)
        {
            redde causa.longissimum;
        }
    }
    redde 0.0;
}

interior vacuum
_sectio_causae (
    CredoContextus* credo_contextus)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "probatio_commentarius", 1u << 24);
         Commentarius* c = _creare(piscina, NIHIL);
     CommentariiLinea* l = commentarius_linea_domini(c);
     CommentariiSumma  s;

    (vacuum)credo_contextus;
    CREDO_NON_NIHIL (c);
    CREDO_NIHIL (commentarius_via(c));
    _quadra_agere(c, CC);

    CREDO_GRADUS("spatium interius culpam fert, non exterius");
    commentarius_quadrum(c);
    commentarius_incipere(l, "exterius");
    commentarius_incipere(l, "culpabile");
    _laborare(60.0);
    commentarius_finire(l);
    commentarius_finire(l);
    _quadra_agere(c, XX);

    commentarius_summa(c, &s);
    CREDO_VERUM (s.quadra >= CCXX);
    CREDO_VERUM (s.tarda >= I && s.supra_xxv >= I && s.supra_l >= I);
    CREDO_VERUM (s.longissimum >= 59.0);
    CREDO_VERUM (_longissimum_causae(c, "culpabile")
        >= 59.0);
    CREDO_VERUM (_longissimum_causae(c, "exterius") == 0.0);

    CREDO_GRADUS("tempus sine spatio: non notatum");
    commentarius_quadrum(c);
    _laborare(120.0);
    _quadra_agere(c, XX);
    CREDO_VERUM (_longissimum_causae(c, "non notatum")
        >= 119.0);

    CREDO_GRADUS("exspectatio post opus longum chartae");
    {
        CommentariiTransitus t[II];
                         i32 k;

        per (k = ZEPHYRUM; k < XL; k++)
        {
            commentarius_quadrum(c);
            memset(t, ZEPHYRUM, magnitudo(t));
            /* transitus se tegunt: unio 2 ms, summa 3 ms */
            t[ZEPHYRUM].titulus  = "umbrae";
            t[ZEPHYRUM].initium  = 1000000u;
            t[ZEPHYRUM].finis    = 2500000u;
            t[I].titulus         = "scaena";
            t[I].initium         = 1500000u;
            t[I].finis           = 3000000u;
            commentarius_chartam_addere(c,
                commentarius_quadri_numerus(c), t, II);
            _laborare(2.0);
        }
        commentarius_quadrum(c);
        t[I].finis = 200000000u;
        commentarius_chartam_addere(c, commentarius_quadri_numerus(c),
            t, II);
        commentarius_exspectare(l, "schirmum");
        _laborare(200.0);
        commentarius_finire(l);
        _quadra_agere(c, XX);
    }
    CREDO_VERUM (_longissimum_causae(c, "charta graphica occupata")
        >= 199.0);

    CREDO_GRADUS("pars quae stetit culpam fert dum nemo alius laborat");
    commentarius_quadrum(c);
    commentarius_incipere(l, "stans");
    fenestra_dormire(400000);
    commentarius_finire(l);
    _quadra_agere(c, XX);
    CREDO_VERUM (_longissimum_causae(c, "stans")
        >= 399.0);

    CREDO_GRADUS("machina ab aliis plena: qui stetit innocens est,"
        " qui laboravit non");
    {
        OnusMachinae onus;

        memset(&onus, ZEPHYRUM, magnitudo(onus));
        commentarius_onus_dare(c, &onus);
        onus.totum      = 1000000u;
        onus.occupatum  = 950000u;
        onus.proprium   = 50000u;
        commentarius_onus_dare(c, &onus);
    }
    commentarius_quadrum(c);
    commentarius_incipere(l, "innocens");
    fenestra_dormire(800000);
    commentarius_finire(l);
    _quadra_agere(c, XX);
    CREDO_VERUM (_longissimum_causae(c, "programmata aliena")
        >= 799.0);
    CREDO_VERUM (_longissimum_causae(c, "innocens") == 0.0);
    commentarius_claudere(c);
    piscina_destruere(piscina);
}

nomen structura {
    i32 numerus;
} Ingressus;

interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* p = (constans Ingressus*)ingressus;
                   i32* e = (i32*)piscina_allocare(piscina,
                       magnitudo(i32));

    commentarius_incipere(opificis_linea(contextus), "pars operis");
    _laborare(1.0);
    commentarius_finire(opificis_linea(contextus));
    *e = p->numerus;
    redde e;
}

interior vacuum
_sectio_plagulae (
    CredoContextus* credo_contextus)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "probatio_commentarius", 1u << 24);
        Commentarius* c = _creare(piscina, SEDES);
    CommentariiLinea* l = commentarius_linea_domini(c);
            Opifices* o = opifices_creare(II, piscina);
           Ingressus  ingressus;
     OpificisTessera  tesserae[VI];
              chorda  textus;
                 i32  k;

    (vacuum)credo_contextus;
    CREDO_NON_NIHIL (c);
    CREDO_NON_NIHIL (commentarius_via(c));
    opifices_opus_nominare(o, _opus, "opus probandum");
    opifices_commentarium_ponere(o, c, "fabri");
    _quadra_agere(c, L);
    commentarius_quadrum(c);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        ingressus.numerus  = k;
        tesserae[k]        = opifices_mittere(o, _opus, &ingressus,
            magnitudo(ingressus), MXXIV);
    }
    commentarius_missum(l, 123456u);
    commentarius_numerus(l, "locus", -XLII);
    commentarius_incipere(l, commentarius_titulus(c, "titulus\nfixus"));
    _laborare(50.0);
    commentarius_finire(l);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        (vacuum)opifices_exspectare(o, tesserae[k], ZEPHYRUM);
    }
    _quadra_agere(c, X);

    CREDO_GRADUS("effusio: omnia statim in plagula, aperta inclusa");
    commentarius_incipere(l, "apertum adhuc");
    CREDO_VERUM (commentarius_effundere(c, "charta amissa"));
    textus = _plagulam_legere(c, piscina);
    CREDO_VERUM (_continet(textus, "commentarius 1 _roba__io "));
    CREDO_VERUM (_continet(textus, " suita\n"));
    CREDO_VERUM (_continet(textus, " charta amissa\n"));
    CREDO_VERUM (_continet(textus, " apertum adhuc\n"));
    CREDO_VERUM (_continet(textus, " titulus fixus\n"));
    CREDO_VERUM (_continet(textus, "l 1 fabri 1\n"));
    CREDO_VERUM (_continet(textus, "l 2 fabri 2\n"));
    CREDO_VERUM (_continet(textus, " opus probandum\n"));
    CREDO_VERUM (_continet(textus, " pars operis\n"));
    CREDO_VERUM (_continet(textus, " 123456\n"));
    CREDO_VERUM (_continet(textus, " -42\n"));
    CREDO_VERUM (_continet(textus, "\nd "));
    CREDO_FALSUM (_continet(textus, "\ns quadra"));
    commentarius_finire(l);

    CREDO_GRADUS("ludus post effusionem pergit; finis summam addit");
    _quadra_agere(c, X);
    opifices_destruere(o);
    commentarius_claudere(c);
    textus = _plagulam_legere(c, piscina);
    CREDO_VERUM (_continet(textus, "\ns quadra "));
    CREDO_VERUM (_continet(textus, "\ns causa "));
    CREDO_FALSUM (commentarius_effundere(c, "serum"));

    CREDO_GRADUS("plagulae veteres delentur, alienae manent");
    {
        character via[CCLVI];
              i32 manent = ZEPHYRUM;

        CREDO_VERUM (filum_scribere_literis(SEDES "/alienum.txt",
            "alienum"));
        per (k = ZEPHYRUM; k < L; k++)
        {
            sprintf(via, SEDES "/commentarius-20200101-0000%02u-ludus-"
                "0000.txt", (insignatus integer)k);
            CREDO_VERUM (filum_scribere_literis(via, "vetus"));
        }
        c = _creare(piscina, SEDES);
        commentarius_claudere(c);
        per (k = ZEPHYRUM; k < L; k++)
        {
            sprintf(via, SEDES "/commentarius-20200101-0000%02u-ludus-"
                "0000.txt", (insignatus integer)k);
            manent += filum_existit(via) ? I : ZEPHYRUM;
            (vacuum)filum_delere(via);
        }
        CREDO_VERUM (manent < COMMENTARII_PLAGULAE
            && manent > ZEPHYRUM);
        CREDO_VERUM (filum_existit(SEDES "/alienum.txt"));
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_finium (
    CredoContextus* credo_contextus)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "probatio_commentarius", 1u << 24);
        Commentarius* c;
    CommentariiLinea* l;
    CommentariiSumma  s;
                 i32  k;

    (vacuum)credo_contextus;
    CREDO_GRADUS("sine commentario omnia tacent");
    commentarius_quadrum(NIHIL);
    commentarius_incipere(NIHIL, "x");
    commentarius_exspectare(NIHIL, "x");
    commentarius_numerus(NIHIL, "x", I);
    commentarius_missum(NIHIL, I);
    commentarius_finire(NIHIL);
    commentarius_servare(NIHIL, "x");
    CREDO_FALSUM (commentarius_effundere(NIHIL, "x"));
    CREDO_NIHIL (commentarius_linea_domini(NIHIL));
    CREDO_NIHIL (commentarius_lineam_addere(NIHIL, "x"));
    commentarius_summa(NIHIL, &s);
    CREDO_AEQUALIS_I32 (s.quadra, ZEPHYRUM);
    commentarius_claudere(NIHIL);

    CREDO_GRADUS("spatia nimis alta et finis superflua innocua");
    c = _creare(piscina, NIHIL);
    l = commentarius_linea_domini(c);
    commentarius_quadrum(c);
    per (k = ZEPHYRUM; k < C; k++)
    {
        commentarius_incipere(l, "altum");
    }
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        commentarius_finire(l);
    }
    commentarius_quadrum(c);

    CREDO_GRADUS("lineae plenae: NIHIL");
    per (k = I; k < COMMENTARII_LINEAE_MAXIMAE; k++)
    {
        CREDO_NON_NIHIL (commentarius_lineam_addere(c, "filum"));
    }
    CREDO_NIHIL (commentarius_lineam_addere(c, "filum"));
    commentarius_claudere(c);

    CREDO_GRADUS("anulus circumactus: captura sana, nihil fractum");
    c = _creare(piscina, SEDES);
    l = commentarius_linea_domini(c);
    commentarius_quadrum(c);
    per (k = ZEPHYRUM; k < 300000u; k++)
    {
        commentarius_numerus(l, "multa", (s32)k);
    }
    commentarius_quadrum(c);
    CREDO_VERUM (commentarius_effundere(c, "anulus"));
    CREDO_VERUM (_continet(_plagulam_legere(c, piscina), " 299999\n"));
    commentarius_claudere(c);

    CREDO_GRADUS("onus machinae: crescit");
    {
        OnusMachinae a;
        OnusMachinae b;

        CREDO_VERUM (onus_machinae_legere(&a));
        /* Darwin numeros semel fere in secunda renovat */
        per (k = ZEPHYRUM; k < XL; k++)
        {
            _laborare(120.0);
            CREDO_VERUM (onus_machinae_legere(&b));
            si (b.totum > a.totum)
            {
                frange;
            }
        }
        CREDO_VERUM (b.totum > a.totum);
        CREDO_VERUM (b.occupatum >= a.occupatum);
        CREDO_VERUM (b.proprium > a.proprium);
    }

    CREDO_GRADUS("tempus fili: laborando crescit, dormiendo non");
    {
        f64 ms_per_pulsum  = onus_fili_ms_per_pulsum();
        f64 maxima         = 0.0;
        f64 dormiens;
        i64 ab;

        CREDO_VERUM (ms_per_pulsum > 0.0);
        /* nucleus ab aliis rapi potest: optimum ex pluribus */
        per (k = ZEPHYRUM; k < XX; k++)
        {
            f64 ms;

            ab = onus_fili_pulsus();
            _laborare(10.0);
            ms      = (f64)(onus_fili_pulsus() - ab) * ms_per_pulsum;
            maxima  = ms > maxima ? ms : maxima;
        }
        ab = onus_fili_pulsus();
        fenestra_dormire(100000);
        dormiens = (f64)(onus_fili_pulsus() - ab) * ms_per_pulsum;
        imprimere("tempus fili: ex 10 ms laboris %.2f, ex 100 ms"
            " somni %.2f\n", maxima, dormiens);
        CREDO_VERUM (maxima > 7.0 && maxima < 13.0);
        CREDO_VERUM (dormiens < 10.0);
    }

    CREDO_GRADUS("onus per operarium lectum in commentarium venit");
    {
        CommentariusOnus  onus;
                Opifices* o      = opifices_creare(I, piscina);
                     b32  venit  = FALSUM;

        memset(&onus, ZEPHYRUM, magnitudo(onus));
        c = _creare(piscina, SEDES);
        commentarius_onus_curare(&onus, c, NIHIL);
        CREDO_VERUM (onus.tessera == ZEPHYRUM);
        /* Darwin iterum: usque ad quinque fere secundas */
        per (k = ZEPHYRUM; k < CL && !venit; k++)
        {
            commentarius_quadrum(c);
            commentarius_onus_curare(&onus, c, o);
            _laborare(33.0);
            si (k % X == IX)
            {
                (vacuum)commentarius_effundere(c, "onus");
                venit = _continet(_plagulam_legere(c, piscina),
                    "onus proprium");
            }
        }
        CREDO_VERUM (venit);
        opifices_destruere(o);
        commentarius_claudere(c);
    }
    piscina_destruere(piscina);
}

/* non limes strictus: numerus editur, et sola ruina recusatur */
interior vacuum
_sectio_sumptus (
    CredoContextus* credo_contextus)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "probatio_commentarius", 1u << 24);
        Commentarius* c                = _creare(piscina, NIHIL);
    CommentariiLinea* l                = commentarius_linea_domini(c);
                 f64  minimum          = 1.0e9;
                 f64  minimum_nullius  = 1.0e9;
                 i32  j;
                 i32  k;

    (vacuum)credo_contextus;
    per (j = ZEPHYRUM; j < X; j++)
    {
        i64 ante = fenestra_tempus_obtinere_pulsus();
        i64 medium;
        f64 ns;

        per (k = ZEPHYRUM; k < 100000u; k++)
        {
            commentarius_incipere(l, "vacuum");
            commentarius_finire(l);
        }
        medium  = fenestra_tempus_obtinere_pulsus();
        ns      = (f64)(medium - ante) * 1.0e4
            / fenestra_tempus_obtinere_frequentiam();
        minimum = ns < minimum ? ns : minimum;
        per (k = ZEPHYRUM; k < 100000u; k++)
        {
            commentarius_incipere(NIHIL, "vacuum");
            commentarius_finire(NIHIL);
        }
        ns = (f64)(fenestra_tempus_obtinere_pulsus() - medium) * 1.0e4
            / fenestra_tempus_obtinere_frequentiam();
        minimum_nullius = ns < minimum_nullius ? ns : minimum_nullius;
    }
    imprimere("sumptus spatii: %.1f ns; sine commentario %.1f ns\n",
        minimum, minimum_nullius);
    CREDO_VERUM (minimum < 5000.0);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_graphi (
    CredoContextus* credo_contextus)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "probatio_commentarius", 1u << 24);
          Commentarius* c       = _creare(piscina, NIHIL);
    CommentariiQuadrum  quadra[X];
     CommentariiTardum  tardum;
       TabulaPixelorum* tabula = tabula_pixelorum_creare_nuda(piscina,
           400, 240);
                  i32 rubra   = ZEPHYRUM;
                  i32 k;

    (vacuum)credo_contextus;
    CREDO_AEQUALIS_I32 (commentarius_quadra_novissima(c, quadra, X),
        ZEPHYRUM);
    CREDO_FALSUM (commentarius_ultimum_tardum(c, &tardum));
    _quadra_agere(c, LX);
    commentarius_quadrum(c);
    commentarius_incipere(commentarius_linea_domini(c), "culpabile");
    _laborare(60.0);
    commentarius_finire(commentarius_linea_domini(c));
    _quadra_agere(c, V);

    CREDO_GRADUS("novissima ordine; tardum in loco suo");
    CREDO_AEQUALIS_I32 (commentarius_quadra_novissima(c, quadra, X),
        X);
    CREDO_VERUM (quadra[V].tardum && quadra[V].ms >= 59.0f);
    _quadra_agere(c, XX);
    CREDO_VERUM (commentarius_ultimum_tardum(c, &tardum));
    CREDO_AEQUALIS_S32 (strcmp(tardum.titulus, "culpabile"),
        ZEPHYRUM);

    CREDO_GRADUS("graphum: columna rubra; tabula angusta manet");
    CREDO_NON_NIHIL (tabula);
    commentarius_graphum_pingere(c, tabula);
    per (k = ZEPHYRUM; k < tabula->latitudo * tabula->altitudo; k++)
    {
        rubra += tabula->pixela[k] == RGB(235, 80, 70) ? I : ZEPHYRUM;
    }
    CREDO_VERUM (rubra >= XXXII);
    tabula->latitudo      = C;
    tabula->pixela[2002]  = 77u;
    commentarius_graphum_pingere(c, tabula);
    CREDO_AEQUALIS_I32 (tabula->pixela[2002], 77u);
    commentarius_claudere(c);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "causae", _sectio_causae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagulae", _sectio_plagulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_finium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "graphum", _sectio_graphi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sumptus", _sectio_sumptus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("commentarius", SECTIONES);
}
