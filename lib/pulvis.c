/* pulvis.c - pulvis sub pedibus; caput include/pulvis.h
 */

#include "pulvis.h"
#include "statua_structor.h"

#include <math.h>
#include <string.h>

/* ventus scaenae (flexio herbae) in celeritatem particularum */
#define VENTUS_PULVERIS  12.0f

/* via inter nubes undae terrae */
#define PASSUS_UNDAE     0.9f

/* colores generum (sRGB): terra, harena, saxum, nix, aqua. Herba
 * genus non habet: color soli herbosi viridis est, pulvis non */
hic_manens constans f32 PULVERIS_COLORES[PULVIS_GENERA][III] = {
    { 196.0f, 176.0f, 146.0f },
    { 226.0f, 212.0f, 176.0f },
    { 190.0f, 188.0f, 182.0f },
    { 240.0f, 244.0f, 250.0f },
    { 206.0f, 228.0f, 240.0f }
};

/* receptum pulveris: @vis I gressus ambulantis; maior plus et
 * latius */
interior ParticulaeRecepta
_receptum (
    s32 genus,
    f32 vis)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = genus;
    r.dispersio          = 0.9f;
    r.radius             = 0.18f;
    r.mensurae_varietas  = 0.35f;
    r.gyrus              = 120.0f;
    r.summum             = 0.3f;
    r.mensura_fine       = 0.0f;
    si (genus == PULVIS_AQUA)
    {
        /* guttae: sursum iactae cadunt */
        r.vita_minima       = 0.35f;
        r.vita_maxima       = 0.6f;
        r.celeritas_minima  = 1.6f * vis;
        r.celeritas_maxima  = 3.2f * vis;
        r.dispersio         = 0.6f;
        r.gravitas          = 11.0f;
        r.resistentia       = 0.4f;
        r.mensura_initio    = 0.07f;
        r.mensura_summa     = 0.11f;
    }
    alioquin si (genus == PULVIS_NIX)
    {
        /* nix: iacta recidit */
        r.vita_minima       = 0.4f;
        r.vita_maxima       = 0.75f;
        r.celeritas_minima  = 0.9f * vis;
        r.celeritas_maxima  = 2.0f * vis;
        r.gravitas          = 5.0f;
        r.resistentia       = 1.2f;
        r.venti_pondus      = 0.6f;
        r.mensura_initio    = 0.08f;
        r.mensura_summa     = 0.15f + 0.04f * vis;
    }
    alioquin
    {
        /* pulvis: lente surgit et vento fertur */
        r.vita_minima       = 0.5f;
        r.vita_maxima       = 1.0f;
        r.celeritas_minima  = 0.3f * vis;
        r.celeritas_maxima  = 0.9f * vis;
        r.gravitas          = -0.25f;
        r.resistentia       = 2.6f;
        r.venti_pondus      = 1.2f;
        r.mensura_initio    = 0.08f;
        r.mensura_summa     = 0.24f + 0.10f * vis;
    }
    redde r;
}

b32
pulvis_initiare (
     Pulvis* p,
    Piscina* piscina)
{
    i32 k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    si (!piscina)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PULVIS_GENERA; k++)
    {
        StatuaStructor* structor = statua_structor_creare(
            piscina);
                   s32  materia;
                Statua* statua;

        si (!structor)
        {
            redde FALSUM;
        }
        materia = statua_structor_materia(structor,
            PULVERIS_COLORES[k][ZEPHYRUM], PULVERIS_COLORES[k][I],
            PULVERIS_COLORES[k][II], FALSUM);
        (vacuum)statua_structor_materia_nivalis(structor, materia,
            FALSUM);
        /* gleba diametri I: mensura particulae diameter est */
        statua_structor_gleba(structor, materia,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(0.5f, 0.42f, 0.5f), 0.25f,
            (i32)(XI + k));
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde FALSUM;
        }
        p->matrices[k] = (StereometriaMatrix*)
            piscina_conari_allocare(piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
        si (!p->matrices[k])
        {
            redde FALSUM;
        }
        statua_positura(statua, -I, 0.0f, p->matrices[k]);
        p->statuae[k] = statua;
    }
    p->particulae = particulae_creare(piscina, PULVIS_MAXIMUS,
        (i64)MCMXCIX);
    redde p->particulae != NIHIL;
}

s32
pulvis_genus_proximum (
    constans f32* rgb)
{
    f32 optima  = 1e18f;
    s32 genus   = PULVIS_TERRA;
    s32 k;

    per (k = ZEPHYRUM; k < PULVIS_NIX; k++)
    {
        f32 d_r  = rgb[ZEPHYRUM] - PULVERIS_COLORES[k][ZEPHYRUM];
        f32 d_g  = rgb[I] - PULVERIS_COLORES[k][I];
        f32 d_b  = rgb[II] - PULVERIS_COLORES[k][II];
        f32 d    = d_r * d_r + d_g * d_g + d_b * d_b;

        si (d < optima)
        {
            optima  = d;
            genus   = k;
        }
    }
    redde genus;
}

b32
pulvis_curare (
                   Pulvis* p,
    constans PulvisCorpus* corpus,
                      s32  genus,
                      f32  aquae_altitudo,
                      f32  ventus,
                      s64  ms)
{
    constans PulvisCorpus* q = corpus;
                      f32  flatus[II];
                      f32  d_x;
                      f32  d_z;
                      f32  via;
                      b32  in_solo;

    si (!p->particulae)
    {
        redde FALSUM;
    }
    si (!q)
    {
        p->valet = FALSUM;
        particulae_gradi(p->particulae, (f32)ms / 1000.0f, NIHIL,
            NIHIL, NIHIL);
        redde particulae_numerus(p->particulae) > ZEPHYRUM;
    }
    d_x      = q->x - p->x;
    d_z      = q->z - p->z;
    via      = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    in_solo  = q->in_solo;
    /* saltus loci (tormentum, persona mutata): nihil emittitur */
    si (p->valet && via < 4.0f)
    {
        f32 pes   = genus == PULVIS_AQUA
                && q->motus != PULVIS_MOTUS_UNDA ? aquae_altitudo
            : q->y + 0.06f;
        f32 impetus[III];

        impetus[ZEPHYRUM]  = 0.0f;
        impetus[I]         = 0.0f;
        impetus[II]        = 0.0f;
        si (ms > ZEPHYRUM)
        {
            /* pars motus retro: pulvis post pedes manet */
            impetus[ZEPHYRUM]  = -0.12f * d_x * 1000.0f / (f32)ms;
            impetus[II]        = -0.12f * d_z * 1000.0f / (f32)ms;
        }
        si (in_solo && p->in_aere)
        {
            /* descensus: anulus, eo maior quo altior casus */
                          f32 vis = 1.2f + 0.08f * -p->celeritas_y;
            ParticulaeRecepta r;

            si (vis > 2.4f)
            {
                vis = 2.4f;
            }
            r                   = _receptum(genus, vis);
            r.radius            = 0.45f;
            r.dispersio         = 2.2f;
            r.mensura_summa     *= 0.65f;
            r.celeritas_minima  *= 1.6f;
            r.celeritas_maxima  *= 1.6f;
            (vacuum)particulae_emittere(p->particulae, &r, q->x, pes,
                q->z, (i32)(VI + (s32)(vis * 5.0f)), NIHIL);
            p->via = 0.0f;
        }
        alioquin si (   q->motus == PULVIS_MOTUS_ICIT
                     && p->motus != PULVIS_MOTUS_ICIT
                     && !q->in_aere)
        {
            ParticulaeRecepta r = _receptum(genus, 1.8f);

            (vacuum)particulae_emittere(p->particulae, &r, q->x, pes,
                q->z, X, impetus);
        }
        alioquin si (   in_solo
                     && (   q->motus == PULVIS_MOTUS_AMBULAT
                         || q->motus == PULVIS_MOTUS_CURRIT))
        {
            b32 currit = q->motus == PULVIS_MOTUS_CURRIT;
            f32 passus = currit ? 1.25f : 0.95f;

            p->via += via;
            dum (p->via >= passus)
            {
                ParticulaeRecepta r = _receptum(genus,
                    currit ? 1.5f : 1.0f);

                (vacuum)particulae_emittere(p->particulae, &r, q->x,
                    pes, q->z, currit ? IV : II, impetus);
                p->via -= passus;
            }
        }
        alioquin si (in_solo && q->motus == PULVIS_MOTUS_UNDA)
        {
            p->via += via;
            si (p->via > 4.0f * PASSUS_UNDAE)
            {
                p->via = 4.0f * PASSUS_UNDAE;
            }
            dum (p->via >= PASSUS_UNDAE)
            {
                ParticulaeRecepta r = _receptum(genus, 2.2f);

                r.radius = 0.8f;
                (vacuum)particulae_emittere(p->particulae, &r, q->x,
                    pes, q->z, V, impetus);
                p->via -= PASSUS_UNDAE;
            }
        }
        alioquin si (   genus       == PULVIS_AQUA
                     && q->motus    == PULVIS_MOTUS_NATAT
                     && !p->in_aere == !q->in_aere)
        {
            /* natans: guttae rarae */
            p->via += via;
            dum (p->via >= 1.6f)
            {
                ParticulaeRecepta r = _receptum(genus, 0.7f);

                (vacuum)particulae_emittere(p->particulae, &r, q->x,
                    pes, q->z, II, impetus);
                p->via -= 1.6f;
            }
        }
    }
    p->x        = q->x;
    p->z        = q->z;
    p->in_aere  = q->in_aere;
    p->motus    = q->motus;
    si (q->in_aere)
    {
        p->celeritas_y = q->celeritas_y;
    }
    p->valet = VERUM;
    /* ventus scaenae flexio herbae est (0.15 aura): hic celeritas */
    flatus[ZEPHYRUM]  = 0.8f * ventus * VENTUS_PULVERIS;
    flatus[I]         = 0.6f * ventus * VENTUS_PULVERIS;
    particulae_gradi(p->particulae, (f32)ms / 1000.0f, flatus, NIHIL,
        NIHIL);
    redde particulae_numerus(p->particulae) > ZEPHYRUM;
}

i32
pulvis_locare (
          Pulvis* p,
    StatuaLocata* locatae,
             i32  capacitas)
{
    i32 numerus;
    i32 n        = ZEPHYRUM;
    i32 k;

    si (!p->particulae)
    {
        redde ZEPHYRUM;
    }
    numerus = particulae_numerus(p->particulae);
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
                ParticulaVisa v;
        StereometriaQuaternio rotatio;
                          f32 dimidium;

        si (   !particulae_legere(p->particulae, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= PULVIS_GENERA
            || !p->statuae[v.genus]
            || v.mensura <= 0.004f)
        {
            perge;
        }
        dimidium             = v.angulus * STEREOMETRIA_PI / 360.0f;
        rotatio.x            = 0.0f;
        rotatio.y            = (f32)sin((f64)dimidium);
        rotatio.z            = 0.0f;
        rotatio.w            = (f32)cos((f64)dimidium);
        locatae[n].statua    = p->statuae[v.genus];
        locatae[n].matrices  = p->matrices[v.genus];
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_ex_trs(
            stereometria_vector(v.x, v.y, v.z), rotatio,
            stereometria_vector(v.mensura, v.mensura, v.mensura));
        n++;
    }
    p->picta = n;
    si (n > p->maxima)
    {
        p->maxima = n;
    }
    redde n;
}
