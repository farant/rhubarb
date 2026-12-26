/* probatio_captura.c - capturae: petitio, index quadrorum, tituli
 * (quadrum ex machina relectum imagines ambulatoris probant) */

#include "latina.h"
#include "credo.h"
#include "captura.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define VIA_MAXIMA  M

nomen structura {
          b32 bene;
          i32 vocatus;
    character via[VIA_MAXIMA];
    character petitio[VIA_MAXIMA];
          b32 petitio_adhuc;     /* cum scriptor vocatur */
} Scriba;

interior b32
_scriptor (
                vacuum* ctx,
    constans character* via)
{
    Scriba* s = (Scriba*)ctx;

    s->vocatus++;
    strcpy(s->via, via);
    s->petitio_adhuc = filum_existit(s->petitio);
    redde s->bene && filum_scribere_literis(via, "imago");
}

interior vacuum
_sectio_petitio (
    CredoContextus* c)
{
               Captura  k;
                Scriba  s;
             character  via[VIA_MAXIMA];
    constans character* area = credo_area(c);

    CREDO_NECESSE_NON_NIHIL(area);
    memset(&k, ZEPHYRUM, magnitudo(k));
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.bene = VERUM;
    sprintf(s.petitio, "%s/petitio", area);
    sprintf(via, "%s/ludus.png", area);

    CREDO_GRADUS("sine directorio nihil petitur");
    CREDO_FALSUM(captura_petita(&k));
    CREDO_VERUM(captura_petitioni_respondere(&k, _scriptor, &s)
        == CAPTURA_NULLA);

    CREDO_GRADUS("sine petitione scriptor non vocatur");
    k.directorium  = area;
    k.titulus      = "ludus.png";
    CREDO_FALSUM(captura_petita(&k));
    CREDO_VERUM(captura_petitioni_respondere(&k, _scriptor, &s)
        == CAPTURA_NULLA);
    CREDO_AEQUALIS_I32(s.vocatus, ZEPHYRUM);

    CREDO_GRADUS("imago primum, deinde petitio deletur");
    CREDO_NECESSE(filum_scribere_literis(s.petitio, "x"));
    CREDO_VERUM(captura_petita(&k));
    CREDO_VERUM(captura_petitioni_respondere(&k, _scriptor, &s)
        == CAPTURA_SCRIPTA);
    CREDO_AEQUALIS_I32(s.vocatus, I);
    CREDO_VERUM(s.petitio_adhuc);
    CREDO_VERUM(strcmp(s.via, via) == ZEPHYRUM);
    CREDO_VERUM(filum_existit(via));
    CREDO_FALSUM(captura_petita(&k));

    CREDO_GRADUS("fracta: nuntiatur, petitio tamen deletur");
    s.bene = FALSUM;
    CREDO_NECESSE(filum_scribere_literis(s.petitio, "x"));
    CREDO_VERUM(captura_petitioni_respondere(&k, _scriptor, &s)
        == CAPTURA_FRACTA);
    CREDO_FALSUM(captura_petita(&k));

    CREDO_GRADUS("directorium nimis longum: nulla");
    memset(s.via, 'a', VIA_MAXIMA - I);
    s.via[VIA_MAXIMA - I]  = '\0';
    k.directorium          = s.via;
    CREDO_FALSUM(captura_petita(&k));
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
        Captura k;
    PassusFixus p;
         Scriba s;
      character basis[VIA_MAXIMA];
      character via[VIA_MAXIMA + XVI];
            i32 q;
            i32 scriptae = ZEPHYRUM;

    memset(&k, ZEPHYRUM, magnitudo(k));
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.bene = VERUM;
    sprintf(basis, "%s/cursus", credo_area(c));
    k.basis = basis;
    CREDO_NECESSE(passus_fixus_initiare(&p, PASSUS_FIXUS_ORDINARIUS));
    CREDO_NECESSE(passus_fixus_capturas_legere(&p, "2,5"));

    CREDO_GRADUS("quadra indicis sola");
    per (q = I; q <= VI; q++)
    {
        (vacuum)passus_fixus_promovere(&p);
        si (captura_indicis_curare(&k, &p, _scriptor, &s)
            == CAPTURA_SCRIPTA)
        {
            CREDO_VERUM(q == II || q == V);
            scriptae++;
        }
    }
    CREDO_AEQUALIS_I32(scriptae, II);
    CREDO_AEQUALIS_I32(k.scriptae, II);
    CREDO_AEQUALIS_I32(s.vocatus, II);
    sprintf(via, "%s_000002.png", basis);
    CREDO_VERUM(filum_existit(via));
    sprintf(via, "%s_000005.png", basis);
    CREDO_VERUM(strcmp(s.via, via) == ZEPHYRUM);

    CREDO_GRADUS("fracta non numeratur");
    CREDO_NECESSE(passus_fixus_initiare(&p, PASSUS_FIXUS_ORDINARIUS));
    CREDO_NECESSE(passus_fixus_capturas_legere(&p, "1"));
    (vacuum)passus_fixus_promovere(&p);
    s.bene = FALSUM;
    CREDO_VERUM(captura_indicis_curare(&k, &p, _scriptor, &s)
        == CAPTURA_FRACTA);
    k.basis = NIHIL;
    CREDO_VERUM(captura_indicis_curare(&k, &p, _scriptor, &s)
        == CAPTURA_FRACTA);
    CREDO_AEQUALIS_I32(k.scriptae, II);

    CREDO_GRADUS("passus non activus: nulla");
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_VERUM(captura_indicis_curare(&k, &p, _scriptor, &s)
        == CAPTURA_NULLA);
}

interior vacuum
_sectio_tituli (
    CredoContextus* c)
{
    character longus_titulus[C];

    (vacuum)c;
    CREDO_GRADUS("boni");
    CREDO_VERUM(captura_titulus_valet("a.png"));
    CREDO_VERUM(captura_titulus_valet("Nix_plena-2.v1.png"));

    CREDO_GRADUS("viae et signa recusantur");
    CREDO_FALSUM(captura_titulus_valet(NIHIL));
    CREDO_FALSUM(captura_titulus_valet(""));
    CREDO_FALSUM(captura_titulus_valet(".png"));
    CREDO_FALSUM(captura_titulus_valet("..png"));
    CREDO_FALSUM(captura_titulus_valet("../a.png"));
    CREDO_FALSUM(captura_titulus_valet("dir/a.png"));
    CREDO_FALSUM(captura_titulus_valet("dir\\a.png"));
    CREDO_FALSUM(captura_titulus_valet("c:a.png"));
    CREDO_FALSUM(captura_titulus_valet("a b.png"));
    CREDO_FALSUM(captura_titulus_valet("a.PNG"));
    CREDO_FALSUM(captura_titulus_valet("a.png.txt"));

    CREDO_GRADUS("longitudo maxima");
    memset(longus_titulus, 'a', magnitudo(longus_titulus));
    strcpy(longus_titulus + CAPTURA_TITULUS_MAXIMUS - IV, ".png");
    CREDO_VERUM(captura_titulus_valet(longus_titulus));
    strcpy(longus_titulus + CAPTURA_TITULUS_MAXIMUS - IV, "a.png");
    CREDO_FALSUM(captura_titulus_valet(longus_titulus));
}

interior vacuum
_sectio_quadrum (
    CredoContextus* c)
{
    Captura k;

    memset(&k, ZEPHYRUM, magnitudo(k));
    CREDO_FALSUM(captura_quadrum_scribere(&k, NIHIL, c->piscina,
        "a.png"));
    CREDO_FALSUM(captura_quadrum_scribere(NIHIL, NIHIL, c->piscina,
        "a.png"));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "petitio", _sectio_petitio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quadrum", _sectio_quadrum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("captura", SECTIONES);
}
