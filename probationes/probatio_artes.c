/* probatio_artes.c - arbor, puncta, series servatae, liber, linea;
 * concursus in eventibus noti */

#include "latina.h"
#include "credo.h"
#include "artes.h"
#include "artes_praemium.h"
#include "artes_tabella.h"
#include "constitutio.h"
#include "harena_artes.h"
#include <stdio.h>
#include <string.h>

#define PUNCTA  X

/* cum punctis satis ad exempla */
interior vacuum
_incipere (
    Artes* a)
{
    artes_incipere(a);
    (vacuum)artes_initium_ponere(a, PUNCTA);
}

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
    CREDO_AEQUALIS_S32(summa, (s32)ARTES_PUNCTA_ARBORIS);

    CREDO_GRADUS("emptio et redditio; superior inferiorem poscit");
    artes_incipere(&a);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), (s32)ARTES_PUNCTA);
    _incipere(&a);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), (s32)PUNCTA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_CIRCUMDA)
        == ARTES_CLAUSA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_FINDE)
        == ARTES_ADDITA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_QUINQUE)
        == ARTES_ADDITA);
    CREDO_VERUM(artes_mutare(&a, ZEPHYRUM, IACTUS_CIRCUMDA)
        == ARTES_ADDITA);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), VI);
    CREDO_AEQUALIS_S32(artes_residua(&a, I), (s32)PUNCTA);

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
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)PUNCTA + I);

    CREDO_GRADUS("initio minuto qui plus impendit omnia recipit");
    (vacuum)artes_ponere(&a, I, I);
    CREDO_FALSUM(artes_initium_ponere(&a, PUNCTA));
    CREDO_VERUM(artes_initium_ponere(&a, ZEPHYRUM));
    CREDO_AEQUALIS_S32(artes_puncta(&a), I);
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(a.nodi[I], I);
    CREDO_AEQUALIS_I32(a.redditae, I);
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), I);
    CREDO_FALSUM(artes_initium_ponere(&a, XX));
    CREDO_AEQUALIS_S32(artes_puncta(&a), XXI);

    CREDO_GRADUS("summa arboris non exceditur");
    (vacuum)artes_initium_ponere(&a, (s32)ARTES_PUNCTA_SUMMA);
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)ARTES_PUNCTA_SUMMA);
    CREDO_FALSUM(artes_punctum_addere(&a));
}

interior vacuum
_sectio_praemium (
    CredoContextus* c)
{
    ArtesPraemium  p;
       ArtesMores  m = artes_mores_ordinarii();
            Artes  a;
      Constitutio* tabula = constitutio_creare(c->piscina);
 ConstitutioCausa  causa;
        character  textus[ARTES_PRAEMII_TEXTUS];

    CREDO_GRADUS("mores in tabulam veniunt");
    CREDO_NECESSE(tabula != NIHIL);
    CREDO_VERUM(artes_mores_instituere(tabula, &m, &causa));
    CREDO_AEQUALIS_S32(m.initium, (s32)ARTES_PUNCTA);

    CREDO_GRADUS("gigas punctum dat; nuntius id dicit et finitur");
    memset(&p, ZEPHYRUM, magnitudo(p));
    artes_incipere(&a);
    CREDO_VERUM(artes_praemium_dare(&p, &a, &m, ARTES_VICTUS_GIGAS));
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)ARTES_PUNCTA + I);
    artes_praemii_textus(&p, textus);
    CREDO_AEQUALIS_I32((i32)strcmp(textus,
        "The golem fell: 1 new skill point!"), ZEPHYRUM);
    CREDO_VERUM(artes_praemium_dare(&p, &a, &m, ARTES_VICTUS_GIGAS));
    artes_praemii_textus(&p, textus);
    CREDO_AEQUALIS_I32((i32)strcmp(textus,
        "The golem fell: 2 new skill points!"), ZEPHYRUM);
    artes_praemium_promovere(&p, 100.0f);
    CREDO_VERUM(p.restat == 0.0f);

    CREDO_GRADUS("numerus morum valet; ultra arborem nihil datur");
    m.victi[ARTES_VICTUS_GIGAS] = III;
    CREDO_VERUM(artes_praemium_dare(&p, &a, &m, ARTES_VICTUS_GIGAS));
    CREDO_AEQUALIS_S32(p.puncta, III);
    a.merita = (s32)ARTES_PUNCTA_SUMMA - (s32)ARTES_PUNCTA - I;
    CREDO_VERUM(artes_praemium_dare(&p, &a, &m, ARTES_VICTUS_GIGAS));
    CREDO_FALSUM(artes_praemium_dare(&p, &a, &m, ARTES_VICTUS_GIGAS));
    CREDO_AEQUALIS_S32(artes_puncta(&a), (s32)ARTES_PUNCTA_SUMMA);
}

/* lineae artium, arcus, ictuum, ut in plagula iacent */
interior b32
_per_lineas (
    constans Artes* a,
             Artes* b)
{
    character linea[ARTES_LINEA_MAXIMA];
    character arcus[ARTES_LINEA_MAXIMA];
    character ictus[ARTES_LINEA_MAXIMA];

    artes_scribere(a, linea);
    artes_arcum_scribere(a, arcus);
    artes_ictus_scribere(a, ictus);
    redde strlen(linea) < ARTES_LINEA_MAXIMA
        && strlen(arcus) < ARTES_LINEA_MAXIMA
        && strlen(ictus) < ARTES_LINEA_MAXIMA
        && artes_legere(b, linea) && artes_arcum_legere(b, arcus)
        && artes_ictus_legere(b, ictus);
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
    _incipere(&a);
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

    CREDO_GRADUS("exempla decem puncta non excedunt; alia aliam"
        " substituit");
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(artes_revocare(&a, I, k));
        CREDO_AEQUALIS_I32(a.nodi[I], a.servatae[k].nodi);
        CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(I)], a.servatae[k].arci);
        CREDO_AEQUALIS_I32(a.nodi[ARTES_ICTUS(I)], a.servatae[k].ictus);
        CREDO_MAIOR_I32(a.nodi[I + k * ARTES_LUSORES], ZEPHYRUM);
    }

    CREDO_GRADUS("linea eadem reddit; prava recusatur");
    CREDO_VERUM(artes_invenire(&a, ARTES_CONCURSUS_PILA));
    CREDO_FALSUM(artes_invenire(&a, ARTES_CONCURSUS_PILA));
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
    artes_scribere(&a, linea);
    CREDO_FALSUM(artes_legere(&b, ""));
    CREDO_FALSUM(artes_legere(&b, "artes 2 10 0"));
    CREDO_FALSUM(artes_legere(&b, "artes 3 10 0 0 0 0"));
    linea[strlen(linea) - II] = '\0';
    CREDO_FALSUM(artes_legere(&b, linea));
    CREDO_FALSUM(artes_legere(&b, "artes 1 10 0 99999999 0"));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);

    CREDO_GRADUS("versio prior: decem gratis fuerunt, liber manet");
    CREDO_VERUM(artes_legere(&b, "artes 1 10 5 16 0 16 1 2 0 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"));
    CREDO_AEQUALIS_S32(b.initium, (s32)ARTES_PUNCTA);
    CREDO_AEQUALIS_S32(b.merita, ZEPHYRUM);
    CREDO_AEQUALIS_I32(b.inventa, V);
    CREDO_AEQUALIS_I32(b.servatae[ZEPHYRUM].nodi, XVI);

    CREDO_GRADUS("versio prior: empta omnia manent, nihil infra nihil");
    _incipere(&a);
    artes_reddere_omnes(&a, I);
    CREDO_VERUM(artes_ponere(&a, ZEPHYRUM,
        IACTUS_VEXILLUM(ARTES_NODI) - I) != ZEPHYRUM);
    (vacuum)artes_ponere(&a, I, I);
    sprintf(linea, "artes 1 10 0 %u %u 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0", a.nodi[ZEPHYRUM], a.nodi[I]);
    CREDO_VERUM(artes_legere(&b, linea));
    CREDO_AEQUALIS_I32(b.nodi[ZEPHYRUM], a.nodi[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(b.nodi[I], a.nodi[I]);
    CREDO_AEQUALIS_S32(b.initium, (s32)ARTES_PUNCTA);
    CREDO_AEQUALIS_S32(artes_residua(&b, ZEPHYRUM), ZEPHYRUM);
    CREDO_VERUM(artes_residua(&b, I) >= ZEPHYRUM);
    CREDO_FALSUM(artes_initium_ponere(&b, (s32)ARTES_PUNCTA));
    artes_scribere(&b, linea);
    CREDO_VERUM(artes_legere(&a, linea));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
}

/* arbor altera eadem puncta habet nec primam turbat; linea versionis
 * secundae sine arcu legitur */
interior vacuum
_sectio_arcus (
    CredoContextus* c)
{
        Artes a;
        Artes b;
          i32 frigida = IACTUS_VEXILLUM(ARCUS_FRIGIDA)
              | IACTUS_VEXILLUM(ARCUS_VIA_GLACIEI);
          i32 k;
    character titulus[ARTES_TITULUS_MAXIMUS];
    character linea[ARTES_LINEA_MAXIMA];

    (vacuum)c;
    CREDO_GRADUS("numeri arboris cum modis arcus congruunt");
    CREDO_AEQUALIS_I32((i32)ARCUS_MODI, ARTES_NODI);

    CREDO_GRADUS("puncta communia: in una impensa ceteris desunt");
    _incipere(&a);
    (vacuum)artes_ponere(&a, ZEPHYRUM, IACTUS_VEXILLUM(ARTES_NODI) - I);
    per (k = ZEPHYRUM; k < ARTES_ARBORES; k++)
    {
        CREDO_AEQUALIS_S32(artes_residua(&a, k), k % ARTES_LUSORES
            ? (s32)PUNCTA : ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(artes_ponere(&a, ARTES_ARCUS(ZEPHYRUM), frigida),
        ZEPHYRUM);
    CREDO_VERUM(artes_mutare(&a, ARTES_ICTUS(ZEPHYRUM), I)
        == ARTES_PAUPER);
    (vacuum)artes_ponere(&a, ZEPHYRUM, III);
    CREDO_AEQUALIS_I32(artes_ponere(&a, ARTES_ARCUS(ZEPHYRUM), frigida),
        frigida);
    CREDO_AEQUALIS_S32(artes_residua(&a, ARTES_ICTUS(ZEPHYRUM)),
        (s32)PUNCTA - IV);

    CREDO_GRADUS("servata utramque reddit et totam substituit");
    k = a.nodi[ZEPHYRUM];
    artes_servare(&a, ZEPHYRUM, V);
    artes_reddere_omnes(&a, ZEPHYRUM);
    artes_servare(&a, ZEPHYRUM, VI);
    artes_titulus(&a, VI, titulus);
    CREDO_AEQUALIS_I32((i32)strcmp(titulus, "Frosty Acorn"),
        ZEPHYRUM);
    artes_reddere_omnes(&a, ARTES_ARCUS(ZEPHYRUM));
    CREDO_VERUM(artes_revocare(&a, ZEPHYRUM, V));
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], k);
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(ZEPHYRUM)], frigida);
    CREDO_VERUM(artes_revocare(&a, ZEPHYRUM, VI));
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], ZEPHYRUM);
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(ZEPHYRUM)], frigida);

    CREDO_GRADUS("linea arcum et telum tenet, plenissima capit");
    artes_telum_mutare(&a, I, FALSUM);
    CREDO_AEQUALIS_I32(a.tela[I], (i32)TELUM_ARCUS);
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);

    CREDO_GRADUS("prima linea versionis secundae est; altera prava"
        " nihil mutat");
    artes_scribere(&a, linea);
    CREDO_AEQUALIS_I32((i32)strncmp(linea, "artes 2 ", VIII), ZEPHYRUM);
    CREDO_FALSUM(artes_arcum_legere(&b, ""));
    CREDO_FALSUM(artes_arcum_legere(&b, "arcus 2 0 0"));
    CREDO_FALSUM(artes_arcum_legere(&b, "arcus 1 1 0 0"));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);

    (vacuum)artes_initium_ponere(&a, (s32)ARTES_PUNCTA_SUMMA);
    a.merita   = (s32)ARTES_PUNCTA_SUMMA;
    a.inventa  = ((i32)I << (i32)ARTES_CONCURSUUM) - I;
    per (k = ZEPHYRUM; k < ARTES_ARBORES; k++)
    {
        (vacuum)artes_ponere(&a, k, IACTUS_VEXILLUM(ARTES_NODI) - I);
    }
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), ZEPHYRUM);
    a.redditae = III;
    per (k = ZEPHYRUM; k < ARTES_SERVATAE; k++)
    {
        artes_servare(&a, ZEPHYRUM, k);
        a.servatae[k].primum   = XV;
        a.servatae[k].alterum  = XV;
    }
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);

    CREDO_GRADUS("linea versionis tertiae, quae arcum tenebat, legitur");
    CREDO_VERUM(artes_legere(&b, "artes 3 1 3 5 16 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 16 0 16 0 0 0 0 0 0 0 1 0"));
    CREDO_AEQUALIS_I32(b.nodi[ZEPHYRUM], XVI);
    CREDO_AEQUALIS_I32(b.nodi[ARTES_ARCUS(ZEPHYRUM)], XVI);
    CREDO_AEQUALIS_I32(b.servatae[ZEPHYRUM].arci, XVI);
    CREDO_AEQUALIS_I32(b.tela[ZEPHYRUM], (i32)TELUM_ARCUS);

    CREDO_GRADUS("linea ante arcum scripta: arbor arcus vacua");
    CREDO_VERUM(artes_legere(&b, "artes 2 1 3 5 16 0 16 1 2 0 0 0 0 0"
        " 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0"));
    CREDO_AEQUALIS_I32(b.nodi[ZEPHYRUM], XVI);
    CREDO_AEQUALIS_I32(b.nodi[ARTES_ARCUS(ZEPHYRUM)], ZEPHYRUM);
    CREDO_AEQUALIS_I32(b.servatae[ZEPHYRUM].arci, ZEPHYRUM);
    CREDO_AEQUALIS_S32(artes_residua(&b, ARTES_ARCUS(ZEPHYRUM)),
        (s32)III);
}

/* puncta olim in arbore quaque tota: quae nimium constant redduntur */
interior vacuum
_sectio_conciliare (
    CredoContextus* c)
{
        Artes a;
        Artes b;
          i32 k;
    character linea[ARTES_LINEA_MAXIMA];

    (vacuum)c;
    CREDO_GRADUS("lusor primus nimium impendit, alter non");
    _incipere(&a);
    per (k = ZEPHYRUM; k < ARTES_GENERA; k++)
    {
        a.nodi[k * ARTES_LUSORES] = XV;
    }
    a.nodi[I] = VII;
    artes_servare(&a, ZEPHYRUM, V);
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
    CREDO_VERUM(artes_conciliare(&b));
    CREDO_AEQUALIS_S32(artes_puncta(&b), (s32)PUNCTA);
    CREDO_AEQUALIS_S32(artes_residua(&b, ZEPHYRUM), (s32)PUNCTA);
    CREDO_AEQUALIS_I32(b.nodi[I], VII);
    CREDO_AEQUALIS_I32(b.redditae, I);
    CREDO_AEQUALIS_I32(b.servatae[V].ictus, XV);

    CREDO_GRADUS("semel tantum; nota per lineas manet donec ematur");
    CREDO_FALSUM(artes_conciliare(&b));
    CREDO_VERUM(_per_lineas(&b, &a));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
    CREDO_FALSUM(artes_conciliare(&a));
    CREDO_VERUM(artes_mutare(&a, I, III) == ARTES_ADDITA);
    CREDO_AEQUALIS_I32(a.redditae, I);
    CREDO_VERUM(artes_mutare(&a, ARTES_ICTUS(ZEPHYRUM), ZEPHYRUM)
        == ARTES_ADDITA);
    CREDO_AEQUALIS_I32(a.redditae, ZEPHYRUM);
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_FALSUM(artes_conciliare(&b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);

    CREDO_GRADUS("servata nimis cara ex parte emitur");
    CREDO_VERUM(artes_revocare(&a, ZEPHYRUM, V));
    CREDO_AEQUALIS_S32(artes_residua(&a, ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32(a.nodi[ZEPHYRUM], XV);
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(ZEPHYRUM)], XV);
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ICTUS(ZEPHYRUM)], III);

    CREDO_GRADUS("linea sine nota eadem est ac prius");
    artes_incipere(&a);
    artes_ictus_scribere(&a, linea);
    CREDO_LITERAE_AEQUALES(linea, "ictus 1 0 0 0 0 8772 0 0 0 0 0");
}

/* arbor tertia: ictus comminus */
interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
        Artes a;
        Artes b;
          i32 turbo = IACTUS_VEXILLUM(ICTUS_PANDE)
              | IACTUS_VEXILLUM(ICTUS_ORBIS);
    character titulus[ARTES_TITULUS_MAXIMUS];

    (vacuum)c;
    CREDO_GRADUS("numeri congruunt; puncta hic quoque communia sunt");
    CREDO_AEQUALIS_I32((i32)ICTUS_MODI, ARTES_NODI);
    _incipere(&a);
    (vacuum)artes_ponere(&a, ZEPHYRUM, I);
    CREDO_AEQUALIS_S32(artes_residua(&a, ARTES_ICTUS(ZEPHYRUM)),
        (s32)PUNCTA - I);
    CREDO_AEQUALIS_I32(artes_ponere(&a, ARTES_ICTUS(ZEPHYRUM), turbo),
        turbo);

    CREDO_GRADUS("servata ictus solos tenens titulum suum habet");
    artes_reddere_omnes(&a, ZEPHYRUM);
    artes_servare(&a, ZEPHYRUM, VII);
    artes_titulus(&a, VII, titulus);
    CREDO_VERUM(strlen(titulus) > III);
    artes_reddere_omnes(&a, ARTES_ICTUS(ZEPHYRUM));
    CREDO_VERUM(artes_revocare(&a, ZEPHYRUM, VII));
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ICTUS(ZEPHYRUM)], turbo);

    CREDO_GRADUS("linea redit; prava nihil mutat");
    CREDO_VERUM(_per_lineas(&a, &b));
    CREDO_AEQUALIS_I32((i32)memcmp(&a, &b, magnitudo(a)), ZEPHYRUM);
    CREDO_FALSUM(artes_ictus_legere(&b, ""));
    CREDO_FALSUM(artes_ictus_legere(&b, "ictus 2 0 0"));
    CREDO_FALSUM(artes_ictus_legere(&b, "ictus 1 2 0 0"));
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
    _incipere(&a);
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
    CREDO_VERUM(t.pagina == ARTES_PAGINA_ARCUS);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(I)],
        IACTUS_VEXILLUM(ARCUS_RESULTA));
    CREDO_AEQUALIS_I32(a.nodi[I], k);
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    CREDO_VERUM(t.pagina == ARTES_PAGINA_ICTUS);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_MAIOR_I32(a.nodi[ARTES_ICTUS(I)], ZEPHYRUM);
    CREDO_AEQUALIS_I32(a.nodi[I], k);
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ALTERA));
    artes_reddere_omnes(&a, I);
    CREDO_VERUM(artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE));
    CREDO_AEQUALIS_I32(a.nodi[I], k);
    CREDO_AEQUALIS_I32(a.nodi[ARTES_ARCUS(I)],
        IACTUS_VEXILLUM(ARCUS_RESULTA));
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    (vacuum)artes_tabella_agere(&t, &a, ARTES_ACTIO_PAGINA);
    CREDO_VERUM(t.pagina == ARTES_PAGINA_ARBOR);
}

/* magna: non in acervo */
hic_manens Missilia _missilia;
hic_manens PugnaElementa _elementa;

interior vacuum
_librum_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&_missilia, ZEPHYRUM, magnitudo(_missilia));
    memset(&_elementa, ZEPHYRUM, magnitudo(_elementa));
}

interior vacuum
_sectio_liber (
    CredoContextus* c)
{
             HarenaArtes h;
                   Artes a;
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
    missilia_incipere(&_missilia);
    pugna_elementa_incipere(&_elementa);
    harena_artes_gradi(&h, &a, &_missilia, &_elementa);
    CREDO_AEQUALIS_I32(a.inventa, ZEPHYRUM);

    CREDO_GRADUS("una fracta: fractura; tres celeres: ruina");
    _elementa.eventuum = I;
    _elementa.eventus[ZEPHYRUM].genus =
        PUGNA_ELEMENTA_EVENTUS_FRANGITUR;
    harena_artes_gradi(&h, &a, &_missilia, &_elementa);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_FRANGIT));
    CREDO_VERUM(h.novus_restat > ZEPHYRUM);
    harena_artes_gradi(&h, &a, &_missilia, &_elementa);
    CREDO_FALSUM(artes_inventum(&a, ARTES_CONCURSUS_RUINA));
    harena_artes_gradi(&h, &a, &_missilia, &_elementa);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_RUINA));

    CREDO_GRADUS("glans turris cum elemento, in volantem");
    _elementa.eventuum =
        ZEPHYRUM;
    _missilia.tactorum                                        = I;
    _missilia.tacti[ZEPHYRUM].ex_turri                        = VERUM;
    _missilia.tacti[ZEPHYRUM].in_aere                         = VERUM;
    _missilia.tacti[ZEPHYRUM].forma.campi[IACTUS_ONUS_IGNIS]  = 1.0f;
    harena_artes_gradi(&h, &a, &_missilia, &_elementa);
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_HORTUS));
    CREDO_VERUM(artes_inventum(&a, ARTES_CONCURSUS_IN_AERE));
    CREDO_FALSUM(artes_inventum(&a, ARTES_CONCURSUS_TRIAS));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arbor", _sectio_arbor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "praemium", _sectio_praemium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "servatae", _sectio_servatae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arcus", _sectio_arcus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conciliare", _sectio_conciliare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabella", _sectio_tabella, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liber", _sectio_liber, _librum_parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("artes", SECTIONES);
}
