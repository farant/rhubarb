/* ambulator_pernox.c - vide ambulator_pernox.h */

#include "ambulator_pernox.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "statua_mensura.h"
#include <math.h>
#include <string.h>

#define LATITUDO          CCCXX
#define ALTITUDO          CLXXX
#define LITTERA           VI
#define BITUM(b)          ((i32)I << (b))
#define GYRUS             6.28318530718

/* locus: unitates; persona II alta est */
#define FOCI_DISTANTIA    1.75f
#define FOCI_RADIUS       0.6f
#define FOCI_AREA         1.05f     /* sine herba */
#define FOCI_GRADUS       0.35f     /* quantum supra aut infra pedes */
#define PARTES_FOCI       VIII
#define OCULI_LONGE       5.4f /* a medio inter focum et personam*/
#define OCULI_ALTE        1.9f
#define OCULI_SPECTAT     0.75f     /* altitudo puncti spectati */
#define OCULI_TERRA       0.8f      /* saltem supra solum suum */
#define OCULI_CAMPUS      38.0f
#define OCULI_PARTICULAE  VI
#define ASSECLAE_GRADUS   1.2f      /* solum eius ab illo personae */

#define BACULI_LIMEN      16000
#define MURIS_VIA         30       /* pixela: responsum alterum */

/* tabella */
#define TABELLAE_LATUS    176
#define TABELLAE_ALTITUDO 58
#define TABELLAE_Y        61
#define ALBUS             RGB(250, 250, 240)
#define CLARUS            RGB(200, 208, 212)
#define PALLIDUS          RGB(150, 160, 172)
#define AURUM             RGB(255, 210, 90)
#define UMBRA             RGB(18, 22, 30)
#define PAGINA            RGBA(16, 21, 31, 215)
#define ELECTA            RGBA(74, 88, 110, 235)

/* asseclae circa focum: gyrus a persona (gradus) et distantia; latus
 * oculi vacat */
hic_manens constans f32 LOCI_ASSECLARUM[ASSECLAE_MAXIMUS][II] = {
    { 62.0f, 1.55f }, { -58.0f, 1.6f }, { 100.0f, 1.75f },
    { -98.0f, 1.7f }, { 36.0f, 2.35f }, { -34.0f, 2.4f },
    { 78.0f, 2.5f }, { -76.0f, 2.45f }, { 126.0f, 2.2f },
    { -124.0f, 2.25f }, { 104.0f, 2.8f }, { -106.0f, 2.75f }
};

b32
ambulator_pernoctem_creare (
     AmbulatorPernox* a,
             Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->piscina  = piscina;
    a->cyclus   = -1;
    a->tabula       = tabula_pixelorum_creare_nuda(piscina, LATITUDO,
        ALTITUDO);
    a->focus_valet  = mercator_picturam_struere(&a->focus, piscina);
    redde a->tabula && a->focus_valet;
}


/* ==================================================
 * Locus
 * ================================================== */

/* solum siccum: vadum quoque gressibile est, sed ignem non fert */
interior b32
_siccum (
    constans MundusSolum* solum,
                     f32  y)
{
    redde !solum->fundi || y > solum->aquae_altitudo;
}

/* foco et circa eum solum aequum et siccum est; @y: altitudo eius */
interior b32
_focus_stat (
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32  pedes,
                     f32* y)
{
    i32 k;

    si (   !mundus_solum_altitudo(solum, x, z, y)
        || !_siccum(solum, *y)
        || fabs((f64)(*y - pedes)) > (f64)FOCI_GRADUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f64 g = GYRUS * (f64)k / 4.0;
        f32 h;

        si (   !mundus_solum_altitudo(solum,
                   x + FOCI_RADIUS * (f32)sin(g),
                   z + FOCI_RADIUS * (f32)cos(g), &h)
            || !_siccum(solum, h)
            || fabs((f64)(h - *y)) > (f64)FOCI_GRADUS)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* a medio ad oculum nihil obstat: nec clivus nec arbor nec domus */
interior b32
_oculus_videt (
           constans MundusSolum* solum,
                            f32  medium_x,
                            f32  medium_z,
                            f32  pedes,
    constans StereometriaVector* oculus)
{
    i32 k;

    per (k = II; k <= OCULI_PARTICULAE; k++)
    {
        f32 t = (f32)k / (f32)OCULI_PARTICULAE;
        f32 x = medium_x + (oculus->x - medium_x) * t;
        f32 z = medium_z + (oculus->z - medium_z) * t;
        f32 y = pedes + OCULI_SPECTAT
            + (oculus->y - pedes - OCULI_SPECTAT) * t;
        f32 summum;

        /* cella nulla: vorago aut finis mundi, visui non obstat */
        si (   mundus_solum_summum(solum, x, z, &summum)
            && summum > y - 0.3f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_oculum_quaerere (
         AmbulatorPernox* a,
    constans MundusSolum* solum,
                     f64  gyrus)
{
    hic_manens constans f64 LATERA[IV] = { 0.82, -0.82, 1.35, -1.35 };
                        f32 medium_x = (a->x + a->foci_locus.x) * 0.5f;
                        f32 medium_z = (a->z + a->foci_locus.z) * 0.5f;
                        i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector o;
                       f32 terra;

        o.x = medium_x + OCULI_LONGE * (f32)sin(gyrus + LATERA[k]);
        o.z = medium_z + OCULI_LONGE * (f32)cos(gyrus + LATERA[k]);
        o.y = a->y + OCULI_ALTE;
        si (   mundus_solum_summum(solum, o.x, o.z, &terra)
            && o.y < terra + OCULI_TERRA)
        {
            o.y = terra + OCULI_TERRA;
        }
        si (   o.y < a->y + 2.0f * OCULI_ALTE
            && _oculus_videt(solum, medium_x, medium_z, a->y, &o))
        {
            a->oculi_locus = o;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quae in solo aequo stare non possunt absunt */
interior vacuum
_asseclas_ponere (
         AmbulatorPernox* a,
    constans MundusSolum* solum,
                     f64  gyrus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        Assecla* c     = &a->asseclae[k];
            /* a foco ad personam retro spectatur */
            f64 g     = gyrus + GYRUS * 0.5
                + (f64)LOCI_ASSECLARUM[k][ZEPHYRUM] * GYRUS / 360.0;
            f32 longe = LOCI_ASSECLARUM[k][I];

        memset(c, ZEPHYRUM, magnitudo(*c));
        c->actus   = ASSECLA_SEQUITUR;
        c->x       = a->foci_locus.x + longe * (f32)sin(g);
        c->z       = a->foci_locus.z + longe * (f32)cos(g);
        c->ante_x  = -(f32)sin(g);
        c->ante_z  = -(f32)cos(g);
        c->adest   = mundus_solum_altitudo(solum, c->x, c->z, &c->y)
            && _siccum(solum, c->y)
            && fabs((f64)(c->y - a->y)) < (f64)ASSECLAE_GRADUS;
    }
}

b32
ambulator_pernoctis_locum_quaerere (
         AmbulatorPernox* a,
    constans MundusSolum* solum,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  facies)
{
    i32 k;

    si (!solum || !a->focus_valet)
    {
        redde FALSUM;
    }
    a->x = x;
    a->y = y;
    a->z = z;
    /* primum quo spectat, deinde alternis lateribus */
    per (k = ZEPHYRUM; k < PARTES_FOCI; k++)
    {
        f64 pars  = (f64)((k + I) / II) * ((k & I) ? 1.0 : -1.0);
        f64 gyrus = (f64)facies * GYRUS / 360.0
            + pars * GYRUS / (f64)PARTES_FOCI;

        a->foci_locus.x = x + FOCI_DISTANTIA * (f32)sin(gyrus);
        a->foci_locus.z = z + FOCI_DISTANTIA * (f32)cos(gyrus);
        si (   !_focus_stat(solum, a->foci_locus.x, a->foci_locus.z, y,
                   &a->foci_locus.y)
            || !_oculum_quaerere(a, solum, gyrus))
        {
            perge;
        }
        a->facies = (f32)fmod(gyrus * 360.0 / GYRUS + 720.0, 360.0);
        _asseclas_ponere(a, solum, gyrus);
        redde VERUM;
    }
    redde FALSUM;
}


/* ==================================================
 * Quaestio et claves
 * ================================================== */

vacuum
ambulator_pernoctem_rogare (
     AmbulatorPernox* a,
                 b32  per_moderamen)
{
    pernoctem_rogare(&a->pernox);
    a->per_moderamen   = per_moderamen;
    /* quae iam tenentur ictus non sunt */
    a->bullae          = ~(i32)ZEPHYRUM;
    a->baculus_tentus  = VERUM;
    a->confirmata      = FALSUM;
    a->mus_visus       = FALSUM;
    a->statua          = NIHIL;
}

b32
ambulator_pernox_tenet (
    constans AmbulatorPernox* a)
{
    redde a->pernox.status == PERNOX_ROGAT
        || a->pernox.status == PERNOX_CLAUDITUR
        || a->pernox.status == PERNOX_SEDET;
}

b32
ambulator_pernox_sedet (
    constans AmbulatorPernox* a)
{
    redde a->pernox.status == PERNOX_SEDET;
}

/* bulla aut clavis agendi: confirmat, aut scaenam transilit */
interior vacuum
_agere (
    AmbulatorPernox* a)
{
    si (a->pernox.status == PERNOX_ROGAT)
    {
        a->confirmata = VERUM;
    }
    alioquin
    {
        pernoctem_transilire(&a->pernox);
    }
}

interior vacuum
_redire (
    AmbulatorPernox* a)
{
    si (a->pernox.status == PERNOX_ROGAT)
    {
        pernoctem_negare(&a->pernox);
    }
    alioquin
    {
        pernoctem_transilire(&a->pernox);
    }
}

/* mus: motus ad latus responsum eligit, pressio confirmat */
interior vacuum
_murem_accipere (
     AmbulatorPernox* a,
    constans Eventus* e)
{
    s32 via;

    si (e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        a->per_moderamen = FALSUM;
        _agere(a);
        redde;
    }
    si (!a->mus_visus)
    {
        a->mus_visus  = VERUM;
        a->mus_x      = e->datum.mus.x;
        redde;
    }
    via = e->datum.mus.x - a->mus_x;
    si (via > MURIS_VIA || via < -MURIS_VIA)
    {
        a->per_moderamen  = FALSUM;
        a->mus_x          = e->datum.mus.x;
        pernoctem_eligere(&a->pernox, via < ZEPHYRUM);
    }
}

vacuum
ambulator_pernoctem_clavis (
     AmbulatorPernox* a,
    constans Eventus* e)
{
    s32 clavis;
    s32 runa;

    si (   ambulator_pernox_tenet(a) && (e->genus == EVENTUS_MUS_MOTUS
        || e->genus == EVENTUS_MUS_DEPRESSUS))
    {
        _murem_accipere(a, e);
        redde;
    }
    si (   !ambulator_pernox_tenet(a)
        || e->genus              != EVENTUS_CLAVIS_DEPRESSUS
        || e->datum.clavis.actio == EVENTUS_ACTIO_ITERATA)
    {
        redde;
    }
    a->per_moderamen  = FALSUM;
    clavis            = (s32)e->datum.clavis.clavis;
    runa              = e->datum.clavis.runa;
    si (clavis == CLAVIS_SINISTER || runa == 'a' || runa == 'A')
    {
        pernoctem_eligere(&a->pernox, VERUM);
    }
    alioquin si (clavis == CLAVIS_DEXTER || runa == 'd' || runa == 'D')
    {
        pernoctem_eligere(&a->pernox, FALSUM);
    }
    alioquin si (runa == 'y' || runa == 'Y')
    {
        pernoctem_eligere(&a->pernox, VERUM);
        _agere(a);
    }
    alioquin si (   clavis == CLAVIS_EFFUGIUM || runa == 'n'
                 || runa   == 'N')
    {
        _redire(a);
    }
    alioquin si (   clavis == CLAVIS_REDITUS || clavis == CLAVIS_SPATIUM
                 || runa   == 'e' || runa == 'E')
    {
        _agere(a);
    }
}

vacuum
ambulator_pernoctem_notitia (
             AmbulatorPernox* a,
    constans ModeramenNotitia* notitia)
{
    constans ModeramenLectio* l        = &notitia->lectio;
                         i32  pressae  = l->bullae & ~a->bullae;
                         s32  x        = (s32)l->sinister_x;

    si (!ambulator_pernox_tenet(a))
    {
        redde;
    }
    a->bullae = l->bullae;
    si (pressae)
    {
        a->per_moderamen = VERUM;
    }
    si (x > -BACULI_LIMEN && x < BACULI_LIMEN)
    {
        a->baculus_tentus = FALSUM;
    }
    alioquin si (!a->baculus_tentus)
    {
        a->baculus_tentus  = VERUM;
        a->per_moderamen   = VERUM;
        pernoctem_eligere(&a->pernox, x < 0);
    }
    si (pressae & BITUM(MODERAMEN_BULLA_CRUX_SINISTRA))
    {
        pernoctem_eligere(&a->pernox, VERUM);
    }
    si (pressae & BITUM(MODERAMEN_BULLA_CRUX_DEXTRA))
    {
        pernoctem_eligere(&a->pernox, FALSUM);
    }
    si (pressae & BITUM(MODERAMEN_BULLA_DEXTRA))
    {
        _redire(a);
    }
    alioquin si (pressae & BITUM(MODERAMEN_BULLA_INFERA))
    {
        _agere(a);
    }
}

PernoxEventum
ambulator_pernoctem_agere (
     AmbulatorPernox* a,
                 f32  hora,
                 s64  ms)
{
    si (a->confirmata)
    {
        a->confirmata = FALSUM;
        (vacuum)pernoctem_confirmare(&a->pernox, hora);
    }
    a->mundi += (f32)(ms < C ? ms : C) / 1000.0f;
    redde pernox_promovere(&a->pernox, ms);
}


/* ==================================================
 * Scaena
 * ================================================== */

vacuum
ambulator_pernoctis_personam (
     AmbulatorPernox* a,
        StatuaLocata* locata)
{
    constans Statua* statua = locata->statua;
                f32  duratio;

    si (!ambulator_pernox_sedet(a) || !statua)
    {
        redde;
    }
    si (a->statua != statua)
    {
        a->statua  = statua;
        a->cyclus  = statua_cyclum_invenire(statua, "sit", NIHIL);
        a->sedet   = a->cyclus >= ZEPHYRUM;
        si (!a->sedet)
        {
            a->cyclus = statua_cyclum_invenire(statua, "idle", NIHIL);
        }
    }
    si (a->matricum < statua->nodorum)
    {
        a->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
            a->piscina, statua->nodorum
                * magnitudo(StereometriaMatrix), VIII);
        a->matricum = a->matrices ? statua->nodorum : ZEPHYRUM;
    }
    si (a->cyclus < ZEPHYRUM || !a->matrices)
    {
        redde;
    }
    duratio = statua->cycli[a->cyclus].duratio;
    statua_positura(statua, a->cyclus, duratio > 0.0f
        ? (f32)fmod((f64)a->mundi, (f64)duratio) : 0.0f, a->matrices);
    locata->matrices = a->matrices;
}

vacuum
ambulator_pernoctem_locare (
      AmbulatorPernox* a,
    constans Peculium* peculium,
      AsseclaePictura* asseclae,
        StatuaLocatae* index)
{
    i32 k;

    si (!ambulator_pernox_sedet(a))
    {
        redde;
    }
    mercator_focum_locare(&a->focus, index, a->foci_locus.x,
        a->foci_locus.y, a->foci_locus.z, 0.4f, a->mundi);
    si (!asseclae || !peculium)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS
        && (s32)k < peculium->res[PECULIUM_ASSECLA]; k++)
    {
        a->asseclae[k].forma = peculium->formae[k];
        si (a->asseclae[k].adest)
        {
            asseclam_locare(asseclae, index, k, &a->asseclae[k],
                a->mundi);
        }
    }
}

vacuum
ambulator_pernoctis_oculum (
     constans AmbulatorPernox* a,
                 StatuaOculus* oculus)
{
    f64 dx;
    f64 dy;
    f64 dz;

    si (!ambulator_pernox_sedet(a))
    {
        redde;
    }
    dx = (f64)((a->x + a->foci_locus.x) * 0.5f - a->oculi_locus.x);
    dy = (f64)(a->y + OCULI_SPECTAT - a->oculi_locus.y);
    dz = (f64)((a->z + a->foci_locus.z) * 0.5f - a->oculi_locus.z);
    oculus->locus = a->oculi_locus;
    oculus->gyrus = (f32)(atan2(dx, -dz) * 360.0 / GYRUS);
    oculus->inclinatio  = (f32)(atan2(-dy, sqrt(dx * dx + dz * dz))
        * 360.0 / GYRUS);
    oculus->campus      = OCULI_CAMPUS;
}


/* ==================================================
 * Tabella quaestionis
 * ================================================== */

interior vacuum
_quadrum (
    TabulaPixelorum* t,
                i32  x,
                i32  y,
                i32  latitudo,
                i32  altitudo,
                i32  color)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (k = ZEPHYRUM; k < latitudo; k++)
        {
            tabula_pixelorum_ponere_pixelum(t, x + k, y + j, color);
        }
    }
}

interior vacuum
_lineam (
       AmbulatorPernox* a,
                    i32  medium,
                    i32  y,
    constans character* textus,
                    i32  color)
{
       i32 x = medium - (i32)strlen(textus) * LITTERA / II;
    chorda c = chorda_ex_literis(textus, a->piscina);

    tabula_pixelorum_pingere_chordam(a->tabula, x + I, y + I, c,
        UMBRA);
    tabula_pixelorum_pingere_chordam(a->tabula, x, y, c, color);
}

interior vacuum
_quaestionem_pingere (
    AmbulatorPernox* a)
{
    i32 x    = (LATITUDO - TABELLAE_LATUS) / II;
    b32 ita  = a->pernox.ita;

    _quadrum(a->tabula, x, TABELLAE_Y, TABELLAE_LATUS,
        TABELLAE_ALTITUDO, PAGINA);
    _lineam(a, LATITUDO / II, TABELLAE_Y + IX, "Do you want to camp?",
        ALBUS);
    _quadrum(a->tabula, ita ? CXX - XX : CC - XX, TABELLAE_Y + 23,
        XL, XIII, ELECTA);
    _lineam(a, CXX, TABELLAE_Y + 26, "Yes", ita ? AURUM : CLARUS);
    _lineam(a, CC, TABELLAE_Y + 26, "No", ita ? CLARUS : AURUM);
    si (a->per_digitum)
    {
        redde;    /* bullae in vitro "Yes" et "No" dicunt */
    }
    _lineam(a, LATITUDO / II, TABELLAE_Y + 44, a->per_moderamen
        ? "[A] choose  [B] back" : "[Enter] choose  [Esc] back",
        PALLIDUS);
}

vacuum
ambulator_pernoctem_pingere (
     AmbulatorPernox* a,
             Pictrix* pictrix)
{
    PiscinaNotatio nota;

    si (!a->tabula || a->pernox.status != PERNOX_ROGAT)
    {
        redde;
    }
    nota = piscina_notare(a->piscina);
    tabula_pixelorum_vacare(a->tabula, ZEPHYRUM);
    _quaestionem_pingere(a);
    (vacuum)pictrix_tabulam_pingere(pictrix, a->tabula, VERUM);
    piscina_reficere(a->piscina, nota);
}

vacuum
ambulator_pernoctis_lucem (
     constans AmbulatorPernox* a,
             StatuaPictrixLux* lux)
{
    si (ambulator_pernox_sedet(a))
    {
        lux->puteus[ZEPHYRUM]  = a->foci_locus.x;
        lux->puteus[I]         = a->foci_locus.z;
        lux->puteus[II]        = FOCI_AREA;
    }
}
