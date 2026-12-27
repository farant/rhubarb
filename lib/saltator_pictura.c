/* saltator_pictura.c - vide saltator_pictura.h */

#include "saltator_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI                 3.14159265f
#define PERSONAE_ALTITUDO  1.75f
#define OCULI_INCLINATIO   9.0f
/* longius uno gradu: resurrectio, non motus - non interpolatur */
#define SALTUS_VISUS       2.0f
#define COLLES             XXVIII

nomen enumeratio {
    CYCLUS_QUIES = ZEPHYRUM,
    CYCLUS_CURSUS,
    CYCLUS_SALTUS,
    CYCLUS_LAPSUS,
    CYCLI
} PersonaeCyclus;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

structura SaltatorPictura {
                    Piscina* piscina;
    constans SaltatorCampus* campus;
                      Forma  res[SALTATOR_RES_MAXIMAE];
                      Forma  statio_tacta;
                      Forma  colles;
                      Forma  persona;
              StatuaSphaera* sphaerae;      /* personae */
                        f32  scala;
                        f32  pes;           /* imum personae, ante
                                             * scalam */
                        s32 cycli[CYCLI];
                        f32 gyrus;
             PersonaeCyclus cyclus;
                        i32 cycli_gradus;  /* cum cyclus coepit */
                        i32 gradus;        /* ultimo picti */
};

hic_manens constans f32 COLORES[SALTATOR_COLORES][III] = {
    { 104.0f, 164.0f, 72.0f }, { 150.0f, 148.0f, 152.0f },
    { 176.0f, 122.0f, 70.0f }, { 250.0f, 200.0f, 50.0f },
    { 206.0f, 58.0f, 48.0f }, { 66.0f, 120.0f, 200.0f }
};

interior s32
_materia (
    StatuaStructor* s,
     SaltatorColor  color)
{
    redde statua_structor_materia(s, COLORES[color][ZEPHYRUM],
        COLORES[color][I], COLORES[color][II], FALSUM);
}

/* capsa: pes in y, media in x et z */
interior vacuum
_capsam_struere (
    StatuaStructor* s,
               s32  materia,
               f32  y,
               f32  latitudo,
               f32  altitudo,
               f32  profunditas)
{
    hic_manens constans i8 facies[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 },
        { 0, 2, 6, 4 }, { 1, 3, 7, 5 }
    };
    StereometriaVector anguli[VIII];
    StereometriaVector medium = stereometria_vector(0.0f,
        y + altitudo * 0.5f, 0.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        anguli[k] = stereometria_vector(
            (k & I ? 0.5f : -0.5f) * latitudo,
            y + (k & II ? altitudo : 0.0f),
            (k & IV ? 0.5f : -0.5f) * profunditas);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        constans i8* f = facies[k];

        statua_structor_triangulum(s, materia, anguli[f[ZEPHYRUM]],
            anguli[f[I]], anguli[f[II]], medium, NIHIL);
        statua_structor_triangulum(s, materia, anguli[f[ZEPHYRUM]],
            anguli[f[II]], anguli[f[III]], medium, NIHIL);
    }
}

/* pyramis basis quadratae */
interior vacuum
_spinam_struere (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  z,
               f32  latus,
               f32  altitudo)
{
    StereometriaVector apex   = stereometria_vector(x, altitudo, z);
    StereometriaVector medium = stereometria_vector(x,
        altitudo * 0.3f, z);
                   f32 d      = latus * 0.5f;
    StereometriaVector basis[IV];
                   i32 k;

    basis[ZEPHYRUM]  = stereometria_vector(x - d, 0.0f, z - d);
    basis[I]         = stereometria_vector(x + d, 0.0f, z - d);
    basis[II]        = stereometria_vector(x + d, 0.0f, z + d);
    basis[III]       = stereometria_vector(x - d, 0.0f, z + d);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_triangulum(s, materia, basis[k],
            basis[(k + I) % IV], apex, medium, NIHIL);
    }
}

/* pertica cum vexillo */
interior vacuum
_vexillum_struere (
    StatuaStructor* s,
     SaltatorColor  color,
               f32  altitudo,
               f32  vexilli)
{
                   s32 lignum = _materia(s, SALTATOR_LIGNUM);
                   s32 pannus = statua_structor_materia(s,
                       COLORES[color][ZEPHYRUM], COLORES[color][I],
                       COLORES[color][II], VERUM);
    StereometriaVector a = stereometria_vector(0.05f, altitudo, 0.0f);
    StereometriaVector b = stereometria_vector(0.05f,
        altitudo - vexilli, 0.0f);
    StereometriaVector c = stereometria_vector(vexilli * 1.4f,
        altitudo - vexilli * 0.5f, 0.0f);

    _capsam_struere(s, lignum, 0.0f, 0.12f, altitudo, 0.12f);
    statua_structor_triangulum(s, pannus, a, b, c,
        stereometria_vector(0.3f, altitudo - vexilli * 0.5f, -1.0f),
        NIHIL);
}

interior b32
_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    constans Statua* statua = statua_structor_finire(s);

    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua = statua;
    forma->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior vacuum
_solidum_struere (
          StatuaStructor* s,
    constans SaltatorRes* res)
{
    f32 cutis = 0.35f;

    si (res->color != SALTATOR_HERBA || res->altitudo <= cutis * 2.0f)
    {
        _capsam_struere(s, _materia(s, res->color), 0.0f, res->latitudo,
            res->altitudo, res->profunditas);
        redde;
    }
    /* humus, et cespes paulo latior desuper */
    _capsam_struere(s, statua_structor_materia(s, 134.0f, 96.0f, 66.0f,
        FALSUM), 0.0f, res->latitudo - 0.1f, res->altitudo - cutis,
        res->profunditas - 0.2f);
    _capsam_struere(s, _materia(s, SALTATOR_HERBA),
        res->altitudo - cutis, res->latitudo, cutis, res->profunditas);
}

interior vacuum
_periculum_struere (
          StatuaStructor* s,
    constans SaltatorRes* res)
{
    s32 materia = _materia(s, res->color);
    i32 numerus = (i32)(res->latitudo / 0.5f + 0.5f);
    i32 k;

    numerus = numerus < I ? I : numerus;
    per (k = ZEPHYRUM; k < numerus * III; k++)
    {
        f32 latus = res->latitudo / (f32)numerus;

        _spinam_struere(s, materia, ((f32)(k / III) + 0.5f) * latus
            - res->latitudo * 0.5f, ((f32)(k % III) - 1.0f) * latus,
            latus, res->altitudo * 1.1f);
    }
}

interior b32
_rem_struere (
                 Piscina* piscina,
    constans SaltatorRes* res,
                   Forma* forma)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  materia;

    commutatio (res->genus)
    {
        casus SALTATOR_NUMMUS:
            materia = _materia(s, res->color);
            (vacuum)statua_structor_materiam_polire(s, materia, 0.7f,
                0.6f);
            statua_structor_gleba(s, materia, stereometria_vector(0.0f,
                res->altitudo * 0.5f, 0.0f), stereometria_vector(
                res->latitudo * 0.5f, res->altitudo * 0.5f, 0.1f),
                0.0f, I);
            frange;
        casus SALTATOR_META:
            _vexillum_struere(s, res->color, res->altitudo, 1.2f);
            frange;
        casus SALTATOR_STATIO:
            _vexillum_struere(s, res->color, res->altitudo, 0.6f);
            frange;
        casus SALTATOR_PERICULUM:
            _periculum_struere(s, res);
            frange;
        ordinarius:
            _solidum_struere(s, res);
            frange;
    }
    redde _formam_finire(piscina, s, forma);
}

/* colles longinqui post campum: ornamentum solum */
interior b32
_colles_struere (
                    Piscina* piscina,
    constans SaltatorCampus* campus,
                      Forma* forma)
{
    StatuaStructor* s       = statua_structor_creare(piscina);
               s32  proximi = statua_structor_materia(s, 112.0f, 158.0f,
                   104.0f, FALSUM);
               s32 remoti  = statua_structor_materia(s, 128.0f, 164.0f,
                   150.0f, FALSUM);
              Sors sors;
               i32 k;

    sors_seminare(&sors, XVII, ZEPHYRUM);
    per (k = ZEPHYRUM; k < COLLES; k++)
    {
        b32 remotus = k % II == ZEPHYRUM;
        f32 spatium = campus->dexter - campus->sinister + 80.0f;
        f32 x       = campus->sinister - 40.0f + spatium
            * ((f32)k + sors_f32(&sors)) / (f32)COLLES;
        f32 radius  = (remotus ? 16.0f : 9.0f)
            + sors_f32(&sors) * 7.0f;

        statua_structor_gleba(s, remotus ? remoti : proximi,
            stereometria_vector(x, -8.0f, remotus ? -52.0f : -30.0f),
            stereometria_vector(radius, radius * (remotus ? 0.9f
            : 0.6f), 8.0f), 0.12f, k + I);
    }
    redde _formam_finire(piscina, s, forma);
}

/* persona sine plagula: corpus, oculi, aures; faciem ad +z vertit */
interior Statua*
_personam_struere (
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  corpus = statua_structor_materia(s, 236.0f, 226.0f,
                   210.0f, FALSUM);
               s32 vestis = _materia(s, SALTATOR_CAERULEUS);
               s32 oculi  = statua_structor_materia(s, 30.0f, 30.0f,
                   40.0f, FALSUM);
               i32 k;

    statua_structor_gleba(s, vestis, stereometria_vector(0.0f, 0.5f,
        0.0f), stereometria_vector(0.38f, 0.5f, 0.32f), 0.0f, I);
    statua_structor_gleba(s, corpus, stereometria_vector(0.0f, 1.15f,
        0.0f), stereometria_vector(0.36f, 0.36f, 0.34f), 0.0f, II);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 latus = k == ZEPHYRUM ? -1.0f : 1.0f;

        statua_structor_gleba(s, corpus, stereometria_vector(
            latus * 0.17f, 1.6f, 0.0f), stereometria_vector(0.08f,
            0.3f, 0.07f), 0.0f, III);
        statua_structor_gleba(s, oculi, stereometria_vector(
            latus * 0.14f, 1.2f, 0.3f), stereometria_vector(0.05f,
            0.08f, 0.05f), 0.0f, IV);
    }
    redde statua_structor_finire(s);
}

interior s32
_cyclum_invenire (
       constans Statua* statua,
    constans character* fragmentum)
{
    i32 longitudo = (i32)strlen(fragmentum);
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < statua->cyclorum; k++)
    {
        chorda t = statua->cycli[k].titulus;

        per (j = ZEPHYRUM; j + longitudo <= t.mensura; j++)
        {
            si (memcmp(t.datum + j, fragmentum, longitudo) == ZEPHYRUM)
            {
                redde (s32)k;
            }
        }
    }
    redde -I;
}

interior StereometriaVector
_verticem (
    constans Statua* statua,
                i32  index)
{
    constans f32* p = &statua->positiones[statua->indices[index] * III];

    redde stereometria_vector(p[ZEPHYRUM], p[I], p[II]);
}

/* extensio verticalis in quiete: reticuli omnes per nodos suos */
interior vacuum
_personam_metiri (
    SaltatorPictura* p)
{
        constans Statua* statua   = p->persona.statua;
     StereometriaVector  q;
                    f32  minimum = 1.0e9f;
                    f32  maximum = -1.0e9f;
                    i32  n;
                    i32  k;
                    i32  i;

    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        constans StatuaRete* rete;

        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &statua->retia[statua->nodi[n].rete];
        per (k = rete->pars_prima; k < rete->pars_prima + rete->partium;
            k++)
        {
            constans StatuaPars* pars = &statua->partes[k];

            per (i = ZEPHYRUM; i < pars->indicum; i++)
            {
                q = stereometria_punctum_transformare(
                    p->persona.matrices[n], _verticem(statua,
                    pars->index_primus + i), NIHIL);
                minimum = q.y < minimum ? q.y : minimum;
                maximum = q.y > maximum ? q.y : maximum;
            }
        }
    }
    p->pes    = maximum > minimum ? minimum : 0.0f;
    p->scala  = maximum > minimum
        ? PERSONAE_ALTITUDO / (maximum - minimum) : 1.0f;
}

SaltatorPictura*
saltator_pictura_creare (
                    Piscina* piscina,
    constans SaltatorCampus* campus,
            constans Statua* persona)
{
    SaltatorPictura* p;
        SaltatorRes  statio;
                i32  k;

    p = (SaltatorPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(*p), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    p->campus   = campus;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (   campus->res[k].genus != SALTATOR_INITIUM
            && !_rem_struere(piscina, &campus->res[k], &p->res[k]))
        {
            redde NIHIL;
        }
    }
    memset(&statio, ZEPHYRUM, magnitudo(statio));
    statio.genus     = SALTATOR_STATIO;
    statio.color     = SALTATOR_AURUM;
    statio.altitudo  = 2.0f;
    p->persona.statua      = persona ? persona
        : _personam_struere(piscina);
    si (   !p->persona.statua
        || !_rem_struere(piscina, &statio, &p->statio_tacta)
        || !_colles_struere(piscina, campus, &p->colles))
    {
        redde NIHIL;
    }
    p->persona.matrices = (StereometriaMatrix*)
        piscina_allocare_ordinatum(piscina, p->persona.statua->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    si (!p->persona.matrices)
    {
        redde NIHIL;
    }
    statua_positura(p->persona.statua, -I, 0.0f, p->persona.matrices);
    p->sphaerae = NIHIL;     /* cycli partes movent: sphaerae quietis
                              * fallerent */
    _personam_metiri(p);
    p->cycli[CYCLUS_QUIES]   = _cyclum_invenire(p->persona.statua,
        "idle");
    p->cycli[CYCLUS_CURSUS]  = _cyclum_invenire(p->persona.statua,
        "run");
    p->cycli[CYCLUS_SALTUS]  = _cyclum_invenire(p->persona.statua,
        "jump_takeoff");
    p->cycli[CYCLUS_LAPSUS]  = _cyclum_invenire(p->persona.statua,
        "fall");
    p->gyrus = PI * 0.5f;
    redde p;
}

interior b32
_forma_eadem (
    constans SaltatorRes* a,
    constans SaltatorRes* b)
{
    redde  a->genus == b->genus && a->color == b->color
        && a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && a->profunditas == b->profunditas;
}

b32
saltator_pictura_campum_mutare (
            SaltatorPictura* p,
              StatuaPictrix* sp,
    constans SaltatorCampus* campus)
{
    constans SaltatorCampus* prior = p->campus;
                      Forma  novae[SALTATOR_RES_MAXIMAE];
                        b32  servatae[SALTATOR_RES_MAXIMAE];
                        i32  k;
                        i32  j;

    memset(novae, ZEPHYRUM, magnitudo(novae));
    memset(servatae, ZEPHYRUM, magnitudo(servatae));
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        constans SaltatorRes* res = &campus->res[k];

        si (res->genus == SALTATOR_INITIUM)
        {
            perge;
        }
        j = saltator_campus_quaerere(prior, res->id);
        si (j < prior->numerus && _forma_eadem(res, &prior->res[j]))
        {
            novae[k]     = p->res[j];
            servatae[j]  = VERUM;
        }
        alioquin si (!_rem_struere(p->piscina, res, &novae[k]))
        {
            redde FALSUM;
        }
    }
    per (j = ZEPHYRUM; j < prior->numerus; j++)
    {
        si (p->res[j].statua && !servatae[j])
        {
            statua_pictrix_dimittere(sp, p->res[j].statua);
        }
    }
    memcpy(p->res, novae, magnitudo(novae));
    p->campus = campus;
    redde VERUM;
}

vacuum
saltator_visus_capere (
    constans SaltatorLudus* ludus,
             SaltatorVisus* visus)
{
    i32 k;

    visus->lusor_x    = saltator_lusor_x(&ludus->lusor);
    visus->lusor_pes  = saltator_lusor_pes(&ludus->lusor);
    visus->oculus_x   = ludus->oculus.x;
    visus->oculus_y   = ludus->oculus.y;
    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        saltator_ludus_rei_locus(ludus, k, &visus->res_x[k],
            &visus->res_pes[k]);
    }
}

interior f32
_inter (
    f32 prior,
    f32 nunc,
    f32 pars)
{
    f32 d = nunc - prior;

    redde d > SALTUS_VISUS || d < -SALTUS_VISUS ? nunc
        : prior + d * pars;
}

interior vacuum
_formam_locare (
         StatuaLocatae* index,
        constans Forma* forma,
    StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_personam_locare (
           SaltatorPictura* p,
             StatuaLocatae* index,
    constans SaltatorLudus* ludus,
                       f32  x,
                       f32  pes,
                       f32  tempus)
{
    constans SaltatorLusor* l      = &ludus->lusor;
            PersonaeCyclus  cyclus = l->in_solo
                ? (l->vx > 0.5f || l->vx < -0.5f ? CYCLUS_CURSUS
                    : CYCLUS_QUIES)
                : l->vy > 0.0f ? CYCLUS_SALTUS : CYCLUS_LAPSUS;
                       f32 petitus = l->facies * PI * 0.5f;
        StereometriaMatrix m;
                       s32 c;
                       i32 k;

    si (ludus->gradus < p->gradus)     /* ludus iterum coepit */
    {
        p->gradus        = ludus->gradus;
        p->cycli_gradus  = ludus->gradus;
    }
    si (cyclus != p->cyclus)
    {
        p->cyclus        = cyclus;
        p->cycli_gradus  = ludus->gradus;
    }
    per (k = p->gradus; k < ludus->gradus && k < p->gradus + XXX; k++)
    {
        p->gyrus += (petitus - p->gyrus) * 0.3f;
    }
    p->gradus  = ludus->gradus;
    tempus     -= (f32)p->cycli_gradus * SALTATOR_DT;
    tempus     = tempus > 0.0f ? tempus : 0.0f;
    c          = p->cycli[cyclus];
    /* saltus semel agitur et in fine manet */
    si (   c >= ZEPHYRUM && cyclus == CYCLUS_SALTUS
        && tempus > p->persona.statua->cycli[c].duratio * 0.98f)
    {
        tempus = p->persona.statua->cycli[c].duratio * 0.98f;
    }
    statua_positura(p->persona.statua, c, tempus, p->persona.matrices);
    m = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(x, pes, 0.0f)),
        stereometria_rotatio_y(p->gyrus));
    m = stereometria_multiplicare(m, stereometria_ex_trs(
        stereometria_vector(0.0f, -p->pes * p->scala, 0.0f),
        stereometria_quaternio_identitas(),
        stereometria_vector(p->scala, p->scala, p->scala)));
    _formam_locare(index, &p->persona, m);
}

interior StatuaPictrixLux
_lux (vacuum)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    lux.umbrarum_distantia  = 34.0f;
    lux.nubes               = 0.35f;
    redde lux;
}

b32
saltator_pictura_pingere (
           SaltatorPictura* p,
             StatuaLocatae* index,
             StatuaPictrix* sp,
    constans SaltatorLudus* ludus,
    constans SaltatorVisus* prior,
                       f32  pars,
                       i32  latitudo,
                       i32  altitudo,
       StatuaPictrixNumeri* numeri)
{
        StatuaOculus oculus;
       SaltatorVisus nunc;
    StatuaPictrixLux lux    = _lux();
                 f32 tempus  = ((f32)ludus->gradus - 1.0f + pars)
                     * SALTATOR_DT;
                f32 declivitas = OCULI_INCLINATIO * PI / 180.0f;
                i32 k;

    saltator_visus_capere(ludus, &nunc);
    statua_locatae_vacare(index);
    _formam_locare(index, &p->colles, stereometria_identitas());
    per (k = ZEPHYRUM; k < p->campus->numerus; k++)
    {
         constans Forma* forma = &p->res[k];
     StereometriaMatrix  m;

        si (!forma->statua || ludus->captae[k])
        {
            perge;
        }
        si (ludus->statio == k)
        {
            forma = &p->statio_tacta;
        }
        m = stereometria_translatio(stereometria_vector(
            _inter(prior->res_x[k], nunc.res_x[k], pars),
            _inter(prior->res_pes[k], nunc.res_pes[k], pars), 0.0f));
        si (p->campus->res[k].genus == SALTATOR_NUMMUS)
        {
            m = stereometria_multiplicare(m, stereometria_rotatio_y(
                tempus * 3.0f + (f32)k));
        }
        _formam_locare(index, forma, m);
    }
    _personam_locare(p, index, ludus,
        _inter(prior->lusor_x, nunc.lusor_x, pars),
        _inter(prior->lusor_pes, nunc.lusor_pes, pars), tempus);

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    /* paulo desuper spectat, ita ut medium picturae oculus.y sit */
    oculus.locus = stereometria_vector(
        _inter(prior->oculus_x, nunc.oculus_x, pars),
        _inter(prior->oculus_y, nunc.oculus_y, pars)
            + (f32)tan((f64)declivitas) * ludus->mores.oculi_distantia,
        ludus->mores.oculi_distantia);
    oculus.inclinatio   = OCULI_INCLINATIO;
    oculus.campus       = ludus->mores.oculi_campus;
    oculus.prope        = 0.1f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_vector(-0.35f, 1.0f, 0.75f);
    redde statua_locatae_parare(index, sp) == ZEPHYRUM
        && statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
            ZEPHYRUM, latitudo, altitudo, &lux, numeri);
}
