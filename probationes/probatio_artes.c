/* probatio_artes.c - arbor, puncta, series servatae, liber, linea;
 * concursus in eventibus noti */

#include "latina.h"
#include "credo.h"
#include "artes.h"
#include "artes_tabella.h"
#include "harena_artes.h"
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_arbor (
    CredoContextus* c)
{
    Artes a;
      i32 k;
      s32 summa = ZEPHYRUM;

    (vacuum)c;
    CREDO_GRADUS("numeri arboris cum modis iactus congruunt");
    CREDO_AEQUALIS_I32((i32)IACTUS_MODI, ARTES_NODI);
    CREDO_AEQUALIS_I32(ARTES_ORDINES * IACTUS_RAMI, ARTES_NODI);
    per (k = ZEPHYRUM; k < ARTES_NODI; k++)
    {
        summa += artes_pretium(k);
    }
    CREDO_AEQUALIS_S32(summa, (s32)ARTES_PUNCTA_SUMMA);

    CREDO_GRADUS("emptio et redditio; superior inferiorem poscit");
    artes_incipere(&a);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), (s32)ARTES_PUNCTA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_CIRCUMDA)
        == ARTES_CLAUSA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_FINDE)
        == ARTES_ADDITA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_QUINQUE)
        == ARTES_ADDITA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_CIRCUMDA)
        == ARTES_ADDITA);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), VI);
    CREDO_AEQUALIS_S32(artes_residua(&a, I), (s32)ARTES_PUNCTA);

    CREDO_GRADUS("inferior reddita superiores secum fert");
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_FINDE)
        == ARTES_ABLATA);
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], ZEPHYRUM);

    CREDO_GRADUS("puncta finem habent; punctum additum prodest");
    (vacuum)artes_ponere(&a, ZEPHYRUM, IACTUS_VEXILLUM(ARTES_NODI) - I);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), ZEPHYRUM);
    CREDO_VERUM(artes_iudicare(&a, ZEPHYRUM, IACTUS_CONGELA)
        == ARTES_PAUPER);
    CREDO_VERUM(artes_punctum_addere(&a));
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_CONGELA)
        == ARTES_ADDITA);
    a.puncta = (s32)ARTES_PUNCTA_SUMMA;
    CREDO_FALSUM(artes_punctum_addere(&a));
}

interior vacuum
_sectio_servatae (
    CredoContextus* c)
{
        Artes a;
        Artes b;
          i32 k;
    character titulus[ARTES_TITULUS_MAXIMUS];
    character linea[ARTES_LINEA_MAXIMA];
          i32 frigida = IACTUS_VEXILLUM(IACTUS_FRIGIDA)
              | IACTUS_VEXILLUM(IACTUS_CONGELA)
              | IACTUS_VEXILLUM(IACTUS_RESILI);

    (vacuum)c;
    CREDO_GRADUS("servata revocatur; titulus ex nodis fit");
    artes_incipere(&a);
    CREDO_FALSUM(artes_revocare(&a, ZEPHYRUM, V));
    (vacuum)artes_ponere(&a, I, frigida);
    artes_servare(&a, I, V);
    artes_titulus(&a, V, titulus);
    CREDO_AEQUALIS_I32((i32)strcmp(titulus, "Frosty Pinball"),
        ZEPHYRUM);
    CREDO_VERUM(artes_revocare(&a, ZEPHYRUM, V));
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], frigida);
    artes_titulum_mutare(&a, V, -V, I);
    artes_titulus(&a, V, titulus);
    CREDO_AEQUALIS_I32((i32)strcmp(titulus, "Tiny Giant"), ZEPHYRUM);

    CREDO_GRADUS("exempla puncta initii non excedunt");
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(artes_revocare(&a, I, k));
        CREDO_AEQUALIS_I32(a.nodi[I], a.servatae[k].nodi);
    }

    CREDO_GRADUS("linea eadem reddit; prava recusatur");
    CREDO_VERUM(artes_invenire(&a, ARTES_CONCURSUS_PILA));
    CREDO_FALSUM(artes_invenire(&a, ARTES_CONCURSUS_PILA));
    artes_scribere(&a, linea);
    CREDO_VERUM(artes_legere(&b, linea));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
    CREDO_FALSUM(artes_legere(&b, ""));
    CREDO_FALSUM(artes_legere(&b, "artes 2 10 0"));
    linea[strlen(linea) - II] = '\0';
    CREDO_FALSUM(artes_legere(&b, linea));
    CREDO_FALSUM(artes_legere(&b, "artes 1 10 0 99999999 0"));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
}

interior vacuum
_sectio_tabella (
    CredoContextus* c)
{
           Artes a;
    ArtesTabella t;
             i32 k;

    (vacuum)c;
    CREDO_GRADUS("electio intra arborem manet; emit et recusat");
    artes_incipere(&a);
    artes_tabella_aperire(&t, I);
    per (k = ZEPHYRUM; k < V; k++)
    {
        CREDO_FALSUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_SURSUM));
    }
    CREDO_VERUM(t.nodus < ARTES_NODI);
    CREDO_FALSUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_VERUM(t.recusat);
    per (k = ZEPHYRUM; k < V; k++)
    {
        (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_DEORSUM);
    }
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_VERUM(a.nodi[I] != ZEPHYRUM && a.nodi[ZEPHYRUM] == ZEPHYRUM);
    per (k = ZEPHYRUM; k < IACTUS_RAMI; k++)
    {
        (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_SINISTRORSUM);
    }
    CREDO_AEQUALIS_I32(t.nodus, III);

    CREDO_GRADUS("in pagina altera servat et revocat");
    k = a.nodi[I];
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ALTERA));
    artes_reddere_omnes(&a, I);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_AEQUALIS_I32(a.nodi[I], k);
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    CREDO_VERUM(t.pagina == ARTES_PAGINA_ARBOR);
}

interior vacuum
_sectio_liber (
    CredoContextus* c)
{
             HarenaArtes h;
                   Artes a;
     hic_manens Missilia m;
hic_manens PugnaElementa e;
                     i32 k;

    (vacuum)c;
    CREDO_GRADUS("tituli et indicia omnibus sunt");
    per (k = ZEPHYRUM; k < ARTES_CONCURSUUM; k++)
    {
        ArtesConcursus q = (ArtesConcursus)k;

        CREDO_VERUM(artes_concursus_titulus(q)[ZEPHYRUM] != 0);
        CREDO_VERUM(artes_concursus_descriptio(q)[ZEPHYRUM] != 0);
        CREDO_VERUM(artes_concursus_indicium(q)[ZEPHYRUM] != 0);
    }

    CREDO_GRADUS("sine eventibus nihil invenitur");
    harena_artes_incipere(&h);
    artes_incipere(&a);
    missilia_incipere(&m);
    pugna_elementa_incipere(&e);
    harena_artes_gradi(&h, &a, &m, &e);
    CREDO_AEQUALIS_I32(a.inventa, ZEPHYRUM);

    CREDO_GRADUS("una fracta: fractura; tres celeres: ruina");
    e.eventuum                 = I;
    e.eventus[ZEPHYRUM].genus  = PUGNA_ELEMENTA_EVENTUS_FRANGITUR;
    harena_artes_gradi(&h, &a, &m, &e);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_FRANGIT));
    CREDO_VERUM(h.novus_restat > ZEPHYRUM);
    harena_artes_gradi(&h, &a, &m, &e);
    CREDO_FALSUM(artes_inventum(&a, ARTES_CONCURSUS_RUINA));
    harena_artes_gradi(&h, &a, &m, &e);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_RUINA));

    CREDO_GRADUS("glans turris cum elemento, in volantem");
    e.eventuum                                        = ZEPHYRUM;
    m.tactorum                                        = I;
    m.tacti[ZEPHYRUM].ex_turri                        = VERUM;
    m.tacti[ZEPHYRUM].in_aere                         = VERUM;
    m.tacti[ZEPHYRUM].forma.campi[IACTUS_ONUS_IGNIS]  = 1.0f;
    harena_artes_gradi(&h, &a, &m, &e);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_HORTUS));
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_IN_AERE));
    CREDO_FALSUM(artes_inventum(&a, ARTES_CONCURSUS_TRIAS));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arbor", _sectio_arbor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "servatae", _sectio_servatae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabella", _sectio_tabella, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liber", _sectio_liber, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("artes", SECTIONES);
}
