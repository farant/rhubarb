/* probatio_ambulator.c - mundus moderamine ductus, sine fenestra
 *
 * Volumen temporarium: locus verus (planum.glb), personae II, casa
 * (prospectus II) et ostium iuxta initium; horologium fictum, notitiae
 * moderaminis fictae. Latus ipsum probatio_mundus_latus probat: hic
 * solum quid bullae et baculus ei dicant. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "internamentum.h"
#include "insula.h"
#include "filum.h"
#include "thema.h"
#include "volumen.h"
#include "eventus.h"
#include "statuae_repositorium.h"
#include "mundus_latus.h"
#include "mundus_ostia.h"
#include "scaena.h"
#include "scaena_repositorium.h"
#include "scaena_latus.h"
#include "moderamen.h"
#include "ambulator.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATITUDO 960
#define ALTITUDO 540
#define PLENUM   32767
#define QUADRUM  XVI

#define VIA_LAPIDIS "probationes/fixa/statuae/lapis.glb"
#define VIA_FUNGI   "probationes/fixa/statuae/fungus.glb"
#define VIA_PLANI   "probationes/fixa/statuae/planum.glb"
#define VIA_CASAE   "apps/scaena/loci/casa.scaena.stml"

#define BITUS(k)  ((i32)I << (k))

nomen structura {
      Volumen* volumen;
    Ambulator  a;
          s64  hora;
} Orbis;

interior s64
_nunc (
    vacuum* ctx)
{
    redde ((Orbis*)ctx)->hora;
}

interior chorda
_ch (
        CredoContextus* c,
    constans character* textus)
{
    redde chorda_ex_literis(textus, c->piscina);
}

interior chorda
_fons_plagularum (
    constans character* directorium,
                chorda  titulus,
               Piscina* piscina)
{
    character via[CXXVIII];

    (vacuum)sprintf(via, "%s/%.*s.stml", directorium,
        (integer)titulus.mensura, (constans character*)titulus.datum);
    redde filum_legere_totum(via, piscina);
}

interior chorda
_fons_picturarum (
     chorda  titulus,
     vacuum* contextus,
    Piscina* piscina)
{
    (vacuum)contextus;
    redde _fons_plagularum("apps/scaena/loci", titulus, piscina);
}

interior chorda
_fons_partium (
     chorda  titulus,
     vacuum* contextus,
    Piscina* piscina)
{
    (vacuum)contextus;
    redde _fons_plagularum("graphis/res", titulus, piscina);
}

interior b32
_casam_addere (
    CredoContextus* c,
           Volumen* v)
{
    ScaenaFructus f = scaena_struere(filum_legere_totum(VIA_CASAE,
        c->piscina), _fons_picturarum, _fons_partium, NIHIL,
        c->piscina);
              i32 k;

    per (k = ZEPHYRUM; f.successus && k < f.numerus; k++)
    {
        si (!scaena_addere(v, f.prospectus[k].titulus,
            scaena_scribere(&f.prospectus[k], c->piscina)))
        {
            redde FALSUM;
        }
    }
    redde f.successus;
}

interior b32
_pulsus (
    Orbis* w)
{
    w->hora += QUADRUM;
    redde ambulator_pulsare(&w->a);
}

interior vacuum
_pulsus_multi (
    Orbis* w,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)_pulsus(w);
    }
}

interior vacuum
_notitiam (
                    Orbis* w,
    ModeramenNotitiaGenus  genus,
                      i32  bullae,
                      s16  x,
                      s16  y)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = genus;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    n.lectio.sinister_y  = y;
    ambulator_notitiam_accipere(&w->a, &n);
}

interior vacuum
_baculum (
    Orbis* w,
      s16  x,
      s16  y)
{
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, x, y);
    (vacuum)_pulsus(w);
}

/* bullam premere et solvere, pulsu nullo interposito */
interior vacuum
_bullam (
    Orbis* w,
      i32  bulla)
{
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, BITUS(bulla), ZEPHYRUM,
        ZEPHYRUM);
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
}

interior b32
_clavem (
           Orbis* w,
        clavis_t  clavis,
    EventusCodex  codex)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.clavis  = clavis;
    e.datum.clavis.codex   = codex;
    redde ambulator_eventum_accipere(&w->a, &e);
}

interior b32
_campus (
                 Orbis* w,
    constans character* titulus,
    constans character* valor)
{
    chorda* a = insula_ramus_attributum(&w->a.latus.ramus, titulus);

    redde valor ? (a && chorda_aequalis_literis(*a, valor)) : !a;
}

interior Orbis*
_orbem (
        CredoContextus* c,
    constans character* praefixum)
{
                  Orbis* w;
       MundusLatusPorta  porta;

    thema_initiare();
    w = (Orbis*)piscina_allocare(c->piscina, magnitudo(Orbis));
    memset(w, ZEPHYRUM, magnitudo(Orbis));
    w->hora     = 100000;
    w->volumen  = volumen_temporarium(c->piscina, praefixum);
    si (   !w->volumen
        || !statuae_addere_generis(w->volumen, _ch(c, "clearing"),
               filum_legere_totum(VIA_PLANI, c->piscina),
               STATUAE_GENUS_LOCUS)
        || !statuae_addere(w->volumen, _ch(c, "lapis"),
               filum_legere_totum(VIA_LAPIDIS, c->piscina))
        || !statuae_addere(w->volumen, _ch(c, "mushroom man"),
               filum_legere_totum(VIA_FUNGI, c->piscina))
        || !_casam_addere(c, w->volumen))
    {
        redde NIHIL;
    }
    porta.nunc  = _nunc;
    porta.ctx   = w;
    si (!ambulator_aedificare(&w->a, c->piscina,
        internamentum_creare(c->piscina), w->volumen, &porta, LATITUDO,
        ALTITUDO))
    {
        redde NIHIL;
    }
    (vacuum)_pulsus(w);
    _notitiam(w, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    redde w->a.latus.lusor.positum ? w : NIHIL;
}

interior vacuum
_finire (
    Orbis* w)
{
    ambulator_dimittere(&w->a);
    volumen_claudere(w->volumen);
}

/* ostium iuxta personam, et inspectio voluminis */
interior vacuum
_ostium_ponere (
        CredoContextus* c,
                 Orbis* w,
    constans character* scaena)
{
    MundusOstium o;

    o.scaena             = _ch(c, scaena);
    o.x_millesimae       = (s32)floor(
        (f64)w->a.latus.lusor.corpus.x * 1000.0);
    o.z_millesimae       = (s32)floor(
        (f64)w->a.latus.lusor.corpus.z * 1000.0);
    o.radius_millesimae  = 1500;
    CREDO_VERUM(mundus_ostia_ponere(w->volumen, _ch(c, "clearing"), &o,
        I));
    w->hora += MUNDUS_LATUS_MORA_INSPECTIONIS;
    (vacuum)_pulsus(w);
}

interior vacuum
_sectio_ambulat (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, "ambulator_ambulat");
      f32  x;
      f32  z;

    CREDO_NECESSE(w != NIHIL);
    CREDO_GRADUS("nihil iussum, nihil mutatum: nihil pingendum");
    CREDO_FALSUM(_pulsus(w));
    CREDO_GRADUS("repingere: pulsus proximus solus pingit");
    ambulator_pingendum_ponere(NIHIL);
    ambulator_pingendum_ponere(&w->a);
    CREDO_VERUM(_pulsus(w));
    CREDO_FALSUM(_pulsus(w));
    CREDO_GRADUS("baculus dextrorsum: +x +z");
    x = w->a.latus.lusor.corpus.x;
    z = w->a.latus.lusor.corpus.z;
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, PLENUM, ZEPHYRUM);
    CREDO_VERUM(_pulsus(w));
    _pulsus_multi(w, XX);
    CREDO_VERUM(w->a.latus.lusor.corpus.x > x + 0.5f);
    CREDO_VERUM(w->a.latus.lusor.corpus.z > z + 0.5f);
    CREDO_VERUM(w->a.per_moderamen);
    CREDO_GRADUS("crux sursum: +x -z");
    x = w->a.latus.lusor.corpus.x;
    z = w->a.latus.lusor.corpus.z;
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_CRUX_SURSUM), ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, XX);
    CREDO_VERUM(w->a.latus.lusor.corpus.x > x + 0.5f);
    CREDO_VERUM(w->a.latus.lusor.corpus.z < z - 0.5f);
    CREDO_GRADUS("solutus sistit; seiunctum in cursu quoque");
    _baculum(w, ZEPHYRUM, ZEPHYRUM);
    CREDO_FALSUM(w->a.latus.lusor.corpus.movetur);
    _baculum(w, -PLENUM, ZEPHYRUM);
    CREDO_VERUM(w->a.latus.lusor.corpus.movetur);
    _notitiam(w, MODERAMEN_NOTITIA_SEIUNCTA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    _pulsus_multi(w, II);
    CREDO_FALSUM(w->a.latus.lusor.corpus.movetur);
    _finire(w);
}

interior vacuum
_sectio_cursus_saltus (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, "ambulator_cursus_saltus");
      f32  x;
      f32  z;
      f32  y;

    CREDO_NECESSE(w != NIHIL);
    (vacuum)_pulsus(w);
    CREDO_GRADUS("trahens dexter tentus: cursus, sine baculo quoque");
    x = w->a.latus.lusor.corpus.x;
    z = w->a.latus.lusor.corpus.z;
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_TRAHENS_DEXTER), ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, V);
    CREDO_VERUM(w->a.latus.lusor.corpus.currere_vult);
    CREDO_VERUM(w->a.latus.lusor.corpus.x != x
        || w->a.latus.lusor.corpus.z != z);
    CREDO_GRADUS("trahens sinister non currit; solutus desinit");
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_TRAHENS_SINISTER), ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, II);
    CREDO_FALSUM(w->a.latus.lusor.corpus.currere_vult);
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    _pulsus_multi(w, XL);
    CREDO_GRADUS("A foris salit; tenta saltum plenum dat");
    y = w->a.latus.lusor.corpus.y;
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_INFERA), ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, III);
    CREDO_VERUM(w->a.latus.lusor.corpus.in_aere);
    CREDO_VERUM(w->a.latus.lusor.corpus.y > y + 0.2f);
    CREDO_FALSUM(w->a.latus.lusor.corpus.saltum_dimisit);
    CREDO_GRADUS("B foris icit: ictus unus ex copia");
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_DEXTRA), ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, II);
    CREDO_VERUM(w->a.latus.lusor.corpus.ictus_copia < 4.5f);
    CREDO_GRADUS("A soluta: saltus brevis");
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
    _pulsus_multi(w, II);
    CREDO_VERUM(w->a.latus.lusor.corpus.saltum_dimisit);
    CREDO_FALSUM(mundus_latus_intus(&w->a.latus));
    _finire(w);
}

interior vacuum
_sectio_bullae (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, "ambulator_bullae");

    CREDO_NECESSE(w != NIHIL);
    CREDO_GRADUS("umeri personam non iam mutant; Y humum non iam");
    _bullam(w, MODERAMEN_BULLA_UMERUS_DEXTER);
    CREDO_VERUM(_campus(w, "persona", NIHIL));
    _bullam(w, MODERAMEN_BULLA_UMERUS_SINISTER);
    CREDO_VERUM(_campus(w, "persona", NIHIL));
    CREDO_GRADUS("persona nominata ponitur; ignota priorem relinquit");
    CREDO_VERUM(mundus_latus_personam_ponere(&w->a.latus, "lapis"));
    CREDO_VERUM(_campus(w, "persona", "lapis"));
    CREDO_FALSUM(mundus_latus_personam_ponere(&w->a.latus, "nemo"));
    CREDO_VERUM(_campus(w, "persona", "lapis"));
    CREDO_VERUM(mundus_latus_personam_ponere(&w->a.latus,
        "mushroom man"));
    CREDO_VERUM(_campus(w, "persona", "mushroom man"));
    /* Y tormentum petit: visu fixo nihil */
    _bullam(w, MODERAMEN_BULLA_SUPERA);
    CREDO_VERUM(_campus(w, "humus", NIHIL));
    CREDO_FALSUM(mundus_latus_tormentum_dirigit(&w->a.latus));
    CREDO_GRADUS("oculo libero Y tormentum incipit, Y aut B desinit");
    _bullam(w, MODERAMEN_BULLA_SINISTRA);
    CREDO_VERUM(mundus_latus_visus_liber(&w->a.latus));
    _bullam(w, MODERAMEN_BULLA_SUPERA);
    CREDO_VERUM(mundus_latus_tormentum_dirigit(&w->a.latus));
    _bullam(w, MODERAMEN_BULLA_SUPERA);
    CREDO_FALSUM(mundus_latus_tormentum_dirigit(&w->a.latus));
    _bullam(w, MODERAMEN_BULLA_SUPERA);
    CREDO_VERUM(mundus_latus_tormentum_dirigit(&w->a.latus));
    _bullam(w, MODERAMEN_BULLA_DEXTRA);
    CREDO_FALSUM(mundus_latus_tormentum_dirigit(&w->a.latus));
    CREDO_FALSUM(w->a.latus.lusor.corpus.icere_vult);
    _bullam(w, MODERAMEN_BULLA_SINISTRA);
    CREDO_FALSUM(mundus_latus_visus_liber(&w->a.latus));
    CREDO_GRADUS("A sine ostio nihil; B numquam");
    _bullam(w, MODERAMEN_BULLA_INFERA);
    _bullam(w, MODERAMEN_BULLA_DEXTRA);
    CREDO_FALSUM(mundus_latus_intus(&w->a.latus));
    CREDO_GRADUS("Menu et Esc exeunt; littera non consumitur");
    CREDO_FALSUM(w->a.exeundum);
    CREDO_FALSUM(_clavem(w, 'w', EVENTUS_CODEX_LITTERAE + XXII));
    CREDO_FALSUM(w->a.exeundum);
    _bullam(w, MODERAMEN_BULLA_INITIUM);
    CREDO_VERUM(w->a.exeundum);
    w->a.exeundum = FALSUM;
    CREDO_VERUM(_clavem(w, CLAVIS_EFFUGIUM, EVENTUS_CODEX_EFFUGIUM));
    CREDO_VERUM(w->a.exeundum);
    _finire(w);
}

/* baculus dexter (x, y), sinister (sx, sy) */
interior vacuum
_baculos (
    Orbis* w,
      s16  sx,
      s16  sy,
      s16  x,
      s16  y)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.sinister_x  = sx;
    n.lectio.sinister_y  = sy;
    n.lectio.dexter_x    = x;
    n.lectio.dexter_y    = y;
    ambulator_notitiam_accipere(&w->a, &n);
}

interior vacuum
_sectio_visus (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, "ambulator_visus");
      f32  gyrus;
      f32  inclinatio;
      f32  x;
      f32  z;

    CREDO_NECESSE(w != NIHIL);
    gyrus = w->a.latus.lusor.oculi_gyrus;
    CREDO_GRADUS("visu fixo baculus dexter oculum non vertit");
    _baculos(w, ZEPHYRUM, ZEPHYRUM, PLENUM, ZEPHYRUM);
    _pulsus_multi(w, V);
    CREDO_F32_PROXIMUS(w->a.latus.lusor.oculi_gyrus, gyrus, 0.0001f);
    CREDO_VERUM(w->a.per_moderamen);
    _baculos(w, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    CREDO_GRADUS("X: oculus liber; X iterum: fixus");
    _bullam(w, MODERAMEN_BULLA_SINISTRA);
    CREDO_VERUM(_campus(w, "visus", "oculus"));
    CREDO_VERUM(mundus_latus_visus_liber(&w->a.latus));
    _bullam(w, MODERAMEN_BULLA_SINISTRA);
    CREDO_VERUM(_campus(w, "visus", NIHIL));
    /* persona murum tenet: B prosilit, visus non mutatur; X ibi
     * quoque visum solum mutat (non prosilit) */
    w->a.latus.lusor.corpus.scandit = VERUM;
    _bullam(w, MODERAMEN_BULLA_DEXTRA);
    CREDO_VERUM(w->a.latus.lusor.corpus.prosilire_vult);
    CREDO_VERUM(_campus(w, "visus", NIHIL));
    CREDO_FALSUM(mundus_latus_visus_liber(&w->a.latus));
    w->a.latus.lusor.corpus.prosilire_vult  = FALSUM;
    _bullam(w, MODERAMEN_BULLA_SINISTRA);
    CREDO_FALSUM(w->a.latus.lusor.corpus.prosilire_vult);
    CREDO_VERUM(mundus_latus_visus_liber(&w->a.latus));
    w->a.latus.lusor.corpus.scandit         = FALSUM;
    CREDO_VERUM(_pulsus(w));
    CREDO_GRADUS("baculus dexter dextrorsum: gyrus crescit, quadrum "
        "mutatur; solutus sistit");
    inclinatio = w->a.latus.lusor.oculi_inclinatio;
    _baculos(w, ZEPHYRUM, ZEPHYRUM, PLENUM, ZEPHYRUM);
    CREDO_VERUM(_pulsus(w));
    _pulsus_multi(w, IX);
    CREDO_VERUM(w->a.latus.lusor.oculi_gyrus > gyrus + 5.0f);
    CREDO_F32_PROXIMUS(w->a.latus.lusor.oculi_inclinatio, inclinatio,
        0.0001f);
    _baculos(w, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    (vacuum)_pulsus(w);
    gyrus = w->a.latus.lusor.oculi_gyrus;
    _pulsus_multi(w, V);
    CREDO_F32_PROXIMUS(w->a.latus.lusor.oculi_gyrus, gyrus, 0.0001f);
    CREDO_FALSUM(_pulsus(w));
    CREDO_GRADUS("baculus dexter sursum: oculus sursum spectat");
    _baculos(w, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, PLENUM);
    _pulsus_multi(w, V);
    CREDO_VERUM(w->a.latus.lusor.oculi_inclinatio < inclinatio - 1.0f);
    CREDO_F32_PROXIMUS(w->a.latus.lusor.oculi_gyrus, gyrus, 0.0001f);
    CREDO_GRADUS("baculus sinister sursum ab oculo abit (gyrus 90: +x)");
    _baculos(w, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    (vacuum)_pulsus(w);
    w->a.latus.lusor.oculi_gyrus  = 90.0f;
    x                             = w->a.latus.lusor.corpus.x;
    z                             = w->a.latus.lusor.corpus.z;
    _baculos(w, ZEPHYRUM, PLENUM, ZEPHYRUM, ZEPHYRUM);
    _pulsus_multi(w, XX);
    CREDO_VERUM(w->a.latus.lusor.corpus.x > x + 0.5f);
    CREDO_F32_PROXIMUS(w->a.latus.lusor.corpus.z, z, 0.05f);
    CREDO_GRADUS("ambo simul: ambulat et vertit");
    gyrus  = w->a.latus.lusor.oculi_gyrus;
    x      = w->a.latus.lusor.corpus.x;
    _baculos(w, ZEPHYRUM, PLENUM, -PLENUM, ZEPHYRUM);
    _pulsus_multi(w, X);
    CREDO_VERUM(w->a.latus.lusor.oculi_gyrus < gyrus - 5.0f);
    CREDO_VERUM(w->a.latus.lusor.corpus.x > x + 0.2f);
    CREDO_VERUM(w->a.latus.lusor.corpus.z < z - 0.05f);
    _finire(w);
}

interior vacuum
_sectio_scaena (
    CredoContextus* c)
{
                  Orbis* w = _orbem(c, "ambulator_scaena");
    ScaenaLatusMontatio* s;
                    i32  prior;
                    i32  k;

    CREDO_NECESSE(w != NIHIL);
    s = &w->a.latus.scaena;
    CREDO_GRADUS("signum manum ultimam sequitur");
    _ostium_ponere(c, w, "hut-door");
    CREDO_AEQUALIS_S32(w->a.latus.ostium_propinquum, ZEPHYRUM);
    CREDO_AEQUALIS_S32(strcmp(w->a.latus.signum, "[E]"), ZEPHYRUM);
    _bullam(w, MODERAMEN_BULLA_SUPERA);
    CREDO_AEQUALIS_S32(strcmp(w->a.latus.signum, "[A]"), ZEPHYRUM);
    (vacuum)_clavem(w, 'x', EVENTUS_CODEX_LITTERAE + XXIII);
    CREDO_AEQUALIS_S32(strcmp(w->a.latus.signum, "[E]"), ZEPHYRUM);
    CREDO_VERUM(_pulsus(w));   /* signum pingendum */

    CREDO_GRADUS("A intrat; baculus iam inclinatus nihil eligit");
    _baculum(w, ZEPHYRUM, PLENUM);
    _notitiam(w, MODERAMEN_NOTITIA_MUTATA,
        BITUS(MODERAMEN_BULLA_INFERA), ZEPHYRUM, PLENUM);
    CREDO_NECESSE(mundus_latus_intus(&w->a.latus));
    _pulsus_multi(w, III);
    CREDO_NECESSE(scaena_latus_valet(s));
    CREDO_AEQUALIS_I32(s->super, ZEPHYRUM);

    CREDO_GRADUS("deorsum proxima, semel per inclinationem");
    _baculum(w, ZEPHYRUM, ZEPHYRUM);
    _baculum(w, ZEPHYRUM, -PLENUM);
    CREDO_AEQUALIS_I32(s->super, I);
    _pulsus_multi(w, V);
    CREDO_AEQUALIS_I32(s->super, I);
    _baculum(w, ZEPHYRUM, ZEPHYRUM);
    _baculum(w, PLENUM, ZEPHYRUM);
    CREDO_AEQUALIS_I32(s->super, II);
    _baculum(w, ZEPHYRUM, PLENUM);   /* directe in contrarium */
    CREDO_AEQUALIS_I32(s->super, I);
    _baculum(w, ZEPHYRUM, ZEPHYRUM);

    CREDO_GRADUS("res 'door' eligitur, A eam tangit: foras");
    prior = s->prospectus.rerum;
    per (k = ZEPHYRUM; k < prior && !chorda_aequalis_literis(
        s->prospectus.res[s->super - I].titulus, "door"); k++)
    {
        _baculum(w, ZEPHYRUM, -PLENUM);
        _baculum(w, ZEPHYRUM, ZEPHYRUM);
    }
    _bullam(w, MODERAMEN_BULLA_INFERA);
    CREDO_FALSUM(mundus_latus_intus(&w->a.latus));
    _pulsus_multi(w, II);
    CREDO_FALSUM(w->a.latus.lusor.corpus.movetur);

    CREDO_GRADUS("scaena absens: monitum, A relinquit");
    _ostium_ponere(c, w, "nusquam");
    _bullam(w, MODERAMEN_BULLA_INFERA);
    CREDO_NECESSE(mundus_latus_intus(&w->a.latus));
    (vacuum)_pulsus(w);
    CREDO_AEQUALIS_S32(strcmp(s->monitum, "A: go back"), ZEPHYRUM);
    _bullam(w, MODERAMEN_BULLA_INFERA);
    CREDO_FALSUM(mundus_latus_intus(&w->a.latus));
    _finire(w);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ambulat", _sectio_ambulat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus_saltus", _sectio_cursus_saltus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "bullae", _sectio_bullae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "visus", _sectio_visus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scaena", _sectio_scaena, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator", SECTIONES);
}
