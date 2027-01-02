/* probatio_mundus_latus.c - latus mundi (mundus_latus.h)
 *
 * Latus solum (ut probatio_statuae): repositorium, montatio,
 * dispensator, eventa ficta, horologium fictum; volumen temporarium
 * cum loco vero (planum.glb, genus LOCUS) et personis lapide et fungo.
 *
 * primum: quadrum post pulsum, persona ordinaria, caput. ambulat:
 * clavis tenta movet, liberata sistit, mora sequitur. focus: focus
 * amissus sistit. claves: contrariae, obliquae, modificantes, passus
 * primus post quietem. persona: [ ] et sagittae, locus manet. vacuum:
 * sine loco, sine personis, locus additus apparet. recusatum: locus
 * et persona quos lector recusat, locus sine solo gressibili.
 * magnitudines: latera minima sine ruina.
 *
 * OSTIA (ostium-plan T3). ostia: nulla, remotum, propinquum - capsa
 * signi ubi punctum proiectum est, textus, area; ambulanti in mundo
 * fixum; propinquum iff distantia <= radius, gradu quoque. ostia_plura:
 * proximum, paria prius, index substitutus sequitur. ostia_margo:
 * capsa ad marginem picturae coacta. ostia_altitudo: solum ostii
 * altius quam persona; ostium in saxo altitudinem personae sumit.
 * ostia_vacua: sine persona, locus substitutus dum ostium propinquum.
 *
 * INTRARE ET EXIRE (ostium-plan T4). intrare: E procul nihil; E et
 * ictus in signo intrant (campi, claves purgatae, mundus stat);
 * intus W A S D g [ ] mortuae, scaena vivit; exitus "mundus" (mus et
 * claves) personam in cella ostio proxima ponit, quiescentem.
 * restitutio: latus iterum montatum intus incipit; locus iterum
 * conditus dum intus; ostium non iam utile aut illegibile: initium.
 * ignota: scaena absens, remota dum intus, massa recusata - nuntius,
 * E et ictus ubivis exeunt; sine loco nihil ruit.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "internamentum.h"
#include "insula.h"
#include "componens.h"
#include "dispensator.h"
#include "eventus.h"
#include "figura.h"
#include "mandatum.h"
#include "thema.h"
#include "filum.h"
#include "volumen.h"
#include "statuae_repositorium.h"
#include "mundus_latus.h"
#include "personae_ludi.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_glb_scriptor.h"
#include "plastica.h"
#include "plastica_motus.h"
#include "mundus_locus.h"
#include "mundus_ostia.h"
#include "mundus_pictura.h"
#include "mundus_solum.h"
#include "graphis.h"
#include "scaena.h"
#include "scaena_repositorium.h"
#include "scaena_latus.h"
#include "stereometria.h"
#include "credo.h"
#include "mundus_locus_fictus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATITUDO CCCLX
#define ALTITUDO CDL
/* sectiones scaenae hospitatae: latus picturam totam capit (cum
 * margine VI utrimque) */
#define LATITUDO_SCAENAE (GRAPHIS_LATITUDO + XII)

#define VIA_LAPIDIS "probationes/fixa/statuae/lapis.glb"
#define VIA_FUNGI   "probationes/fixa/statuae/fungus.glb"
#define VIA_PLANI   "probationes/fixa/statuae/planum.glb"
#define VIA_CASAE   "apps/scaena/loci/casa.scaena.stml"

nomen structura {
    InternamentumChorda* intern;
     InsulaRepositorium* repo;
                Volumen* volumen;
    MundusLatusMontatio  m;
            Dispensator* d;
                    s64  hora;      /* horologium fictum, ms */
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

/* volumen temporarium: locus verus si 'locus'; personae: I lapis, II
 * lapis et "mushroom man" (fungus) */
interior Volumen*
_volumen (
        CredoContextus* c,
    constans character* praefixum,
                   b32  locus,
                   i32  personae)
{
    Volumen* v = volumen_temporarium(c->piscina, praefixum);

    si (v && locus)
    {
        (vacuum)statuae_addere_generis(v, _ch(c, "clearing"),
            filum_legere_totum(VIA_PLANI, c->piscina),
            STATUAE_GENUS_LOCUS);
    }
    si (v && personae >= I)
    {
        (vacuum)statuae_addere(v, _ch(c, "lapis"),
            filum_legere_totum(VIA_LAPIDIS, c->piscina));
    }
    si (v && personae >= II)
    {
        (vacuum)statuae_addere(v, _ch(c, "mushroom man"),
            filum_legere_totum(VIA_FUNGI, c->piscina));
    }
    redde v;
}

interior Orbis*
_orbem (
    CredoContextus* c,
           Volumen* volumen,
               i32  latitudo,
               i32  altitudo)
{
               Orbis* w;
               Motus* motus;
    MundusLatusPorta  porta;

    thema_initiare();
    w = (Orbis*)piscina_allocare(c->piscina, magnitudo(Orbis));
    memset(w, ZEPHYRUM, magnitudo(Orbis));
    w->hora     = 100000;
    w->volumen  = volumen;
    porta.nunc  = _nunc;
    porta.ctx   = w;
    w->intern   = internamentum_creare(c->piscina);
    w->repo     = insula_repositorium_creare(c->piscina, w->intern,
        "<hospes/>");
    si (   !w->repo
        || !mundus_latus_montare(&w->m, c->piscina, w->intern, volumen,
               w->repo, "m1", &porta, latitudo, altitudo, NIHIL))
    {
        redde NIHIL;
    }
    w->d = dispensator_creare(c->piscina, w->intern, w->repo,
        w->m.actiones, mundus_latus_componere, &w->m, CCC);
    si (!w->d)
    {
        redde NIHIL;
    }
    motus         = dispensator_motus(w->d);
    motus->ramus  = w->m.ramus;
    dispensator_recomponere(w->d);
    redde w;
}

interior vacuum
_finire (
    Orbis* w)
{
    si (!w)
    {
        redde;
    }
    mundus_latus_dimittere(&w->m);
    si (w->volumen)
    {
        volumen_claudere(w->volumen);
    }
}

interior Componens*
_nodus (
                 Orbis* w,
    constans character* id,
               Piscina* p)
{
    redde componens_invenire_per_id(dispensator_arbor(w->d),
        chorda_ex_literis(id, p));
}

/* ictus muris sinister in medio componentis 'id' */
interior vacuum
_ictus (
                 Orbis* w,
    constans character* id,
               Piscina* p)
{
    Componens* n = _nodus(w, id, p);
      Eventus  e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus             = EVENTUS_MUS_DEPRESSUS;
    e.datum.mus.x       = (n ? n->fines.x : ZEPHYRUM) + II;
    e.datum.mus.y       = (n ? n->fines.y : ZEPHYRUM) + II;
    e.datum.mus.botton  = MUS_SINISTER;
    dispensator_tractare(w->d, &e);
    dispensator_recomponere(w->d);
}

/* eventus clavis: depressa aut liberata, cum modificantibus */
interior vacuum
_clavis_eventus (
        Orbis* w,
    character  typus,
          b32  depressa,
          i32  modificantes)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus = depressa ? EVENTUS_CLAVIS_DEPRESSUS
                       : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.producta      = (s32)(insignatus character)typus;
    e.datum.clavis.clavis        = (clavis_t)typus;
    e.datum.clavis.runa          = (s32)typus;
    e.datum.clavis.modificantes  = modificantes;
    dispensator_tractare(w->d, &e);
    dispensator_recomponere(w->d);
}

interior vacuum
_premere (
        Orbis* w,
    character  typus)
{
    _clavis_eventus(w, typus, VERUM, ZEPHYRUM);
}

interior vacuum
_solvere (
        Orbis* w,
    character  typus)
{
    _clavis_eventus(w, typus, FALSUM, ZEPHYRUM);
}

/* horologium promovere et pulsare */
interior b32
_pulsus (
    Orbis* w,
      s64  ms)
{
    b32 mutatum;

    w->hora += ms;
    mutatum = mundus_latus_pulsare(&w->m);
    dispensator_recomponere(w->d);
    redde mutatum;
}

/* 'numerus' pulsus XXXIII ms */
interior vacuum
_pulsus_multi (
    Orbis* w,
      i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    }
}

interior constans Imago*
_quadrum (
    Orbis* w)
{
    redde mundus_latus_imago_fons(w->m.quadri_titulus, &w->m);
}

/* campus status: valor aequalis? valor NIHIL = campus abest */
interior b32
_campus (
                 Orbis* w,
    constans character* titulus,
    constans character* valor)
{
    chorda* a = insula_ramus_attributum(&w->m.ramus, titulus);

    redde valor ? (a && chorda_aequalis_literis(*a, valor)) : !a;
}

interior Mandata*
_reddere (
      Orbis* w,
    Piscina* p)
{
    Mandata* md = mandata_creare(p, w->intern);

    pingere(dispensator_arbor(w->d), w->m.figurae, ZEPHYRUM, md);
    redde md;
}

/* estne textus pictus qui fragmentum continet? */
interior b32
_textus_pictus (
        CredoContextus* c,
                 Orbis* w,
    constans character* fragmentum)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (   x->genus == MANDATUM_TEXTUS
            && chorda_continet(x->textus,
                   chorda_ex_literis(fragmentum, c->piscina)))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* octogona picta (signa ictus): plena et limbi */
interior vacuum
_signa_ictus (
    CredoContextus* c,
             Orbis* w,
               i32* plena,
               i32* limbi)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  i32  i;

    *plena = ZEPHYRUM;
    *limbi = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (   x->genus             == MANDATUM_POLYGONUM
            && x->numerus_punctorum == VIII)
        {
            si (x->impletum)
            {
                (*plena)++;
            }
            alioquin
            {
                (*limbi)++;
            }
        }
    }
}

/* lineae pictae coloris dati (arcus et signum metae tormenti) */
interior i32
_lineae_coloris (
    CredoContextus* c,
             Orbis* w,
               i32  color)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  i32  i;
                  i32  n = ZEPHYRUM;

    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (   x->genus       == MANDATUM_LINEA
            && x->color.genus == COLOR_MANDATI_RGBA
            && x->color.valor == color)
        {
            n++;
        }
    }
    redde n;
}

/* rectangula plena coloris pixeli dati (numerus magnus, virga) */
interior i32
_plena_coloris (
    CredoContextus* c,
             Orbis* w,
               i32  color)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  i32  i;
                  i32  n = ZEPHYRUM;

    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (   x->genus       == MANDATUM_RECTANGULUM
            && x->impletum
            && x->color.genus == COLOR_MANDATI_RGBA
            && x->color.valor == color)
        {
            n++;
        }
    }
    redde n;
}

/* solum procul probationis: planum in altitudine data, semper licet;
 * vocationes numerat */
nomen structura {
    f32 y;
    b32 licet;
    i32 vocationes;
} SolumProcul;

interior b32
_solum_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y)
{
    SolumProcul* s = (SolumProcul*)ctx;

    (vacuum)x;
    (vacuum)z;
    s->vocationes++;
    *y = s->y;
    redde s->licet;
}

interior b32
_imago_picta (
    CredoContextus* c,
             Orbis* w)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (x->genus == MANDATUM_IMAGO)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_primum (
    CredoContextus* c)
{
              Orbis* w = _orbem(c, _volumen(c, "mundus_primum", VERUM,
                  II), LATITUDO, ALTITUDO);
     constans Imago* im;
          Componens* pictura;
                i32  k;
                i32  opaca = ZEPHYRUM;

    CREDO_NECESSE (w != NIHIL);
    CREDO_VERUM (_pulsus(w, ZEPHYRUM));
    im = _quadrum(w);
    CREDO_NECESSE (im != NIHIL);
    pictura = _nodus(w, "pictura", c->piscina);
    CREDO_NECESSE (pictura != NIHIL);
    /* quadrum aream picturae implet: latus totum sub capite */
    CREDO_AEQUALIS_I32 (im->latitudo, (i32)pictura->fines.latitudo);
    CREDO_AEQUALIS_I32 (im->altitudo, (i32)pictura->fines.altitudo);
    CREDO_AEQUALIS_I32 (im->latitudo, LATITUDO);
    /* persona in medio loci: humus undique, pixela opaca */
    per (k = ZEPHYRUM; k < im->latitudo * im->altitudo; k++)
    {
        opaca += im->pixela[k * IV + III] == 255 ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (opaca, im->latitudo * im->altitudo);
    CREDO_VERUM (mundus_latus_imago_fons(chorda_ex_literis("alia",
        c->piscina), &w->m) == NIHIL);
    /* persona ordinaria: "mushroom man" (altera in indice) */
    CREDO_VERUM (_textus_pictus(c, w, "2/2"));
    CREDO_VERUM (_textus_pictus(c, w, "mushroom man"));
    CREDO_VERUM (_imago_picta(c, w));
    CREDO_VERUM (chorda_aequalis_literis(mundus_latus_titulus(&w->m,
        c->piscina), "mushroom man"));
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_VERUM (mundus_solum_stare(w->m.solum, w->m.lusor.corpus.x,
        w->m.lusor.corpus.z, w->m.lusor.corpus.radius));
    /* stat: pulsus rari; pulsus sine mutatione nihil mutat */
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_FALSUM (_pulsus(w, C));
    _finire(w);
}

/* figura cum cyclis "idle" et "walk" eisdem: corpus premitur et
 * redit, secunda una */
hic_manens constans character* NUTANS =
    "<figura titulus=\"nutans\">"
    "<articulus titulus=\"corpus\">"
    "<capsa magnitudo=\"1 2 1\" color=\"#c04040\"/>"
    "<articulus titulus=\"caput\" locus=\"0 2 0\">"
    "<capsa magnitudo=\"0.8 0.8 0.8\" color=\"#40c040\"/>"
    "</articulus></articulus>"
    "<positura titulus=\"p\">"
    "<art titulus=\"corpus\" scala=\"1.4 0.6 1.4\"/></positura>"
    "<cyclus titulus=\"idle\" duratio=\"1\" circulus=\"verum\">"
    "<clavis tempus=\"0\" positura=\"quies\"/>"
    "<clavis tempus=\"0.5\" positura=\"p\"/></cyclus>"
    "<cyclus titulus=\"walk\" duratio=\"1\" circulus=\"verum\">"
    "<clavis tempus=\"0\" positura=\"quies\"/>"
    "<clavis tempus=\"0.5\" positura=\"p\"/></cyclus>"
    "</figura>";

/* persona cum cyclo "idle": dum stat cyclus currit (pulsus LXVI ms,
 * quadrum mutatur); dum ambulat pulsus motus; sistit, redit */
interior vacuum
_sectio_quies (
    CredoContextus* c)
{
                  Volumen* v = volumen_temporarium(c->piscina,
                      "mundus_quies");
    PlasticaFiguraFructus f = plastica_figura_legere(
        chorda_ex_literis(NUTANS, c->piscina), ZEPHYRUM, c->piscina);
                    Orbis* w;
                       i8* prius;
           memoriae_index  n;

    CREDO_NECESSE (v != NIHIL && f.successus);
    (vacuum)statuae_addere_generis(v, _ch(c, "clearing"),
        filum_legere_totum(VIA_PLANI, c->piscina), STATUAE_GENUS_LOCUS);
    CREDO_NECESSE (statuae_addere(v, _ch(c, "nutans"),
        statua_glb_scribere(f.statua, f.partes, c->piscina)));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL && w->m.lusor.positum);
    CREDO_VERUM (w->m.lusor.forma.cyclus_quietis >= ZEPHYRUM);
    n = (memoriae_index)_quadrum(w)->latitudo * _quadrum(w)->altitudo
        * IV;
    prius = (i8*)piscina_allocare(c->piscina, n);
    memcpy(prius, _quadrum(w)->pixela, n);
    /* stat: pulsus quietis; quadrum cum tempore mutatur */
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_QUIETIS);
    CREDO_VERUM (_pulsus(w, C));
    (vacuum)_pulsus(w, C);
    (vacuum)_pulsus(w, C);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.tempus_quietis, 0.3f, 0.01f);
    CREDO_VERUM (memcmp(prius, _quadrum(w)->pixela, n) != ZEPHYRUM);
    /* ambulat: pulsus motus; tempus quietis purgatur */
    _premere(w, 'd');
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.tempus_quietis, 0.0f,
        0.0001f);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    /* sistit: dum transitus restat pulsus motus manet; deinde
     * pulsus quietis redit, cyclus a nihilo */
    _solvere(w, 'd');
    _pulsus_multi(w, II);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (w->m.lusor.corpus.transitus_restat > 0.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.lusor.corpus.tempus_quietis < 0.1f);
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.corpus.transitus_restat == 0.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_QUIETIS);
    CREDO_VERUM (w->m.lusor.corpus.tempus_quietis < 0.2f);
    _finire(w);
    /* persona cum cyclo quietis sed locus nullus (non posita):
     * pulsus rari */
    v = volumen_temporarium(c->piscina, "mundus_quies_sine_loco");
    CREDO_NECESSE (v != NIHIL);
    CREDO_NECESSE (statuae_addere(v, _ch(c, "nutans"),
        statua_glb_scribere(f.statua, f.partes, c->piscina)));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_FALSUM (w->m.lusor.positum);
    CREDO_VERUM (w->m.persona != NIHIL);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _finire(w);
    /* locus sine persona: pulsus rari (forma vacua cyclum 0 non
     * significat) */
    w = _orbem(c, _volumen(c, "mundus_quies_sine_persona", VERUM,
        ZEPHYRUM), LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (w->m.persona == NIHIL);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _finire(w);
}

/* ut NUTANS sed sine cyclo quietis */
hic_manens constans character* GRADIENS =
    "<figura titulus=\"gradiens\">"
    "<articulus titulus=\"corpus\">"
    "<capsa magnitudo=\"1 2 1\" color=\"#c04040\"/>"
    "<articulus titulus=\"caput\" locus=\"0 2 0\">"
    "<capsa magnitudo=\"0.8 0.8 0.8\" color=\"#40c040\"/>"
    "</articulus></articulus>"
    "<positura titulus=\"p\">"
    "<art titulus=\"corpus\" scala=\"1.4 0.6 1.4\"/></positura>"
    "<cyclus titulus=\"walk\" duratio=\"1\" circulus=\"verum\">"
    "<clavis tempus=\"0\" positura=\"quies\"/>"
    "<clavis tempus=\"0.5\" positura=\"p\"/></cyclus>"
    "</figura>";

/* persona sine cyclo quietis sistit: dum transitus restat pulsus
 * motus manet et quadrum mutatur, quamquam corpus stat */
interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
                  Volumen* v = volumen_temporarium(c->piscina,
                      "mundus_transitus");
    PlasticaFiguraFructus f = plastica_figura_legere(
        chorda_ex_literis(GRADIENS, c->piscina), ZEPHYRUM, c->piscina);
                    Orbis* w;
                       i8* prius;
           memoriae_index  n;

    CREDO_NECESSE (v != NIHIL && f.successus);
    (vacuum)statuae_addere_generis(v, _ch(c, "clearing"),
        filum_legere_totum(VIA_PLANI, c->piscina), STATUAE_GENUS_LOCUS);
    CREDO_NECESSE (statuae_addere(v, _ch(c, "gradiens"),
        statua_glb_scribere(f.statua, f.partes, c->piscina)));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL && w->m.lusor.positum);
    CREDO_VERUM (w->m.lusor.forma.cyclus_quietis < ZEPHYRUM);
    CREDO_VERUM (w->m.lusor.forma.cyclus_ambulandi >= ZEPHYRUM);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    n = (memoriae_index)_quadrum(w)->latitudo * _quadrum(w)->altitudo
        * IV;
    prius = (i8*)piscina_allocare(c->piscina, n);
    /* ambulat donec medium gressus attingit */
    _premere(w, 'd');
    _pulsus_multi(w, XII);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (w->m.lusor.corpus.transitus_restat == 0.0f);
    /* sistit: clavis nulla, cyclus quietis nullus - pulsus motus */
    _solvere(w, 'd');
    _pulsus_multi(w, I);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.transitus_restat,
        MUNDUS_TRANSITUS,
        0.0001f);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    /* corpus stat, quadrum tamen mutatur */
    memcpy(prius, _quadrum(w)->pixela, n);
    CREDO_VERUM (_pulsus(w, MUNDUS_LATUS_MORA_MOTUS));
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (memcmp(prius, _quadrum(w)->pixela, n) != ZEPHYRUM);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    /* transitus finitus: pulsus rari, quadrum quiescit */
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.corpus.transitus_restat == 0.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    memcpy(prius, _quadrum(w)->pixela, n);
    _pulsus_multi(w, II);
    CREDO_VERUM (memcmp(prius, _quadrum(w)->pixela, n) == ZEPHYRUM);
    _finire(w);
}

interior vacuum
_sectio_ambulat (
    CredoContextus* c)
{
     Orbis* w = _orbem(c, _volumen(c, "mundus_ambulat", VERUM, II),
         LATITUDO, ALTITUDO);
        i8* prius;
       f32  x0;
       f32  z0;
       f32  x1;
       f32  z1;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    prius = (i8*)piscina_allocare(c->piscina, LATITUDO * ALTITUDO * IV);
    memcpy(prius, _quadrum(w)->pixela, (memoriae_index)_quadrum(w)
        ->latitudo * _quadrum(w)->altitudo * IV);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    /* d tenta: secunda una = circa IV unitates dextrorsum in schirmo
     * (+x +z in mundo) */
    _premere(w, 'd');
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    _pulsus_multi(w, XXX);
    x1 = w->m.lusor.corpus.x;
    z1 = w->m.lusor.corpus.z;
    CREDO_VERUM (x1 - x0 > 1.0f);
    CREDO_VERUM (z1 - z0 > 1.0f);
    CREDO_VERUM ((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0) > 4.0f);
    CREDO_VERUM ((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1 - z0) < 17.0f);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (memcmp(prius, _quadrum(w)->pixela,
        (memoriae_index)_quadrum(w)->latitudo * _quadrum(w)->altitudo
            * IV) != ZEPHYRUM);
    /* liberata: sistit; transitu finito pulsus rari redeunt */
    _solvere(w, 'd');
    _pulsus_multi(w, V);
    x1 = w->m.lusor.corpus.x;
    z1 = w->m.lusor.corpus.z;
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x1, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z1, 0.0001f);
    /* a tenta: retro (-x -z) */
    _premere(w, 'a');
    _pulsus_multi(w, XV);
    CREDO_VERUM (w->m.lusor.corpus.x < x1 - 0.5f);
    CREDO_VERUM (w->m.lusor.corpus.z < z1 - 0.5f);
    _solvere(w, 'a');
    _finire(w);
}

interior vacuum
_sectio_focus (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_focus", VERUM, II),
        LATITUDO, ALTITUDO);
      f32 x1;
      f32 z1;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    _premere(w, 'd');
    _pulsus_multi(w, X);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    /* focus amissus: liberatio numquam venit, persona tamen sistit */
    mundus_latus_focus_amissus(&w->m);
    _pulsus_multi(w, V);
    x1 = w->m.lusor.corpus.x;
    z1 = w->m.lusor.corpus.z;
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x1, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z1, 0.0001f);
    mundus_latus_focus_amissus(NIHIL);
    _finire(w);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_claves", VERUM, II),
        LATITUDO, ALTITUDO);
      f32 x0;
      f32 z0;
      f32 initium_x;
      f32 initium_z;
      i32 plena;
      i32 limbi;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    x0         = w->m.lusor.corpus.x;
    z0         = w->m.lusor.corpus.z;
    initium_x  = x0;
    initium_z  = z0;
    /* contrariae se tollunt */
    _premere(w, 'a');
    _premere(w, 'd');
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    _solvere(w, 'a');
    _solvere(w, 'd');
    /* cum modificante (Cmd, Ctrl, Alt): non ambulat */
    _clavis_eventus(w, 'd', VERUM, MOD_SUPER);
    _clavis_eventus(w, 'w', VERUM, MOD_IMPERIUM);
    _clavis_eventus(w, 's', VERUM, MOD_ALT);
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    /* w et d simul: oblique in schirmo = +x solum in mundo (visus
     * XLV gradus) */
    _premere(w, 'w');
    _premere(w, 'd');
    _pulsus_multi(w, XV);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 1.0f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.3f);
    _solvere(w, 'w');
    _solvere(w, 'd');
    _pulsus_multi(w, III);
    /* w sola: sursum in schirmo = +x -z */
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _premere(w, 'w');
    _pulsus_multi(w, X);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.3f);
    CREDO_VERUM (w->m.lusor.corpus.z < z0 - 0.3f);
    _solvere(w, 'w');
    _pulsus_multi(w, III);
    /* Shift cum clave ambulandi: cursus (impetus), secundum faciem
     * arcu lato; clave soluta desinit */
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _clavis_eventus(w, 's', VERUM, MOD_SHIFT);
    _pulsus_multi(w, VI);
    CREDO_VERUM (w->m.lusor.corpus.currere_vult);
    CREDO_VERUM (w->m.lusor.corpus.celeritas > MUNDUS_CELERITAS);
    CREDO_VERUM (w->m.lusor.corpus.x != x0
        || w->m.lusor.corpus.z != z0);
    _clavis_eventus(w, 's', FALSUM, MOD_SHIFT);
    _pulsus_multi(w, XXX);
    CREDO_FALSUM (w->m.lusor.corpus.currere_vult);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    /* cursus ab hospite (trahens): sine directione recta pergit */
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    mundus_latus_cursum_ponere(&w->m, VERUM);
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.corpus.currere_vult);
    CREDO_VERUM (w->m.lusor.corpus.x != x0
        || w->m.lusor.corpus.z != z0);
    mundus_latus_cursum_ponere(&w->m, FALSUM);
    _pulsus_multi(w, XXX);
    CREDO_FALSUM (w->m.lusor.corpus.currere_vult);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    mundus_latus_cursum_ponere(NIHIL, VERUM);
    /* cursus corpus procul tulit (de margine quoque cadere potest):
     * ad initium reponitur, ubi undique solum patet */
    CREDO_VERUM (mundus_corpus_ponere(&w->m.lusor.mundus,
        &w->m.lusor.corpus,
        initium_x, initium_z));
    /* Spatium salit: persona surgit et post saltum in solo stat */
    z0 = w->m.lusor.corpus.y;
    _premere(w, ' ');
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.corpus.in_aere);
    CREDO_VERUM (w->m.lusor.corpus.y > z0 + 0.3f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_MOTUS);
    CREDO_FALSUM (w->m.lusor.corpus.saltum_dimisit);
    _solvere(w, ' ');
    _pulsus_multi(w, XL);
    CREDO_VERUM (w->m.lusor.corpus.saltum_dimisit);
    CREDO_FALSUM (w->m.lusor.corpus.in_aere);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.y, z0, 0.001f);
    /* bulla hospitis tenta idem valet */
    mundus_latus_saltum_tenere(&w->m, VERUM);
    _pulsus_multi(w, II);
    CREDO_FALSUM (w->m.lusor.corpus.saltum_dimisit);
    mundus_latus_saltum_tenere(&w->m, FALSUM);
    mundus_latus_saltum_tenere(NIHIL, VERUM);
    /* ab hospite (bulla): idem; ostium propinquum saltum negat */
    CREDO_VERUM (mundus_latus_salire(&w->m));
    CREDO_VERUM (w->m.lusor.corpus.salire_vult);
    _pulsus_multi(w, XL);
    w->m.ostium_propinquum = ZEPHYRUM;
    CREDO_FALSUM (mundus_latus_salire(&w->m));
    CREDO_FALSUM (w->m.lusor.corpus.salire_vult);
    w->m.ostium_propinquum = -I;
    CREDO_FALSUM (mundus_latus_salire(NIHIL));
    /* prosilire: solum dum persona murum tenet; clavis X idem.
     * Persona sine cyclo pendendi muros non prehendit */
    CREDO_FALSUM (mundus_latus_prosilire(&w->m));
    CREDO_FALSUM (w->m.lusor.corpus.prosilire_vult);
    CREDO_FALSUM (mundus_latus_prosilire(NIHIL));
    w->m.lusor.corpus.scandit = VERUM;
    CREDO_VERUM (mundus_latus_prosilire(&w->m));
    CREDO_VERUM (w->m.lusor.corpus.prosilire_vult);
    w->m.lusor.corpus.prosilire_vult = FALSUM;
    _premere(w, 'x');
    CREDO_VERUM (w->m.lusor.corpus.prosilire_vult);
    _solvere(w, 'x');
    w->m.lusor.corpus.prosilire_vult  = FALSUM;
    w->m.lusor.corpus.scandit         = FALSUM;
    _premere(w, 'x');
    CREDO_FALSUM (w->m.lusor.corpus.prosilire_vult);
    _solvere(w, 'x');
    CREDO_VERUM (w->m.lusor.forma.cyclus_pendendi < ZEPHYRUM);
    CREDO_FALSUM (w->m.lusor.corpus.scandere_potest);
    w->m.lusor.forma.cyclus_pendendi = ZEPHYRUM;
    _pulsus_multi(w, II);
    CREDO_VERUM (w->m.lusor.corpus.scandere_potest);
    w->m.lusor.forma.cyclus_pendendi = -I;
    _pulsus_multi(w, II);
    CREDO_FALSUM (w->m.lusor.corpus.scandere_potest);
    /* signa ictus: V limbi; plena = V fundi + parati (+ crescens) */
    _signa_ictus(c, w, &plena, &limbi);
    CREDO_AEQUALIS_I32 (limbi, V);
    CREDO_AEQUALIS_I32 (plena, X);
    w->m.lusor.corpus.ictus_copia = 4.0f;
    _signa_ictus(c, w, &plena, &limbi);
    CREDO_AEQUALIS_I32 (plena, IX);
    w->m.lusor.corpus.ictus_copia = 2.6f;
    _signa_ictus(c, w, &plena, &limbi);
    CREDO_AEQUALIS_I32 (plena, VIII);
    w->m.lusor.corpus.ictus_copia = 2.1f;
    _signa_ictus(c, w, &plena, &limbi);
    CREDO_AEQUALIS_I32 (plena, VII);
    CREDO_AEQUALIS_I32 (limbi, V);
    w->m.lusor.corpus.ictus_copia = 5.0f;
    /* F icit: ictus unus consumitur; dum copia reficitur pulsus
     * crebri manent */
    _premere(w, 'f');
    _pulsus_multi(w, II);
    CREDO_VERUM (w->m.lusor.corpus.ictus_copia < 4.5f);
    _solvere(w, 'f');
    _pulsus_multi(w, XL);
    CREDO_VERUM (w->m.lusor.corpus.ictus_restat == 0.0f);
    CREDO_VERUM (w->m.lusor.corpus.ictus_copia < 5.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_MOTUS);
    /* ab hospite (bulla): idem */
    CREDO_VERUM (mundus_latus_icere(&w->m));
    CREDO_VERUM (w->m.lusor.corpus.icere_vult);
    CREDO_FALSUM (mundus_latus_icere(NIHIL));
    CREDO_VERUM (mundus_corpus_ponere(&w->m.lusor.mundus,
        &w->m.lusor.corpus,
        initium_x, initium_z));
    /* passus primus post quietem longam: ab ictu clavis metitur, non
     * ab inspectione ultima (0.033 s = 0.13 unitates, non 0.4) */
    (vacuum)_pulsus(w, 5000);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    /* DCC ms post pulsum ultimum clavis premitur (latus quiescens
     * semel per secundam pulsatur) */
    w->hora += 700;
    _premere(w, 'd');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM ((w->m.lusor.corpus.x - x0) * (w->m.lusor.corpus.x - x0)
        + (w->m.lusor.corpus.z - z0) * (w->m.lusor.corpus.z - z0)
        < 0.04f);
    CREDO_VERUM (w->m.lusor.corpus.x > x0);
    /* mora longa dum ambulat: gradus coactus, non translatio */
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    (vacuum)_pulsus(w, 8000);
    CREDO_VERUM ((w->m.lusor.corpus.x - x0) * (w->m.lusor.corpus.x - x0)
        + (w->m.lusor.corpus.z - z0) * (w->m.lusor.corpus.z - z0)
        < 0.2f);
    _solvere(w, 'd');
    /* claves ignotae: nihil */
    _premere(w, 'q');
    _solvere(w, 'q');
    _finire(w);
}

/* directio ab hospite data (baculus moderaminis) */
interior vacuum
_sectio_manus (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_manus", VERUM, II),
        LATITUDO, ALTITUDO);
      f32 x0;
      f32 z0;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_GRADUS ("passus primus post quietem ab intentu metitur");
    x0       = w->m.lusor.corpus.x;
    z0       = w->m.lusor.corpus.z;
    w->hora  += 700;
    mundus_latus_intentum_ponere(&w->m, 0.5f, 0.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.lusor.corpus.x > x0);
    CREDO_VERUM ((w->m.lusor.corpus.x - x0) * (w->m.lusor.corpus.x - x0)
        + (w->m.lusor.corpus.z - z0) * (w->m.lusor.corpus.z - z0)
        < 0.04f);
    CREDO_GRADUS ("dextrorsum in schirmo: +x +z; valet dum datur");
    _pulsus_multi(w, X);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.5f);
    CREDO_VERUM (w->m.lusor.corpus.z > z0 + 0.5f);
    CREDO_GRADUS ("clavis manum vincit");
    x0 = w->m.lusor.corpus.x;
    _premere(w, 'a');
    _pulsus_multi(w, X);
    CREDO_VERUM (w->m.lusor.corpus.x < x0 - 0.5f);
    _solvere(w, 'a');
    CREDO_GRADUS ("sursum: +x -z; nullum sistit");
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    mundus_latus_intentum_ponere(&w->m, 0.0f, 1.0f);
    _pulsus_multi(w, X);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.3f);
    CREDO_VERUM (w->m.lusor.corpus.z < z0 - 0.3f);
    mundus_latus_intentum_ponere(&w->m, 0.0f, 0.0f);
    _pulsus_multi(w, V);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_GRADUS ("focus amissus manum quoque purgat");
    mundus_latus_intentum_ponere(&w->m, -1.0f, 0.0f);
    mundus_latus_focus_amissus(&w->m);
    _pulsus_multi(w, V);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    mundus_latus_intentum_ponere(NIHIL, 1.0f, 0.0f);
    _finire(w);
}

interior vacuum
_sectio_persona (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_persona", VERUM, II),
        LATITUDO, ALTITUDO);
      f32 x0;
      f32 z0;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_campus(w, "persona", NIHIL));
    /* ambulat paulum, deinde personam mutat: locus manet */
    _premere(w, 'd');
    _pulsus_multi(w, X);
    _solvere(w, 'd');
    _pulsus_multi(w, III);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _premere(w, ']');
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_textus_pictus(c, w, "1/2"));
    CREDO_VERUM (_textus_pictus(c, w, "lapis"));
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    CREDO_VERUM (chorda_aequalis_literis(mundus_latus_titulus(&w->m,
        c->piscina), "lapis"));
    /* circulo: ] iterum ad fungum; [ retro */
    _premere(w, ']');
    CREDO_VERUM (_campus(w, "persona", "mushroom man"));
    _premere(w, '[');
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    /* sagittae */
    _ictus(w, "sagitta_proxima", c->piscina);
    CREDO_VERUM (_campus(w, "persona", "mushroom man"));
    _ictus(w, "sagitta_prior", c->piscina);
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    /* ictus in pictura: nihil mutat */
    _ictus(w, "pictura", c->piscina);
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    _finire(w);
}

/* figura domi facta personae voluminis succedit: locum eius in indice
 * tenet, status priorem nominans hanc dat */
interior chorda
_fons_fungi (
     vacuum* ctx,
     chorda  titulus,
    Piscina* piscina)
{
    chorda vacua;

    (vacuum)ctx;
    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    redde chorda_aequalis_literis(titulus, "fungus novus")
        ? filum_legere_totum(VIA_FUNGI, piscina) : vacua;
}

interior vacuum
_sectio_successio (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_successio", VERUM, II),
        LATITUDO, ALTITUDO);

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    _premere(w, ']');
    _premere(w, ']');
    CREDO_VERUM (_campus(w, "persona", "mushroom man"));
    mundus_latus_fontem_personae_ponere(&w->m, _fons_fungi, NIHIL);
    mundus_latus_personam_propriam_addere(&w->m, "fungus novus",
        "mushroom man");
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_textus_pictus(c, w, "2/2"));
    CREDO_VERUM (_textus_pictus(c, w, "fungus novus"));
    CREDO_FALSUM (_textus_pictus(c, w, "mushroom man"));
    CREDO_VERUM (_quadrum(w) != NIHIL);
    _premere(w, ']');
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    _premere(w, '[');
    CREDO_VERUM (_campus(w, "persona", "fungus novus"));
    _finire(w);
}

/* dithering humi: 'g' et globulus commutant; regiones veteres
 * abiciuntur, persona manet; retro ad Atkinson quadrum pristinum */
interior vacuum
_sectio_humus (
    CredoContextus* c)
{
     Orbis* w = _orbem(c, _volumen(c, "mundus_humus", VERUM, II),
         LATITUDO, ALTITUDO);
        i8* atkinson;
        i8* exemplaria;
       f32  x0;
       f32  z0;
       i32  octeti;
       i32  regiones;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    octeti      = _quadrum(w)->latitudo * _quadrum(w)->altitudo * IV;
    atkinson    = (i8*)piscina_allocare(c->piscina, octeti);
    exemplaria  = (i8*)piscina_allocare(c->piscina, octeti);
    memcpy(atkinson, _quadrum(w)->pixela, octeti);
    x0        = w->m.lusor.corpus.x;
    z0        = w->m.lusor.corpus.z;
    regiones  = mundus_humus_regiones(w->m.humus);
    CREDO_VERUM (regiones >= I);
    CREDO_VERUM (_campus(w, "humus", NIHIL));
    CREDO_VERUM (_textus_pictus(c, w, "atkinson"));
    /* g: exemplaria */
    _premere(w, 'g');
    CREDO_VERUM (_campus(w, "humus", "exemplaria"));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "exemplaria"));
    CREDO_FALSUM (_textus_pictus(c, w, "atkinson"));
    memcpy(exemplaria, _quadrum(w)->pixela, octeti);
    CREDO_VERUM (memcmp(atkinson, exemplaria, octeti) != ZEPHYRUM);
    /* persona ubi stabat; humus nova eadem regiones fecit, non plures
     * (veteres abiectae, non accumulatae) */
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    CREDO_AEQUALIS_I32 (mundus_humus_regiones(w->m.humus), regiones);
    CREDO_VERUM (w->m.humi_modus == MUNDUS_HUMUS_EXEMPLARIA);
    /* stans: quadrum non mutatur, pulsus rari */
    CREDO_FALSUM (_pulsus(w, C));
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    /* globulus: retro ad Atkinson, quadrum pristinum octetim */
    _ictus(w, "humus", c->piscina);
    CREDO_VERUM (_campus(w, "humus", NIHIL));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (memcmp(atkinson, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    /* ambulat in humo exemplariorum */
    _premere(w, 'g');
    _premere(w, 'd');
    _pulsus_multi(w, X);
    _solvere(w, 'd');
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.5f);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    _finire(w);
    /* sine loco: g nihil ruit */
    w = _orbem(c, _volumen(c, "mundus_humus_vacuus", FALSUM, I),
        LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    _premere(w, 'g');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_campus(w, "humus", "exemplaria"));
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (w->m.humus == NIHIL);
    _finire(w);
}

interior vacuum
_sectio_vacuum (
    CredoContextus* c)
{
    Volumen* v = _volumen(c, "mundus_vacuum", FALSUM, II);
      Orbis* w = _orbem(c, v, LATITUDO, ALTITUDO);

    CREDO_NECESSE (w != NIHIL);
    /* sine loco */
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "No place yet"));
    CREDO_VERUM (_textus_pictus(c, w, "-locus"));
    CREDO_FALSUM (_imago_picta(c, w));
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    /* claves in latere sine loco: nihil ruit, nihil ambulat */
    _premere(w, 'd');
    _pulsus_multi(w, V);
    _solvere(w, 'd');
    _premere(w, ']');
    _ictus(w, "pictura", c->piscina);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    /* locus additus (ut ab alio processu): post secundam apparet */
    CREDO_VERUM (statuae_addere_generis(v, _ch(c, "clearing"),
        filum_legere_totum(VIA_PLANI, c->piscina),
        STATUAE_GENUS_LOCUS));
    CREDO_VERUM (_pulsus(w, 1100));
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_VERUM (_imago_picta(c, w));
    /* locus remotus: nuntius redit */
    CREDO_VERUM (statuae_removere(v, _ch(c, "clearing")));
    CREDO_VERUM (_pulsus(w, 1100));
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "No place yet"));
    _finire(w);
    /* locus sine personis */
    w = _orbem(c, _volumen(c, "mundus_sine_personis", VERUM, ZEPHYRUM),
        LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "No characters yet"));
    CREDO_VERUM (_textus_pictus(c, w, "0/0"));
    CREDO_AEQUALIS_I32 (mundus_latus_titulus(&w->m, c->piscina).mensura,
        ZEPHYRUM);
    _premere(w, 'd');
    _pulsus_multi(w, III);
    _solvere(w, 'd');
    _finire(w);
    /* sine volumine */
    w = _orbem(c, NIHIL, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "No place yet"));
    CREDO_VERUM (mundus_latus_mora(&w->m) == -I);
    _finire(w);
}

/* plastica-plan T9 (spec AUDIENDA 6): locus apertus sub titulo
 * eodem substitutus (bin/mundus condere) relegitur - tabula gressus
 * nova valet et pictura manet */
interior vacuum
_sectio_substitutus (
    CredoContextus* c)
{
                  Volumen* v = _volumen(c, "mundus_substitutus",
                      VERUM, I);
                    Orbis* w;
            StatuaFructus  nudus = statua_glb_legere(
                filum_legere_totum(VIA_PLANI, c->piscina), c->piscina);
          PlasticaFructus arca = plastica_legere(_ch(c,
              "<res titulus=\"arca\">"
              "<capsa magnitudo=\"2 2 2\" color=\"#855\""
              " signum=\"solidum\"/>"
              "</res>"), c->piscina);
           MundusLocusRes  positio;
    MundusLocusInstructus  instructus;
          constans Statua* statuae[I];
                   chorda  octeti;

    CREDO_NECESSE (v != NIHIL && nudus.successus && arca.successus);
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.locus != NIHIL && w->m.solum != NIHIL);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_AEQUALIS_I32 (mundus_solum_genus(w->m.solum, 27.0f, 29.0f),
        MUNDUS_SOLUM_GRESSIBILE);
    /* locus instructus: arca ad (27, 29) */
    memset(&positio, ZEPHYRUM, magnitudo(positio));
    positio.x          = 27.0f;
    positio.z          = 29.0f;
    positio.scala      = 1.0f;
    positio.linea      = I;
    statuae[ZEPHYRUM]  = arca.statua;
    instructus = mundus_locus_struere(nudus.statua, &positio, statuae,
        I, c->piscina);
    CREDO_NECESSE (instructus.successus);
    octeti = statua_glb_scribere(instructus.statua, NIHIL, c->piscina);
    CREDO_NECESSE (octeti.datum != NIHIL);
    CREDO_VERUM (statuae_addere_generis(v, _ch(c, "clearing"), octeti,
        STATUAE_GENUS_LOCUS));
    /* ante inspectionem voluminis locus vetus manet */
    (vacuum)_pulsus(w, CC);
    CREDO_AEQUALIS_I32 (mundus_solum_genus(w->m.solum, 27.0f, 29.0f),
        MUNDUS_SOLUM_GRESSIBILE);
    /* post secundam: locus novus, arca solum claudit, pictura adest */
    CREDO_VERUM (_pulsus(w, 1100));
    CREDO_NECESSE (w->m.locus != NIHIL && w->m.solum != NIHIL);
    CREDO_AEQUALIS_I32 (w->m.locus->nodorum,
        instructus.statua->nodorum);
    CREDO_AEQUALIS_I32 (mundus_solum_genus(w->m.solum, 27.0f, 29.0f),
        MUNDUS_SOLUM_SOLIDUM);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_VERUM (_imago_picta(c, w));
    /* persona adhuc ambulat */
    _premere(w, 'd');
    _pulsus_multi(w, V);
    _solvere(w, 'd');
    CREDO_VERUM (_quadrum(w) != NIHIL);
    _finire(w);
}

interior vacuum
_sectio_recusatum (
    CredoContextus* c)
{
    Volumen* v = _volumen(c, "mundus_recusatum", FALSUM, ZEPHYRUM);
      Orbis* w;

    CREDO_NECESSE (v != NIHIL);
    /* locus qui GLB non est */
    CREDO_VERUM (statuae_addere_generis(v, _ch(c, "fractus"),
        _ch(c, "non glb!!"), STATUAE_GENUS_LOCUS));
    CREDO_VERUM (statuae_addere(v, _ch(c, "lapis"),
        filum_legere_totum(VIA_LAPIDIS, c->piscina)));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "This place cannot be shown"));
    CREDO_VERUM (_textus_pictus(c, w, "not a GLB"));
    _premere(w, 'd');
    _pulsus_multi(w, III);
    _solvere(w, 'd');
    _finire(w);
    /* locus sine solo gressibili (statua sine signis ut locus) */
    v = _volumen(c, "mundus_sine_solo", FALSUM, I);
    CREDO_VERUM (statuae_addere_generis(v, _ch(c, "saxum"),
        filum_legere_totum(VIA_FUNGI, c->piscina),
        STATUAE_GENUS_LOCUS));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "nowhere to walk"));
    CREDO_FALSUM (w->m.lusor.positum);
    _finire(w);
    /* persona recusata: titulus et causa; sagitta ad sanam ducit */
    v = _volumen(c, "mundus_persona_fracta", VERUM, ZEPHYRUM);
    CREDO_VERUM (statuae_addere(v, _ch(c, "fracta"),
        _ch(c, "non glb!!")));
    CREDO_VERUM (statuae_addere(v, _ch(c, "lapis"),
        filum_legere_totum(VIA_LAPIDIS, c->piscina)));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, "fracta"));
    CREDO_VERUM (_textus_pictus(c, w,
        "This character cannot be shown"));
    CREDO_VERUM (_textus_pictus(c, w, "not a GLB"));
    _premere(w, ']');
    CREDO_VERUM (_campus(w, "persona", "lapis"));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    _premere(w, '[');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_quadrum(w) == NIHIL);
    _finire(w);
}

interior vacuum
_latus_parvum (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_parvum", VERUM, II),
        latitudo, altitudo);

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    _premere(w, 'd');
    _pulsus_multi(w, III);
    _premere(w, ']');
    _pulsus_multi(w, II);
    _solvere(w, 'd');
    (vacuum)_reddere(w, c->piscina);
    CREDO_VERUM (w->m.lusor.positum);
    _finire(w);
}

interior vacuum
_sectio_magnitudines (
    CredoContextus* c)
{
    _latus_parvum(c, I, I);
    _latus_parvum(c, I, XIII);
    _latus_parvum(c, XIII, XIII);
    _latus_parvum(c, XX, C);
    _latus_parvum(c, 77, 55);
    _latus_parvum(c, 481, 543);
    /* argumenta NIHIL */
    CREDO_FALSUM (mundus_latus_pulsare(NIHIL));
    CREDO_VERUM (mundus_latus_mora(NIHIL) == -I);
    CREDO_VERUM (mundus_latus_imago_fons(chorda_ex_literis("x",
        c->piscina), NIHIL) == NIHIL);
    CREDO_FALSUM (mundus_latus_montare(NIHIL, c->piscina, NIHIL, NIHIL,
        NIHIL, NIHIL, NIHIL, X, X, NIHIL));
    mundus_latus_dimittere(NIHIL);
}


/* ==================================================
 * Ostia
 * ================================================== */

#define SIGNI_LATITUDO (III * VI + II * MUNDUS_LATUS_SIGNI_LIMBUS)
#define SIGNI_ALTITUDO (VIII + II * MUNDUS_LATUS_SIGNI_LIMBUS)
#define CAPUT_LATERIS  XII

interior s32
_millesimae (
    f32 x)
{
    redde (s32)floor((f64)x * 1000.0 + 0.5);
}

interior MundusOstium
_ostium (
        CredoContextus* c,
    constans character* scaena,
                   f32  x,
                   f32  z,
                   f32  radius)
{
    MundusOstium o;

    o.scaena             = _ch(c, scaena);
    o.x_millesimae       = _millesimae(x);
    o.z_millesimae       = _millesimae(z);
    o.radius_millesimae  = _millesimae(radius);
    redde o;
}

/* ostia loci "clearing" ponere et volumen inspici facere */
interior vacuum
_ostia_pone (
          CredoContextus* c,
                   Orbis* w,
    constans MundusOstium* ostia,
                     i32  numerus)
{
    CREDO_VERUM (mundus_ostia_ponere(w->volumen, _ch(c, "clearing"),
        ostia, numerus));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
}

/* capsa signi ut probatio eam computat: punctum (x, y +
 * altitudo signi, z) proiectum, minus origo quadri, in spatio
 * radicis; NON coacta */
interior Fines
_signum_speratum_alti (
    Orbis* w,
      f32  x,
      f32  y,
      f32  z,
      i32  altitudo_lateris)
{
    Fines f;
      s32 puncti_x  = ZEPHYRUM;
      s32 puncti_y  = ZEPHYRUM;
      s32 origo_x   = ZEPHYRUM;
      s32 origo_y   = ZEPHYRUM;

    mundus_pixelum_puncti(stereometria_vector(x,
        y + MUNDUS_LATUS_SIGNI_ALTITUDO, z), &puncti_x, &puncti_y);
    (vacuum)mundus_quadri_origo(&w->m.lusor.mundus, ZEPHYRUM, LATITUDO,
        altitudo_lateris - CAPUT_LATERIS, &origo_x, &origo_y);
    f.x         = puncti_x - origo_x - SIGNI_LATITUDO / II;
    f.y         = CAPUT_LATERIS + puncti_y - origo_y - SIGNI_ALTITUDO;
    f.latitudo  = SIGNI_LATITUDO;
    f.altitudo  = SIGNI_ALTITUDO;
    redde f;
}

interior Fines
_signum_speratum (
    Orbis* w,
      f32  x,
      f32  y,
      f32  z)
{
    redde _signum_speratum_alti(w, x, y, z, ALTITUDO);
}

/* capsa ad marginem picturae coacta (ut latus facit) */
interior Fines
_coacta (
    Fines f)
{
    si (f.x + SIGNI_LATITUDO > LATITUDO)
    {
        f.x = LATITUDO - SIGNI_LATITUDO;
    }
    si (f.y + SIGNI_ALTITUDO > ALTITUDO)
    {
        f.y = ALTITUDO - SIGNI_ALTITUDO;
    }
    si (f.x < ZEPHYRUM)
    {
        f.x = ZEPHYRUM;
    }
    si (f.y < CAPUT_LATERIS)
    {
        f.y = CAPUT_LATERIS;
    }
    redde f;
}

interior b32
_fines_pares (
    Fines a,
    Fines b)
{
    redde a.x == b.x && a.y == b.y && a.latitudo == b.latitudo
        && a.altitudo == b.altitudo;
}

/* mandata signi picta: rectangulum impletum et limbus his finibus,
 * textus "[E]" intra limbum */
interior b32
_signum_pictum (
    CredoContextus* c,
             Orbis* w,
             Fines  f)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  b32  fundus = FALSUM;
                  b32  limbus = FALSUM;
                  b32  textus = FALSUM;
                  i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (   x->genus == MANDATUM_RECTANGULUM
            && _fines_pares(x->fines, f))
        {
            si (x->impletum)
            {
                fundus = VERUM;
            }
            alioquin
            {
                limbus = VERUM;
            }
        }
        si (   x->genus   == MANDATUM_TEXTUS
            && chorda_aequalis_literis(x->textus, MUNDUS_LATUS_SIGNUM)
            && x->fines.x == f.x + MUNDUS_LATUS_SIGNI_LIMBUS
            && x->fines.y == f.y + MUNDUS_LATUS_SIGNI_LIMBUS)
        {
            /* textus POST fundum pingitur */
            textus = fundus;
        }
    }
    redde fundus && limbus && textus;
}

interior f32
_distantia (
    Orbis* w,
      f32  x,
      f32  z)
{
    f32 spatium_x = w->m.lusor.corpus.x - x;
    f32 spatium_z = w->m.lusor.corpus.z - z;

    redde (f32)sqrt((f64)(spatium_x * spatium_x
        + spatium_z * spatium_z));
}

interior vacuum
_sectio_ostia (
    CredoContextus* c)
{
            Orbis* w = _orbem(c, _volumen(c, "mundus_ostia", VERUM, II),
                LATITUDO, ALTITUDO);
     MundusOstium  o[II];
        Componens* area;
            Fines  f;
            Fines  prior;
            Fines  speratum;
              f32  x0;
              f32  z0;
              f32  y0  = 0.0f;
              f32  ostii_x;
              f32  ostii_z;
              i32  k;
              i32  propinqua  = ZEPHYRUM;
              i32  remota     = ZEPHYRUM;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum && _quadrum(w) != NIHIL);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    /* nulla ostia: nullum signum */
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    CREDO_VERUM (_nodus(w, "ostium", c->piscina) == NIHIL);
    CREDO_FALSUM (mundus_latus_signum(NIHIL, &f));
    /* ostium remotum (III unitates, radius 1.5): lectum, non
     * propinquum */
    o[ZEPHYRUM] = _ostium(c, "hut-door", x0 + 3.0f, z0, 1.5f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostia != NIHIL);
    CREDO_AEQUALIS_I32 (xar_numerus(w->m.ostia), I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    /* ostium propinquum (I unitas): signum ubi punctum proiectum
     * est. Ostia SOLA mutata (locus idem) leguntur */
    ostii_x      = x0 + 1.0f;
    ostii_z      = z0;
    o[ZEPHYRUM]  = _ostium(c, "hut-door", ostii_x, ostii_z, 1.5f);
    _ostia_pone(c, w, o, I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, ostii_x, ostii_z,
        &y0));
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    speratum = _signum_speratum(w, ostii_x, y0, ostii_z);
    CREDO_AEQUALIS_S32 (f.x, speratum.x);
    CREDO_AEQUALIS_S32 (f.y, speratum.y);
    CREDO_AEQUALIS_I32 ((i32)f.latitudo, SIGNI_LATITUDO);
    CREDO_AEQUALIS_I32 ((i32)f.altitudo, SIGNI_ALTITUDO);
    /* supra et dextrorsum a persona (medio picturae) */
    CREDO_VERUM (f.y + (s32)f.altitudo < CAPUT_LATERIS
        + (ALTITUDO - CAPUT_LATERIS) / II);
    CREDO_VERUM (_signum_pictum(c, w, f));
    area = _nodus(w, "ostium", c->piscina);
    CREDO_NECESSE (area != NIHIL);
    CREDO_VERUM (_fines_pares(area->fines, f));
    /* ambulat: signum in MUNDO fixum - in schirmo cum origine
     * quadri movetur; propinquum iff distantia <= radius, gradu
     * quoque */
    prior = f;
    _premere(w, 'd');
    per (k = ZEPHYRUM; k < CC && remota < V; k++)
    {
        (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
        si (_distantia(w, ostii_x, ostii_z) <= 1.5f)
        {
            propinqua++;
            CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
            CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
            speratum = _signum_speratum(w, ostii_x, y0, ostii_z);
            CREDO_VERUM (_fines_pares(f, speratum));
            CREDO_VERUM (_signum_pictum(c, w, f));
        }
        alioquin
        {
            remota++;
            CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
            CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
            CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
            CREDO_VERUM (_nodus(w, "ostium", c->piscina) == NIHIL);
        }
    }
    _solvere(w, 'd');
    CREDO_VERUM (propinqua >= III);
    CREDO_AEQUALIS_I32 (remota, V);
    /* dum propinquum erat, capsa in schirmo mota est */
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 1.0f);
    (vacuum)prior;
    _finire(w);
}

interior vacuum
_sectio_ostia_plura (
    CredoContextus* c)
{
           Orbis* w = _orbem(c, _volumen(c, "mundus_ostia2", VERUM,
               II), LATITUDO, ALTITUDO);
    MundusOstium o[III];
           Fines f;
           Fines prior;
             f32 x0;
             f32 z0;
             f32 y0 = 0.0f;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    /* duo in radio: proximum vincit, quocumque ordine */
    o[ZEPHYRUM]  = _ostium(c, "longe", x0 + 1.25f, z0, 2.0f);
    o[I]         = _ostium(c, "prope", x0, z0 + 0.5f, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, I);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, x0, z0 + 0.5f,
        &y0));
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (_fines_pares(f, _signum_speratum(w, x0, y0,
        z0 + 0.5f)));
    prior        = f;
    o[ZEPHYRUM]  = _ostium(c, "prope", x0, z0 + 0.5f, 2.0f);
    o[I]         = _ostium(c, "longe", x0 + 1.25f, z0, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (_fines_pares(f, prior));
    /* proximum cuius radius non attingit non numeratur: remotius
     * cuius radius attingit vincit */
    o[ZEPHYRUM]  = _ostium(c, "prope", x0, z0 + 0.75f, 0.5f);
    o[I]         = _ostium(c, "longe", x0 + 1.25f, z0, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, I);
    /* paria (unitas una utrimque): prius in indice */
    o[ZEPHYRUM]  = _ostium(c, "sinistrum", x0 - 1.0f, z0, 2.0f);
    o[I]         = _ostium(c, "dextrum", x0 + 1.0f, z0, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    o[ZEPHYRUM]  = _ostium(c, "dextrum", x0 + 1.0f, z0, 2.0f);
    o[I]         = _ostium(c, "sinistrum", x0 - 1.0f, z0, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (_fines_pares(f, _signum_speratum(w, x0 + 1.0f, y0,
        z0)));
    /* in margine ipso radii: propinquum (non plus radio) */
    o[ZEPHYRUM] = _ostium(c, "margo", x0 + 1.0f, z0, 1.0f);
    _ostia_pone(c, w, o, I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    /* index vacuus: signum abit; index ex memoria non legitur */
    _ostia_pone(c, w, NIHIL, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    /* ostia loci ALTERIUS non leguntur */
    o[ZEPHYRUM] = _ostium(c, "alibi", x0, z0, 2.0f);
    CREDO_VERUM (mundus_ostia_ponere(w->volumen, _ch(c, "cave"), o,
        I));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    _finire(w);
}

interior vacuum
_sectio_ostia_margo (
    CredoContextus* c)
{
           Orbis* w = _orbem(c, _volumen(c, "mundus_ostia3", VERUM,
               II), LATITUDO, ALTITUDO);
    MundusOstium o[I];
           Fines f;
           Fines speratum;
             f32 x0;
             f32 z0;
             f32 y0 = 0.0f;
             i32 k;
             b32 sinister  = FALSUM;
             b32 dexter    = FALSUM;
    /* directiones mundi: in schirmo dextrorsum, sinistrorsum,
     * sursum, deorsum */
    hic_manens constans f32 DIRECTIONES[IV][II] = {
        { 5.5f, 5.5f }, { -5.5f, -5.5f }, { 5.5f, -5.5f },
        { -5.5f, 5.5f }
    };

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 ostii_x = x0 + DIRECTIONES[k][ZEPHYRUM];
        f32 ostii_z = z0 + DIRECTIONES[k][I];
        s32 x_coactum;
        s32 y_coactum;

        /* radius maximus, punctum extra picturam */
        o[ZEPHYRUM] = _ostium(c, "procul", ostii_x, ostii_z, 8.0f);
        _ostia_pone(c, w, o, I);
        CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
        CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, ostii_x,
            ostii_z, &y0));
        speratum  = _signum_speratum(w, ostii_x, y0, ostii_z);
        sinister  = sinister || speratum.x < ZEPHYRUM;
        dexter    = dexter || speratum.x + SIGNI_LATITUDO > LATITUDO;
        CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
        x_coactum = speratum.x < ZEPHYRUM ? ZEPHYRUM
            : speratum.x + SIGNI_LATITUDO > LATITUDO
                ? LATITUDO - SIGNI_LATITUDO : speratum.x;
        y_coactum = speratum.y < CAPUT_LATERIS ? CAPUT_LATERIS
            : speratum.y + SIGNI_ALTITUDO > ALTITUDO
                ? ALTITUDO - SIGNI_ALTITUDO : speratum.y;
        CREDO_AEQUALIS_S32 (f.x, x_coactum);
        CREDO_AEQUALIS_S32 (f.y, y_coactum);
        CREDO_AEQUALIS_I32 ((i32)f.latitudo, SIGNI_LATITUDO);
        CREDO_AEQUALIS_I32 ((i32)f.altitudo, SIGNI_ALTITUDO);
        CREDO_VERUM (_signum_pictum(c, w, f));
    }
    /* puncta vere extra picturam ceciderunt: sinistrorsum et
     * dextrorsum */
    CREDO_VERUM (sinister);
    CREDO_VERUM (dexter);
    _finire(w);
    /* margines imus et summus: latus humile (visus inclinatus
     * puncta supra et infra comprimit - in latere alto intra
     * picturam manent) */
    w = _orbem(c, _volumen(c, "mundus_ostia3b", VERUM, II), LATITUDO,
        C);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    /* deorsum in schirmo = -x +z in mundo; sursum = +x -z */
    o[ZEPHYRUM] = _ostium(c, "infra", x0 - 5.5f, z0 + 5.5f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, x0 - 5.5f,
        z0 + 5.5f, &y0));
    speratum = _signum_speratum_alti(w, x0 - 5.5f, y0, z0 + 5.5f, C);
    CREDO_VERUM (speratum.y + SIGNI_ALTITUDO > C);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_AEQUALIS_S32 (f.y, C - SIGNI_ALTITUDO);
    CREDO_AEQUALIS_S32 (f.x, speratum.x);
    o[ZEPHYRUM] = _ostium(c, "supra", x0 + 5.5f, z0 - 5.5f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, x0 + 5.5f,
        z0 - 5.5f, &y0));
    speratum = _signum_speratum_alti(w, x0 + 5.5f, y0, z0 - 5.5f, C);
    CREDO_VERUM (speratum.y < CAPUT_LATERIS);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_AEQUALIS_S32 (f.y, CAPUT_LATERIS);
    CREDO_AEQUALIS_S32 (f.x, speratum.x);
    _finire(w);
}

/* volumen cum loco FICTO (mundus_locus_fictus.h) et personis duabus */
interior Volumen*
_volumen_fictum (
        CredoContextus* c,
    constans character* praefixum)
{
    Volumen* v = _volumen(c, praefixum, FALSUM, II);
     chorda  octeti = statua_glb_scribere(loci_ficti_locus(c), NIHIL,
         c->piscina);

    si (v && octeti.datum)
    {
        (vacuum)statuae_addere_generis(v, _ch(c, "clearing"), octeti,
            STATUAE_GENUS_LOCUS);
    }
    redde v;
}

interior vacuum
_sectio_ostia_altitudo (
    CredoContextus* c)
{
           Orbis* w = _orbem(c, _volumen_fictum(c, "mundus_ostia4"),
               LATITUDO, ALTITUDO);
    MundusOstium o[I];
           Fines f;
             f32 y = 0.0f;
             f32 lx;
             f32 lz;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum && _quadrum(w) != NIHIL);
    /* ostium in suggesto superiore (y 4), persona infra: signum in
     * altitudine SOLI OSTII, non personae */
    lx = w->m.lusor.corpus.x
        < 8.0f ? 8.5f : w->m.lusor.corpus.x;
    lz           = w->m.lusor.corpus.z;
    o[ZEPHYRUM]  = _ostium(c, "ledge", lx, lz, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, lx, lz, &y));
    CREDO_F32_PROXIMUS (y, 4.0f, 0.001f);
    CREDO_VERUM (w->m.lusor.corpus.y < 3.0f);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (_fines_pares(f, _coacta(_signum_speratum(w, lx, y,
        lz))));
    CREDO_FALSUM (_fines_pares(f, _coacta(_signum_speratum(w, lx,
        w->m.lusor.corpus.y, lz))));
    /* ostium in saxo solido (ubi solum gressibile non est):
     * altitudo PERSONAE */
    o[ZEPHYRUM] = _ostium(c, "rock", 5.5f, 1.5f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    CREDO_FALSUM (mundus_solum_altitudo(w->m.solum, 5.5f, 1.5f, &y));
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (_fines_pares(f, _coacta(_signum_speratum(w, 5.5f,
        w->m.lusor.corpus.y, 1.5f))));
    _finire(w);
}

interior vacuum
_sectio_ostia_vacua (
    CredoContextus* c)
{
           Orbis* w;
         Volumen* v;
    MundusOstium  o[II];
           Fines  f;
             f32  x0;
             f32  z0;

    /* sine personis: ostium in volumine, signum nullum */
    w = _orbem(c, _volumen(c, "mundus_ostia5", VERUM, ZEPHYRUM),
        LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    o[ZEPHYRUM] = _ostium(c, "hut-door", 27.0f, 29.0f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    CREDO_VERUM (_nodus(w, "ostium", c->piscina) == NIHIL);
    _finire(w);
    /* sine volumine: nihil ruit */
    w = _orbem(c, NIHIL, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    _finire(w);
    /* locus sine solo gressibili (persona nusquam posita): ostium
     * circa originem lectum, numquam propinquum */
    v = _volumen(c, "mundus_ostia7", FALSUM, I);
    CREDO_NECESSE (v != NIHIL);
    CREDO_VERUM (statuae_addere_generis(v, _ch(c, "clearing"),
        filum_legere_totum(VIA_FUNGI, c->piscina),
        STATUAE_GENUS_LOCUS));
    w = _orbem(c, v, LATITUDO, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_FALSUM (w->m.lusor.positum);
    o[ZEPHYRUM] = _ostium(c, "hut-door", 0.0f, 0.0f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostia != NIHIL);
    CREDO_AEQUALIS_I32 (xar_numerus(w->m.ostia), I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    _finire(w);
    /* locus substitutus dum ostium SECUNDUM propinquum est, et index
     * simul brevior factus: index vetus non manet */
    w = _orbem(c, _volumen(c, "mundus_ostia6", VERUM, II), LATITUDO,
        ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0           = w->m.lusor.corpus.x;
    z0           = w->m.lusor.corpus.z;
    o[ZEPHYRUM]  = _ostium(c, "longe", x0 + 6.0f, z0, 1.0f);
    o[I]         = _ostium(c, "prope", x0 + 0.5f, z0, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, I);
    CREDO_VERUM (statuae_addere_generis(w->volumen, _ch(c, "clearing"),
        statua_glb_scribere(loci_ficti_locus(c), NIHIL, c->piscina),
        STATUAE_GENUS_LOCUS));
    o[ZEPHYRUM] = _ostium(c, "ledge", 10.0f, 4.0f, 8.0f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.lusor.positum);
    CREDO_AEQUALIS_I32 (xar_numerus(w->m.ostia), I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_VERUM (mundus_latus_signum(&w->m, &f));
    /* locus sine ostiis: nullum */
    _ostia_pone(c, w, NIHIL, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_FALSUM (mundus_latus_signum(&w->m, &f));
    _finire(w);
}


/* ==================================================
 * Intrare et exire (ostium-plan T4)
 * ================================================== */

interior chorda
_fons_plagularum (
    constans character* directorium,
                chorda  titulus,
               Piscina* piscina)
{
    character via[CXXVIII];
       chorda vacua;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    (vacuum)sprintf(via, "%s/%.*s.stml", directorium,
        (integer)titulus.mensura,
        (constans character*)titulus.datum);
    si (!filum_existit(via))
    {
        redde vacua;
    }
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

/* casa composita: prospectus[0] hut-hearth, [1] hut-door */
interior ScaenaFructus
_casa (
    CredoContextus* c)
{
    redde scaena_struere(filum_legere_totum(VIA_CASAE, c->piscina),
        _fons_picturarum, _fons_partium, NIHIL, c->piscina);
}

/* casam in volumen addere */
interior b32
_casam_addere (
    CredoContextus* c,
           Volumen* v)
{
    ScaenaFructus f = _casa(c);
              i32 k;

    si (!v || !f.successus || f.numerus != II)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < f.numerus; k++)
    {
        si (!scaena_addere(v, f.prospectus[k].titulus,
            scaena_scribere(&f.prospectus[k], c->piscina)))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

nomen structura {
    constans character* titulus;
    constans character* valor;
} ParProbae;

interior vacuum
_campum_pone (
              StmlNodus* radix,
                Piscina* p,
    InternamentumChorda* in,
                 vacuum* ctx)
{
    ParProbae* par = (ParProbae*)ctx;

    si (!par->valor)
    {
        (vacuum)insula_attributum_tollere(radix, par->titulus);
        redde;
    }
    insula_attributum_ponere(radix, p, in, par->titulus, par->valor);
}

/* campum rami scribere ut latus ipsum faceret; NIHIL tollit */
interior b32
_campum_scribe (
        CredoContextus* c,
                 Orbis* w,
    constans character* titulus,
    constans character* valor)
{
    ParProbae par;
       chorda prior = w->repo->scriptor;
          b32 ok;

    par.titulus  = titulus;
    par.valor    = valor;
    insula_scriptorem_ponere(w->repo, _ch(c, "mundus.agere"));
    ok = mutare_ramum(&w->m.ramus, _campum_pone, &par);
    insula_scriptorem_ponere(w->repo, prior);
    redde ok;
}

/* latus dimittere et in ramo eodem iterum montare (vicus
 * restitutus) */
interior b32
_iterum_montare (
    CredoContextus* c,
             Orbis* w)
{
    MundusLatusPorta  porta;
               Motus* motus;

    mundus_latus_dimittere(&w->m);
    porta.nunc  = _nunc;
    porta.ctx   = w;
    si (!mundus_latus_montare(&w->m, c->piscina, w->intern, w->volumen,
        w->repo, "m1", &porta, LATITUDO_SCAENAE, ALTITUDO, NIHIL))
    {
        redde FALSUM;
    }
    w->d = dispensator_creare(c->piscina, w->intern, w->repo,
        w->m.actiones, mundus_latus_componere, &w->m, CCC);
    si (!w->d)
    {
        redde FALSUM;
    }
    motus         = dispensator_motus(w->d);
    motus->ramus  = w->m.ramus;
    dispensator_recomponere(w->d);
    redde VERUM;
}

/* ictus muris in puncto radicis */
interior vacuum
_ictus_botonis (
           Orbis* w,
             s32  x,
             s32  y,
    mus_botton_t  botton)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus             = EVENTUS_MUS_DEPRESSUS;
    e.datum.mus.x       = x;
    e.datum.mus.y       = y;
    e.datum.mus.botton  = botton;
    dispensator_tractare(w->d, &e);
    dispensator_recomponere(w->d);
}

/* ictus sinister in puncto radicis */
interior vacuum
_ictus_in (
    Orbis* w,
      s32  x,
      s32  y)
{
    _ictus_botonis(w, x, y, MUS_SINISTER);
}

/* ictus in pixelo INTERIORE regionis rei 'titulus' prospectus 'p'
 * (pictura scaenae in area "pictura") */
interior b32
_rem_icere (
                        Orbis* w,
    constans ScaenaProspectus* p,
           constans character* titulus,
                      Piscina* piscina)
{
    Componens* n        = _nodus(w, "pictura", piscina);
          i32  dominus  = ZEPHYRUM;
          s32  x;
          s32  y;
          i32  k;

    per (k = ZEPHYRUM; k < p->rerum; k++)
    {
        si (chorda_aequalis_literis(p->res[k].titulus, titulus))
        {
            dominus = k + I;
        }
    }
    si (!n || dominus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (y = I; y < GRAPHIS_ALTITUDO - I; y++)
    {
        per (x = I; x < GRAPHIS_LATITUDO - I; x++)
        {
            constans i8* d = p->domini + y * GRAPHIS_LATITUDO + x;

            si (   d[ZEPHYRUM] == dominus && d[-I] == dominus
                && d[I] == dominus && d[-GRAPHIS_LATITUDO] == dominus
                && d[GRAPHIS_LATITUDO] == dominus)
            {
                _ictus_in(w, n->fines.x + x, n->fines.y + y);
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_reditus (
    Orbis* w)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus                  = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.clavis    = CLAVIS_REDITUS;
    e.datum.clavis.producta  = XIII;
    dispensator_tractare(w->d, &e);
    dispensator_recomponere(w->d);
}

/* distantia minima a (x, z) ad centrum cellae in qua corpus stare
 * potest, intra radium (vi bruta); negativa si nulla */
interior f32
_proxima_distantia (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius)
{
    f32 cella    = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    f32 optimum  = -1.0f;
    i32 i;
    i32 j;

    per (j = ZEPHYRUM; j < s->altitudo; j++)
    {
        per (i = ZEPHYRUM; i < s->latitudo; i++)
        {
            f32 medium_x = s->origo_x + ((f32)i + 0.5f) * cella;
            f32 medium_z = s->origo_z + ((f32)j + 0.5f) * cella;
            f32 spatium    = (f32)sqrt((f64)((medium_x - x)
                * (medium_x - x) + (medium_z - z) * (medium_z - z)));

            si (   spatium <= radius
                && mundus_solum_stare(s, medium_x, medium_z,
                       MUNDUS_CORPORIS_RADIUS)
                && (optimum < 0.0f || spatium < optimum))
            {
                optimum = spatium;
            }
        }
    }
    redde optimum;
}

/* corpus in centro cellae stat? */
interior b32
_in_centro_cellae (
    Orbis* w)
{
    f32 cella   = 1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    f32 pars_x  = (w->m.lusor.corpus.x - w->m.solum->origo_x) / cella;
    f32 pars_z  = (w->m.lusor.corpus.z - w->m.solum->origo_z) / cella;

    pars_x -= (f32)floor((f64)pars_x);
    pars_z -= (f32)floor((f64)pars_z);
    redde fabs((f64)pars_x - 0.5) < 0.001
        && fabs((f64)pars_z - 0.5) < 0.001;
}

/* latus foris est: campi vacui, areae mundi, nulla scaenae */
interior vacuum
_foris_probare (
    CredoContextus* c,
             Orbis* w)
{
    CREDO_FALSUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", NIHIL));
    CREDO_VERUM (_campus(w, "tactum", NIHIL));
    CREDO_VERUM (_campus(w, "ostium", NIHIL));
    CREDO_VERUM (_nodus(w, "humus", c->piscina) != NIHIL);
    CREDO_VERUM (_nodus(w, "sagitta_prior", c->piscina) != NIHIL);
    CREDO_VERUM (mundus_latus_imago_fons(w->m.scaenae_titulus, &w->m)
        == NIHIL);
}

/* persona ad ostium (ostii_x, ostii_z) reddita: in centro cellae
 * gressibilis ostio PROXIMAE, quiescens */
interior vacuum
_ad_ostium_probare (
    CredoContextus* c,
             Orbis* w,
               f32  ostii_x,
               f32  ostii_z,
               f32  radius)
{
    f32 speratum = _proxima_distantia(w->m.solum, ostii_x, ostii_z,
        radius);

    CREDO_VERUM (speratum >= 0.0f);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_F32_PROXIMUS (_distantia(w, ostii_x, ostii_z), speratum,
        0.0005f);
    CREDO_VERUM (_in_centro_cellae(w));
    CREDO_VERUM (mundus_solum_stare(w->m.solum, w->m.lusor.corpus.x,
        w->m.lusor.corpus.z, w->m.lusor.corpus.radius));
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    CREDO_FALSUM (w->m.lusor.corpus.intendit);
    CREDO_FALSUM (w->m.lusor.tentae[ZEPHYRUM] || w->m.lusor.tentae[I]
        || w->m.lusor.tentae[II] || w->m.lusor.tentae[III]);
    (vacuum)c;
}

interior vacuum
_sectio_intrare (
    CredoContextus* c)
{
              Volumen* v = _volumen(c, "mundus_intrare", VERUM, II);
                Orbis* w;
        ScaenaFructus  casa = _casa(c);
     ScaenaProspectus* focus;
     ScaenaProspectus* ianua;
         MundusOstium  o[I];
       constans Imago* im;
            character  speratum[LXXX];
                  f32  x0;
                  f32  z0;
                  f32  ostii_x;
                  f32  ostii_z;
                  f32  x1;
                  f32  z1;
                  f32  facies;
                  f32  tempus;
                  i32  k;

    CREDO_NECESSE (_casam_addere(c, v));
    CREDO_NECESSE (casa.successus && casa.numerus == II);
    focus  = &casa.prospectus[ZEPHYRUM];
    ianua  = &casa.prospectus[I];
    w      = _orbem(c, v, LATITUDO_SCAENAE, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum && _quadrum(w) != NIHIL);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _foris_probare(c, w);
    /* E sine ostiis et cum ostio remoto: nihil */
    _premere(w, 'e');
    _solvere(w, 'e');
    _foris_probare(c, w);
    o[ZEPHYRUM] = _ostium(c, "hut-door", x0 + 4.0f, z0, 1.5f);
    _ostia_pone(c, w, o, I);
    _premere(w, 'e');
    _solvere(w, 'e');
    _foris_probare(c, w);
    /* ostium propinquum; W TENTA dum E premitur (plan, focus 5) */
    ostii_x      = x0 + 1.0f;
    ostii_z      = z0 + 0.3f;
    o[ZEPHYRUM]  = _ostium(c, "hut-door", ostii_x, ostii_z, 1.5f);
    _ostia_pone(c, w, o, I);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    _premere(w, 'w');
    _pulsus_multi(w, II);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    facies = w->m.lusor.corpus.facies;
    /* E cum modificante non intrat */
    _clavis_eventus(w, 'e', VERUM, MOD_IMPERIUM);
    _foris_probare(c, w);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", "hut-door"));
    CREDO_VERUM (_campus(w, "tactum", NIHIL));
    sprintf(speratum, "%d %d %d", (integer)_millesimae(ostii_x),
        (integer)_millesimae(ostii_z), MD);
    CREDO_VERUM (_campus(w, "ostium", speratum));
    /* claves purgatae, mundus stat, pulsus rari */
    CREDO_FALSUM (w->m.lusor.tentae[ZEPHYRUM] || w->m.lusor.tentae[I]
        || w->m.lusor.tentae[II] || w->m.lusor.tentae[III]);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    x1      = w->m.lusor.corpus.x;
    z1      = w->m.lusor.corpus.z;
    tempus  = w->m.lusor.corpus.tempus_motus;
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x1, 0.00001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z1, 0.00001f);
    /* mundus non promovetur: persona in medio passu haeret */
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.tempus_motus, tempus,
        0.00001f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _solvere(w, 'w');
    _solvere(w, 'e');
    /* intus: scaena ostenditur, mundi partes absunt */
    CREDO_VERUM (_textus_pictus(c, w, "The other end of the room."));
    CREDO_VERUM (_textus_pictus(c, w, "hut-door"));
    CREDO_FALSUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    CREDO_FALSUM (_textus_pictus(c, w, "2/2"));
    CREDO_FALSUM (_textus_pictus(c, w, "mushroom man"));
    CREDO_FALSUM (_textus_pictus(c, w, "atkinson"));
    CREDO_VERUM (_nodus(w, "humus", c->piscina) == NIHIL);
    CREDO_VERUM (_nodus(w, "sagitta_prior", c->piscina) == NIHIL);
    CREDO_VERUM (_nodus(w, "sagitta_proxima", c->piscina) == NIHIL);
    CREDO_VERUM (_nodus(w, "ostium", c->piscina) == NIHIL);
    CREDO_NECESSE (_nodus(w, "pictura", c->piscina) != NIHIL);
    CREDO_AEQUALIS_I32 ((i32)_nodus(w, "pictura", c->piscina)
        ->fines.altitudo, GRAPHIS_ALTITUDO);
    im = mundus_latus_imago_fons(w->m.scaenae_titulus, &w->m);
    CREDO_NECESSE (im != NIHIL);
    CREDO_AEQUALIS_I32 (im->latitudo, GRAPHIS_LATITUDO);
    CREDO_AEQUALIS_I32 (im->altitudo, GRAPHIS_ALTITUDO);
    CREDO_VERUM (_imago_picta(c, w));
    CREDO_VERUM (chorda_aequalis_literis(mundus_latus_titulus(&w->m,
        c->piscina), "hut-door"));
    /* W A S D, g, [ ] intus mortuae */
    _premere(w, 'd');
    CREDO_FALSUM (w->m.lusor.tentae[MUNDUS_LUSOR_DEXTRUM]);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x1, 0.00001f);
    _solvere(w, 'd');
    _premere(w, 'g');
    CREDO_VERUM (_campus(w, "humus", NIHIL));
    _premere(w, ']');
    _premere(w, '[');
    CREDO_VERUM (_campus(w, "persona", NIHIL));
    CREDO_VERUM (_campus(w, "prospectus", "hut-door"));
    /* E in scaena bona nihil agit */
    _premere(w, 'e');
    CREDO_VERUM (mundus_latus_intus(&w->m));
    /* res tacta: textus, campus scriptore lateris */
    CREDO_VERUM (_rem_icere(w, ianua, "coat", c->piscina));
    CREDO_VERUM (_campus(w, "tactum", "hut-door/coat"));
    CREDO_VERUM (_textus_pictus(c, w, "Heavy wool"));
    /* exitus inter prospectus */
    CREDO_VERUM (_rem_icere(w, ianua, "turn", c->piscina));
    CREDO_VERUM (_campus(w, "prospectus", "hut-hearth"));
    CREDO_VERUM (_textus_pictus(c, w, "A low room of logs"));
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_rem_icere(w, focus, "turn", c->piscina));
    CREDO_VERUM (_campus(w, "prospectus", "hut-door"));
    /* W iterum pressa intus (clavis adhuc tenta iterat): post
     * exitum non ambulat */
    _premere(w, 'w');
    /* exitus "mundus": foris, ad ostium, facies ut ante */
    CREDO_VERUM (_rem_icere(w, ianua, "door", c->piscina));
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 1.5f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.facies, facies, 0.0001f);
    /* non ubi intravit (ibi ambulabat) */
    CREDO_VERUM (_distantia(w, x1, z1) > 0.3f);
    /* signum statim redit, quadrum mundi quoque */
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_VERUM (_textus_pictus(c, w, MUNDUS_LATUS_SIGNUM));
    CREDO_VERUM (_textus_pictus(c, w, "mushroom man"));
    CREDO_FALSUM (_textus_pictus(c, w, "The other end of the room."));
    CREDO_VERUM (chorda_aequalis_literis(mundus_latus_titulus(&w->m,
        c->piscina), "mushroom man"));
    x1 = w->m.lusor.corpus.x;
    z1 = w->m.lusor.corpus.z;
    _pulsus_multi(w, X);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x1, 0.00001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z1, 0.00001f);
    CREDO_FALSUM (w->m.lusor.corpus.movetur);
    /* foris W iterum ambulat */
    _premere(w, 'w');
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.corpus.movetur);
    _solvere(w, 'w');
    _pulsus_multi(w, III);
    CREDO_NECESSE (w->m.ostium_propinquum == ZEPHYRUM);
    /* ictus in signo intrat; tactum prius vacatur */
    CREDO_NECESSE (_nodus(w, "ostium", c->piscina) != NIHIL);
    _ictus(w, "ostium", c->piscina);
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", "hut-door"));
    CREDO_VERUM (_campus(w, "tactum", NIHIL));
    CREDO_FALSUM (_textus_pictus(c, w, "Heavy wool"));
    /* res sub indice (ianua, modo icta) non manet */
    CREDO_AEQUALIS_I32 (w->m.scaena.super, ZEPHYRUM);
    /* clavibus exit: j usque ad "door", Enter */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        _premere(w, 'j');
        si (   w->m.scaena.super > ZEPHYRUM
            && chorda_aequalis_literis(ianua->res[w->m.scaena.super
                - I].titulus, "door"))
        {
            frange;
        }
    }
    CREDO_NECESSE (k < VIII);
    _reditus(w);
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 1.5f);
    _finire(w);
}

interior vacuum
_sectio_restitutio (
    CredoContextus* c)
{
          Volumen* v = _volumen(c, "mundus_restitutio", VERUM, II);
            Orbis* w;
    ScaenaFructus  casa = _casa(c);
     MundusOstium  o[II];
        character  campus[LXXX];
              f32  x0;
              f32  z0;
              f32  ostii_x;
              f32  ostii_z;
              f32  extra_x;
              f32  initii_x = 0.0f;
              f32  initii_z = 0.0f;

    CREDO_NECESSE (_casam_addere(c, v));
    CREDO_NECESSE (casa.successus && casa.numerus == II);
    w = _orbem(c, v, LATITUDO_SCAENAE, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0       = w->m.lusor.corpus.x;
    z0       = w->m.lusor.corpus.z;
    ostii_x  = x0 - 1.1f;
    ostii_z  = z0 + 0.6f;
    /* ostium SECUNDUM propinquum: scaena et punctum eius */
    o[ZEPHYRUM]  = _ostium(c, "longe", x0 + 6.0f, z0, 1.0f);
    o[I]         = _ostium(c, "hut-door", ostii_x, ostii_z, 2.0f);
    _ostia_pone(c, w, o, II);
    CREDO_NECESSE (w->m.ostium_propinquum == I);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", "hut-door"));
    /* vicus restitutus: latus intus incipit, scaena ostenditur */
    CREDO_NECESSE (_iterum_montare(c, w));
    CREDO_VERUM (mundus_latus_intus(&w->m));
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_textus_pictus(c, w, "The other end of the room."));
    CREDO_VERUM (mundus_latus_imago_fons(w->m.scaenae_titulus, &w->m)
        != NIHIL);
    /* quadrum mundi intus non fit */
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_VERUM (_nodus(w, "humus", c->piscina) == NIHIL);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    /* exitus post restitutionem: ad ostium, non ad initium */
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 2.0f);
    CREDO_VERUM (_distantia(w, x0, z0) > 0.5f);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    /* 'ostium' illegibile aut extra locum: initium loci */
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", "ibi 12 x"));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    /* ad ostium redire: a tenta */
    _premere(w, 'a');
    _pulsus_multi(w, VI);
    _solvere(w, 'a');
    _pulsus_multi(w, II);
    CREDO_NECESSE (w->m.ostium_propinquum == I);
    CREDO_VERUM (_distantia(w, x0, z0) > 0.5f);
    /* numeri tres boni cum cauda: illegibile, initium */
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    sprintf(campus, "%d %d 2000 x", (integer)_millesimae(ostii_x),
        (integer)_millesimae(ostii_z));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", campus));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    /* RADIUS campi valet: punctum unitate extra marginem loci -
     * radio 0.5 nulla cella (initium), radio III cella marginis */
    extra_x = w->m.solum->origo_x - 1.0f;
    CREDO_NECESSE (_proxima_distantia(w->m.solum, extra_x, z0, 0.5f)
        < 0.0f);
    CREDO_NECESSE (_proxima_distantia(w->m.solum, extra_x, z0, 3.0f)
        > 0.0f);
    CREDO_NECESSE (_campum_scribe(c, w, "prospectus", "hut-door"));
    sprintf(campus, "%d %d 500", (integer)_millesimae(extra_x),
        (integer)_millesimae(z0));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", campus));
    dispensator_recomponere(w->d);
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    CREDO_NECESSE (_campum_scribe(c, w, "prospectus", "hut-door"));
    sprintf(campus, "%d %d 3000", (integer)_millesimae(extra_x),
        (integer)_millesimae(z0));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", campus));
    dispensator_recomponere(w->d);
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, (f32)_millesimae(extra_x) / 1000.0f,
        (f32)_millesimae(z0) / 1000.0f, 3.0f);
    CREDO_VERUM (_distantia(w, x0, z0) > 3.0f);
    /* radius immanis (campus corruptus): cella proxima tamen, sine
     * mora */
    CREDO_NECESSE (_campum_scribe(c, w, "prospectus", "hut-door"));
    sprintf(campus, "%d %d 2000000000", (integer)_millesimae(ostii_x),
        (integer)_millesimae(ostii_z));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", campus));
    dispensator_recomponere(w->d);
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 2.0f);
    CREDO_NECESSE (w->m.ostium_propinquum == I);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium",
        "999000 999000 1500"));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    /* campus 'ostium' absens: initium */
    _premere(w, 'a');
    _pulsus_multi(w, VI);
    _solvere(w, 'a');
    _pulsus_multi(w, II);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", NIHIL));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    /* locus iterum conditus DUM INTUS (plan, focus 3): intus manet;
     * ostium vetus in loco novo non utile: initium loci novi */
    _premere(w, 'a');
    _pulsus_multi(w, VI);
    _solvere(w, 'a');
    _pulsus_multi(w, II);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (statuae_addere_generis(w->volumen, _ch(c, "clearing"),
        statua_glb_scribere(loci_ficti_locus(c), NIHIL, c->piscina),
        STATUAE_GENUS_LOCUS));
    CREDO_VERUM (mundus_ostia_ponere(w->volumen, _ch(c, "clearing"),
        NIHIL, ZEPHYRUM));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_textus_pictus(c, w, "The other end of the room."));
    CREDO_NECESSE (w->m.solum != NIHIL);
    CREDO_NECESSE (_proxima_distantia(w->m.solum, ostii_x, ostii_z,
        2.0f) < 0.0f);
    CREDO_NECESSE (mundus_solum_initium(w->m.solum,
        MUNDUS_CORPORIS_RADIUS, &initii_x, &initii_z));
    CREDO_VERUM (_rem_icere(w, &casa.prospectus[I], "door",
        c->piscina));
    _foris_probare(c, w);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, initii_x, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, initii_z, 0.0001f);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, -I);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    _finire(w);
}

interior vacuum
_sectio_ignota (
    CredoContextus* c)
{
          Volumen* v = _volumen(c, "mundus_ignota", VERUM, II);
            Orbis* w;
    ScaenaFructus  casa = _casa(c);
     MundusOstium  o[I];
          Eventus  e;
           chorda  sordes;
              f32  x0;
              f32  z0;
              f32  ostii_x;
              f32  ostii_z;

    CREDO_NECESSE (casa.successus && casa.numerus == II);
    w = _orbem(c, v, LATITUDO_SCAENAE, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum);
    x0       = w->m.lusor.corpus.x;
    z0       = w->m.lusor.corpus.z;
    ostii_x  = x0 + 0.9f;
    ostii_z  = z0 - 0.4f;
    /* scaena absens: intratur tamen; nuntius et monitum */
    o[ZEPHYRUM] = _ostium(c, "cellar", ostii_x, ostii_z, 1.5f);
    _ostia_pone(c, w, o, I);
    _premere(w, 'e');
    _solvere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", "cellar"));
    CREDO_VERUM (_textus_pictus(c, w, "This scene cannot be shown:"));
    CREDO_VERUM (_textus_pictus(c, w, "cellar"));
    CREDO_VERUM (_textus_pictus(c, w, MUNDUS_LATUS_MONITUM));
    CREDO_FALSUM (_imago_picta(c, w));
    CREDO_VERUM (_nodus(w, "humus", c->piscina) == NIHIL);
    /* claves aliae nihil: W, j, Enter, g */
    _premere(w, 'w');
    _solvere(w, 'w');
    _premere(w, 'j');
    _reditus(w);
    _premere(w, 'g');
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "humus", NIHIL));
    CREDO_VERUM (_campus(w, "tactum", NIHIL));
    /* E cum modificante non exit; ictus dexter non exit */
    _clavis_eventus(w, 'e', VERUM, MOD_IMPERIUM);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    /* E exit, ad ostium */
    _premere(w, 'e');
    _solvere(w, 'e');
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 1.5f);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    /* E maiuscula (Shift) quoque intrat; ictus dexter non exit,
     * sinister ubivis exit */
    _clavis_eventus(w, 'E', VERUM, MOD_SHIFT);
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    _ictus_botonis(w, CC, CCC, MUS_DEXTER);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    _ictus_in(w, CC, CCC);
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 1.5f);
    /* scaena addita dum intus: apparet; E tunc non exit */
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (scaena_addere(w->volumen, _ch(c, "cellar"),
        scaena_scribere(&casa.prospectus[I], c->piscina)));
    /* E ANTE pulsum et compositionem: scaena iam bona iudicatur,
     * non ex statu vetere - non exit */
    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus                  = EVENTUS_CLAVIS_DEPRESSUS;
    e.datum.clavis.producta  = 'e';
    e.datum.clavis.clavis    = (clavis_t)'e';
    e.datum.clavis.runa      = 'e';
    dispensator_tractare(w->d, &e);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_FALSUM (_textus_pictus(c, w, "cannot be shown"));
    CREDO_VERUM (_textus_pictus(c, w, "The other end of the room."));
    _premere(w, 'e');
    _ictus_in(w, II, CD);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    /* remota dum intus: nuntius; E exit (plan, focus 4) */
    CREDO_VERUM (scaena_removere(w->volumen, _ch(c, "cellar")));
    /* pulsus SOLUS (sine compositione) scaenam sequitur */
    CREDO_VERUM (scaena_latus_valet(&w->m.scaena));
    w->hora += MUNDUS_LATUS_MORA_INSPECTIONIS;
    CREDO_VERUM (mundus_latus_pulsare(&w->m));
    CREDO_FALSUM (scaena_latus_valet(&w->m.scaena));
    dispensator_recomponere(w->d);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_textus_pictus(c, w, "This scene cannot be shown:"));
    CREDO_VERUM (_textus_pictus(c, w, MUNDUS_LATUS_MONITUM));
    _premere(w, 'e');
    _foris_probare(c, w);
    _ad_ostium_probare(c, w, ostii_x, ostii_z, 1.5f);
    /* massa quam lector scaenae recusat: nuntius, E exit */
    sordes = _ch(c, "haec non est scaena");
    CREDO_VERUM (scaena_addere(w->volumen, _ch(c, "cellar"), sordes));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS);
    _premere(w, 'e');
    CREDO_NECESSE (mundus_latus_intus(&w->m));
    CREDO_VERUM (_textus_pictus(c, w, "This scene cannot be shown:"));
    CREDO_VERUM (_textus_pictus(c, w, MUNDUS_LATUS_MONITUM));
    _premere(w, 'e');
    _foris_probare(c, w);
    _finire(w);
    /* sine loco, 'prospectus' in statu: intus, E exit, nihil ruit */
    w = _orbem(c, _volumen(c, "mundus_ignota2", FALSUM, I),
        LATITUDO_SCAENAE,
        ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    CREDO_NECESSE (_campum_scribe(c, w, "prospectus", "hut-door"));
    CREDO_NECESSE (_campum_scribe(c, w, "ostium", "1000 1000 1500"));
    dispensator_recomponere(w->d);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_VERUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_textus_pictus(c, w, "This scene cannot be shown:"));
    _premere(w, 'e');
    CREDO_FALSUM (mundus_latus_intus(&w->m));
    CREDO_VERUM (_campus(w, "prospectus", NIHIL));
    CREDO_VERUM (_campus(w, "ostium", NIHIL));
    CREDO_FALSUM (w->m.lusor.positum);
    CREDO_VERUM (_textus_pictus(c, w, "No place yet"));
    _finire(w);
    /* sine volumine */
    w = _orbem(c, NIHIL, LATITUDO_SCAENAE, ALTITUDO);
    CREDO_NECESSE (w != NIHIL);
    _premere(w, 'e');
    CREDO_FALSUM (mundus_latus_intus(&w->m));
    CREDO_FALSUM (mundus_latus_intus(NIHIL));
    /* latus dimissum scaenam hospitatam quoque dimittit (piscinae
     * eius) */
    CREDO_VERUM (w->m.scaena_montata);
    CREDO_VERUM (w->m.scaena.piscina_indicis != NIHIL);
    mundus_latus_dimittere(&w->m);
    CREDO_FALSUM (w->m.scaena_montata);
    CREDO_VERUM (w->m.scaena.piscina_indicis == NIHIL);
    CREDO_VERUM (w->m.scaena.piscina_prospectus == NIHIL);
    _finire(w);
}


/* ==================================================
 * Visus liber (oculus post personam)
 * ================================================== */

/* sagitta depressa aut liberata */
interior vacuum
_sagitta (
       Orbis* w,
    clavis_t  clavis,
         b32  depressa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(Eventus));
    e.genus = depressa ? EVENTUS_CLAVIS_DEPRESSUS
                       : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.clavis = clavis;
    dispensator_tractare(w->d, &e);
    dispensator_recomponere(w->d);
}

/* pixela quadri in piscinam transcripta */
interior i8*
_quadrum_transcriptum (
    CredoContextus* c,
             Orbis* w)
{
    i32  octeti   = _quadrum(w)->latitudo * _quadrum(w)->altitudo * IV;
     i8* fructus  = (i8*)piscina_allocare(c->piscina, octeti);

    memcpy(fructus, _quadrum(w)->pixela, octeti);
    redde fructus;
}

/* tormentum: meta dirigitur, oculus altus, arcus et signum picta */
interior vacuum
_sectio_tormentum (
    CredoContextus* c)
{
          Orbis* w = _orbem(c, _volumen(c, "mundus_tormentum", VERUM,
              II), LATITUDO, ALTITUDO);
    SolumProcul procul;
            f32 x0;
            f32 z0;
            f32 meta_x;
            f32 meta_z;
            f32 oculi_y;
            f32 d;
            f32 y_summum;
            f32 focus_x           = 0.0f;
            f32 focus_z           = 0.0f;
            s32 descendit_status  = -I;
            i32 k;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_GRADUS ("visu fixo tormentum non incipit");
    CREDO_FALSUM (mundus_latus_tormentum_incipere(&w->m));
    _premere(w, 'c');
    _solvere(w, 'c');
    CREDO_FALSUM (mundus_latus_tormentum_dirigit(&w->m));
    CREDO_FALSUM (mundus_latus_tormentum_dirigit(NIHIL));
    CREDO_FALSUM (mundus_latus_tormentum_incipere(NIHIL));
    CREDO_FALSUM (mundus_latus_tormentum_desinere(NIHIL));
    CREDO_FALSUM (mundus_latus_tormentum_desinere(&w->m));
    mundus_latus_solum_procul_ponere(NIHIL, NIHIL, NIHIL);
    _premere(w, 'v');
    _solvere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.oculus_valet);
    oculi_y = w->m.oculus.locus.y;
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), ZEPHYRUM);
    CREDO_GRADUS ("in aere non incipit");
    w->m.lusor.corpus.status = MUNDUS_STATUS_SALIT;
    CREDO_FALSUM (mundus_latus_tormentum_incipere(&w->m));
    w->m.lusor.corpus.status = MUNDUS_STATUS_QUIES;

    CREDO_GRADUS ("C: dirigit; meta XL ante faciem; solum loci procul"
        " vetat");
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _premere(w, 'c');
    _solvere(w, 'c');
    CREDO_VERUM (mundus_latus_tormentum_dirigit(&w->m));
    CREDO_F32_PROXIMUS (w->m.iactor.tormentum.origo_x, x0, 0.0001f);
    meta_x = w->m.iactor.tormentum.meta_x;
    meta_z = w->m.iactor.tormentum.meta_z;
    d = (f32)sqrt((f64)((meta_x - x0) * (meta_x - x0)
        + (meta_z - z0) * (meta_z - z0)));
    CREDO_F32_PROXIMUS (d, TORMENTUM_META_INITIALIS, 0.01f);
    /* meta extra locum parvum: descendere non licet */
    CREDO_FALSUM (w->m.iactor.tormentum.meta_licet);
    CREDO_FALSUM (w->m.iactor.tormentum.iactus_valet);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_MOTUS);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    /* oculus altus super medium; lineae vetitae pictae, validae
     * nullae; sub quaque limbus obscurus */
    CREDO_VERUM (w->m.oculus.locus.y > oculi_y + 20.0f);
    CREDO_F32_PROXIMUS (w->m.oculus.inclinatio,
        w->m.iactor.mores.inclinatio, 0.0001f);
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VETITI) > XX);
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), _lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VETITI));

    CREDO_GRADUS ("solum procul a vocante: licet, lineae validae");
    procul.y           = w->m.lusor.corpus.y;
    procul.licet       = VERUM;
    procul.vocationes  = ZEPHYRUM;
    mundus_latus_solum_procul_ponere(&w->m, _solum_procul, &procul);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (procul.vocationes > ZEPHYRUM);
    CREDO_VERUM (w->m.iactor.tormentum.iactus_valet);
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VETITI), ZEPHYRUM);
    /* circulus XXIV, crux II, arcus XXXII: quae proici possunt */
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI) > XL);
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI) <= LVIII);

    CREDO_GRADUS ("clavis ambulandi metam movet, personam non");
    _premere(w, 'w');
    _pulsus_multi(w, X);
    /* nec gressum simulat: status quietis manet */
    CREDO_FALSUM (w->m.lusor.corpus.intendit);
    CREDO_AEQUALIS_S32 (w->m.lusor.corpus.status, MUNDUS_STATUS_QUIES);
    _solvere(w, 'w');
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.0001f);
    d = (f32)sqrt((f64)((w->m.iactor.tormentum.meta_x - meta_x)
        * (w->m.iactor.tormentum.meta_x - meta_x)
        + (w->m.iactor.tormentum.meta_z - meta_z)
        * (w->m.iactor.tormentum.meta_z - meta_z)));
    /* X pulsus XXXIII ms: 0.33 s * XL per s */
    CREDO_F32_PROXIMUS (d, 0.33f * w->m.iactor.mores.celeritas,
        0.5f);
    /* W: ab oculo (gyrus 0 = ad -z, XC = ad +x) */
    CREDO_F32_PROXIMUS (
        (w->m.iactor.tormentum.meta_x - meta_x)
            * (f32)sin((f64)w->m.lusor.oculi_gyrus * 3.14159265 / 180.0)
        - (w->m.iactor.tormentum.meta_z - meta_z)
            * (f32)cos((f64)w->m.lusor.oculi_gyrus * 3.14159265
                / 180.0),
        d, 0.01f);
    /* ab hospite (baculus): idem */
    meta_x = w->m.iactor.tormentum.meta_x;
    mundus_latus_intentum_ponere(&w->m, 1.0f, 0.0f);
    _pulsus_multi(w, V);
    mundus_latus_intentum_ponere(&w->m, 0.0f, 0.0f);
    CREDO_VERUM (w->m.iactor.tormentum.meta_x != meta_x
        || w->m.iactor.tormentum.meta_z != meta_z);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    /* solum vetitum sub meta: color mutatur, arcus manet */
    procul.licet = FALSUM;
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_FALSUM (w->m.iactor.tormentum.iactus_valet);
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VETITI) > XL);
    /* meta nimis alta: non attingitur; signum solum, arcus nullus */
    procul.licet  = VERUM;
    procul.y      = w->m.lusor.corpus.y + 80.0f;
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_FALSUM (w->m.iactor.tormentum.iactus_valet);
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VETITI) <= XXVI);
    procul.y = w->m.lusor.corpus.y;
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);

    CREDO_GRADUS ("saltus confirmat: numeratio III II I picta, meta "
        "fixa; ictus desinit");
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), ZEPHYRUM);
    CREDO_VERUM (mundus_latus_salire(&w->m));
    CREDO_FALSUM (w->m.lusor.corpus.salire_vult);
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status,
        TORMENTUM_NUMERAT);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    /* III: quinque segmenta clara, sub quoque obscurum; oculus altus
     * et arcus manent */
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), V);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), V);
    CREDO_VERUM (w->m.oculus.locus.y > oculi_y + 20.0f);
    CREDO_VERUM (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI) > XL);
    meta_x = w->m.iactor.tormentum.meta_x;
    _premere(w, 'w');
    _pulsus_multi(w, XXX);
    _solvere(w, 'w');
    CREDO_F32_PROXIMUS (w->m.iactor.tormentum.meta_x, meta_x, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    /* post 1.02 s: II (quinque segmenta); post 2.04 s: I (duo) */
    CREDO_AEQUALIS_S32 (tormentum_numerus(&w->m.iactor.tormentum), II);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), V);
    _pulsus_multi(w, XXXI);
    CREDO_AEQUALIS_S32 (tormentum_numerus(&w->m.iactor.tormentum), I);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), II);
    CREDO_VERUM (mundus_latus_icere(&w->m));
    CREDO_FALSUM (w->m.lusor.corpus.icere_vult);
    CREDO_FALSUM (mundus_latus_tormentum_dirigit(&w->m));
    CREDO_VERUM (w->m.iactor.tormentum.refectio_restat == 0.0f);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), ZEPHYRUM);
    /* oculus post personam redit */
    CREDO_VERUM (w->m.oculus.locus.y < oculi_y + 20.0f);
    /* nunc ambulat iterum */
    _premere(w, 'w');
    _pulsus_multi(w, X);
    _solvere(w, 'w');
    CREDO_VERUM (w->m.lusor.corpus.x != x0
        || w->m.lusor.corpus.z != z0);
    _pulsus_multi(w, XX);
    CREDO_GRADUS ("C iterum incipit, C desinit; ab hospite idem");
    _premere(w, 'c');
    _solvere(w, 'c');
    CREDO_VERUM (mundus_latus_tormentum_dirigit(&w->m));
    CREDO_FALSUM (mundus_latus_tormentum_incipere(&w->m));
    _premere(w, 'c');
    _solvere(w, 'c');
    CREDO_FALSUM (mundus_latus_tormentum_dirigit(&w->m));
    CREDO_VERUM (mundus_latus_tormentum_incipere(&w->m));
    CREDO_VERUM (mundus_latus_tormentum_desinere(&w->m));

    CREDO_GRADUS ("iactus: post numerationem persona per arcum fertur,"
        " in meta dimittitur; refectio");
    CREDO_VERUM (mundus_latus_tormentum_incipere(&w->m));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.iactor.tormentum.iactus_valet);
    x0      = w->m.lusor.corpus.x;
    z0      = w->m.lusor.corpus.z;
    meta_x  = w->m.iactor.tormentum.meta_x;
    meta_z  = w->m.iactor.tormentum.meta_z;
    /* Spatium quoque confirmat */
    _premere(w, ' ');
    _solvere(w, ' ');
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status,
        TORMENTUM_NUMERAT);
    _pulsus_multi(w, XC);
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status,
        TORMENTUM_NUMERAT);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.0001f);
    _pulsus_multi(w, XVI);
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status, TORMENTUM_VOLAT);
    CREDO_VERUM (w->m.lusor.corpus.fertur);
    /* ascendens: cyclus ictus */
    CREDO_AEQUALIS_S32 (w->m.lusor.corpus.status, MUNDUS_STATUS_ICIT);
    CREDO_VERUM (w->m.lusor.corpus.y > w->m.iactor.tormentum.origo_y
        + 5.0f);
    /* focus: medium inter originem et metam */
    CREDO_VERUM (mundus_latus_focus(&w->m, &focus_x, &focus_z));
    CREDO_F32_PROXIMUS (focus_x, (x0 + meta_x) * 0.5f, 0.001f);
    CREDO_F32_PROXIMUS (focus_z, (z0 + meta_z) * 0.5f, 0.001f);
    /* facies secundum iter; oculus post personam */
    CREDO_F32_PROXIMUS (
        (f32)sin((f64)w->m.lusor.corpus.facies * 3.14159265 / 180.0),
        w->m.iactor.tormentum.iactus.directio_x, 0.001f);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus,
        mundus_oculi_gyrus_post(w->m.lusor.corpus.facies), 0.01f);
    /* ascendens non abrumpitur; nec icit nec salit; nihil pictum */
    CREDO_VERUM (mundus_latus_icere(&w->m));
    CREDO_VERUM (mundus_latus_salire(&w->m));
    CREDO_FALSUM (mundus_latus_tormentum_desinere(&w->m));
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status, TORMENTUM_VOLAT);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_FALSUM (w->m.lusor.corpus.icere_vult);
    CREDO_FALSUM (w->m.lusor.corpus.salire_vult);
    CREDO_AEQUALIS_I32 (_lineae_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), ZEPHYRUM);
    /* summum arcus attingitur */
    y_summum = w->m.lusor.corpus.y;
    per (k = ZEPHYRUM; k < CC
        && w->m.iactor.tormentum.status == TORMENTUM_VOLAT; k++)
    {
        (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
        si (w->m.lusor.corpus.fertur && w->m.lusor.corpus.y > y_summum)
        {
            y_summum = w->m.lusor.corpus.y;
        }
        alioquin si (w->m.lusor.corpus.fertur)
        {
            /* descendens: cyclus cadendi */
            descendit_status = w->m.lusor.corpus.status;
        }
    }
    CREDO_VERUM (k < CC);
    CREDO_F32_PROXIMUS (y_summum, w->m.iactor.tormentum.iactus.summum,
        0.3f);
    CREDO_AEQUALIS_S32 (descendit_status, MUNDUS_STATUS_CADIT);
    /* advenit: in meta, dimissa; refectio currit, virga picta */
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status, TORMENTUM_QUIES);
    CREDO_FALSUM (w->m.lusor.corpus.fertur);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, meta_x, 0.01f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, meta_z, 0.01f);
    CREDO_VERUM (w->m.iactor.tormentum.refectio_restat > 4.5f);
    CREDO_VERUM (mundus_latus_focus(&w->m, &focus_x, &focus_z));
    CREDO_F32_PROXIMUS (focus_x, w->m.lusor.corpus.x, 0.0001f);
    CREDO_FALSUM (mundus_latus_tormentum_incipere(&w->m));
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_MOTUS);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), I);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_VALIDI), I);
    /* post refectionem paratum; virga nulla */
    _pulsus_multi(w, CCL);
    CREDO_VERUM (w->m.iactor.tormentum.refectio_restat == 0.0f);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w,
        MUNDUS_LATUS_TORMENTI_COLOR_LIMBI), ZEPHYRUM);

    CREDO_GRADUS ("volans DESCENDENS ictu aeris exit; sine copia non");
    CREDO_VERUM (mundus_latus_tormentum_incipere(&w->m));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (mundus_latus_salire(&w->m));
    per (k = ZEPHYRUM; k < CCC
        && !tormentum_descendit(&w->m.iactor.tormentum); k++)
    {
        (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    }
    CREDO_VERUM (tormentum_descendit(&w->m.iactor.tormentum));
    _pulsus_multi(w, V);
    /* copia nulla: volatus pergit */
    w->m.lusor.corpus.ictus_copia = 0.5f;
    CREDO_VERUM (mundus_latus_icere(&w->m));
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status, TORMENTUM_VOLAT);
    CREDO_VERUM (w->m.lusor.corpus.fertur);
    /* copia adest: dimittitur, icit, refectio incipit */
    w->m.lusor.corpus.ictus_copia = 2.0f;
    CREDO_VERUM (mundus_latus_icere(&w->m));
    CREDO_AEQUALIS_S32 (w->m.iactor.tormentum.status, TORMENTUM_QUIES);
    CREDO_F32_PROXIMUS (w->m.iactor.tormentum.refectio_restat,
        TORMENTUM_REFECTIO, 0.0001f);
    CREDO_FALSUM (w->m.lusor.corpus.fertur);
    CREDO_VERUM (w->m.lusor.corpus.icere_vult);
    /* ictus consumptus (locus probationis sub volante vacuus est:
     * motus ictus ipse hic non probatur) */
    _pulsus_multi(w, III);
    CREDO_FALSUM (w->m.lusor.corpus.icere_vult);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.ictus_copia, 1.0f, 0.2f);
    CREDO_FALSUM (w->m.lusor.corpus.fertur);
    _finire(w);
}


interior vacuum
_sectio_visus (
    CredoContextus* c)
{
    Orbis* w = _orbem(c, _volumen(c, "mundus_visus", VERUM, II),
        LATITUDO, ALTITUDO);
       i8* fixum;
       i8* liberum;
      i32  octeti;
      f32  x0;
      f32  z0;
      f32  gyrus;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    octeti  = _quadrum(w)->latitudo * _quadrum(w)->altitudo * IV;
    fixum   = _quadrum_transcriptum(c, w);
    CREDO_GRADUS ("initio visus fixus; sagittae nihil agunt");
    CREDO_VERUM (_campus(w, "visus", NIHIL));
    CREDO_FALSUM (mundus_latus_visus_liber(&w->m));
    CREDO_FALSUM (mundus_latus_visus_liber(NIHIL));
    CREDO_FALSUM (w->m.oculus_valet);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, MUNDUS_GYRUS, 0.0001f);
    _sagitta(w, CLAVIS_DEXTER, VERUM);
    mundus_latus_oculum_vertere(&w->m, 1.0f, 1.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    _pulsus_multi(w, V);
    _sagitta(w, CLAVIS_DEXTER, FALSUM);
    mundus_latus_oculum_vertere(&w->m, 0.0f, 0.0f);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, MUNDUS_GYRUS, 0.0001f);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_inclinatio,
        MUNDUS_OCULI_INCLINATIO, 0.0001f);
    CREDO_VERUM (memcmp(fixum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    CREDO_GRADUS ("v: oculus liber, quadrum aliud eiusdem magnitudinis");
    _premere(w, 'v');
    CREDO_VERUM (_campus(w, "visus", "oculus"));
    CREDO_VERUM (mundus_latus_visus_liber(&w->m));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_AEQUALIS_I32 (_quadrum(w)->latitudo * _quadrum(w)->altitudo
        * IV, octeti);
    CREDO_VERUM (memcmp(fixum, _quadrum(w)->pixela, octeti)
        != ZEPHYRUM);
    CREDO_VERUM (w->m.oculus_valet);
    CREDO_AEQUALIS_I32 (w->m.oculi_divisor, I);
    CREDO_F32_PROXIMUS (w->m.oculus.gyrus, MUNDUS_GYRUS, 0.0001f);
    liberum = _quadrum_transcriptum(c, w);
    /* stans: quadrum non mutatur, pulsus rari */
    CREDO_FALSUM (_pulsus(w, C));
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_GRADUS ("v iterum: quadrum fixum pristinum octetim");
    _premere(w, 'v');
    CREDO_VERUM (_campus(w, "visus", NIHIL));
    CREDO_FALSUM (mundus_latus_visus_liber(&w->m));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (memcmp(fixum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    CREDO_FALSUM (w->m.oculus_valet);
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (memcmp(liberum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    CREDO_GRADUS ("sagitta dextra tenta: gyrus crescit ad celeritatem");
    w->hora += 700;
    _sagitta(w, CLAVIS_DEXTER, VERUM);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_pulsus(w, MUNDUS_LATUS_MORA_MOTUS));
    /* gradus primus ab ictu metitur, non a quiete longa */
    CREDO_VERUM (w->m.lusor.oculi_gyrus > MUNDUS_GYRUS);
    CREDO_VERUM (w->m.lusor.oculi_gyrus < MUNDUS_GYRUS + 6.0f);
    _pulsus_multi(w, IX);
    gyrus = MUNDUS_GYRUS + w->m.lusor.mores.oculi_celeritas
        * (f32)(X * MUNDUS_LATUS_MORA_MOTUS) / 1000.0f;
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, gyrus, 0.5f);
    CREDO_F32_PROXIMUS (w->m.oculus.gyrus, w->m.lusor.oculi_gyrus,
        0.0001f);
    CREDO_VERUM (memcmp(liberum, _quadrum(w)->pixela, octeti)
        != ZEPHYRUM);
    _sagitta(w, CLAVIS_DEXTER, FALSUM);
    gyrus = w->m.lusor.oculi_gyrus;
    _pulsus_multi(w, III);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, gyrus, 0.0001f);
    CREDO_VERUM (mundus_latus_mora(&w->m)
        == MUNDUS_LATUS_MORA_INSPECTIONIS);
    CREDO_GRADUS ("sagitta sinistra: retro, et circulus clauditur");
    w->m.lusor.oculi_gyrus = 2.0f;
    _sagitta(w, CLAVIS_SINISTER, VERUM);
    _pulsus_multi(w, V);
    _sagitta(w, CLAVIS_SINISTER, FALSUM);
    CREDO_VERUM (w->m.lusor.oculi_gyrus > 300.0f);
    CREDO_VERUM (w->m.lusor.oculi_gyrus < 360.0f);
    CREDO_GRADUS ("sursum et deorsum: inclinatio intra fines");
    _sagitta(w, CLAVIS_SURSUM, VERUM);
    _pulsus_multi(w, III);
    CREDO_VERUM (w->m.lusor.oculi_inclinatio < MUNDUS_OCULI_INCLINATIO);
    /* stans quoque quadrum inclinatione nova pingitur */
    CREDO_F32_PROXIMUS (w->m.oculus.inclinatio,
        w->m.lusor.oculi_inclinatio,
        0.0001f);
    CREDO_VERUM (w->m.lusor.oculi_inclinatio
        > w->m.lusor.mores.oculi_inclinatio_minima);
    _pulsus_multi(w, LXXX);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_inclinatio,
        w->m.lusor.mores.oculi_inclinatio_minima, 0.0001f);
    _sagitta(w, CLAVIS_SURSUM, FALSUM);
    _sagitta(w, CLAVIS_DEORSUM, VERUM);
    _pulsus_multi(w, LXXX);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_inclinatio,
        w->m.lusor.mores.oculi_inclinatio_maxima, 0.0001f);
    _sagitta(w, CLAVIS_DEORSUM, FALSUM);
    CREDO_GRADUS ("manus (baculus dexter): valet dum datur; sagitta "
        "vincit; focus amissus purgat");
    w->m.lusor.oculi_gyrus       = 100.0f;
    w->m.lusor.oculi_inclinatio  = 20.0f;
    w->hora                      += 700;
    mundus_latus_oculum_vertere(&w->m, 0.5f, 0.0f);
    CREDO_VERUM (mundus_latus_mora(&w->m) == MUNDUS_LATUS_MORA_MOTUS);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.lusor.oculi_gyrus > 100.0f);
    CREDO_VERUM (w->m.lusor.oculi_gyrus < 103.0f);
    _pulsus_multi(w, IX);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, 100.0f + 0.5f
        * w->m.lusor.mores.oculi_celeritas
        * (f32)(X * MUNDUS_LATUS_MORA_MOTUS) / 1000.0f, 0.5f);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_inclinatio, 20.0f, 0.0001f);
    gyrus = w->m.lusor.oculi_gyrus;
    _sagitta(w, CLAVIS_SINISTER, VERUM);
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.oculi_gyrus < gyrus - 5.0f);
    _sagitta(w, CLAVIS_SINISTER, FALSUM);
    mundus_latus_oculum_vertere(&w->m, 0.0f, 1.0f);
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.oculi_inclinatio < 20.0f - 3.0f);
    mundus_latus_oculum_vertere(&w->m, 1.0f, 0.0f);
    _sagitta(w, CLAVIS_DEXTER, VERUM);
    mundus_latus_focus_amissus(&w->m);
    gyrus = w->m.lusor.oculi_gyrus;
    _pulsus_multi(w, V);
    CREDO_F32_PROXIMUS (w->m.lusor.oculi_gyrus, gyrus, 0.0001f);
    mundus_latus_oculum_vertere(NIHIL, 1.0f, 0.0f);
    CREDO_GRADUS ("ambulatio ad oculum: gyrus 90 spectat +x");
    w->m.lusor.oculi_gyrus       = 90.0f;
    w->m.lusor.oculi_inclinatio  = MUNDUS_OCULI_INCLINATIO;
    x0                           = w->m.lusor.corpus.x;
    z0                           = w->m.lusor.corpus.z;
    _premere(w, 'w');
    _pulsus_multi(w, X);
    _solvere(w, 'w');
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.5f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.05f);
    CREDO_GRADUS ("gyrus 0 spectat -z: W in -z, D in +x, manus quoque");
    w->m.lusor.oculi_gyrus  = 0.0f;
    x0                      = w->m.lusor.corpus.x;
    z0                      = w->m.lusor.corpus.z;
    _premere(w, 'w');
    _pulsus_multi(w, X);
    _solvere(w, 'w');
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.corpus.z < z0 - 0.5f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.x, x0, 0.05f);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    mundus_latus_intentum_ponere(&w->m, 1.0f, 0.0f);
    _pulsus_multi(w, X);
    mundus_latus_intentum_ponere(&w->m, 0.0f, 0.0f);
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.5f);
    CREDO_F32_PROXIMUS (w->m.lusor.corpus.z, z0, 0.05f);
    CREDO_GRADUS ("gyro et inclinatione nullis visus mutatus tamen "
        "quadrum aliud pingit");
    w->m.lusor.oculi_inclinatio = 0.0f;
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    liberum = _quadrum_transcriptum(c, w);
    CREDO_GRADUS ("visu fixo W iterum ad schirmum: +x -z");
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (memcmp(liberum, _quadrum(w)->pixela, octeti)
        != ZEPHYRUM);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _premere(w, 'w');
    _pulsus_multi(w, X);
    _solvere(w, 'w');
    _pulsus_multi(w, V);
    CREDO_VERUM (w->m.lusor.corpus.x > x0 + 0.3f);
    CREDO_VERUM (w->m.lusor.corpus.z < z0 - 0.3f);
    _finire(w);
}

/* signum ostii per oculum liberum proicitur */
interior vacuum
_sectio_visus_ostium (
    CredoContextus* c)
{
           Orbis* w = _orbem(c, _volumen(c, "mundus_visus_ostium",
               VERUM, II), LATITUDO, ALTITUDO);
    MundusOstium o[I];
           Fines f;
             f32 x0;
             f32 z0;
             f32 y0           = 0.0f;
             f32 fractum_x    = 0.0f;
             f32 fractum_y    = 0.0f;
             f32 profunditas  = 0.0f;
             i32 lata         = LATITUDO;
             i32 alta         = ALTITUDO - CAPUT_LATERIS;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (w->m.lusor.positum && _quadrum(w) != NIHIL);
    x0 = w->m.lusor.corpus.x;
    z0 = w->m.lusor.corpus.z;
    _premere(w, 'v');
    w->m.lusor.oculi_gyrus = 90.0f;
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (w->m.oculus_valet);
    CREDO_GRADUS ("ostium ante oculum: signum ubi oculus proicit");
    o[ZEPHYRUM] = _ostium(c, "hut-door", x0 + 1.0f, z0, 1.5f);
    _ostia_pone(c, w, o, I);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_NECESSE (mundus_solum_altitudo(w->m.solum, x0 + 1.0f, z0,
        &y0));
    CREDO_NECESSE (statua_oculus_proicere(&w->m.oculus, lata, alta,
        stereometria_vector(x0 + 1.0f,
            y0 + MUNDUS_LATUS_SIGNI_ALTITUDO, z0), &fractum_x,
        &fractum_y, &profunditas));
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_AEQUALIS_S32 (f.x, (s32)floor((f64)fractum_x)
        - SIGNI_LATITUDO / II);
    CREDO_AEQUALIS_S32 (f.y, CAPUT_LATERIS
        + (s32)floor((f64)fractum_y) - SIGNI_ALTITUDO);
    /* ante personam in medio horizontali, supra pedes eius */
    CREDO_VERUM (f.x + SIGNI_LATITUDO / II > (s32)lata / II - XX);
    CREDO_VERUM (f.x + SIGNI_LATITUDO / II < (s32)lata / II + XX);
    CREDO_VERUM (_signum_pictum(c, w, f));
    CREDO_GRADUS ("ostium post oculum: medium imum picturae");
    /* radius maximus ostii VIII: ostium 7.9 a persona, oculus 6.66 */
    w->m.lusor.oculi_gyrus = 270.0f;
    o[ZEPHYRUM] = _ostium(c, "hut-door", x0 + 7.9f, z0, 8.0f);
    _ostia_pone(c, w, o, I);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (w->m.oculus_valet);
    CREDO_AEQUALIS_S32 (w->m.ostium_propinquum, ZEPHYRUM);
    CREDO_NECESSE (!statua_oculus_proicere(&w->m.oculus, lata, alta,
        stereometria_vector(x0 + 7.9f,
            w->m.lusor.corpus.y + MUNDUS_LATUS_SIGNI_ALTITUDO, z0),
        &fractum_x, &fractum_y, &profunditas));
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_AEQUALIS_S32 (f.x, (s32)lata / II - SIGNI_LATITUDO / II);
    CREDO_AEQUALIS_S32 (f.y, CAPUT_LATERIS + (s32)alta
        - SIGNI_ALTITUDO);
    _finire(w);
}

/* latus latum: quadrum minus pictum et pixelis integris auctum */
interior vacuum
_sectio_visus_latus (
    CredoContextus* c)
{
             Orbis* w = _orbem(c, _volumen(c, "mundus_visus_latus",
                 VERUM, II), 1400, 700);
    constans Imago* q;
               i32  x;
               i32  y;
               i32  dispares  = ZEPHYRUM;
               i32  variae    = ZEPHYRUM;

    CREDO_NECESSE (w != NIHIL);
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    q = _quadrum(w);
    CREDO_NECESSE (q != NIHIL);
    CREDO_AEQUALIS_I32 (q->latitudo, 1400);
    CREDO_AEQUALIS_I32 (q->altitudo, 700 - CAPUT_LATERIS);
    CREDO_AEQUALIS_I32 (w->m.oculi_divisor, III);
    /* quodque pixelum par capiti cellae suae III x III */
    per (y = ZEPHYRUM; y < q->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < q->latitudo; x++)
        {
            si (memcmp(q->pixela + ((memoriae_index)y * q->latitudo
                    + x) * IV, q->pixela + ((memoriae_index)(y / III
                    * III) * q->latitudo + x / III * III) * IV, IV)
                != ZEPHYRUM)
            {
                dispares++;
            }
            si (   x >= III && memcmp(q->pixela + ((memoriae_index)y
                    * q->latitudo + x) * IV, q->pixela
                    + ((memoriae_index)y * q->latitudo + x - III)
                    * IV, IV) != ZEPHYRUM)
            {
                variae++;
            }
        }
    }
    CREDO_AEQUALIS_I32 (dispares, ZEPHYRUM);
    CREDO_VERUM (variae > M);
    _finire(w);
    /* latus minimum oculo libero non ruit */
    w = _orbem(c, _volumen(c, "mundus_visus_parvus", VERUM, II), I,
        XIII);
    CREDO_NECESSE (w != NIHIL);
    _premere(w, 'v');
    _sagitta(w, CLAVIS_DEXTER, VERUM);
    _pulsus_multi(w, III);
    _finire(w);
}

/* mandata lateris: quot imagines, et estne rectangulum impletum
 * PERLUCIDUM (pixelum ZEPHYRUM) his finibus? */
interior b32
_foramen_pictum (
    CredoContextus* c,
             Orbis* w,
             Fines  f,
               i32* imagines)
{
              Mandata* md = _reddere(w, c->piscina);
    constans Mandatum* x;
                  b32  foramen = FALSUM;
                  i32  i;

    *imagines = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar_numerus(md->elementa); i++)
    {
        x = (constans Mandatum*)xar_obtinere(md->elementa, i);
        si (x->genus == MANDATUM_IMAGO)
        {
            (*imagines)++;
        }
        si (   x->genus       == MANDATUM_RECTANGULUM && x->impletum
            && x->color.genus == COLOR_MANDATI_RGBA
            && x->color.valor == ZEPHYRUM && _fines_pares(x->fines, f))
        {
            foramen = VERUM;
        }
    }
    redde foramen;
}

/* pictor machinae: visu libero latus picturam non pingit, locum
 * perlucidum relinquit et scaenam praebet */
interior vacuum
_sectio_machina (
    CredoContextus* c)
{
                        Orbis* w = _orbem(c, _volumen(c,
                            "mundus_machina", VERUM, II), LATITUDO,
                            ALTITUDO);
    MundusLatusScaenaMachinae scaena;
                 MundusOstium o[I];
                        Fines pictura = { ZEPHYRUM, CAPUT_LATERIS,
                            LATITUDO, ALTITUDO - CAPUT_LATERIS };
                        Fines  f;
                           i8* fixum;
                           i8* liberum;
                          i32  octeti;
                          i32  imagines = ZEPHYRUM;
                          i32  generatio;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    octeti  = _quadrum(w)->latitudo * _quadrum(w)->altitudo * IV;
    fixum   = _quadrum_transcriptum(c, w);
    memset(&scaena, ZEPHYRUM, magnitudo(scaena));

    CREDO_GRADUS ("visu fixo machina nihil mutat");
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));
    mundus_latus_machinam_ponere(&w->m, VERUM);
    mundus_latus_machinam_ponere(NIHIL, VERUM);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (memcmp(fixum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    CREDO_FALSUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_AEQUALIS_I32 (imagines, I);
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));
    /* quadrum NOVUM visu fixo (persona mutata): pingitur ut semper */
    _premere(w, ']');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_quadrum(w) != NIHIL);
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_FALSUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_AEQUALIS_I32 (imagines, I);
    _premere(w, '[');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (memcmp(fixum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);

    CREDO_GRADUS ("visu libero sine machina: imago, nullum foramen");
    mundus_latus_machinam_ponere(&w->m, FALSUM);
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    liberum = _quadrum_transcriptum(c, w);
    CREDO_FALSUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_AEQUALIS_I32 (imagines, I);
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));

    CREDO_GRADUS ("machina: nulla imago, foramen, scaena extracta");
    mundus_latus_machinam_ponere(&w->m, VERUM);
    CREDO_VERUM (_pulsus(w, MUNDUS_LATUS_MORA_MOTUS));
    CREDO_VERUM (_quadrum(w) == NIHIL);
    CREDO_VERUM (w->m.oculus_valet);
    CREDO_AEQUALIS_I32 (w->m.oculi_divisor, I);
    /* ante pictionem primam rectangulum ignotum est */
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_VERUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_AEQUALIS_I32 (imagines, ZEPHYRUM);
    CREDO_NECESSE (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_FALSUM (mundus_latus_scaena_machinae(NIHIL, &scaena));
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, NIHIL));
    CREDO_AEQUALIS_I32 (scaena.numerus, II);
    CREDO_NECESSE (scaena.locatae != NIHIL);
    CREDO_VERUM (scaena.locatae[ZEPHYRUM].statua == w->m.locus);
    CREDO_VERUM (scaena.locatae[ZEPHYRUM].sphaerae != NIHIL);
    CREDO_VERUM (scaena.locatae[I].statua == w->m.persona);
    CREDO_VERUM (scaena.locatae[I].matrices != NIHIL);
    CREDO_F32_PROXIMUS (scaena.locatae[I].locatio.e[XII],
        w->m.lusor.corpus.x, 0.0001f);
    CREDO_F32_PROXIMUS (scaena.locatae[I].locatio.e[XIV],
        w->m.lusor.corpus.z, 0.0001f);
    CREDO_VERUM (memcmp(&scaena.oculus, &w->m.oculus,
        magnitudo(StatuaOculus)) == ZEPHYRUM);
    CREDO_VERUM (_fines_pares(scaena.pictura, pictura));
    CREDO_AEQUALIS_I32 (scaena.fundus, color_ad_pixelum(thema_color(
        COLOR_BACKGROUND)));
    CREDO_AEQUALIS_I32 (scaena.fundus >> XXIV, 255u);
    generatio = scaena.generatio;

    CREDO_GRADUS ("signum ostii in tabula manet, per oculum positum");
    w->m.lusor.oculi_gyrus  = 90.0f;
    o[ZEPHYRUM]       = _ostium(c, "hut-door", w->m.lusor.corpus.x
        + 1.0f,
        w->m.lusor.corpus.z, 1.5f);
    _ostia_pone(c, w, o, I);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_NECESSE (mundus_latus_signum(&w->m, &f));
    CREDO_VERUM (f.x + SIGNI_LATITUDO / II > (s32)LATITUDO / II - XX);
    CREDO_VERUM (f.x + SIGNI_LATITUDO / II < (s32)LATITUDO / II + XX);
    CREDO_VERUM (_signum_pictum(c, w, f));
    CREDO_VERUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_NECESSE (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_F32_PROXIMUS (scaena.oculus.gyrus, 90.0f, 0.0001f);

    CREDO_GRADUS ("persona mutata: generatio crescit");
    _premere(w, ']');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_NECESSE (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_MAIOR_I32 (scaena.generatio, generatio);
    CREDO_VERUM (scaena.locatae[I].statua == w->m.persona);
    _premere(w, '[');
    w->m.lusor.oculi_gyrus = MUNDUS_GYRUS;
    _ostia_pone(c, w, o, ZEPHYRUM);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);

    CREDO_GRADUS ("machina sublata: pictura programmatis pristina");
    mundus_latus_machinam_ponere(&w->m, FALSUM);
    CREDO_VERUM (_pulsus(w, MUNDUS_LATUS_MORA_MOTUS));
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    CREDO_VERUM (memcmp(liberum, _quadrum(w)->pixela, octeti)
        == ZEPHYRUM);
    CREDO_FALSUM (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_FALSUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_AEQUALIS_I32 (imagines, I);
    _finire(w);
}


    /* ==================================================
     * LOCUS DATUS: locus a vocante, non ex volumine
     * ================================================== */

#define DATI_CELLAE XL

/* tabula gressus plana manu facta: DATI_CELLAE quadratae (X
 * unitates), omnes generis et altitudinis datae */
interior vacuum
_solum_datum (
    CredoContextus* c,
       MundusSolum* solum,
               f32  origo_x,
               f32  origo_z,
               i32  genus,
               f32  altitudo)
{
    i32 k;

    si (!solum->genera)
    {
        solum->genera       = (i8*)piscina_allocare(c->piscina,
            DATI_CELLAE * DATI_CELLAE);
        solum->altitudines  = (f32*)piscina_allocare(c->piscina,
            DATI_CELLAE * DATI_CELLAE * magnitudo(f32));
    }
    solum->origo_x   = origo_x;
    solum->origo_z   = origo_z;
    solum->latitudo  = DATI_CELLAE;
    solum->altitudo  = DATI_CELLAE;
    per (k = ZEPHYRUM; k < DATI_CELLAE * DATI_CELLAE; k++)
    {
        solum->genera[k]       = (i8)genus;
        solum->altitudines[k]  = altitudo;
    }
}

/* statua vacua finita: nodus unus sine reti */
interior Statua*
_statua_vacua (
    CredoContextus* c)
{
    Statua* s = (Statua*)piscina_allocare(c->piscina,
        magnitudo(Statua));
    StatuaNodus* nodus = (StatuaNodus*)piscina_allocare(c->piscina,
        magnitudo(StatuaNodus));

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(nodus, ZEPHYRUM, magnitudo(*nodus));
    nodus->parens      = -I;
    nodus->rete        = -I;
    nodus->rotatio.w   = 1.0f;
    nodus->scala.x     = 1.0f;
    nodus->scala.y     = 1.0f;
    nodus->scala.z     = 1.0f;
    s->nodi            = nodus;
    s->nodorum         = I;
    s->unitates_mundi  = VERUM;
    redde statua_finire(s, c->piscina) ? s : NIHIL;
}

interior vacuum
_sectio_locus_datus (
    CredoContextus* c)
{
                        Orbis* w = _orbem(c, _volumen(c,
                            "mundus_datus", VERUM, II), LATITUDO,
                            ALTITUDO);
    MundusLatusScaenaMachinae  scaena;
                  MundusSolum  solum;
                       Statua* vacua = _statua_vacua(c);
                       Statua* voluminis;
                        Fines  pictura = { ZEPHYRUM, CAPUT_LATERIS,
                            LATITUDO, ALTITUDO - CAPUT_LATERIS };
                          i32 imagines = ZEPHYRUM;
                          f32 x;

    CREDO_NECESSE (w != NIHIL);
    CREDO_NECESSE (vacua != NIHIL);
    memset(&solum, ZEPHYRUM, magnitudo(solum));
    memset(&scaena, ZEPHYRUM, magnitudo(scaena));
    (vacuum)_pulsus(w, ZEPHYRUM);
    voluminis = w->m.locus;
    CREDO_NECESSE (voluminis != NIHIL);

    CREDO_GRADUS ("argumenta NIHIL: locus voluminis manet");
    _solum_datum(c, &solum, 100.0f, 200.0f, MUNDUS_SOLUM_GRESSIBILE,
        3.0f);
    CREDO_FALSUM (mundus_latus_locum_dare(NIHIL, vacua, &solum, 104.0f,
        204.0f));
    CREDO_FALSUM (mundus_latus_locum_dare(&w->m, NIHIL, &solum, 104.0f,
        204.0f));
    CREDO_FALSUM (mundus_latus_locum_dare(&w->m, vacua, NIHIL, 104.0f,
        204.0f));
    CREDO_VERUM (w->m.locus == voluminis);

    CREDO_GRADUS ("locus datus: persona ubi iussa stat");
    CREDO_VERUM (mundus_latus_locum_dare(&w->m, vacua, &solum, 104.0f,
        204.0f));
    CREDO_VERUM (w->m.locus == vacua);
    CREDO_VERUM (w->m.solum == &solum);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_VERUM (w->m.lusor.corpus.x == 104.0f
        && w->m.lusor.corpus.z == 204.0f);
    CREDO_VERUM (w->m.lusor.corpus.y == 3.0f);

    CREDO_GRADUS ("pulsus: locus voluminis NON relegitur");
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS + I);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (w->m.locus == vacua);
    CREDO_VERUM (w->m.lusor.corpus.x == 104.0f);
    CREDO_VERUM (w->m.persona != NIHIL);

    CREDO_GRADUS ("locus redditus: locus voluminis pulsu proximo"
        " relegitur; iterum datus valet");
    mundus_latus_locum_reddere(NIHIL);
    mundus_latus_locum_reddere(&w->m);
    CREDO_VERUM (w->m.locus == NIHIL);
    CREDO_FALSUM (w->m.lusor.positum);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS + I);
    CREDO_VERUM (w->m.locus != NIHIL && w->m.locus != vacua);
    CREDO_VERUM (w->m.solum != &solum);
    CREDO_VERUM (w->m.lusor.positum);
    CREDO_VERUM (w->m.lusor.corpus.x != 104.0f);
    /* redditus bis: nihil (locus voluminis manet) */
    {
        Statua* lectus = w->m.locus;

        mundus_latus_locum_reddere(&w->m);
        CREDO_VERUM (w->m.locus == lectus);
        CREDO_VERUM (w->m.lusor.positum);
    }
    CREDO_VERUM (mundus_latus_locum_dare(&w->m, vacua, &solum, 104.0f,
        204.0f));
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS + I);
    CREDO_VERUM (w->m.locus == vacua);
    CREDO_VERUM (w->m.lusor.corpus.x == 104.0f);

    CREDO_GRADUS ("tabula in loco rescripta: corpus altitudinem novam"
        " ambulans accipit");
    _solum_datum(c, &solum, 98.0f, 199.0f, MUNDUS_SOLUM_GRESSIBILE,
        5.0f);
    x = w->m.lusor.corpus.x;
    _premere(w, 'd');
    _pulsus_multi(w, X);
    _solvere(w, 'd');
    CREDO_VERUM (w->m.lusor.corpus.x > x);
    CREDO_VERUM (w->m.lusor.corpus.y == 5.0f);

    CREDO_GRADUS ("machina: locatae[0] statua data est");
    mundus_latus_machinam_ponere(&w->m, VERUM);
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    CREDO_VERUM (_foramen_pictum(c, w, pictura, &imagines));
    CREDO_NECESSE (mundus_latus_scaena_machinae(&w->m, &scaena));
    CREDO_AEQUALIS_I32 (scaena.numerus, II);
    CREDO_VERUM (scaena.locatae[ZEPHYRUM].statua == vacua);
    CREDO_VERUM (scaena.locatae[I].statua == w->m.persona);

    CREDO_GRADUS ("ubi stare non potest: cella medio proxima");
    CREDO_VERUM (mundus_latus_locum_dare(&w->m, vacua, &solum, 0.0f,
        0.0f));
    CREDO_VERUM (w->m.lusor.corpus.x > 98.0f
        && w->m.lusor.corpus.x < 108.0f);
    CREDO_VERUM (w->m.lusor.corpus.z > 199.0f
        && w->m.lusor.corpus.z < 209.0f);

    CREDO_GRADUS ("nusquam stare: recusatur, latus sine loco");
    _solum_datum(c, &solum, 98.0f, 199.0f, MUNDUS_SOLUM_AQUA, 0.0f);
    CREDO_FALSUM (mundus_latus_locum_dare(&w->m, vacua, &solum, 100.0f,
        200.0f));
    CREDO_VERUM (w->m.locus == NIHIL);
    CREDO_FALSUM (w->m.lusor.positum);
    CREDO_VERUM (w->m.causa_loci.mensura > ZEPHYRUM);
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_INSPECTIONIS + I);
    /* locus voluminis non redit */
    CREDO_VERUM (w->m.locus == NIHIL);
    _finire(w);
}

/* pictor_superior probationis: rectangulum plenum coloris proprii in
 * area data; aream et vocationes notat */
#define PICTORIS_SUPERIORIS_COLOR  0x12345678

nomen structura {
    i32 vocationes;
    s32 x;
    s32 y;
    s32 latitudo;
    s32 altitudo;
} PictumSuperius;

interior vacuum
_superius_pingere (
    vacuum* ctx,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo)
{
     PictumSuperius* s = (PictumSuperius*)ctx;
       ColorMandati  color;
              Fines  f;

    s->vocationes++;
    s->x         = x;
    s->y         = y;
    s->latitudo  = latitudo;
    s->altitudo  = altitudo;
    color.genus  = COLOR_MANDATI_RGBA;
    color.valor  = PICTORIS_SUPERIORIS_COLOR;
    f.x          = x + I;
    f.y          = y + I;
    f.latitudo   = II;
    f.altitudo   = II;
    mandata_rectangulum((Mandata*)mandata, f, color, VERUM);
}

interior vacuum
_sectio_pictor_superior (
    CredoContextus* c)
{
          Orbis* w = _orbem(c, _volumen(c, "mundus_pictor_superior",
              VERUM, II), LATITUDO, ALTITUDO);
    PictumSuperius s;
               i32 ante;

    memset(&s, ZEPHYRUM, magnitudo(s));
    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    CREDO_NECESSE (_quadrum(w) != NIHIL);
    mundus_latus_pictorem_superiorem_ponere(NIHIL, _superius_pingere,
        &s);
    CREDO_GRADUS ("sine pictore superiore nihil eius pingitur");
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w, PICTORIS_SUPERIORIS_COLOR),
        ZEPHYRUM);
    CREDO_GRADUS ("positus: semel per picturam, cum area picturae");
    mundus_latus_pictorem_superiorem_ponere(&w->m, _superius_pingere,
        &s);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w, PICTORIS_SUPERIORIS_COLOR),
        I);
    CREDO_AEQUALIS_I32 (s.vocationes, I);
    CREDO_AEQUALIS_S32 (s.latitudo, (s32)w->m.quadrum.latitudo);
    CREDO_VERUM (s.altitudo >= (s32)w->m.quadrum.altitudo);
    CREDO_VERUM (s.x >= ZEPHYRUM && s.y > ZEPHYRUM);
    CREDO_GRADUS ("sublatus: non iam vocatur");
    ante = s.vocationes;
    mundus_latus_pictorem_superiorem_ponere(&w->m, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32 (_plena_coloris(c, w, PICTORIS_SUPERIORIS_COLOR),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (s.vocationes, ante);
    _finire(w);
}

/* figurae domi factae sigilla brevia habent ("domi:..."): una in
 * alteram stans mutata scaenam tamen renovat, ne dimissa pingatur */
interior chorda
_fons_fungorum (
     vacuum* ctx,
     chorda  titulus,
    Piscina* piscina)
{
    (vacuum)ctx;
    (vacuum)titulus;
    redde filum_legere_totum(VIA_FUNGI, piscina);
}

interior vacuum
_sectio_propriae (
    CredoContextus* c)
{
                        Orbis* w = _orbem(c, _volumen(c,
                            "mundus_propriae", VERUM, II), LATITUDO,
                            ALTITUDO);
    MundusLatusScaenaMachinae  scaena;
                        Fines  pictura = { ZEPHYRUM, CAPUT_LATERIS,
                            LATITUDO, ALTITUDO - CAPUT_LATERIS };
                          i32  imagines = ZEPHYRUM;
                          i32  k;

    CREDO_NECESSE (w != NIHIL);
    (vacuum)_pulsus(w, ZEPHYRUM);
    mundus_latus_fontem_personae_ponere(&w->m, _fons_fungorum, NIHIL);
    mundus_latus_personam_propriam_addere(&w->m, "fungus primus",
        NIHIL);
    mundus_latus_personam_propriam_addere(&w->m, "fungus alter", NIHIL);
    mundus_latus_machinam_ponere(&w->m, VERUM);
    _premere(w, 'v');
    (vacuum)_pulsus(w, MUNDUS_LATUS_MORA_MOTUS);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_VERUM (mundus_latus_personam_ponere(&w->m, k & I
            ? "fungus alter" : "fungus primus"));
        (vacuum)_pulsus(w, ZEPHYRUM);
        (vacuum)_foramen_pictum(c, w, pictura, &imagines);
        CREDO_NECESSE (mundus_latus_scaena_machinae(&w->m, &scaena));
        CREDO_VERUM (chorda_aequalis_literis(w->m.sigillum_personae,
            k & I ? "domi:fungus alter" : "domi:fungus primus"));
        CREDO_VERUM (chorda_aequalis(w->m.sigillum_personae,
            chorda_ex_buffer((i8*)w->m.quadri_clavis,
            w->m.sigillum_personae.mensura)));
        CREDO_VERUM (scaena.locatae[I].statua == w->m.persona);
    }
    CREDO_GRADUS ("omnes personae ludi capiuntur; plena tabula negat");
    CREDO_VERUM (PERSONAE_LUDI < MUNDUS_LATUS_PROPRIAE);
    per (k = II; k < MUNDUS_LATUS_PROPRIAE; k++)
    {
        CREDO_VERUM (mundus_latus_personam_propriam_addere(&w->m,
            "fungus alter", NIHIL));
    }
    CREDO_FALSUM (mundus_latus_personam_propriam_addere(&w->m,
        "fungus nimius", NIHIL));
    CREDO_FALSUM (mundus_latus_personam_ponere(&w->m,
        "fungus nimius"));
    _finire(w);
}

hic_manens constans CredoSectio SECTIONES[] = {

    { "primum", _sectio_primum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ambulat", _sectio_ambulat, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quies", _sectio_quies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "focus", _sectio_focus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manus", _sectio_manus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "persona", _sectio_persona, NIHIL, NIHIL, NIHIL, NIHIL },
    { "successio", _sectio_successio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "propriae", _sectio_propriae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "humus", _sectio_humus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vacuum", _sectio_vacuum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "substitutus", _sectio_substitutus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "recusatum", _sectio_recusatum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "magnitudines", _sectio_magnitudines, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ostia", _sectio_ostia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ostia_plura", _sectio_ostia_plura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ostia_margo", _sectio_ostia_margo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ostia_altitudo", _sectio_ostia_altitudo, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "ostia_vacua", _sectio_ostia_vacua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "intrare", _sectio_intrare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "restitutio", _sectio_restitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ignota", _sectio_ignota, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tormentum", _sectio_tormentum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictor_superior", _sectio_pictor_superior, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "visus", _sectio_visus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "visus_ostium", _sectio_visus_ostium, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "visus_latus", _sectio_visus_latus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "machina", _sectio_machina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus_datus", _sectio_locus_datus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundus_latus", SECTIONES);
}
