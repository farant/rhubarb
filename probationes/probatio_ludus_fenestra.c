/* probatio_ludus_fenestra.c - quadrum unum sine fenestra: pulsus ->
 * pingere -> delineare; mensurae */
#include "latina.h"
#include "piscina.h"
#include "internamentum.h"
#include "xar.h"
#include "color.h"
#include "thema.h"
#include "fenestra.h"
#include "insula.h"
#include "actio.h"
#include "figura.h"
#include "dispensator.h"
#include "delineare_mandata.h"
#include "ludus_fenestra.h"
#include "ludus_toy.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

/* pulsus probandus (vicus-latera S1c) */
nomen structura {
    i32 vocationes;
    b32 reddere;
} PulsusProbandus;

interior b32
pulsus_probandus (
    vacuum* ctx)
{
    PulsusProbandus* p;

    p              = (PulsusProbandus*)ctx;
    p->vocationes  += I;
    redde p->reddere;
}

/* vicus quies T5: mora applicationis (ctx = Mora*) */
interior Mora
mora_applicationis (
    vacuum* ctx)
{
    redde *(Mora*)ctx;
}

interior vacuum
timer_nullus (
    vacuum* ctx)
{
    (vacuum)ctx;
}

/* scenarium unum: gradus fenestram eandem (repositorium, dispensator,
 * tabula) ordine mutant - quadra, mandata, pulsus a gradu priore
 * pendent - ergo una sectio cum gradibus nominatis */
interior vacuum
_sectio_prima (
    CredoContextus* c)
{
                                    Piscina* piscina;
                        InternamentumChorda* intern;
                         InsulaRepositorium* repo;
                             ActioRegistrum* reg;
                                  ToyStatus  toy;
                                Dispensator* d;
                            FiguraRegistrum* figurae;
                            TabulaPixelorum* t;
                              LudusFenestra* lf;
                                    Eventus  e;
                                        i32  n0;
                                        i32  n1;

    piscina  = c->piscina;
    intern   = internamentum_creare(piscina);
    thema_initiare();
    repo = insula_repositorium_creare(piscina, intern,
        "<insula/>");
    reg  = actio_registrum_creare(piscina, intern);
    memset(&toy, ZEPHYRUM, magnitudo(ToyStatus));
    toy_registrare(reg, &toy);
    d = dispensator_creare(piscina, intern, repo, reg, toy_componere,
                           &toy, CCC);
    figurae = figura_registrum_creare(piscina);
    CREDO_VERUM(figura_registrare(figurae, PARTES_BOTTONE, ZEPHYRUM,
                                  figura_finium, NIHIL));
    t  = tabula_pixelorum_creare_nuda(piscina, CC, C);
    lf = ludus_fenestra_creare(piscina, d, figurae, ZEPHYRUM, NIHIL,
        NIHIL,
                               t);
    CREDO_NON_NIHIL(lf);

    CREDO_GRADUS("Mora: nulla ante quadrum primum");
    CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), ZEPHYRUM);

    CREDO_GRADUS("Quadrum: pulsus, pingere, delineare");
    n0 = toy.compositiones;
    ludus_quadrum(lf, M);
    CREDO_AEQUALIS_I32(lf->mensurae.quadra, I);
    /* post quadrum primum: quies dispensatoris (CCC) - fenestra
     * otiosa exspectat, non perscrutatur in ansa */
    CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), CCC);
    /* 013 B1: magnitudo initialis nuntiata (tabula CC x C) */
    CREDO_NON_NIHIL(insula_attributum(repo,
        "superficies_latitudo"));
    si (insula_attributum(repo,
        "superficies_latitudo"))
    {
        CREDO_CHORDA_AEQUALIS_LITERIS(*insula_attributum(repo,
            "superficies_latitudo"), "200");
        CREDO_CHORDA_AEQUALIS_LITERIS(*insula_attributum(repo,
            "superficies_altitudo"), "100");
    }
    /* pulsus recomposuit */
    CREDO_VERUM(toy.compositiones > n0);
    /* coetus x3 + rect */
    CREDO_VERUM(mandata_numerus(lf->mandata) >= III);
    /* b1 (10,10,50,20) fines vacui colore COLOR_BORDER: angulus
     * (10,10) */
    CREDO_AEQUALIS_I32(tabula_pixelorum_obtinere_pixelum(t, X, X),
        color_ad_pixelum(thema_color(COLOR_BORDER)));
        CREDO_VERUM(lf->mensurae.ms_quadri_maximum >= ZEPHYRUM);
    n1 = mandata_numerus(lf->mandata);

    CREDO_GRADUS("Eventus sine tempore stampatur; quadrum II");
    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus        = EVENTUS_MUS_DEPRESSUS;
    e.datum.mus.x  = XXXV;
    e.datum.mus.y  = XX;
    ludus_fenestra_tractare(lf, &e, M + L);
    CREDO_NON_NIHIL(insula_attributum(repo,
        "numerus"));
    ludus_quadrum(lf, M + C);
    CREDO_AEQUALIS_I32(lf->mensurae.quadra, II);
    /* piscina quadri vacatur: mandata nova, non accumulata */
    CREDO_AEQUALIS_I32(mandata_numerus(lf->mandata), n1);

    CREDO_GRADUS("vicus-latera S1c: pingendum");
    {
        PulsusProbandus pp;

        /* sine pulsu: semper (mores prior) */
        CREDO_VERUM(ludus_fenestra_pingendum(lf, FALSUM, M + CC));
        pp.vocationes  = ZEPHYRUM;
        pp.reddere     = FALSUM;
        ludus_fenestra_pulsum_ponere(lf, pulsus_probandus, &pp);
        ludus_quadrum(lf, M + CC);
        /* otiosum: nihil novi, quadrum omittitur */
        CREDO_FALSUM(ludus_fenestra_pingendum(lf, FALSUM, M + CCC));
        CREDO_AEQUALIS_I32(pp.vocationes, I);
        /* eventa: pingendum */
        CREDO_VERUM(ludus_fenestra_pingendum(lf, VERUM, M + CCC));
        /* pulsus mutatum: pingendum */
        pp.reddere = VERUM;
        CREDO_VERUM(ludus_fenestra_pingendum(lf, FALSUM, M + CCC));
        pp.reddere = FALSUM;
        /* status mutatus sine eventu in hac iteratione (e.g. horologium
         * dispensatoris): pulsus eius recomponit -> pingendum */
        memset(&e, ZEPHYRUM, magnitudo(Eventus));
        e.genus        = EVENTUS_MUS_DEPRESSUS;
        e.datum.mus.x  = XXXV;
        e.datum.mus.y  = XX;
        dispensator_tractare(lf->d, &e);
        CREDO_VERUM(ludus_fenestra_pingendum(lf, FALSUM, M + CD));
        ludus_quadrum(lf, M + CD);
        CREDO_FALSUM(ludus_fenestra_pingendum(lf, FALSUM, M + D));
        /* partes separatae: agere non pingit; mutatum post agere
         * ultimum pingendum manet, agere iterum id capit */
        {
            i32 quadra = lf->mensurae.quadra;

            ludus_quadrum_agere(lf, M + D);
            ludus_quadrum_agere(lf, M + D);
            CREDO_AEQUALIS_I32(lf->mensurae.quadra, quadra);
            ludus_quadrum_pingere(lf);
            CREDO_AEQUALIS_I32(lf->mensurae.quadra, quadra + I);
            CREDO_FALSUM(ludus_fenestra_pingendum(lf, FALSUM, M + D));
            ludus_quadrum_agere(lf, M + D);
            dispensator_tractare(lf->d, &e);
            ludus_quadrum_pingere(lf);
            CREDO_VERUM(ludus_fenestra_pingendum(lf, FALSUM, M + D));
            ludus_quadrum_agere(lf, M + D);
            ludus_quadrum_pingere(lf);
            CREDO_FALSUM(ludus_fenestra_pingendum(lf, FALSUM, M + D));
        }
        ludus_fenestra_pulsum_ponere(lf, NIHIL, NIHIL);
        CREDO_VERUM(ludus_fenestra_pingendum(lf, FALSUM, M + D));

        /* vicus quies T1: mensurae.pulsus = vocationes pulsatoris (sine
         * pulsatore nihil numeratur) */
        CREDO_AEQUALIS_S64(lf->mensurae.pulsus, (s64)pp.vocationes);
        ludus_fenestra_pulsum_ponere(lf, pulsus_probandus, &pp);
        (vacuum)ludus_fenestra_pingendum(lf, FALSUM, M + DC);
        (vacuum)ludus_fenestra_pingendum(lf, FALSUM, M + DCC);
        CREDO_AEQUALIS_S64(lf->mensurae.pulsus, (s64)pp.vocationes);
        ludus_fenestra_pulsum_ponere(lf, NIHIL, NIHIL);
        (vacuum)ludus_fenestra_pingendum(lf, FALSUM, M + DCCC);
        CREDO_AEQUALIS_S64(lf->mensurae.pulsus, (s64)pp.vocationes);
    }

    CREDO_GRADUS("vicus quies T5: mora quietis");
    {
        Reactor* reactor;
           Mora  app;
           Mora  m;

        /* sine quiete: quies dispensatoris (mos vetus) */
        CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), CCC);
        app = -I;
        ludus_fenestra_quietem_ponere(lf, mora_applicationis, &app,
            NIHIL);
        /* nihil debitum: -1 (ansa sine fine exspectat) */
        CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), -I);
        app = III * M;
        CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), III * M);
        reactor = reactor_creare(piscina);
        (vacuum)reactor_timer_adicere(reactor, CCL, FALSUM,
            timer_nullus,
            NIHIL);
        ludus_fenestra_quietem_ponere(lf, mora_applicationis, &app,
            reactor);
        m = ludus_fenestra_mora(lf);
        CREDO_VERUM(m > CC && m <= CCL);
        /* pan sordidum: dispensator effusionem post quies_ms petit */
        ludus_fenestra_quietem_ponere(lf, NIHIL, NIHIL, NIHIL);
        CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), -I);
        lf->d->motus.sordida = VERUM;
        lf->d->motus.tempus_ultimae_mutationis = fenestra_tempus_ms();
        m = ludus_fenestra_mora(lf);
        CREDO_VERUM(m > CC && m <= CCC);
        dispensator_pulsare(lf->d, fenestra_tempus_ms() + CCC);
        CREDO_AEQUALIS_S64(ludus_fenestra_mora(lf), -I);
        reactor_destruere(reactor);
    }

    CREDO_GRADUS("013 B3b: tabula ad fenestram (scala servata)");
    {
        TabulaPixelorum* t2 = tabula_pixelorum_creare_nuda(piscina, CC,
            C);
                    i32* prima;

        t2->scala  = 2.0f;   /* fenestra CD x CC punctorum */
        prima      = t2->pixela;
        CREDO_VERUM(tabula_pixelorum_ad_fenestram(t2, piscina, CCC,
            CLX));
        CREDO_AEQUALIS_I32(t2->latitudo, CL);
        CREDO_AEQUALIS_I32(t2->altitudo, LXXX);
        CREDO_VERUM(t2->scala == 2.0f);
        CREDO_AEQUALIS_I32(t2->fenestra_latitudo, CCC);
        /* minor: memoria eadem */
        CREDO_VERUM(t2->pixela == prima);
        CREDO_VERUM(tabula_pixelorum_ad_fenestram(t2, piscina, DC, CD));
        CREDO_AEQUALIS_I32(t2->latitudo, CCC);
        CREDO_AEQUALIS_I32(t2->altitudo, CC);
        /* maior: memoria nova */
        CREDO_VERUM(t2->pixela != prima);
        CREDO_VERUM(t2->capacitas >= CCC * CC);
        /* pixelum ultimum scribibile (memoria vera) */
        tabula_pixelorum_ponere_pixelum(t2, CCC - I, CC - I, VII);
        CREDO_AEQUALIS_I32(tabula_pixelorum_obtinere_pixelum(t2,
            CCC - I, CC - I), VII);
    }

    CREDO_GRADUS("013 B3b: glutinum - eventus in pixela nostra");
    {
        TabulaPixelorum* t3 = tabula_pixelorum_creare_nuda(piscina, CC,
            C);
          LudusFenestra* lf_aptata;
                 chorda* a;

        t3->scala = 2.0f;
        lf_aptata = ludus_fenestra_creare(piscina, d, figurae, ZEPHYRUM,
            NIHIL,
            NIHIL, t3);
        memset(&e, ZEPHYRUM, magnitudo(Eventus));
        e.genus = EVENTUS_MUTARE_MAGNITUDINEM;
        /* puncta fenestrae */
        e.datum.mutare_magnitudinem.latitudo = D;
        e.datum.mutare_magnitudinem.altitudo = CCC;
        ludus_fenestra_tractare(lf_aptata, &e, M + CC);
        CREDO_AEQUALIS_I32(t3->latitudo, CCL);
        CREDO_AEQUALIS_I32(t3->altitudo, CL);
        a = insula_attributum(repo,
            "superficies_latitudo");
        CREDO_NON_NIHIL(a);
        si (a)
        {
            CREDO_CHORDA_AEQUALIS_LITERIS(*a, "250");
        }
        a = insula_attributum(repo,
            "superficies_altitudo");
        CREDO_NON_NIHIL(a);
        si (a)
        {
            CREDO_CHORDA_AEQUALIS_LITERIS(*a, "150");
        }
        /* quadrum post mutationem: tabula nova tota pingitur */
        ludus_quadrum(lf_aptata, M + CCC);
        CREDO_VERUM(lf_aptata->mensurae.quadra >= I);

        /* nota in tabula posita manet dum quadrum omittitur, perit
         * cum iterum pingitur */
        CREDO_GRADUS("Parsimonia: quadrum idem non iterum pingitur");
        {
            constans i32 nota = 0xFF123456u;
                     i32 versio;
                     i32 fundus;

            lf_aptata->tabula->pixela[ZEPHYRUM] = nota;
            ludus_quadrum_pingere(lf_aptata);
            fundus = lf_aptata->tabula->pixela[ZEPHYRUM];
            CREDO_INAEQUALITAS_I32(fundus, nota);
            CREDO_FALSUM(ludus_fenestra_parsimoniam_ponere(NIHIL));
            CREDO_VERUM(ludus_fenestra_parsimoniam_ponere(lf_aptata));
            ludus_quadrum_pingere(lf_aptata);
            versio = lf_aptata->tabulae_versio;
            lf_aptata->tabula->pixela[ZEPHYRUM] = nota;
            ludus_quadrum_pingere(lf_aptata);
            CREDO_AEQUALIS_I32(lf_aptata->tabula->pixela[ZEPHYRUM],
                nota);
            CREDO_AEQUALIS_I32(lf_aptata->tabulae_versio, versio);
            CREDO_VERUM(mandata_numerus(lf_aptata->mandata)
                > ZEPHYRUM);

            CREDO_GRADUS("Parsimonia: thema mutatum iterum pingit");
            thema_ponere_mappam(COLOR_BORDER, PALETTE_BRIGHT_PINK);
            ludus_quadrum_pingere(lf_aptata);
            CREDO_AEQUALIS_I32(lf_aptata->tabula->pixela[ZEPHYRUM],
                fundus);
            CREDO_AEQUALIS_I32(lf_aptata->tabulae_versio, versio + I);
            thema_initiare();

            CREDO_GRADUS("Parsimonia: tabula alius mensurae pingitur");
            ludus_quadrum_pingere(lf_aptata);
            versio = lf_aptata->tabulae_versio;
            lf_aptata->tabula->altitudo--;
            ludus_quadrum_pingere(lf_aptata);
            CREDO_AEQUALIS_I32(lf_aptata->tabulae_versio, versio + I);
            lf_aptata->tabula->altitudo++;
        }
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quadrum unum sine fenestra", _sectio_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ludus_fenestra", SECTIONES);
}
