/* probatio_ludus_servatus.c - ludi servati: circuitus, interitus in
 * media scriptione, discus plenus, damnum, versio novior, sera,
 * additamentum absens, revocatio editionis */
#include "latina.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "credo.h"
#include "filum.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "scrinium.h"
#include "volumen.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "ludus.vis", CONSTITUTIO_NUMERUS, "5", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, FALSUM },
    { "ludus.nummi", CONSTITUTIO_NUMERUS, "0", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM },
    { "ludus.nota", CONSTITUTIO_TEXTUS, "", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM }
};

hic_manens constans ConstitutioDeclaratio VALORES_BOREAE[] = {
    { "boreas.nives", CONSTITUTIO_NUMERUS, "0", NIHIL, NIHIL, NIHIL,
      NIHIL, NIHIL, NIHIL, I, VERUM }
};

hic_manens constans LudusServatusForma FORMA = { "proba", II, NIHIL };

interior chorda
_c (
    constans character* s)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)s;
    c.mensura  = (i32)strlen(s);
    redde c;
}

interior Constitutio*
_tabula (
    Piscina* piscina,
        b32  cum_borea)
{
                Constitutio* t = constitutio_creare(piscina);
    ConstitutioAdditamentum  a;

    CREDO_VERUM(constitutio_modulum_instituere(t, "ludus", I, NIHIL));
    CREDO_VERUM(constitutio_valores_declarare(t, "ludus", VALORES, III,
        NIHIL));
    si (cum_borea)
    {
        memset(&a, ZEPHYRUM, magnitudo(a));
        a.titulus = "boreas";
        CREDO_VERUM(constitutio_additamentum_instituere(t, &a, NIHIL));
        CREDO_VERUM(constitutio_valores_declarare(t, "boreas",
            VALORES_BOREAE, I, NIHIL));
    }
    redde t;
}

interior constans character*
_via (
         CredoContextus* c,
     constans character* titulus)
{
    character via[DXII];

    sprintf(via, "%.300s/%.100s", credo_area(c), titulus);
    redde chorda_ut_cstr(chorda_ex_literis(via, c->piscina),
        c->piscina);
}

interior s32
_valor (
    constans Constitutio* t,
      constans character* titulus)
{
    redde constitutio_numerus(t, constitutio_ansa(t, titulus,
        CONSTITUTIO_NULLUM, NIHIL));
}

interior b32
_servare (
          LudusServatus* s,
     constans character* additamentum,
     constans character* titulus,
                    s32  valor,
                Piscina* piscina)
{
    LudusServatusIndex  index;
       ConstitutioGrex* g = ludus_servatus_gregem_incipere(s,
           additamentum, 1000L + valor, piscina);
             character summa[LXIV];

    constitutio_grex_ponere(g, titulus,
        constitutio_valor_numerus(valor));
    sprintf(summa, "nummi\n%d", (integer)valor);
    index.campus    = _c("hortus");
    index.sigillum  = _c("abc");
    index.summa     = chorda_ex_literis(summa, piscina);
    index.tempus    = 1000L + valor;
    redde ludus_servatus_committere(s, g, &index, NIHIL);
}

interior LudusServatusStatus
_status (
         CredoContextus* c,
     constans character* via)
{
    redde ludus_servatus_inspicere(via, &FORMA, c->piscina).status;
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
      constans character* via  = _via(c, "servata/a/1.ludus");
             Constitutio* t    = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;

    CREDO_GRADUS("inspectio nihil creat");
    CREDO_AEQUALIS_I32(_status(c, via), LUDUS_SERVATUS_VACUUS);
    CREDO_FALSUM(filum_directorium_existit(_via(c, "servata")));

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_VACUUS);
    CREDO_AEQUALIS_I32(ludus_servatus_campum_conferre(s, _c("hortus"),
        _c("abc")), LUDUS_SERVATUS_CAMPUS_NOVUS);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", III, c->piscina));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", VII, c->piscina));
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(ludus_servatus_acta(s)),
        II);
    CREDO_GRADUS("quod progredi non licet recusatur, nihil perit");
    CREDO_FALSUM(_servare(s, "", "ludus.vis", IX, c->piscina));
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), VII);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", VIII, c->piscina));
    ludus_servatus_claudere(s);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), ZEPHYRUM);

    n = ludus_servatus_inspicere(via, &FORMA, c->piscina);
    CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_BONUS);
    CREDO_CHORDA_AEQUALIS_LITERIS(n.index.summa, "nummi 8");
    CREDO_CHORDA_AEQUALIS_LITERIS(n.index.campus, "hortus");
    CREDO_VERUM(n.index.tempus == 1008L);
    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), VIII);
    CREDO_GRADUS("campus idem, mutatus");
    CREDO_AEQUALIS_I32(ludus_servatus_campum_conferre(s, _c("hortus"),
        _c("abc")), LUDUS_SERVATUS_CAMPUS_IDEM);
    CREDO_AEQUALIS_I32(ludus_servatus_campum_conferre(s, _c("hortus"),
        _c("abd")), LUDUS_SERVATUS_CAMPUS_MUTATUS);
    ludus_servatus_claudere(s);
    ludus_servatus_claudere(NIHIL);
    constitutio_destruere(t);
}

/* editio hominis et progressus historias suas habent */
interior vacuum
_sectio_revocare (
    CredoContextus* c)
{
             Constitutio* t = _tabula(c->piscina, FALSUM);
                 Volumen* manus = volumen_creare(c->piscina, _via(c,
                     "manus.db"));
         ConstitutioActa* acta = constitutio_acta_aperire(t,
             CONSTITUTIO_MANUS, manus, NIHIL, c->piscina, NIHIL);
           LudusServatus* s;
    LudusServatusNotitia  n;
       ConstitutioAuctor  auctor;

    CREDO_NECESSE_NON_NIHIL(acta);
    s = ludus_servatus_aperire(_via(c, "1.ludus"), &FORMA, t,
        c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    auctor.auctor        = _c("Fran");
    auctor.additamentum  = _c("");
    auctor.tempus        = I;
    CREDO_VERUM(constitutio_ponere(t, CONSTITUTIO_MANUS, &auctor,
        "ludus.vis", constitutio_valor_numerus(IX), NIHIL));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", IV, c->piscina));
    CREDO_VERUM(constitutio_acta_revocare(acta));
    CREDO_AEQUALIS_S32(_valor(t, "ludus.vis"), V);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), IV);
    CREDO_VERUM(constitutio_acta_reficere(acta));
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), IV);
    ludus_servatus_claudere(s);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.vis"), IX);
    constitutio_acta_claudere(acta);
    volumen_claudere(manus);
    constitutio_destruere(t);
}

interior chorda
_octeti (
         CredoContextus* c,
     constans character* via)
{
    redde filum_existit(via) ? filum_legere_totum(via, c->piscina)
        : _c("");
}

/* INTERITUS: quod in disco est quolibet momento scriptionis - plagula
 * et praefixum quodvis actorum eius ("-wal") - servatum prius aut
 * novum integrum dat, numquam aliud */
interior vacuum
_sectio_interitus (
    CredoContextus* c)
{
      constans character* via            = _via(c, "1.ludus");
      constans character* diarium        = _via(c, "1.ludus-wal");
      constans character* copia          = _via(c, "copia.ludus");
      constans character* copia_diarii   = _via(c, "copia.ludus-wal");
      constans character* copia_indicis  = _via(c, "copia.ludus-shm");
             Constitutio* t              = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;
                  chorda  corpus;
                  chorda  ante;
                  chorda  post;
                  chorda  pars;
                     i32  k;
                     i32  vetera  = ZEPHYRUM;
                     i32  nova    = ZEPHYRUM;

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", I, c->piscina));
    corpus  = _octeti(c, via);
    ante    = _octeti(c, diarium);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", II, c->piscina));
    post    = _octeti(c, diarium);
    CREDO_VERUM(chorda_aequalis(corpus, _octeti(c, via)));
    CREDO_NECESSE(post.mensura > ante.mensura);
    ludus_servatus_claudere(s);
    per (k = ZEPHYRUM; k <= LX; k++)
    {
        si (filum_existit(copia_diarii))
        {
            CREDO_VERUM(filum_delere(copia_diarii));
        }
        si (filum_existit(copia_indicis))
        {
            CREDO_VERUM(filum_delere(copia_indicis));
        }
        pars.datum    = post.datum;
        pars.mensura  = ante.mensura
            + (post.mensura - ante.mensura) / LX * k;
        pars.mensura = k == LX ? post.mensura : pars.mensura;
        CREDO_VERUM(filum_scribere(copia, corpus));
        CREDO_VERUM(filum_scribere(copia_diarii, pars));
        s = ludus_servatus_aperire(copia, &FORMA, t, c->piscina, &n);
        CREDO_NECESSE_NON_NIHIL(s);
        CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_BONUS);
        vetera  += _valor(t, "ludus.nummi") == I ? I : ZEPHYRUM;
        nova    += _valor(t, "ludus.nummi") == II ? I : ZEPHYRUM;
        CREDO_VERUM(n.index.tempus == 1000L
            + _valor(t, "ludus.nummi"));
        ludus_servatus_claudere(s);
    }
    CREDO_AEQUALIS_I32(vetera + nova, LXI);
    CREDO_VERUM(vetera > ZEPHYRUM && nova > ZEPHYRUM);

    CREDO_GRADUS("creatio interrupta pro nihilo habetur");
    CREDO_VERUM(filum_scribere(_via(c, "2.ludus.novum"),
        _c("semifactum")));
    CREDO_VERUM(filum_scribere(_via(c, "2.ludus.novum-wal"),
        _c("semifactum")));
    CREDO_AEQUALIS_I32(_status(c, _via(c, "2.ludus")),
        LUDUS_SERVATUS_VACUUS);
    s = ludus_servatus_aperire(_via(c, "2.ludus"), &FORMA, t,
        c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", I, c->piscina));
    ludus_servatus_claudere(s);
    CREDO_FALSUM(filum_existit(_via(c, "2.ludus.novum")));
    constitutio_destruere(t);
}

interior vacuum
_sectio_discus_plenus (
    CredoContextus* c)
{
      constans character* via  = _via(c, "1.ludus");
             Constitutio* t    = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;
         ConstitutioGrex* g;
      LudusServatusIndex  index;
               character* longus_textus;
      constans character* scriptum;

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", VI, c->piscina));
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(
        ludus_servatus_volumen(s)), "PRAGMA max_page_count = 1"));
    longus_textus = (character*)piscina_allocare(c->piscina, 200001u);
    memset(longus_textus, 'a', 200000u);
    longus_textus[200000u] = '\0';
    scriptum = longus_textus;
    g = ludus_servatus_gregem_incipere(s, "", II, c->piscina);
    constitutio_grex_ponere(g, "ludus.nota",
        constitutio_valor_crudus(_c(scriptum)));
    constitutio_grex_ponere(g, "ludus.nummi",
        constitutio_valor_numerus(IX));
    memset(&index, ZEPHYRUM, magnitudo(index));
    CREDO_FALSUM(ludus_servatus_committere(s, g, &index, NIHIL));
    CREDO_GRADUS("tabula et plagula ad prius redeunt, ludus pergit");
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), VI);
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(
        ludus_servatus_volumen(s)),
        "PRAGMA max_page_count = 1000000"));
    CREDO_GRADUS("index non scriptus: acta iam applicata redeunt");
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(
        ludus_servatus_volumen(s)), "CREATE TEMP TRIGGER vetat BEFORE"
        " INSERT ON praesentia BEGIN SELECT RAISE(ABORT, 'x'); END"));
    CREDO_FALSUM(_servare(s, "", "ludus.nummi", IX, c->piscina));
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), VI);
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(ludus_servatus_acta(s)),
        I);
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(
        ludus_servatus_volumen(s)), "DROP TRIGGER vetat"));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", VII, c->piscina));
    ludus_servatus_claudere(s);
    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), VII);
    CREDO_AEQUALIS_I32(constitutio_acta_numerus(ludus_servatus_acta(s)),
        II);
    ludus_servatus_claudere(s);
    constitutio_destruere(t);
}

interior i32
_quaerere_octetos (
                 chorda  textus,
     constans character* quid)
{
    i32 n = (i32)strlen(quid);
    i32 k;

    per (k = ZEPHYRUM; k + n <= textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, quid, n) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde textus.mensura;
}

interior vacuum
_sectio_damnum (
    CredoContextus* c)
{
      constans character* via    = _via(c, "1.ludus");
      constans character* laesa  = _via(c, "laesa.ludus");
             Constitutio* t      = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;
                  chorda  sana;
                  chorda  octeti;
                  chorda  nova;
                     i32  k;
                     i32  recusata = ZEPHYRUM;

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", 7654L, c->piscina));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", 8765L, c->piscina));
    ludus_servatus_claudere(s);
    sana = _octeti(c, via);

    CREDO_GRADUS("vacua, truncata, aliena: recusantur, octeti manent");
    octeti = sana;
    per (k = ZEPHYRUM; k < V; k++)
    {
        octeti.mensura = sana.mensura / V * k;
        CREDO_VERUM(filum_scribere(laesa, octeti));
        CREDO_AEQUALIS_I32(_status(c, laesa), LUDUS_SERVATUS_LAESUS);
        CREDO_NIHIL(ludus_servatus_aperire(laesa, &FORMA, t,
            c->piscina, &n));
        CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_LAESUS);
        CREDO_VERUM(chorda_aequalis(_octeti(c, laesa), octeti));
    }

    CREDO_GRADUS("numerus unus in acto mutatus");
    octeti  = chorda_transcribere(sana, c->piscina);
    k       = _quaerere_octetos(octeti, "valor=\"7654\"");
    CREDO_NECESSE(k < octeti.mensura);
    octeti.datum[k + VII] = '9';
    CREDO_VERUM(filum_scribere(laesa, octeti));
    CREDO_AEQUALIS_I32(_status(c, laesa), LUDUS_SERVATUS_LAESUS);

    CREDO_GRADUS("octetus quilibet: recusatur aut nihil mutat");
    per (k = XI; k < sana.mensura; k += 997u)
    {
        octeti           = chorda_transcribere(sana, c->piscina);
        octeti.datum[k]  = (i8)(octeti.datum[k] ^ 0x55u);
        CREDO_VERUM(filum_scribere(laesa, octeti));
        s = ludus_servatus_aperire(laesa, &FORMA, t, c->piscina, &n);
        si (s)
        {
            CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), 8765L);
            ludus_servatus_claudere(s);
        }
        alioquin
        {
            recusata++;
        }
    }
    CREDO_VERUM(recusata > ZEPHYRUM);

    CREDO_GRADUS("seposita manet, locus vacat");
    CREDO_VERUM(filum_scribere(laesa, _c("fractum")));
    CREDO_VERUM(ludus_servatus_seponere(laesa, c->piscina, &nova));
    CREDO_CHORDA_AEQUALIS_LITERIS(_octeti(c, chorda_ut_cstr(nova,
        c->piscina)), "fractum");
    CREDO_AEQUALIS_I32(_status(c, laesa), LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(ludus_servatus_seponere(laesa, c->piscina, NIHIL));
    CREDO_VERUM(filum_scribere(laesa, _c("iterum")));
    CREDO_VERUM(ludus_servatus_seponere(laesa, c->piscina, &nova));
    CREDO_VERUM(filum_existit(_via(c, "laesa.ludus.prior-2")));
    constitutio_destruere(t);
}

interior vacuum
_sectio_versiones (
    CredoContextus* c)
{
      constans character* via  = _via(c, "1.ludus");
             Constitutio* t    = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;
      LudusServatusForma  alia = FORMA;
                 Volumen* vol;
                  chorda  clavis = chorda_ex_literis("servatus/index",
                      c->piscina);

    alia.versio  = III;
    s            = ludus_servatus_aperire(via, &alia, t, c->piscina,
        &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", VI, c->piscina));
    ludus_servatus_claudere(s);

    CREDO_GRADUS("data ludi novioris");
    n = ludus_servatus_inspicere(via, &FORMA, c->piscina);
    CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_NOVIOR);
    CREDO_AEQUALIS_I32(n.versio, III);
    CREDO_NIHIL(ludus_servatus_aperire(via, &FORMA, t, c->piscina,
        &n));
    alia.versio  = IV;
    CREDO_AEQUALIS_I32(ludus_servatus_inspicere(via, &alia,
        c->piscina).status, LUDUS_SERVATUS_BONUS);
    alia.ludus = "alius";
    CREDO_AEQUALIS_I32(ludus_servatus_inspicere(via, &alia,
        c->piscina).status, LUDUS_SERVATUS_ALIENUS);

    CREDO_GRADUS("forma novior, migratio ignota");
    vol = volumen_aperire(c->piscina, via);
    CREDO_NECESSE_NON_NIHIL(vol);
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(vol),
        "INSERT INTO _migrationes (versio) VALUES (999)"));
    volumen_claudere(vol);
    CREDO_AEQUALIS_I32(_status(c, via), LUDUS_SERVATUS_NOVIOR);
    vol = volumen_aperire(c->piscina, via);
    CREDO_NECESSE_NON_NIHIL(vol);
    CREDO_VERUM(scrinium_exsequi(volumen_scrinium(vol),
        "DELETE FROM _migrationes WHERE versio = 999"));
    CREDO_VERUM(volumen_praesens_ponere(vol, clavis,
        _c("forma 2\nres novae\n")));
    volumen_claudere(vol);
    CREDO_AEQUALIS_I32(_status(c, via), LUDUS_SERVATUS_NOVIOR);
    CREDO_NIHIL(ludus_servatus_aperire(via, &FORMA, t, c->piscina,
        &n));
    constitutio_destruere(t);
}

interior vacuum
_sectio_sera (
    CredoContextus* c)
{
      constans character* via  = _via(c, "1.ludus");
             Constitutio* t    = _tabula(c->piscina, FALSUM);
             Constitutio* u    = _tabula(c->piscina, FALSUM);
           LudusServatus* s;
    LudusServatusNotitia  n;

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "", "ludus.nummi", I, c->piscina));
    CREDO_NIHIL(ludus_servatus_aperire(via, &FORMA, u, c->piscina,
        &n));
    CREDO_AEQUALIS_I32(n.status, LUDUS_SERVATUS_OCCUPATUS);
    CREDO_AEQUALIS_I32(_status(c, via), LUDUS_SERVATUS_OCCUPATUS);
    CREDO_FALSUM(ludus_servatus_seponere(via, c->piscina, NIHIL));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", II, c->piscina));
    ludus_servatus_claudere(s);
    s = ludus_servatus_aperire(via, &FORMA, u, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_S32(_valor(u, "ludus.nummi"), II);
    ludus_servatus_claudere(s);
    constitutio_destruere(t);
    constitutio_destruere(u);
}

/* progressus additamenti remoti seponitur, etiam per ludos novos, et
 * redit */
interior vacuum
_sectio_additamentum (
    CredoContextus* c)
{
      constans character* via  = _via(c, "1.ludus");
             Constitutio* t    = _tabula(c->piscina, VERUM);
           LudusServatus* s;
    LudusServatusNotitia  n;
                     Xar* l;
                     i32  k;

    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_VERUM(_servare(s, "boreas", "boreas.nives", XII,
        c->piscina));
    CREDO_VERUM(_servare(s, "", "boreas.nives", XIII, c->piscina));
    CREDO_VERUM(_servare(s, "", "ludus.nummi", I, c->piscina));
    ludus_servatus_claudere(s);
    constitutio_destruere(t);

    per (k = ZEPHYRUM; k < II; k++)
    {
        t = _tabula(c->piscina, FALSUM);
        s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
        CREDO_NECESSE_NON_NIHIL(s);
        l = constitutio_acta_suspensa(ludus_servatus_acta(s),
            c->piscina);
        CREDO_AEQUALIS_I32(xar_numerus(l), II);
        CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), (s32)(k + I));
        CREDO_VERUM(_servare(s, "", "ludus.nummi", (s32)(k + II),
            c->piscina));
        ludus_servatus_claudere(s);
        constitutio_destruere(t);
    }
    t = _tabula(c->piscina, VERUM);
    s = ludus_servatus_aperire(via, &FORMA, t, c->piscina, &n);
    CREDO_NECESSE_NON_NIHIL(s);
    CREDO_AEQUALIS_S32(_valor(t, "boreas.nives"), XIII);
    CREDO_AEQUALIS_S32(_valor(t, "ludus.nummi"), III);
    CREDO_AEQUALIS_I32(xar_numerus(constitutio_acta_suspensa(
        ludus_servatus_acta(s), c->piscina)), ZEPHYRUM);
    ludus_servatus_claudere(s);
    constitutio_destruere(t);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "revocare", _sectio_revocare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "interitus", _sectio_interitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "discus plenus", _sectio_discus_plenus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "damnum", _sectio_damnum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "versiones", _sectio_versiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sera", _sectio_sera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "additamentum", _sectio_additamentum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ludus_servatus", SECTIONES);
}
