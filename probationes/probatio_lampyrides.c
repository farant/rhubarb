/* probatio_lampyrides.c - lampyrides: quando volent, ubi, quomodo
 * micent, concentus, fuga, eadem ex loco et tempore */

#include "latina.h"
#include "credo.h"
#include "lampyrides.h"
#include <string.h>

#define CAPACITAS  M

/* prata ad occidentem (x < 0), palus ad orientem; clivus lenis */
interior f32
_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)z;
    redde 10.0f + 0.1f * x;
}

interior vacuum
_locus (
    constans vacuum* datum,
                f32  x,
                f32  z,
    LampyridumLocus* locus)
{
    (vacuum)z;
    locus->gramen  = x < 0.0f ? 1.0f : 0.0f;
    locus->umidum  = x < 0.0f ? 0.0f : 1.0f;
    locus->margo   = datum ? 1.0f : 0.0f;
}

interior LampyridumTerra
_terra (vacuum)
{
    LampyridumTerra t;

    t.altitudo  = _altitudo;
    t.locus     = _locus;
    t.datum     = NIHIL;
    redde t;
}

interior LampyridumCaelum
_caelum (
    f32 hora)
{
    LampyridumCaelum c;

    c.hora         = hora;
    c.tempus_anni  = I;
    c.pluvia       = 0.0f;
    c.ventus       = 1.0f;
    redde c;
}

interior LampyridumSpectator
_spectator (
    f32 x,
    f32 z)
{
    LampyridumSpectator s;

    s.x         = x;
    s.y         = 10.0f + 0.1f * x;
    s.z         = z;
    s.oculus_x  = x;
    s.oculus_z  = z;
    redde s;
}

/* cellas omnes quaerere, ut numerus vocationum nihil mutet */
interior vacuum
_implere (
                      Lampyrides* l,
        constans LampyridumMores* m,
    constans LampyridumSpectator* s,
                             f64  tempus)
{
    LampyridumTerra  terra  = _terra();
    LampyridumCaelum caelum = _caelum(20.0f);
                 i32 k;

    per (k = ZEPHYRUM; k < CC; k++)
    {
        (vacuum)lampyrides_locare(l, m, &caelum, s, tempus, &terra,
            NIHIL, ZEPHYRUM);
        si (l->quaesitae == ZEPHYRUM)
        {
            frange;
        }
    }
}

interior vacuum
_sectio_caelum (
    CredoContextus* c)
{
    LampyridumCaelum caelum;
                 s32 genus;

    (vacuum)c;
    CREDO_GRADUS ("interdiu, mane, frigore, imbre, vento nullae");
    per (genus = ZEPHYRUM; genus < (s32)LAMPYRIDUM_GENERA; genus++)
    {
        caelum = _caelum(12.0f);
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.hora = 17.9f;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.hora = 5.0f;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.hora = 20.6f;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) > 0.8f);
        caelum.pluvia = 0.45f;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.pluvia  = 0.0f;
        caelum.ventus  = 2.6f;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.ventus       = 1.0f;
        caelum.tempus_anni  = II;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.tempus_anni  = III;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) == 0.0f);
        caelum.tempus_anni  = ZEPHYRUM;
        CREDO_VERUM (lampyrides_vis(&caelum, genus) > 0.1f);
        CREDO_VERUM (lampyrides_vis(&caelum, genus) < 0.7f);
    }
    CREDO_VERUM (lampyrides_vis(&caelum, (s32)LAMPYRIDUM_GENERA) == 0.0f);

    CREDO_GRADUS ("vespere crescunt, nocte rarescunt, trans mediam");
    caelum = _caelum(18.5f);
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_PRATENSIS) > 0.0f);
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_PRATENSIS) < 0.5f);
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_SILVESTRIS) == 0.0f);
    caelum.hora = 23.5f;
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_PRATENSIS) < 0.15f);
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_SILVESTRIS) > 0.6f);
    caelum.hora = 1.0f;
    CREDO_VERUM (lampyrides_vis(&caelum, LAMPYRIS_SILVESTRIS) > 0.05f);
}

interior vacuum
_sectio_loci (
    CredoContextus* c)
{
             Lampyrides  l;
             Lampyrides  altera;
        LampyridumMores  m       = lampyrides_mores_ordinarii();
        LampyridumTerra  terra   = _terra();
       LampyridumCaelum  caelum  = _caelum(20.0f);
    LampyridumSpectator  s       = _spectator(0.0f, 0.0f);
        StatuaScintilla* a       = (StatuaScintilla*)piscina_allocare(
            c->piscina, (memoriae_index)CAPACITAS
                * magnitudo(StatuaScintilla));
        StatuaScintilla* b       = (StatuaScintilla*)piscina_allocare(
            c->piscina, (memoriae_index)CAPACITAS
                * magnitudo(StatuaScintilla));
                    i32  n;
                    i32  k;
                    i32  j;
                    s32  mali        = ZEPHYRUM;
                    s32  prati       = ZEPHYRUM;
                    s32  paludis     = ZEPHYRUM;
                    i32  summa       = ZEPHYRUM;

    CREDO_GRADUS ("structura vacua et memoria nulla: nullae");
    memset(&l, ZEPHYRUM, magnitudo(l));
    CREDO_AEQUALIS_I32 (lampyrides_locare(&l, &m, &caelum, &s, 1.0,
        &terra, a, CAPACITAS), ZEPHYRUM);
    CREDO_FALSUM (lampyrides_initiare(&l, NIHIL));
    CREDO_NECESSE (lampyrides_initiare(&l, c->piscina));

    CREDO_GRADUS ("interdiu nulla cella quaeritur; postea paulatim");
    caelum.hora = 12.0f;
    (vacuum)lampyrides_locare(&l, &m, &caelum, &s, 1.0, &terra, a,
        CAPACITAS);
    CREDO_AEQUALIS_I32 (l.quaesitae, ZEPHYRUM);
    caelum.hora = 20.0f;
    (vacuum)lampyrides_locare(&l, &m, &caelum, &s, 1.0, &terra, a,
        CAPACITAS);
    CREDO_AEQUALIS_I32 (l.quaesitae, LAMPYRIDES_QUAESTIONES);

    CREDO_GRADUS ("lucentes prope solum suum et intra finem");
    _implere(&l, &m, &s, 1.0);
    CREDO_AEQUALIS_I32 (l.quaesitae, ZEPHYRUM);
    per (j = ZEPHYRUM; j < XL; j++)
    {
        n = lampyrides_locare(&l, &m, &caelum, &s, 100.0 + 0.4 * (f64)j,
            &terra, a, CAPACITAS);
        summa += n;
        per (k = ZEPHYRUM; k < n; k++)
        {
            f32 supra = a[k].y - _altitudo(NIHIL, a[k].x, a[k].z);

            mali += supra < 0.0f || supra > 3.5f
                || a[k].x * a[k].x + a[k].z * a[k].z > 97.0f * 97.0f
                || !(a[k].lux[I] > 0.0f) || !(a[k].radius > 0.0f)
                || a[k].ambitus < 0.0f ? I : ZEPHYRUM;
            /* flavae in palude, virides in prato */
            si (a[k].x < -10.0f)
            {
                prati += a[k].lux[I] > a[k].lux[ZEPHYRUM] ? I : -M;
            }
            si (a[k].x > 10.0f)
            {
                paludis += a[k].lux[ZEPHYRUM] > a[k].lux[I] ? I : -M;
            }
        }
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_MAIOR_S32 (prati, C);
    CREDO_MAIOR_S32 (paludis, C);
    /* pars minor eodem tempore lucet */
    CREDO_MINOR_I32 (summa / XL, l.adsunt / III);

    CREDO_GRADUS ("alia via eodem perveniens eandem picturam videt");
    CREDO_NECESSE (lampyrides_initiare(&altera, c->piscina));
    s = _spectator(200.0f, -90.0f);
    _implere(&altera, &m, &s, 3.0);
    s = _spectator(-30.0f, 12.0f);
    _implere(&altera, &m, &s, 5.0);
    _implere(&l, &m, &s, 7.0);
    n = lampyrides_locare(&l, &m, &caelum, &s, 321.5, &terra, a,
        CAPACITAS);
    CREDO_MAIOR_I32 (n, X);
    CREDO_AEQUALIS_I32 (lampyrides_locare(&altera, &m, &caelum, &s,
        321.5, &terra, b, CAPACITAS), n);
    mali = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        mali += a[k].x != b[k].x || a[k].y != b[k].y || a[k].z != b[k].z
            || a[k].lux[I] != b[k].lux[I] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);

    CREDO_GRADUS ("capacitas et copia servantur");
    CREDO_AEQUALIS_I32 (lampyrides_locare(&l, &m, &caelum, &s, 321.5,
        &terra, a, V), V);
    m.copia = 0.0f;
    CREDO_AEQUALIS_I32 (lampyrides_locare(&l, &m, &caelum, &s, 321.5,
        &terra, a, CAPACITAS), ZEPHYRUM);
}

/* maximum lucentium per periodum, divisum per medium */
interior f32
_acumen (
                      Lampyrides* l,
        constans LampyridumMores* m,
    constans LampyridumSpectator* s,
                             f64  initium,
                 StatuaScintilla* a)
{
     LampyridumTerra terra   = _terra();
    LampyridumCaelum caelum  = _caelum(20.0f);
                 i32 summum  = ZEPHYRUM;
                 i32 summa   = ZEPHYRUM;
                 i32 k;

    per (k = ZEPHYRUM; k < LVIII; k++)
    {
        i32 n = lampyrides_locare(l, m, &caelum, s,
            initium + 0.1 * (f64)k, &terra, a, CAPACITAS);

        summa   += n;
        summum  = n > summum ? n : summum;
    }
    redde (f32)summum * 58.0f / ((f32)summa + 1.0f);
}

interior vacuum
_sectio_concentus (
    CredoContextus* c)
{
             Lampyrides  l;
        LampyridumMores  m  = lampyrides_mores_ordinarii();
    LampyridumSpectator  s  = _spectator(-140.0f, 0.0f);
        StatuaScintilla* a  = (StatuaScintilla*)piscina_allocare(
            c->piscina, (memoriae_index)CAPACITAS
                * magnitudo(StatuaScintilla));
                    f64  t;
                    i32  k;
                    i32  plena  = ZEPHYRUM;

    CREDO_NECESSE (lampyrides_initiare(&l, c->piscina));
    m.concentus = 0.0f;
    CREDO_VERUM (lampyrides_concentus(&m, 3.0f, 4.0f, 500.0) == 0.0f);

    CREDO_GRADUS ("sine concentu aequaliter lucent");
    _implere(&l, &m, &s, 1.0);
    CREDO_VERUM (_acumen(&l, &m, &s, 400.0, a) < 1.6f);

    CREDO_GRADUS ("cum concentu simul: pratum totum, deinde tenebrae");
    m.concentus  = 1.0f;
    m.procul     = 30.0f;
    s            = _spectator(-120.0f, 24.0f);
    _implere(&l, &m, &s, 1.0);
    /* tempus quo pratum hoc plene concinit */
    t = 0.0;
    dum (lampyrides_concentus(&m, -120.0f, 24.0f, t) < 1.0f
        || lampyrides_concentus(&m, -120.0f, 24.0f, t + 6.0) < 1.0f)
    {
        t += 1.0;
        CREDO_NECESSE (t < 200.0);
    }
    CREDO_VERUM (_acumen(&l, &m, &s, t, a) > 2.5f);

    CREDO_GRADUS ("concentus rarus est et lenis");
    m = lampyrides_mores_ordinarii();
    per (k = ZEPHYRUM; k < CD; k++)
    {
        t = 3.0 + 80.0 * (f64)k;
        plena += lampyrides_concentus(&m, 5.0f, 5.0f, t) > 0.0f
            || lampyrides_concentus(&m, 5.0f, 5.0f, t + 40.0) > 0.0f
                ? I : ZEPHYRUM;
    }
    CREDO_MAIOR_I32 (plena, L);
    CREDO_MINOR_I32 (plena, CCC);
}

interior vacuum
_sectio_fuga (
    CredoContextus* c)
{
             Lampyrides  l;
        LampyridumMores  m       = lampyrides_mores_ordinarii();
        LampyridumTerra  terra   = _terra();
       LampyridumCaelum  caelum  = _caelum(20.0f);
    LampyridumSpectator  s       = _spectator(-60.0f, 0.0f);
        StatuaScintilla* a       = (StatuaScintilla*)piscina_allocare(
            c->piscina, (memoriae_index)CAPACITAS
                * magnitudo(StatuaScintilla));
                    i32  k;
                    i32  j;
                    s32  prope   = ZEPHYRUM;
                    s32  sine    = ZEPHYRUM;

    CREDO_GRADUS ("spectatore veniente recedunt aut exstinguuntur");
    CREDO_NECESSE (lampyrides_initiare(&l, c->piscina));
    _implere(&l, &m, &s, 1.0);
    per (j = ZEPHYRUM; j < CCC; j++)
    {
        i32 n;

        m.fuga = 3.2f;
        n = lampyrides_locare(&l, &m, &caelum, &s, 10.0 + 0.3 * (f64)j,
            &terra, a, CAPACITAS);
        per (k = ZEPHYRUM; k < n; k++)
        {
            f32 d_x = a[k].x - s.x;

            prope += d_x * d_x + a[k].z * a[k].z < 1.0f ? I : ZEPHYRUM;
        }
        m.fuga = 0.0f;
        n = lampyrides_locare(&l, &m, &caelum, &s, 10.0 + 0.3 * (f64)j,
            &terra, a, CAPACITAS);
        per (k = ZEPHYRUM; k < n; k++)
        {
            f32 d_x = a[k].x - s.x;

            sine += d_x * d_x + a[k].z * a[k].z < 1.0f ? I : ZEPHYRUM;
        }
    }
    CREDO_AEQUALIS_S32 (prope, ZEPHYRUM);
    CREDO_MAIOR_S32 (sine, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "caelum", _sectio_caelum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "concentus", _sectio_concentus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fuga", _sectio_fuga, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lampyrides", SECTIONES);
}
