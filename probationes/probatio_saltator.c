/* probatio_saltator.c - ludus saltator sine fenestra: campus, lusor,
 * oculus, acta, via */

#include "latina.h"
#include "canon.h"
#include "collisio.h"
#include "constitutio.h"
#include "filum.h"
#include "internamentum.h"
#include "piscina.h"
#include "saltator_acta.h"
#include "saltator_campus.h"
#include "saltator_constitutio.h"
#include "saltator_ludus.h"
#include "saltator_lusor.h"
#include "saltator_mores.h"
#include "saltator_via.h"
#include "stml.h"
#include "xar.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define VIA_CAMPI  "campi/hortus_primus.stml"
#define VIA_ACTA   "campi/hortus_primus.acta"

interior SaltatorCampus*
_campum_legere (
        CredoContextus* c,
    constans character* textus,
                   b32* lectus)
{
    SaltatorCampus* campus = (SaltatorCampus*)
        piscina_allocare_ordinatum(c->piscina, magnitudo(*campus),
            VIII);

    *lectus = saltator_campus_legere(chorda_ex_literis(textus,
        c->piscina), c->piscina, campus);
    redde campus;
}

/* campus recusatur et causa @verba continet */
interior b32
_recusatur (
        CredoContextus* c,
    constans character* res,
    constans character* verba)
{
    SaltatorCampus* campus;
         character  textus[1024];
               b32  lectus;

    sprintf(textus, "<campus titulus=\"p\">\n"
        "<res id=\"i\" genus=\"initium\" x=\"0\" y=\"0\"/>\n"
        "<res id=\"m\" genus=\"meta\" x=\"9\" y=\"0\"/>\n%s\n"
        "</campus>", res);
    campus = _campum_legere(c, textus, &lectus);
    si (lectus || !strstr(campus->causa, verba))
    {
        imprimere("  causa: %s\n", lectus ? "(lectus)" : campus->causa);
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_sectio_campus (
    CredoContextus* c)
{
    SaltatorCampus* campus;
             Canon* canon;
      StmlResultus  documentum;
               Xar* vitia;
            chorda  causa;
               b32  lectus;
               i32  k;

    CREDO_GRADUS("campus primus: canon et lector consentiunt");
    canon = canon_legere(filum_legere_totum("saltator.canon",
        c->piscina), c->piscina, internamentum_creare(c->piscina),
        &causa);
    CREDO_NECESSE(canon != NIHIL);
    documentum = stml_legere(filum_legere_totum(VIA_CAMPI, c->piscina),
        c->piscina, internamentum_creare(c->piscina));
    CREDO_NECESSE(documentum.successus);
    vitia = canon_iudicare(canon, documentum.radix, c->piscina);
    CREDO_AEQUALIS_I32(vitia ? xar_numerus(vitia) : ZEPHYRUM, ZEPHYRUM);
    campus = (SaltatorCampus*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(*campus), VIII);
    CREDO_VERUM(saltator_campus_legere(filum_legere_totum(VIA_CAMPI,
        c->piscina), c->piscina, campus));
    CREDO_VERUM(campus->numerus > XL);
    k = saltator_campus_quaerere(campus, "vector_a");
    CREDO_NECESSE(k < campus->numerus);
    CREDO_VERUM(campus->res[k].genus == SALTATOR_SOLIDUM);
    CREDO_VERUM(campus->res[k].color == SALTATOR_LIGNUM);
    CREDO_VERUM(campus->res[k].iter_x == 7.0f);
    CREDO_AEQUALIS_I32(saltator_campus_quaerere(campus, "nemo"),
        campus->numerus);

    CREDO_GRADUS("prava recusantur cum linea et causa");
    CREDO_VERUM(_recusatur(c, "<res id=\"m\" genus=\"nummus\" x=\"0\""
        " y=\"0\"/>", "line 4: id used twice 'm'"));
    CREDO_VERUM(_recusatur(c, "<res id=\"9a\" genus=\"nummus\" x=\"0\""
        " y=\"0\"/>", "needs an id"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"nubes\" x=\"0\""
        " y=\"0\"/>", "genus 'nubes'"));
    CREDO_VERUM(_recusatur(c,
        "<res id=\"a\" genus=\"nummus\" x=\"0\"/>",
        "needs x and y"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"nummus\" x=\"q\""
        " y=\"0\"/>", "attribute 'x'"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"solidum\" x=\"0\""
        " y=\"0\" latitudo=\"-1\"/>", "attribute 'latitudo'"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"solidum\" x=\"0\""
        " y=\"0\" lattitudo=\"1\"/>", "unknown attribute"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"solidum\" x=\"0\""
        " y=\"0\" iter_x=\"3\"/>", "periodus"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"nummus\" x=\"0\""
        " y=\"0\" iter_x=\"3\" periodus=\"2\"/>", "can move"));
    CREDO_VERUM(_recusatur(c, "<res id=\"a\" genus=\"initium\" x=\"0\""
        " y=\"0\"/>", "second initium"));
    CREDO_VERUM(_recusatur(c, "<nubes/>", "only <res>"));
    (vacuum)_campum_legere(c, "<campus titulus=\"p\"></campus>",
        &lectus);
    CREDO_FALSUM(lectus);
    (vacuum)_campum_legere(c, "<campus", &lectus);
    CREDO_FALSUM(lectus);
}

/* solum longum (summum 0) usque ad x = 10, deinde fossa; tabula pervia
 * supra */
interior i32
_capsas_ponere (
    CollisioCapsa* capsae)
{
    capsae[ZEPHYRUM]  = collisio_capsa(I, COLLISIO_SOLIDA, -20.0f,
        -0.5f, 0.0f, 60.0f, 1.0f, 4.0f);
    capsae[I]         = collisio_capsa(II, COLLISIO_PERVIA, -10.0f,
        2.0f, 0.0f, 4.0f, 0.2f, 4.0f);
    redde II;
}

/* lusor in solo quietus */
interior SaltatorLusor
_lusor_quietus (
    constans SaltatorMores* mores,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       f32  x)
{
       SaltatorLusor lusor;
    SaltatorVoluntas quies;

    memset(&quies, ZEPHYRUM, magnitudo(quies));
    saltator_lusor_ponere(&lusor, x, 0.0f);
    (vacuum)saltator_lusor_gradi(&lusor, mores, &quies, capsae, numerus,
        SALTATOR_DT);
    redde lusor;
}

/* saltus clave @tenta gradibus; redde altitudinem summam */
interior f32
_saltus_altitudo (
    constans SaltatorMores* mores,
                       i32  tenta)
{
       CollisioCapsa capsae[II];
                 i32 numerus = _capsas_ponere(capsae);
       SaltatorLusor lusor   = _lusor_quietus(mores, capsae, numerus,
           0.0f);
    SaltatorVoluntas v;
                 f32 summa = 0.0f;
                 i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        v.saltus = k < tenta;
        (vacuum)saltator_lusor_gradi(&lusor, mores, &v, capsae,
            numerus, SALTATOR_DT);
        si (saltator_lusor_pes(&lusor) > summa)
        {
            summa = saltator_lusor_pes(&lusor);
        }
    }
    redde lusor.in_solo ? summa : -1.0f;
}

/* currit et post marginem @mora gradus exspectat: saliit? */
interior b32
_post_marginem_salit (
    constans SaltatorMores* mores,
                       i32  mora)
{
       CollisioCapsa capsae[II];
                 i32 numerus = _capsas_ponere(capsae);
       SaltatorLusor lusor   = _lusor_quietus(mores, capsae, numerus,
           5.0f);
    SaltatorVoluntas v;
                 i32 extra = ZEPHYRUM;
                 i32 k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x = 1.0f;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        si (!lusor.in_solo)
        {
            extra++;
        }
        v.saltus = extra >= mora && extra > ZEPHYRUM;
        si (saltator_lusor_gradi(&lusor, mores, &v, capsae, numerus,
            SALTATOR_DT))
        {
            redde VERUM;
        }
        si (v.saltus)
        {
            redde FALSUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_lusor (
    CredoContextus* c)
{
       SaltatorMores mores = saltator_mores_ordinarii();
       CollisioCapsa capsae[II];
                 i32 numerus = _capsas_ponere(capsae);
       SaltatorLusor lusor;
    SaltatorVoluntas v;
                 f32 summa;
                 i32 k;
                 i32 saltus = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("celeritas summa attingitur, non superatur");
    lusor = _lusor_quietus(&mores, capsae, numerus, -40.0f);
    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x = 1.0f;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        (vacuum)saltator_lusor_gradi(&lusor, &mores, &v, capsae,
            numerus, SALTATOR_DT);
    }
    CREDO_VERUM(lusor.vx == mores.celeritas);
    v.x = 0.0f;
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)saltator_lusor_gradi(&lusor, &mores, &v, capsae,
            numerus, SALTATOR_DT);
    }
    CREDO_VERUM(lusor.vx == 0.0f);
    CREDO_VERUM(lusor.in_solo);

    CREDO_GRADUS("altitudo saltus ut in moribus; brevis minor");
    mores.summi_gravitas  = 1.0f;     /* sine levitate summi: exacta */
    summa                 = _saltus_altitudo(&mores, LX);
    CREDO_VERUM(summa > mores.saltus_altitudo - 0.02f
        && summa < mores.saltus_altitudo + 0.02f);
    CREDO_VERUM(_saltus_altitudo(&mores, III) < summa * 0.6f);
    CREDO_VERUM(_saltus_altitudo(&mores, III) > 0.5f);
    mores = saltator_mores_ordinarii();

    CREDO_GRADUS("post marginem: licet intra moram, non postea");
    CREDO_VERUM(_post_marginem_salit(&mores, III));
    CREDO_FALSUM(_post_marginem_salit(&mores, X));
    mores.mora_marginis = 0.0f;
    CREDO_FALSUM(_post_marginem_salit(&mores, III));
    mores = saltator_mores_ordinarii();

    CREDO_GRADUS("ante solum pressa valet, tenta non iterum salit");
    lusor = _lusor_quietus(&mores, capsae, numerus, 0.0f);
    lusor.corpus.minimum[COLLISIO_Y] = 0.5f;
    lusor.in_solo = FALSUM;
    lusor.margo = 0.0f;
    lusor.vy = -8.0f;
    v.saltus = VERUM;
    per (k = ZEPHYRUM; k < C; k++)
    {
        saltus += saltator_lusor_gradi(&lusor, &mores, &v, capsae,
            numerus, SALTATOR_DT) ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(saltus, I);

    CREDO_GRADUS("per tabulatum pervium descendit");
    saltator_lusor_ponere(&lusor, -10.0f, 2.1f);
    memset(&v, ZEPHYRUM, magnitudo(v));
    (vacuum)saltator_lusor_gradi(&lusor, &mores, &v, capsae, numerus,
        SALTATOR_DT);
    CREDO_VERUM(lusor.in_solo);
    v.saltus   = VERUM;
    v.deorsum  = VERUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        (vacuum)saltator_lusor_gradi(&lusor, &mores, &v, capsae,
            numerus, SALTATOR_DT);
    }
    CREDO_VERUM(saltator_lusor_pes(&lusor) == 0.0f);

    CREDO_GRADUS("lapsus finem celeritatis habet");
    saltator_lusor_ponere(&lusor, 0.0f, 500.0f);
    memset(&v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        (vacuum)saltator_lusor_gradi(&lusor, &mores, &v, capsae,
            numerus, SALTATOR_DT);
    }
    CREDO_VERUM(lusor.vy == -mores.lapsus_maximus);
}

interior vacuum
_sectio_ludus (
    CredoContextus* c)
{
      SaltatorMores  mores = saltator_mores_ordinarii();
     SaltatorCampus* campus;
      SaltatorLudus* ludus = (SaltatorLudus*)
          piscina_allocare_ordinatum(c->piscina, magnitudo(*ludus),
              VIII);
      SaltatorLudus* alter = (SaltatorLudus*)
          piscina_allocare_ordinatum(c->piscina, magnitudo(*alter),
              VIII);
    SaltatorVoluntas v;
                 b32 lectus;
                 i32 vexilla = ZEPHYRUM;
                 i32 k;

    campus = _campum_legere(c, "<campus titulus=\"p\" imum=\"-5\""
        " sinister=\"-6\" dexter=\"40\">"
        "<res id=\"i\" genus=\"initium\" x=\"0\" y=\"0\"/>"
        "<res id=\"s\" genus=\"solidum\" x=\"5\" y=\"-1\""
        " latitudo=\"30\"/>"
        "<res id=\"n\" genus=\"nummus\" x=\"3\" y=\"0.5\"/>"
        "<res id=\"st\" genus=\"statio\" x=\"6\" y=\"0\"/>"
        "<res id=\"p\" genus=\"periculum\" x=\"10\" y=\"0\"/>"
        "<res id=\"e\" genus=\"solidum\" x=\"-4\" y=\"-1\""
        " altitudo=\"1.2\" latitudo=\"2\" iter_y=\"4\""
        " periodus=\"4\"/>"
        "<res id=\"m\" genus=\"meta\" x=\"15\" y=\"0\"/></campus>",
        &lectus);
    CREDO_NECESSE(lectus && ludus && alter);
    memset(&v, ZEPHYRUM, magnitudo(v));

    CREDO_GRADUS("nummus, statio, mors: a statione resurgit");
    saltator_ludus_incipere(ludus, campus, &mores);
    CREDO_AEQUALIS_I32(ludus->nummorum, I);
    v.x = 1.0f;
    per (k = ZEPHYRUM; k < CC && !(vexilla & SALTATOR_MORTUUS); k++)
    {
        vexilla |= saltator_ludus_gradi(ludus, &v, 8.0f);
    }
    CREDO_AEQUALIS_I32(vexilla,
        SALTATOR_CEPIT | SALTATOR_STETIT | SALTATOR_MORTUUS);
    CREDO_AEQUALIS_I32(ludus->nummi, I);
    CREDO_AEQUALIS_I32(ludus->mortes, I);
    CREDO_VERUM(saltator_lusor_x(&ludus->lusor) > 5.9f
        && saltator_lusor_x(&ludus->lusor) < 6.1f);

    CREDO_GRADUS("victoria: lusor deinde quiescit");
    saltator_lusor_ponere(&ludus->lusor, 14.0f, 0.0f);
    vexilla = ZEPHYRUM;
    per (k = ZEPHYRUM; k < LX; k++)
    {
        vexilla |= saltator_ludus_gradi(ludus, &v, 8.0f);
    }
    CREDO_VERUM(ludus->vicit && (vexilla & SALTATOR_VICIT));
    CREDO_VERUM(ludus->lusor.vx == 0.0f);

    CREDO_GRADUS("vector lusorem tollit et reponit");
    saltator_ludus_incipere(ludus, campus, &mores);
    saltator_lusor_ponere(&ludus->lusor, -4.0f, 0.2f);
    v.x = 0.0f;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        (vacuum)saltator_ludus_gradi(ludus, &v, 8.0f);
    }
    CREDO_VERUM(saltator_lusor_pes(&ludus->lusor) > 4.1f);
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        (vacuum)saltator_ludus_gradi(ludus, &v, 8.0f);
    }
    CREDO_VERUM(saltator_lusor_pes(&ludus->lusor) < 0.3f);
    CREDO_AEQUALIS_I32(ludus->mortes, ZEPHYRUM);

    CREDO_GRADUS("gradus positus: vectores ut in cursu");
    saltator_ludus_incipere(alter, campus, &mores);
    saltator_ludus_gradum_ponere(alter, ludus->gradus);
    CREDO_VERUM(memcmp(alter->capsae, ludus->capsae,
        magnitudo(alter->capsae)) == ZEPHYRUM);

    CREDO_GRADUS("oculus intra fines manet");
    v.x = -1.0f;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        (vacuum)saltator_ludus_gradi(ludus, &v, 8.0f);
        si (ludus->oculus.x > 32.0f)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32(k, CC);
    CREDO_VERUM(ludus->oculus.x > 1.5f && ludus->oculus.x < 2.5f);
}

/* acta per ludum ducere; redde sigillum */
interior i32
_iterare (
              SaltatorLudus* ludus,
    constans SaltatorCampus* campus,
               SaltatorActa* acta)
{
       SaltatorMores mores = saltator_mores_ordinarii();
    SaltatorVoluntas v;

    acta->lecta    = ZEPHYRUM;
    acta->peracta  = ZEPHYRUM;
    saltator_ludus_incipere(ludus, campus, &mores);
    dum (saltator_acta_proxima(acta, &v))
    {
        (vacuum)saltator_ludus_gradi(ludus, &v, 10.0f);
    }
    redde saltator_ludus_sigillum(ludus);
}

interior vacuum
_sectio_acta (
    CredoContextus* c)
{
     SaltatorCampus* campus = (SaltatorCampus*)
         piscina_allocare_ordinatum(c->piscina, magnitudo(*campus),
             VIII);
      SaltatorLudus* ludus = (SaltatorLudus*)
          piscina_allocare_ordinatum(c->piscina, magnitudo(*ludus),
              VIII);
      SaltatorMores mores = saltator_mores_ordinarii();
       SaltatorActa acta;
       SaltatorActa relecta;
             chorda textus;
                i32 linea;
                i32 visi;
                i32 prius;

    CREDO_NECESSE(saltator_acta_creare(&acta, c->piscina)
        && saltator_acta_creare(&relecta, c->piscina));
    CREDO_NECESSE(saltator_campus_legere(filum_legere_totum(VIA_CAMPI,
        c->piscina), c->piscina, campus));

    CREDO_GRADUS("acta commissa campum perficiunt");
    CREDO_NECESSE(saltator_acta_legere(&acta, filum_legere_totum(
        VIA_ACTA, c->piscina), &linea));
    prius = _iterare(ludus, campus, &acta);
    CREDO_VERUM(ludus->vicit);
    CREDO_AEQUALIS_I32(ludus->mortes, ZEPHYRUM);
    CREDO_VERUM(ludus->gradus > XX * SALTATOR_GRADUS_PER_SECUNDAM);

    CREDO_GRADUS("cursus iteratus: status idem ad bitum");
    CREDO_AEQUALIS_I32(_iterare(ludus, campus, &acta), prius);

    CREDO_GRADUS("scripta et relecta: eadem");
    textus = saltator_acta_scribere(&acta, c->piscina);
    CREDO_VERUM(saltator_acta_legere(&relecta, textus, &linea));
    CREDO_AEQUALIS_I32(relecta.gradus, acta.gradus);
    CREDO_AEQUALIS_I32(_iterare(ludus, campus, &relecta), prius);

    CREDO_GRADUS("linea prava nominatur");
    CREDO_FALSUM(saltator_acta_legere(&relecta, chorda_ex_literis(
        "# ita\n5 100 saltus\n5 200\n", c->piscina), &linea));
    CREDO_AEQUALIS_I32(linea, III);
    CREDO_FALSUM(saltator_acta_legere(&relecta, chorda_ex_literis(
        "5 100 vola\n", c->piscina), &linea));

    CREDO_GRADUS("via ipsa inveniri potest: campus perfici potest");
    CREDO_VERUM(saltator_via_quaerere(campus, &mores, c->piscina, &acta,
        &visi));
    imprimere("  status visi %u, gradus %u\n", visi, acta.gradus);
    (vacuum)_iterare(ludus, campus, &acta);
    CREDO_VERUM(ludus->vicit);

    CREDO_GRADUS("saltu humiliore campus perfici nequit");
    mores.saltus_altitudo = 0.6f;
    CREDO_FALSUM(saltator_via_quaerere(campus, &mores, c->piscina,
        &acta, &visi));
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
     SaltatorMores  mores   = saltator_mores_ordinarii();
       Constitutio* tabula  = constitutio_creare(c->piscina);
     SaltatorMores  prius   = mores;
  ConstitutioCausa  causa;

    CREDO_NECESSE(tabula != NIHIL);
    CREDO_GRADUS("omnes mores declarati, ordinarii manent");
    CREDO_VERUM(saltator_constitutio_instituere(tabula, &mores,
        &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM),
        XXII);
    CREDO_AEQUALIS_I32((i32)magnitudo(mores) / (i32)magnitudo(f32),
        XXII);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lusor", _sectio_lusor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("saltator", SECTIONES);
}
