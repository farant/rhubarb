/* probatio_specula.c - specula plagulae (vicus quies T6c): fossa
 * legenda cum plagula mutatur, quieta post exhaustionem; deletio,
 * recreatio, creatio sub directorio speculato */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "filum.h"
#include "specula.h"
#include "lectiones.h"
#include "credo.h"
#include <poll.h>
#include <stdio.h>
#include <string.h>

/* fossa legenda (mora: ms exspectandi; 0 = statim) */
interior b32
legenda (
    constans Specula* s,
                 s32  mora)
{
    structura pollfd p;

    p.fd       = (integer)specula_fossa(s);
    p.events   = POLLIN;
    p.revents  = ZEPHYRUM;
    redde poll(&p, I, (integer)mora) == I
        && (p.revents & POLLIN) != ZEPHYRUM;
}

interior vacuum
_sectio_plagula (
    CredoContextus* c)
{
      Specula* s;
    character  via[CCLVI];

    sprintf(via, "%s/liber.jsonl", credo_area(c));
    CREDO_NECESSE(filum_scribere_literis(via, ""));
    s = specula_creare(c->piscina, via);
    CREDO_NECESSE(s);
    CREDO_VERUM(specula_fossa(s) >= ZEPHYRUM);

    CREDO_GRADUS("nihil mutatum: quieta");
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    CREDO_FALSUM(specula_exhaurire(s));

    CREDO_GRADUS("appendere: legenda; exhausta: quieta");
    CREDO_NECESSE(filum_appendere_literis(via, "a\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    CREDO_FALSUM(specula_exhaurire(s));

    CREDO_GRADUS("deleta, recreata: utrumque videtur");
    CREDO_NECESSE(filum_delere(via));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    CREDO_NECESSE(filum_scribere_literis(via, "b\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));

    CREDO_GRADUS("post recreationem: plagula nova speculatur");
    CREDO_NECESSE(filum_appendere_literis(via, "c\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));

    CREDO_GRADUS("truncata ad nihil (fopen w sine scriptura): videtur");
    CREDO_NECESSE(filum_scribere_literis(via, ""));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));

    CREDO_GRADUS("lectio sola (atime): nihil - lector se non excitat");
    CREDO_NECESSE(filum_appendere_literis(via, "d\n"));
    CREDO_VERUM(specula_exhaurire(s));
    (vacuum)filum_legere_totum(via, c->piscina);
    (vacuum)filum_legere_totum(via, c->piscina);
    CREDO_FALSUM(legenda(s, L));
    CREDO_FALSUM(specula_exhaurire(s));

    CREDO_GRADUS("claudere: fossa -1, iterum licet");
    specula_claudere(s);
    CREDO_AEQUALIS_S32(specula_fossa(s), -I);
    specula_claudere(s);
}

interior vacuum
_sectio_absens (
    CredoContextus* c)
{
      Specula* s;
    character  via[CCLVI];
    character  nusquam[CCLVI];

    CREDO_GRADUS("plagula absens: directorium speculatur");
    sprintf(via, "%s/nondum.jsonl", credo_area(c));
    s = specula_creare(c->piscina, via);
    CREDO_NECESSE(s);
    CREDO_FALSUM(legenda(s, ZEPHYRUM));

    CREDO_GRADUS("creata: legenda; deinde plagula ipsa speculatur");
    CREDO_NECESSE(filum_scribere_literis(via, "a\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    CREDO_NECESSE(filum_appendere_literis(via, "b\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    specula_claudere(s);

    CREDO_GRADUS("directorium parentis absens: NIHIL");
    sprintf(nusquam, "%s/nullum/liber.jsonl", credo_area(c));
    CREDO_NIHIL(specula_creare(c->piscina, nusquam));
    CREDO_NIHIL(specula_creare(c->piscina, NIHIL));
}

/* rotatio: renominata et recreata; plagula alia aut vetus tacetur;
 * deleta dum scriptor eam apertam tenet statim videtur (inotify
 * IN_DELETE_SELF tunc differt - porta Linux) */
interior vacuum
_sectio_rotatio (
    CredoContextus* c)
{
      Specula* s;
         FILE* scriptor;
    character  via[CCLVI];
    character  vetus[CCLVI];
    character  alia[CCLVI];

    sprintf(via, "%s/liber.jsonl", credo_area(c));
    sprintf(vetus, "%s/liber.jsonl.1", credo_area(c));
    sprintf(alia, "%s/alia.jsonl", credo_area(c));
    CREDO_NECESSE(filum_scribere_literis(via, "a\n"));
    s = specula_creare(c->piscina, via);
    CREDO_NECESSE(s);

    CREDO_GRADUS("plagula alia in directorio eodem: tacetur");
    CREDO_NECESSE(filum_scribere_literis(alia, "x\n"));
    CREDO_FALSUM(legenda(s, L));
    CREDO_FALSUM(specula_exhaurire(s));

    CREDO_GRADUS("renominata: videtur; via recreata: videtur");
    CREDO_NECESSE(filum_movere(via, vetus));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    CREDO_NECESSE(filum_scribere_literis(via, "b\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_NECESSE(filum_appendere_literis(via, "c\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));

    CREDO_GRADUS("vetus renominata scripta: tacetur");
    CREDO_NECESSE(filum_appendere_literis(vetus, "z\n"));
    CREDO_FALSUM(legenda(s, L));
    CREDO_FALSUM(specula_exhaurire(s));

    CREDO_GRADUS("deleta dum scriptor apertam tenet: statim videtur");
    scriptor = lectiones_fopen(via, "ab");
    CREDO_NECESSE(scriptor);
    CREDO_NECESSE(filum_delere(via));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_NECESSE(filum_scribere_literis(via, "d\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    fclose(scriptor);
    CREDO_NECESSE(filum_appendere_literis(via, "e\n"));
    CREDO_VERUM(legenda(s, CC));
    CREDO_VERUM(specula_exhaurire(s));
    CREDO_FALSUM(legenda(s, ZEPHYRUM));
    specula_claudere(s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "plagula", _sectio_plagula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "absens", _sectio_absens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rotatio", _sectio_rotatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("specula", SECTIONES);
}
