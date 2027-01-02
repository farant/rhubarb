/* ambulator_nexus_scidulae.c - vide ambulator_nexus_scidulae.h */

#include "ambulator_nexus_scidulae.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_persona.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_stelae.h"
#include "sermo_bulla.h"
#include "statua_structor.h"
#include <stdio.h>
#include <string.h>

#define SEDES_INDICUM     "scidulae"
#define QUIES_PARANDI     0.7f       /* secundae */
#define SARCINA_LATINA    "linguae/latina"  /* ex qua radix nota fit */
#define SERIES_ELECTIONIS 0xE1EC7ULL
#define NUNTIUS_MANET     5.0f       /* secundae */
#define NUNTIUS_INTRAT    0.45f
#define OPERARII          IV         /* solum dum picturae leguntur */
#define FRONTIS_LATUS     512u
#define ANTE_GIGANTEM     3.4f       /* ut ambulator_praeda.c */

/* tituli linguarum ut in SCIDULARII_LINGUAE, ordine Linguae */
hic_manens constans character* constans TITULI_LINGUARUM[LINGUAE] = {
    "iaponica", "latina", "hebraica", "graeca", "cambrica"
};

/* tintinnum duplex sursum */
hic_manens constans SonitusParametra SONITUS_CAPTAE = {
    3.0f, 0.004f, 0.10f, 0.3f, 0.45f, 660.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    1.5f, 0.09f, 0.5f, 0.0f, 0.0f, 7000.0f, 0.0f, 0.0f, 0.45f, 0.0f
};


/* ==================================================
 * Quid lusori desit
 * ================================================== */

interior Lingua
_lingua_libri (
    i32 liber)
{
    i32 k;

    per (k = ZEPHYRUM; k + I < (i32)LINGUAE && strcmp(
        TITULI_LINGUARUM[k], SCIDULARII_LINGUAE[liber].lingua)
        != ZEPHYRUM; k++)
    {
    }
    redde (Lingua)k;
}

i32
ambulator_nexus_scidulae_numerus (
    constans Cursus* cursus)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < SCIDULARII_LIBRI; k++)
    {
        summa += eruditio_verba_numerare(
            &cursus->possessiones.eruditio, _lingua_libri(k));
    }
    redde summa;
}

interior chorda
_id (
    constans Scidula* scidula)
{
    chorda c;

    c.mensura  = (i32)strlen(scidula->id);
    c.datum    = (i8*)(vacuum*)(memoriae_index)scidula->id;
    redde c;
}

interior b32
_habetur (
      constans Cursus* cursus,
                  i32  liber,
     constans Scidula* scidula)
{
    redde eruditio_verbum_notum(&cursus->possessiones.eruditio,
            _lingua_libri(liber), _id(scidula))
        || eruditio_verbum_notum(&cursus->eruditio_addita,
            _lingua_libri(liber), _id(scidula));
}

interior b32
_inventa (
              vacuum* contextus,
                 i32  liber,
    constans Scidula* scidula)
{
    redde _habetur((constans Cursus*)contextus, liber, scidula);
}

/* quot scidulae pictae desint; @petita-ta earum in @capta */
interior i32
_desunt (
           constans Cursus* cursus,
                       i32  petita,
     AmbulatorScidulaCapta* capta)
{
    i32 numerus = ZEPHYRUM;
    i32 b;
    i32 k;

    per (b = ZEPHYRUM; b < SCIDULARII_LIBRI; b++)
    {
        constans ScidulariumIndex* index =
            &cursus->scidulae.visus->libri[b]->index;

        per (k = ZEPHYRUM; k < SCIDULARII_LOCI_LIBRI; k++)
        {
            constans Scidula* s = scidularium_scidula(index, k);

            si (   !s || s->id[ZEPHYRUM] == '\0'
                || s->picturarum == ZEPHYRUM || _habetur(cursus, b, s))
            {
                perge;
            }
            si (capta && numerus == petita)
            {
                capta->liber = b;
                capta->locus = k;
            }
            numerus++;
        }
    }
    redde numerus;
}


/* ==================================================
 * Paratio
 * ================================================== */

interior vacuum
_sonare (
              vacuum* contextus,
    ScidulariumSonus  sonus,
                 f32  lucrum,
                 f32  positio)
{
    Cursus* cursus = (Cursus*)contextus;

    si (cursus->scidulae.sonant)
    {
        (vacuum)sonus_brevis_sonare(&cursus->sonus,
            &cursus->scidulae.soni[sonus], lucrum
                * SCIDULARII_SONORUM_FORMAE[sonus].lucrum, positio);
    }
}

/* charta clara in margine aureo, tergum rubrum */
interior b32
_formam_struere (
    PraedaPictura* p,
          Piscina* piscina)
{
     StatuaStructor* s = statua_structor_creare(piscina);
                s32  charta = statua_structor_materia(s, 244.0f, 234.0f,
                    208.0f, FALSUM);
                s32 aurum  = statua_structor_materia(s, 236.0f, 184.0f,
                    72.0f, FALSUM);
                s32 imago  = statua_structor_materia(s, 46.0f, 96.0f,
                    138.0f, FALSUM);
                s32 tergum = statua_structor_materia(s, 128.0f, 34.0f,
                    30.0f, FALSUM);
    StereometriaVector imum;
    StereometriaVector mensura;

    memset(&imum, ZEPHYRUM, magnitudo(imum));
    imum.y     = -0.33f;
    mensura.x  = 0.46f;
    mensura.y  = 0.66f;
    mensura.z  = 0.030f;
    statua_structor_capsa(s, aurum, imum, mensura);
    imum.y     = -0.31f;
    imum.z     = 0.012f;
    mensura.x  = 0.42f;
    mensura.y  = 0.62f;
    statua_structor_capsa(s, charta, imum, mensura);
    imum.z     = -0.012f;
    statua_structor_capsa(s, tergum, imum, mensura);
    imum.y     = -0.16f;
    imum.z     = 0.018f;
    mensura.x  = 0.35f;
    mensura.y  = 0.42f;
    statua_structor_capsa(s, imago, imum, mensura);
    redde forma_locanda_finire(piscina, s, &p->nummus);
}

interior vacuum
_sonos_parare (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;
                  i32  k;

    per (k = ZEPHYRUM; k < (i32)SCIDULARII_SONI; k++)
    {
        (vacuum)sonus_brevis_parare(&cursus->sonus,
            SCIDULARII_SONORUM_FORMAE[k].titulus,
            &SCIDULARII_SONORUM_FORMAE[k].parametra, (i64)k + I,
            &s->soni[k]);
    }
    (vacuum)sonus_brevis_parare(&cursus->sonus, "scidula_capta",
        &SONITUS_CAPTAE, I, &s->sonus_captae);
    s->sonant = cursus->sonus.apertus;
}

/* radix ubi scidulae/ et linguae/ iacent, ex via sedis inventae */
interior character*
_radicem_invenire (
                Cursus* cursus,
    constans character* programma)
{
    constans character* sedes = sermo_sarcinam_invenire(SARCINA_LATINA,
        programma, cursus->piscina);
             character* radix;
                   i32  n;

    si (!sedes)
    {
        redde NIHIL;
    }
    n      = (i32)strlen(sedes) - (i32)strlen(SARCINA_LATINA);
    radix  = (character*)piscina_allocare(cursus->piscina, n + II);
    si (!radix)
    {
        redde NIHIL;
    }
    strcpy(radix, ".");
    si (n > I)
    {
        memcpy(radix, sedes, n - I);     /* sine virgula finali */
        radix[n - I] = '\0';
    }
    redde radix;
}

interior vacuum
_seminare (
    AmbulatorScidulae* s,
                  i64  semen)
{
    scidulae_praedam_incipere(&s->terrae, semen);
    scidulae_praedam_incipere(&s->antri, semen + I);
    sors_seminare(&s->sors, semen, SERIES_ELECTIONIS);
}

/* mundus idem semper eodem semine incipit: sors ergo ex hora primi
 * gradus quoque pendet, ne quisque ludus eandem scidulam primam det.
 * Passu fixo tempus ludi certum est, et series eadem */
interior vacuum
_sortem_miscere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (!s->mixta)
    {
        s->mixta = VERUM;
        _seminare(s, s->semen ^ ((i64)ambulator_nunc(cursus)
            * (i64)2654435761u));
    }
}

interior b32
_frontem_accipere (
    AmbulatorScidulaCapta* capta,
                      i32  liber,
                      i32  locus,
           PictrixTextura  frons)
{
    si (   !capta->petita || capta->adest || capta->liber != liber
        || capta->locus != locus)
    {
        redde FALSUM;
    }
    capta->frons = frons;
    capta->adest = VERUM;
    redde VERUM;
}

/* pictura ex operario: aut proximae est aut iam captae; si neutra eam
 * exspectat (servatum interea clausum), solvitur */
interior vacuum
_frons_parata (
            vacuum* contextus,
               i32  liber,
               i32  locus,
    PictrixTextura  frons)
{
               Cursus* cursus  = (Cursus*)contextus;
    AmbulatorScidulae* s       = &cursus->scidulae;
                  i32  k;

    si (   s->proxima_adest
        && _frontem_accipere(&s->proxima, liber, locus, frons))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < s->nuntiorum; k++)
    {
        si (_frontem_accipere(&s->nuntii[k], liber, locus, frons))
        {
            redde;
        }
    }
    si (frons.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, frons);
    }
}

interior vacuum
_frontem_petere (
                   Cursus* cursus,
    AmbulatorScidulaCapta* capta)
{
    si (!capta->petita)
    {
        capta->petita = VERUM;
        scidularium_visum_frontem_petere(cursus->scidulae.visus,
            capta->liber, capta->locus, FRONTIS_LATUS);
    }
}

vacuum
ambulator_nexus_scidulae_parare (
                Cursus* cursus,
    constans character* programma,
                   i64  semen)
{
           AmbulatorScidulae* s = &cursus->scidulae;
    ScidulariumVisusOptiones  o;

    s->semen = semen;
    _seminare(s, semen);
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.radix         = _radicem_invenire(cursus, programma);
    o.pictrix       = cursus->pro.pictrix;
    o.bibliotheca   = &cursus->bibliotheca;
    o.sonare        = _sonare;
    o.inventa       = _inventa;
    o.frons_parata  = _frons_parata;
    o.operarii      = cursus->tempus.passus.activus ? ZEPHYRUM
        : OPERARII;
    o.contextus  = cursus;
    o.mensa      = SCIDULARII_MENSA_NULLA;
    o.in_ludo    = VERUM;
    s->visus       = (ScidulariumVisus*)piscina_allocare_ordinatum(
        cursus->piscina, magnitudo(ScidulariumVisus), VIII);
    s->valet = o.radix && s->visus && scidularium_visum_creare(s->visus,
        &o, cursus->piscina);
    si (!s->valet)
    {
        imprimere("ambulator: no word cards (folder " SEDES_INDICUM
            ")\n");
        redde;
    }
    s->pingitur = _formam_struere(&s->pictura, cursus->piscina);
    _sonos_parare(cursus);
}


/* ==================================================
 * Cadere et capere
 * ================================================== */

/* sine morte nihil cadere potest: index tum non percurritur */
interior i32
_desunt_si_opus (
      constans Cursus* cursus,
       constans Pugna* pugna,
         constans f32* gigas)
{
    b32 opus = gigas != NIHIL;
    i32 k;

    per (k = ZEPHYRUM; k < pugna->eventuum && !opus; k++)
    {
        opus = pugna->eventus[k].genus == PUGNA_EVENTUS_MORITUR;
    }
    redde opus ? _desunt(cursus, ZEPHYRUM, NIHIL) : ZEPHYRUM;
}

vacuum
ambulator_nexus_scidulae_gradui (
            Cursus* cursus,
    constans Pugna* pugna)
{
             AmbulatorScidulae* s = &cursus->scidulae;
       constans AmbulatorGigas* g = &cursus->pugna.gigas;
                           f32  locus[III];
                  constans f32* gigas = NIHIL;

    si (!s->valet)
    {
        redde;
    }
    _sortem_miscere(cursus);
    si (g->victus)
    {
        constans PugnaCreatura* c = &pugna->creaturae[g->gigas.index];
                           f32  l = ANTE_GIGANTEM * g->mores.moles;

        locus[ZEPHYRUM]  = c->x + c->ante_x * l;
        locus[I]         = c->y;
        locus[II]        = c->z + c->ante_z * l;
        si (   pugna->terra
            && !pugna->terra->solum(pugna->terra->contextus,
                   locus[ZEPHYRUM], locus[II], &locus[I]))
        {
            locus[ZEPHYRUM]  = c->x;
            locus[I]         = c->y;
            locus[II]        = c->z;
        }
        gigas = locus;
    }
    scidulae_praedam_gradui(&s->terrae, &cursus->constitutio.scidulae,
        pugna, gigas, VERUM, _desunt_si_opus(cursus, pugna, s->terrae
        .gigas ? NIHIL : gigas), PUGNA_DT);
}

/* hypogeum: eadem regula, sed ludi a latere (turba, circus ...) nihil
 * dant: ibi centeni cadunt */
interior vacuum
_gradus_hypogei (
                      vacuum* contextus,
    constans HarenaDescensus* descensus,
              constans Pugna* pugna,
                         b32  locus_novus)
{
                     Cursus* cursus  = (Cursus*)contextus;
          AmbulatorScidulae* s       = &cursus->scidulae;
    constans HarenaHypogeum* h       = &descensus->hypogeum;
                        b32  cadunt =
                            !harena_descensus_extra_hypogeum(descensus);
                        f32  locus[III];
               constans f32* gigas = NIHIL;

    _sortem_miscere(cursus);
    si (locus_novus)
    {
        scidulae_praedam_colligere(&s->antri);
        redde;
    }
    si (cadunt && h->gigas_victus && h->gigantes.numerus > ZEPHYRUM)
    {
        constans PugnaCreatura* c = &pugna->creaturae[
            h->gigantes.singuli[h->gigantes.numerus - I].index];

        locus[ZEPHYRUM]  = c->x;
        locus[I]         = 0.0f;
        locus[II]        = c->z;
        gigas            = locus;
    }
    scidulae_praedam_gradui(&s->antri, &cursus->constitutio.scidulae,
        pugna, gigas, cadunt, _desunt_si_opus(cursus, pugna, s->antri
        .gigas ? NIHIL : gigas), PUGNA_DT);
}

interior vacuum
_locare_hypogei (
           vacuum* contextus,
    StatuaLocatae* index,
              f32  mundi)
{
    AmbulatorScidulae* s = &((Cursus*)contextus)->scidulae;

    si (s->pingitur)
    {
        praedam_locare(&s->pictura, index, NIHIL, &s->antri.praeda,
            0.0f, mundi);
    }
}

vacuum
ambulator_nexus_scidulae_hypogeo_ligare (
    Cursus* cursus)
{
    si (cursus->scidulae.valet)
    {
        ambulator_hypogeum_additum_ponere(cursus->hypogeum,
            _gradus_hypogei, _locare_hypogei, cursus);
    }
}

vacuum
ambulator_nexus_scidulae_locare (
           Cursus* cursus,
    StatuaLocatae* index,
              f32  pars,
              f32  mundi)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (s->pingitur)
    {
        praedam_locare(&s->pictura, index, &s->terrae.prior,
            &s->terrae.praeda, pars, mundi);
    }
}

/* scidula ex eis quae desunt, pari sorte. Redde: VERUM si verbum novum
 * didicit */
interior vacuum
_capturam_solvere (
                   Cursus* cursus,
    AmbulatorScidulaCapta* capta)
{
    si (capta->frons.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, capta->frons);
        capta->frons.ansa = ZEPHYRUM;
    }
    capta->petita  = FALSUM;
    capta->adest   = FALSUM;
}

/* proxima ex eis quae desunt, pari sorte. FALSUM: nihil deest */
interior b32
_proximam_eligere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;
                  i32  desunt;

    si (   s->proxima_adest && !_inventa(cursus, s->proxima.liber,
        scidularium_scidula(&s->visus->libri[s->proxima.liber]->index,
            s->proxima.locus)))
    {
        redde VERUM;
    }
    _capturam_solvere(cursus, &s->proxima);
    s->proxima_adest  = FALSUM;
    desunt            = _desunt(cursus, ZEPHYRUM, NIHIL);
    si (desunt > ZEPHYRUM)
    {
        (vacuum)_desunt(cursus, sors_intra(&s->sors, desunt),
            &s->proxima);
        s->proxima_adest = VERUM;
    }
    redde s->proxima_adest;
}

interior b32
_discere (
    Cursus* cursus)
{
         AmbulatorScidulae* s      = &cursus->scidulae;
     AmbulatorScidulaCapta  capta;
          constans Scidula* scidula;

    si (!_proximam_eligere(cursus))
    {
        redde FALSUM;
    }
    capta                  = s->proxima;
    memset(&s->proxima, ZEPHYRUM, magnitudo(s->proxima)); /* captura eam
                                                          * tenet */
    s->proxima_adest = FALSUM;
    scidula = scidularium_scidula(&s->visus->libri[capta.liber]->index,
        capta.locus);
    si (!eruditio_verbum_discere(&cursus->possessiones.eruditio,
        _lingua_libri(capta.liber), _id(scidula)))
    {
        _capturam_solvere(cursus, &capta);
        redde FALSUM;
    }
    imprimere("ambulator: scidula: %s %s\n",
        SCIDULARII_LINGUAE[capta.liber].lingua, scidula->id);
    s->novissima        = capta;
    s->novissima_adest  = VERUM;
    si (s->nuntiorum < AMBULATOR_SCIDULAE_NUNTII)
    {
        s->nuntii[s->nuntiorum++] = capta;
    }
    alioquin
    {
        _capturam_solvere(cursus, &capta);
    }
    redde VERUM;
}

interior vacuum
_captas_discere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;
                  s32  captae = scidulae_praedam_tradere(&s->terrae)
                      + scidulae_praedam_tradere(&s->antri);
                  b32 novae  = FALSUM;

    per (; captae > ZEPHYRUM; captae--)
    {
        novae = _discere(cursus) || novae;
    }
    si (novae)
    {
        scidularium_visum_inventa_ponere(s->visus);
        ambulator_nexus_stelae_eruditionem_dare(cursus);
        ambulator_nexus_servata_condere(cursus);
    }
}

vacuum
ambulator_nexus_scidulae_colligere (
    Cursus* cursus)
{
    si (!cursus->scidulae.valet)
    {
        redde;
    }
    scidulae_praedam_colligere(&cursus->scidulae.terrae);
    scidulae_praedam_colligere(&cursus->scidulae.antri);
    _captas_discere(cursus);
}

vacuum
ambulator_nexus_scidulae_oblivisci (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->scidulae.nuntiorum; k++)
    {
        _capturam_solvere(cursus, &cursus->scidulae.nuntii[k]);
    }
    cursus->scidulae.novissima_adest  = FALSUM;
    cursus->scidulae.nuntiorum        = ZEPHYRUM;
    cursus->scidulae.nuntii_tempus    = 0.0f;
}


/* ==================================================
 * Nuntius
 * ================================================== */

interior vacuum
_frontem_solvere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (s->frons.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, s->frons);
        s->frons.ansa = ZEPHYRUM;
    }
}

interior vacuum
_nuntium_incipere (
    Cursus* cursus)
{
        AmbulatorScidulae* s = &cursus->scidulae;
    AmbulatorScidulaCapta  n = s->nuntii[ZEPHYRUM];

    si (!scidularium_visum_imagines_licent(s->visus))
    {
        (vacuum)scidularium_visum_parare(s->visus);
    }
    _frontem_solvere(cursus);
    s->frons                        = n.frons;
    s->nuntii[ZEPHYRUM].frons.ansa  = ZEPHYRUM;
    sprintf(s->textus, "%.64s", scidularium_scidula(
        &s->visus->libri[n.liber]->index, n.locus)->sensus);
    titulum_schirmi_solvere(&s->visus->tituli, &s->sensus);
    titulum_schirmi_solvere(&s->visus->tituli, &s->titulus);
    memset(&s->sensus, ZEPHYRUM, magnitudo(s->sensus));
    memset(&s->titulus, ZEPHYRUM, magnitudo(s->titulus));
    si (s->sonant)
    {
        (vacuum)sonus_brevis_sonare(&cursus->sonus, &s->sonus_captae,
            0.6f, 0.0f);
    }
}

/* pictura proximae legitur dum persona sine hoste quiescit */
interior vacuum
_proximam_parare (
    Cursus* cursus,
       f32  secundae)
{
         AmbulatorScidulae* s = &cursus->scidulae;
     constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;

    /* prima statim, dum mundus adhuc oneratur */
    si (   !s->initium_actum && !cursus->in_electione)
    {
        s->initium_actum  = VERUM;
        s->quies          = QUIES_PARANDI;
    }
    alioquin si (   c->x != s->quies_x || c->z != s->quies_z
                 || ambulator_pugna_pugnatur(&cursus->pugna))
    {
        s->quies    = 0.0f;
        s->quies_x  = c->x;
        s->quies_z  = c->z;
        redde;
    }
    s->quies += secundae;
    si (   s->quies < QUIES_PARANDI || cursus->in_electione
        || cursus->in_hypogeo || !cursus->pro.pictrix
        || (s->proxima_adest && s->proxima.petita))
    {
        redde;
    }
    _sortem_miscere(cursus);
    s->quies = 0.0f;
    si (_proximam_eligere(cursus))
    {
        _frontem_petere(cursus, &s->proxima);
    }
}

b32
ambulator_nexus_scidulae_curare (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (!s->valet)
    {
        redde FALSUM;
    }
    _captas_discere(cursus);
    _proximam_parare(cursus, (f32)ms / 1000.0f);
    scidularium_visum_opera_curare(s->visus);
    si (s->nuntiorum == ZEPHYRUM || !cursus->pro.pictrix)
    {
        redde praeda_numerus(&s->terrae.praeda) > ZEPHYRUM;
    }
    si (!s->nuntii[ZEPHYRUM].adest)
    {
        /* capta antequam pictura eius parata erat */
        _frontem_petere(cursus, &s->nuntii[ZEPHYRUM]);
        redde VERUM;
    }
    si (s->nuntii_tempus <= 0.0f)
    {
        _nuntium_incipere(cursus);
        s->nuntii_tempus = 0.001f;
        redde VERUM;
    }
    s->nuntii_tempus += (f32)ms / 1000.0f;
    si (s->nuntii_tempus > NUNTIUS_MANET)
    {
        s->nuntii_tempus = 0.0f;
        s->nuntiorum--;
        memmove(s->nuntii, s->nuntii + I, s->nuntiorum
            * magnitudo(s->nuntii[ZEPHYRUM]));
        _frontem_solvere(cursus);
    }
    redde VERUM;
}

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

vacuum
ambulator_nexus_scidulae_nuntium_pingere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;
     ScidulariumVisus* v = s->visus;
                  f32  color[IV];
                  f32  vis;
                  f32  a;
                  f32  l;
                  f32  x;
                  f32  y;
                  i32  latitudo;
                  i32  altitudo;
                  i32  pixela;

    si (   !s->valet || s->nuntiorum == ZEPHYRUM || s->patet
        || s->nuntii_tempus <= 0.0f)
    {
        redde;
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    si (!imagines_schirmi_incipere(&v->imagines, latitudo, altitudo))
    {
        redde;
    }
    vis = _lenis(s->nuntii_tempus / NUNTIUS_INTRAT)
        * _lenis((NUNTIUS_MANET - s->nuntii_tempus) / NUNTIUS_INTRAT);
    a = (f32)altitudo * 0.34f;
    l = a * 2.0f / 3.0f;
    x = (f32)latitudo - (l + (f32)altitudo * 0.05f) * vis;
    y = (f32)altitudo * 0.24f;
    pixela = altitudo / 34u;
    color[ZEPHYRUM] = color[I] = color[II] = 0.0f;
    color[III] = 0.35f * vis;
    imagines_schirmi_rectangulum(&v->imagines, v->imagines.alba,
        x + a * 0.015f, y + a * 0.02f, l, a, color, FALSUM);
    color[ZEPHYRUM]  = color[I] = color[II] = 1.0f;
    color[III]       = vis;
    si (s->frons.ansa != ZEPHYRUM)
    {
        imagines_schirmi_rectangulum(&v->imagines, s->frons, x, y, l, a,
            color, FALSUM);
    }
    si (titulum_schirmi_parare(&v->tituli, &s->titulus,
        SCIDULARII_LINGUAE[s->nuntii[ZEPHYRUM].liber].nova, pixela))
    {
        titulum_schirmi_taenia(&v->tituli, &s->titulus, x + l * 0.5f,
            y - (f32)pixela * 1.1f, 1.0f, vis);
        titulum_schirmi_pingere(&v->tituli, &s->titulus, x + l * 0.5f,
            y - (f32)pixela * 1.1f, 1.0f, color);
    }
    si (titulum_schirmi_parare(&v->tituli, &s->sensus, s->textus,
        pixela * V / IV))
    {
        titulum_schirmi_taenia(&v->tituli, &s->sensus, x + l * 0.5f,
            y + a + (f32)pixela * 1.3f, 1.0f, vis);
        titulum_schirmi_pingere(&v->tituli, &s->sensus, x + l * 0.5f,
            y + a + (f32)pixela * 1.3f, 1.0f, color);
    }
    piscina_vacare(v->quadri);
}


/* ==================================================
 * Libri
 * ================================================== */

constans character*
ambulator_nexus_scidulae_negatio (
    constans Cursus* cursus)
{
    constans character* causa = ambulator_occupatio(cursus);

    si (!cursus->scidulae.valet || cursus->scidulae.visus->fractum)
    {
        redde "The cards are missing";
    }
    si (causa)
    {
        redde causa;
    }
    si (ambulator_unda_tenet(&cursus->unda))
    {
        redde "Stop surfing first";
    }
    redde ambulator_aliger_tenet(&cursus->aliger) ? "Land first"
        : NIHIL;
}

interior b32
_licet (
    constans Cursus* cursus)
{
    redde !cursus->scidulae.patet && cursus->pro.pictrix
        && !ambulator_nexus_scidulae_negatio(cursus)
        && ambulator_in_terra(cursus) && !cursus->in_electione
        && !cursus->in_hypogeo && !cursus->in_horto
        && !cursus->in_conclavi && !cursus->chartae_visus.patet
        && !cursus->officina.tabella.aperta
        && !cursus->officina.index.apertus
        && !cursus->artium.arbor.patet
        && !rota_patet(&cursus->rota.rota)
        && cursus->pernox.pernox.status == PERNOX_ABEST
        && !ambulator_stelae_tenet(&cursus->stelae);
}

b32
ambulator_nexus_scidulae_aperire (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (!_licet(cursus))
    {
        redde FALSUM;
    }
    s->patet            = VERUM;
    s->visus->exeundum  = FALSUM;
    ligamina_liberare(&s->visus->ligamina);
    scidularium_visum_inventa_ponere(s->visus);
    si (   s->novissima_adest && _inventa(cursus, s->novissima.liber,
        scidularium_scidula(&s->visus->libri[s->novissima.liber]->index,
            s->novissima.locus)))
    {
        /* ad scidulam novissimam */
        scidularium_visum_locum_ponere(s->visus, s->novissima.liber,
            s->novissima.locus);
        s->novissima_adest = FALSUM;
    }
    ambulator_nexus_persona_sistere(cursus);
    ambulator_cursorem_ponere(cursus, VERUM);
    redde VERUM;
}

b32
ambulator_nexus_scidulae_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    AmbulatorScidulae* s         = &cursus->scidulae;
                  i32  latitudo  = I;
                  i32  altitudo  = I;
                  b32  clavis   = e->genus == EVENTUS_CLAVIS_DEPRESSUS
                      && (e->datum.clavis.runa == 'i'
                          || e->datum.clavis.runa == 'I')
                      && e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
                      && !(e->datum.clavis.modificantes
                          & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT));

    si (!s->patet)
    {
        redde clavis && ambulator_nexus_scidulae_aperire(cursus);
    }
    si (clavis)
    {
        s->visus->exeundum = VERUM;
        redde VERUM;
    }
    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    scidularium_visum_eventum(s->visus, e, latitudo, altitudo);
    redde e->genus == EVENTUS_CLAVIS_DEPRESSUS
        || e->genus == EVENTUS_CLAVIS_LIBERATUS
        || e->genus == EVENTUS_TEXTUS
        || (e->genus >= EVENTUS_MUS_DEPRESSUS
            && e->genus <= EVENTUS_MUS_DUPLEX);
}

b32
ambulator_nexus_scidulae_notitiam (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    AmbulatorScidulae* s      = &cursus->scidulae;
                  i32  bullae = notitia->genus
                      == MODERAMEN_NOTITIA_MUTATA
                      ? notitia->lectio.bullae : ZEPHYRUM;

    si (!s->patet)
    {
        redde FALSUM;
    }
    scidularium_visum_notitiam(s->visus, notitia);
    /* bulla quae libros claudit foris nihil facit donec solvitur */
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = bullae;
    cursus->chartae_bullae   = bullae;
    ambulator_undam_exitum_tacere(&cursus->unda, (bullae
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

vacuum
ambulator_nexus_scidulae_agere (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorScidulae* s = &cursus->scidulae;
                  i32  latitudo;
                  i32  altitudo;

    si (!s->patet)
    {
        redde;
    }
    si (!scidularium_visum_paratum(s->visus) && !s->visus->fractum)
    {
        /* pars una per quadrum: limen interim videtur */
        (vacuum)scidularium_visum_parare(s->visus);
    }
    /* statim post partem ultimam: pictura mensuras suas poscit */
    s->secundae = ms > C ? 0.1f : (f32)ms / 1000.0f;
    si (scidularium_visum_paratum(s->visus) && !s->visus->fractum)
    {
        pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
        scidularium_visum_agere(s->visus, s->secundae, latitudo,
            altitudo);
    }
    si (s->visus->exeundum || s->visus->fractum)
    {
        s->patet            = FALSUM;
        s->visus->exeundum  = FALSUM;
        scidularium_visum_scidulas_solvere(s->visus);
        ambulator_cursorem_ponere(cursus, FALSUM);
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

vacuum
ambulator_nexus_scidulae_pingere (
    Cursus* cursus)
{
    hic_manens constans character* constans EXSPECTA =
        "Opening the binders...";
    hic_manens constans f32  COLOR[IV]  = { 0.93f, 0.89f, 0.80f, 1.0f };
    hic_manens constans f32  NIGER[IV]  = { 0.05f, 0.03f, 0.02f, 1.0f };
          AmbulatorScidulae* s          = &cursus->scidulae;
           ScidulariumVisus* v          = s->visus;
                        i32  latitudo;
                        i32  altitudo;

    si (scidularium_visum_paratum(v))
    {
        scidularium_visum_pingere(v, s->secundae);
        s->secundae = 0.0f;
        redde;
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    si (   !scidularium_visum_imagines_licent(v)
        || !imagines_schirmi_incipere(&v->imagines, latitudo, altitudo))
    {
        redde;
    }
    imagines_schirmi_rectangulum(&v->imagines, v->imagines.alba, 0.0f,
        0.0f, (f32)latitudo, (f32)altitudo, NIGER, FALSUM);
    si (titulum_schirmi_parare(&v->tituli, &s->titulus, EXSPECTA,
        altitudo / 28u))
    {
        titulum_schirmi_pingere(&v->tituli, &s->titulus,
            (f32)latitudo * 0.5f, (f32)altitudo * 0.5f, 1.0f, COLOR);
    }
    piscina_vacare(v->quadri);
}

vacuum
ambulator_nexus_scidulae_restituere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;
                  i32  k;

    si (!s->valet)
    {
        redde;
    }
    /* opera in via abiciuntur: quod petitum erat numquam veniret */
    scidularium_visum_restituere(s->visus);
    _capturam_solvere(cursus, &s->proxima);
    per (k = ZEPHYRUM; k < s->nuntiorum; k++)
    {
        _capturam_solvere(cursus, &s->nuntii[k]);
    }
    _frontem_solvere(cursus);
    titulum_schirmi_oblivisci(&s->titulus);
    titulum_schirmi_oblivisci(&s->sensus);
    s->nuntii_tempus = 0.0f;       /* nuntius qui videbatur redit */
}

vacuum
ambulator_nexus_scidulae_claudere (
    Cursus* cursus)
{
    AmbulatorScidulae* s = &cursus->scidulae;

    si (!s->valet)
    {
        redde;
    }
    ambulator_nexus_scidulae_oblivisci(cursus);
    _capturam_solvere(cursus, &s->proxima);
    _frontem_solvere(cursus);
    titulum_schirmi_solvere(&s->visus->tituli, &s->titulus);
    titulum_schirmi_solvere(&s->visus->tituli, &s->sensus);
    scidularium_visum_solvere(s->visus);
    scidularium_visum_destruere(s->visus);
    s->valet = FALSUM;
}
