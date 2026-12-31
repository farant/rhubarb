/* harena_furtum.c - vide harena_furtum.h */

#include "harena_furtum.h"
#include <math.h>
#include <string.h>

#define DT               PUGNA_DT
#define RAPULI_RADIUS    0.27f
#define CUSTODIS_RADIUS  0.36f
#define CELERITAS        4.7f
#define TRAHENTIS        2.7f
#define ACER             16.0f         /* celeritas ad petitam, per s */
#define FUNIS            0.8f          /* rem post se trahit */
#define CAPIENDI         1.35f
#define LATENDI_GRADUS   XX
#define IACENDI_GRADUS   L
#define TUTI_GRADUS      XC
#define PIPITUS_GRADUS   LX
#define PIPITUS_AUDITUR  9.5f
#define AMBULAT          1.7f
#define QUAERENTIS       2.2f
#define PORTANTIS        2.0f
#define PETENTIS         3.7f
#define VISUS            FURTI_VISUS
#define VISUS_ANGULUS    FURTI_VISUS_ANGULUS
#define SENTIT           1.2f          /* etiam a tergo */
#define PROPE            1.8f          /* citius suspicatur */
#define TRACTUS_AUDITUR  2.5f
#define TANGIT           0.95f
#define CURA_DUBITAT     0.35f
#define EXCLAMAT_GRADUS  XXIV
#define OBLIVIO_GRADUS   CXX
#define REI_VISUS        3.5f
#define REI_MORA         XC            /* humi iacens notatur */
#define CORVI_CELERITAS  2.4f
#define PELLENDI_GRADUS  CXX
#define SENTENTIAE       IV
#define VOX_ALTA         1.6f
#define CORVI_VOX_ALTA   2.2f
#define CORVI_PATIENTIA  M
#define MACHINAE_MANUS   1.6f          /* cella eius clausa est */
#define MACHINAE_QUIES   CCXL          /* post usum */
#define ADVOCATI         2.6f
#define CANTU_CAPTI      1.1f          /* initio; crescit */
#define CANTU_CAPTI_MAX  2.2f
#define CANTUS_CRESCIT   D             /* gradus ad summam */
#define CANTUS_PROPE     1.9f
#define PRIMUM           XIV          /* solum primum */
#define CUSTODIS_SOLA    III          /* sola gigantis: numquam */
#define ITERATIO         XVIII        /* sola inter furta */

nomen enumeratio {
    VOX_DUBITAT = ZEPHYRUM,            /* aliquid vidit aut audivit */
    VOX_EXCLAMAT,
    VOX_RAPUM,                         /* rapulum vacuum videt */
    VOX_ABEST,                         /* res sua deest */
    VOX_CEPIT,
    VOX_REPOSUIT,
    VOX_NIHIL,                         /* frustra quaesivit */
    VOX_ANGULUS,                       /* in angulum fugit */
    VOX_LABORAT,
    VOX_ADVOCATUR,
    VOX_SISTIT,
    VOX_AUSCULTAT,
    VOX_EVIGILAT,
    CORVUS_SALVE,
    CORVUS_FESTINA,
    CORVUS_OPTIME,
    CORVUS_EHEU,
    CORVUS_PATET,
    VOCUM_CAUSAE
} FurtiVoxCausa;

hic_manens constans character* constans
VERBA[VOCUM_CAUSAE][SENTENTIAE] = {
    { "?", "Hm?", "Who's|there?", "What was|that?" },
    { "Hey!", "Thief!", "Put that|back!", "Stop,|turnip!" },
    { "A turnip.", "Lost,|little one?", "Hello,|turnip.",
        "Not from|my garden." },
    { "It was|right here!", "Not again!", "Gerald?|Was it you?",
        "I just had|it..." },
    { "Mine!", "Got it!", "Thank you.", "Bad turnip!" },
    { "There.", "Stay.", "Better.", "Where was|I?" },
    { "Must be|the wind.", "Turnips don't|squeak.", "Nothing.",
        "I need|a nap." },
    { "Not the|crow's side.", "Fine. Keep|running.", "Hmph.",
        "I don't go|in there." },
    { "La la la.", "Hmm hm hm.", "Nice and|tidy.",
        "Where's my|other sock?" },
    { "What now?", "Who turned|that on?", "Coming,|coming.",
        "Not that|thing again." },
    { "Off.", "Quiet|at last.", "Silly thing.", "And stay|off." },
    { "Ooooh.", "La la|la...", "So pretty.", "That song..." },
    { "Where|was I?", "Hm? What?", "Oh. It|stopped.",
        "I had a|lovely dream." },
    { "Salve,|rapule!", "Tria|desidero.", "Fer mihi|haec tria.",
        "Salve,|parve fur!" },
    { "Festina|lente.", "Exspecto...", "Ubi est?", "Cras?|Hodie!" },
    { "Optime!", "Pulchrum!", "Hoc meum|est.", "Bene|factum!" },
    { "Eheu.", "Iterum!", "Paene...", "Surge,|rapule." },
    { "Via patet!", "Ecce|ianua!", "Vale,|rapule!", "I, curre!" }
};

hic_manens constans character* constans TITULI[FURTI_RERUM_GENERA] = {
    "ladle", "lantern", "cheese", "nightcap", "sock", "teapot"
};

hic_manens constans character* constans
MACHINARUM_TITULI[FURTI_MACHINARUM_GENERA] = {
    "sprinkler", "kettle", "music box"
};


/* ==================================================
 * Adiumenta
 * ================================================== */

interior f32
_normare (
    f32* x,
    f32* z)
{
    f32 l = (f32)sqrt((f64)(*x * *x + *z * *z));

    si (l > 0.0001f)
    {
        *x /= l;
        *z /= l;
    }
    redde l;
}

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

/* aspectum lente ad directionem unitatis vertere */
interior vacuum
_convertere (
     f32* ante_x,
     f32* ante_z,
     f32  x,
     f32  z,
     f32  vis)
{
    f32 a = *ante_x + (x - *ante_x) * vis;
    f32 b = *ante_z + (z - *ante_z) * vis;

    si (_normare(&a, &b) < 0.05f)
    {
        a = -z;                        /* prorsus aversus */
        b = x;
    }
    *ante_x = a;
    *ante_z = b;
}

interior PugnaCreatura*
_corpus (
                   Pugna* p,
    constans FurtiCustos* g)
{
    redde &p->creaturae[g->creatura];
}

constans character*
harena_furti_titulus (
    FurtiGenus genus)
{
    redde (i32)genus < FURTI_RERUM_GENERA ? TITULI[genus] : "";
}

constans character*
harena_furti_machinae_titulus (
    FurtiMachinaGenus genus)
{
    redde (i32)genus < FURTI_MACHINARUM_GENERA
        ? MACHINARUM_TITULI[genus] : "";
}

i32
harena_furti_redditae (
    constans HarenaFurtum* f)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        numerus += f->res[k].status == FURTI_RES_REDDITA ? I : ZEPHYRUM;
    }
    redde numerus;
}

interior vacuum
_rem_ponere (
          FurtiRes* r,
    FurtiResStatus  status)
{
    r->status = status;
    r->gradus = ZEPHYRUM;
}


/* ==================================================
 * Voces: sedes una cuique loquenti
 * ================================================== */

interior vacuum
_loqui (
     HarenaFurtum* f,
              i32  loquens,
    FurtiVoxCausa  causa)
{
    HarenaVox* vox  = &f->voces[loquens];
          i32  k    = sors_intra(&f->sors, SENTENTIAE);

    k             = k == f->vox_prior ? (k + I) % SENTENTIAE : k;
    /* bestiola alia rapulum non vocatur */
    si (   f->forma != ASSECLA_SIMPLEX && strstr(VERBA[causa][k],
        "urnip"))
    {
        k = (k + I) % SENTENTIAE;
    }
    f->vox_prior  = k;
    memset(vox, ZEPHYRUM, magnitudo(*vox));
    vox->adest    = VERUM;
    vox->cogitat  = causa == VOX_DUBITAT || causa == VOX_NIHIL
        || causa == VOX_LABORAT;
    vox->loquens  = loquens;
    vox->textus   = VERBA[causa][k];
    vox->duratio  = LXXX + (i32)strlen(vox->textus) * III;
    si (loquens == FURTI_VOX_CORVI)
    {
        f->silentium = ZEPHYRUM;
    }
}

interior vacuum
_voces_gradi (
      HarenaFurtum* f,
    constans Pugna* p)
{
    i32 k;

    per (k = ZEPHYRUM; k <= FURTI_VOX_CORVI; k++)
    {
        HarenaVox* vox = &f->voces[k];

        si (!vox->adest)
        {
            perge;
        }
        vox->adest = ++vox->gradus < vox->duratio;
        si (k == FURTI_VOX_CORVI)
        {
            vox->x = f->corvus.x;
            vox->y = CORVI_VOX_ALTA;
            vox->z = f->corvus.z;
            perge;
        }
        vox->x = p->creaturae[f->custodes[k].creatura].x;
        vox->y = VOX_ALTA;
        vox->z = p->creaturae[f->custodes[k].creatura].z;
    }
    f->corvus.loquitur = f->voces[FURTI_VOX_CORVI].adest;
}


/* ==================================================
 * Rapulum
 * ================================================== */

s32
harena_furti_proxima (
    constans HarenaFurtum* f,
           constans Pugna* pugna)
{
    constans PugnaAthleta* a       = &pugna->athletae[ZEPHYRUM];
                      f32  minima  = CAPIENDI;
                      s32  optima  = -1;
                      i32  k;

    si (f->tenet >= 0 || f->iacet)
    {
        redde -1;
    }
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        constans FurtiRes* r = &f->res[k];
                      f32  l = _distantia(r->x - a->x, r->z - a->z);

        si (   (r->status == FURTI_RES_DOMI
            || r->status == FURTI_RES_HUMI) && l < minima)
        {
            minima = l;
            optima = (s32)k;
        }
    }
    redde optima;
}

s32
harena_furti_machina_proxima (
    constans HarenaFurtum* f,
           constans Pugna* pugna)
{
    constans PugnaAthleta* a       = &pugna->athletae[ZEPHYRUM];
                      s32  res     = harena_furti_proxima(f, pugna);
                      f32  minima  = MACHINAE_MANUS;
                      s32  optima  = -1;
                      i32  k;

    si (f->tenet >= 0 || f->iacet)
    {
        redde -1;
    }
    si (res >= 0)
    {
        minima = _distantia(f->res[res].x - a->x, f->res[res].z - a->z);
    }
    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        constans FurtiMachina* m = &f->machinae[k];
                          f32  l = _distantia(m->x - a->x, m->z - a->z);

        si (!m->agit && !m->quiescit && l < minima)
        {
            minima = l;
            optima = (s32)k;
        }
    }
    redde optima;
}

interior vacuum
_relinquere (
    HarenaFurtum* f)
{
    FurtiRes* r = &f->res[f->tenet];

    _rem_ponere(r, FURTI_RES_HUMI);
    furti_corpus_coercere(&f->campus, VERUM, 0.3f, &r->x, &r->z);
    f->tenet = -1;
}

/* res in tapeto: ad locum suum salit */
interior vacuum
_reddere (
    HarenaFurtum* f)
{
    s32 k = f->tenet;

    _rem_ponere(&f->res[k], FURTI_RES_REDDITA);
    f->tenet            = -1;
    f->eventus.reddita  = k;
    f->corvus.gestus    = LX;
    si (harena_furti_redditae(f) == FURTI_RES)
    {
        f->phasis = FURTUM_AD_ARMARIUM;
        f->gradus = ZEPHYRUM;
    }
    _loqui(f, FURTI_VOX_CORVI, CORVUS_OPTIME);
}

/* quisquam custodum rapulum petens nunc videt */
interior b32
_petitur_visum (
    constans HarenaFurtum* f)
{
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        constans FurtiCustos* g = &f->custodes[k];

        si (   g->adest && g->videt && (g->opus == CUSTOS_PETIT
            || g->opus == CUSTOS_EXCLAMAT))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_latebram_curare (
      HarenaFurtum* f,
    constans Pugna* p)
{
    constans PugnaAthleta* a        = &p->athletae[ZEPHYRUM];
                character  littera  = furti_campi_littera(&f->campus,
                    a->x, a->z);
                b32 latebat         = f->latet;

    f->sub_mensa  = littera == 't';
    f->latet      = (latebat || !_petitur_visum(f)) && f->tenet < 0
        && !f->cantat
        && !f->iacet && (littera == 't' || (littera == 'v'
        && f->quietum >= LATENDI_GRADUS));
    f->eventus.latuit = f->latet && !latebat;
}

interior vacuum
_rapulum_movere (
              HarenaFurtum* f,
                     Pugna* p,
    constans PugnaVoluntas* v)
{
    PugnaAthleta* a = &p->athletae[ZEPHYRUM];
             f32  x = v->x;
             f32  z = v->z;
             f32  l = _normare(&x, &z);
             f32  petita_x;
             f32  petita_z;
             f32  celeritas = f->tenet >= 0 ? TRAHENTIS : CELERITAS;

    l         = l < 0.1f || f->iacet ? 0.0f : l > 1.0f ? 1.0f : l;
    petita_x  = x * l * celeritas;
    petita_z  = z * l * celeritas;
    /* iacens ictu labitur */
    celeritas  = (f->iacet ? 5.0f : ACER) * DT;
    x          = petita_x - f->vx;
    z          = petita_z - f->vz;
    si (_normare(&x, &z) > celeritas)
    {
        petita_x = f->vx + x * celeritas;
        petita_z = f->vz + z * celeritas;
    }
    f->vx  = petita_x;
    f->vz  = petita_z;
    a->x   += f->vx * DT;
    a->z   += f->vz * DT;
    furti_corpus_coercere(&f->campus, FALSUM, RAPULI_RADIUS, &a->x,
        &a->z);
    f->it = l > 0.0f;
    si (f->it)
    {
        x = f->vx;
        z = f->vz;
        si (_normare(&x, &z) > 0.1f)
        {
            _convertere(&a->ante_x, &a->ante_z, x, z, 0.25f);
        }
        f->passus_iter  += DT * (f->tenet >= 0 ? 0.6f : 1.0f);
        f->quietum      = ZEPHYRUM;
    }
    alioquin
    {
        f->quietum++;
    }
    si (f->tenet >= 0)
    {
        FurtiRes* r = &f->res[f->tenet];

        x = r->x - a->x;
        z = r->z - a->z;
        l = _normare(&x, &z);
        si (l > FUNIS)
        {
            r->x = a->x + x * FUNIS;
            r->z = a->z + z * FUNIS;
        }
    }
}

interior vacuum
_pipire (
      HarenaFurtum* f,
    constans Pugna* p)
{
    constans PugnaAthleta* a = &p->athletae[ZEPHYRUM];
                      i32  k;

    f->eventus.pipiit  = VERUM;
    f->pipitus_mora    = PIPITUS_GRADUS;
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        FurtiCustos* g = &f->custodes[k];

        si (   !g->adest || g->opus > CUSTOS_QUAERIT
            || g->opus == CUSTOS_ADVOCATUR || g->opus == CUSTOS_SISTIT
            || furti_in_angulo(&f->campus, a->x, a->z)
            || _distantia(p->creaturae[g->creatura].x - a->x,
                p->creaturae[g->creatura].z - a->z) > PIPITUS_AUDITUR)
        {
            perge;
        }
        g->opus              = CUSTOS_QUAERIT;
        g->gradus            = ZEPHYRUM;
        g->mora              = CXX;
        g->meta_x            = a->x;
        g->meta_z            = a->z;
        g->onus              = -1;
        f->eventus.dubitant  |= I << k;
        _loqui(f, k, VOX_DUBITAT);
    }
}

interior vacuum
_iussa_curare (
              HarenaFurtum* f,
                     Pugna* p,
    constans PugnaVoluntas* v)
{
    PugnaAthleta* a       = &p->athletae[ZEPHYRUM];
             b32  ictus   = v->ictus && !f->prior_ictus;
             b32  saltus  = v->saltus && !f->prior_saltus;
             s32  k;

    f->prior_ictus   = v->ictus;
    f->prior_saltus  = v->saltus;
    f->pipitus_mora  -= f->pipitus_mora ? I : ZEPHYRUM;
    si (f->iacet)
    {
        redde;
    }
    si (saltus && !f->pipitus_mora)
    {
        _pipire(f, p);
    }
    si (ictus && f->tenet >= 0)
    {
        f->eventus.relicta = f->tenet;
        _relinquere(f);
    }
    alioquin si (ictus)
    {
        s32 machina = harena_furti_machina_proxima(f, p);

        k = harena_furti_proxima(f, p);
        si (machina >= 0)
        {
            f->machinae[machina].agit    = VERUM;
            f->machinae[machina].gradus  = ZEPHYRUM;
            f->machinae[machina].usus++;
            f->eventus.accensa = machina;
        }
        alioquin si (k < 0)
        {
            f->eventus.negatum = VERUM;
        }
        alioquin
        {
            _rem_ponere(&f->res[k], FURTI_RES_TRAHITUR);
            f->tenet          = k;
            f->eventus.capta  = k;
        }
    }
    si (f->tenet >= 0 && furti_in_tapeto(&f->campus, a->x, a->z))
    {
        _reddere(f);
    }
    alioquin si (   f->tenet >= 0
                 && furti_in_tapeto(&f->campus, f->res[f->tenet].x,
                    f->res[f->tenet].z))
    {
        _reddere(f);
    }
}


/* ==================================================
 * Custodes
 * ================================================== */

interior vacuum
_opus_ponere (
     FurtiCustos* g,
    CustodisOpus  opus,
             i32  mora)
{
    g->opus    = opus;
    g->gradus  = ZEPHYRUM;
    g->mora    = mora;
}

interior vacuum
_motum_ponere (
    PugnaCreatura* c,
       PugnaMotus  motus)
{
    si (c->motus != motus)
    {
        c->motus   = motus;
        c->tempus  = 0.0f;
    }
}

interior vacuum
_stare (
    PugnaCreatura* c)
{
    /* saltum limacis inceptum finit */
    si (c->genus != PUGNA_LIMAX || c->motus != PUGNA_SALIT)
    {
        _motum_ponere(c, PUGNA_QUIESCIT);
    }
}

interior vacuum
_spectare (
    PugnaCreatura* c,
              f32  x,
              f32  z,
              f32  vis)
{
    x -= c->x;
    z -= c->z;
    si (_normare(&x, &z) > 0.05f)
    {
        _convertere(&c->ante_x, &c->ante_z, x, z, vis);
    }
}

/* passus unus ad metam. Redde: pervenit. Limax per saltus it: dum
 * comprimitur stat, in aere tanto celerius fertur */
interior b32
_ire (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
            FurtiCustos* g,
                    f32  meta_x,
                    f32  meta_z,
                    f32  celeritas,
                    f32  satis)
{
    PugnaCreatura* c = _corpus(p, g);
              f32  x;
              f32  z;

    si (_distantia(meta_x - c->x, meta_z - c->z) < satis)
    {
        _stare(c);
        redde VERUM;
    }
    si (!furti_viam_petere(&f->campus, &g->via, VERUM, c->x, c->z,
        meta_x, meta_z, &x, &z))
    {
        _stare(c);
        redde VERUM;
    }
    x -= c->x;
    z -= c->z;
    si (_normare(&x, &z) < 0.001f)
    {
        redde FALSUM;
    }
    _convertere(&c->ante_x, &c->ante_z, x, z, 0.16f);
    si (c->genus == PUGNA_LIMAX)
    {
        f32 parat = m->limax_compressio * 0.6f;

        si (c->motus == PUGNA_SALIT)
        {
            celeritas *= (m->limax_saltus + parat) / m->limax_saltus;
        }
        alioquin
        {
            _motum_ponere(c, PUGNA_COMPRIMITUR);
            si (c->tempus < parat)
            {
                redde FALSUM;
            }
            _motum_ponere(c, PUGNA_SALIT);
        }
    }
    alioquin
    {
        _motum_ponere(c, PUGNA_AMBULAT);
    }
    c->x += x * celeritas * DT;
    c->z += z * celeritas * DT;
    furti_corpus_coercere(&f->campus, VERUM, CUSTODIS_RADIUS, &c->x,
        &c->z);
    redde FALSUM;
}

interior b32
_videre (
     constans HarenaFurtum* f,
    constans PugnaCreatura* c,
                       f32  x,
                       f32  z,
                       f32  visus)
{
    f32 d_x  = x - c->x;
    f32 d_z  = z - c->z;
    f32 l    = _normare(&d_x, &d_z);

    si (l > visus)
    {
        redde FALSUM;
    }
    si (   l > SENTIT
        && d_x * c->ante_x + d_z * c->ante_z < VISUS_ANGULUS)
    {
        redde FALSUM;
    }
    redde furti_campus_videt(&f->campus, c->x, c->z, x, z);
}

/* ad iter suum redit */
interior vacuum
_redire (
    FurtiCustos* g)
{
    g->onus = -1;
    g->cura = 0.0f;
    _opus_ponere(g, CUSTOS_IT, ZEPHYRUM);
}

interior vacuum
_exclamare (
    HarenaFurtum* f,
             i32  index)
{
    FurtiCustos* g = &f->custodes[index];

    g->cura    = 1.0f;
    g->onus    = -1;
    g->caecus  = ZEPHYRUM;
    _opus_ponere(g, CUSTOS_EXCLAMAT, EXCLAMAT_GRADUS);
    f->eventus.exclamant |= I << index;
    _loqui(f, index, VOX_EXCLAMAT);
}

/* quantum suspicetur, et si satis, quid agat */
interior vacuum
_suspicari (
      HarenaFurtum* f,
             Pugna* p,
               i32  index)
{
               FurtiCustos* g = &f->custodes[index];
             PugnaCreatura* c = _corpus(p, g);
     constans PugnaAthleta* a = &p->athletae[ZEPHYRUM];
                       f32  l = _distantia(a->x - c->x, a->z - c->z);
                       f32  prior = g->cura;
                       b32  tutus = furti_in_angulo(&f->campus, a->x,
                           a->z);

    g->videt = !f->latet && !f->iacet && !tutus && _videre(f, c, a->x,
        a->z, VISUS);
    si (g->opus > CUSTOS_QUAERIT)
    {
        redde;
    }
    si (f->tenet >= 0 && g->videt)
    {
        g->cura += DT * (l < PROPE ? 5.0f : 2.2f);
    }
    alioquin si (   f->tenet >= 0 && f->it && l < TRACTUS_AUDITUR
                 && !tutus)
    {
        g->cura += DT * 0.8f;
    }
    alioquin
    {
        g->cura -= DT * 0.35f;
        g->cura = g->cura < 0.0f ? 0.0f : g->cura;
    }
    si (g->videt && f->tenet < 0 && !g->silet && l < 4.0f)
    {
        g->silet = DC;
        _loqui(f, index, VOX_RAPUM);
    }
    si (g->cura >= 1.0f && g->videt)
    {
        _exclamare(f, index);
        redde;
    }
    g->cura = g->cura > 1.0f ? 1.0f : g->cura;
    si (g->cura >= CURA_DUBITAT && f->tenet >= 0)
    {
        si (prior < CURA_DUBITAT)
        {
            f->eventus.dubitant |= I << index;
            _loqui(f, index, VOX_DUBITAT);
        }
        g->meta_x  = a->x;
        g->meta_z  = a->z;
        g->mora    = LXXX;
        si (g->opus != CUSTOS_QUAERIT)
        {
            _opus_ponere(g, CUSTOS_QUAERIT, LXXX);
        }
    }
}

/* res humi relicta: videtur, sumitur, domum fertur */
interior b32
_rem_notare (
      HarenaFurtum* f,
    constans Pugna* p,
       FurtiCustos* g,
               i32  mora)
{
    constans PugnaCreatura* c = &p->creaturae[g->creatura];
                       i32  k;

    si (g->onus >= 0)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        constans FurtiRes* r = &f->res[k];

        si (   r->status == FURTI_RES_HUMI && r->gradus >= mora
            && !furti_in_angulo(&f->campus, r->x, r->z)
            && _videre(f, c, r->x, r->z, REI_VISUS))
        {
            g->onus = (s32)k;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* rem petitam adit et sumit. FALSUM: iam non iacet */
interior b32
_rem_petere (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    f32  celeritas)
{
    FurtiCustos* g = &f->custodes[index];
       FurtiRes* r = &f->res[g->onus];

    si (r->status != FURTI_RES_HUMI)
    {
        g->onus = -1;
        redde FALSUM;
    }
    si (_ire(f, p, m, g, r->x, r->z, celeritas, 0.8f))
    {
        _rem_ponere(r, FURTI_RES_PORTATUR);
        _opus_ponere(g, CUSTOS_PORTAT, ZEPHYRUM);
        _loqui(f, index, VOX_CEPIT);
    }
    redde VERUM;
}

interior vacuum
_tangere (
    HarenaFurtum* f,
           Pugna* p,
             i32  index)
{
      FurtiCustos* g = &f->custodes[index];
    PugnaCreatura* c = _corpus(p, g);
     PugnaAthleta* a = &p->athletae[ZEPHYRUM];
              f32  x = a->x - c->x;
              f32  z = a->z - c->z;

    si (_normare(&x, &z) < 0.001f)
    {
        x = c->ante_x;
        z = c->ante_z;
    }
    f->vx     = x * 4.5f;
    f->vz     = z * 4.5f;
    f->iacet  = IACENDI_GRADUS;
    f->tutum  = TUTI_GRADUS + IACENDI_GRADUS;
    f->tacta++;
    f->eventus.tactum   = VERUM;
    si (f->tenet < 0)
    {
        _redire(g);
        redde;
    }
    g->onus = f->tenet;
    _rem_ponere(&f->res[f->tenet], FURTI_RES_PORTATUR);
    f->tenet = -1;
    _opus_ponere(g, CUSTOS_PORTAT, ZEPHYRUM);
    _loqui(f, index, VOX_CEPIT);
    si (!f->voces[FURTI_VOX_CORVI].adest)
    {
        _loqui(f, FURTI_VOX_CORVI, CORVUS_EHEU);
    }
}

interior vacuum
_petere (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
               FurtiCustos* g = &f->custodes[index];
             PugnaCreatura* c = _corpus(p, g);
     constans PugnaAthleta* a = &p->athletae[ZEPHYRUM];

    /* res ipsa magis placet quam fur */
    si (   f->tenet < 0 && _rem_notare(f, p, g, ZEPHYRUM)
        && _rem_petere(f, p, m, index, PETENTIS))
    {
        redde;
    }
    si (furti_in_angulo(&f->campus, a->x, a->z))
    {
        _loqui(f, index, VOX_ANGULUS);
        _redire(g);
        redde;
    }
    si (g->videt)
    {
        g->caecus = ZEPHYRUM;
        g->meta_x = a->x;
        g->meta_z = a->z;
    }
    alioquin si (++g->caecus > OBLIVIO_GRADUS)
    {
        _opus_ponere(g, CUSTOS_QUAERIT, XC);
        redde;
    }
    si (   !f->tutum && g->videt && _distantia(a->x - c->x, a->z - c->z)
            < TANGIT)
    {
        _tangere(f, p, index);
        redde;
    }
    si (   _ire(f, p, m, g, g->meta_x, g->meta_z, PETENTIS, 0.5f)
        && !g->videt)
    {
        _opus_ponere(g, CUSTOS_QUAERIT, XC);
    }
}

interior vacuum
_portare (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
      FurtiCustos* g = &f->custodes[index];
    PugnaCreatura* c = _corpus(p, g);
         FurtiRes* r = &f->res[g->onus];
              b32  pervenit = _ire(f, p, m, g, r->domus_x, r->domus_z,
                  PORTANTIS, 0.9f);
              i32 k;

    r->x = c->x;
    r->z = c->z;
    si (!pervenit)
    {
        redde;
    }
    f->eventus.domum  = g->onus;
    r->x              = r->domus_x;
    r->z              = r->domus_z;
    _rem_ponere(r, FURTI_RES_DOMI);
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        si (f->custodes[k].res == g->onus)
        {
            f->custodes[k].queritur = FALSUM;
        }
    }
    _loqui(f, index, VOX_REPOSUIT);
    si (g->res == g->onus)
    {
        g->onus = -1;
        g->cura = 0.0f;
        g->iter = ZEPHYRUM;
        _opus_ponere(g, CUSTOS_LABORAT, CCC);
        redde;
    }
    _redire(g);
}

interior vacuum
_domi_agere (
    HarenaFurtum* f,
     FurtiCustos* g,
             i32  index)
{
    si (g->res >= 0 && f->res[g->res].status != FURTI_RES_DOMI)
    {
        si (!g->queritur)
        {
            g->queritur = VERUM;
            _opus_ponere(g, CUSTOS_STUPET, CX);
            _loqui(f, index, VOX_ABEST);
            redde;
        }
        _opus_ponere(g, CUSTOS_LABORAT, C);
        redde;
    }
    g->queritur = FALSUM;
    _opus_ponere(g, CUSTOS_LABORAT, CCC + sors_intra(&f->sors, CCXL));
    si (!g->silet && !sors_intra(&f->sors, II))
    {
        g->silet = CD;
        _loqui(f, index, VOX_LABORAT);
    }
}

/* quo custos cantu captus eat: ad cantantem, aut ex angulo corvi ad
 * locum patentem proximum aulam versus */
interior FurtiPunctum
_locus_cantus (
    constans HarenaFurtum* f,
           constans Pugna* p)
{
    FurtiPunctum locus;
             f32 x;
             f32 z;
             i32 k;

    locus.x  = p->athletae[ZEPHYRUM].x;
    locus.z  = p->athletae[ZEPHYRUM].z;
    x        = -locus.x;
    z        = -locus.z;
    si (   !furti_in_angulo(&f->campus, locus.x, locus.z)
        || _normare(&x, &z) < 0.1f)
    {
        redde locus;
    }
    per (k = ZEPHYRUM; k < XL && (furti_in_angulo(&f->campus, locus.x,
        locus.z) || furti_campi_littera(&f->campus, locus.x, locus.z)
        != '.'); k++)
    {
        locus.x += x * 0.5f;
        locus.z += z * 0.5f;
    }
    redde locus;
}

/* virga mundi ad virgam oculi: sursum in tabula est (+x, -z) */
interior vacuum
_cantum_gradi (
              HarenaFurtum* f,
    constans PugnaVoluntas* v)
{
    b32 incipit = v->fuga && !f->prior_fuga;
    i32 k;

    f->prior_fuga  = v->fuga;
    f->cantat      = v->fuga && f->tenet < 0 && !f->iacet;
    si (!f->cantat)
    {
        f->cantus_gradus    = ZEPHYRUM;
        f->eventus.negatum  = f->eventus.negatum || (incipit
            && f->tenet >= 0);
        redde;
    }
    f->cantus_x = (v->x + v->z) * 0.70710678f;
    f->cantus_y = (v->x - v->z) * 0.70710678f;
    f->cantus_gradus++;
    f->cantus_summa++;
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        FurtiCustos* g = &f->custodes[k];

        si (   !g->adest || g->opus == CUSTOS_PORTAT
            || g->opus == CUSTOS_AUSCULTAT)
        {
            perge;
        }
        g->onus    = -1;
        g->cura    = 0.0f;
        g->videt   = FALSUM;
        g->caecus  = ZEPHYRUM;
        _opus_ponere(g, CUSTOS_AUSCULTAT, XXX + k * XII);
        _loqui(f, k, VOX_AUSCULTAT);
    }
}

/* dum cantatur lente accedit; deinde nutans somniat */
interior vacuum
_auscultare (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
      FurtiCustos* g      = &f->custodes[index];
    PugnaCreatura* c      = _corpus(p, g);
     FurtiPunctum  locus  = _locus_cantus(f, p);
              f32  x;
              f32  z;
              f32  latus;

    si (f->cantat)
    {
        g->caecus = ZEPHYRUM;
        si (   g->gradus >= g->mora && _distantia(locus.x - c->x,
            locus.z - c->z) > CANTUS_PROPE)
        {
            f32 pars = f->cantus_gradus < CANTUS_CRESCIT
                ? (f32)f->cantus_gradus / (f32)CANTUS_CRESCIT : 1.0f;

            (vacuum)_ire(f, p, m, g, locus.x, locus.z, CANTU_CAPTI
                + (CANTU_CAPTI_MAX - CANTU_CAPTI) * pars, 1.6f);
            redde;
        }
    }
    alioquin si (++g->caecus >= FURTI_SOMNII + index * XX)
    {
        _loqui(f, index, VOX_EVIGILAT);
        g->caecus = ZEPHYRUM;
        _redire(g);
        redde;
    }
    /* nutat: huc et illuc a cantante */
    _stare(c);
    x      = p->athletae[ZEPHYRUM].x - c->x;
    z      = p->athletae[ZEPHYRUM].z - c->z;
    latus  = (f->passus / XXXII) % II ? 0.7f : -0.7f;
    si (_normare(&x, &z) > 0.05f)
    {
        _spectare(c, c->x + x - z * latus, c->z + z + x * latus, 0.07f);
    }
}

interior vacuum
_custodem_gradi (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
              FurtiCustos* g = &f->custodes[index];
            PugnaCreatura* c = _corpus(p, g);
    constans FurtiPunctum* locus;
             FurtiMachina* machina;

    g->gradus++;
    g->silet   -= g->silet ? I : ZEPHYRUM;
    c->tempus  += DT;
    c->irata   = g->opus == CUSTOS_PETIT || g->opus == CUSTOS_EXCLAMAT;
    si (   c->genus  == PUGNA_LIMAX && c->motus == PUGNA_SALIT
        && c->tempus >= m->limax_saltus)
    {
        _motum_ponere(c, PUGNA_QUIESCIT);
    }
    _suspicari(f, p, index);
    si (   g->opus < CUSTOS_EXCLAMAT && f->tenet < 0
        && _rem_notare(f, p, g, REI_MORA))
    {
        si (_rem_petere(f, p, m, index, QUAERENTIS))
        {
            redde;
        }
    }
    commutatio (g->opus)
    {
        casus CUSTOS_LABORAT:
            _stare(c);
            si (g->res >= 0)
            {
                _spectare(c, f->res[g->res].domus_x,
                    f->res[g->res].domus_z, 0.1f);
            }
            si (g->gradus >= g->mora)
            {
                g->iter = I;
                _opus_ponere(g, CUSTOS_IT, ZEPHYRUM);
            }
            frange;
        casus CUSTOS_IT:
            locus = &f->campus.itinera[index][g->iter];
            si (!_ire(f, p, m, g, locus->x, locus->z, AMBULAT,
                g->iter || g->res < 0 ? 0.3f : 1.0f))
            {
                frange;
            }
            si (!g->iter && g->res >= 0)
            {
                _domi_agere(f, g, index);
                frange;
            }
            _opus_ponere(g, CUSTOS_MORATUR, C + sors_intra(&f->sors,
                LXXX));
            frange;
        casus CUSTOS_MORATUR:
            _stare(c);
            /* bis circumspicit */
            si (g->gradus % XC == XL)
            {
                g->meta_x = c->x - c->ante_z * 2.0f;
                g->meta_z = c->z + c->ante_x * 2.0f;
            }
            si (g->gradus >= XL)
            {
                _spectare(c, g->meta_x, g->meta_z, 0.07f);
            }
            si (g->gradus >= g->mora)
            {
                g->iter = (g->iter + I) % FURTI_LOCI;
                _opus_ponere(g, CUSTOS_IT, ZEPHYRUM);
            }
            frange;
        casus CUSTOS_ADVOCATUR:
            machina = &f->machinae[g->machina];
            si (!machina->agit)
            {
                _redire(g);
                frange;
            }
            si (g->gradus < XXX)
            {
                _stare(c);
                _spectare(c, machina->x, machina->z, 0.12f);
                frange;
            }
            si (_ire(f, p, m, g, machina->x, machina->z, ADVOCATI,
                1.2f))
            {
                _opus_ponere(g, CUSTOS_SISTIT, FURTI_SISTENDI);
            }
            frange;
        casus CUSTOS_SISTIT:
            machina = &f->machinae[g->machina];
            _stare(c);
            _spectare(c, machina->x, machina->z, 0.2f);
            si (g->gradus < g->mora)
            {
                frange;
            }
            machina->agit        = FALSUM;
            machina->gradus      = ZEPHYRUM;
            machina->quiescit    = MACHINAE_QUIES;
            f->eventus.sistitur  = (s32)g->machina;
            _loqui(f, index, VOX_SISTIT);
            _redire(g);
            frange;
        casus CUSTOS_QUAERIT:
            si (g->gradus < XXX)
            {
                _stare(c);
                _spectare(c, g->meta_x, g->meta_z, 0.12f);
                frange;
            }
            si (   !_ire(f, p, m, g, g->meta_x, g->meta_z, QUAERENTIS,
                1.2f) && g->gradus < DC)
            {
                g->caecus = ZEPHYRUM;
                frange;
            }
            si (++g->caecus >= g->mora)
            {
                g->caecus = ZEPHYRUM;
                _loqui(f, index, VOX_NIHIL);
                _redire(g);
            }
            frange;
        casus CUSTOS_EXCLAMAT:
            _stare(c);
            _spectare(c, p->athletae[ZEPHYRUM].x,
                p->athletae[ZEPHYRUM].z, 0.3f);
            g->meta_x = p->athletae[ZEPHYRUM].x;
            g->meta_z = p->athletae[ZEPHYRUM].z;
            si (g->gradus >= g->mora)
            {
                _opus_ponere(g, CUSTOS_PETIT, ZEPHYRUM);
            }
            frange;
        casus CUSTOS_PETIT:
            _petere(f, p, m, index);
            frange;
        casus CUSTOS_PORTAT:
            _portare(f, p, m, index);
            frange;
        casus CUSTOS_AUSCULTAT:
            _auscultare(f, p, m, index);
            frange;
        casus CUSTOS_STUPET:
            _stare(c);
            si (g->gradus % XXX == ZEPHYRUM)
            {
                g->meta_x = c->x + (sors_f32(&f->sors) * 2.0f - 1.0f);
                g->meta_z = c->z + (sors_f32(&f->sors) * 2.0f - 1.0f);
            }
            si (g->gradus >= XXX)
            {
                _spectare(c, g->meta_x, g->meta_z, 0.2f);
            }
            si (g->gradus >= g->mora)
            {
                g->iter = I;
                _opus_ponere(g, CUSTOS_IT, ZEPHYRUM);
            }
            frange;
        ordinarius:
            frange;
    }
}

/* machina accensa custodem vacuum proximum vocat; si is avertitur,
 * alium aut eundem iterum */
interior vacuum
_machinas_gradi (
      HarenaFurtum* f,
    constans Pugna* p)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < FURTI_MACHINAE; j++)
    {
        FurtiMachina* m        = &f->machinae[j];
                 f32  minima   = 1000.0f;
                 i32  optimus  = FURTI_CUSTODES;
                 b32  servit   = FALSUM;

        m->gradus++;
        m->quiescit -= m->quiescit ? I : ZEPHYRUM;
        per (k = ZEPHYRUM; k < FURTI_CUSTODES && m->agit; k++)
        {
              constans FurtiCustos* g = &f->custodes[k];
            constans PugnaCreatura* c = &p->creaturae[g->creatura];
                               f32  l;

            si (!g->adest)
            {
                perge;
            }
            servit = servit || (g->machina == j
                && (g->opus == CUSTOS_ADVOCATUR
                || g->opus == CUSTOS_SISTIT));
            l = _distantia(c->x - m->x, c->z - m->z);
            si (g->opus <= CUSTOS_MORATUR && g->onus < 0 && l < minima)
            {
                minima   = l;
                optimus  = k;
            }
        }
        si (m->agit && !servit && optimus < FURTI_CUSTODES)
        {
            f->custodes[optimus].machina = j;
            _opus_ponere(&f->custodes[optimus], CUSTOS_ADVOCATUR,
                ZEPHYRUM);
            _loqui(f, optimus, VOX_ADVOCATUR);
        }
    }
}

/* corpora non coeunt */
interior vacuum
_separare (
    HarenaFurtum* f,
           Pugna* p)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < FURTI_CUSTODES; j++)
    {
        per (k = j + I; k < FURTI_CUSTODES; k++)
        {
            PugnaCreatura* a = _corpus(p, &f->custodes[j]);
            PugnaCreatura* b = _corpus(p, &f->custodes[k]);
                      f32  x = b->x - a->x;
                      f32  z = b->z - a->z;
                      f32  l;

            si (!f->custodes[j].adest || !f->custodes[k].adest)
            {
                perge;
            }
            l = _normare(&x, &z);
            si (l >= 0.95f)
            {
                perge;
            }
            si (l < 0.001f)
            {
                x = 1.0f;
                z = 0.0f;
            }
            l     = (0.95f - l) * 0.2f;
            a->x  -= (x - z * 0.5f) * l;       /* et praetereunt */
            a->z  -= (z + x * 0.5f) * l;
            b->x  += (x - z * 0.5f) * l;
            b->z  += (z + x * 0.5f) * l;
            furti_corpus_coercere(&f->campus, VERUM, CUSTODIS_RADIUS,
                &a->x, &a->z);
            furti_corpus_coercere(&f->campus, VERUM, CUSTODIS_RADIUS,
                &b->x, &b->z);
        }
    }
}


/* ==================================================
 * Corvus
 * ================================================== */

/* Redde: pervenit */
interior b32
_corvus_it (
    FurtiCorvus* c,
            f32  x,
            f32  z)
{
    f32 l;

    x -= c->x;
    z -= c->z;
    l = _normare(&x, &z);
    si (l < CORVI_CELERITAS * DT)
    {
        c->x += x * l;
        c->z += z * l;
        redde VERUM;
    }
    c->it  = VERUM;
    c->x   += x * CORVI_CELERITAS * DT;
    c->z   += z * CORVI_CELERITAS * DT;
    _convertere(&c->ante_x, &c->ante_z, x, z, 0.15f);
    redde FALSUM;
}

/* cellae armarii: quae patent, quae nunc occupantur */
interior vacuum
_armarium_locare (
    HarenaFurtum* f)
{
    FurtiCampus* c = &f->campus;
            s32  k;
            s32  medium = (s32)(c->armarium.x + FURTI_COLUMNAE * 0.5f);

    per (k = 0; k < FURTI_COLUMNAE; k++)
    {
        si (c->cellae[ZEPHYRUM][k] == 'S')
        {
            c->cellae[ZEPHYRUM][k] = '.';
        }
    }
    medium                           += c->armarii_iter < 0.0f ? -2 : 2;
    c->cellae[ZEPHYRUM][medium - 1]  = 'b';
    c->cellae[ZEPHYRUM][medium]      = 'b';
    c->patet                         = VERUM;
}

interior vacuum
_corvum_gradi (
    HarenaFurtum* f,
           Pugna* p)
{
              FurtiCorvus* c = &f->corvus;
    constans PugnaAthleta* a = &p->athletae[ZEPHYRUM];
                      f32  latus = f->campus.armarii_iter < 0.0f ? 1.0f
                          : -1.0f;
                      f32 x = a->x - c->x;
                      f32 z = a->z - c->z;

    f->gradus++;
    f->silentium++;
    c->it      = FALSUM;
    c->gestus  -= c->gestus ? I : ZEPHYRUM;
    commutatio (f->phasis)
    {
        casus FURTUM_AGITUR:
            si (_normare(&x, &z) < 9.0f)
            {
                _convertere(&c->ante_x, &c->ante_z, x, z, 0.06f);
            }
            si (f->passus == XC)
            {
                _loqui(f, FURTI_VOX_CORVI, CORVUS_SALVE);
            }
            alioquin si (f->silentium > CORVI_PATIENTIA)
            {
                _loqui(f, FURTI_VOX_CORVI, CORVUS_FESTINA);
            }
            frange;
        casus FURTUM_AD_ARMARIUM:
            si (f->gradus < LX)
            {
                frange;
            }
            x = f->campus.armarium.x + latus * 1.55f;
            si (c->z > f->campus.armarium.z + 0.9f && !_corvus_it(c, x,
                c->z))
            {
                frange;
            }
            si (_corvus_it(c, x, f->campus.armarium.z))
            {
                f->phasis            = FURTUM_PELLIT;
                f->gradus            = ZEPHYRUM;
                f->eventus.pellitur  = VERUM;
            }
            frange;
        casus FURTUM_PELLIT:
            c->it         = VERUM;
            f->armarium   = (f32)f->gradus / (f32)PELLENDI_GRADUS;
            c->x          = f->campus.armarium.x + latus * 1.55f
                + f->campus.armarii_iter * f->armarium;
            _convertere(&c->ante_x, &c->ante_z, -latus, 0.0f, 0.2f);
            si (f->gradus >= PELLENDI_GRADUS)
            {
                f->phasis          = FURTUM_PATET;
                f->gradus          = ZEPHYRUM;
                f->armarium        = 1.0f;
                f->eventus.patuit  = VERUM;
                c->gestus          = CXX;
                _armarium_locare(f);
                _loqui(f, FURTI_VOX_CORVI, CORVUS_PATET);
            }
            frange;
        casus FURTUM_PATET:
            /* transitum liberum relinquit */
            si (   f->gradus > XXX && _corvus_it(c, f->campus.armarium.x
                + latus * 1.9f, f->campus.armarium.z + 0.7f)
                && _normare(&x, &z) > 0.1f)
            {
                _convertere(&c->ante_x, &c->ante_z, x, z, 0.08f);
            }
            frange;
        ordinarius:
            frange;
    }
}


/* ==================================================
 * Initium et gradus
 * ================================================== */

/* duae, genere et sede diversae */
interior vacuum
_machinas_ponere (
    HarenaFurtum* f)
{
    i32 genus = sors_intra(&f->sors, FURTI_MACHINARUM_GENERA);
    i32 sedes = sors_intra(&f->sors, FURTI_SEDES);
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        FurtiMachina* m = &f->machinae[k];
        FurtiPunctum  p = furti_machinam_ponere(&f->campus, sedes);

        m->genus  = (FurtiMachinaGenus)genus;
        m->x      = p.x;
        m->z      = p.z;
        genus     = (genus + I + sors_intra(&f->sors,
            FURTI_MACHINARUM_GENERA - I)) % FURTI_MACHINARUM_GENERA;
        sedes     = (sedes + I + sors_intra(&f->sors, FURTI_SEDES - I))
            % FURTI_SEDES;
    }
}

interior vacuum
_custodem_addere (
           HarenaFurtum* f,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index)
{
              FurtiCustos* g      = &f->custodes[index];
    constans FurtiPunctum* domus  = f->campus.itinera[index];
               PugnaGenus  genus = index == I || index == III
                   ? PUGNA_LIMAX : PUGNA_SPORA;
               f32 x = domus->x;
               f32 z = domus->z;
               f32 l;
               i32 k;

    si (index < FURTI_RES)
    {
        /* iuxta rem, versus aulam mediam */
        f32 d_x = -x;
        f32 d_z = -z;

        l = _normare(&d_x, &d_z);
        x += l > 0.1f ? d_x * 0.95f : 0.0f;
        z += l > 0.1f ? d_z * 0.95f : 0.95f;
        furti_corpus_coercere(&f->campus, VERUM, CUSTODIS_RADIUS, &x,
            &z);
    }
    k = pugna_creaturam_addere(p, m, genus, genus == PUGNA_SPORA
        ? PUGNA_SPORAE_SCALA : 0.89f, x, z);
    si (k == PUGNA_NEMO)
    {
        redde;
    }
    p->creaturae[k].motus   = PUGNA_QUIESCIT;
    p->creaturae[k].ante_x  = 0.0f;
    p->creaturae[k].ante_z  = 1.0f;
    g->adest                = VERUM;
    g->creatura             = k;
    g->res                  = index < FURTI_RES ? (s32)index : -1;
    g->onus                 = -1;
    g->silet                = CCC;
    si (g->res >= 0)
    {
        _opus_ponere(g, CUSTOS_LABORAT, CC + sors_intra(&f->sors, CCC));
    }
    alioquin
    {
        g->iter = I;
        _opus_ponere(g, CUSTOS_IT, ZEPHYRUM);
    }
}

vacuum
harena_furtum_incipere (
           HarenaFurtum* f,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    i32  circuitus)
{
    b32 lectae[FURTI_RERUM_GENERA];
    i32 mappa;
    i32 k;

    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(lectae, ZEPHYRUM, magnitudo(lectae));
    sors_seminare(&f->sors, semen, LXXIX);
    /* mappae alternant; semen primam et latus eligit */
    mappa = sors_intra(&f->sors, FURTI_MAPPAE) + circuitus;
    furti_campum_facere(&f->campus, mappa, sors_intra(&f->sors, II)
        != ZEPHYRUM);
    f->sors       = sors_derivare(&f->sors, (i64)circuitus);
    f->circuitus  = circuitus;
    f->tenet      = -1;
    pugna_incipere(pugna, mores, (f32)FURTI_COLUMNAE,
        (f32)FURTI_ORDINES, I, semen);
    pugna->sine_undis                  = VERUM;
    pugna->athletae[ZEPHYRUM].x        = f->campus.initium.x;
    pugna->athletae[ZEPHYRUM].z        = f->campus.initium.z;
    pugna->athletae[ZEPHYRUM].ante_x   = 0.0f;
    pugna->athletae[ZEPHYRUM].ante_z   = -1.0f;
    pugna->athletae[ZEPHYRUM].alienus  = VERUM;
    _machinas_ponere(f);
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        FurtiRes* r      = &f->res[k];
             i32  genus  = sors_intra(&f->sors, FURTI_RERUM_GENERA);

        dum (lectae[genus])
        {
            genus = (genus + I) % FURTI_RERUM_GENERA;
        }
        lectae[genus]  = VERUM;
        r->genus       = (FurtiGenus)genus;
        r->domus_x     = f->campus.itinera[k][ZEPHYRUM].x;
        r->domus_z     = f->campus.itinera[k][ZEPHYRUM].z;
        r->x           = r->domus_x;
        r->z           = r->domus_z;
        r->locus_x     = f->campus.tapetum[k].x;
        r->locus_z     = f->campus.tapetum[k].z;
    }
    per (k = ZEPHYRUM; k < (circuitus > I ? FURTI_CUSTODES : FURTI_RES);
        k++)
    {
        _custodem_addere(f, pugna, mores, k);
    }
    f->corvus.adit    = VERUM;
    f->corvus.x       = f->campus.corvus.x;
    f->corvus.z       = f->campus.corvus.z;
    f->corvus.ante_z  = 1.0f;
}

b32
harena_furti_solum_est (
    s32 per_sola,
    s32 profunditas)
{
    redde per_sola > ZEPHYRUM && profunditas >= PRIMUM
        && (profunditas - PRIMUM) % per_sola == ZEPHYRUM
        && profunditas % CUSTODIS_SOLA != ZEPHYRUM;
}

vacuum
harena_furtum_in_descensum_incipere (
           HarenaFurtum* f,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    s32  profunditas,
           AsseclaForma  forma)
{
    PugnaAthleta  prior  = pugna->athletae[ZEPHYRUM];
    PugnaAthleta* a      = &pugna->athletae[ZEPHYRUM];
    PugnaAthleta  novus;

    harena_furtum_incipere(f, pugna, mores, semen + (i64)profunditas,
        profunditas < PRIMUM + ITERATIO ? I : II);
    f->profunditas  = profunditas;
    f->forma        = forma;
    novus           = *a;
    *a              = prior;           /* auctus vocantis manent */
    a->x            = novus.x;
    a->y            = novus.y;
    a->z            = novus.z;
    a->vx           = 0.0f;
    a->vy           = 0.0f;
    a->vz           = 0.0f;
    a->ante_x       = novus.ante_x;
    a->ante_z       = novus.ante_z;
    a->solum        = novus.solum;
    a->in_solo      = VERUM;
    a->actus        = PUGNA_LIBER;
    a->tempus       = 0.0f;
    a->meta         = PUGNA_NEMO;
    a->series       = ZEPHYRUM;
    a->tutum        = 0.0f;
    a->gelu         = 0.0f;
    a->natat        = FALSUM;
    a->alienus      = VERUM;
    a->vita         = a->vita < I ? I : a->vita > mores->vita
        ? mores->vita : a->vita;
    /* scala adhuc tenta nec capit nec pipit */
    f->prior_ictus   = VERUM;
    f->prior_saltus  = VERUM;
    f->prior_fuga    = VERUM;
}

b32
harena_furtum_peractum (
    constans HarenaFurtum* f)
{
    redde f->finis >= FURTI_FINIS;
}

vacuum
harena_furtum_gradi (
              HarenaFurtum* f,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntas)
{
     PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
    PugnaVoluntas  v = *voluntas;
              i32  k;

    memset(&f->eventus, ZEPHYRUM, magnitudo(f->eventus));
    f->eventus.capta     = -1;
    f->eventus.relicta   = -1;
    f->eventus.reddita   = -1;
    f->eventus.domum     = -1;
    f->eventus.accensa   = -1;
    f->eventus.sistitur  = -1;
    pugna->eventuum      = ZEPHYRUM;
    pugna->passus++;
    f->passus++;
    si (pugna->exitus != PUGNA_PUGNATUR)
    {
        /* per transitum abit */
        memset(&v, ZEPHYRUM, magnitudo(v));
        f->finis++;
    }
    f->iacet -= f->iacet ? I : ZEPHYRUM;
    f->tutum -= f->tutum ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        f->res[k].gradus++;
    }
    _cantum_gradi(f, &v);
    si (f->cantat)
    {
        v.x       = 0.0f;               /* stans cantat */
        v.z       = 0.0f;
        v.ictus   = FALSUM;
        v.saltus  = FALSUM;
    }
    _rapulum_movere(f, pugna, &v);
    _latebram_curare(f, pugna);
    _iussa_curare(f, pugna, &v);
    _machinas_gradi(f, pugna);
    per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
    {
        si (f->custodes[k].adest)
        {
            _custodem_gradi(f, pugna, mores, k);
        }
    }
    _separare(f, pugna);
    _corvum_gradi(f, pugna);
    _voces_gradi(f, pugna);
    si (   f->phasis     == FURTUM_PATET
        && pugna->exitus == PUGNA_PUGNATUR
        && a->z < f->campus.armarium.z + 0.25f
        && a->x > f->campus.armarium.x - 1.0f
        && a->x < f->campus.armarium.x + 1.0f)
    {
        pugna->exitus = PUGNA_VICTA;
    }
}


/* ==================================================
 * Automaton
 * ================================================== */

/* iter a re ad tapetum: quam prope custos ei nunc sit */
interior f32
_periculum (
      HarenaFurtum* f,
    constans Pugna* p,
               f32  x,
               f32  z)
{
    f32 minima = 1000.0f;
    f32 meta_x = f->campus.tapetum[I].x;
    f32 meta_z = f->campus.tapetum[I].z;
    i32 iter;
    i32 k;

    per (iter = ZEPHYRUM; iter < LX; iter++)
    {
        f32 ad_x;
        f32 ad_z;
        f32 l;

        si (furti_in_angulo(&f->campus, x, z))
        {
            frange;
        }
        per (k = ZEPHYRUM; k < FURTI_CUSTODES; k++)
        {
              constans FurtiCustos* g = &f->custodes[k];
            constans PugnaCreatura* c = &p->creaturae[g->creatura];

            si (g->adest)
            {
                l       = _distantia(c->x - x, c->z - z);
                /* aversus minus nocet */
                l       += c->ante_x * (x - c->x) + c->ante_z * (z
                    - c->z) < 0.0f ? 2.5f : 0.0f;
                minima  = l < minima ? l : minima;
            }
        }
        si (!furti_viam_petere(&f->campus, &f->automati, FALSUM, x, z,
            meta_x, meta_z, &ad_x, &ad_z))
        {
            frange;
        }
        ad_x  -= x;
        ad_z  -= z;
        l     = _normare(&ad_x, &ad_z);
        x     += ad_x * (l < 1.0f ? l : 1.0f);
        z     += ad_z * (l < 1.0f ? l : 1.0f);
    }
    redde minima;
}

/* machina quam nunc accendere iuvet: prima ante furtum primum, postea
 * cum res diu custoditur; -I */
interior s32
_automati_machina (
    constans HarenaFurtum* f)
{
    b32 petita  = f->automati_mora % MMMDC > M;
    b32 una     = FALSUM;
    s32 parata  = -1;
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        constans FurtiMachina* m = &f->machinae[k];

        una     = una || m->agit;
        petita  = petita || (k == ZEPHYRUM && !m->usus);
        si (parata < 0 && !m->agit && !m->quiescit)
        {
            parata = (s32)k;
        }
    }
    redde petita && !una ? parata : -1;
}

/* interdum, cum res diu custoditur, cantat; virga lente vagatur */
interior b32
_automati_cantus (
    constans HarenaFurtum* f,
            PugnaVoluntas* v)
{
    i32 gradus  = f->automati_mora % MMMDC;
    f32 y       = (f32)(gradus % CXXVIII) / 64.0f - 1.0f;

    si (   f->phasis != FURTUM_AGITUR || f->tenet >= 0 || gradus < MDC
        || gradus    >= MM)
    {
        redde FALSUM;
    }
    v->fuga  = VERUM;
    v->x     = y;
    v->z     = -y;
    redde VERUM;
}

PugnaVoluntas
harena_furtum_automaton (
      HarenaFurtum* f,
    constans Pugna* pugna)
{
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
            PugnaVoluntas  v;
                      f32  x;
                      f32  z;
                      f32  ad_x;
                      f32  ad_z;
                      f32  l;
                      i32  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    f->automati_mora++;
    si (   f->iacet || (f->phasis != FURTUM_AGITUR
        && f->phasis != FURTUM_PATET))
    {
        redde v;
    }
    si (_automati_cantus(f, &v))
    {
        redde v;
    }
    x = f->campus.armarium.x;
    z = f->campus.armarium.z;
    si (f->phasis == FURTUM_AGITUR && f->tenet >= 0)
    {
        x = f->campus.tapetum[I].x;
        z = f->campus.tapetum[I].z;
    }
    alioquin si (f->phasis == FURTUM_AGITUR)
    {
        i32 prima    = (f->automati_mora / MMMDC) % FURTI_RES;
        s32 machina  = _automati_machina(f);

        si (machina >= 0)
        {
            x = f->machinae[machina].x;
            z = f->machinae[machina].z;
            v.ictus  = !f->prior_ictus
                && harena_furti_machina_proxima(f, pugna) == machina;
            si (v.ictus)
            {
                redde v;
            }
        }

        /* si una diu custoditur, alia temptatur */
        per (k = ZEPHYRUM; machina < 0 && k < FURTI_RES; k++)
        {
            constans FurtiRes* r = &f->res[(prima + k) % FURTI_RES];

            si (   r->status == FURTI_RES_DOMI
                || r->status == FURTI_RES_HUMI)
            {
                x = r->x;
                z = r->z;
                frange;
            }
        }
        si (k == FURTI_RES)
        {
            redde v;
        }
        l = _distantia(x - a->x, z - a->z);
        si (machina < 0 && l < 1.2f)
        {
            /* patientia minuitur: 4.5 ad 2 per minutum */
            l        = 4.5f - 2.5f * (f32)(f->automati_mora % MMMDC)
                / 3600.0f;
            v.ictus  = !f->prior_ictus && f->automati_mora % XV
                == ZEPHYRUM && _periculum(f, pugna, x, z) > l;
            redde v;
        }
    }
    si (!furti_viam_petere(&f->campus, &f->automati, FALSUM, a->x, a->z,
        x, z, &ad_x, &ad_z))
    {
        redde v;
    }
    v.x = ad_x - a->x;
    v.z = ad_z - a->z;
    (vacuum)_normare(&v.x, &v.z);
    redde v;
}

i32
harena_furti_signatura (
    constans HarenaFurtum* f,
           constans Pugna* pugna)
{
    i32 summa = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < FURTI_RES; k++)
    {
        f32 fracta[II];
        i32 bita[II];

        fracta[ZEPHYRUM]  = f->res[k].x + 0.0f;
        fracta[I]         = f->res[k].z + 0.0f;
        memcpy(bita, fracta, magnitudo(bita));
        per (j = ZEPHYRUM; j < II; j++)
        {
            summa = (summa ^ bita[j]) * 16777619u;
        }
        summa = (summa ^ (i32)f->res[k].status) * 16777619u;
    }
    per (k = ZEPHYRUM; k < FURTI_MACHINAE; k++)
    {
        summa = (summa ^ (f->machinae[k].usus * II
            + (f->machinae[k].agit ? I : ZEPHYRUM))) * 16777619u;
    }
    summa = (summa ^ f->cantus_summa) * 16777619u;
    redde (summa ^ f->passus ^ (f->tacta << XVI)
        ^ pugna_signatura(pugna)) * 16777619u;
}
