/* probatio_ambulator_electio.c - initium ludi: persona eligitur,
 * creatur, seponitur; servatum vetus figuram semel accipit et cetera
 * retinet
 */
#include "latina.h"
#include "ambulator_electio.h"
#include "credo.h"
#include "delineare_mandata.h"
#include "eventus.h"
#include "filum.h"
#include "harena_fenestra.h"
#include "personae_ludi.h"
#include <stdio.h>
#include <string.h>

hic_manens        character PRIMA[DCC];
hic_manens AmbulatorElectio E;         /* magna: non in acervo */

interior vacuum
_locum_parare (
    CredoContextus* c)
{
    sprintf(PRIMA, "%.400s/possessiones.volumen", credo_area(c));
    memset(&E, ZEPHYRUM, magnitudo(E));
}

/* servatum quale ante hunc indicem fiebat: sine figura et nomine */
interior b32
_vetus_scribere (
    CredoContextus* c)
{
            Possessiones  p;
     LudusServatusStatus  status;
    PossessionesServatae* s = possessiones_aperire(PRIMA, c->piscina,
        &p, &status);
                     b32 bene;

    si (!s)
    {
        redde FALSUM;
    }
    p.peculium.nummi                  = CCXXXIV;
    p.peculium.res[PECULIUM_ASSECLA]  = II;
    p.peculium.formae[I]              = ASSECLA_FLOS;
    bene                              = possessiones_servare(s, &p, C);
    possessiones_claudere(s);
    redde bene;
}

interior AmbulatorElectioExitus
_agere (
    ElectioActio actio)
{
    redde ambulator_electio_agere(&E, actio, M);
}

interior vacuum
_sectio_creatio (
    CredoContextus* c)
{
    PossessionesConspectus visum;

    (vacuum)c;
    CREDO_GRADUS("sine servatis: creatio statim patet");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
    CREDO_AEQUALIS_I32(ambulator_electio_persona(&E), ZEPHYRUM);
    CREDO_NIHIL(ambulator_electio_peculium(&E));
    (vacuum)_agere(ELECTIO_ACTIO_SURSUM);
    CREDO_AEQUALIS_I32(E.persona, PERSONAE_LUDI - I);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_AEQUALIS_I32(E.persona, I);
    (vacuum)_agere(ELECTIO_ACTIO_PROXIMA);
    CREDO_AEQUALIS_I32(E.titulus, I);
    (vacuum)_agere(ELECTIO_ACTIO_PRIOR);
    CREDO_AEQUALIS_I32(E.titulus, ZEPHYRUM);
    CREDO_FALSUM(filum_existit(PRIMA));

    CREDO_GRADUS("creata statim in plagula est");
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(strcmp(E.via, PRIMA) == ZEPHYRUM);
    possessiones_inspicere(PRIMA, &visum);
    CREDO_VERUM(visum.status == LUDUS_SERVATUS_BONUS);
    CREDO_VERUM(strcmp(visum.p.persona, persona_ludi(I)->titulus)
        == ZEPHYRUM);
    CREDO_VERUM(visum.p.titulus[ZEPHYRUM] != '\0');

    CREDO_GRADUS("altera aliud nomen et alium loculum accipit");
    /* reditus e mundo: viae ex ipso indice */
    CREDO_VERUM(ambulator_electio_aperire(&E, E.servata.prima, E.via));
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_VERUM(strcmp(E.servata.prima, PRIMA) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.electa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(ambulator_electio_persona(&E), I);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_AEQUALIS_I32(ambulator_electio_persona(&E), PERSONAE_LUDI);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
    CREDO_AEQUALIS_I32(E.titulus, I);
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.servata.numerus, II);
    CREDO_VERUM(strcmp(
        ambulator_electio_titulus(&E.servata.servata[ZEPHYRUM]),
        ambulator_electio_titulus(&E.servata.servata[I])) != ZEPHYRUM);

    CREDO_GRADUS("electa intrat; Esc in indice exit");
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(strcmp(E.via, E.servata.servata[E.electa].via)
        == ZEPHYRUM);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_REDIRE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_EXIRE) == AMBULATOR_ELECTIO_EXIT);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
    PossessionesConspectus  visum;
         constans Peculium* p;

    CREDO_VERUM(_vetus_scribere(c));
    CREDO_GRADUS("servatum vetus integrum monstratur");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_VERUM(strcmp(
        ambulator_electio_titulus(&E.servata.servata[ZEPHYRUM]),
        "Adventurer") == ZEPHYRUM);
    p = ambulator_electio_peculium(&E);
    CREDO_NON_NIHIL(p);
    CREDO_AEQUALIS_S32(p->nummi, CCXXXIV);
    CREDO_AEQUALIS_S32(p->res[PECULIUM_ASSECLA], II);

    CREDO_GRADUS("figura semel quaeritur; reditus nihil scribit");
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
    CREDO_VERUM(ambulator_electio_peculium(&E) != NIHIL);
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    possessiones_inspicere(PRIMA, &visum);
    CREDO_VERUM(visum.p.persona[ZEPHYRUM] == '\0');

    CREDO_GRADUS("figura data, cetera manent");
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    possessiones_inspicere(PRIMA, &visum);
    CREDO_VERUM(strcmp(visum.p.persona, "mushroom") == ZEPHYRUM);
    CREDO_AEQUALIS_S32(visum.p.peculium.nummi, CCXXXIV);
    CREDO_AEQUALIS_S32(visum.p.peculium.res[PECULIUM_ASSECLA], II);
    CREDO_VERUM(visum.p.peculium.formae[I] == ASSECLA_FLOS);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.servata.numerus, I);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
}

/* servata ante figuras nostras ("fox") et ex tempore quo ambae in
 * indice erant ("vulpes"): eadem figura nostra, cetera intacta */
interior vacuum
_sectio_successio (
    CredoContextus* c)
{
    hic_manens constans character* constans PARES[III][II] = {
        { "fox", "vulpes" }, { "raccoon", "procyon" },
        { "mushroom", "fungus" }
    };
     PossessionesConspectus  visum;
               Possessiones  p;
        LudusServatusStatus  status;
       PossessionesServatae* s;
                        i32  k;
                        i32  j;

    per (k = ZEPHYRUM; k < III; k++)
    {
        constans PersonaLudi* q = persona_ludi(personam_ludi_invenire(
            PARES[k][ZEPHYRUM]));

        CREDO_NON_NIHIL(q);
        CREDO_NON_NIHIL(strstr(q->statua, "-remade"));
        per (j = ZEPHYRUM; j < II; j++)
        {
            (vacuum)_vetus_scribere(c);
            s = possessiones_aperire(PRIMA, c->piscina, &p, &status);
            CREDO_NON_NIHIL(s);
            possessiones_nominare(&p, PARES[k][j], "Hazel");
            p.locus.notus  = VERUM;
            p.locus.x      = 12345;
            p.locus.z      = -678;
            CREDO_VERUM(possessiones_servare(s, &p, M));
            possessiones_claudere(s);
            CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
            CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
                == AMBULATOR_ELECTIO_INTRAT);
            possessiones_inspicere(PRIMA, &visum);
            CREDO_VERUM(persona_ludi(personam_ludi_invenire(
                visum.p.persona)) == q);
            CREDO_VERUM(strcmp(visum.p.titulus, "Hazel") == ZEPHYRUM);
            CREDO_AEQUALIS_S32(visum.p.peculium.nummi, CCXXXIV);
            CREDO_AEQUALIS_S32(visum.p.peculium.res[PECULIUM_ASSECLA],
                II);
            CREDO_AEQUALIS_S32(visum.p.locus.x, 12345);
            CREDO_AEQUALIS_S32(visum.p.locus.z, -678);
        }
    }
}

interior vacuum
_sectio_seponere (
    CredoContextus* c)
{
               character  via[DCCC];
            Possessiones  p;
     LudusServatusStatus  status;
    PossessionesServatae* tentum;

    CREDO_VERUM(_vetus_scribere(c));
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_GRADUS("sine assensu nihil fit");
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_SEPONENDA);
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_SEPONENDA);
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    CREDO_VERUM(filum_existit(PRIMA));

    CREDO_GRADUS("ab alio ludo tentum: nec intratur nec seponitur");
    tentum = possessiones_aperire(PRIMA, c->piscina, &p, &status);
    CREDO_NON_NIHIL(tentum);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.servata.numerus, I);
    CREDO_AEQUALIS_I32(E.electa, I);
    (vacuum)_agere(ELECTIO_ACTIO_SURSUM);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_NON_NIHIL(E.monitum);
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_NON_NIHIL(E.monitum);
    possessiones_claudere(tentum);
    CREDO_VERUM(filum_existit(PRIMA));

    CREDO_GRADUS("assensu datum: plagula iuxta manet");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_AEQUALIS_I32(E.servata.numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.electa, ZEPHYRUM);
    CREDO_FALSUM(filum_existit(PRIMA));
    sprintf(via, "%s.prior-1", PRIMA);
    CREDO_VERUM(filum_existit(via));
}

interior vacuum
_clavem (
     Ligamina* l,
          i32  clavis,
          b32  premitur)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = premitur ? EVENTUS_CLAVIS_DEPRESSUS
        : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.clavis  = (clavis_t)clavis;
    e.datum.clavis.runa    = (character)clavis;
    (vacuum)ligamina_eventum_accipere(l, &e);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    Ligamina* l = (Ligamina*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(*l), VIII);
         i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    harena_ligamina_initiare(l);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));

    CREDO_GRADUS("ictus unus gradum unum facit, tenta repetitur");
    _clavem(l, 's', VERUM);
    (vacuum)ambulator_electio_curare(&E, l, C);
    CREDO_AEQUALIS_I32(E.persona, I);
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)ambulator_electio_curare(&E, l, C);
    }
    CREDO_AEQUALIS_I32(E.persona, I);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)ambulator_electio_curare(&E, l, C);
    }
    CREDO_MAIOR_I32(E.persona, I);
    _clavem(l, 's', FALSUM);
    (vacuum)ambulator_electio_curare(&E, l, C);

    CREDO_GRADUS("spatium creat et intrat");
    _clavem(l, ' ', VERUM);
    CREDO_VERUM(ambulator_electio_curare(&E, l, C)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(filum_existit(PRIMA));
    CREDO_VERUM(ambulator_electio_curare(&E, l, C)
        == AMBULATOR_ELECTIO_MANET);

    CREDO_GRADUS("G in indice hortum lapidum aperit, mundum non");
    _clavem(l, ' ', FALSUM);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    _clavem(l, 'g', VERUM);
    CREDO_VERUM(ambulator_electio_curare(&E, l, C)
        == AMBULATOR_ELECTIO_HORTUM_INTRAT);
    CREDO_VERUM(strcmp(E.via, PRIMA) == ZEPHYRUM);

    CREDO_GRADUS("persona nova hortum nondum habet");
    _clavem(l, 'g', FALSUM);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_HORTUS)
        == AMBULATOR_ELECTIO_MANET);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
    TabulaPixelorum* t = tabula_pixelorum_creare_nuda(c->piscina, CCCXX,
        CLXXX);
                i32 k;

    CREDO_VERUM(_vetus_scribere(c));
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    /* modi omnes, claves et bullae */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        tabula_pixelorum_vacare(t, ZEPHYRUM);
        E.modus          = (AmbulatorElectioModus)(k % III);
        E.per_moderamen  = k >= III;
        ambulator_electio_pingere(&E, t, c->piscina);
        CREDO_VERUM(tabula_pixelorum_obtinere_pixelum(t, 230, 100)
            != ZEPHYRUM);
        /* figura ipsa non tegitur */
        CREDO_VERUM(tabula_pixelorum_obtinere_pixelum(t, 100, 80)
            == ZEPHYRUM);
    }

    CREDO_GRADUS("qualitas picturae: vocans nominat et mutat");
    E.modus = AMBULATOR_ELECTIO_INDEX;
    CREDO_VERUM(_agere(ELECTIO_ACTIO_PICTURA)
        == AMBULATOR_ELECTIO_MANET);
    E.pictura = "potato";
    CREDO_VERUM(_agere(ELECTIO_ACTIO_PICTURA)
        == AMBULATOR_ELECTIO_PICTURAM_MUTAT);
    CREDO_GRADUS("sinistrorsum et dextrorsum picturam non tangunt");
    CREDO_VERUM(_agere(ELECTIO_ACTIO_PROXIMA)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_PRIOR)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_NON_NIHIL(E.pictura);

    CREDO_GRADUS("mundus: sine mundis nihil, cum eis in orbem");
    E.modus = AMBULATOR_ELECTIO_INDEX;
    CREDO_VERUM(_agere(ELECTIO_ACTIO_MUNDUS_PRIOR)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_AEQUALIS_I32(E.mundus, ZEPHYRUM);
    E.mundi[ZEPHYRUM]  = "Alpha";
    E.mundi[I]         = "Beta";
    E.mundi[II]        = "Gamma";
    E.mundorum         = III;
    (vacuum)_agere(ELECTIO_ACTIO_MUNDUS_PRIOR);
    CREDO_AEQUALIS_I32(E.mundus, II);
    (vacuum)_agere(ELECTIO_ACTIO_MUNDUS);
    (vacuum)_agere(ELECTIO_ACTIO_PROXIMA);
    CREDO_AEQUALIS_I32(E.mundus, I);
    (vacuum)_agere(ELECTIO_ACTIO_PRIOR);
    CREDO_AEQUALIS_I32(E.mundus, ZEPHYRUM);
    (vacuum)_agere(ELECTIO_ACTIO_PROXIMA);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.mundus, I);
    E.modus = AMBULATOR_ELECTIO_CREATIO;
    (vacuum)_agere(ELECTIO_ACTIO_MUNDUS);
    CREDO_AEQUALIS_I32(E.mundus, I);
}

interior vacuum
_sectio_tangere (
    CredoContextus* c)
{
    i32 titulus;

    (vacuum)c;
    CREDO_GRADUS("digitus figuram et nomen eligit, nihil creat");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    ambulator_electio_tangere(&E, 250, 34);
    CREDO_AEQUALIS_I32(E.persona, I);
    titulus = E.titulus;
    ambulator_electio_tangere(&E, 300, 128);
    CREDO_AEQUALIS_I32(E.titulus, titulus + I);
    ambulator_electio_tangere(&E, 210, 128);
    CREDO_AEQUALIS_I32(E.titulus, titulus);
    ambulator_electio_tangere(&E, 100, 34);      /* extra paginam */
    ambulator_electio_tangere(&E, -V, -V);
    CREDO_AEQUALIS_I32(E.persona, I);
    CREDO_FALSUM(filum_existit(PRIMA));
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);

    CREDO_GRADUS("in indice: linea eligitur, ultima creationem aperit");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    ambulator_electio_tangere(&E, 250, 100);     /* sub lineis */
    ambulator_electio_tangere(&E, 250, 24);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_AEQUALIS_I32(E.electa, ZEPHYRUM);

    CREDO_GRADUS("dum de seponenda quaeritur lineae tacent");
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    ambulator_electio_tangere(&E, 250, 44);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_SEPONENDA);
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    ambulator_electio_tangere(&E, 250, 44);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
}

/* loculi omnes pleni. Ante XXXII personas VIII erant: servata VIII
 * prima ut tum scripta hic quoque stant et manent */
interior vacuum
_sectio_plenum (
    CredoContextus* c)
{
    TabulaPixelorum* t = tabula_pixelorum_creare_nuda(c->piscina, CCCXX,
        CLXXX);
          character via[DCCC];
                i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SERVATA_MAXIMA; k++)
    {
               Possessiones  p;
        LudusServatusStatus  status;
       PossessionesServatae* s;
                  character  nomen_eius[XVI];

        si (k == ZEPHYRUM)
        {
            strcpy(via, PRIMA);
        }
        alioquin
        {
            sprintf(via, "%.400s/persona-%u.volumen", credo_area(c),
                (insignatus integer)(k + I));
        }
        sprintf(nomen_eius, "Proba %u", (insignatus integer)(k + I));
        s = possessiones_aperire(via, c->piscina, &p, &status);
        CREDO_NON_NIHIL(s);
        possessiones_nominare(&p, "fox", nomen_eius);
        p.peculium.nummi = (s32)k;
        CREDO_VERUM(possessiones_servare(s, &p, (s64)(M + k)));
        possessiones_claudere(s);

        si (k == VII)
        {
            CREDO_GRADUS("VIII servata: locus novae manet");
            CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
            CREDO_AEQUALIS_I32(E.servata.numerus, VIII);
            CREDO_AEQUALIS_I32(E.electa, VII);
            CREDO_AEQUALIS_I32(E.ordo_primus, ZEPHYRUM);
            (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
            CREDO_AEQUALIS_I32(E.ordo_primus, I);
            (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
            CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
        }
    }

    CREDO_GRADUS("novissima electa videtur, etsi ultima est");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.servata.numerus, AMBULATOR_SERVATA_MAXIMA);
    CREDO_AEQUALIS_I32(E.electa, AMBULATOR_SERVATA_MAXIMA - I);
    CREDO_AEQUALIS_I32(E.ordo_primus, AMBULATOR_SERVATA_MAXIMA
        - AMBULATOR_ELECTIONIS_ORDINES);
    per (k = ZEPHYRUM; k < AMBULATOR_SERVATA_MAXIMA; k++)
    {
        CREDO_AEQUALIS_S32(E.servata.servata[k].visum.p.peculium.nummi,
            (s32)k);
    }

    CREDO_GRADUS("linea ultima plenum esse dicit, nihil creat");
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_AEQUALIS_I32(E.electa, AMBULATOR_SERVATA_MAXIMA);
    CREDO_NIHIL(E.monitum);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);

    CREDO_GRADUS("fenestra electam semper tenet, in utramque partem");
    per (k = ZEPHYRUM; k < II * AMBULATOR_SERVATA_MAXIMA + V; k++)
    {
        (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
        CREDO_VERUM(E.electa >= E.ordo_primus && E.electa
            < E.ordo_primus + AMBULATOR_ELECTIONIS_ORDINES);
    }
    per (k = ZEPHYRUM; k < II * AMBULATOR_SERVATA_MAXIMA + V; k++)
    {
        (vacuum)_agere(ELECTIO_ACTIO_SURSUM);
        CREDO_VERUM(E.electa >= E.ordo_primus && E.electa
            < E.ordo_primus + AMBULATOR_ELECTIONIS_ORDINES);
    }
    tabula_pixelorum_vacare(t, ZEPHYRUM);
    ambulator_electio_pingere(&E, t, c->piscina);

    CREDO_GRADUS("digitus volvit: electa manet, linea visa tangitur");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, PRIMA));
    ambulator_electio_trahere(&E, VERUM, 250, 150, -38);
    ambulator_electio_trahere(&E, VERUM, 250, 150, -57);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    ambulator_electio_trahere(&E, FALSUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    CREDO_AEQUALIS_I32(E.electa, ZEPHYRUM);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    ambulator_electio_tangere(&E, 250, 44);
    CREDO_AEQUALIS_I32(E.electa, IV);
    ambulator_electio_trahere(&E, VERUM, 100, 150, -57);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    ambulator_electio_trahere(&E, VERUM, 250, 150, -57);
    CREDO_AEQUALIS_I32(E.ordo_primus, III);
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    CREDO_AEQUALIS_I32(E.servata.numerus, AMBULATOR_SERVATA_MAXIMA);

    CREDO_GRADUS("linea plena tacta monet, creationem non aperit");
    ambulator_electio_trahere(&E, VERUM, 250, 150, -9000);
    ambulator_electio_trahere(&E, FALSUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    ambulator_electio_tangere(&E, 250, 19 + 19 * 7 + 4);
    CREDO_AEQUALIS_I32(E.electa, AMBULATOR_SERVATA_MAXIMA);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);

    CREDO_GRADUS("una seposita, nova iterum licet, in loco vacuo");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, via));
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_AEQUALIS_I32(E.servata.numerus, AMBULATOR_SERVATA_MAXIMA - I);
    CREDO_VERUM(strcmp(E.servata.libera, via) == ZEPHYRUM);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_CREATIO);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(strcmp(E.via, via) == ZEPHYRUM);

    CREDO_GRADUS("figura electa quoque semper videtur");
    (vacuum)_agere(ELECTIO_ACTIO_REDIRE);
    E.modus = AMBULATOR_ELECTIO_CREATIO;
    per (k = ZEPHYRUM; k < II * PERSONAE_LUDI + V; k++)
    {
        (vacuum)_agere(ELECTIO_ACTIO_SURSUM);
        CREDO_VERUM(E.persona >= E.figura_prima && E.persona
            < E.figura_prima + AMBULATOR_ELECTIONIS_FIGURAE);
        CREDO_VERUM(E.figura_prima + AMBULATOR_ELECTIONIS_FIGURAE
            <= PERSONAE_LUDI);
    }
}

/* servatum laesum: exemplar offertur, homo decernit */
interior vacuum
_sectio_reddenda (
    CredoContextus* c)
{
    PossessionesConspectus visum;
                 character exemplar[DCCC];
                 character laesa[] = "fractum";
                    chorda fractum = chorda_ex_literis(laesa,
                        c->piscina);

    sprintf(exemplar, "%.700s.ante-1", PRIMA);
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(filum_scribere(exemplar, filum_legere_totum(PRIMA,
        c->piscina)));
    CREDO_VERUM(filum_scribere(PRIMA, fractum));

    CREDO_GRADUS("rogatur; negatum nihil mutat");
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_AEQUALIS_I32(E.servata.numerus, I);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_REDDENDA);
    CREDO_AEQUALIS_I32(ambulator_electio_persona(&E), I);
    CREDO_NON_NIHIL(ambulator_electio_peculium(&E));
    CREDO_VERUM(E.exemplar.visum.tempus == M);
    (vacuum)_agere(ELECTIO_ACTIO_DEORSUM);
    (vacuum)_agere(ELECTIO_ACTIO_SEPONERE);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_REDDENDA);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_REDIRE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(PRIMA,
        c->piscina), "fractum");

    CREDO_GRADUS("annuitur: persona statim intrat");
    (vacuum)_agere(ELECTIO_ACTIO_ELIGERE);
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_INTRAT);
    CREDO_VERUM(strcmp(E.via, PRIMA) == ZEPHYRUM);
    possessiones_inspicere(PRIMA, &visum);
    CREDO_VERUM(visum.status == LUDUS_SERVATUS_BONUS);
    CREDO_VERUM(strcmp(visum.p.persona, persona_ludi(I)->titulus)
        == ZEPHYRUM);
    CREDO_VERUM(filum_existit(exemplar));

    CREDO_GRADUS("sine exemplari sano: solum dicitur");
    CREDO_VERUM(filum_scribere(PRIMA, fractum));
    CREDO_VERUM(filum_scribere(exemplar, fractum));
    CREDO_VERUM(ambulator_electio_aperire(&E, PRIMA, NIHIL));
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_NON_NIHIL(E.monitum);

    CREDO_GRADUS("versio novior laesa non est");
    CREDO_AEQUALIS_I32(E.electa, ZEPHYRUM);
    E.servata.servata[ZEPHYRUM].visum.status = LUDUS_SERVATUS_NOVIOR;
    CREDO_VERUM(_agere(ELECTIO_ACTIO_ELIGERE)
        == AMBULATOR_ELECTIO_MANET);
    CREDO_VERUM(E.modus == AMBULATOR_ELECTIO_INDEX);
    CREDO_VERUM(strstr(E.monitum, "newer version") != NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "creatio", _sectio_creatio, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "vetus", _sectio_vetus, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "successio", _sectio_successio, _locum_parare, NIHIL, NIHIL,
        NIHIL },
    { "seponere", _sectio_seponere, _locum_parare, NIHIL, NIHIL,
        NIHIL },
    { "reddenda", _sectio_reddenda, _locum_parare, NIHIL, NIHIL,
        NIHIL },
    { "plenum", _sectio_plenum, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "tangere", _sectio_tangere, _locum_parare, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, _locum_parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_electio", SECTIONES);
}
