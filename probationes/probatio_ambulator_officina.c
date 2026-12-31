/* probatio_ambulator_officina.c - officina genitorum in ludo: index,
 * tabella, mundus probationis, reditus in terram
 *
 * Fenestra nulla, machina nulla: hospes fictus numerat. Status in
 * plagulam propriam scribitur, ne status lusoris pereat. Electa non
 * servantur (genitores/ in repositorio est): probatio_genitor_electum
 * ea probat. */

#include "latina.h"
#include "ambulator_officina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "internamentum.h"
#include "statuae_repositorium.h"
#include "thema.h"
#include "volumen.h"
#include <string.h>

#define LATITUDO    960
#define ALTITUDO    540
#define VIA_PLANI   "probationes/fixa/statuae/planum.glb"
#define VIA_FUNGI   "probationes/fixa/statuae/fungus.glb"
#define BITUS(k)    ((i32)I << (k))

nomen structura {
              Volumen* volumen;
            Ambulator  a;
    AmbulatorOfficina  o;
                  s64  hora;
                  i32  dimissae;
                  i32  reditus;
                  f32  reditus_x;
                  f32  reditus_z;
} Orbis;

/* index probationis: genitores domus; ante sectionem impletur */
hic_manens Genitores index_domus;

/* via sub area sectionis (credo_area), non in build/ arboris: fabrica
 * scripturam extra aream membri recusat ('scripsit extra vestigium') */
interior constans character*
_status_via (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
                chorda  via;

    si (area == NIHIL)
    {
        area = "build";
    }
    via = chorda_concatenare(chorda_ex_literis(area, c->piscina),
        chorda_ex_literis("/status.txt", c->piscina), c->piscina);
    redde chorda_ut_cstr(via, c->piscina);
}

interior vacuum
_genitores_parare (
    CredoContextus* c)
{
    (vacuum)c;
    genitores_initiare(&index_domus);
    (vacuum)genitores_ordinarios_addere(&index_domus);
}

interior s64
_nunc (
    vacuum* ctx)
{
    redde ((Orbis*)ctx)->hora;
}

interior vacuum
_notare (
                vacuum* ctx,
    constans character* nuntius)
{
    (vacuum)ctx;
    (vacuum)nuntius;
}

interior vacuum
_dimittere (
             vacuum* ctx,
    constans Statua* statua)
{
    (vacuum)statua;
    ((Orbis*)ctx)->dimissae++;
}

interior vacuum
_redire (
    vacuum* ctx,
       f32  x,
       f32  z)
{
    Orbis* w = (Orbis*)ctx;

    w->reditus++;
    w->reditus_x = x;
    w->reditus_z = z;
}

interior Orbis*
_orbem (
        CredoContextus* c,
    constans character* praefixum)
{
                       Orbis* w;
            MundusLatusPorta  porta;
     AmbulatorOfficinaHospes  hospes;

    thema_initiare();
    w = (Orbis*)piscina_allocare(c->piscina, magnitudo(Orbis));
    memset(w, ZEPHYRUM, magnitudo(Orbis));
    w->hora     = 100000;
    w->volumen  = volumen_temporarium(c->piscina, praefixum);
    si (   !w->volumen
        || !statuae_addere_generis(w->volumen,
               chorda_ex_literis("clearing", c->piscina),
               filum_legere_totum(VIA_PLANI, c->piscina),
               STATUAE_GENUS_LOCUS)
        || !statuae_addere(w->volumen,
               chorda_ex_literis("mushroom man", c->piscina),
               filum_legere_totum(VIA_FUNGI, c->piscina)))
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
    (vacuum)ambulator_pulsare(&w->a);
    hospes.contextus  = w;
    hospes.genitores  = &index_domus;
    hospes.nunc       = _nunc;
    hospes.notare     = _notare;
    hospes.dimittere  = _dimittere;
    hospes.redire     = _redire;
    ambulator_officina_initiare(&w->o, c->piscina, &w->a, &hospes);
    w->o.status_via = _status_via(c);
    redde w;
}

interior vacuum
_finire (
    Orbis* w)
{
    ambulator_officina_claudere(&w->o);
    ambulator_dimittere(&w->a);
    volumen_claudere(w->volumen);
}

interior b32
_clavem (
           Orbis* w,
    EventusCodex  codex)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus               = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.codex  = codex;
    redde ambulator_officina_clavis(&w->o, &e);
}

interior b32
_bullas (
    Orbis* w,
      i32  bullae)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus          = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae  = bullae;
    redde ambulator_officina_moderari(&w->o, &n);
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, "officina_index");

    CREDO_NECESSE (w != NIHIL);
    CREDO_GRADUS("clausa: claves et bullae ad ludum transeunt");
    CREDO_FALSUM (_clavem(w, EVENTUS_CODEX_SAGITTA_SURSUM));
    CREDO_FALSUM (_bullas(w, BITUS(MODERAMEN_BULLA_INFERA)));
    CREDO_FALSUM (ambulator_officina_curare(&w->o));

    CREDO_GRADUS("Tab indicem projectorum aperit, iterum claudit");
    CREDO_VERUM (_clavem(w, EVENTUS_CODEX_TABULA));
    CREDO_VERUM (w->o.index.apertus);
    CREDO_AEQUALIS_I32 (w->o.indicis_gradus, ZEPHYRUM);
    CREDO_VERUM (_clavem(w, EVENTUS_CODEX_TABULA));
    CREDO_FALSUM (w->o.index.apertus);

    CREDO_GRADUS("bulla selectionis idem facit; tenta non iterat");
    CREDO_VERUM (_bullas(w, BITUS(MODERAMEN_BULLA_SELECTIO)));
    CREDO_VERUM (w->o.index.apertus);
    (vacuum)_bullas(w, BITUS(MODERAMEN_BULLA_SELECTIO));
    CREDO_VERUM (w->o.index.apertus);

    CREDO_GRADUS("projectum eligitur, B ad projecta redit");
    CREDO_VERUM (_clavem(w, EVENTUS_CODEX_REDITUS));
    CREDO_AEQUALIS_I32 (w->o.indicis_gradus, I);
    CREDO_VERUM (_bullas(w, BITUS(MODERAMEN_BULLA_DEXTRA)));
    CREDO_AEQUALIS_I32 (w->o.indicis_gradus, ZEPHYRUM);
    CREDO_VERUM (w->o.scaena == NIHIL);
    _finire(w);
}

interior vacuum
_sectio_mundus (
    CredoContextus* c)
{
                         Orbis* w = _orbem(c, "officina_mundus");
    AmbulatorOfficinaPraecepta  p;
                           f32  x;
                           f32  z;
                           f32  valor;

    CREDO_NECESSE (w != NIHIL);
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.semen = VII;

    CREDO_GRADUS("genitor ignotus recusatur, nihil mutatur");
    p.genitor = "non_est";
    CREDO_FALSUM (ambulator_officina_parare(&w->o, &p));
    CREDO_VERUM (w->o.scaena == NIHIL);

    CREDO_GRADUS("mundus probationis aperitur; status scribitur");
    ambulator_officina_terram_dare(&w->o, 128.0f);
    x          = w->a.latus.lusor.corpus.x;
    z          = w->a.latus.lusor.corpus.z;
    p.genitor  = "lapis";
    (vacuum)filum_delere(_status_via(c));
    CREDO_NECESSE (ambulator_officina_parare(&w->o, &p));
    CREDO_VERUM (w->o.scaena != NIHIL);
    CREDO_VERUM (filum_existit(_status_via(c)));
    CREDO_FALSUM (ambulator_officina_curare(&w->o));

    CREDO_GRADUS("parametrum mutatum: mundus restruitur, semel");
    CREDO_VERUM (_clavem(w, EVENTUS_CODEX_TABULA));
    CREDO_VERUM (w->o.tabella.aperta);
    (vacuum)_clavem(w, EVENTUS_CODEX_LITTERAE + XVII);
    CREDO_VERUM (w->o.tabella.petitio.semen != VII);
    CREDO_VERUM (ambulator_officina_curare(&w->o));
    CREDO_VERUM (w->dimissae > ZEPHYRUM);
    CREDO_FALSUM (ambulator_officina_curare(&w->o));

    CREDO_GRADUS("crux tenta post moram iterat");
    (vacuum)_clavem(w, EVENTUS_CODEX_SAGITTA_DEORSUM);
    (vacuum)_bullas(w, BITUS(MODERAMEN_BULLA_CRUX_DEXTRA));
    (vacuum)ambulator_officina_curare(&w->o);
    valor    = (f32)w->o.tabella.versio;
    w->hora  += C;
    (vacuum)ambulator_officina_curare(&w->o);
    CREDO_VERUM ((f32)w->o.tabella.versio == valor);
    w->hora += D;
    (vacuum)ambulator_officina_curare(&w->o);
    CREDO_VERUM (w->o.tabellae_iterat);
    (vacuum)_bullas(w, ZEPHYRUM);

    CREDO_GRADUS("reditus: in terram, ad locum unde ventum est");
    (vacuum)_clavem(w, EVENTUS_CODEX_EFFUGIUM);
    CREDO_VERUM (w->o.index.apertus);
    (vacuum)_clavem(w, EVENTUS_CODEX_RETRORSUM);
    (vacuum)_clavem(w, EVENTUS_CODEX_SAGITTA_SURSUM);
    CREDO_AEQUALIS_S32 (w->o.index.electus,
        (s32)genitores_numerus(&index_domus));
    CREDO_AEQUALIS_I32 (w->o.index.numerus,
        genitores_numerus(&index_domus) + I);
    CREDO_VERUM (strcmp(w->o.index.ordines[w->o.index.electus],
        "back to the world") == ZEPHYRUM);
    CREDO_AEQUALIS_I32 (w->reditus, ZEPHYRUM);
    (vacuum)_clavem(w, EVENTUS_CODEX_REDITUS);
    CREDO_AEQUALIS_I32 (w->reditus, I);
    CREDO_VERUM (w->o.scaena == NIHIL);
    CREDO_VERUM (w->reditus_x == x && w->reditus_z == z);
    (vacuum)filum_delere(_status_via(c));
    _finire(w);
}

interior vacuum
_sectio_nota (
    CredoContextus* c)
{
                         Orbis* w = _orbem(c, "officina_nota");
    AmbulatorOfficinaPraecepta  p;

    CREDO_NECESSE (w != NIHIL);
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.genitor  = "lapis";
    p.mundus   = "non_est";

    CREDO_GRADUS("plagula recusata: causa in nota, post moram perit");
    CREDO_FALSUM (ambulator_officina_parare(&w->o, &p));
    CREDO_VERUM (w->o.nota.apertus);
    w->hora += 5999;
    CREDO_FALSUM (ambulator_officina_curare(&w->o));
    CREDO_VERUM (w->o.nota.apertus);
    w->hora += I;
    CREDO_VERUM (ambulator_officina_curare(&w->o));
    CREDO_FALSUM (w->o.nota.apertus);
    _finire(w);
}

/* schistus: inclinatio in tabella vivit, et mundus ambo aperiuntur */
interior vacuum
_sectio_schistus (
    CredoContextus* c)
{
                         Orbis* w = _orbem(c, "officina_schistus");
    AmbulatorOfficinaPraecepta  p;
                     character  linea[GENITOR_TABELLA_LINEA_MAXIMA];
                           f32  ante;
                           s32  k;

    CREDO_NECESSE (w != NIHIL);
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.genitor  = "schistus";
    p.mundus   = "inclinationes";
    CREDO_NECESSE (ambulator_officina_parare(&w->o, &p));
    CREDO_VERUM (w->o.scaena != NIHIL);

    CREDO_GRADUS("inclinatio a mundo tenetur: tabella id dicit");
    CREDO_VERUM (w->o.tabella.fixa[ZEPHYRUM]);
    CREDO_FALSUM (w->o.tabella.fixa[I]);
    w->o.tabella.aperta   = VERUM;
    w->o.tabella.electus  = ZEPHYRUM;
    CREDO_FALSUM (genitor_tabella_mutare(&w->o.tabella, I));
    CREDO_FALSUM (genitor_tabella_dispersionem_mutare(&w->o.tabella,
        I));
    CREDO_VERUM (genitor_tabella_lineam(&w->o.tabella, ZEPHYRUM,
        linea));
    CREDO_VERUM (strstr(linea, "set by world") != NIHIL);
    w->o.tabella.aperta  = FALSUM;
    p.mundus             = "schistus";
    CREDO_NECESSE (ambulator_officina_parare(&w->o, &p));
    CREDO_VERUM (w->o.scaena != NIHIL);
    CREDO_FALSUM (w->o.tabella.fixa[ZEPHYRUM]);

    CREDO_GRADUS("inclinatio inter ordines primos est et rem mutat");
    CREDO_VERUM (_clavem(w, EVENTUS_CODEX_TABULA));
    CREDO_VERUM (w->o.tabella.aperta);
    k = genitor_parametrum_invenire(w->o.tabella.genitor, "inclinatio");
    CREDO_AEQUALIS_S32 (k, ZEPHYRUM);
    ante = w->o.tabella.petitio.valores[ZEPHYRUM];
    per (k = ZEPHYRUM; k < VI; k++)
    {
        (vacuum)_clavem(w, EVENTUS_CODEX_SAGITTA_DEXTRA);
        si (w->o.tabella.petitio.valores[ZEPHYRUM] > ante)
        {
            frange;
        }
        (vacuum)_clavem(w, EVENTUS_CODEX_SAGITTA_DEORSUM);
    }
    CREDO_VERUM (w->o.tabella.petitio.valores[ZEPHYRUM] > ante);
    w->dimissae = ZEPHYRUM;
    CREDO_VERUM (ambulator_officina_curare(&w->o));
    CREDO_VERUM (w->dimissae > ZEPHYRUM);
    (vacuum)filum_delere(_status_via(c));
    _finire(w);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "mundus", _sectio_mundus, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "nota", _sectio_nota, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { "schistus", _sectio_schistus, _genitores_parare, NIHIL,
      NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_officina", SECTIONES);
}
