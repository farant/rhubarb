/* probatio_moderamen_fons_xinput.c - pars pura fontis Windows
 * (moderamen_fons_xinput.h)
 *
 * lectio: bullae, axes, trahentes. differre: conexio, mutatio,
 * quies, seiunctio, loci separati. recusat. via: per
 * moderamen_accipere in anulum, duo loci, unus cadit et redit.
 */
#include "latina.h"
#include "piscina.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "moderamen_introitus.h"
#include "moderamen_fons_xinput.h"
#include "credo.h"
#include <string.h>

interior ModeramenXinputStatus
_status (
    i32 bullae)
{
    ModeramenXinputStatus s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.bullae = bullae;
    redde s;
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
    /* bit XInput k -> bulla nostra; -1 = bit vacuum */
    hic_manens constans s32 EXSPECTATA[XVI] = {
        MODERAMEN_BULLA_CRUX_SURSUM, MODERAMEN_BULLA_CRUX_DEORSUM,
        MODERAMEN_BULLA_CRUX_SINISTRA, MODERAMEN_BULLA_CRUX_DEXTRA,
        MODERAMEN_BULLA_INITIUM, MODERAMEN_BULLA_SELECTIO,
        MODERAMEN_BULLA_BACULUS_SINISTER,
        MODERAMEN_BULLA_BACULUS_DEXTER,
        MODERAMEN_BULLA_UMERUS_SINISTER,
        MODERAMEN_BULLA_UMERUS_DEXTER, MODERAMEN_BULLA_DOMUS, -1,
        MODERAMEN_BULLA_INFERA, MODERAMEN_BULLA_DEXTRA,
        MODERAMEN_BULLA_SINISTRA, MODERAMEN_BULLA_SUPERA
    };
    ModeramenXinputStatus s;
          ModeramenLectio l;
                      i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        s = _status((i32)I << k);
        l = moderamen_xinput_lectio(&s);
        si (EXSPECTATA[k] < ZEPHYRUM)
        {
            CREDO_AEQUALIS_I32 (l.bullae, ZEPHYRUM);
        } alioquin
        {
            CREDO_AEQUALIS_I32 (l.bullae,
                (i32)I << EXSPECTATA[k]);
        }
    }
    /* omnes simul: quindecim bullae, trahentes non */
    s = _status(0xFFFF);
    l = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_I32 (l.bullae, 0x1FF3F);
    /* bits ultra sedecim neglecti */
    s = _status(0x10000);
    l = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_I32 (l.bullae, ZEPHYRUM);
    /* axes iidem, quisque in campum suum; -32768 coactum */
    s             = _status(ZEPHYRUM);
    s.sinister_x  = (s16)-32768;
    s.sinister_y  = (s16)32767;
    s.dexter_x    = (s16)-32767;
    s.dexter_y    = (s16)-32766;
    l             = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_S32 ((s32)l.sinister_x, -32767);
    CREDO_AEQUALIS_S32 ((s32)l.sinister_y, 32767);
    CREDO_AEQUALIS_S32 ((s32)l.dexter_x, -32767);
    CREDO_AEQUALIS_S32 ((s32)l.dexter_y, -32766);
    s             = _status(ZEPHYRUM);
    s.sinister_y  = (s16)-32768;
    s.dexter_x    = (s16)-32768;
    s.dexter_y    = (s16)-32768;
    l             = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_S32 ((s32)l.sinister_x, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)l.sinister_y, -32767);
    CREDO_AEQUALIS_S32 ((s32)l.dexter_x, -32767);
    CREDO_AEQUALIS_S32 ((s32)l.dexter_y, -32767);
    /* trahentes: valor transit; bulla ad limen LXIV */
    s                   = _status(ZEPHYRUM);
    s.trahens_sinister  = (i8)LXIII;
    s.trahens_dexter    = (i8)LXIV;
    l                   = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_I32 ((i32)l.trahens_sinister, LXIII);
    CREDO_AEQUALIS_I32 ((i32)l.trahens_dexter, LXIV);
    CREDO_AEQUALIS_I32 (l.bullae,
        (i32)I << MODERAMEN_BULLA_TRAHENS_DEXTER);
    s.trahens_sinister  = (i8)CCLV;
    s.trahens_dexter    = (i8)ZEPHYRUM;
    l                   = moderamen_xinput_lectio(&s);
    CREDO_AEQUALIS_I32 ((i32)l.trahens_sinister, CCLV);
    CREDO_AEQUALIS_I32 (l.bullae,
        (i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER);
    /* NIHIL: tota nulla */
    l = moderamen_xinput_lectio(NIHIL);
    CREDO_AEQUALIS_I32 (l.bullae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 ((s32)l.sinister_x, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)l.trahens_dexter, ZEPHYRUM);
}

interior vacuum
_sectio_differre (
    CredoContextus* c)
{
    ModeramenXinputMemoria m;
     ModeramenXinputStatus s = _status(0x1000);
           ModeramenCaptum p;

    (vacuum)c;
    memset(&m, ZEPHYRUM, magnitudo(m));
    /* locus vacuus manet vacuus: nihil */
    CREDO_FALSUM (moderamen_xinput_differre(&m, II, FALSUM, NIHIL,
        X, &p));
    /* conexio: CONEXA cum lectione et identitate */
    memset(&p, 0x5A, magnitudo(p));
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, C,
        &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (p.manubrium, II);
    CREDO_VERUM (p.tempus_ms == (s64)C);
    CREDO_AEQUALIS_I32 (p.lectio.bullae, I);
    CREDO_VERUM (p.identitas.familia == MODERAMEN_FAMILIA_XBOX);
    CREDO_AEQUALIS_I32 (p.identitas.tituli_longitudo, VI);
    CREDO_VERUM (memcmp(p.identitas.titulus, "XInput", VI)
        == ZEPHYRUM);
    CREDO_FALSUM (p.identitas.signum_adest);
    CREDO_VERUM (m.conexum[II]);
    CREDO_FALSUM (m.conexum[ZEPHYRUM] || m.conexum[I]
        || m.conexum[III]);
    /* eadem lectio: nihil */
    CREDO_FALSUM (moderamen_xinput_differre(&m, II, VERUM, &s, CX,
        &p));
    /* campus quisque solus mutatus MUTATA dat, deinde quies */
    s.bullae = 0x3000;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, CXX,
        &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_MUTATA);
    CREDO_AEQUALIS_I32 (p.manubrium, II);
    CREDO_VERUM (p.tempus_ms == (s64)CXX);
    CREDO_AEQUALIS_I32 (p.lectio.bullae, III);
    CREDO_AEQUALIS_I32 (p.identitas.tituli_longitudo, ZEPHYRUM);
    s.sinister_x = (s16)V;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    CREDO_AEQUALIS_S32 ((s32)p.lectio.sinister_x, V);
    s.sinister_y = (s16)-V;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    s.dexter_x = (s16)VII;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    s.dexter_y = (s16)-VII;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    s.trahens_sinister = (i8)I;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    s.trahens_dexter = (i8)I;
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_MUTATA);
    CREDO_AEQUALIS_S32 ((s32)p.lectio.dexter_y, -VII);
    CREDO_FALSUM (moderamen_xinput_differre(&m, II, VERUM, &s, I,
        &p));
    /* alter locus memoriam suam habet */
    CREDO_VERUM (moderamen_xinput_differre(&m, ZEPHYRUM, VERUM, &s,
        I, &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (p.manubrium, ZEPHYRUM);
    /* seiunctio: SEIUNCTA, lectio nulla, deinde nihil */
    memset(&p, 0x5A, magnitudo(p));
    CREDO_VERUM (moderamen_xinput_differre(&m, II, FALSUM, NIHIL,
        CC, &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_AEQUALIS_I32 (p.manubrium, II);
    CREDO_VERUM (p.tempus_ms == (s64)CC);
    CREDO_AEQUALIS_I32 (p.lectio.bullae, ZEPHYRUM);
    CREDO_FALSUM (m.conexum[II]);
    CREDO_VERUM (m.conexum[ZEPHYRUM]);
    CREDO_FALSUM (moderamen_xinput_differre(&m, II, FALSUM, NIHIL,
        CC, &p));
    /* rediens cum lectione eadem ac ante: CONEXA, non quies */
    CREDO_VERUM (moderamen_xinput_differre(&m, II, VERUM, &s, CCC,
        &p));
    CREDO_VERUM (p.genus == MODERAMEN_NOTITIA_CONEXA);
}

interior vacuum
_sectio_recusat (
    CredoContextus* c)
{
    ModeramenXinputMemoria m;
     ModeramenXinputStatus s = _status(0x1000);
           ModeramenCaptum p;

    (vacuum)c;
    memset(&m, ZEPHYRUM, magnitudo(m));
    memset(&p, 0x5A, magnitudo(p));
    CREDO_FALSUM (moderamen_xinput_differre(NIHIL, ZEPHYRUM, VERUM,
        &s, I, &p));
    CREDO_FALSUM (moderamen_xinput_differre(&m, ZEPHYRUM, VERUM, &s,
        I, NIHIL));
    CREDO_FALSUM (moderamen_xinput_differre(&m, IV, VERUM, &s, I,
        &p));
    CREDO_FALSUM (moderamen_xinput_differre(&m, ZEPHYRUM, VERUM,
        NIHIL, I, &p));
    /* nihil tactum */
    CREDO_FALSUM (m.conexum[ZEPHYRUM]);
    CREDO_VERUM ((i32)p.genus == 0x5A5A5A5A);
    /* locus ultimus valet */
    CREDO_VERUM (moderamen_xinput_differre(&m, III, VERUM, &s, I,
        &p));
    CREDO_AEQUALIS_I32 (p.manubrium, III);
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
                 Moderamen* m = (Moderamen*)piscina_allocare(
                     c->piscina, magnitudo(Moderamen));
    ModeramenXinputMemoria x;
     ModeramenXinputStatus s = _status(ZEPHYRUM);
           ModeramenCaptum p;
          ModeramenNotitia n;

    moderamen_initiare(m);
    memset(&x, ZEPHYRUM, magnitudo(x));
    /* loci I et III conexi: sedes 0 et 1 */
    CREDO_VERUM (moderamen_xinput_differre(&x, I, VERUM, &s, I, &p));
    CREDO_VERUM (moderamen_accipere(m, &p));
    CREDO_VERUM (moderamen_xinput_differre(&x, III, VERUM, &s, II,
        &p));
    CREDO_VERUM (moderamen_accipere(m, &p));
    /* locus I cadit; III premit; I redit in sedem 0 */
    CREDO_VERUM (moderamen_xinput_differre(&x, I, FALSUM, NIHIL, III,
        &p));
    CREDO_VERUM (moderamen_accipere(m, &p));
    s.bullae = 0x1000;
    CREDO_VERUM (moderamen_xinput_differre(&x, III, VERUM, &s, IV,
        &p));
    CREDO_VERUM (moderamen_accipere(m, &p));
    CREDO_VERUM (moderamen_xinput_differre(&x, I, VERUM, &s, V, &p));
    CREDO_VERUM (moderamen_accipere(m, &p));
    CREDO_AEQUALIS_I32 (moderamen_anulus_numerus(&m->anulus), V);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.genus == MODERAMEN_NOTITIA_CONEXA
        && n.sedes == ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.genus == MODERAMEN_NOTITIA_CONEXA && n.sedes == I);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.genus == MODERAMEN_NOTITIA_SEIUNCTA
        && n.sedes == ZEPHYRUM);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.genus == MODERAMEN_NOTITIA_MUTATA && n.sedes == I
        && n.lectio.bullae == I);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.genus == MODERAMEN_NOTITIA_CONEXA
        && n.sedes == ZEPHYRUM && n.lectio.bullae == I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "differre", _sectio_differre, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_fons_xinput", SECTIONES);
}
