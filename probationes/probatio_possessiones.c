/* probatio_possessiones.c - quod lusor habet plagulam et reditum
 * integrum transit; plagula laesa aut tenta non tangitur */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "constitutio.h"
#include "experientia.h"
#include "filum.h"
#include "iter_directoria.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "possessiones.h"
#include "stelae_notae.h"
#include <stdio.h>
#include <string.h>

interior character*
_via (
         CredoContextus* c,
     constans character* titulus)
{
    character via[DXII];

    sprintf(via, "%.300s/%.100s", credo_area(c), titulus);
    redde chorda_ut_cstr(chorda_ex_literis(via, c->piscina),
        c->piscina);
}

/* omnia signa saepissime exercita, verba usque ad finem: maximum quod
 * servari potest */
interior vacuum
_eruditionem_implere (
    Eruditio* e)
{
    character id[XXXII];
       chorda c;
          i32 k;
          i32 j;

    per (k = ZEPHYRUM; k < ERUDITIO_SIGNA; k++)
    {
        i32 signum = (k * 77u + 5u) % ERUDITIO_SIGNA;

        (vacuum)eruditio_signum_discere(e, LINGUA_IAPONICA, signum);
        per (j = ZEPHYRUM; j < CCC; j++)
        {
            (vacuum)eruditio_signum_exercere(e, LINGUA_IAPONICA,
                signum);
        }
    }
    (vacuum)eruditio_signum_discere(e, LINGUA_GRAECA, III);
    c.datum = (i8*)id;
    per (k = ZEPHYRUM; k < M; k++)
    {
        c.mensura = (i32)sprintf(id, "verbum-%u",
            (insignatus integer)k);
        (vacuum)eruditio_verbum_discere(e, LINGUA_IAPONICA, c);
    }
}

/* tabula plena: textus longissimus */
interior vacuum
_stelas_implere (
    Possessiones* p)
{
    StelaeId id;
         i32 k;

    memset(&id, ZEPHYRUM, magnitudo(id));
    per (k = ZEPHYRUM; k < STELAE_NOTARUM; k++)
    {
        id.terrenum   = -2147483647;
        id.orbis      = CCLVI;
        id.cella_x    = -2000000000 + (s32)k;
        id.cella_z    = (s32)k;
        id.castrorum  = k % II;
        (vacuum)stelam_aperire(&p->stelae, &p->eruditio, &id,
            STELAE_IN_PRATO);
        (vacuum)stelam_perficere(&p->stelae, &p->eruditio, &id);
    }
}

/* altera linea longissima est, altera brevis */
interior vacuum
_chartas_implere (
    Possessiones* p)
{
    hic_manens ChartaNotitia n;
                         i32 k;

    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        n.quadrata[k] = (i8)(k & III);
    }
    charta_memoriam_condere(&p->charta, &n, VII, CCLVI);
    charta_notitiam_vacare(&n);
    n.quadrata[M] = CHARTA_INVENTUM;
    charta_memoriam_condere(&p->charta_insulae, &n, I, -512);
}

interior vacuum
_implere (
    Possessiones* p)
{
    possessiones_incipere(p);
    peculium_nummos_addere(&p->peculium, CXXIII);
    p->peculium.res[PECULIUM_CRYSTALLUS]  = II;
    p->peculium.res[PECULIUM_CALIGAE]     = I;
    p->peculium.res[PECULIUM_PINNA]       = III;
    p->peculium.res[PECULIUM_CALCEI]      = II;
    p->peculium.res[PECULIUM_ASSECLA]     = IV;
    p->peculium.res[PECULIUM_FAUCES]      = II;
    p->peculium.formae[I]                 = ASSECLA_SPINA;
    p->peculium.formae[III]               = ASSECLA_FLOS;
    (vacuum)artes_mutare(&p->artes, ZEPHYRUM, IACTUS_FRIGIDA);
    (vacuum)artes_punctum_addere(&p->artes);
    p->artes.experientia = CXXXVII;
    (vacuum)artes_invenire(&p->artes, ARTES_CONCURSUS_VAPOR);
    artes_servare(&p->artes, ZEPHYRUM, V);
    possessiones_nominare(p, "fox", "Crazy Hazel");
    p->locus.notus             = I;
    p->locus.terrenum          = VII;
    p->locus.orbis             = CCLVI;
    p->locus.x                 = -12345;
    p->locus.z                 = 138612;
    p->locus.gyrus             = CCCLIX;
    p->locus_insulae           = p->locus;
    p->locus_insulae.terrenum  = I;
    p->locus_insulae.orbis     = -512;
    p->locus_insulae.x         = 17400;
    p->locus_insulae.z         = 173500;
    p->locus_insulae.gyrus     = CCCXXX;
    p->tempus.notus            = I;
    p->tempus.minuta           = 1439;
    p->tempus.anni             = III;
    p->tempus.dies             = II;
    p->circuli.puncta          = 12340;
    p->circuli.catena          = LVII;
    p->ornatus                 = I;
    _eruditionem_implere(&p->eruditio);
    _chartas_implere(p);
    _stelas_implere(p);
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
             character* via = _via(c, "lusor/possessiones.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("plagula nulla: creatur, nihil habetur");
    possessiones_incipere(&data);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_GRADUS("omnia redeunt");
    _implere(&data);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_BONUS);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_VERUM(artes_habet(&lecta.artes, ZEPHYRUM, IACTUS_FRIGIDA));

    CREDO_GRADUS("et quod minuitur minutum manet");
    artes_reddere_omnes(&data.artes, ZEPHYRUM);
    data.peculium.nummi                  = VII;
    data.peculium.res[PECULIUM_ASSECLA]  = ZEPHYRUM;
    data.peculium.formae[I]              = ASSECLA_SIMPLEX;
    data.peculium.formae[III]            = ASSECLA_SIMPLEX;
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);
    possessiones_claudere(s);
}

interior vacuum
_sectio_recusatur (
    CredoContextus* c)
{
             character* via   = _via(c, "possessiones.volumen");
             character* mala  = _via(c, "mala.volumen");
          Possessiones  data;
          Possessiones  altera;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("ludus alter eandem tenet: sine servando curritur");
    s = possessiones_aperire(via, c->piscina, &data, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_aperire(via, c->piscina, &altera, &status)
        == NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_OCCUPATUS);
    CREDO_AEQUALIS_S32(altera.peculium.nummi, ZEPHYRUM);
    possessiones_claudere(s);

    CREDO_GRADUS("plagula aliena manet ut est");
    CREDO_VERUM(filum_scribere_literis(mala, "non volumen"));
    CREDO_VERUM(possessiones_aperire(mala, c->piscina, &altera, &status)
        == NIHIL);
    CREDO_VERUM(status != LUDUS_SERVATUS_BONUS
        && status != LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(filum_existit(mala));

    CREDO_GRADUS("sine plagula servare nihil agit");
    CREDO_VERUM(possessiones_servare(NIHIL, &altera, ZEPHYRUM));
    possessiones_claudere(NIHIL);
}

interior vacuum
_sectio_transfertur (
    CredoContextus* c)
{
             character* vetus  = _via(c, "aedificium/p.volumen");
             character* nova   = _via(c, "domus/ludus/p.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("sine vetere nihil fit, nec nova creatur");
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M, NIHIL) == POSSESSIONES_NIHIL_TRANSFERENDUM);
    CREDO_FALSUM(filum_existit(vetus));
    CREDO_FALSUM(filum_existit(nova));

    CREDO_GRADUS("vetus in novam, et ipsa manet");
    _implere(&data);
    s = possessiones_aperire(vetus, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    /* adhuc tenetur: nova NON creatur, et postea omnia adsunt */
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M, &status) == POSSESSIONES_TRANSLATIO_FRACTA);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_OCCUPATUS);
    CREDO_FALSUM(filum_existit(nova));
    possessiones_claudere(s);
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MM, NIHIL) == POSSESSIONES_TRANSLATAE);
    CREDO_FALSUM(filum_existit(_via(c,
        "domus/ludus/p.volumen.transitus")));
    CREDO_VERUM(filum_existit(vetus));
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_GRADUS("nova quae iam est numquam obruitur");
    data.peculium.nummi = IX;
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MMM, NIHIL) == POSSESSIONES_NIHIL_TRANSFERENDUM);
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.peculium.nummi, IX);
    possessiones_claudere(s);
}

/* reliquiae transitus interrupti et vetus laesa */
interior vacuum
_sectio_translatio_fracta (
    CredoContextus* c)
{
             character* vetus     = _via(c, "v.volumen");
             character* mala      = _via(c, "laesa.volumen");
             character* nova      = _via(c, "n/p.volumen");
             character* reliquum  = _via(c, "n/p.volumen.transitus");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("vetus laesa: causa dicitur, nova nulla");
    CREDO_VERUM(filum_scribere_literis(mala, "non volumen"));
    CREDO_VERUM(possessiones_transferre(mala, nova, c->piscina, (s64)M,
        &status) == POSSESSIONES_TRANSLATIO_FRACTA);
    CREDO_VERUM(status != LUDUS_SERVATUS_BONUS
        && status != LUDUS_SERVATUS_VACUUS);
    CREDO_FALSUM(filum_existit(nova));

    CREDO_GRADUS("reliquiae laesae cursus prioris non obstant");
    _implere(&data);
    s = possessiones_aperire(vetus, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);
    CREDO_VERUM(filum_directorium_creare_cum_parentibus(_via(c, "n")));
    CREDO_VERUM(filum_scribere_literis(reliquum, "semifactum"));
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MM, NIHIL) == POSSESSIONES_TRANSLATAE);
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);
    possessiones_claudere(s);
}

/* cursus prior plagulam vacuam reliquit, vetus plena manet */
interior vacuum
_sectio_vacua_relicta (
    CredoContextus* c)
{
             character* vetus  = _via(c, "v.volumen");
             character* nova   = _via(c, "n/p.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    _implere(&data);
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    possessiones_claudere(s);
    s = possessiones_aperire(vetus, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    possessiones_claudere(s);

    CREDO_GRADUS("ambae vacuae: nihil fit");
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M, NIHIL) == POSSESSIONES_NIHIL_TRANSFERENDUM);

    CREDO_GRADUS("vetus tenta: nova vacua manet, deinde redit totum");
    s = possessiones_aperire(vetus, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M, NIHIL) == POSSESSIONES_TRANSLATIO_FRACTA);
    possessiones_claudere(s);
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MM, NIHIL) == POSSESSIONES_TRANSLATAE);
    CREDO_VERUM(filum_existit(_via(c, "n/p.volumen.prior-1")));
    CREDO_VERUM(filum_existit(vetus));
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_GRADUS("omnia consumpta: vetus NON redit");
    possessiones_incipere(&data);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MMM, NIHIL) == POSSESSIONES_NIHIL_TRANSFERENDUM);
}

interior vacuum
_sectio_inspicitur (
    CredoContextus* c)
{
               character* via   = _via(c, "i/p.volumen");
               character* mala  = _via(c, "mala.volumen");
            Possessiones  data;
            Possessiones  lecta;
     LudusServatusStatus  status;
    PossessionesServatae* s;
  PossessionesConspectus  visum;

    CREDO_GRADUS("nulla: nec creatur");
    possessiones_inspicere(via, &visum);
    CREDO_AEQUALIS_I32((i32)visum.status, (i32)LUDUS_SERVATUS_VACUUS);
    CREDO_FALSUM(filum_existit(via));

    CREDO_GRADUS("creata sed numquam scripta: vacua; tenta: occupata");
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    possessiones_inspicere(via, &visum);
    CREDO_AEQUALIS_I32((i32)visum.status,
        (i32)LUDUS_SERVATUS_OCCUPATUS);
    possessiones_claudere(s);
    possessiones_inspicere(via, &visum);
    CREDO_AEQUALIS_I32((i32)visum.status, (i32)LUDUS_SERVATUS_VACUUS);

    CREDO_GRADUS("scripta: omnia videntur, et libera manet");
    _implere(&data);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    possessiones_inspicere(via, &visum);
    CREDO_AEQUALIS_I32((i32)visum.status, (i32)LUDUS_SERVATUS_BONUS);
    CREDO_VERUM(memcmp(&data, &visum.p, magnitudo(data)) == ZEPHYRUM);
    CREDO_VERUM(visum.tempus == (s64)MMM);
    CREDO_LITERAE_AEQUALES(visum.p.persona, "fox");
    CREDO_LITERAE_AEQUALES(visum.p.titulus, "Crazy Hazel");
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    possessiones_claudere(s);

    CREDO_GRADUS("aliena manet ut est");
    CREDO_VERUM(filum_scribere_literis(mala, "non volumen"));
    possessiones_inspicere(mala, &visum);
    CREDO_VERUM(visum.status != LUDUS_SERVATUS_BONUS
        && visum.status != LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(filum_existit(mala));

    CREDO_GRADUS("sine loco: nullus manet, prior non redit");
    memset(&data.locus, ZEPHYRUM, magnitudo(data.locus));
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.locus.x, (s32)-12345);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    possessiones_claudere(s);
    CREDO_AEQUALIS_S32(lecta.locus.notus, (s32)ZEPHYRUM);

    CREDO_GRADUS("nomen nimis longum deciditur, reliquiae non manent");
    possessiones_nominare(&data, NIHIL,
        "0123456789012345678901234567890123456789");
    CREDO_AEQUALIS_I32((i32)strlen(data.titulus),
        POSSESSIONES_TITULUS_MENSURA - I);
    possessiones_nominare(&data, NIHIL, "Crazy Hazel");
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);
}

/* linea @tituli cruda in plagula, sine possessionibus lecta aut
 * scripta */
interior vacuum
_lineam_crudam (
         CredoContextus* c,
     constans character* via,
     constans character* titulus,
     constans character* scribenda,
              character* lecta)
{
    hic_manens constans ConstitutioDeclaratio VALORES[] = {
        { "possessiones.artes", CONSTITUTIO_TEXTUS, "", NIHIL, "255",
          NIHIL, NIHIL, "The skill tree", NIHIL, I, VERUM },
        { "possessiones.tempus", CONSTITUTIO_TEXTUS, "", NIHIL, "95",
          NIHIL, NIHIL, "The hour", NIHIL, I, VERUM },
        { "possessiones.locus_insulae", CONSTITUTIO_TEXTUS, "", NIHIL,
          "95", NIHIL, NIHIL, "The place", NIHIL, I, VERUM },
        { "possessiones.locus", CONSTITUTIO_TEXTUS, "", NIHIL, "95",
          NIHIL, NIHIL, "The place", NIHIL, I, VERUM }
    };
      LudusServatusForma  forma;
    LudusServatusNotitia  notitia;
      LudusServatusIndex  index;
             Constitutio* tabula = constitutio_creare(c->piscina);
           LudusServatus* s;
         ConstitutioGrex* grex;
                  chorda  t;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    memset(&index, ZEPHYRUM, magnitudo(index));
    forma.ludus   = "possessiones";
    forma.versio  = I;
    index.tempus  = (s64)MMM;
    CREDO_VERUM(constitutio_modulum_instituere(tabula, "possessiones",
        I,
        NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(tabula, "possessiones",
        VALORES, IV, NIHIL));
    s = ludus_servatus_aperire(via, &forma, tabula, c->piscina,
        &notitia);
    CREDO_NECESSE(s != NIHIL);
    si (scribenda)
    {
        grex = ludus_servatus_gregem_incipere(s, "", (s64)MMM,
            c->piscina);
        constitutio_grex_ponere(grex, titulus,
            constitutio_valor_crudus(chorda_ex_literis(scribenda,
                c->piscina)));
        CREDO_VERUM(ludus_servatus_committere(s, grex, &index, NIHIL));
    }
    t = constitutio_textus(tabula, constitutio_ansa(tabula,
        titulus, CONSTITUTIO_TEXTUS, NIHIL));
    CREDO_NECESSE(t.mensura < CCLVI);
    memcpy(lecta, t.datum, (size_t)t.mensura);
    lecta[t.mensura] = '\0';
    ludus_servatus_claudere(s);
    constitutio_destruere(tabula);
}

interior vacuum
_artes_crudae (
         CredoContextus* c,
     constans character* via,
     constans character* scribenda,
              character* lecta)
{
    _lineam_crudam(c, via, "possessiones.artes", scribenda, lecta);
}

interior i32
_exemplaria_tituli (
         CredoContextus* c,
     constans character* pars)
{
    DirectoriumIterator* iter = directorium_iterator_aperire(
        credo_area(c), c->piscina);
     DirectoriumIntroitus* intro;
                      i32  n = ZEPHYRUM;

    CREDO_NECESSE(iter != NIHIL);
    dum ((intro = directorium_iterator_proximum(iter)) != NIHIL)
    {
        si (chorda_continet(intro->titulus,
            chorda_ex_literis(pars, c->piscina)))
        {
            n++;
        }
    }
    directorium_iterator_claudere(iter);
    redde n;
}

interior i32
_exemplaria (
    CredoContextus* c)
{
    redde _exemplaria_tituli(c, ".artes-");
}

/* plagula aedificationis veteris, quae nomina postea addita nescit.
 * gradus IV: sine ictu; VI: cum tempore; VIII: cum lapidibus et
 * litteris sine tempore (rami soli) */
interior vacuum
_plagulam_veterem_condere (
         CredoContextus* c,
     constans character* via,
                    i32  gradus)
{
#define TEXTUS_CRUDUS(t) { t, CONSTITUTIO_TEXTUS, "", NIHIL, "255", \
        NIHIL, NIHIL, "-", NIHIL, I, VERUM }
    hic_manens constans ConstitutioDeclaratio VALORES[] = {
        TEXTUS_CRUDUS("possessiones.artes"),
        TEXTUS_CRUDUS("possessiones.arcus"),
        TEXTUS_CRUDUS("possessiones.persona"),
        TEXTUS_CRUDUS("possessiones.locus"),
        TEXTUS_CRUDUS("possessiones.tempus"),
        TEXTUS_CRUDUS("possessiones.signa_iaponica"),
        TEXTUS_CRUDUS("possessiones.stelae"),
        { "possessiones.gradus", CONSTITUTIO_NUMERUS, "0", "0",
          "1000000", NIHIL, NIHIL, "-", NIHIL, I, VERUM }
    };
#undef TEXTUS_CRUDUS
    hic_manens constans character* constans ARTIUM =
        "artes 2 1 3 5 16 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0";
    hic_manens constans character* constans LINEAE[] = {
        NIHIL, "", "fox", "1 7 4096 100 -200 90", "1 660 2 1",
        "5:3,17", "7:256:0:5:0:5:1,"
    };
      LudusServatusForma  forma;
    LudusServatusNotitia  notitia;
      LudusServatusIndex  index;
             Constitutio* tabula = constitutio_creare(c->piscina);
           LudusServatus* s;
         ConstitutioGrex* grex;
                     i32  k;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    memset(&index, ZEPHYRUM, magnitudo(index));
    forma.ludus   = "possessiones";
    forma.versio  = I;
    index.tempus  = (s64)MMM;
    CREDO_VERUM(constitutio_modulum_instituere(tabula, "possessiones",
        I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(tabula, "possessiones",
        VALORES, VIII, NIHIL));
    s = ludus_servatus_aperire(via, &forma, tabula, c->piscina,
        &notitia);
    CREDO_NECESSE(s != NIHIL);
    grex = ludus_servatus_gregem_incipere(s, "", (s64)MMM, c->piscina);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        si (   (k == IV && gradus != VI)
            || (k > IV && gradus != VIII))
        {
            perge;
        }
        constitutio_grex_ponere(grex, VALORES[k].titulus,
            constitutio_valor_crudus(chorda_ex_literis(k ? LINEAE[k]
                : ARTIUM, c->piscina)));
    }
    constitutio_grex_ponere(grex, "possessiones.gradus",
        constitutio_valor_numerus(
            (s32)gradus));
    CREDO_VERUM(ludus_servatus_committere(s, grex, &index, NIHIL));
    ludus_servatus_claudere(s);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
             character* via = _via(c, "quarta.volumen");
          Possessiones  lecta;
          Possessiones  iterum;
   LudusServatusStatus  status;
  PossessionesServatae* s;
                   i32  k;

    CREDO_GRADUS("gradus IV sine ictu: aperitur, exemplar fit, puncta"
        " ictuum omnia libera");
    _plagulam_veterem_condere(c, via, IV);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_FALSUM(possessiones_artes_ignotae(s));
    CREDO_VERUM(filum_existit(_via(c, "quarta.volumen.ante-1")));
    CREDO_LITERAE_AEQUALES(lecta.persona, "fox");
    CREDO_AEQUALIS_S32(lecta.locus.x, (s32)C);
    CREDO_AEQUALIS_S32(lecta.tempus.notus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ZEPHYRUM], XVI);
    per (k = ZEPHYRUM; k < ARTES_LUSORES; k++)
    {
        CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ICTUS(k)], ZEPHYRUM);
        CREDO_AEQUALIS_S32(artes_residua(&lecta.artes, ARTES_ICTUS(k)),
            lecta.artes.initium + lecta.artes.merita
            - artes_sumptus(lecta.artes.nodi[k]));
    }

    CREDO_GRADUS("ictus emptus manet, et cetera cum eo");
    (vacuum)artes_ponere(&lecta.artes, ARTES_ICTUS(ZEPHYRUM), I);
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &iterum, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&lecta, &iterum, magnitudo(lecta)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(iterum.artes.nodi[ARTES_ICTUS(ZEPHYRUM)], I);
    CREDO_FALSUM(filum_existit(_via(c, "quarta.volumen.ante-2")));
    possessiones_claudere(s);
}

/* dies personae: linea ipsa, lineae pravae, et aedificatio vetus quae
 * eam nescit */
interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
    hic_manens constans character* constans PRAVAE[] = {
        "laesum", "2 660 1 0", "1 1440 1 0", "1 -1 1 0", "1 660 4 0",
        "1 660 -1 0", "1 660 1 -1", "1 660 1 1000001", "1 660 1", ""
    };
             character* via = _via(c, "tempus.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;
             character  linea[CCLVI];
                   i32  k;

    CREDO_GRADUS("linea servata");
    s = possessiones_aperire(via, c->piscina, &data, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(data.tempus.notus, ZEPHYRUM);
    _implere(&data);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);
    _lineam_crudam(c, via, "possessiones.tempus", NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, "1 1439 3 2");

    CREDO_GRADUS("aedificatio vetus scribit: dies manet");
    _artes_crudae(c, via, "", linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&lecta.tempus, &data.tempus,
        magnitudo(data.tempus)) == ZEPHYRUM);
    possessiones_claudere(s);

    CREDO_GRADUS("linea prava: nullus dies, cetera manent");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PRAVAE)
        / magnitudo(PRAVAE[ZEPHYRUM])); k++)
    {
        _lineam_crudam(c, via, "possessiones.tempus", PRAVAE[k],
            linea);
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_S32(lecta.tempus.notus, ZEPHYRUM);
        CREDO_AEQUALIS_S32(lecta.tempus.minuta, ZEPHYRUM);
        CREDO_AEQUALIS_S32(lecta.peculium.nummi, data.peculium.nummi);
        CREDO_AEQUALIS_S32(lecta.locus.x, data.locus.x);
        possessiones_claudere(s);
    }
}

/* loci duo, insula vetus et nova: neuter alterum tangit, et
 * aedificatio gradus VIII novum nec legit nec delet */
interior vacuum
_sectio_loci (
    CredoContextus* c)
{
    hic_manens constans character* constans PRAVAE[] = {
        "laesum", "2 1 -512 17400 173500 330", "1 1 -512 17400", ""
    };
             character* via = _via(c, "loci.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;
             character  linea[CCLVI];
                   i32  k;

    CREDO_GRADUS("lineae ambae");
    s = possessiones_aperire(via, c->piscina, &data, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(data.locus_insulae.notus, ZEPHYRUM);
    _implere(&data);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);
    _lineam_crudam(c, via, "possessiones.locus", NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, "1 7 256 -12345 138612 359");
    _lineam_crudam(c, via, "possessiones.locus_insulae", NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, "1 1 -512 17400 173500 330");

    CREDO_GRADUS("aedificatio VIII locum suum scribit: novus manet");
    _lineam_crudam(c, via, "possessiones.locus", "1 7 256 5 6 7",
        linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.locus.x, (s32)V);
    CREDO_VERUM(memcmp(&lecta.locus_insulae, &data.locus_insulae,
        magnitudo(data.locus_insulae)) == ZEPHYRUM);

    CREDO_GRADUS("in insula nova ambulatur: locus vetus manet");
    lecta.locus_insulae.x = C;
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
    possessiones_claudere(s);
    _lineam_crudam(c, via, "possessiones.locus", NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, "1 7 256 5 6 7");

    CREDO_GRADUS("oppidum iam stabat: numerus ultimus, et redit");
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.locus_insulae.oppidum, ZEPHYRUM);
    lecta.locus_insulae.oppidum = I;
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
    possessiones_claudere(s);
    _lineam_crudam(c, via, "possessiones.locus_insulae", NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, "1 1 -512 100 173500 330 1");
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.locus_insulae.oppidum, I);
    CREDO_AEQUALIS_S32(lecta.locus_insulae.gyrus, (s32)330);
    possessiones_claudere(s);

    CREDO_GRADUS("linea prava: locus nullus, cetera manent");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PRAVAE)
        / magnitudo(PRAVAE[ZEPHYRUM])); k++)
    {
        _lineam_crudam(c, via, "possessiones.locus_insulae", PRAVAE[k],
            linea);
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_S32(lecta.locus_insulae.notus, ZEPHYRUM);
        CREDO_AEQUALIS_S32(lecta.locus.x, (s32)V);
        CREDO_AEQUALIS_S32(lecta.peculium.nummi, data.peculium.nummi);
        possessiones_claudere(s);
    }
}

/* plagulae ramorum duorum, alter alterum nescit: aedificatio iuncta
 * utramque aperit, nihil perit, quod deest vacuum est */
interior vacuum
_sectio_iuncta (
    CredoContextus* c)
{
    hic_manens constans i32 GRADUS[] = { VI, VIII };
                        i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
                 character* via = _via(c, k ? "octava.volumen"
                     : "sexta.volumen");
              Possessiones  lecta;
              Possessiones  iterum;
       LudusServatusStatus  status;
      PossessionesServatae* s;
                 character  linea[CCLVI];

        CREDO_GRADUS(k ? "lapides et litterae sine tempore"
            : "tempus sine lapidibus et litteris");
        _plagulam_veterem_condere(c, via, GRADUS[k]);
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_FALSUM(possessiones_artes_ignotae(s));
        CREDO_AEQUALIS_I32(lecta.artes.nodi[ZEPHYRUM], XVI);
        CREDO_LITERAE_AEQUALES(lecta.persona, "fox");
        CREDO_AEQUALIS_S32(lecta.locus.x, (s32)C);
        CREDO_AEQUALIS_S32(lecta.tempus.notus, k ? ZEPHYRUM : I);
        CREDO_AEQUALIS_S32(lecta.tempus.minuta, k ? ZEPHYRUM : 660);
        CREDO_AEQUALIS_S32(lecta.tempus.anni, k ? ZEPHYRUM : II);
        CREDO_AEQUALIS_I32(eruditio_signa_numerare(&lecta.eruditio,
            LINGUA_IAPONICA), k ? II : ZEPHYRUM);
        CREDO_AEQUALIS_I32(lecta.stelae.numerus, k ? I : ZEPHYRUM);
        CREDO_AEQUALIS_S32(lecta.locus_insulae.notus, ZEPHYRUM);
        CREDO_VERUM(filum_existit(_via(c, k ? "octava.volumen.ante-1"
            : "sexta.volumen.ante-1")));

        CREDO_GRADUS("omnia simul servantur");
        lecta.tempus.notus   = I;
        lecta.tempus.minuta  = 661;
        (vacuum)eruditio_signum_discere(&lecta.eruditio,
            LINGUA_IAPONICA, IX);
        CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
        possessiones_claudere(s);
        s = possessiones_aperire(via, c->piscina, &iterum, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_VERUM(memcmp(&lecta, &iterum, magnitudo(lecta))
            == ZEPHYRUM);
        possessiones_claudere(s);

        CREDO_GRADUS("aedificatio vetus scribit quod novit: lapides et"
            " litterae manent");
        _lineam_crudam(c, via, "possessiones.tempus", "1 5 3 9",
            linea);
        s = possessiones_aperire(via, c->piscina, &iterum, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_S32(iterum.tempus.minuta, V);
        CREDO_VERUM(memcmp(&lecta.eruditio, &iterum.eruditio,
            magnitudo(lecta.eruditio)) == ZEPHYRUM);
        CREDO_VERUM(memcmp(&lecta.stelae, &iterum.stelae,
            magnitudo(lecta.stelae)) == ZEPHYRUM);
        possessiones_claudere(s);
    }
}

/* puncta olim in arbore quaque tota erant: semel redduntur, etiam si
 * ludus statim clauditur, et nihil partum perit */
interior vacuum
_sectio_puncta_communia (
    CredoContextus* c)
{
             character* via = _via(c, "communia.volumen");
          Possessiones  data;
          Possessiones  lecta;
          Possessiones  iterum;
   LudusServatusStatus  status;
  PossessionesServatae* s;
                   i32  k;

    CREDO_GRADUS("puncta quattuor in arbore quaque impensa");
    s = possessiones_aperire(via, c->piscina, &data, &status);
    CREDO_NECESSE(s != NIHIL);
    data.artes.merita = III;
    per (k = ZEPHYRUM; k < ARTES_GENERA; k++)
    {
        data.artes.nodi[k * ARTES_LUSORES] = XV;
    }
    data.peculium.nummi = V;
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);

    CREDO_GRADUS("aperta omnia reddit; sine servando idem iterum fit");
    per (k = ZEPHYRUM; k < II; k++)
    {
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_S32(lecta.artes.merita, III);
        CREDO_AEQUALIS_S32(artes_residua(&lecta.artes, ZEPHYRUM), IV);
        CREDO_AEQUALIS_I32(lecta.artes.redditae, I);
        CREDO_AEQUALIS_S32(lecta.peculium.nummi, V);
        si (k)
        {
            CREDO_VERUM(possessiones_servare(s, &lecta, (s64)MM));
        }
        possessiones_claudere(s);
    }

    CREDO_GRADUS("servata: nota sola manet, empta non iam redduntur");
    s = possessiones_aperire(via, c->piscina, &iterum, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&lecta, &iterum, magnitudo(lecta)) == ZEPHYRUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_VERUM(artes_mutare(&iterum.artes, ARTES_ICTUS(ZEPHYRUM),
            k) == ARTES_ADDITA);
    }
    CREDO_VERUM(possessiones_servare(s, &iterum, (s64)MMM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&lecta, &iterum, magnitudo(lecta)) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ICTUS(ZEPHYRUM)], XV);
    CREDO_AEQUALIS_I32(lecta.artes.redditae, ZEPHYRUM);
    possessiones_claudere(s);
}

/* plagula ab aedificatione vetere scripta exemplar relinquit antequam
 * mutetur; vetus novam aperit nec arcum amittit */
interior vacuum
_sectio_aedificatio_vetus (
    CredoContextus* c)
{
    hic_manens constans character* constans VETUS =
        "artes 2 1 3 5 16 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0";
    hic_manens constans character* constans TERTIA =
        "artes 3 1 3 5 16 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 16 0 16 0 0 0 0 0 0 0 1 0";
             character* via = _via(c, "a.volumen");
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;
                chorda  ante;
                chorda  exemplar;
             character  linea[CCLVI];
                   i32  k;

    CREDO_GRADUS("plagula vetus: exemplar ante apertum, semel");
    _artes_crudae(c, via, VETUS, linea);
    ante = filum_legere_totum(via, c->piscina);
    per (k = ZEPHYRUM; k < II; k++)
    {
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_I32(lecta.artes.nodi[ZEPHYRUM], XVI);
        CREDO_AEQUALIS_I32(_exemplaria_tituli(c, ".ante-"), I);
        possessiones_claudere(s);
    }
    CREDO_GRADUS("exemplar ordinarium: semel dum contentum idem est");
    CREDO_AEQUALIS_I32(_exemplaria_tituli(c, ".tuta-"), I);
    exemplar = filum_legere_totum(_via(c, "a.volumen.ante-1"),
        c->piscina);
    CREDO_VERUM(ante.mensura > ZEPHYRUM
        && chorda_aequalis(ante, exemplar));

    CREDO_GRADUS("arcus servatur; linea artium forma vetere manet");
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    lecta.artes.nodi[ARTES_ARCUS(ZEPHYRUM)]  = XVI;
    lecta.artes.nodi[ARTES_ICTUS(ZEPHYRUM)]  = XVI;
    lecta.artes.tela[ZEPHYRUM]               = (i32)TELUM_ARCUS;
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
    possessiones_claudere(s);
    _artes_crudae(c, via, NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, VETUS);

    CREDO_GRADUS("aedificatio vetus scribit: arcus manet");
    _artes_crudae(c, via, "artes 2 1 9 5 48 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0", linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_FALSUM(possessiones_artes_ignotae(s));
    CREDO_AEQUALIS_S32(lecta.artes.merita, (s32)IX);
    CREDO_AEQUALIS_S32(experientia_gradus(&lecta.artes), X);
    CREDO_AEQUALIS_S32(lecta.artes.experientia, ZEPHYRUM);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ICTUS(ZEPHYRUM)], XVI);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ARCUS(ZEPHYRUM)], XVI);
    CREDO_AEQUALIS_I32(lecta.artes.tela[ZEPHYRUM], (i32)TELUM_ARCUS);
    possessiones_claudere(s);
    CREDO_AEQUALIS_I32(_exemplaria_tituli(c, ".ante-"), I);

    CREDO_GRADUS("linea versionis tertiae in duas dividitur; ictuum"
        " vacua");
    via = _via(c, "b.volumen");
    _artes_crudae(c, via, TERTIA, linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ARCUS(ZEPHYRUM)], XVI);
    lecta.peculium.nummi = V;
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)M));
    possessiones_claudere(s);
    _artes_crudae(c, via, NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, VETUS);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ARCUS(ZEPHYRUM)], XVI);
    possessiones_claudere(s);

    CREDO_GRADUS("artes ignotae: arcus quoque intactus manet");
    _artes_crudae(c, via, "artes 99 novum", linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_artes_ignotae(s));
    lecta.peculium.nummi = VI;
    CREDO_VERUM(possessiones_servare(s, &lecta, (s64)MM));
    possessiones_claudere(s);
    _artes_crudae(c, via, VETUS, linea);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.peculium.nummi, (s32)VI);
    CREDO_AEQUALIS_I32(lecta.artes.nodi[ARTES_ARCUS(ZEPHYRUM)], XVI);
    possessiones_claudere(s);
}

interior vacuum
_sectio_artes_ignotae (
    CredoContextus* c)
{
    hic_manens constans character* constans LINEAE[] = {
        "artes 99 20 0 0 1 2 3 novum quid", "laesum"
    };
             character* via   = _via(c, "a.volumen");
             character* nova  = _via(c, "b.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;
             character  linea[CCLVI];
                   i32  k;

    _implere(&data);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_FALSUM(possessiones_artes_ignotae(s));
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    possessiones_claudere(s);
    CREDO_AEQUALIS_I32(_exemplaria(c), ZEPHYRUM);

    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_GRADUS("linea ignota manet dum cetera servantur");
        _artes_crudae(c, via, LINEAE[k], linea);
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_VERUM(possessiones_artes_ignotae(s));
        /* aedificatio quae cetera nomina nescit ea non delevit */
        CREDO_AEQUALIS_S32(lecta.peculium.res[PECULIUM_FAUCES],
            (s32)II);
        CREDO_AEQUALIS_I32(_exemplaria(c), k + I);
        lecta.peculium.nummi = (s32)(M + k);
        CREDO_VERUM(possessiones_servare(s, &lecta, (s64)(II * MM)));
        possessiones_claudere(s);
        _artes_crudae(c, via, NIHIL, linea);
        CREDO_LITERAE_AEQUALES(linea, LINEAE[k]);

        CREDO_GRADUS("iterum aperta: exemplar alterum non fit");
        s = possessiones_aperire(via, c->piscina, &lecta, &status);
        CREDO_NECESSE(s != NIHIL);
        CREDO_AEQUALIS_S32(lecta.peculium.nummi, (s32)(M + k));
        possessiones_claudere(s);
        CREDO_AEQUALIS_I32(_exemplaria(c), k + I);
    }

    CREDO_GRADUS("translatio lineam ignotam secum fert");
    CREDO_VERUM(possessiones_transferre(via, nova, c->piscina,
        (s64)(II * MM), NIHIL) == POSSESSIONES_TRANSLATAE);
    _artes_crudae(c, nova, NIHIL, linea);
    CREDO_LITERAE_AEQUALES(linea, LINEAE[I]);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "translatio_fracta", _sectio_translatio_fracta, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "vacua_relicta", _sectio_vacua_relicta, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "artes_ignotae", _sectio_artes_ignotae, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "inspicitur", _sectio_inspicitur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aedificatio_vetus", _sectio_aedificatio_vetus, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "quarta", _sectio_quarta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iuncta", _sectio_iuncta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "communia", _sectio_puncta_communia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatur", _sectio_recusatur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transfertur", _sectio_transfertur, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("possessiones", SECTIONES);
}
