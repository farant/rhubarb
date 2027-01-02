/* probatio_itinerarium.c - itinerarium: lectio plagulae, manus, ductus
 * ad metam, exspectatio, statio fracta */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "itinerarium.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define MS_QUADRI  XX

/* ludus fictus: persona in plano, paries ubi x > paries */
nomen structura {
                   f32  x;
                   f32  z;
                   f32  paries;
    constans character* scaena;
                   s32  numerus;
} LudusFictus;

interior b32
_valor (
                vacuum* datum,
    constans character* titulus,
             character* valor)
{
    LudusFictus* l = (LudusFictus*)datum;

    si (strcmp(titulus, "scaena") == ZEPHYRUM)
    {
        strcpy(valor, l->scaena);
        redde VERUM;
    }
    si (strcmp(titulus, "numerus") == ZEPHYRUM)
    {
        sprintf(valor, "%d", (integer)l->numerus);
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_locus (
                vacuum* datum,
    constans character* titulus,
                   f32* x,
                   f32* z)
{
    (vacuum)datum;
    *x = 3.0f;
    *z = -4.0f;
    redde strcmp(titulus, "porta") == ZEPHYRUM;
}

/* oculus versus: dextrorsum = +z, sursum = +x */
interior b32
_persona (
                vacuum* datum,
    ItinerariumPersona* p)
{
    LudusFictus* l = (LudusFictus*)datum;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->x         = l->x;
    p->z         = l->z;
    p->dextra_z  = 1.0f;
    p->sursum_x  = 1.0f;
    redde VERUM;
}

interior ItinerariumLudus
_ludus (
    LudusFictus* l)
{
    ItinerariumLudus ludus;

    memset(l, ZEPHYRUM, magnitudo(*l));
    l->scaena      = "terra";
    l->paries      = 1000.0f;
    ludus.datum    = l;
    ludus.valor    = _valor;
    ludus.locus    = _locus;
    ludus.persona  = _persona;
    redde ludus;
}

interior Itinerarium*
_legere (
                Piscina* piscina,
     constans character* textus,
                    i32* linea)
{
    redde itinerarium_legere(piscina,
        chorda_ex_literis(textus, piscina), linea);
}

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("itinerarium", LXIV * M);
}

/* quadrum unum: persona II unitates per secundam it */
interior ItinerariumIussum
_quadrum (
                  Itinerarium* it,
    constans ItinerariumLudus* ludus,
                          s64* nunc)
{
          LudusFictus* l = (LudusFictus*)ludus->datum;
    ItinerariumIussum  i;

    *nunc += MS_QUADRI;
    itinerarium_gradi(it, ludus, *nunc, &i);
    l->z += (f32)i.lectio.sinister_x / 32000.0f * 0.04f;
    l->x += (f32)i.lectio.sinister_y / 32000.0f * 0.04f;
    l->x = l->x > l->paries ? l->paries : l->x;
    redde i;
}

interior vacuum
_sectio_lectionis (
    CredoContextus* c)
{
    hic_manens constans character* PRAVAE[] = {
        "0 1 0 0 0", "2 0 0 0 0 1", "0 0 0 0 0 0", "preme Q",
        "clavis nihil", "clavis f0", "clavis f13",
        "ambula porta", "ambula 3 porta", "salta",
        "exspecta numerus = 1", "exspecta numerus == 1 2",
        "proba numerus ? 1", "imago", "statio", "curre porta 3" };
             Piscina* piscina = _piscina();
                 i32  linea;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_GRADUS ("commentarii, lineae vacuae, finis CRLF");
    CREDO_VERUM (_legere(piscina, "# titulus\r\n\r\nstatio a b  # c\r\n"
        "\tpreme A 0.5\r\n", &linea) != NIHIL);
    CREDO_VERUM (linea == ZEPHYRUM);
    CREDO_GRADUS ("plagula sine gradu nulla est");
    CREDO_VERUM (_legere(piscina, "# nihil\n", &linea) == NIHIL);
    CREDO_VERUM (linea == ZEPHYRUM);
    CREDO_GRADUS ("linea prava nominatur");
    per (k = ZEPHYRUM; k < (i32)(magnitudo(PRAVAE)
        / magnitudo(PRAVAE[ZEPHYRUM])); k++)
    {
        character textus[C];

        sprintf(textus, "statio s\n%s\n", PRAVAE[k]);
        CREDO_VERUM (_legere(piscina, textus, &linea) == NIHIL);
        CREDO_VERUM (linea == II);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_manuum (
    CredoContextus* c)
{
              Piscina* piscina = _piscina();
          LudusFictus  l;
     ItinerariumLudus  ludus = _ludus(&l);
    ItinerariumIussum  i;
          Itinerarium* it;
                  s64  nunc    = 7000;
                  i32  linea;
                  i32  pressae  = ZEPHYRUM;
                  i32  solutae  = ZEPHYRUM;
                  i32  bullae   = ZEPHYRUM;
                  i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    it = _legere(piscina, "0 0 -1 0 21 0.1\nimago visus\nclavis m\n"
        "preme A\n", &linea);
    CREDO_NECESSE (it != NIHIL);
    CREDO_GRADUS ("segmentum: bullae hexadecimales, baculus dexter");
    i = _quadrum(it, &ludus, &nunc);
    CREDO_VERUM (i.lectio.bullae == 0x21);
    CREDO_VERUM (i.lectio.dexter_x == -32000);
    CREDO_GRADUS ("imago semel, clavis pressa et soluta, bulla");
    per (k = ZEPHYRUM; k < C && !itinerarium_finitum(it); k++)
    {
        i = _quadrum(it, &ludus, &nunc);
        si (i.imago)
        {
            CREDO_VERUM (strcmp(i.imago, "visus") == ZEPHYRUM);
            linea++;
        }
        si (i.clavis_adest)
        {
            CREDO_VERUM (i.clavis.datum.clavis.runa == 'm');
            pressae += i.clavis.genus == EVENTUS_CLAVIS_DEPRESSUS;
            solutae += i.clavis.genus == EVENTUS_CLAVIS_LIBERATUS;
        }
        bullae += i.lectio.bullae == I;
    }
    CREDO_VERUM (linea == I && pressae == I && solutae == I);
    CREDO_VERUM (bullae > ZEPHYRUM);
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == ZEPHYRUM);
    CREDO_GRADUS ("post finem manus quiescunt");
    i = _quadrum(it, &ludus, &nunc);
    CREDO_VERUM (i.lectio.bullae == ZEPHYRUM && !i.clavis_adest);
    CREDO_VERUM (_legere(piscina, "clavis f1\nclavis f12 0.2\n", &linea)
        != NIHIL);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_ductus (
    CredoContextus* c)
{
             Piscina* piscina = _piscina();
         LudusFictus  l;
    ItinerariumLudus  ludus = _ludus(&l);
         Itinerarium* it;
                 s64  nunc = ZEPHYRUM;
                 i32  linea;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_GRADUS ("persona ad metam per oculum versum ducitur");
    it = _legere(piscina, "statio via\nambula porta 5 0.5\n", &linea);
    CREDO_NECESSE (it != NIHIL);
    per (k = ZEPHYRUM; k < D && !itinerarium_finitum(it); k++)
    {
        (vacuum)_quadrum(it, &ludus, &nunc);
    }
    CREDO_VERUM (itinerarium_fractae(it) == ZEPHYRUM);
    CREDO_VERUM (l.x > 2.4f && l.x < 3.1f && l.z < -3.4f);

    CREDO_GRADUS ("paries: statio fracta, imago, statio altera agitur");
    ludus     = _ludus(&l);
    l.paries  = 1.0f;
    it = _legere(piscina, "statio via\nambula porta 5 0.5\npreme B 9\n"
        "statio altera\npreme A\n", &linea);
    CREDO_NECESSE (it != NIHIL);
    linea = ZEPHYRUM;
    per (k = ZEPHYRUM; k < D && !itinerarium_finitum(it); k++)
    {
        ItinerariumIussum i = _quadrum(it, &ludus, &nunc);

        CREDO_VERUM (i.lectio.bullae != II);
        linea += i.imago && strcmp(i.imago, "fracta_1") == ZEPHYRUM;
        linea += i.lectio.bullae == I ? C : ZEPHYRUM;
    }
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == I);
    CREDO_VERUM (linea > C && linea % C == I);

    CREDO_GRADUS ("repete: bulla quaque secunda donec conditio valet");
    ludus     = _ludus(&l);
    l.scaena  = "rota";
    it        = _legere(piscina, "repete B scaena = terra 9\n", &linea);
    CREDO_NECESSE (it != NIHIL);
    linea = ZEPHYRUM;
    per (k = ZEPHYRUM; k < L * III; k++)
    {
        /* quadrum XVI ms aut XX: II secundae plus minusve */
        linea += _quadrum(it, &ludus, &nunc).lectio.bullae == II
            ? I : ZEPHYRUM;
    }
    CREDO_VERUM (linea > V && linea < L);
    l.scaena = "terra";
    CREDO_VERUM (_quadrum(it, &ludus, &nunc).lectio.bullae == ZEPHYRUM);
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == ZEPHYRUM);

    CREDO_GRADUS ("scaena mutata iter finit");
    ludus = _ludus(&l);
    it = _legere(piscina, "ambula 90 90 60\nproba scaena = hypogeum\n",
        &linea);
    CREDO_NECESSE (it != NIHIL);
    (vacuum)_quadrum(it, &ludus, &nunc);
    (vacuum)_quadrum(it, &ludus, &nunc);
    CREDO_FALSUM (itinerarium_finitum(it));
    l.scaena = "hypogeum";
    (vacuum)_quadrum(it, &ludus, &nunc);
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_iudicii (
    CredoContextus* c)
{
             Piscina* piscina = _piscina();
         LudusFictus  l;
    ItinerariumLudus  ludus = _ludus(&l);
         Itinerarium* it;
                 s64  nunc = ZEPHYRUM;
                 i32  linea;
                 i32  k;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_GRADUS ("exspectatio donec valor venit; numeri ut numeri");
    it = _legere(piscina, "exspecta numerus > 9 2\nproba numerus = 10.0"
        "\nproba scaena ! electio\n", &linea);
    CREDO_NECESSE (it != NIHIL);
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)_quadrum(it, &ludus, &nunc);
    }
    CREDO_FALSUM (itinerarium_finitum(it));
    l.numerus = X;
    (vacuum)_quadrum(it, &ludus, &nunc);
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == ZEPHYRUM);

    CREDO_GRADUS ("mora exacta, valor ignotus, locus nullus: fractae");
    it = _legere(piscina, "statio a\nexspecta numerus = 3 0.1\n"
        "statio b\nproba ignotum = 3\nstatio c\nsalta nusquam\n",
        &linea);
    CREDO_NECESSE (it != NIHIL);
    per (k = ZEPHYRUM; k < C && !itinerarium_finitum(it); k++)
    {
        (vacuum)_quadrum(it, &ludus, &nunc);
    }
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == III);

    CREDO_GRADUS ("ludus ante finem clausus: nihil bonum dicitur");
    it = _legere(piscina, "statio a\npreme A 9\nstatio b\npreme A\n",
        &linea);
    CREDO_NECESSE (it != NIHIL);
    (vacuum)_quadrum(it, &ludus, &nunc);
    itinerarium_abrumpere(it, "clausus");
    itinerarium_abrumpere(it, "iterum");
    CREDO_VERUM (itinerarium_finitum(it));
    CREDO_VERUM (itinerarium_fractae(it) == II);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectionis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manus", _sectio_manuum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ductus", _sectio_ductus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudicium", _sectio_iudicii, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("itinerarium", SECTIONES);
}
