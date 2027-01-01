/* harena_turba_pictura.c - vide harena_turba_pictura.h */

#include "harena_turba_pictura.h"
#include "harena_lateris_formae.h"
#include "partes_hypogei.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265f
#define TEGULA         12.0f
#define TEGULAE        V          /* per latus */
#define TEGULAE_VARIAE III
#define RUPES_VARIAE   IV
#define ORNATUS_VARII  X
#define MURI_LATUS     6.0f
#define MURI_VARII     III
#define LUMINUM_FORMAE III        /* pro valore */
#define UNDARUM        XXXII      /* displosiones simul visae */
#define UNDAE_GRADUS   XVI
#define UNDAE_FORMAE   V
#define MAGNETIS_FORMAE VI        /* pro gradu auctus */
#define ANULI_LATUS    XLVIII

nomen structura {
    f32 x;
    f32 z;
    i32 magna;                    /* I: lineae plenae, non victi */
    i32 gradus;                   /* residui; 0: vacat */
} Unda;

structura HarenaTurbaPictura {
                 Piscina* piscina;    /* soli huius; NIHIL: nullum */
    constans HarenaTurba* t;
             HarenaForma  solum[TEGULAE_VARIAE];
             HarenaForma  rupes[RUPES_VARIAE];
             HarenaForma  muri[MURI_VARII];
             HarenaForma  ornatus[ORNATUS_VARII];
             HarenaForma  lumina[LUMINUM_FORMAE];
             HarenaForma  undae[II][UNDAE_FORMAE];
             HarenaForma  magnes[MAGNETIS_FORMAE];
             HarenaForma  scala;
             HarenaForma  signum;     /* anulus circa scalam */
                    Unda  surgentes[UNDARUM];
                     i32  proxima;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Formae
 * ================================================== */

interior b32
_partem (
    HarenaTurbaPictura* p,
           PartesThema  thema,
           PartisForma  f,
           HarenaForma* forma)
{
    Statua* statua = partes_hypogei_struere(p->piscina, thema, &f);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        p->piscina, statua->nodorum * magnitudo(StereometriaMatrix),
        VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior b32
_campum_struere (
    HarenaTurbaPictura* p,
           PartesThema  thema)
{
    hic_manens constans PartisGenus GENERA[ORNATUS_VARII] = {
        PARS_FILICES, PARS_FUNGI, PARS_OSSA, PARS_RUDERA,
        PARS_CRYSTALLI, PARS_FILICES, PARS_FUNGI, PARS_OSSA,
        PARS_RUDERA, PARS_FILICES
    };
    PartisForma f;
            b32 bene = VERUM;
            i32 k;

    per (k = ZEPHYRUM; k < TEGULAE_VARIAE && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_SOLUM);
        f.longitudo  = (i32)(TEGULA * 4.0f);
        f.latitudo   = (i32)(TEGULA * 4.0f);
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->solum[k]);
    }
    per (k = ZEPHYRUM; k < RUPES_VARIAE && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_MOLES);
        f.longitudo  = (i32)(HARENA_RUPIS_TURBAE_LATUS * 4.0f);
        f.latitudo   = (i32)(HARENA_RUPIS_TURBAE_LATUS * 4.0f);
        f.summum     = (s32)(HARENA_RUPIS_TURBAE_ALTUM * 4.0f);
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->rupes[k]);
    }
    per (k = ZEPHYRUM; k < MURI_VARII && bene; k++)
    {
        f            = partes_hypogei_forma(PARS_MURUS);
        f.longitudo  = (i32)(MURI_LATUS * 4.0f);
        f.varietas   = k;
        bene         = _partem(p, thema, f, &p->muri[k]);
    }
    per (k = ZEPHYRUM; k < ORNATUS_VARII && bene; k++)
    {
        f           = partes_hypogei_forma(GENERA[k]);
        f.varietas  = k;
        bene        = _partem(p, thema, f, &p->ornatus[k]);
    }
    redde bene;
}

/* circulus planus in solo; @pleni: pars cuiusque lateris picta */
interior b32
_anulum_struere (
    HarenaTurbaPictura* p,
           HarenaForma* forma,
          constans f32* color,
                   f32  intus,
                   f32  extra,
                   f32  pleni)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lux;
               i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    lux = statua_structor_materia(s, color[ZEPHYRUM], color[I],
        color[II], FALSUM);
    per (k = ZEPHYRUM; k < ANULI_LATUS; k++)
    {
        f32 a   = 2.0f * PI * (f32)k / (f32)ANULI_LATUS;
        f32 b   = 2.0f * PI * ((f32)k + pleni) / (f32)ANULI_LATUS;
        f32 ca  = (f32)cos((f64)a);
        f32 sa  = (f32)sin((f64)a);
        f32 cb  = (f32)cos((f64)b);
        f32 sb  = (f32)sin((f64)b);

        statua_structor_triangulum(s, lux, _v(ca * intus, 0.06f, sa
            * intus), _v(ca * extra, 0.06f, sa * extra), _v(cb * extra,
            0.06f, sb * extra), _v(0.0f, -5.0f, 0.0f), NIHIL);
        statua_structor_triangulum(s, lux, _v(ca * intus, 0.06f, sa
            * intus), _v(cb * extra, 0.06f, sb * extra), _v(cb * intus,
            0.06f, sb * intus), _v(0.0f, -5.0f, 0.0f), NIHIL);
    }
    redde harena_formam_finire(p->piscina, s, forma, lux);
}

/* gemma: pyramides duae */
interior b32
_lumen_struere (
    HarenaTurbaPictura* p,
           HarenaForma* forma,
          constans f32* color,
                   f32  moles)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lux;

    si (!s)
    {
        redde FALSUM;
    }
    lux = statua_structor_materia(s, color[ZEPHYRUM], color[I],
        color[II], FALSUM);
    statua_structor_tubus(s, lux, _v(0.0f, 0.0f, 0.0f), 0.01f,
        _v(0.0f, 0.2f * moles, 0.0f), 0.15f * moles, IV, 0.0f, 1.0f,
        FALSUM);
    statua_structor_tubus(s, lux, _v(0.0f, 0.2f * moles, 0.0f), 0.15f
        * moles, _v(0.0f, 0.46f * moles, 0.0f), 0.01f, IV, 0.0f, 1.0f,
        FALSUM);
    redde harena_formam_finire(p->piscina, s, forma, lux);
}

interior b32
_lucentia_struere (
    HarenaTurbaPictura* p)
{
    hic_manens constans f32 LUMINUM[LUMINUM_FORMAE][III] = {
        /* purpura, non caerulea: a limacibus distat */
        { 190.0f, 84.0f, 255.0f }, { 122.0f, 255.0f, 150.0f },
        { 255.0f, 206.0f, 92.0f }
    };
    hic_manens constans f32 UNDAE[II][III] = {
        { 255.0f, 176.0f, 84.0f }, { 146.0f, 220.0f, 255.0f }
    };
    hic_manens constans f32 MAGNETIS[III]  = { 104.0f, 176.0f, 224.0f };
    hic_manens constans f32 SCALAE[III]    = { 255.0f, 220.0f, 120.0f };
    HarenaTurba gradus;            /* solus auctus legitur */
            b32 bene = VERUM;
            i32 k;

    memset(&gradus, ZEPHYRUM, magnitudo(gradus));
    per (k = ZEPHYRUM; k < LUMINUM_FORMAE && bene; k++)
    {
        bene = _lumen_struere(p, &p->lumina[k], LUMINUM[k], 1.0f + 0.35f
            * (f32)k);
    }
    /* radio I: locans non scalat, ergo formae per magnitudinem */
    per (k = ZEPHYRUM; k < II * UNDAE_FORMAE && bene; k++)
    {
        f32 t      = ((f32)(k % UNDAE_FORMAE) + 1.0f)
            / (f32)UNDAE_FORMAE;
        f32 radius = (k / UNDAE_FORMAE ? 4.2f : 1.9f) * t;

        bene = _anulum_struere(p, &p->undae[k / UNDAE_FORMAE][k
            % UNDAE_FORMAE], UNDAE[k / UNDAE_FORMAE], radius * (0.55f
            + 0.36f * t), radius, 1.0f);
    }
    per (k = I; k < MAGNETIS_FORMAE && bene; k++)
    {
        f32 radius;

        gradus.aucta.gradus[TURBA_AUCTUS_MAGNES]  = k;
        radius                                    = harena_turba_trahit(
            &gradus);
        bene = _anulum_struere(p, &p->magnes[k], MAGNETIS, radius
            - 0.07f, radius, 0.4f);
    }
    redde bene && _anulum_struere(p, &p->signum, SCALAE, 1.75f, 2.0f,
        0.6f);
}


/* ==================================================
 * Initium et finis
 * ================================================== */

HarenaTurbaPictura*
harena_turba_pictura_creare (
    Piscina* piscina)
{
    HarenaTurbaPictura* p = (HarenaTurbaPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

interior vacuum
_formas_dimittere (
           StatuaPictrix* sp,
    constans HarenaForma* formae,
                     i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (formae[k].statua)
        {
            statua_pictrix_dimittere(sp, formae[k].statua);
        }
    }
}

vacuum
harena_turba_picturam_dimittere (
    HarenaTurbaPictura* p,
         StatuaPictrix* pictrix)
{
    si (!p->piscina)
    {
        redde;
    }
    _formas_dimittere(pictrix, p->solum, TEGULAE_VARIAE);
    _formas_dimittere(pictrix, p->rupes, RUPES_VARIAE);
    _formas_dimittere(pictrix, p->muri, MURI_VARII);
    _formas_dimittere(pictrix, p->ornatus, ORNATUS_VARII);
    _formas_dimittere(pictrix, p->lumina, LUMINUM_FORMAE);
    _formas_dimittere(pictrix, p->undae[ZEPHYRUM], UNDAE_FORMAE);
    _formas_dimittere(pictrix, p->undae[I], UNDAE_FORMAE);
    _formas_dimittere(pictrix, p->magnes, MAGNETIS_FORMAE);
    _formas_dimittere(pictrix, &p->scala, I);
    _formas_dimittere(pictrix, &p->signum, I);
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

b32
harena_turba_picturam_incipere (
     HarenaTurbaPictura* p,
          StatuaPictrix* pictrix,
   constans HarenaTurba* turba)
{
    i32 altum = (i32)(turba->profunditas > ZEPHYRUM
        ? turba->profunditas : I);
    PartesThema thema = altum / VI % II ? PARTES_CELLA : PARTES_CAVERNA;
    StatuaStructor* s;
               s32  lucens;

    harena_turba_picturam_dimittere(p, pictrix);
    p->piscina = piscina_generare_dynamicum("harena_turba_pictura",
        M * M);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    p->t  = turba;
    s     = statua_structor_creare(p->piscina);
    si (!s)
    {
        redde FALSUM;
    }
    lucens = harena_formam_scalae(s, altum / VI % HARENA_PALLIA);
    redde harena_formam_finire(p->piscina, s, &p->scala, lucens)
        && _campum_struere(p, thema) && _lucentia_struere(p);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_athletas_spargere (
    HarenaPictura* pictura,
   constans Pugna* pugna,
    HarenaFrustum  genus,
              i32  numerus,
              f32  vis)
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (a->actus != PUGNA_IACET)
        {
            harena_picturam_spargere(pictura, genus, a->x, a->y + 0.8f,
                a->z, numerus, vis, 0.26f, 0.7f);
        }
    }
}

vacuum
harena_turba_picturam_gradui (
    HarenaTurbaPictura* p,
         HarenaPictura* pictura,
        constans Pugna* pugna)
{
    constans HarenaTurba* t = p->t;
                     i32  k;

    si (!t)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < UNDARUM; k++)
    {
        p->surgentes[k].gradus -= p->surgentes[k].gradus ? I : ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < t->displosorum; k++)
    {
        constans HarenaFragor* f      = &t->displosi[k];
                         Unda* u      = &p->surgentes[p->proxima];
                          b32  magna  = f->radius > 2.5f;

        p->proxima  = (p->proxima + I) % UNDARUM;
        u->x        = f->x;
        u->z        = f->z;
        u->magna    = magna ? I : ZEPHYRUM;
        u->gradus   = UNDAE_GRADUS;
        /* multae simul displodunt: paucae particulae cuique */
        harena_picturam_spargere(pictura, magna ? HARENA_FRUSTUM_STELLAE
            : HARENA_FRUSTUM_FLAMMAE, f->x, 0.4f, f->z, magna ? XX : VI,
            magna ? 11.0f : 5.0f, 0.26f, 0.45f);
        harena_picturam_quatere(pictura, magna ? 0.1f : 0.04f);
    }
    si (t->electum)
    {
        _athletas_spargere(pictura, pugna, HARENA_FRUSTUM_STELLAE, XX,
            7.0f);
    }
    si (t->aucta.gradus[TURBA_AUCTUS_PEDES] && !t->eligit)
    {
        per (k = ZEPHYRUM; k < pugna->athletarum; k++)
        {
            constans PugnaAthleta* a = &pugna->athletae[k];

            si (   a->in_solo && a->vx * a->vx + a->vz * a->vz > 4.0f
                && pugna->passus % (VIII - t->aucta.gradus[
                    TURBA_AUCTUS_PEDES]) == ZEPHYRUM)
            {
                harena_picturam_spargere(pictura,
                    HARENA_FRUSTUM_FULGORIS, a->x, a->y + 0.15f, a->z,
                    I, 0.6f, 0.2f, 0.4f);
            }
        }
    }
    si (t->gigas_venit)
    {
        harena_picturam_quatere(pictura, 0.4f);
    }
    si (t->gigas_victus)
    {
        harena_picturam_spargere(pictura, HARENA_FRUSTUM_STELLAE,
            t->scala_x, 1.0f, t->scala_z, XL, 11.0f, 0.26f, 1.0f);
        harena_picturam_quatere(pictura, 0.3f);
    }
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior vacuum
_campum_locare (
    HarenaTurbaPictura* p,
         StatuaLocatae* index)
{
    constans HarenaTurba* t      = p->t;
                     f32  extra  = HARENA_TURBAE_LATUS + 0.5f;
                     i32  k;
                     i32  j;

    per (k = ZEPHYRUM; k < TEGULAE; k++)
    {
        per (j = ZEPHYRUM; j < TEGULAE; j++)
        {
            harena_formam_locare(index, &p->solum[(k * II + j)
                % TEGULAE_VARIAE], ((f32)k + 0.5f) * TEGULA
                - HARENA_TURBAE_LATUS, 0.0f, ((f32)j + 0.5f) * TEGULA
                - HARENA_TURBAE_LATUS, (f32)((k + j) % IV) * PI * 0.5f);
        }
    }
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 x = ((f32)k + 0.5f) * MURI_LATUS - HARENA_TURBAE_LATUS;

        harena_formam_locare(index, &p->muri[k % MURI_VARII], x, 0.0f,
            -extra, 0.0f);
        harena_formam_locare(index, &p->muri[(k + I) % MURI_VARII], x,
            0.0f, extra, PI);
        harena_formam_locare(index, &p->muri[(k + II) % MURI_VARII],
            -extra, 0.0f, x, PI * 0.5f);
        harena_formam_locare(index, &p->muri[k % MURI_VARII], extra,
            0.0f, x, -PI * 0.5f);
    }
    per (k = ZEPHYRUM; k < t->rupium; k++)
    {
        harena_formam_locare(index, &p->rupes[t->rupes[k].varietas
            % RUPES_VARIAE], t->rupes[k].x, 0.0f, t->rupes[k].z, 0.0f);
    }
    per (k = ZEPHYRUM; k < HARENA_TURBAE_ORNATUS; k++)
    {
        harena_formam_locare(index, &p->ornatus[t->ornatus[k].varietas
            % ORNATUS_VARII], t->ornatus[k].x, 0.0f, t->ornatus[k].z,
            (f32)(t->ornatus[k].varietas % VII));
    }
}

interior vacuum
_lumina_locare (
    HarenaTurbaPictura* p,
         StatuaLocatae* index,
                   f32  mundi,
                   f32  pars)
{
    constans HarenaTurba* t = p->t;
                     i32  k;

    per (k = ZEPHYRUM; k < t->luminum; k++)
    {
        constans HarenaLumenTurbae* l = &t->lumina[k];

        harena_formam_locare(index, &p->lumina[l->valor < V
            ? ZEPHYRUM : l->valor < XX ? I : II], l->prior_x + (l->x
            - l->prior_x) * pars, l->trahitur > 0.0f ? 0.4f : 0.18f,
            l->prior_z + (l->z - l->prior_z) * pars, mundi * 2.5f
            + (f32)(k % VII));
    }
}

vacuum
harena_turba_locare (
    HarenaTurbaPictura* p,
         StatuaLocatae* index,
        constans Pugna* pugna,
                   f32  mundi,
                   f32  pars)
{
    constans HarenaTurba* t = p->t;
                     i32  magnes;
                     i32  k;

    si (!t)
    {
        redde;
    }
    _campum_locare(p, index);
    _lumina_locare(p, index, mundi, pars);
    per (k = ZEPHYRUM; k < UNDARUM; k++)
    {
        constans Unda* u = &p->surgentes[k];

        si (u->gradus)
        {
            harena_formam_locare(index, &p->undae[u->magna][
                (UNDAE_GRADUS - u->gradus) * UNDAE_FORMAE
                / UNDAE_GRADUS], u->x, 0.0f, u->z, 0.0f);
        }
    }
    magnes = t->aucta.gradus[TURBA_AUCTUS_MAGNES];
    per (k = ZEPHYRUM; pugna && magnes && k < pugna->athletarum; k++)
    {
        harena_formam_locare(index, &p->magnes[magnes < MAGNETIS_FORMAE
            ? magnes : MAGNETIS_FORMAE - I], pugna->athletae[k].x, 0.0f,
            pugna->athletae[k].z, mundi * 0.4f);
    }
    si (t->phasis == HARENA_TURBA_SCALA)
    {
        harena_formam_locare(index, &p->scala, t->scala_x, 0.0f,
            t->scala_z, 0.0f);
        harena_formam_locare(index, &p->signum, t->scala_x, 0.0f,
            t->scala_z, mundi * 0.5f);
    }
}

vacuum
harena_turba_sonare (
    constans HarenaTurba* turba,
             HarenaSonus* sonus)
{
    si (turba->captae > ZEPHYRUM)
    {
        /* nota cum linea ascendit */
        harena_sonum_scalae(sonus, turba->lucis * VIII / turba->opus);
    }
    si (turba->impleta || turba->gigas_victus)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EMPTIO);
    }
    si (turba->electum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_GERMINAT);
    }
    si (turba->displosorum > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_ACCENDITUR);
    }
    si (turba->gigas.adest)
    {
        harena_sonum_gigantis(sonus, &turba->gigas);
    }
}
