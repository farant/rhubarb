/* probatio_unda_lusor.c - unda terrae: celeritas, rupes, lacus, extra
 * tabulam, finis, saltus, oculus, glebae pictae
 *
 * Locus: x et z in [0, 40]; z < 10 mensa alta VIII unitates (rupes
 * recta), z in [10, 30] planum y 0, z > 30 aqua y 0.
 */
#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "mundus_solum.h"
#include "mundus_lusor.h"
#include "mundus_oculi_situs.h"
#include "unda_lusor.h"
#include "unda_lusor_constitutio.h"
#include "unda_pictura.h"
#include "constitutio.h"
#include "credo.h"
#include "mundus_locus_fictus.h"

#include <math.h>
#include <string.h>

#define TEGULAE   XVI
#define MENSA     8.0f
#define GRADUS    0.0166667f

nomen structura {
    MundusLusor l;
      UndaLusor u;
            f32 summa;          /* y summa itineris */
            i32 emissae;
            i32 descensus;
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
        f32 y = k / IV == ZEPHYRUM ? MENSA : 0.0f;

        q[k] = loci_ficti_quadratum((f32)(k % IV) * 10.0f,
            (f32)(k % IV) * 10.0f + 10.0f, (f32)(k / IV) * 10.0f,
            (f32)(k / IV) * 10.0f + 10.0f, y, y,
            k / IV == III ? STATUA_SIGNUM_AQUA : LOCI_FICTI_GRESSIBILE);
    }
    mundus_lusor_initiare(&t->l, NIHIL);
    unda_lusor_initiare(&t->u, NIHIL);
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q, TEGULAE),
            c->piscina));
    t->l.oculus_liber    = VERUM;
    t->l.forma.altitudo  = 2.0f;
    redde t;
}

interior vacuum
_ponere (
    Theatrum* t,
         f32  x,
         f32  z,
         f32  facies)
{
    (vacuum)mundus_lusor_ponere(&t->l, x, z);
    t->l.corpus.facies = facies;
}

interior vacuum
_gradi (
    Theatrum* t,
         i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        (vacuum)unda_lusor_curare(&t->u, &t->l, GRADUS);
        mundus_lusor_gradi(&t->l, GRADUS);
        t->summa      = t->u.y > t->summa ? t->u.y : t->summa;
        t->emissae    += t->u.emissa ? I : ZEPHYRUM;
        t->descensus  += t->u.descendit ? I : ZEPHYRUM;
    }
}

interior vacuum
_sectio_planum (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         f32  x;
         f32  z;

    CREDO_GRADUS("sine arte aut persona non incipit");
    CREDO_FALSUM(unda_lusor_incipere(&t->u, &t->l));
    _ponere(t, 4.0f, 20.0f, 90.0f);
    t->u.mores.activa = FALSUM;
    CREDO_FALSUM(unda_lusor_incipere(&t->u, &t->l));
    t->u.mores.activa = VERUM;

    CREDO_GRADUS("vehitur bis celerius quam currit, corpus supra "
        "terram fertur");
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    CREDO_FALSUM(unda_lusor_incipere(&t->u, &t->l));
    CREDO_VERUM(unda_lusor_vehitur(&t->u));
    _gradi(t, I);
    CREDO_VERUM(t->u.incepit);
    CREDO_VERUM(t->l.corpus.fertur);
    _gradi(t, XL);
    CREDO_FALSUM(t->u.incepit);
    x = t->u.x;
    _gradi(t, XXX);
    CREDO_F32_PROXIMUS(t->u.x - x, 0.5f * t->u.mores.celeritas, 0.2f);
    CREDO_F32_PROXIMUS(t->u.z, 20.0f, 0.01f);
    CREDO_F32_PROXIMUS(t->l.corpus.y, t->u.mores.altitudo, 0.05f);
    CREDO_F32_PROXIMUS(t->u.inclinatio, 0.0f, 1.0f);

    CREDO_GRADUS("intentum vertit, non sistit");
    _ponere(t, 8.0f, 20.0f, 90.0f);
    unda_lusor_purgare(&t->u, &t->l);
    CREDO_FALSUM(t->l.corpus.fertur);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    t->l.oculi_gyrus                   =
        mundus_oculi_gyrus_post(90.0f);
    t->u.mores.oculi_sequela           = 0.0f;
    t->l.tentae[MUNDUS_LUSOR_DEORSUM]  = VERUM;
    _gradi(t, XII);
    CREDO_VERUM(fabs((f64)(t->u.facies - 90.0f)) > 20.0);
    CREDO_VERUM(t->u.celeritas > 9.0f);

    CREDO_GRADUS("finis: corpus dimittitur et in solo pergit");
    t->l.tentae[MUNDUS_LUSOR_DEORSUM] = FALSUM;
    unda_lusor_desinere(&t->u);
    _gradi(t, I);
    CREDO_VERUM(t->u.finita);
    CREDO_FALSUM(t->u.desiluit);
    CREDO_FALSUM(unda_lusor_vehitur(&t->u));
    CREDO_FALSUM(t->l.corpus.fertur);
    _gradi(t, I);
    CREDO_FALSUM(t->u.finita);
    _gradi(t, XC);
    CREDO_F32_PROXIMUS(t->l.corpus.y, 0.0f, 0.05f);
    z = t->l.corpus.z;
    _gradi(t, X);
    CREDO_F32_PROXIMUS(t->l.corpus.z, z, 0.05f);
}

interior vacuum
_sectio_rupes (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         i32  k;

    CREDO_GRADUS("rupem rectam ascendit et supra eam iacitur");
    _ponere(t, 20.0f, 22.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < CC && t->u.inclinatio < 60.0f; k++)
    {
        _gradi(t, I);
    }
    CREDO_VERUM(k < CC);
    CREDO_VERUM(t->u.z > 9.5f && t->u.z < 11.5f);
    per (k = ZEPHYRUM; k < CC && t->u.z > 6.0f; k++)
    {
        _gradi(t, I);
    }
    CREDO_VERUM(k < LX);
    CREDO_VERUM(t->emissae > ZEPHYRUM);
    CREDO_VERUM(t->summa > MENSA + 0.5f);
    CREDO_VERUM(t->summa < MENSA + 5.0f);
    CREDO_VERUM(t->u.y >= MENSA - 0.01f);

    CREDO_GRADUS("de crepidine volat, descendit, pergit");
    _ponere(t, 20.0f, 4.0f, 0.0f);
    unda_lusor_purgare(&t->u, &t->l);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    t->emissae    = ZEPHYRUM;
    t->descensus  = ZEPHYRUM;
    _gradi(t, LXXX);
    CREDO_VERUM(t->emissae > ZEPHYRUM);
    CREDO_VERUM(t->descensus > ZEPHYRUM);
    CREDO_VERUM(unda_lusor_vehitur(&t->u));
    CREDO_VERUM(t->u.y < 0.5f);
}

/* extra tabulam: planum altum III, sine aqua */
interior b32
_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    (vacuum)x;
    (vacuum)z;
    *y     = *(f32*)ctx;
    *aqua  = FALSUM;
    redde VERUM;
}

interior vacuum
_sectio_aqua_et_procul (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         f32  y = 0.0f;
         f32  via;

    CREDO_GRADUS("super aquam eadem celeritate");
    t->u.procul      = _procul;
    t->u.procul_ctx  = &y;
    _ponere(t, 20.0f, 24.0f, 0.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, XL);
    CREDO_VERUM(t->u.z > 31.0f);
    CREDO_VERUM(t->u.in_aqua);
    CREDO_F32_PROXIMUS(t->u.y, 0.0f, 0.1f);

    CREDO_GRADUS("extra tabulam generator respondet; finis differtur");
    _gradi(t, XL);
    CREDO_VERUM(t->u.z > 41.0f);
    CREDO_FALSUM(t->u.in_aqua);
    unda_lusor_desinere(&t->u);
    _gradi(t, X);
    CREDO_VERUM(unda_lusor_vehitur(&t->u));
    CREDO_FALSUM(t->u.finita);

    CREDO_GRADUS("in tabulam reversa finitur");
    t->l.oculi_gyrus                  = mundus_oculi_gyrus_post(180.0f);
    t->u.mores.oculi_sequela          = 0.0f;
    t->l.tentae[MUNDUS_LUSOR_SURSUM]  = VERUM;
    via                               = t->u.via;
    _gradi(t, CC);
    CREDO_VERUM(t->u.via > via + 5.0f);
    CREDO_FALSUM(unda_lusor_vehitur(&t->u));
}

interior vacuum
_sectio_saltus_et_oculus (
    CredoContextus* c)
{
    Theatrum* t      = _theatrum(c);
         f32  summa  = 0.0f;
         i32  k;

    CREDO_GRADUS("saltus petitus: desilit altius quam currens salit");
    _ponere(t, 6.0f, 20.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, XX);
    t->l.corpus.salire_vult = VERUM;
    _gradi(t, I);
    CREDO_VERUM(t->u.finita);
    CREDO_VERUM(t->u.desiluit);
    CREDO_FALSUM(unda_lusor_vehitur(&t->u));
    CREDO_FALSUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < LXXX; k++)
    {
        _gradi(t, I);
        summa = t->l.corpus.y > summa ? t->l.corpus.y : summa;
    }
    CREDO_VERUM(summa > 3.5f);
    CREDO_VERUM(summa < 6.5f);
    CREDO_FALSUM(t->l.corpus.fertur);
    CREDO_F32_PROXIMUS(t->l.corpus.y, 0.0f, 0.05f);

    CREDO_GRADUS("oculus recedit, post undam venit, deinde redit");
    _ponere(t, 4.0f, 20.0f, 90.0f);
    t->l.oculi_gyrus = mundus_oculi_gyrus_post(0.0f);
    CREDO_F32_PROXIMUS(unda_lusor_recessus(&t->u), 1.0f, 0.1f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, C);
    CREDO_VERUM(unda_lusor_recessus(&t->u) > 1.25f);
    CREDO_VERUM(fabs((f64)(t->l.oculi_gyrus
        - mundus_oculi_gyrus_post(90.0f))) < 45.0);
    unda_lusor_purgare(&t->u, &t->l);
    _gradi(t, CC);
    CREDO_F32_PROXIMUS(unda_lusor_recessus(&t->u), 1.0f, 0.02f);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
         Theatrum* t = _theatrum(c);
      UndaPictura* p = unda_pictura_creare(c->piscina);
    StatuaLocatae* l = statua_locatae_creare(c->piscina, C);
              i32  k;
              i32  in_via;

    CREDO_GRADUS("glebae vehentem sequuntur, post finem crista manet");
    CREDO_NON_NIHIL(p);
    CREDO_NON_NIHIL(l);
    CREDO_FALSUM(unda_picturam_gradui(p, &t->u, UNDA_SOLUM_TERRA,
        GRADUS));
    _ponere(t, 4.0f, 20.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < XL; k++)
    {
        _gradi(t, I);
        CREDO_VERUM(unda_picturam_gradui(p, &t->u, UNDA_SOLUM_TERRA,
            GRADUS));
    }
    statua_locatae_vacare(l);
    in_via = unda_picturam_locare(p, l);
    CREDO_VERUM(in_via >= V && in_via <= XXX);
    unda_lusor_desinere(&t->u);
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        _gradi(t, I);
        (vacuum)unda_picturam_gradui(p, &t->u, UNDA_SOLUM_TERRA,
            GRADUS);
    }
    statua_locatae_vacare(l);
    CREDO_AEQUALIS_I32(unda_picturam_locare(p, l), VII);
    per (k = ZEPHYRUM; k < DC; k++)
    {
        _gradi(t, I);
        (vacuum)unda_picturam_gradui(p, &t->u, UNDA_SOLUM_TERRA,
            GRADUS);
    }
    statua_locatae_vacare(l);
    CREDO_AEQUALIS_I32(unda_picturam_locare(p, l), ZEPHYRUM);
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
         Constitutio* tabula  = constitutio_creare(c->piscina);
      UndaLusorMores  mores   = unda_lusor_mores_ordinarii();
    ConstitutioCausa  causa;

    CREDO_GRADUS("tabula communis mores undae legit");
    CREDO_VERUM(unda_lusor_constitutio_instituere(tabula, &mores,
        &causa));
    CREDO_VERUM(constitutio_veritas(tabula, constitutio_ansa(tabula,
        "unda.activa", CONSTITUTIO_VERITAS, &causa)));
    CREDO_F32_PROXIMUS(constitutio_fractus(tabula,
        constitutio_ansa(tabula, "unda.celeritas", CONSTITUTIO_FRACTUS,
            &causa)), 18.0f, 0.001f);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "planum", _sectio_planum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rupes", _sectio_rupes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua_et_procul", _sectio_aqua_et_procul, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "saltus_et_oculus", _sectio_saltus_et_oculus, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("unda_lusor", SECTIONES);
}
