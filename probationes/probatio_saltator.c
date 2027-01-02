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
#include "saltator_editio.h"
#include "saltator_ludus.h"
#include "saltator_lusor.h"
#include "saltator_mores.h"
#include "saltator_servata.h"
#include "saltator_sonus.h"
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
        " y=\"0\"/>", "line 4: <res> id used twice 'm'"));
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

/* per @gradus agere */
interior vacuum
_agere (
             SaltatorLusor* lusor,
    constans SaltatorMores* mores,
    constans CollisioCapsa* capsae,
                       i32  numerus,
                       f32  x,
                       b32  saltus,
                       i32  gradus)
{
    SaltatorVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x       = x;
    v.saltus  = saltus;
    per (; gradus > ZEPHYRUM; gradus--)
    {
        (vacuum)saltator_lusor_gradi(lusor, mores, &v, capsae, numerus,
            SALTATOR_DT);
    }
}

/* quod paene factum est fit; venia nulla: nihil */
interior vacuum
_sectio_venia (
    CredoContextus* c)
{
    SaltatorMores mores = saltator_mores_ordinarii();
    CollisioCapsa capsae[III];
    SaltatorLusor lusor;
              i32 k;

    (vacuum)c;
    capsae[ZEPHYRUM]  = collisio_capsa(ZEPHYRUM, COLLISIO_SOLIDA, 0.0f,
        -0.5f, 0.0f, 40.0f, 1.0f, 2.0f);
    /* tectum: ab x = 0 dextrorsum, a y = 2.5 */
    capsae[I]         = collisio_capsa(I, COLLISIO_SOLIDA, 5.0f, 3.0f,
        0.0f, 10.0f, 1.0f, 2.0f);
    capsae[II]        = collisio_capsa(II, COLLISIO_SOLIDA, -12.0f,
        1.0f, 0.0f, 4.0f, 2.0f, 2.0f);

    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_GRADUS(k ? "sine venia: caput et pes sistuntur"
            : "caput angulum, pes marginem vix tangit: transit");
        si (k)
        {
            mores.venia_anguli    = 0.0f;
            mores.venia_marginis  = 0.0f;
        }
        saltator_lusor_ponere(&lusor, -0.2f, 0.0f);
        _agere(&lusor, &mores, capsae, III, 0.0f, FALSUM, II);
        _agere(&lusor, &mores, capsae, III, 0.0f, VERUM, XX);
        CREDO_AEQUALIS_I32(saltator_lusor_pes(&lusor) > 2.0f,
            k == ZEPHYRUM);
        saltator_lusor_ponere(&lusor, -9.4f, 1.8f);
        lusor.vx = -8.0f;
        _agere(&lusor, &mores, capsae, III, -1.0f, FALSUM, III);
        CREDO_AEQUALIS_I32(lusor.in_solo
            && saltator_lusor_pes(&lusor) > 1.99f, k == ZEPHYRUM);
    }
    mores = saltator_mores_ordinarii();

    CREDO_GRADUS("angulus longior quam venia sistit");
    saltator_lusor_ponere(&lusor, 0.3f, 0.0f);
    _agere(&lusor, &mores, capsae, III, 0.0f, FALSUM, II);
    _agere(&lusor, &mores, capsae, III, 0.0f, VERUM, XX);
    CREDO_VERUM(saltator_lusor_x(&lusor) == 0.3f);

    CREDO_GRADUS("prope solum pressa: saltus a solo, non in aere");
    mores.saltus_aeris = I;
    per (k = ZEPHYRUM; k < II; k++)
    {
        mores.venia_soli = k ? 0.0f : 0.07f;
        saltator_lusor_ponere(&lusor, -5.0f, 0.75f);
        lusor.margo    = 0.0f;
        lusor.vy       = -10.0f;
        lusor.in_solo  = FALSUM;
        _agere(&lusor, &mores, capsae, III, 0.0f, FALSUM, I);
        _agere(&lusor, &mores, capsae, III, 0.0f, VERUM, VI);
        CREDO_VERUM(lusor.vy > 0.0f);
        CREDO_AEQUALIS_I32(lusor.saltus_usi, k);
    }

    CREDO_GRADUS("motus vectoris in saltu manet");
    per (k = ZEPHYRUM; k < II; k++)
    {
        mores.vectoris_impetus = k ? 0.0f : 0.8f;
        saltator_lusor_ponere(&lusor, -5.0f, 0.0f);
        _agere(&lusor, &mores, capsae, III, 0.0f, FALSUM, II);
        lusor.vectoris_vx = 4.0f;
        _agere(&lusor, &mores, capsae, III, 0.0f, VERUM, I);
        CREDO_AEQUALIS_I32(lusor.vx > 2.5f, k == ZEPHYRUM);
    }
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
                   ActaLudi* acta)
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
           ActaLudi acta;
           ActaLudi relecta;
             chorda textus;
                i32 linea;
                i32 visi;
                i32 prius;

    CREDO_NECESSE(saltator_acta_creare(&acta, c->piscina)
        && saltator_acta_creare(&relecta, c->piscina));
    CREDO_NECESSE(saltator_campus_legere(filum_legere_totum(VIA_CAMPI,
        c->piscina), c->piscina, campus));

    CREDO_GRADUS("acta commissa campum perficiunt");
    CREDO_NECESSE(acta_ludi_legere(&acta, filum_legere_totum(
        VIA_ACTA, c->piscina), &linea));
    prius = _iterare(ludus, campus, &acta);
    CREDO_VERUM(ludus->vicit);
    CREDO_AEQUALIS_I32(ludus->mortes, ZEPHYRUM);
    CREDO_VERUM(ludus->gradus > XX * SALTATOR_GRADUS_PER_SECUNDAM);

    CREDO_GRADUS("cursus iteratus: status idem ad bitum");
    CREDO_AEQUALIS_I32(_iterare(ludus, campus, &acta), prius);

    CREDO_GRADUS("scripta et relecta: eadem");
    textus = acta_ludi_scribere(&acta, c->piscina);
    CREDO_VERUM(acta_ludi_legere(&relecta, textus, &linea));
    CREDO_AEQUALIS_I32(relecta.gradus, acta.gradus);
    CREDO_AEQUALIS_I32(_iterare(ludus, campus, &relecta), prius);

    CREDO_GRADUS("linea prava nominatur");
    CREDO_FALSUM(acta_ludi_legere(&relecta, chorda_ex_literis(
        "# ita\n5 100 saltus\n5 200\n", c->piscina), &linea));
    CREDO_AEQUALIS_I32(linea, III);
    CREDO_FALSUM(acta_ludi_legere(&relecta, chorda_ex_literis(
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
_sectio_editio (
    CredoContextus* c)
{
    hic_manens constans character* constans PRAVA[] = {
        "tolle nemo", "adde nubes n 1 1", "adde nummus n 1",
        "adde nummus solum 1 1", "move solum 1", "move solum a b",
        "muta solum color=viridis", "muta solum vola=1",
        "muta solum id=aliud", "muta solum latitudo", "tolle meta",
        "tolle initium", "adde initium alter 1 1", "vola solum",
        "tolle solum ; tolle nemo", "muta solum color=\"x", "",
        "revoca", "restitue", "tolle solum ; revoca",
        "adde nummus N 1 1", "muta solum iter_x=3"
    };
    constans character* plagula =
        "<campus titulus=\"p\" sinister=\"-8\" dexter=\"60\">\n"
        "  <!-- <res id=\"solum\"/> non hoc -->\n"
        "  <res id=\"initium\" genus=\"initium\" x=\"0\" y=\"0\"/>\n"
        "  <res id=\"solum\" genus=\"solidum\" x=\"0\" y=\"-1\""
        " latitudo=\"30\"/> <!-- humus -->\n"
        "  <res id=\"n\" genus=\"nummus\" x=\"5\" y=\"0.5\"/>\n"
        "  <res id=\"meta\" genus=\"meta\" x=\"14\" y=\"0\"/>\n"
        "</campus>\n";
      SaltatorMores  mores = saltator_mores_ordinarii();
     SaltatorEditio* e = (SaltatorEditio*)piscina_allocare_ordinatum(
         c->piscina, magnitudo(*e), VIII);
      SaltatorLudus* l = (SaltatorLudus*)piscina_allocare_ordinatum(
          c->piscina, magnitudo(*l), VIII);
   SaltatorVoluntas  v;
             chorda  prius;
          character* t;
                i32  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    CREDO_NECESSE(saltator_editio_initiare(e, chorda_ex_literis(plagula,
        c->piscina), c->piscina));

    CREDO_GRADUS("prava recusantur, causa data, nihil mutato");
    prius = saltator_editio_textus(e);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PRAVA)
        / magnitudo(PRAVA[ZEPHYRUM])); k++)
    {
        si (saltator_editio_facere(e, PRAVA[k]))
        {
            imprimere("  acceptum: %s\n", PRAVA[k]);
            CREDO_VERUM(FALSUM);
        }
        CREDO_VERUM(e->causa[ZEPHYRUM] != '\0');
        CREDO_VERUM(chorda_aequalis(saltator_editio_textus(e), prius));
        CREDO_AEQUALIS_I32(saltator_editio_campus(e)->numerus, IV);
    }

    CREDO_GRADUS("commenta et ordo manent, lineae solae mutantur");
    CREDO_VERUM(saltator_editio_facere(e,
        "adde pervium tabula 6 2 latitudo=5 ; move n 7 0.5 ;"
        " muta solum color=saxum latitudo=32"));
    t = chorda_ut_cstr(saltator_editio_textus(e), c->piscina);
    CREDO_VERUM(strstr(t, "<!-- <res id=\"solum\"/> non hoc -->\n")
        != NIHIL);
    CREDO_VERUM(strstr(t, " y=\"-1\" latitudo=\"32\" color=\"saxum\"/>"
        " <!-- humus -->\n") != NIHIL);
    CREDO_VERUM(strstr(t, "  <res id=\"n\" genus=\"nummus\" x=\"7\""
        " y=\"0.5\"/>\n") != NIHIL);
    CREDO_VERUM(strstr(t, "  <res id=\"tabula\" genus=\"pervium\""
        " x=\"6\" y=\"2\" latitudo=\"5\"/>\n</campus>\n") != NIHIL);
    CREDO_AEQUALIS_I32(saltator_editio_campus(e)->numerus, V);

    CREDO_GRADUS("attributum tollitur; revoca et restitue");
    CREDO_VERUM(saltator_editio_facere(e, "muta solum color="));
    CREDO_VERUM(strstr(chorda_ut_cstr(saltator_editio_textus(e),
        c->piscina), "latitudo=\"32\"/>") != NIHIL);
    CREDO_VERUM(saltator_editio_facere(e, "revoca"));
    CREDO_VERUM(strcmp(chorda_ut_cstr(saltator_editio_textus(e),
        c->piscina), t) == ZEPHYRUM);
    CREDO_VERUM(saltator_editio_facere(e, "revoca"));
    CREDO_VERUM(chorda_aequalis(saltator_editio_textus(e), prius));
    CREDO_VERUM(saltator_editio_facere(e, "restitue"));
    CREDO_VERUM(strcmp(chorda_ut_cstr(saltator_editio_textus(e),
        c->piscina), t) == ZEPHYRUM);
    CREDO_VERUM(saltator_editio_facere(e, "tolle tabula"));
    CREDO_FALSUM(saltator_editio_facere(e, "restitue"));
    CREDO_VERUM(strstr(chorda_ut_cstr(saltator_editio_textus(e),
        c->piscina), "tabula") == NIHIL);

    CREDO_GRADUS("ludus: nummus captus captus manet");
    saltator_editio_ad_initium(e);
    saltator_ludus_incipere(l, saltator_editio_campus(e), &mores);
    v.x = 1.0f;
    per (k = ZEPHYRUM; k < XLV; k++)
    {
        (vacuum)saltator_ludus_gradi(l, &v, 10.0f);
    }
    CREDO_AEQUALIS_I32(l->nummi, I);
    CREDO_VERUM(saltator_editio_facere(e, "adde nummus b 9 0.5"));
    CREDO_FALSUM(saltator_ludus_campum_mutare(l,
        saltator_editio_campus(e)));
    CREDO_AEQUALIS_I32(l->nummi, I);
    CREDO_AEQUALIS_I32(l->nummorum, II);

    CREDO_GRADUS("inclusus sursum tollitur, etiam per res plures");
    v.x = 0.0f;
    CREDO_VERUM(saltator_editio_facere(e,
        "adde solidum m 4 0 latitudo=20 altitudo=2 ;"
        " adde solidum o 4 1.5 latitudo=20 altitudo=3"));
    CREDO_VERUM(saltator_ludus_campum_mutare(l,
        saltator_editio_campus(e)));
    CREDO_VERUM(saltator_lusor_pes(&l->lusor) == 4.5f);
    (vacuum)saltator_ludus_gradi(l, &v, 10.0f);
    CREDO_VERUM(l->lusor.in_solo);
    CREDO_AEQUALIS_I32(l->mortes, ZEPHYRUM);

    CREDO_GRADUS("solo ablato cadit, perit, resurgit");
    CREDO_VERUM(saltator_editio_facere(e, "tolle m ; tolle o ;"
        " muta solum latitudo=6"));
    CREDO_FALSUM(saltator_ludus_campum_mutare(l,
        saltator_editio_campus(e)));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        (vacuum)saltator_ludus_gradi(l, &v, 10.0f);
    }
    CREDO_AEQUALIS_I32(l->mortes, I);
    CREDO_VERUM(l->lusor.in_solo);

    CREDO_GRADUS("ante gradum primum: ut si campus ita fuisset");
    saltator_editio_ad_initium(e);
    saltator_ludus_incipere(l, saltator_editio_campus(e), &mores);
    CREDO_VERUM(saltator_editio_facere(e, "move initium 3 0"));
    (vacuum)saltator_ludus_campum_mutare(l, saltator_editio_campus(e));
    CREDO_VERUM(saltator_lusor_x(&l->lusor) == 3.0f);

    CREDO_GRADUS("editio in actis scribitur et legitur");
    {
                  ActaLudi  a;
                  ActaLudi  b;
                    chorda  textus;
                       i32  linea;
        constans character* editio;

        CREDO_NECESSE(saltator_acta_creare(&a, c->piscina)
            && saltator_acta_creare(&b, c->piscina));
        v.x = 1.0f;
        (vacuum)saltator_acta_addere(&a, &v);
        (vacuum)acta_ludi_iussum_addere(&a, "move n 1 2");
        (vacuum)acta_ludi_iussum_addere(&a, "revoca");
        (vacuum)saltator_acta_addere(&a, &v);
        textus = acta_ludi_scribere(&a, c->piscina);
        CREDO_VERUM(chorda_aequalis_literis(textus,
            "1 100\n! move n 1 2\n! revoca\n1 100\n"));
        CREDO_VERUM(acta_ludi_legere(&b, textus, &linea));
        CREDO_AEQUALIS_I32(b.gradus, II);
        CREDO_VERUM(acta_ludi_iussum(&b) == NIHIL);
        CREDO_VERUM(saltator_acta_proxima(&b, &v));
        editio = acta_ludi_iussum(&b);
        CREDO_VERUM(editio && strcmp(editio, "move n 1 2") == ZEPHYRUM);
        editio = acta_ludi_iussum(&b);
        CREDO_VERUM(editio && strcmp(editio, "revoca") == ZEPHYRUM);
        CREDO_VERUM(acta_ludi_iussum(&b) == NIHIL);
        CREDO_VERUM(saltator_acta_proxima(&b, &v));
        CREDO_FALSUM(saltator_acta_proxima(&b, &v));
    }
    saltator_editio_finire(e);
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
        XXX);
    CREDO_AEQUALIS_I32((i32)magnitudo(mores) / (i32)magnitudo(f32),
        XXX);
    CREDO_VERUM(memcmp(&mores, &prius, magnitudo(mores)) == ZEPHYRUM);
    constitutio_destruere(tabula);
}

/* cursus inscriptus idem sonat quod facit; sonus clausus ludum non
 * mutat */
interior vacuum
_sectio_sonus (
    CredoContextus* c)
{
    SaltatorSonus* s = (SaltatorSonus*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(*s), VIII);

    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32(saltator_soni_gradus(ZEPHYRUM, VERUM, VERUM,
        20.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(saltator_soni_gradus(SALTATOR_SALUIT, VERUM,
        FALSUM, 0.0f), I << SALTATOR_SONUS_SALTUS);
    CREDO_AEQUALIS_I32(saltator_soni_gradus(SALTATOR_CEPIT, FALSUM,
        VERUM, 9.0f), (I << SALTATOR_SONUS_NUMMUS)
        | (I << SALTATOR_SONUS_DESCENSUS));
    CREDO_GRADUS("gradus levis tacet; damnum et victoria sola sonant");
    CREDO_AEQUALIS_I32(saltator_soni_gradus(ZEPHYRUM, FALSUM, VERUM,
        1.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(saltator_soni_gradus(SALTATOR_MORTUUS
        | SALTATOR_CEPIT, FALSUM, VERUM, 20.0f),
        I << SALTATOR_SONUS_DAMNUM);
    CREDO_AEQUALIS_I32(saltator_soni_gradus(SALTATOR_VICIT, FALSUM,
        VERUM, 20.0f), I << SALTATOR_SONUS_VICTORIA);
    CREDO_GRADUS("volumen nullum: tacet, nihil aperitur");
    CREDO_FALSUM(saltator_sonum_aperire(s, c->piscina, NIHIL, VERUM,
        0.0f));
    CREDO_FALSUM(s->ambiens.apertus);
    saltator_sonum_claudere(s);
}

#define SERVATA_INITIUM "<campus titulus=\"p\">" \
    "<res id=\"i\" genus=\"initium\" x=\"0\" y=\"0\"/>" \
    "<res id=\"s\" genus=\"solidum\" x=\"20\" y=\"-1\"" \
    " latitudo=\"60\"/>" \
    "<res id=\"m\" genus=\"meta\" x=\"40\" y=\"0\"/>"
#define SERVATA_NUMMI \
    "<res id=\"na\" genus=\"nummus\" x=\"3\" y=\"0.5\"/>" \
    "<res id=\"nb\" genus=\"nummus\" x=\"5\" y=\"0.5\"/>"
#define SERVATA_STATIO \
    "<res id=\"st\" genus=\"statio\" x=\"8\" y=\"0\"/>"
#define SERVATA_FINIS "</campus>"

nomen structura {
     CredoContextus* c;
          character  via[DXII];
      SaltatorMores  mores;
        Constitutio* tabula;
    SaltatorServata  servata;
      SaltatorLudus* ludus;
             chorda  textus;
} ScaenaServata;

/* ludum in campo dato aperire et servatum in eum ponere */
interior LudusServatusCampus
_servatum_aperire (
          ScaenaServata* s,
     constans character* textus)
{
    LudusServatusNotitia  n;
          SaltatorCampus* campus;
                     b32  lectus;

    campus     = _campum_legere(s->c, textus, &lectus);
    s->textus  = chorda_ex_literis(textus, s->c->piscina);
    s->mores   = saltator_mores_ordinarii();
    s->tabula  = constitutio_creare(s->c->piscina);
    CREDO_NECESSE(lectus && saltator_constitutio_instituere(s->tabula,
        &s->mores, NIHIL));
    CREDO_NECESSE(saltator_servata_declarare(s->tabula, NIHIL));
    CREDO_NECESSE(saltator_servata_aperire(&s->servata, s->via,
        "campi/p.stml", s->tabula, s->c->piscina, &n));
    saltator_ludus_incipere(s->ludus, campus, &s->mores);
    redde saltator_servata_legere(&s->servata, s->ludus, s->textus);
}

interior b32
_servatum_scribere (
    ScaenaServata* s)
{
    redde saltator_servata_scribere(&s->servata, s->ludus, s->textus,
        FALSUM, I, NIHIL);
}

interior vacuum
_servatum_claudere (
    ScaenaServata* s)
{
    saltator_servata_claudere(&s->servata);
    constitutio_destruere(s->tabula);
}

interior vacuum
_dextrorsum (
    SaltatorLudus* ludus,
              i32  gradus)
{
    SaltatorVoluntas v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.x = 1.0f;
    per (; gradus > ZEPHYRUM; gradus--)
    {
        (vacuum)saltator_ludus_gradi(ludus, &v, 8.0f);
    }
}

interior b32
_ad_x (
    constans SaltatorLudus* ludus,
                       f32  x)
{
    f32 d = saltator_lusor_x(&ludus->lusor) - x;

    redde d > -0.01f && d < 0.01f;
}

interior vacuum
_sectio_servata (
    CredoContextus* c)
{
    ScaenaServata* s = (ScaenaServata*)piscina_allocare_ordinatum(
        c->piscina, magnitudo(*s), VIII);
              i32 gradus;
              b32 captae[II];
    LudusExemplar exemplar;
           chorda tota;
           chorda laesa;

    CREDO_NECESSE(s != NIHIL);
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->c = c;
    sprintf(s->via, "%.300s/1.ludus", credo_area(c));
    s->ludus = (SaltatorLudus*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(*s->ludus), VIII);

    CREDO_GRADUS("novus: nihil mutat");
    CREDO_AEQUALIS_I32(_servatum_aperire(s, SERVATA_INITIUM
        SERVATA_NUMMI SERVATA_STATIO SERVATA_FINIS),
        LUDUS_SERVATUS_CAMPUS_NOVUS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, ZEPHYRUM);
    CREDO_AEQUALIS_I32(s->ludus->gradus, ZEPHYRUM);
    _dextrorsum(s->ludus, C);
    CREDO_AEQUALIS_I32(s->ludus->nummi, II);
    s->ludus->mortes  = III;
    gradus            = s->ludus->gradus;
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);

    CREDO_GRADUS("idem campus: nummi, statio, casus redeunt");
    CREDO_AEQUALIS_I32(_servatum_aperire(s, SERVATA_INITIUM
        SERVATA_NUMMI SERVATA_STATIO SERVATA_FINIS),
        LUDUS_SERVATUS_CAMPUS_IDEM);
    CREDO_AEQUALIS_I32(s->ludus->nummi, II);
    CREDO_AEQUALIS_I32(s->ludus->mortes, III);
    CREDO_AEQUALIS_I32(s->ludus->gradus, gradus);
    CREDO_VERUM(_ad_x(s->ludus, 8.0f));
    _servatum_claudere(s);

    CREDO_GRADUS("loculus truncatus: exemplar eum reddit, laesus"
        " manet");
    CREDO_AEQUALIS_I32(saltator_servata_exemplar_condere(s->via),
        LUDUS_EXEMPLAR_CONDITUM);
    tota          = filum_legere_totum(s->via, c->piscina);
    tota.mensura  = tota.mensura / II;
    CREDO_NECESSE(filum_scribere(s->via, tota));
    CREDO_NECESSE(saltator_servata_exemplar_quaerere(s->via,
        c->piscina, &exemplar) == LUDUS_EXEMPLAR_INVENTUM);
    CREDO_AEQUALIS_I32(saltator_servata_restituere(s->via, &exemplar,
        c->piscina, &laesa), LUDUS_RESTITUTUS);
    CREDO_VERUM(chorda_aequalis(filum_legere_totum(chorda_ut_cstr(laesa,
        c->piscina), c->piscina), tota));
    CREDO_AEQUALIS_I32(_servatum_aperire(s, SERVATA_INITIUM
        SERVATA_NUMMI SERVATA_STATIO SERVATA_FINIS),
        LUDUS_SERVATUS_CAMPUS_IDEM);
    CREDO_AEQUALIS_I32(s->ludus->nummi, II);
    CREDO_AEQUALIS_I32(s->ludus->mortes, III);
    _servatum_claudere(s);

    CREDO_GRADUS("statio et nummus remoti, nummus novus");
    CREDO_AEQUALIS_I32(_servatum_aperire(s, SERVATA_INITIUM
        "<res id=\"na\" genus=\"nummus\" x=\"3\" y=\"9\"/>"
        "<res id=\"nc\" genus=\"nummus\" x=\"4\" y=\"9\"/>"
        SERVATA_FINIS), LUDUS_SERVATUS_CAMPUS_MUTATUS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, I);
    CREDO_AEQUALIS_I32(s->ludus->nummorum, II);
    CREDO_VERUM(s->ludus->captae[III]);
    CREDO_FALSUM(s->ludus->captae[IV]);
    CREDO_VERUM(_ad_x(s->ludus, 0.0f));
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);

    CREDO_GRADUS("nummus renominatus: alius est");
    CREDO_AEQUALIS_I32(_servatum_aperire(s, SERVATA_INITIUM
        "<res id=\"nx\" genus=\"nummus\" x=\"3\" y=\"9\"/>"
        SERVATA_STATIO SERVATA_FINIS), LUDUS_SERVATUS_CAMPUS_MUTATUS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, ZEPHYRUM);
    CREDO_VERUM(_ad_x(s->ludus, 8.0f));
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);

    CREDO_GRADUS("statio nunc nummus: ab initio");
    (vacuum)_servatum_aperire(s, SERVATA_INITIUM
        "<res id=\"st\" genus=\"nummus\" x=\"8\" y=\"9\"/>"
        SERVATA_FINIS);
    CREDO_VERUM(_ad_x(s->ludus, 0.0f));
    CREDO_AEQUALIS_I32(s->ludus->nummi, ZEPHYRUM);
    _servatum_claudere(s);

    CREDO_GRADUS("campus vetus rediit: omnia ut fuerant");
    (vacuum)_servatum_aperire(s, SERVATA_INITIUM SERVATA_NUMMI
        SERVATA_STATIO SERVATA_FINIS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, II);
    CREDO_VERUM(_ad_x(s->ludus, 8.0f));

    CREDO_GRADUS("editio revocata: nummi et statio recoluntur");
    captae[ZEPHYRUM]       = s->ludus->captae[III];
    captae[I]              = s->ludus->captae[IV];
    s->ludus->captae[III]  = FALSUM;
    s->ludus->nummi        = I;
    s->ludus->statio       = s->ludus->campus->initium;
    saltator_servata_recolere(&s->servata, s->ludus);
    CREDO_VERUM(captae[ZEPHYRUM] && captae[I]);
    CREDO_AEQUALIS_I32(s->ludus->nummi, II);
    CREDO_VERUM(s->ludus->captae[III]);
    CREDO_AEQUALIS_I32(s->ludus->campus->res[s->ludus->statio].genus,
        SALTATOR_STATIO);

    CREDO_GRADUS("ab initio: nummi vacantur, quod iterum captum manet");
    saltator_ludus_incipere(s->ludus, s->ludus->campus, &s->mores);
    saltator_servata_iterare(&s->servata);
    s->ludus->captae[IV]  = VERUM;
    s->ludus->nummi       = I;
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);
    (vacuum)_servatum_aperire(s, SERVATA_INITIUM SERVATA_NUMMI
        SERVATA_STATIO SERVATA_FINIS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, I);
    CREDO_VERUM(s->ludus->captae[IV] && !s->ludus->captae[III]);
    CREDO_VERUM(_ad_x(s->ludus, 0.0f));

    CREDO_GRADUS("perfectus: iterum ab initio, victoria numerata");
    s->ludus->vicit = VERUM;
    CREDO_VERUM(_servatum_scribere(s));
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);
    (vacuum)_servatum_aperire(s, SERVATA_INITIUM SERVATA_NUMMI
        SERVATA_STATIO SERVATA_FINIS);
    CREDO_AEQUALIS_I32(s->ludus->nummi, ZEPHYRUM);
    CREDO_FALSUM(s->ludus->vicit);
    CREDO_VERUM(_servatum_scribere(s));
    _servatum_claudere(s);
    CREDO_CHORDA_AEQUALIS_LITERIS(saltator_servata_inspicere(s->via,
        c->piscina).index.summa, "p   coins 0/2   falls 0   won 1x");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sonus", _sectio_sonus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "campus", _sectio_campus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lusor", _sectio_lusor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "venia", _sectio_venia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "editio", _sectio_editio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "servata", _sectio_servata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("saltator", SECTIONES);
}
