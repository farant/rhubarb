/* oppidum_iudicium.c - vide oppidum_iudicium.h */
#include "oppidum_iudicium.h"
#include "fixus.h"
#include <string.h>

#define U            OPPIDUM_UNITAS
#define CELLA        (U / IV)
#define SINISTRA     (OPPIDUM_SOLI_SINISTRA * U)
#define SUMMUM       (OPPIDUM_SOLI_SUMMUM * U)
#define LATA         ((OPPIDUM_SOLI_LATITUDO - I) * IV)
#define LONGA        ((OPPIDUM_SOLI_LONGITUDO - I) * IV)
/* aditus: per cellam unam 0.75 + 1.5 * 0.25 */
#define ASCENSUS     (U * IX / VIII)
#define NULLIBI      (-100000 * U)

nomen structura {
    constans Oppidum* o;
                 s32* pavimentum;   /* altitudo ambulanda, per cellam */
                  i8* status;       /* bitum I: murus; II: attacta;
                                     * IV: strata */
                 s32* acies;
} Opus;

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

/* intra quadrangulum convexum, margine deducto (partes)? */
interior b32
_intra (
    constans s32* x,
    constans s32* z,
             s32  p_x,
             s32  p_z,
             s32  margo)
{
    b32 dexter    = VERUM;
    b32 sinister  = VERUM;
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j    = (k + I) & III;
        s64 d_x  = x[j] - x[k];
        s64 d_z  = z[j] - z[k];
        s64 l    = (s64)fixus_radix((i64)(d_x * d_x + d_z * d_z));
        s64 c    = d_x * (p_z - z[k]) - d_z * (p_x - x[k]);

        si (l == ZEPHYRUM)
        {
            perge;
        }
        sinister  = sinister && c >= margo * l;
        dexter    = dexter && c <= -margo * l;
    }
    redde sinister || dexter;
}

/* pro cellis quadranguli: murus ponitur (y NULLIBI) aut pavimentum */
interior vacuum
_quadrangulum (
             Opus* p,
     constans s32* x,
     constans s32* z,
              s32  margo,
              s32  y0,
              s32  y1,
              b32  murus)
{
    s32 a = _minor(_minor(x[ZEPHYRUM], x[I]), _minor(x[II], x[III]));
    s32 b = _maior(_maior(x[ZEPHYRUM], x[I]), _maior(x[II], x[III]));
    s32 c = _minor(_minor(z[ZEPHYRUM], z[I]), _minor(z[II], z[III]));
    s32 d = _maior(_maior(z[ZEPHYRUM], z[I]), _maior(z[II], z[III]));
    s32 i;
    s32 k;

    a = _maior(ZEPHYRUM, (a - SINISTRA) / CELLA - I);
    b = _minor(LATA - I, (b - SINISTRA) / CELLA + I);
    c = _maior(ZEPHYRUM, (c - SUMMUM) / CELLA - I);
    d = _minor(LONGA - I, (d - SUMMUM) / CELLA + I);
    per (k = c; k <= d; k++)
    {
        per (i = a; i <= b; i++)
        {
            s32 p_x  = SINISTRA + i * CELLA + CELLA / II;
            s32 p_z  = SUMMUM + k * CELLA + CELLA / II;
            s32 q    = k * LATA + i;

            si (!_intra(x, z, p_x, p_z, margo))
            {
                perge;
            }
            si (murus)
            {
                p->status[q] = (i8)(p->status[q] | I);
            }
            alioquin
            {
                /* altitudo a primo latere ad ultimum */
                s32 longitudo = z[II] + z[III] - z[ZEPHYRUM] - z[I];
                s32 pars      = longitudo ? fixus_coge((s32)((s64)(II
                    * p_z - z[ZEPHYRUM] - z[I]) * FIXUS_UNUM
                        / longitudo), ZEPHYRUM, FIXUS_UNUM) : ZEPHYRUM;

                p->pavimentum[q]  = _maior(p->pavimentum[q],
                    fixus_misce(y0, y1, pars));
                p->status[q]      = (i8)(p->status[q] | IV);
            }
        }
    }
}

/* muri inflantur corporis radio, ne margo eius murum tangat */
interior vacuum
_murum (
                      Opus* p,
     constans OppidumMurus* m)
{
    s32 d_x = m->x[I] - m->x[ZEPHYRUM];
    s32 d_z = m->z[I] - m->z[ZEPHYRUM];
    s32 l   = _maior(I, (s32)fixus_radix((i64)((s64)d_x * d_x + (s64)d_z
        * d_z)));
    s32 semi  = m->crassitudo / II;
    s32 nx    = (s32)((s64)-d_z * semi / l);
    s32 n_z   = (s32)((s64)d_x * semi / l);
    s32 x[IV];
    s32 z[IV];

    x[ZEPHYRUM]  = m->x[ZEPHYRUM] + nx;
    x[I]         = m->x[I] + nx;
    x[II]        = m->x[I] - nx;
    x[III]       = m->x[ZEPHYRUM] - nx;
    z[ZEPHYRUM]  = m->z[ZEPHYRUM] + n_z;
    z[I]         = m->z[I] + n_z;
    z[II]        = m->z[I] - n_z;
    z[III]       = m->z[ZEPHYRUM] - n_z;
    _quadrangulum(p, x, z, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, VERUM);
}

interior vacuum
_portam (
                           Opus* p,
     constans OppidumAedificium* a)
{
    s32 medium = (a->z[ZEPHYRUM] + a->z[II]) / II;
    s32 z[IV];

    z[ZEPHYRUM]  = a->z[ZEPHYRUM];
    z[I]         = a->z[ZEPHYRUM];
    z[II]        = medium - a->hiatus / II;
    z[III]       = z[II];
    _quadrangulum(p, a->x, z, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, VERUM);
    z[ZEPHYRUM]  = medium + a->hiatus / II;
    z[I]         = z[ZEPHYRUM];
    z[II]        = a->z[II];
    z[III]       = a->z[II];
    _quadrangulum(p, a->x, z, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, VERUM);
}

interior s32
_cella (
    s32 x,
    s32 z)
{
    s32 i = fixus_coge((x - SINISTRA) / CELLA, ZEPHYRUM, LATA - I);
    s32 k = fixus_coge((z - SUMMUM) / CELLA, ZEPHYRUM, LONGA - I);

    redde k * LATA + i;
}

/* patetne corpori (radius cellarum II)? */
interior b32
_patet (
    constans Opus* p,
              s32  q)
{
    hic_manens constans s32 ORA[VIII][II] = { { -2, 0 }, { 2, 0 },
        { 0, -2 }, { 0, 2 }, { -1, -1 }, { 1, -1 }, { -1, 1 },
        { 1, 1 } };
    s32 i = q % LATA;
    s32 k = q / LATA;
    s32 n;

    si (   i < II || k < II || i >= LATA - II || k >= LONGA - II
        || (p->status[q] & I))
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < VIII; n++)
    {
        si (p->status[q + ORA[n][I] * LATA + ORA[n][ZEPHYRUM]] & I)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_ambulare (
    Opus* p,
     s32  initium)
{
    hic_manens constans s32 PASSUS[IV]  = { -1, 1, -LATA, LATA };
                        s32 caput       = ZEPHYRUM;
                        s32 cauda       = ZEPHYRUM;

    si (!_patet(p, initium))
    {
        redde;
    }
    p->status[initium]  = (i8)(p->status[initium] | II);
    p->acies[cauda++]   = initium;
    dum (caput < cauda)
    {
        s32 q = p->acies[caput++];
        s32 n;

        per (n = ZEPHYRUM; n < IV; n++)
        {
            s32 r = q + PASSUS[n];

            si (   (p->status[r] & II) || !_patet(p, r)
                || p->pavimentum[r] - p->pavimentum[q] > ASCENSUS
                || p->pavimentum[q] - p->pavimentum[r] > ASCENSUS)
            {
                perge;
            }
            p->status[r]       = (i8)(p->status[r] | II);
            p->acies[cauda++]  = r;
        }
    }
}

/* attacta cella iuxta punctum medium faciei, foris? */
interior b32
_ianua_attingitur (
    constans Opus* p,
              s32  x0,
              s32  z0,
              s32  x1,
              s32  z1,
              s32  foras,
              s32  limen)
{
    s32 k;

    /* quivis locus per faciem sufficit: ianua ubi patet ponitur */
    per (k = I; k < VIII; k++)
    {
        s32 x = x0 + (x1 - x0) * k / VIII;
        s32 z = z0 + (z1 - z0) * k / VIII;
        s32 n;

        per (n = II; n <= VIII; n++)
        {
            s32 q = _cella(x, z + foras * n * CELLA);
            s32 d = p->pavimentum[q] - limen;

            si ((p->status[q] & II) && d < U * II && d > -U * II)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_aedificia_iudicare (
               Opus* p,
    OppidumIudicium* e)
{
    constans Oppidum* o = p->o;
                 s32  k;
                 s32  j;
                 s32  i;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a        = &o->aedificia[k];
                               b32  pendet   = FALSUM;
                               b32  sepulta  = FALSUM;

        per (i = ZEPHYRUM; i < IV; i++)
        {
            s32 n;
            s32 m = (i + I) & III;

            per (n = ZEPHYRUM; n <= XVI; n++)
            {
                s32 h = oppidum_solum(o, a->x[i] + (a->x[m] - a->x[i])
                    * n / XVI, a->z[i] + (a->z[m] - a->z[i]) * n / XVI);
                s32 pes = a->pes[i] + (a->pes[m] - a->pes[i]) * n
                    / XVI;

                pendet   = pendet || pes > h;
                sepulta  = sepulta || h > a->cornix - (a->genus
                    == OPPIDUM_SPECULA ? -U : U * II);
            }
        }
        e->pendentes  += pendet ? I : ZEPHYRUM;
        e->sepultae   += sepulta ? I : ZEPHYRUM;
        per (j = k + I; j < o->aedificiorum; j++)
        {
            constans OppidumAedificium* b     = &o->aedificia[j];
                                   b32  secat  =
                                       FALSUM;
                                   s32 m;

            /* turriculae et portae muris inseruntur, series inter
             * se non */
            si (   (   a->genus != OPPIDUM_DOMUS
                    && a->genus != OPPIDUM_ECCLESIA)
                || (   b->genus != OPPIDUM_DOMUS
                    && b->genus != OPPIDUM_ECCLESIA))
            {
                perge;
            }
            per (i = ZEPHYRUM; i <= XVI; i++)
            {
                per (m = ZEPHYRUM; m <= XVI; m++)
                {
                    s64 u = (s64)(XVI - i) * (XVI - m);
                    s64 v = (s64)i * (XVI - m);
                    s64 w = (s64)i * m;
                    s64 q = (s64)(XVI - i) * m;

                    secat = secat || _intra(b->x, b->z, (s32)((a->x[
                        ZEPHYRUM] * u + a->x[I] * v + a->x[II] * w
                            + a->x[III] * q) / 256), (s32)((a->z[
                                ZEPHYRUM] * u + a->z[I] * v + a->z[II]
                                    * w + a->z[III] * q) / 256), U / V);
                }
            }
            e->secantes += secat ? I : ZEPHYRUM;
        }
        si (a->genus == OPPIDUM_PORTA)
        {
            s32 q = _cella((a->x[ZEPHYRUM] + a->x[I]) / II,
                (a->z[ZEPHYRUM] + a->z[II]) / II);

            e->portae_clausae += p->status[q] & II ? ZEPHYRUM : I;
        }
        si (a->genus != OPPIDUM_DOMUS)
        {
            perge;
        }
        e->domus++;
        si (   a->ianua_superior
            && a->cornix - a->limen_superum < U * VII / II)
        {
            e->depressae++;
        }
        si (   !(   a->ianua_superior
                 && _ianua_attingitur(p, a->x[ZEPHYRUM], a->z[ZEPHYRUM],
                        a->x[I], a->z[I], -I, a->limen_superum))
            && !(   a->ianua_inferior
                 && _ianua_attingitur(p, a->x[III], a->z[III],
                        a->x[II], a->z[II], I, a->limen_inferum)))
        {
            e->inattingibiles++;
        }
    }
}

b32
oppidum_iudicare (
             Piscina* piscina,
    constans Oppidum* o,
     OppidumIudicium* exitus)
{
              Opus p;
    memoriae_index n = (memoriae_index)LATA * LONGA;
               s32 k;
               s32 i;

    si (!piscina || !o || !exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    p.o           = o;
    p.pavimentum  = (s32*)piscina_conari_allocare(piscina, n
        * magnitudo(s32));
    p.acies       = (s32*)piscina_conari_allocare(piscina, n
        * magnitudo(s32));
    p.status      = (i8*)piscina_conari_allocare(piscina, n);
    si (!p.pavimentum || !p.acies || !p.status)
    {
        redde FALSUM;
    }
    memset(p.status, ZEPHYRUM, n);
    per (k = ZEPHYRUM; k < LATA * LONGA; k++)
    {
        p.pavimentum[k] = oppidum_solum(o, SINISTRA + k % LATA * CELLA
            + CELLA / II, SUMMUM + k / LATA * CELLA + CELLA / II);
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        /* via trita solum ipsum est */
        per (i = ZEPHYRUM; i + I < t->strata; i++)
        {
            s32 x[IV];
            s32 z[IV];
            s32 y = (t->y[i] + t->y[i + I]) / II;

            x[ZEPHYRUM]  = t->a_x[i];
            x[I]         = t->b_x[i];
            x[II]        = t->b_x[i + I];
            x[III]       = t->a_x[i + I];
            z[ZEPHYRUM]  = t->a_z[i];
            z[I]         = t->b_z[i];
            z[II]        = t->b_z[i + I];
            z[III]       = t->a_z[i + I];
            _quadrangulum(&p, x, z, ZEPHYRUM, y, y, FALSUM);
            si (oppidum_solum(o, (x[ZEPHYRUM] + x[II]) / II,
                (z[ZEPHYRUM] + z[II]) / II) > _minor(t->y[i],
                    t->y[i + I]))
            {
                si (   exitus->viae_clausae == ZEPHYRUM
                    && exitus->viae_obrutae == ZEPHYRUM)
                {
                    exitus->clausa_x = (x[ZEPHYRUM] + x[II]) / II;
                    exitus->clausa_z = (z[ZEPHYRUM] + z[II]) / II;
                }
                exitus->viae_obrutae++;
            }
        }
    }
    si (o->area.adest)
    {
        _quadrangulum(&p, o->area.x, o->area.z, ZEPHYRUM, o->area.y,
            o->area.y, FALSUM);
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (o->aedificia[k].genus == OPPIDUM_PORTA)
        {
            _portam(&p, &o->aedificia[k]);
        }
        alioquin si (o->aedificia[k].genus == OPPIDUM_SPECULA)
        {
            _quadrangulum(&p, o->aedificia[k].x, o->aedificia[k].z,
                ZEPHYRUM, o->aedificia[k].cornix,
                o->aedificia[k].cornix,
                FALSUM);
        }
        alioquin
        {
            _quadrangulum(&p, o->aedificia[k].x, o->aedificia[k].z,
                ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, VERUM);
        }
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        _murum(&p, &o->muri[k]);
    }
    /* a fine viae carrariae: via unica in oppidum per portas */
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        si (t->genus == OPPIDUM_VIA_PORTAE)
        {
            i = t->puncta * III / IV;
            _ambulare(&p, _cella((t->a_x[i] + t->b_x[i]) / II,
                (t->a_z[i] + t->b_z[i]) / II));
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        si (t->genus != OPPIDUM_VIA && t->genus != OPPIDUM_SCALAE)
        {
            perge;
        }
        /* fines viarum in moenibus sunt: ibi corpus non stat */
        per (i = t->genus == OPPIDUM_VIA ? III : I;
             i < t->puncta - (t->genus == OPPIDUM_VIA ? III : I); i++)
        {
            si (!(p.status[_cella((t->a_x[i] + t->b_x[i]) / II,
                (t->a_z[i] + t->b_z[i]) / II)] & II))
            {
                si (exitus->viae_clausae == ZEPHYRUM)
                {
                    exitus->clausa_x = (t->a_x[i] + t->b_x[i]) / II;
                    exitus->clausa_z = (t->a_z[i] + t->b_z[i]) / II;
                }
                exitus->viae_clausae++;
            }
        }
    }
    per (k = ZEPHYRUM; k < o->arcuum; k++)
    {
        si (o->arcus[k].imum - o->arcus[k].via < U * IX / II)
        {
            exitus->arcus_humiles++;
        }
    }
    _aedificia_iudicare(&p, exitus);
    redde VERUM;
}

s32
oppidum_iudicii_vitia (
    constans OppidumIudicium* i)
{
    redde i->pendentes + i->sepultae + i->secantes + i->depressae
        + i->viae_clausae + i->inattingibiles + i->portae_clausae
        + i->viae_obrutae + i->arcus_humiles;
}
