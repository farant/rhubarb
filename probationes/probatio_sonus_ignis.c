/* probatio_sonus_ignis.c - ignis sine exitu soni: crepitus fortuiti
 * sed semini fideles; sine alimento tacet */
#include "latina.h"
#include "credo.h"
#include "sonus_ignis.h"
#include <string.h>

interior b32
_nusquam (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    (vacuum)mensura;
    via[ZEPHYRUM] = '\0';
    redde FALSUM;
}

interior vacuum
_initiare (
    CredoContextus* c,
      SonusAmbiens* s)
{
    SonusAmbiensForma forma;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus  = "probatio";
    forma.volumen  = 1.0f;
    forma.via      = _nusquam;
    CREDO_NECESSE(sonus_ambiens_initiare(s, &forma, c->piscina));
}

interior vacuum
_sectio_parare (
    CredoContextus* c)
{
    SonusAmbiens a;
      SonusIgnis s;
             i32 k;

    _initiare(c, &a);
    CREDO_GRADUS("murmur et crepitus omnes sine plagulis generantur");
    CREDO_NECESSE(sonus_ignis_parare(&s, &a, VII));
    CREDO_VERUM(s.murmur.longitudo > ZEPHYRUM);
    per (k = ZEPHYRUM; k < SONUS_IGNIS_CREPITUS; k++)
    {
        CREDO_VERUM(s.crepitus[k].longitudo > ZEPHYRUM);
        CREDO_VERUM(s.crepitus[k].longitudo < SONUS_FREQUENTIA / IV);
    }

    CREDO_GRADUS("sine sono ambiente nihil, et curare tutum est");
    CREDO_FALSUM(sonus_ignis_parare(&s, NIHIL, VII));
    sonus_ignis_ponere(&s, 1.0f, 0.0f);
    sonus_ignis_curare(&s, XVI);
    CREDO_VERUM(s.crepuit == ZEPHYRUM);
}

interior vacuum
_sectio_crepitus (
    CredoContextus* c)
{
    SonusAmbiens a;
      SonusIgnis s;
      SonusIgnis t;
             i32 k;
             i32 numerus  = ZEPHYRUM;
             b32 idem     = VERUM;
             b32 fines    = VERUM;

    _initiare(c, &a);
    CREDO_NECESSE(sonus_ignis_parare(&s, &a, VII));
    CREDO_NECESSE(sonus_ignis_parare(&t, &a, VII));

    CREDO_GRADUS("per minutum: plures quam II, pauciores quam XII"
        " in secundo; semen idem, crepitus iidem");
    per (k = ZEPHYRUM; k < 6000; k++)
    {
        i32 i = ZEPHYRUM;
        i32 j = ZEPHYRUM;
        f32 u = 0.0f;
        f32 v = 0.0f;
        b32 p = sonus_ignis_crepitum_sortiri(&s, X, &i, &u);
        b32 q = sonus_ignis_crepitum_sortiri(&t, X, &j, &v);

        idem = idem && p == q && i == j && !(u < v) && !(u > v);
        si (p)
        {
            numerus++;
            fines = fines && i < SONUS_IGNIS_CREPITUS && u > 0.0f
                && u <= 1.0f;
        }
    }
    CREDO_VERUM(idem);
    CREDO_VERUM(fines);
    CREDO_VERUM(numerus > 120 && numerus < 720);
}

interior vacuum
_sectio_alimentum (
    CredoContextus* c)
{
    SonusAmbiens a;
      SonusIgnis s;
             i32 k;
             i32 prior;

    _initiare(c, &a);
    CREDO_NECESSE(sonus_ignis_parare(&s, &a, VII));

    CREDO_GRADUS("nondum positus tacet");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        sonus_ignis_curare(&s, XVI);
    }
    CREDO_VERUM(s.crepuit == ZEPHYRUM);

    CREDO_GRADUS("dum ponitur crepitat; cum desinit, tacet");
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        sonus_ignis_ponere(&s, 0.8f, 0.0f);
        sonus_ignis_curare(&s, XVI);
    }
    CREDO_VERUM(s.crepuit > V);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        sonus_ignis_curare(&s, XVI);
    }
    prior = s.crepuit;
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        sonus_ignis_curare(&s, XVI);
    }
    CREDO_VERUM(s.crepuit == prior);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "parare", _sectio_parare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "crepitus", _sectio_crepitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "alimentum", _sectio_alimentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_ignis", SECTIONES);
}
