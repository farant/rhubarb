/* probatio_mundus_lusor.c - persona ducta sine latere, fenestra aut
 * pictore: iussa, oculus, mores, tormentum iunctum, tabula communis
 *
 * Locus: solum XVI tegularum denarum, x et z in [0, 40], y 0.
 */
#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "mundus_solum.h"
#include "mundus_lusor.h"
#include "mundus_lusor_constitutio.h"
#include "tormentum_lusor.h"
#include "tormentum_lusor_constitutio.h"
#include "constitutio.h"
#include "credo.h"
#include "mundus_locus_fictus.h"

#include <math.h>
#include <string.h>

#define TEGULAE XVI
#define GRADUS  0.0166667f

nomen structura {
       MundusLusor l;
    TormentumLusor i;
} Theatrum;

interior Theatrum*
_theatrum (
    CredoContextus* c)
{
              Theatrum* t = (Theatrum*)loci_ficti_memoria(c,
                  magnitudo(Theatrum));
    LociFictiQuadratum q[TEGULAE];
                   i32 k;

    (vacuum)loci_ficti_locus;
    per (k = ZEPHYRUM; k < TEGULAE; k++)
    {
        q[k] = loci_ficti_quadratum((f32)(k % IV) * 10.0f,
            (f32)(k % IV) * 10.0f + 10.0f, (f32)(k / IV) * 10.0f,
            (f32)(k / IV) * 10.0f + 10.0f, 0.0f, 0.0f,
            LOCI_FICTI_GRESSIBILE);
    }
    mundus_lusor_initiare(&t->l, NIHIL);
    tormentum_lusor_initiare(&t->i, NIHIL);
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q, TEGULAE),
            c->piscina));
    t->l.oculus_liber    = VERUM;
    t->l.oculi_gyrus     = 0.0f;
    t->l.forma.altitudo  = 2.0f;
    redde t;
}

/* gradus integer, ordine ludi */
interior vacuum
_gradi (
    Theatrum* t,
         i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        mundus_lusor_oculum_curare(&t->l, GRADUS);
        tormentum_lusor_curare(&t->i, &t->l, GRADUS);
        t->l.statur = t->i.tormentum.status != TORMENTUM_QUIES;
        mundus_lusor_gradi(&t->l, GRADUS);
    }
}

interior vacuum
_sectio_iussa (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("ponere: locus datus, aut initium soli");
    CREDO_FALSUM(t->l.positum);
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));
    CREDO_VERUM(t->l.positum);
    CREDO_F32_PROXIMUS(t->l.corpus.x, 20.0f, 0.0001f);
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 500.0f, 500.0f));
    CREDO_VERUM(t->l.corpus.x < 40.0f && t->l.corpus.z < 40.0f);

    CREDO_GRADUS("sursum ab oculo abit; oculus versus directionem "
        "vertit");
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));
    CREDO_FALSUM(mundus_lusor_ambulat(&t->l));
    t->l.tentae[MUNDUS_LUSOR_SURSUM] = VERUM;
    CREDO_VERUM(mundus_lusor_ambulat(&t->l));
    _gradi(t, XXX);
    CREDO_VERUM(t->l.corpus.z < 18.5f);
    CREDO_F32_PROXIMUS(t->l.corpus.x, 20.0f, 0.01f);
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));
    t->l.oculi_gyrus = 90.0f;
    _gradi(t, XXX);
    CREDO_VERUM(t->l.corpus.x > 21.5f);
    CREDO_F32_PROXIMUS(t->l.corpus.z, 20.0f, 0.01f);

    CREDO_GRADUS("clavis manum vincit; quies omnia purgat");
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));
    t->l.manus_sursum = -1.0f;
    _gradi(t, X);
    CREDO_VERUM(t->l.corpus.x > 20.0f);
    t->l.tentae[MUNDUS_LUSOR_SURSUM] = FALSUM;
    _gradi(t, XXX);
    CREDO_VERUM(t->l.corpus.x < 20.0f);
    mundus_lusor_quiescere(&t->l);
    CREDO_FALSUM(mundus_lusor_ambulat(&t->l));

    CREDO_GRADUS("statur: ludus intentum consumit, persona stat");
    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));
    t->l.tentae[MUNDUS_LUSOR_SURSUM]  = VERUM;
    t->l.statur                       = VERUM;
    mundus_lusor_gradi(&t->l, 0.5f);
    CREDO_F32_PROXIMUS(t->l.corpus.x, 20.0f, 0.0f);
    CREDO_F32_PROXIMUS(t->l.corpus.z, 20.0f, 0.0f);
}

interior vacuum
_sectio_oculus (
    CredoContextus* c)
{
        Theatrum* t = _theatrum(c);
    StatuaOculus  o;

    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 20.0f));

    CREDO_GRADUS("versio per mores: gradus per secundam et fines");
    CREDO_FALSUM(mundus_lusor_vertit(&t->l));
    t->l.versae[MUNDUS_LUSOR_DEXTRUM] = VERUM;
    CREDO_VERUM(mundus_lusor_vertit(&t->l));
    mundus_lusor_oculum_curare(&t->l, 0.05f);
    CREDO_F32_PROXIMUS(t->l.oculi_gyrus, 6.0f, 0.001f);
    t->l.mores.oculi_celeritas = 240.0f;
    mundus_lusor_oculum_curare(&t->l, 0.05f);
    CREDO_F32_PROXIMUS(t->l.oculi_gyrus, 18.0f, 0.001f);
    /* gradus longus ad 0.1 s coactus */
    mundus_lusor_oculum_curare(&t->l, 5.0f);
    CREDO_F32_PROXIMUS(t->l.oculi_gyrus, 42.0f, 0.001f);
    t->l.versae[MUNDUS_LUSOR_DEXTRUM]  = FALSUM;
    t->l.versio_sursum                 = -1.0f;
    _gradi(t, CCC);
    CREDO_F32_PROXIMUS(t->l.oculi_inclinatio,
        t->l.mores.oculi_inclinatio_maxima, 0.0001f);
    t->l.versio_sursum = 1.0f;
    _gradi(t, CCC);
    CREDO_F32_PROXIMUS(t->l.oculi_inclinatio,
        t->l.mores.oculi_inclinatio_minima, 0.0001f);

    CREDO_GRADUS("visus fixus: oculus non vertitur");
    t->l.oculus_liber = FALSUM;
    CREDO_FALSUM(mundus_lusor_vertit(&t->l));
    t->l.oculus_liber = VERUM;

    CREDO_GRADUS("prospectus: qui in circulo stat ad gyrum vertitur");
    t->l.versio_sursum          = 0.0f;
    t->l.oculi_inclinatio       = 20.0f;
    t->l.mores.oculus_vicorum   = VERUM;
    t->l.prospectus_x           = 20.0f;
    t->l.prospectus_z           = 21.0f;
    t->l.prospectus_radius      = 2.0f;
    t->l.prospectus_gyrus       = 123.0f;
    t->l.prospectus_inclinatio  = 31.0f;
    t->l.oculi_parietum         = 0.0f;
    _gradi(t, CCC);
    CREDO_F32_PROXIMUS(t->l.oculi_gyrus, 123.0f, 0.01f);
    CREDO_F32_PROXIMUS(t->l.oculi_inclinatio, 31.0f, 0.01f);
    t->l.oculi_gyrus     = 60.0f;
    t->l.oculi_parietum  = 0.0f;
    t->l.prospectus_x    = 30.0f;
    _gradi(t, CCC);
    CREDO_F32_PROXIMUS(t->l.oculi_gyrus, 60.0f, 0.01f);
    t->l.prospectus_radius     = 0.0f;
    t->l.mores.oculus_vicorum  = FALSUM;
    /* extra vicum oculus lente ad ordinarium redit et solvitur */
    _gradi(t, CCC);
    CREDO_FALSUM(t->l.oculi_locatus);

    CREDO_GRADUS("distantia et campus ex moribus");
    t->l.versio_sursum     = 0.0f;
    t->l.oculi_gyrus       = 0.0f;
    t->l.oculi_inclinatio  = 20.0f;
    t->l.oculi_distantia   = 0.0f;
    _gradi(t, I);
    CREDO_VERUM(mundus_lusor_oculum_ponere(&t->l, &o));
    CREDO_F32_PROXIMUS(o.campus, MUNDUS_OCULI_CAMPUS, 0.0f);
    CREDO_F32_PROXIMUS(o.locus.z - 20.0f, 7.0f
        * (f32)cos(20.0 * 3.14159265358979 / 180.0), 0.01f);
    t->l.mores.oculi_distantia  = 12.0f;
    t->l.mores.oculi_campus     = 40.0f;
    t->l.oculi_distantia        = 0.0f;
    _gradi(t, I);
    CREDO_VERUM(mundus_lusor_oculum_ponere(&t->l, &o));
    CREDO_F32_PROXIMUS(o.campus, 40.0f, 0.0f);
    CREDO_F32_PROXIMUS(o.locus.z - 20.0f, 12.0f
        * (f32)cos(20.0 * 3.14159265358979 / 180.0), 0.01f);
}

interior vacuum
_sectio_tormentum (
    CredoContextus* c)
{
        Theatrum* t = _theatrum(c);
    StatuaOculus  prope;
    StatuaOculus  altus;
             f32  meta;
             f32  x;
             f32  z;

    CREDO_VERUM(mundus_lusor_ponere(&t->l, 20.0f, 38.0f));
    t->l.corpus.facies = 180.0f;
    CREDO_VERUM(mundus_lusor_oculum_ponere(&t->l, &prope));

    CREDO_GRADUS("visu fixo non incipit");
    t->l.oculus_liber = FALSUM;
    CREDO_FALSUM(tormentum_lusor_incipere(&t->i, &t->l));
    t->l.oculus_liber = VERUM;

    CREDO_GRADUS("dirigens: intentum metam movet, persona stat");
    CREDO_VERUM(tormentum_lusor_incipere(&t->i, &t->l));
    CREDO_VERUM(tormentum_lusor_agit(&t->i));
    meta                               = t->i.tormentum.meta_z;
    t->l.tentae[MUNDUS_LUSOR_DEORSUM]  = VERUM;
    _gradi(t, XII);
    CREDO_F32_PROXIMUS(t->i.tormentum.meta_z - meta,
        t->i.mores.celeritas * 12.0f * GRADUS, 0.01f);
    CREDO_F32_PROXIMUS(t->l.corpus.z, 38.0f, 0.0f);

    CREDO_GRADUS("oculus altus; focus medium iactus");
    CREDO_VERUM(tormentum_lusor_oculum_ponere(&t->i, &t->l, &altus));
    CREDO_VERUM(altus.locus.y > prope.locus.y + 10.0f);
    tormentum_lusor_focus(&t->i, &t->l, &x, &z);
    CREDO_F32_PROXIMUS(z, (38.0f + t->i.tormentum.meta_z) * 0.5f,
        0.001f);

    CREDO_GRADUS("ictus desinit; persona iterum ambulat");
    tormentum_lusor_icere(&t->i, &t->l);
    CREDO_AEQUALIS_S32(t->i.tormentum.status, TORMENTUM_QUIES);
    CREDO_FALSUM(t->l.corpus.icere_vult);
    t->l.tentae[MUNDUS_LUSOR_DEORSUM]  = FALSUM;
    t->l.tentae[MUNDUS_LUSOR_SURSUM]   = VERUM;
    _gradi(t, XX);
    CREDO_VERUM(t->l.corpus.z < 37.5f);
}

interior b32
_ponere (
         CredoContextus* c,
            Constitutio* tabula,
     constans character* titulus,
                    f32  valor)
{
    ConstitutioAuctor a;

    a.auctor        = chorda_ex_literis("probatio", c->piscina);
    a.additamentum  = chorda_ex_literis("", c->piscina);
    a.tempus        = I;
    redde constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a, titulus,
        constitutio_valor_fractus(valor), NIHIL);
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
       ConstitutioCausa  causa;
            Constitutio* tabula  = constitutio_creare(c->piscina);
       MundusLusorMores  lusor   = mundus_lusor_mores_ordinarii();
    TormentumLusorMores  iactor    =
        tormentum_lusor_mores_ordinarii();
       MundusLusorMores lusor_n   = lusor;
    TormentumLusorMores iactor_n  = iactor;

    CREDO_GRADUS("praestituti sunt ordinarii ipsi");
    CREDO_NECESSE(mundus_lusor_constitutio_instituere(tabula, &lusor,
        &causa));
    CREDO_NECESSE(tormentum_lusor_constitutio_instituere(tabula,
        &iactor, &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM),
        XII);
    CREDO_VERUM(memcmp(&lusor, &lusor_n, magnitudo(lusor))
        == ZEPHYRUM);
    CREDO_VERUM(memcmp(&iactor, &iactor_n, magnitudo(iactor))
        == ZEPHYRUM);

    CREDO_GRADUS("nomen quodque campum suum movet");
    CREDO_VERUM(_ponere(c, tabula, "lusor.oculus.distantia", 9.0f));
    CREDO_VERUM(_ponere(c, tabula, "lusor.oculus.campus", 70.0f));
    CREDO_VERUM(_ponere(c, tabula, "lusor.oculus.celeritas", 90.0f));
    CREDO_VERUM(_ponere(c, tabula,
        "lusor.oculus.celeritas_inclinationis", 45.0f));
    CREDO_VERUM(_ponere(c, tabula, "lusor.oculus.inclinatio_minima",
        3.0f));
    CREDO_VERUM(_ponere(c, tabula, "lusor.oculus.inclinatio_maxima",
        75.0f));
    CREDO_VERUM(_ponere(c, tabula, "tormentum.meta.celeritas",
        60.0f));
    CREDO_VERUM(_ponere(c, tabula, "tormentum.oculus.inclinatio",
        44.0f));
    CREDO_VERUM(_ponere(c, tabula, "tormentum.oculus.distantia",
        25.0f));
    CREDO_VERUM(_ponere(c, tabula,
        "tormentum.oculus.distantia_per_iter", 0.5f));
    CREDO_VERUM(_ponere(c, tabula,
        "tormentum.oculus.altitudinis_pars", 2.0f));
    CREDO_VERUM(_ponere(c, tabula, "tormentum.oculus.scopi_pars",
        0.5f));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, FALSUM),
        XII);
    lusor_n.oculi_distantia                = 9.0f;
    lusor_n.oculi_campus                   = 70.0f;
    lusor_n.oculi_celeritas                = 90.0f;
    lusor_n.oculi_celeritas_inclinationis  = 45.0f;
    lusor_n.oculi_inclinatio_minima        = 3.0f;
    lusor_n.oculi_inclinatio_maxima        = 75.0f;
    iactor_n.celeritas                     = 60.0f;
    iactor_n.inclinatio                    = 44.0f;
    iactor_n.distantia                     = 25.0f;
    iactor_n.distantia_per_iter            = 0.5f;
    iactor_n.altitudinis_pars              = 2.0f;
    iactor_n.scopi_pars                    = 0.5f;
    CREDO_VERUM(memcmp(&lusor, &lusor_n, magnitudo(lusor))
        == ZEPHYRUM);
    CREDO_VERUM(memcmp(&iactor, &iactor_n, magnitudo(iactor))
        == ZEPHYRUM);

    CREDO_GRADUS("inclinatio minima maximam attingere non potest");
    CREDO_FALSUM(_ponere(c, tabula, "lusor.oculus.inclinatio_minima",
        20.0f));
    CREDO_FALSUM(_ponere(c, tabula, "lusor.oculus.inclinatio_maxima",
        15.0f));
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iussa", _sectio_iussa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oculus", _sectio_oculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tormentum", _sectio_tormentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundus_lusor", SECTIONES);
}
