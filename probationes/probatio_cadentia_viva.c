/* probatio_cadentia_viva.c - res cadentes vivae: initium plenum,
 * supplementum, folia ex arboribus vocantis, locatio */

#include "latina.h"
#include "credo.h"
#include "cadentia_viva.h"
#include <string.h>

/* arbor in omni cella; quot petitae et quam longe */
nomen structura {
    i32 petitae;
    i32 extra;
    b32 varia;
} Silva;

interior b32
_arbor (
           vacuum* datum,
              s32  a,
              s32  b,
    CadentiaArbor* arbor)
{
    Silva* s = (Silva*)datum;

    s->petitae++;
    si (   a < -CADENTIA_CELLARUM_RADIUS || a > CADENTIA_CELLARUM_RADIUS
        || b < -CADENTIA_CELLARUM_RADIUS
        || b > CADENTIA_CELLARUM_RADIUS)
    {
        s->extra++;
    }
    arbor->x      = (f32)a;
    arbor->z      = (f32)b;
    arbor->solum  = 0.0f;
    arbor->scala  = 1.0f;
    arbor->genus  = CADENS_FOLIUM + II;
    arbor->varia  = s->varia;
    redde VERUM;
}

interior CadentiaStatus
_status (
    vacuum)
{
    CadentiaStatus s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.adest = VERUM;
    redde s;
}

interior vacuum
_sectio_nix (
    CredoContextus* c)
{
      CadentiaViva v;
     CadentiaMores mores  = cadentia_mores_ordinarii();
    CadentiaStatus s      = _status();

    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));

    CREDO_GRADUS("caelum serenum: nihil");
    CREDO_FALSUM (cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL,
        NIHIL, XVI));

    CREDO_GRADUS("ningit: arca statim plena secundum vim");
    s.nix = 0.5f;
    CREDO_VERUM (cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL,
        NIHIL, XVI));
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_NIX), 900);

    CREDO_GRADUS("vis crescens paulatim suppletur, XL quoque quadro");
    s.nix = 1.0f;
    (vacuum)cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL, NIHIL,
        XVI);
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_NIX), 940);

    CREDO_GRADUS("spectator absens: nihil novi, initium iterum plenum");
    s.adest = FALSUM;
    (vacuum)cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL, NIHIL,
        XVI);
    CREDO_FALSUM (v.nix_cadit);
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_NIX), 940);
}

interior vacuum
_sectio_pluvia (
    CredoContextus* c)
{
      CadentiaViva v;
     CadentiaMores mores  = cadentia_mores_ordinarii();
    CadentiaStatus s      = _status();

    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));
    s.pluvia = 0.25f;
    CREDO_VERUM (cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL,
        NIHIL, XVI));
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_PLUVIA), 600);
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_NIX), ZEPHYRUM);

    CREDO_GRADUS("vis minima (viginti guttae aut minus): nulla");
    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));
    s.pluvia = 0.008f;
    CREDO_FALSUM (cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL,
        NIHIL, XVI));
}

interior vacuum
_sectio_folia (
    CredoContextus* c)
{
      CadentiaViva v;
     CadentiaMores mores  = cadentia_mores_ordinarii();
    CadentiaStatus s      = _status();
             Silva silva;
               i32 k;

    memset(&silva, ZEPHYRUM, magnitudo(silva));
    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));
    CREDO_GRADUS("extra autumnum arbores non rogantur");
    (vacuum)cadentia_viva_curare(&v, &mores, &s, _arbor, NIHIL, &silva,
        C);
    CREDO_AEQUALIS_I32 (silva.petitae, ZEPHYRUM);

    CREDO_GRADUS("autumno: viginti summum quoque quadro, prope");
    s.folia = VERUM;
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)cadentia_viva_curare(&v, &mores, &s, _arbor, NIHIL,
            &silva, C);
    }
    CREDO_AEQUALIS_I32 (silva.petitae, CC);
    CREDO_AEQUALIS_I32 (silva.extra, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (particulae_numerus_generis(v.particulae,
        CADENS_FOLIUM + II), CC);

    CREDO_GRADUS("arbor varia: genera duo, neutrum rarum");
    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));
    silva.varia = VERUM;
    per (k = ZEPHYRUM; k < X; k++)
    {
        (vacuum)cadentia_viva_curare(&v, &mores, &s, _arbor, NIHIL,
            &silva, C);
    }
    CREDO_MAIOR_I32 (particulae_numerus_generis(v.particulae,
        CADENS_FOLIUM + II), L);
    CREDO_MAIOR_I32 (particulae_numerus_generis(v.particulae,
        CADENS_FOLIUM + III), L);

    CREDO_GRADUS("ninguente folia non cadunt");
    silva.petitae  = ZEPHYRUM;
    s.nix          = 1.0f;
    (vacuum)cadentia_viva_curare(&v, &mores, &s, _arbor, NIHIL, &silva,
        C);
    CREDO_AEQUALIS_I32 (silva.petitae, ZEPHYRUM);
}

interior vacuum
_sectio_locare (
    CredoContextus* c)
{
        CadentiaViva v;
       CadentiaMores mores  = cadentia_mores_ordinarii();
      CadentiaStatus s      = _status();
    StatuaPictrixLux dies   = statua_pictrix_lux_ordinaria();
    StatuaPictrixLux nox    = dies;
        StatuaLocata locatae[XVI];
                 i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        dies.caelum[k]  = 2.0f;
        nox.caelum[k]   = 0.0f;
        nox.sol[k]      = 0.0f;
    }
    CREDO_GRADUS("structura vacua: nihil fit, nihil pingitur");
    memset(&v, ZEPHYRUM, magnitudo(v));
    CREDO_FALSUM (cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL,
        NIHIL, XVI));
    CREDO_AEQUALIS_I32 (cadentia_viva_locare(&v, &mores, 0.0f, &dies,
        &dies, locatae, XVI), ZEPHYRUM);
    CREDO_FALSUM (cadentia_viva_initiare(&v, NIHIL));

    CREDO_GRADUS("capacitas tenetur; statua generis sui");
    CREDO_VERUM (cadentia_viva_initiare(&v, c->piscina));
    s.pluvia = 0.5f;
    (vacuum)cadentia_viva_curare(&v, &mores, &s, NIHIL, NIHIL, NIHIL,
        XVI);
    CREDO_AEQUALIS_I32 (cadentia_viva_locare(&v, &mores, 0.0f, &nox,
        &dies, locatae, XVI), XVI);
    CREDO_VERUM (locatae[ZEPHYRUM].statua == v.statuae[CADENS_PLUVIA]);
    CREDO_AEQUALIS_I32 (v.picta, XVI);

    CREDO_GRADUS("color: floccus nocte obscurus, gutta die clara");
    CREDO_VERUM (v.nivis_statua->materiae[ZEPHYRUM].color[ZEPHYRUM]
        < 0.05f);
    CREDO_VERUM (v.pluviae_statua->materiae[ZEPHYRUM].color[ZEPHYRUM]
        > 0.3f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nix", _sectio_nix, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pluvia", _sectio_pluvia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "folia", _sectio_folia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locare", _sectio_locare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("cadentia_viva", SECTIONES);
}
