/* harena_insidiae.c - vide harena_insidiae.h */

#include "harena_insidiae.h"
#include <math.h>
#include <string.h>

#define DIMIDIUM_X       (HARENA_INSIDIARUM_LATITUDO * 0.5f)
#define DIMIDIUM_Z       (HARENA_INSIDIARUM_PROFUNDITAS * 0.5f)
#define ORA              0.8f          /* a muro */
#define LATEBRAE_TEMPUS  30.0f         /* secundae */
#define LATEBRAE_REDITUS 8.0f
#define CREATURAE_PRIMAE XXII          /* et IV per circuitum */
#define CREATURAE_SUMMAE XLIV
#define SCALA_LIMACIS    0.89f         /* infra 0.9: non partitur */
#define VISUS            7.0f
#define VISUS_FINIS      10.0f
#define ANTE_LUSOREM     1.1f
#define FUNIS_MAXIMUS    7.0f
#define FUNIS_BREVIS     1.5f          /* infra hoc: trans viam */
#define FUNIS_DIMIDIUM   1.6f
#define LINEA_MAXIMA     14.0f
#define LINEA_MINIMA     1.5f
#define LINEAE_ADITUS    2.6f          /* quam prope metam premas */
#define PROPINQUITAS     0.8f
#define FLEXUS_COSINUS   0.5f          /* series ultra LX gradus non
                                        * flectitur: ibi frangeretur */
#define FLEXUS_SINUS     0.866f
#define CURIOSITAS       4.5f
#define CURIOSAE_SIMUL   III
#define CURA_GRADUS      CLXX
#define CURAE_ITER       CXXX
#define CURAE_SILENTIUM  D
#define ADITUS           1.4f
#define TENET_GRADUS     XXVIII
#define QUIETIS_GRADUS   XL
#define UNDAE_CELERITAS  28.0f
#define SENTENTIAE       V
#define VOX_ALTA         1.5f
#define VOCUM_MORA       XXX

nomen enumeratio {
    VOX_VIDET = ZEPHYRUM,              /* res nova iuxta */
    VOX_VICINA,                        /* paulo longius */
    VOX_OBLIVISCITUR,
    VOX_TANGITUR,                      /* aliquid invisum */
    VOX_QUAERIT,                       /* lusor evanuit */
    VOX_TIMET,                         /* catena currit */
    VOCUM_CAUSAE
} VoxCausa;

hic_manens constans character* constans
VERBA[VOCUM_CAUSAE][SENTENTIAE] = {
    { "What's|that?", "Ooh, a|rock!", "Was that|here before?",
        "Pretty!", "Who left|this here?" },
    { "?", "Hm?", "Huh?", "?", "Hmm..." },
    { "Oh well", "Boring", "Not food", "Nice rock", "Whatever" },
    { "Excuse|you!", "Who's|there?", "Hey!", "A breeze?",
        "Was|that you?" },
    { "Where'd|he go?", "Huh?!", "Gone!", "He was|right here",
        "Magic?" },
    { "Uh oh", "It's|moving!", "Run!", "Not good", "Um..." }
};

hic_manens constans i32 COPIAE[INSIDIARUM_GENERA] = { XXIV, VIII, III,
    II };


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

interior b32
_viva (
    constans PugnaCreatura* c)
{
    redde c->adest && c->motus != PUGNA_MORITUR
        && c->motus != PUGNA_PARTITUR && c->vita > ZEPHYRUM;
}

interior b32
_intra_conclave (
    f32 x,
    f32 z)
{
    redde x > ORA - DIMIDIUM_X && x < DIMIDIUM_X - ORA
        && z > ORA - DIMIDIUM_Z && z < DIMIDIUM_Z - ORA;
}

interior vacuum
_nuntiare (
                Pugna* p,
    PugnaEventusGenus  genus,
                  f32  x,
                  f32  z,
                  f32  vis)
{
    PugnaEventus* e;

    si (p->eventuum >= PUGNA_EVENTUS)
    {
        redde;
    }
    e = &p->eventus[p->eventuum++];
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->genus   = genus;
    e->index   = PUGNA_NEMO;
    e->x       = x;
    e->y       = 0.6f;
    e->z       = z;
    e->ante_z  = 1.0f;
    e->vis     = vis;
}


/* ==================================================
 * Voces
 * ================================================== */

interior vacuum
_loqui (
           HarenaInsidiae* h,
           constans Pugna* p,
                      i32  index,
                 VoxCausa  causa)
{
    constans PugnaCreatura* c     = &p->creaturae[index];
                 HarenaVox* vox;
                       i32  sedes = HARENA_INSIDIARUM_VOCES;
                       i32  k;

    si (!_viva(c))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < HARENA_INSIDIARUM_VOCES; k++)
    {
        vox = &h->voces[k];
        si (!vox->adest)
        {
            sedes = k;
        }
        alioquin si (vox->loquens == index)
        {
            sedes = k;
            frange;
        }
    }
    si (sedes == HARENA_INSIDIARUM_VOCES)
    {
        redde;
    }
    k             = sors_intra(&h->sors, SENTENTIAE);
    k             = k == h->vox_prior ? (k + I) % SENTENTIAE : k;
    h->vox_prior  = k;
    vox           = &h->voces[sedes];
    memset(vox, ZEPHYRUM, magnitudo(*vox));
    vox->adest    = VERUM;
    vox->cogitat  = VERUM;
    vox->loquens  = index;
    vox->textus   = VERBA[causa][k];
    vox->duratio  = LXXX + (i32)strlen(vox->textus) * II;
    vox->x        = c->x;
    vox->y        = c->y + VOX_ALTA;
    vox->z        = c->z;
}

interior vacuum
_voces_gradi (
    HarenaInsidiae* h,
    constans Pugna* p)
{
    i32 k;

    h->vocis_mora -= h->vocis_mora > ZEPHYRUM ? I : ZEPHYRUM;
    per (k = ZEPHYRUM; k < HARENA_INSIDIARUM_VOCES; k++)
    {
                      HarenaVox* vox = &h->voces[k];
         constans PugnaCreatura* c;

        si (!vox->adest)
        {
            perge;
        }
        c           = &p->creaturae[vox->loquens];
        vox->adest  = ++vox->gradus < vox->duratio && _viva(c);
        vox->x      = c->x;
        vox->y      = c->y + VOX_ALTA;
        vox->z      = c->z;
    }
}


/* ==================================================
 * Creaturae
 * ================================================== */

/* proximae rem novam spectant */
interior vacuum
_allicere (
    HarenaInsidiae* h,
    constans Pugna* p,
               f32  x,
               f32  z)
{
    i32 vocatae;

    per (vocatae = ZEPHYRUM; vocatae < CURIOSAE_SIMUL; vocatae++)
    {
        InsidiarumMens* mens;
                   f32  minima = CURIOSITAS;
                   i32  optima = PUGNA_NEMO;
                   i32  k;

        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            constans PugnaCreatura* c = &p->creaturae[k];
                               f32  l = _distantia(c->x - x, c->z - z);

            si (   _viva(c) && !c->vidit && !h->mentes[k].curiosa
                && !h->mentes[k].silet && l < minima)
            {
                minima = l;
                optima = k;
            }
        }
        si (optima == PUGNA_NEMO)
        {
            redde;
        }
        mens           = &h->mentes[optima];
        mens->curiosa  = VERUM;
        mens->gradus   = ZEPHYRUM;
        mens->silet    = CURAE_SILENTIUM;
        mens->x        = x;
        mens->z        = z;
        _loqui(h, p, optima, vocatae ? VOX_VICINA : VOX_VIDET);
    }
}

interior vacuum
_creaturam_ducere (
    HarenaInsidiae* h,
             Pugna* p,
               i32  index)
{
              PugnaCreatura* c     = &p->creaturae[index];
             InsidiarumMens* mens  = &h->mentes[index];
      constans PugnaAthleta* a     = &p->athletae[ZEPHYRUM];
                        f32  x;
                        f32  z;
                        f32  l;

    si (mens->id != c->id)
    {
        memset(mens, ZEPHYRUM, magnitudo(*mens));
        mens->id      = c->id;
        mens->x       = c->x;
        mens->z       = c->z;
        mens->gradus  = sors_intra(&h->sors, CC);
    }
    mens->silet  -= mens->silet > ZEPHYRUM ? I : ZEPHYRUM;
    mens->gradus++;
    c->visus        = VISUS;
    c->visus_finis  = VISUS_FINIS;
    l               = _distantia(a->x - c->x, a->z - c->z);
    si (   !h->invisus && a->actus != PUGNA_IACET
        && l < (c->vidit ? VISUS_FINIS : VISUS))
    {
        c->ducitur     = FALSUM;
        mens->curiosa  = FALSUM;
        redde;
    }
    si (   h->invisus && l < 0.9f && !mens->silet && !h->vocis_mora
        && !mens->curiosa)
    {
        mens->silet    = CURAE_SILENTIUM;
        h->vocis_mora  = XC;
        _loqui(h, p, index, VOX_TANGITUR);
    }
    x         = mens->x - c->x;
    z         = mens->z - c->z;
    l         = _normare(&x, &z);
    c->dux_x  = mens->x;
    c->dux_z  = mens->z;
    si (mens->curiosa)
    {
        c->vagatio = 0.0f;
        c->ducitur = l > ADITUS && mens->gradus < CURAE_ITER;
        si (!c->ducitur && c->motus != PUGNA_SALIT && l > 0.01f)
        {
            c->ante_x = x;
            c->ante_z = z;
        }
        si (mens->gradus >= CURA_GRADUS)
        {
            mens->curiosa  = FALSUM;
            mens->gradus   = ZEPHYRUM;
            mens->x        = c->x;
            mens->z        = c->z;
            si (!h->vocis_mora && sors_intra(&h->sors, II))
            {
                h->vocis_mora = VOCUM_MORA;
                _loqui(h, p, index, VOX_OBLIVISCITUR);
            }
        }
        redde;
    }
    si (c->genus == PUGNA_LIMAX)
    {
        c->ducitur = FALSUM;
        c->vagatio = 3.0f;
        redde;
    }
    /* sporae pugna ipsa non vagantur */
    si (mens->gradus > CCXL)
    {
        mens->gradus = sors_intra(&h->sors, C);
        x = c->sedes_x + (sors_f32(&h->sors) * 2.0f - 1.0f) * 3.5f;
        z = c->sedes_z + (sors_f32(&h->sors) * 2.0f - 1.0f) * 3.5f;
        si (_intra_conclave(x, z))
        {
            mens->x = x;
            mens->z = z;
        }
    }
    c->ducitur = l > 0.6f && mens->gradus > C;
}

/* tarditas omnium: ante undam haerent */
interior vacuum
_haerere (
    Pugna* p,
      f32  tarditas)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (_viva(&p->creaturae[k]))
        {
            p->creaturae[k].tarditas = tarditas;
        }
    }
}


/* ==================================================
 * Positio
 * ================================================== */

i32
harena_insidiae_copia (
    constans HarenaInsidiae* h,
               InsidiaGenus  genus)
{
    i32 positae = insidiae_quot(&h->machina, genus);

    redde COPIAE[genus] > positae ? COPIAE[genus] - positae : ZEPHYRUM;
}

/* spatium quo altera alteram certe agit, utrovis versu */
interior f32
_spatium (
    InsidiaGenus a,
    InsidiaGenus b)
{
    si (a == INSIDIA_FUNIS || b == INSIDIA_FUNIS)
    {
        redde 1.2f;
    }
    si (a == INSIDIA_DOLIUM && b == INSIDIA_DOLIUM)
    {
        redde 2.8f;
    }
    redde a == b ? 1.45f : 2.0f;
}

/* palus funis propior; ceterarum locus ipse, lineae cista */
interior vacuum
_haerendi_locus (
    constans Insidia* s,
                 f32  x,
                 f32  z,
                 f32* situs_x,
                 f32* situs_z)
{
    b32 alter = s->genus == INSIDIA_FUNIS
        && _distantia(s->ad_x - x, s->ad_z - z)
        < _distantia(s->x - x, s->z - z);

    *situs_x = alter ? s->ad_x : s->x;
    *situs_z = alter ? s->ad_z : s->z;
}

interior i32
_vicina (
    constans HarenaInsidiae* h,
                        f32  x,
                        f32  z,
                        b32  cum_cistis,
                        f32* distantia)
{
    i32 optima = INSIDIA_NULLA;
    i32 k;

    *distantia = 1000.0f;
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* s = &h->machina.singulae[k];
                     f32  situs_x;
                     f32  situs_z;
                     f32  l;

        si (   s->status != INSIDIA_STAT
            || (s->genus == INSIDIA_LINEA && !cum_cistis))
        {
            perge;
        }
        _haerendi_locus(s, x, z, &situs_x, &situs_z);
        l = _distantia(situs_x - x, situs_z - z);
        si (l < *distantia)
        {
            *distantia  = l;
            optima      = k;
        }
    }
    redde optima;
}

/* directionem (@x, @z) cogere, ne a (@via_x, @via_z) nimis flectat */
interior vacuum
_flectere (
     f32  via_x,
     f32  via_z,
     f32* x,
     f32* z)
{
    f32 latus;

    si (*x * via_x + *z * via_z >= FLEXUS_COSINUS)
    {
        redde;
    }
    latus  = *x * -via_z + *z * via_x >= 0.0f ? FLEXUS_SINUS
        : -FLEXUS_SINUS;
    *x = via_x * FLEXUS_COSINUS - via_z * latus;
    *z = via_z * FLEXUS_COSINUS + via_x * latus;
}

/* ---- CONSILIA: quid et ubi, nihil adhuc mutatum ----
 *
 * post @prior versus (@x, @z). @q->res semper impletur, ut etiam
 * negata ostendi possit */
interior b32
_adnexum_quaerere (
     constans HarenaInsidiae* h,
                         i32  prior,
                         f32  x,
                         f32  z,
    HarenaInsidiaePropositum* q)
{
    constans Insidia* s = &h->machina.singulae[prior];
                 f32  situs_x;
                 f32  situs_z;
                 f32  via_x = 0.0f;
                 f32  via_z = 0.0f;
                 f32  l;
                 i32  ante  = h->praecedens[prior];

    _haerendi_locus(s, x, z, &situs_x, &situs_z);
    x -= situs_x;
    z -= situs_z;
    si (_normare(&x, &z) < 0.05f)
    {
        x = s->axis_x;
        z = s->axis_z;
    }
    si (   s->genus == INSIDIA_SAXUM && ante != INSIDIA_NULLA
        && !h->sequitur[prior]
        && h->machina.singulae[ante].status == INSIDIA_STAT)
    {
        f32 ante_x;
        f32 ante_z;

        _haerendi_locus(&h->machina.singulae[ante], situs_x, situs_z,
            &ante_x, &ante_z);
        via_x = situs_x - ante_x;
        via_z = situs_z - ante_z;
        (vacuum)_normare(&via_x, &via_z);
        _flectere(via_x, via_z, &x, &z);
    }
    l              = _spatium(s->genus, h->manu);
    q->res.x       = situs_x + x * l;
    q->res.z       = situs_z + z * l;
    q->res.ad_x    = q->res.x;
    q->res.ad_z    = q->res.z;
    q->res.axis_x  = x;
    q->res.axis_z  = z;
    q->prior       = prior;
    /* saxum prius medium inter viam venientem et exeuntem spectat:
     * flexum utrovis versu transmittit */
    q->flectit = s->genus == INSIDIA_SAXUM && !h->sequitur[prior];
    q->prior_x = x + via_x;
    q->prior_z = z + via_z;
    (vacuum)_normare(&q->prior_x, &q->prior_z);
    (vacuum)_vicina(h, q->res.x, q->res.z, VERUM, &l);
    redde _intra_conclave(q->res.x, q->res.z) && l >= PROPINQUITAS;
}

/* bulla modo pressa, aut nondum */
interior b32
_primam_quaerere (
     constans HarenaInsidiae* h,
       constans PugnaAthleta* a,
    HarenaInsidiaePropositum* q)
{
    f32 x = a->x + a->ante_x * ANTE_LUSOREM;
    f32 z = a->z + a->ante_z * ANTE_LUSOREM;
    f32 l;
    i32 vicina = _vicina(h, x, z, FALSUM, &l);

    si (   vicina != INSIDIA_NULLA
        && l < _spatium(h->machina.singulae[vicina].genus, h->manu)
            + 0.7f)
    {
        /* retro occupata: ultra eam in via lusoris */
        redde _adnexum_quaerere(h, vicina, x, z, q)
            || _adnexum_quaerere(h, vicina, x + a->ante_x * 2.0f, z
                + a->ante_z * 2.0f, q);
    }
    q->res.x       = x;
    q->res.z       = z;
    q->res.ad_x    = x;
    q->res.ad_z    = z;
    q->res.axis_x  = a->ante_x;
    q->res.axis_z  = a->ante_z;
    redde _intra_conclave(x, z);
}

interior b32
_funem_quaerere (
     constans HarenaInsidiae* h,
       constans PugnaAthleta* a,
    HarenaInsidiaePropositum* q)
{
    f32 palus_x  = h->palus_x;
    f32 palus_z  = h->palus_z;
    f32 x        = a->x - palus_x;
    f32 z        = a->z - palus_z;
    f32 l        = _normare(&x, &z);

    si (!h->tenditur || l < FUNIS_BREVIS)
    {
        /* trans viam: medius ante lusorem */
        x        = -a->ante_z;
        z        = a->ante_x;
        palus_x  = a->x + a->ante_x * ANTE_LUSOREM - x * FUNIS_DIMIDIUM;
        palus_z  = a->z + a->ante_z * ANTE_LUSOREM - z * FUNIS_DIMIDIUM;
        l        = FUNIS_DIMIDIUM * 2.0f;
    }
    q->summa       = l >= FUNIS_MAXIMUS;
    l              = q->summa ? FUNIS_MAXIMUS : l;
    q->res.x       = palus_x;
    q->res.z       = palus_z;
    q->res.ad_x    = palus_x + x * l;
    q->res.ad_z    = palus_z + z * l;
    q->res.axis_x  = x;
    q->res.axis_z  = z;
    redde _intra_conclave(palus_x, palus_z)
        && _intra_conclave(q->res.ad_x, q->res.ad_z);
}

/* cui linea haereat si nunc premas */
interior i32
_metam_quaerere (
    constans HarenaInsidiae* h,
      constans PugnaAthleta* a)
{
    f32 l;
    i32 k = _vicina(h, a->x + a->ante_x * 0.6f, a->z + a->ante_z * 0.6f,
        FALSUM, &l);

    redde l < LINEAE_ADITUS ? k : INSIDIA_NULLA;
}

interior b32
_lineam_quaerere (
     constans HarenaInsidiae* h,
       constans PugnaAthleta* a,
    HarenaInsidiaePropositum* q)
{
    f32 situs_x;
    f32 situs_z;
    f32 x;
    f32 z;
    f32 l;

    q->cistae_locus  = h->tenditur;
    q->meta          = h->tenditur ? h->meta : _metam_quaerere(h, a);
    si (   q->meta                             == INSIDIA_NULLA
        || h->machina.singulae[q->meta].status != INSIDIA_STAT)
    {
        q->meta          = INSIDIA_NULLA;
        q->cistae_locus  = FALSUM;
        redde FALSUM;
    }
    _haerendi_locus(&h->machina.singulae[q->meta], a->x, a->z, &situs_x,
        &situs_z);
    x         = a->x - situs_x;
    z         = a->z - situs_z;
    l         = _normare(&x, &z);
    q->summa  = l >= LINEA_MAXIMA;
    si (q->summa)
    {
        situs_x += x * LINEA_MAXIMA;
        situs_z += z * LINEA_MAXIMA;
    }
    q->res.x = q->summa ? situs_x : a->x;
    q->res.z = q->summa ? situs_z : a->z;
    _haerendi_locus(&h->machina.singulae[q->meta], a->x, a->z,
        &q->res.ad_x, &q->res.ad_z);
    q->res.meta  = q->meta;
    redde h->tenditur && l >= LINEA_MINIMA && _intra_conclave(q->res.x,
        q->res.z);
}

/* totum consilium pro eo quod in manu est */
interior vacuum
_consulere (
     constans HarenaInsidiae* h,
              constans Pugna* p,
    HarenaInsidiaePropositum* q)
{
    constans PugnaAthleta* a = &p->athletae[ZEPHYRUM];

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->res.genus     = h->manu;
    q->prior         = INSIDIA_NULLA;
    q->meta          = INSIDIA_NULLA;
    q->cistae_locus  = VERUM;
    q->adest         = harena_insidiae_copia(h, h->manu) > ZEPHYRUM;
    si (!q->adest)
    {
        redde;
    }
    si (h->manu == INSIDIA_FUNIS)
    {
        q->licet = _funem_quaerere(h, a, q);
    }
    alioquin si (h->manu == INSIDIA_LINEA)
    {
        q->licet = _lineam_quaerere(h, a, q);
    }
    alioquin si (   h->tenebat && h->ultima != INSIDIA_NULLA
                 && h->machina.singulae[h->ultima].status
                     == INSIDIA_STAT)
    {
        q->licet = _adnexum_quaerere(h, h->ultima, a->x, a->z, q);
    }
    alioquin
    {
        q->licet = _primam_quaerere(h, a, q);
    }
}

/* consilium in machinam (veram aut ludentem) */
interior i32
_in_machinam (
                             Insidiae* m,
    constans HarenaInsidiaePropositum* q)
{
    i32 k = q->res.genus == INSIDIA_LINEA ? insidiam_lineam_ponere(m,
        q->meta, q->res.x, q->res.z) : insidiam_ponere(m, q->res.genus,
        q->res.x, q->res.z, q->res.axis_x, q->res.axis_z);

    si (k == INSIDIA_NULLA)
    {
        redde k;
    }
    si (q->res.genus == INSIDIA_FUNIS)
    {
        m->singulae[k].ad_x = q->res.ad_x;
        m->singulae[k].ad_z = q->res.ad_z;
    }
    si (q->prior != INSIDIA_NULLA && q->flectit)
    {
        m->singulae[q->prior].axis_x = q->prior_x;
        m->singulae[q->prior].axis_z = q->prior_z;
    }
    redde k;
}

/* quid ostendatur: consilium, et quas id ageret, in machina ludente */
interior vacuum
_proponere (
    HarenaInsidiae* h,
    constans Pugna* p)
{
    HarenaInsidiaePropositum* q = &h->propositum;
                    Insidiae  ludens;
                         i32  k;

    _consulere(h, p, q);
    ludens = h->machina;
    si (q->licet)
    {
        k        = _in_machinam(&ludens, q);
        q->quot  = insidiae_praevidere(&ludens, k, q->tactae);
        q->quot  -= q->quot ? I : ZEPHYRUM;
        (vacuum)insidiae_attingere(&ludens, k, q->vicinae);
        si (k != INSIDIA_NULLA)
        {
            q->tactae[k] = FALSUM;
        }
    }
    alioquin si (q->adest && q->meta != INSIDIA_NULLA)
    {
        /* linea nondum extenta: meta iam lucet */
        q->quot               = insidiae_praevidere(&ludens, q->meta,
            q->tactae);
        q->vicinae[q->meta]  = VERUM;
    }
}

/* ---- POSITIO ----
 *
 * quod nunc consulitur ponere, creaturas allicere */
interior vacuum
_ponere (
    HarenaInsidiae* h,
    constans Pugna* p,
               b32  nuntiat)
{
    HarenaInsidiaePropositum q;
                         i32 k = INSIDIA_NULLA;

    _consulere(h, p, &q);
    si (q.licet)
    {
        k = _in_machinam(&h->machina, &q);
    }
    si (k == INSIDIA_NULLA)
    {
        h->eventus.negatum = h->eventus.negatum || nuntiat;
        redde;
    }
    si (q.prior != INSIDIA_NULLA)
    {
        h->sequitur[q.prior] = VERUM;
    }
    h->praecedens[k]     = q.prior;
    h->sequitur[k]       = FALSUM;
    h->ultima            = k;
    h->eventus.posita    = k;
    h->examinata         = ZEPHYRUM;
    h->examinis_maximum  = ZEPHYRUM;
    h->examinis_caput    = INSIDIA_NULLA;
    _allicere(h, p, h->machina.singulae[k].x, h->machina.singulae[k].z);
}

interior vacuum
_positionem_curare (
           HarenaInsidiae* h,
           constans Pugna* p,
                      b32  ponit)
{
    constans PugnaAthleta* a       = &p->athletae[ZEPHYRUM];
                      b32  pressa  = ponit && !h->tenebat;
                      b32  tendi   = h->manu == INSIDIA_FUNIS
                          || h->manu == INSIDIA_LINEA;

    si (h->tenditur && !ponit)
    {
        _ponere(h, p, VERUM);
        h->tenditur = FALSUM;
    }
    si (!ponit)
    {
        h->ultima   = INSIDIA_NULLA;
        h->tenebat  = FALSUM;
        redde;
    }
    si (h->tenditur || (!pressa && tendi))
    {
        h->tenebat = VERUM;
        redde;
    }
    si (!harena_insidiae_copia(h, h->manu))
    {
        h->eventus.negatum  = pressa;
        h->tenebat          = VERUM;
        redde;
    }
    si (tendi)
    {
        h->tenebat = VERUM;
        h->palus_x = a->x;
        h->palus_z = a->z;
        h->meta     = h->manu == INSIDIA_LINEA ? _metam_quaerere(h, a)
            : INSIDIA_NULLA;
        h->tenditur         = h->manu == INSIDIA_FUNIS
            || h->meta != INSIDIA_NULLA;
        h->eventus.negatum  = !h->tenditur;
        redde;
    }
    si (pressa)
    {
        _ponere(h, p, VERUM);
        h->tenebat = VERUM;
        redde;
    }
    /* series: proxima cum lusor locum eius transiit */
    si (h->ultima != INSIDIA_NULLA)
    {
        constans Insidia* s = &h->machina.singulae[h->ultima];

        si (   s->status == INSIDIA_STAT
            && _distantia(a->x - s->x, a->z - s->z)
                > _spatium(s->genus, h->manu) + 0.3f)
        {
            _ponere(h, p, FALSUM);
        }
    }
}

/* praevisio: caput unum per gradum examinatur, longissima manet */
interior vacuum
_praevidere (
    HarenaInsidiae* h)
{
    i32 nexus;

    dum (   h->examinata < INSIDIAE_MAXIMAE
         && h->machina.singulae[h->examinata].status != INSIDIA_STAT)
    {
        h->examinata++;
    }
    si (h->examinata > INSIDIAE_MAXIMAE)
    {
        redde;
    }
    si (h->examinata == INSIDIAE_MAXIMAE)
    {
        h->examinata++;                /* semel */
        h->praevisa  = h->examinis_maximum;
        h->caput     = h->examinis_caput;
        (vacuum)insidiae_praevidere(&h->machina, h->caput, h->nectitur);
        redde;
    }
    nexus = insidiae_praevidere(&h->machina, h->examinata, NIHIL);
    si (nexus > h->examinis_maximum)
    {
        h->examinis_maximum  = nexus;
        h->examinis_caput    = h->examinata;
    }
    h->examinata++;
}


/* ==================================================
 * Catena
 * ================================================== */

interior vacuum
_catenam_incipere (
    HarenaInsidiae* h,
             Pugna* p)
{
    i32 k;

    si (h->phasis != HARENA_INSIDIAE_STRUIT)
    {
        redde;
    }
    h->phasis    = HARENA_INSIDIAE_CURRIT;
    h->gradus    = ZEPHYRUM;
    h->occisae   = ZEPHYRUM;
    h->nexus     = ZEPHYRUM;
    h->tenditur  = FALSUM;
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (_viva(&p->creaturae[k]) && !sors_intra(&h->sors, VI))
        {
            _loqui(h, p, k, VOX_TIMET);
        }
    }
}

/* lusor saxum, dolium aut funem ferit */
interior vacuum
_ictum_curare (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    constans PugnaAthleta* a        = &p->athletae[ZEPHYRUM];
                      b32  ferit    = a->actus == PUGNA_FERIT
                          && a->tempus >= m->ictus[a->ictus].tempus;
                      b32 imprimit = a->actus == PUGNA_IMPRESSIT;
                      f32 minima;
                      i32 optima = INSIDIA_NULLA;
                      i32 k;

    si (!ferit && !imprimit)
    {
        h->percussit = FALSUM;
        redde;
    }
    si (h->percussit || h->phasis != HARENA_INSIDIAE_STRUIT)
    {
        redde;
    }
    h->percussit  = VERUM;
    minima        = imprimit ? pugna_impressionis_distantia(m, a)
        : pugna_ictus_distantia(m, a) + 0.4f;
    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* s = &h->machina.singulae[k];
                     f32  x;
                     f32  z;
                     f32  t;
                     f32  l;

        si (s->status != INSIDIA_STAT)
        {
            perge;
        }
        (vacuum)insidiae_ad_funem(s, a->x, a->z, &t);
        t = s->genus == INSIDIA_LINEA ? 0.0f : t;     /* cista sola */
        x = s->x + (s->ad_x - s->x) * t - a->x;
        z = s->z + (s->ad_z - s->z) * t - a->z;
        l = _normare(&x, &z);
        /* lusor cistam ponens ultra eam labitur, et ictus ipse ultra
         * eum fert: a tergo quoque */
        si (   l < minima && (imprimit || l < (s->genus
                == INSIDIA_LINEA ? 2.6f : 1.0f)
            || x * a->ante_x + z * a->ante_z > 0.2f))
        {
            minima = l;
            optima = k;
        }
    }
    si (optima != INSIDIA_NULLA)
    {
        _catenam_incipere(h, p);
        (vacuum)insidiam_agere(&h->machina, optima, a->x, a->z, VERUM);
    }
}

/* solum qui lusorem videt et currit funem non videt */
interior vacuum
_funes_curare (
    HarenaInsidiae* h,
             Pugna* p)
{
    i32 j;
    i32 k;

    si (h->invisus)
    {
        redde;
    }
    per (j = ZEPHYRUM; j < INSIDIAE_MAXIMAE; j++)
    {
        constans Insidia* s = &h->machina.singulae[j];

        si (s->status != INSIDIA_STAT || s->genus != INSIDIA_FUNIS)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            constans PugnaCreatura* c = &p->creaturae[k];

            si (   _viva(c) && c->vidit && (h->phasis
                    == HARENA_INSIDIAE_STRUIT || h->phasis
                    == HARENA_INSIDIAE_CURRIT)
                && insidiae_ad_funem(s, c->x, c->z, NIHIL) < 0.35f)
            {
                _catenam_incipere(h, p);
                (vacuum)insidiam_agere(&h->machina, j, c->x, c->z,
                    FALSUM);
                frange;
            }
        }
    }
}

interior b32
_percutere (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m,
                    i32  index,
                    s32  damnum,
                    f32  x,
                    f32  z,
                    f32  impulsus)
{
    si (_normare(&x, &z) < 0.001f)
    {
        x = 1.0f;
        z = 0.0f;
    }
    si (!pugna_creaturam_percutere(p, m, index, damnum, x, z, impulsus))
    {
        redde FALSUM;
    }
    h->occisae += _viva(&p->creaturae[index]) ? ZEPHYRUM : I;
    redde VERUM;
}

interior vacuum
_saxum_ferit (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m,
       constans Insidia* s,
                    s32  damnum)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c     = &p->creaturae[k];
                           f32  x     = c->x - s->x;
                           f32  z     = c->z - s->z;
                           f32  ante  = x * s->casus_x + z * s->casus_z;
                           f32  latus = (f32)fabs((f64)(x * s->casus_z
                               - z * s->casus_x));

        si (   ante > -0.3f && ante < INSIDIAE_SAXUM_ALTUM + 0.5f
            && latus < INSIDIAE_SAXUM_LATUM * 0.5f + 0.5f)
        {
            (vacuum)_percutere(h, p, m, k, damnum, s->casus_x,
                s->casus_z, 5.0f);
        }
    }
}

interior vacuum
_dolium_ferit (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m,
       constans Insidia* s,
                    s32  damnum)
{
    i32 k;

    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        f32 x = p->creaturae[k].x - s->x;
        f32 z = p->creaturae[k].z - s->z;

        si (_distantia(x, z) < INSIDIAE_DOLII_RADIUS + 0.3f)
        {
            (vacuum)_percutere(h, p, m, k, damnum, x, z, 9.0f);
        }
    }
}

interior vacuum
_eventus_curare (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 k;

    per (k = ZEPHYRUM; k < h->machina.eventuum; k++)
    {
        constans InsidiaeEventus* e = &h->machina.eventus[k];
                constans Insidia* s = &h->machina.singulae[e->index];

        si (e->genus == INSIDIAE_EVENTUS_AGIT)
        {
            h->nexus    = e->ordo;
            h->focus_x  = (s->x + s->ad_x) * 0.5f;
            h->focus_z  = (s->z + s->ad_z) * 0.5f;
        }
        alioquin si (e->genus == INSIDIAE_EVENTUS_CECIDIT)
        {
            _saxum_ferit(h, p, m, s, (s32)(II + e->ordo / V));
        }
        alioquin
        {
            _dolium_ferit(h, p, m, s, (s32)(IV + e->ordo / IV));
            _nuntiare(p, PUGNA_EVENTUS_EXPLODIT, s->x, s->z,
                INSIDIAE_DOLII_RADIUS);
        }
    }
}

interior vacuum
_undam_gradi (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 k;

    h->unda += UNDAE_CELERITAS * PUGNA_DT;
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        f32 x = p->creaturae[k].x - h->focus_x;
        f32 z = p->creaturae[k].z - h->focus_z;

        si (   _viva(&p->creaturae[k]) && !h->mentes[k].percussa
            && _distantia(x, z) < h->unda)
        {
            h->mentes[k].percussa     = VERUM;
            p->creaturae[k].tarditas  = 0.0f;
            (vacuum)_percutere(h, p, m, k, (s32)(I + h->nexus / II), x,
                z, 11.0f);
        }
    }
}

interior vacuum
_phasis_ponere (
            HarenaInsidiae* h,
    HarenaInsidiarumPhasis  phasis)
{
    h->phasis = phasis;
    h->gradus = ZEPHYRUM;
}

interior vacuum
_phasis_curare (
         HarenaInsidiae* h,
                  Pugna* p,
    constans PugnaMores* m)
{
    i32 k;

    h->gradus++;
    commutatio (h->phasis)
    {
        casus HARENA_INSIDIAE_STRUIT:
            _praevidere(h);
            frange;
        casus HARENA_INSIDIAE_CURRIT:
            si (insidiae_agunt(&h->machina))
            {
                frange;
            }
            h->optima = h->nexus > h->optima ? h->nexus : h->optima;
            si (h->nexus < HARENA_INSIDIARUM_FINIS)
            {
                _phasis_ponere(h, HARENA_INSIDIAE_QUIESCIT);
                frange;
            }
            _phasis_ponere(h, HARENA_INSIDIAE_TENET);
            h->eventus.tenuit = VERUM;
            _haerere(p, 1.0f);
            frange;
        casus HARENA_INSIDIAE_TENET:
            si (h->gradus < TENET_GRADUS)
            {
                frange;
            }
            _phasis_ponere(h, HARENA_INSIDIAE_UNDA);
            h->unda             = 0.0f;
            h->unda_summa       = 4.0f + 1.15f * (f32)h->nexus;
            h->eventus.undavit  = VERUM;
            per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
            {
                h->mentes[k].percussa = FALSUM;
            }
            _nuntiare(p, PUGNA_EVENTUS_EXPLODIT, h->focus_x, h->focus_z,
                h->unda_summa);
            frange;
        casus HARENA_INSIDIAE_UNDA:
            _undam_gradi(h, p, m);
            si (h->unda >= h->unda_summa)
            {
                _haerere(p, 0.0f);
                _phasis_ponere(h, HARENA_INSIDIAE_QUIESCIT);
            }
            frange;
        casus HARENA_INSIDIAE_QUIESCIT:
            si (h->gradus >= QUIETIS_GRADUS)
            {
                insidiae_colligere(&h->machina);
                h->eventus.redierunt  = VERUM;
                h->examinata          = ZEPHYRUM;
                h->examinis_maximum   = ZEPHYRUM;
                h->examinis_caput     = INSIDIA_NULLA;
                _phasis_ponere(h, HARENA_INSIDIAE_STRUIT);
            }
            frange;
        ordinarius:
            frange;
    }
}


/* ==================================================
 * Initium et gradus
 * ================================================== */

vacuum
harena_insidiae_incipere (
         HarenaInsidiae* h,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i64  semen,
                    i32  circuitus)
{
    i32 optima   = circuitus > I ? h->optima : ZEPHYRUM;
    i32 numerus  = CREATURAE_PRIMAE + IV * (circuitus - I);
    i32 conatus;
    i32 k;

    memset(h, ZEPHYRUM, magnitudo(*h));
    sors_seminare(&h->sors, semen + (i64)circuitus, XXXI);
    insidiae_purgare(&h->machina);
    h->circuitus       = circuitus;
    h->optima          = optima;
    h->latebra         = 1.0f;
    h->ultima          = INSIDIA_NULLA;
    h->caput           = INSIDIA_NULLA;
    h->examinis_caput  = INSIDIA_NULLA;
    h->eventus.posita  = INSIDIA_NULLA;
    h->meta            = INSIDIA_NULLA;
    pugna_incipere(pugna, mores, HARENA_INSIDIARUM_LATITUDO,
        HARENA_INSIDIARUM_PROFUNDITAS, I, semen);
    pugna->sine_undis = VERUM;
    pugna->athletae[ZEPHYRUM].x = 0.0f;
    pugna->athletae[ZEPHYRUM].z = DIMIDIUM_Z - 2.0f;
    pugna->athletae[ZEPHYRUM].ante_x = 0.0f;
    pugna->athletae[ZEPHYRUM].ante_z = -1.0f;
    numerus = numerus > CREATURAE_SUMMAE ? CREATURAE_SUMMAE : numerus;
    per (conatus = ZEPHYRUM; numerus && conatus < M; conatus++)
    {
        PugnaGenus genus = numerus % III ? PUGNA_LIMAX : PUGNA_SPORA;
               f32 x = (sors_f32(&h->sors) * 2.0f - 1.0f)
                   * (DIMIDIUM_X - 2.0f);
               f32 z = (sors_f32(&h->sors) * 2.0f - 1.0f)
                   * (DIMIDIUM_Z - 2.0f);
               b32 liberum = _distantia(x, z - (DIMIDIUM_Z - 2.0f))
                   > VISUS + 1.5f;

        per (k = ZEPHYRUM; k < PUGNA_CREATURAE && liberum; k++)
        {
            liberum = !pugna->creaturae[k].adest || _distantia(
                pugna->creaturae[k].x - x, pugna->creaturae[k].z - z)
                > 2.2f;
        }
        si (!liberum)
        {
            perge;
        }
        k = pugna_creaturam_addere(pugna, mores, genus,
            genus == PUGNA_SPORA ? PUGNA_SPORAE_SCALA : SCALA_LIMACIS,
            x, z);
        si (k == PUGNA_NEMO)
        {
            frange;
        }
        pugna->creaturae[k].sedes_x = x;
        pugna->creaturae[k].sedes_z = z;
        pugna->creaturae[k].vita     = genus == PUGNA_SPORA
            ? mores->spora_vita : mores->limax_vita;
        numerus--;
    }
}

interior vacuum
_latebram_curare (
    HarenaInsidiae* h,
             Pugna* p,
               b32  petit)
{
    b32 patet = p->athletae[ZEPHYRUM].actus == PUGNA_IACET;
    i32 k;

    si (petit && !h->invisus && !patet && h->latebra > 0.1f)
    {
        h->invisus          = VERUM;
        h->eventus.evanuit  = VERUM;
        per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
        {
            si (p->creaturae[k].vidit && !h->vocis_mora)
            {
                h->vocis_mora = VOCUM_MORA;
                _loqui(h, p, k, VOX_QUAERIT);
            }
        }
    }
    alioquin si (petit && !h->invisus)
    {
        h->eventus.negatum = VERUM;
    }
    alioquin si (petit)
    {
        patet = VERUM;
    }
    si (h->invisus && h->phasis == HARENA_INSIDIAE_STRUIT)
    {
        h->latebra  -= PUGNA_DT / LATEBRAE_TEMPUS;
        patet       = patet || h->latebra <= 0.0f;
    }
    alioquin si (!h->invisus)
    {
        h->latebra += PUGNA_DT / LATEBRAE_REDITUS;
    }
    h->latebra = h->latebra < 0.0f ? 0.0f : h->latebra > 1.0f ? 1.0f
        : h->latebra;
    si (h->invisus && patet)
    {
        h->invisus           = FALSUM;
        h->eventus.apparuit  = VERUM;
    }
}

vacuum
harena_insidiae_gradi (
             HarenaInsidiae* h,
                      Pugna* pugna,
        constans PugnaMores* mores,
     constans PugnaVoluntas* voluntates,
  constans InsidiaeVoluntas* struens)
{
      PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
        PugnaMores  hic;
               f32  procul;
               i32  k;

    /* sola relicta non fugit: insidiis fugiens capi non potest */
    hic               = *mores;
    hic.spora_timida  = FALSUM;
    memset(&h->eventus, ZEPHYRUM, magnitudo(h->eventus));
    h->eventus.posita = INSIDIA_NULLA;
    _latebram_curare(h, pugna, struens->evanescit);
    si (struens->proxima || struens->prior)
    {
        h->manu = (InsidiaGenus)(((i32)h->manu + (struens->proxima ? I
            : INSIDIARUM_GENERA - I)) % INSIDIARUM_GENERA);
        h->eventus.mutatum  = VERUM;
        h->tenditur         = FALSUM;    /* aliud petit: nihil fit */
    }
    pugna->pax = h->invisus ? PUGNA_DT * 2.0f : 0.0f;
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        si (_viva(&pugna->creaturae[k]))
        {
            _creaturam_ducere(h, pugna, k);
        }
    }
    pugna_gradi(pugna, &hic, voluntates, PUGNA_DT);
    /* eventus huius gradus: et quod lusor et quod machina ipsa agit */
    insidiae_gradi(&h->machina, PUGNA_DT);
    si (h->phasis == HARENA_INSIDIAE_STRUIT && a->actus != PUGNA_IACET
        && pugna->exitus == PUGNA_PUGNATUR)
    {
        _positionem_curare(h, pugna, struens->ponit);
    }
    alioquin
    {
        h->tenebat   = struens->ponit;
        h->ultima    = INSIDIA_NULLA;
        h->tenditur  = FALSUM;
    }
    _ictum_curare(h, pugna, mores);
    /* ictus qui catenam incipit non prodit, etsi creaturam ferit */
    si (   h->invisus && h->phasis == HARENA_INSIDIAE_STRUIT
        && (a->percussae[ZEPHYRUM] || a->percussae[I]))
    {
        h->invisus           = FALSUM;
        h->eventus.apparuit  = VERUM;
    }
    _funes_curare(h, pugna);
    _eventus_curare(h, pugna, mores);
    _phasis_curare(h, pugna, mores);
    h->propositum.adest = FALSUM;
    si (   h->phasis == HARENA_INSIDIAE_STRUIT
        && a->actus  != PUGNA_IACET && pugna->exitus == PUGNA_PUGNATUR)
    {
        _proponere(h, pugna);
    }
    _voces_gradi(h, pugna);
    procul         = h->phasis == HARENA_INSIDIAE_STRUIT ? 0.0f : 1.0f;
    h->prospectus  += (procul - h->prospectus) * (procul > 0.5f ? 0.07f
        : 0.04f);
    si (pugna->exitus != PUGNA_PUGNATUR)
    {
        redde;
    }
    si (a->actus == PUGNA_IACET)
    {
        pugna->exitus = PUGNA_PERDITA;
    }
    /* numeri prius leguntur */
    alioquin si (   !pugna_vivae(pugna)
                 && h->phasis == HARENA_INSIDIAE_STRUIT)
    {
        pugna->exitus = PUGNA_VICTA;
        _nuntiare(pugna, PUGNA_EVENTUS_VICTORIA, a->x, a->z, 0.0f);
    }
}


/* ==================================================
 * Automaton
 * ================================================== */

PugnaVoluntas
harena_insidiae_automaton (
      HarenaInsidiae* h,
      constans Pugna* pugna,
    InsidiaeVoluntas* struens)
{
    hic_manens constans f32 VIA[][II] = {
        { -14.0f, 5.0f }, { -14.0f, -5.0f }, { 11.0f, -5.0f },
        { 13.5f, -2.5f }, { 12.0f, 1.0f }, { -9.0f, 1.0f },
        { -11.0f, 3.5f }, { -9.0f, 6.0f }, { 12.0f, 6.0f }
    };
    constans i32 metae = (i32)(magnitudo(VIA) / magnitudo(VIA[
        ZEPHYRUM]));
    constans PugnaAthleta* a = &pugna->athletae[ZEPHYRUM];
            PugnaVoluntas  v;
                      f32  l;

    memset(&v, ZEPHYRUM, magnitudo(v));
    memset(struens, ZEPHYRUM, magnitudo(*struens));
    si (h->phasis != HARENA_INSIDIAE_STRUIT)
    {
        redde v;
    }
    struens->evanescit = !h->invisus && h->latebra > 0.9f;
    si (h->automati < metae)
    {
        b32 saxa = harena_insidiae_copia(h, INSIDIA_SAXUM) > ZEPHYRUM;
        b32 dolia = harena_insidiae_copia(h, INSIDIA_DOLIUM)
            > ZEPHYRUM;

        v.x  = VIA[h->automati][ZEPHYRUM] - a->x;
        v.z  = VIA[h->automati][I] - a->z;
        l    = _normare(&v.x, &v.z);
        si (l < 0.4f)
        {
            h->automati++;
        }
        struens->ponit    = h->automati > I && (saxa || dolia);
        struens->proxima  = h->manu == INSIDIA_SAXUM && !saxa && dolia;
        si (h->automati > I && !saxa && !dolia)
        {
            h->automati = metae;
        }
        redde v;
    }
    /* ad caput: a latere aversum a catena */
    v.x  = VIA[I][ZEPHYRUM] - 0.4f - a->x;
    v.z  = VIA[I][I] - a->z;
    l    = _normare(&v.x, &v.z);
    si (l < 0.5f)
    {
        v.x      = 0.3f;
        v.z      = 0.0f;
        v.ictus  = pugna->passus % XXX < V;
    }
    redde v;
}

i32
harena_insidiae_signatura (
    constans HarenaInsidiae* h)
{
    i32 summa = 2166136261u;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < INSIDIAE_MAXIMAE; k++)
    {
        constans Insidia* s = &h->machina.singulae[k];
                     f32  fracta[IV];
                     i32  bita[IV];

        si (s->status == INSIDIA_ABEST)
        {
            perge;
        }
        fracta[ZEPHYRUM]  = s->x + 0.0f;
        fracta[I]         = s->z + 0.0f;
        fracta[II]        = s->angulus + 0.0f;
        fracta[III]       = s->axis_x + 0.0f;
        memcpy(bita, fracta, magnitudo(bita));
        per (j = ZEPHYRUM; j < IV; j++)
        {
            summa = (summa ^ bita[j]) * 16777619u;
        }
        summa = (summa ^ (i32)s->status) * 16777619u;
    }
    redde (summa ^ h->nexus ^ (h->occisae << VIII)) * 16777619u;
}
