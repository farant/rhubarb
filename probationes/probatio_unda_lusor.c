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
#include "unda_positura.h"
#include "unda_scintillae.h"
#include "constitutio.h"
#include "chorda.h"
#include "stereometria.h"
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
_theatrum_altum (
    CredoContextus* c,
               f32  mensa)
{
              Theatrum* t = (Theatrum*)loci_ficti_memoria(c,
                  magnitudo(Theatrum));
    LociFictiQuadratum q[TEGULAE];
                   i32 k;

    (vacuum)loci_ficti_locus;
    per (k = ZEPHYRUM; k < TEGULAE; k++)
    {
        f32 y = k / IV == ZEPHYRUM ? mensa : 0.0f;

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

interior Theatrum*
_theatrum (
    CredoContextus* c)
{
    redde _theatrum_altum(c, MENSA);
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

/* locus medius locatarum */
interior StereometriaVector
_medium_cristae (
    constans StatuaLocatae* l)
{
                      i32  numerus;
                      i32  k;
    constans StatuaLocata* s = statua_locatae_omnes(l, &numerus);
       StereometriaVector  m = stereometria_vector(0.0f, 0.0f, 0.0f);

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        m.x += s[k].locatio.e[XII] / (f32)numerus;
        m.y += s[k].locatio.e[XIII] / (f32)numerus;
        m.z += s[k].locatio.e[XIV] / (f32)numerus;
    }
    redde m;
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
    CREDO_F32_PROXIMUS(unda_lusor_clivus_standi(-10.0f), -10.0f,
        0.001f);
    CREDO_VERUM(unda_lusor_clivus_standi(90.0f) < 45.0f);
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
    unda_lusor_salire(&t->u);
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

/* bullam per @n gradus tenere, deinde dimittere */
interior vacuum
_onerare (
    Theatrum* t,
         i32  n)
{
    t->l.corpus.salire_vult  = VERUM;
    t->l.saltus_manus        = VERUM;
    _gradi(t, n);
    t->l.saltus_manus = FALSUM;
    _gradi(t, I);
}

interior vacuum
_sectio_onus (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         f32  sine;
         f32  prior;
         i32  k;

    CREDO_GRADUS("tactus brevis: saltus parvus, unda pergit");
    _ponere(t, 4.0f, 15.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, XXX);
    _onerare(t, II);
    CREDO_VERUM(t->u.volat);
    CREDO_VERUM(unda_lusor_vehitur(&t->u));
    CREDO_FALSUM(t->l.corpus.salire_vult);
    _gradi(t, L);
    CREDO_FALSUM(t->u.volat);
    CREDO_VERUM(unda_lusor_vehitur(&t->u));
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("onus plenum: erumpit, deinde celeritas redit");
    _ponere(t, 2.0f, 15.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, I);
    t->u.mores.onerandi_tempus = 0.3f;
    _onerare(t, XXX);
    CREDO_VERUM(t->u.erumpit);
    CREDO_VERUM(t->u.celeritas > t->u.mores.celeritas + 10.0f);
    prior = t->u.celeritas;
    _gradi(t, X);
    CREDO_VERUM(t->u.celeritas < prior);
    CREDO_VERUM(t->u.celeritas > t->u.mores.celeritas);
    CREDO_VERUM(t->u.celeritas <= t->u.mores.summa);
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("rupes: onus ante crepidinem dimissum altius fert");
    t->summa = 0.0f;
    _ponere(t, 20.0f, 18.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, C);
    sine = t->summa;
    CREDO_VERUM(sine > MENSA);
    unda_lusor_purgare(&t->u, &t->l);
    t->summa = 0.0f;
    _ponere(t, 20.0f, 18.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    t->l.corpus.salire_vult  = VERUM;
    t->l.saltus_manus        = VERUM;
    per (k = ZEPHYRUM; k < CC && t->u.y < MENSA - 3.0f; k++)
    {
        _gradi(t, I);
    }
    t->l.saltus_manus = FALSUM;
    _gradi(t, C);
    CREDO_VERUM(t->summa > sine + 3.0f);
    CREDO_VERUM(t->summa < MENSA + 25.0f);
    unda_lusor_purgare(&t->u, &t->l);
}

/* rupem altam @mensa cum onere @onus scandit. Redde: quantum supra
 * eam surgat; *@longe: quam procul a crepidine in summo arcu sit */
interior f32
_aggerem_temptare (
    CredoContextus* c,
               f32  mensa,
               f32  onus,
               f32* longe)
{
    Theatrum* t = _theatrum_altum(c, mensa);
         i32  k;

    _ponere(t, 20.0f, 28.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < CC && t->u.z > 16.0f; k++)
    {
        _gradi(t, I);
    }
    si (onus > 0.0f)
    {
        t->u.onerat         = VERUM;
        t->u.onus           = onus;
        t->u.oneris_tempus  = 1.0f;
    }
    t->summa      = 0.0f;
    t->descensus  = ZEPHYRUM;
    *longe        = 0.0f;
    per (k = ZEPHYRUM; k < CC && t->descensus == ZEPHYRUM
        && t->u.z > 0.5f; k++)
    {
        f32 prior = t->summa;

        _gradi(t, I);
        *longe = t->summa > prior ? 10.0f - t->u.z : *longe;
    }
    unda_lusor_purgare(&t->u, &t->l);
    redde t->summa - mensa;
}

/* bulla per @tenet gradus tenetur et @post gradus post crepidinem
 * dimittitur (minus: ante). Redde: quantum supra rupem surgat */
interior f32
_manu_temptare (
    CredoContextus* c,
               f32  mensa,
               s32  tenet,
               s32  post)
{
    Theatrum* t       = _theatrum_altum(c, mensa);
         s32  labrum  = ZEPHYRUM;
         s32  k;
         s32  n;

    per (n = ZEPHYRUM; n < (s32)II; n++)
    {
        /* prior cursus sine onere: quando crepido superetur */
        _ponere(t, 20.0f, 28.0f, 180.0f);
        CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
        t->u.z          = 39.0f;
        t->u.celeritas  = t->u.mores.celeritas;
        t->summa        = 0.0f;
        t->descensus    = ZEPHYRUM;
        per (k = I; k < (s32)CD && t->descensus == ZEPHYRUM
            && t->u.z > 0.5f; k++)
        {
            b32 prius = t->l.saltus_manus;

            t->l.saltus_manus        = n && k >= labrum + post - tenet
                && k < labrum + post;
            t->l.corpus.salire_vult  = t->l.saltus_manus && !prius;
            _gradi(t, I);
            si (!n && t->u.emissa && labrum == ZEPHYRUM)
            {
                labrum = k;
            }
        }
        t->l.saltus_manus = FALSUM;
        unda_lusor_purgare(&t->u, &t->l);
    }
    redde t->summa - mensa;
}

interior vacuum
_sectio_manus (
    CredoContextus* c)
{
    hic_manens constans f32 ALTITUDINES[] = { 3.0f, MENSA };
                        f32 dimidia;
                        f32 plena;
                        f32 longa;
                        i32 k;
                        s32 post;

    CREDO_GRADUS("manus praecox aut sera: onus plenius semper altius");
    per (k = ZEPHYRUM; k < II; k++)
    {
        per (post = -(s32)XXX; post <= (s32)XXIV; post += (s32)VI)
        {
            dimidia  = _manu_temptare(c, ALTITUDINES[k], (s32)XXIV,
                post);
            plena    = _manu_temptare(c, ALTITUDINES[k], (s32)L, post);
            longa    = _manu_temptare(c, ALTITUDINES[k], (s32)LXX,
                post);
            CREDO_VERUM(plena > dimidia + 2.0f);
            CREDO_VERUM(plena > 10.0f);
            CREDO_F32_PROXIMUS(longa, plena, 1.0f);
        }
    }
}

interior vacuum
_sectio_aggeris (
    CredoContextus* c)
{
    hic_manens constans f32 ALTITUDINES[] = { 3.0f, 4.0f, MENSA };
                        f32 longe;
                        f32 sine;
                        f32 media;
                        f32 plena;
                        i32 k;

    CREDO_GRADUS("onus emissum: rupes, etiam humilis, sursum iacit");
    per (k = ZEPHYRUM; k < III; k++)
    {
        sine   = _aggerem_temptare(c, ALTITUDINES[k], 0.0f, &longe);
        media  = _aggerem_temptare(c, ALTITUDINES[k], 0.5f, &longe);
        plena  = _aggerem_temptare(c, ALTITUDINES[k], 1.0f, &longe);
        CREDO_VERUM(longe < 0.6f * plena);
        CREDO_VERUM(media > sine + 1.5f);
        CREDO_VERUM(plena > media + 3.0f);
        CREDO_VERUM(plena > 11.0f);
        CREDO_VERUM(plena < 26.0f);
    }
    CREDO_GRADUS("saxum humile nihil iacit");
    plena = _aggerem_temptare(c, 1.0f, 1.0f, &longe);
    CREDO_VERUM(plena < 4.0f);
}

/* ex summa rupe alte emissa, @n gradus in latus intendens */
interior vacuum
_gyrare (
    Theatrum* t,
         i32  n,
         f32  vy)
{
    i32 k;

    _ponere(t, 20.0f, 18.0f, 0.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, XX);
    t->u.volat         = VERUM;
    t->u.vy            = vy;
    t->u.planum        = 0.5f;
    t->u.aeris_tempus  = 0.0f;
    t->descensus       = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CC && t->descensus == ZEPHYRUM; k++)
    {
        t->l.manus_dextrorsum  = k < n ? 1.0f : 0.0f;
        t->l.oculi_gyrus       = mundus_oculi_gyrus_post(t->u.facies);
        _gradi(t, I);
    }
    t->l.manus_dextrorsum = 0.0f;
}

interior vacuum
_sectio_gyri (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("sine intento nullus gyrus");
    _gyrare(t, ZEPHYRUM, 20.0f);
    CREDO_AEQUALIS_I32(t->descensus, I);
    CREDO_AEQUALIS_I32(t->u.gyri, ZEPHYRUM);
    CREDO_FALSUM(t->u.titubat);
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("breviter intentum: gyrus se complet, munde erumpit");
    _gyrare(t, XX, 20.0f);
    CREDO_AEQUALIS_I32(t->u.gyri, I);
    CREDO_VERUM(t->u.erumpit);
    CREDO_FALSUM(t->u.titubat);
    _gradi(t, XXX);
    CREDO_F32_PROXIMUS(t->u.gyrus, 0.0f, 1.0f);
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("saltus parvus: intentum viam flectit, personam non");
    _gyrare(t, CC, 11.0f);
    CREDO_AEQUALIS_I32(t->descensus, I);
    CREDO_AEQUALIS_I32(t->u.gyri, ZEPHYRUM);
    CREDO_FALSUM(t->u.titubat);
    CREDO_F32_PROXIMUS(t->u.gyrus, 0.0f, 0.001f);
    unda_lusor_purgare(&t->u, &t->l);
}

/* in plano per @n gradus acriter vertit, deinde recta pergit */
interior vacuum
_secare (
    Theatrum* t,
         i32  n)
{
    i32 k;

    _ponere(t, 0.0f, 0.0f, 0.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, LX);
    per (k = ZEPHYRUM; k < n; k++)
    {
        t->l.manus_dextrorsum  = 1.0f;
        t->l.oculi_gyrus       = mundus_oculi_gyrus_post(t->u.facies);
        _gradi(t, I);
    }
    t->l.manus_dextrorsum = 0.0f;
}

interior vacuum
_sectio_sectionis (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("versura longa: secat, exiens impellitur");
    _secare(t, XL);
    CREDO_VERUM(t->u.sectio > 0.9f || t->u.sectio < -0.9f);
    CREDO_F32_PROXIMUS(t->u.celeritas, t->u.mores.celeritas, 0.5f);
    _gradi(t, I);
    CREDO_VERUM(t->u.erumpit);
    CREDO_VERUM(t->u.celeritas > t->u.mores.celeritas + 3.0f);
    CREDO_F32_PROXIMUS(t->u.sectio, 0.0f, 0.001f);
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("versura brevis nihil dat");
    _secare(t, X);
    _gradi(t, I);
    CREDO_FALSUM(t->u.erumpit);
    unda_lusor_purgare(&t->u, &t->l);
}

/* pars lineae oculi libera */
interior f32
_pars_oculi (
    constans Theatrum* t)
{
    MundusOculiSitus situs = mundus_oculi_situs(t->l.oculi_gyrus);

    situs.distantia   = t->l.mores.oculi_distantia;
    situs.inclinatio  = t->l.oculi_inclinatio;
    redde mundus_oculi_distantia_libera(&t->l.mundus, ZEPHYRUM,
        t->l.forma.altitudo, &situs) / situs.distantia;
}

/* gradus @n ante murum, qui II unitates a tergo manet */
interior vacuum
_ante_murum (
    Theatrum* t,
         i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        t->u.z = 12.0f;
        _gradi(t, I);
    }
}

interior vacuum
_sectio_elationis (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("muro a tergo oculus supra tollitur");
    _ponere(t, 20.0f, 12.0f, 0.0f);
    t->l.oculi_gyrus = mundus_oculi_gyrus_post(0.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _ante_murum(t, XXX);
    CREDO_F32_PROXIMUS(t->u.oculi_elatio, 0.0f, 0.001f);
    CREDO_VERUM(_pars_oculi(t) < 0.5f);
    _ante_murum(t, C);
    CREDO_VERUM(t->u.oculi_elatio > 20.0f);
    CREDO_VERUM(_pars_oculi(t) > 0.6f);

    CREDO_GRADUS("manus regens oculum sibi retinet");
    t->u.oculi_quies = 0.0f;
    _gradi(t, I);
    CREDO_F32_PROXIMUS(t->u.oculi_elatio, 0.0f, 0.001f);
    unda_lusor_purgare(&t->u, &t->l);

    CREDO_GRADUS("in aperto non tollitur");
    _ponere(t, 20.0f, 20.0f, 0.0f);
    t->l.oculi_inclinatio = MUNDUS_OCULI_INCLINATIO;
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, LX);
    CREDO_F32_PROXIMUS(t->u.oculi_elatio, 0.0f, 0.001f);
    unda_lusor_purgare(&t->u, &t->l);
}

/* unus gradus undae et scintillarum. Redde: scintillae pictae */
interior i32
_scintillare (
          Theatrum* t,
    UndaScintillae* s,
     StatuaLocatae* l,
               b32  tenta)
{
    si (tenta && !t->u.onerat)
    {
        t->l.corpus.salire_vult = VERUM;
    }
    t->l.saltus_manus = tenta;
    _gradi(t, I);
    (vacuum)unda_scintillas_gradui(s, &t->u, t->l.corpus.x,
        t->l.corpus.y, t->l.corpus.z, 2.0f, GRADUS);
    statua_locatae_vacare(l);
    redde unda_scintillas_locare(s, l);
}

interior vacuum
_sectio_scintillarum (
    CredoContextus* c)
{
          Theatrum* t        = _theatrum(c);
    UndaScintillae* s        = unda_scintillas_creare(c->piscina);
     StatuaLocatae* l        = statua_locatae_creare(c->piscina, CC);
               i32  anuli    = ZEPHYRUM;
               i32  dimidio  = ZEPHYRUM;
               i32  n        = ZEPHYRUM;
               i32  k;

    CREDO_NON_NIHIL(s);
    CREDO_NON_NIHIL(l);
    t->u.mores.celeritas = 1.0f;
    _ponere(t, 20.0f, 20.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        n += _scintillare(t, s, l, FALSUM);
    }
    CREDO_GRADUS("sine onere et post tactum brevem nihil videtur");
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        n += _scintillare(t, s, l, VERUM);
    }
    per (k = ZEPHYRUM; k < XC; k++)
    {
        n += _scintillare(t, s, l, FALSUM);
    }
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);

    CREDO_GRADUS("onus crescit: plura; plenum: anulus semel");
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        n      = _scintillare(t, s, l, VERUM);
        anuli  += unda_scintillae_plenae(s) ? I : ZEPHYRUM;
        si (k == XXIV)
        {
            dimidio = n;
            CREDO_AEQUALIS_I32(anuli, ZEPHYRUM);
        }
    }
    CREDO_VERUM(dimidio > ZEPHYRUM);
    CREDO_VERUM(n > dimidio);
    CREDO_AEQUALIS_I32(anuli, I);

    CREDO_GRADUS("dimissum: erumpit, deinde omnia exstinguuntur");
    n = _scintillare(t, s, l, FALSUM);
    CREDO_VERUM(t->u.erumpit);
    CREDO_VERUM(n > XX);
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        n = _scintillare(t, s, l, FALSUM);
    }
    CREDO_AEQUALIS_I32(n, ZEPHYRUM);

    CREDO_GRADUS("purgatae statim tacent");
    per (k = ZEPHYRUM; k < XL; k++)
    {
        n = _scintillare(t, s, l, VERUM);
    }
    CREDO_VERUM(n > ZEPHYRUM);
    unda_scintillas_purgare(s);
    statua_locatae_vacare(l);
    CREDO_AEQUALIS_I32(unda_scintillas_locare(s, l), ZEPHYRUM);
    unda_lusor_purgare(&t->u, &t->l);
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
                   i32  exstant[IV];
    StereometriaVector  medium;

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

    CREDO_GRADUS("crista oculum et personam non celat");
    medium = _medium_cristae(l);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        /* retro est +x: longe a tergo, in crista, post cristam cum
         * persona ultra eam, persona ante cristam */
        hic_manens constans f32 OCULI[]    = { -30.0f, 0.0f, -4.0f,
            -8.0f };
        hic_manens constans f32 PERSONAE[] = { -20.0f, 4.0f, 4.0f,
            -4.0f };

        unda_picturam_spectare(p, stereometria_vector(medium.x
            + OCULI[k], medium.y, medium.z), stereometria_vector(
            medium.x + PERSONAE[k], medium.y, medium.z));
        statua_locatae_vacare(l);
        exstant[k] = unda_picturam_locare(p, l);
    }
    CREDO_AEQUALIS_I32(exstant[ZEPHYRUM], VII);
    CREDO_VERUM(exstant[I] >= II && exstant[I] <= VI);
    CREDO_VERUM(exstant[II] >= II && exstant[II] <= VI);
    CREDO_AEQUALIS_I32(exstant[III], VII);
    per (k = ZEPHYRUM; k < DC; k++)
    {
        _gradi(t, I);
        (vacuum)unda_picturam_gradui(p, &t->u, UNDA_SOLUM_TERRA,
            GRADUS);
    }
    statua_locatae_vacare(l);
    CREDO_AEQUALIS_I32(unda_picturam_locare(p, l), ZEPHYRUM);
}

/* agger angustus (II latus) altitudinis @alta per viam in x 14 .. 16.
 * Redde: y summa undae */
interior f32
_trans_aggerem (
    CredoContextus* c,
          Theatrum* t,
               f32  alta,
               f32* corporis_y)
{
    LociFictiQuadratum q[III];
                   f32 summa = 0.0f;
                   i32 k;

    q[ZEPHYRUM] = loci_ficti_quadratum(0.0f, 14.0f, 0.0f, 40.0f, 0.0f,
        0.0f, LOCI_FICTI_GRESSIBILE);
    q[I] = loci_ficti_quadratum(14.0f, 16.0f, 0.0f, 40.0f, alta, alta,
        LOCI_FICTI_GRESSIBILE);
    q[II] = loci_ficti_quadratum(16.0f, 40.0f, 0.0f, 40.0f, 0.0f, 0.0f,
        LOCI_FICTI_GRESSIBILE);
    unda_lusor_purgare(&t->u, &t->l);
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q, III), c->piscina));
    _ponere(t, 4.0f, 20.0f, 90.0f);
    *corporis_y = 1.0e9f;
    si (!unda_lusor_incipere(&t->u, &t->l))
    {
        redde -1.0f;
    }
    t->emissae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < CC && t->u.x < 24.0f; k++)
    {
        _gradi(t, I);
        summa = t->u.y > summa ? t->u.y : summa;
        si (   t->u.x > 14.5f && t->u.x < 15.5f
            && t->l.corpus.y < *corporis_y)
        {
            *corporis_y = t->l.corpus.y;
        }
    }
    redde summa;
}

interior vacuum
_sectio_saxa (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         f32  corpus;
         f32  summa;

    CREDO_GRADUS("saxum humile sub unda evanescit, pedes supra eunt");
    CREDO_VERUM(t->u.mores.tegit < t->u.mores.altitudo);
    summa = _trans_aggerem(c, t, 1.25f, &corpus);
    CREDO_F32_PROXIMUS(summa, 0.0f, 0.05f);
    CREDO_AEQUALIS_I32(t->emissae, ZEPHYRUM);
    CREDO_VERUM(corpus > 1.25f);

    CREDO_GRADUS("saxum altius tanto minus altum est");
    summa = _trans_aggerem(c, t, 2.5f, &corpus);
    CREDO_VERUM(summa > 0.9f);
    CREDO_VERUM(summa < 1.5f);
    CREDO_AEQUALIS_I32(t->emissae, ZEPHYRUM);
    CREDO_VERUM(corpus > 2.0f);
}

/* homunculus: radix, truncus, caput, brachia deorsum, crura recta. Os
 * quodque suum manus aut pedem habet */
#define HOMUNCULI_NODI X

interior Statua*
_homunculus (
    CredoContextus* c,
            chorda* tituli)
{
    hic_manens constans structura {
        constans character* titulus;
                       s32  parens;
                       f32  x;
                       f32  y;
    } OSSA[HOMUNCULI_NODI] = {
        { "root", -I, 0.0f, 0.0f }, { "torso", ZEPHYRUM, 0.0f, 1.0f },
        { "head", I, 0.0f, 0.6f }, { "arm_l", I, 0.3f, 0.5f },
        { "hand_l", III, 0.0f, -0.5f }, { "arm_r", I, -0.3f, 0.5f },
        { "hand_r", V, 0.0f, -0.5f }, { "leg_l", ZEPHYRUM, 0.2f, 0.9f },
        { "foot_l", VII, 0.0f, -0.9f }, { "leg_r", ZEPHYRUM, -0.2f,
            0.9f }
    };
    Statua* s = (Statua*)loci_ficti_memoria(c, magnitudo(Statua));
       i32  k;

    s->nodorum  = HOMUNCULI_NODI;
    s->nodi     = (StatuaNodus*)loci_ficti_memoria(c, HOMUNCULI_NODI
        * magnitudo(StatuaNodus));
    s->ordo     = (i32*)loci_ficti_memoria(c, HOMUNCULI_NODI
        * magnitudo(i32));
    per (k = ZEPHYRUM; k < HOMUNCULI_NODI; k++)
    {
        s->ordo[k]         = k;
        s->nodi[k].parens  = OSSA[k].parens;
        s->nodi[k].rete    = -I;
        s->nodi[k].translatio   = stereometria_vector(OSSA[k].x,
            OSSA[k].y, 0.0f);
        s->nodi[k].rotatio  = stereometria_quaternio_identitas();
        s->nodi[k].scala    = stereometria_vector(1.0f, 1.0f, 1.0f);
        tituli[k]               = chorda_ex_literis(OSSA[k].titulus,
            c->piscina);
    }
    redde s;
}

interior vacuum
_sectio_positura (
    CredoContextus* c)
{
              Theatrum* t = _theatrum(c);
          UndaPositura* p = unda_positura_creare(c->piscina);
                chorda  tituli[HOMUNCULI_NODI];
                Statua* s = _homunculus(c, tituli);
    StereometriaMatrix  data[HOMUNCULI_NODI];
          StatuaLocata  l;
                   i32  k;

    CREDO_GRADUS("artus ex titulis inveniuntur; os sine fine deest");
    CREDO_NON_NIHIL(p);
    CREDO_AEQUALIS_I32(unda_posituram_personae(p, s, NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(unda_posituram_personae(p, s, tituli), III);
    statua_positura(s, -I, 0.0f, data);

    CREDO_GRADUS("ante undam positura data non mutatur");
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = s;
    l.matrices  = data;
    l.locatio   = stereometria_identitas();
    CREDO_FALSUM(unda_posituram_gradui(p, &t->u, GRADUS));
    unda_posituram_locare(p, &t->u, &l);
    CREDO_VERUM(l.matrices == data);

    CREDO_GRADUS("vehens brachia extendit, corpus subsidit, pes in terra "
        "manet");
    _ponere(t, 4.0f, 20.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < LX; k++)
    {
        _gradi(t, I);
        CREDO_VERUM(unda_posituram_gradui(p, &t->u, GRADUS));
    }
    CREDO_VERUM(unda_positurae_pondus(p) > 0.95f);
    unda_posituram_locare(p, &t->u, &l);
    CREDO_VERUM(l.matrices != data);
    CREDO_VERUM(l.matrices[IV].e[XII] > 0.6f);
    CREDO_VERUM(l.matrices[VI].e[XII] < -0.6f);
    CREDO_VERUM(l.matrices[I].e[XIII] < 0.95f);
    CREDO_F32_PROXIMUS(l.matrices[VIII].e[XIII], 0.0f, 0.01f);
    CREDO_VERUM(l.matrices[VIII].e[XII] > 0.4f);
    CREDO_F32_PROXIMUS(data[IV].e[XII], 0.3f, 0.001f);

    CREDO_GRADUS("post undam habitus evanescit");
    unda_lusor_desinere(&t->u);
    per (k = ZEPHYRUM; k < LX; k++)
    {
        _gradi(t, I);
        (vacuum)unda_posituram_gradui(p, &t->u, GRADUS);
    }
    CREDO_F32_PROXIMUS(unda_positurae_pondus(p), 0.0f, 0.0001f);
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
    { "onus", _sectio_onus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manus", _sectio_manus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aggeris", _sectio_aggeris, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gyri", _sectio_gyri, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sectio", _sectio_sectionis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "elatio", _sectio_elationis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scintillae", _sectio_scintillarum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saxa", _sectio_saxa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "positura", _sectio_positura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("unda_lusor", SECTIONES);
}
