/* probatio_tiro_servata.c - progressus tironis: circuitus */
#include "latina.h"
#include "credo.h"
#include "filum.h"
#include "tiro_servata.h"
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
            TiroServata a;
            TiroServata b;
         TiroProgressus p;
         TiroProgressus q;
    LudusServatusStatus status;
              character via[DXII];

    sprintf(via, "%.300s/servata/1.volumen", credo_area(c));
    CREDO_VERUM(tiro_servata_aperire(&a, via, &p, &status));
    CREDO_AEQUALIS_I32(status, LUDUS_SERVATUS_VACUUS);
    CREDO_AEQUALIS_I32(p.gyrus, I);
    CREDO_AEQUALIS_I32(p.lumina, ZEPHYRUM);
    p.gyrus    = V;
    p.optimus  = IV;
    p.lumina   = XXII;
    CREDO_VERUM(tiro_servata_scribere(&a, &p, 1000));
    CREDO_GRADUS("apertum bis aperiri non potest; ludus novus manet");
    CREDO_FALSUM(tiro_servata_aperire(&b, via, &q, &status));
    CREDO_AEQUALIS_I32(status, LUDUS_SERVATUS_OCCUPATUS);
    CREDO_AEQUALIS_I32(q.gyrus, I);
    CREDO_VERUM(tiro_servata_scribere(&b, &q, 1000));
    tiro_servata_claudere(&b);
    tiro_servata_claudere(&a);
    tiro_servata_claudere(&a);

    CREDO_GRADUS("cursus proximus");
    CREDO_VERUM(tiro_servata_aperire(&a, via, &p, &status));
    CREDO_AEQUALIS_I32(status, LUDUS_SERVATUS_BONUS);
    CREDO_AEQUALIS_I32(p.gyrus, V);
    CREDO_AEQUALIS_I32(p.optimus, IV);
    CREDO_AEQUALIS_I32(p.lumina, XXII);
    tiro_servata_claudere(&a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("tiro_servata", SECTIONES);
}
