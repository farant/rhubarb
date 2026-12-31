/* lux_cellae.c - vide lux_cellae.h */

#include "lux_cellae.h"
#include "imago_typus.h"
#include <math.h>
#include <string.h>

/* area superficiei quae cellam implet, pars quadrati eius */
#define AREA_MINIMA    0.4f
/* exemplum paulum sub superficiem premitur, ne inter cellas dubitet */
#define PRESSIO        0.25f
#define PIXELA_MEDIA   4096u
#define IMMANE         1.0e20f

nomen structura {
    f32 color[III];    /* linearis, factore materiae incluso */
    b32 omittitur;
    b32 per_locum;     /* textura per coordinatas legenda */
} ColorMateriae;

constans f32*
lux_facies_normalis (
    i32 facies)
{
    hic_manens constans f32 NORMALES[VI][III] = {
        { 1.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f }, { 0.0f, -1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -1.0f }
    };

    redde NORMALES[facies < VI ? facies : ZEPHYRUM];
}

interior f32
_in_lucem (
    i32 octetus)
{
    redde (f32)pow((f64)(octetus & 0xFFu) / 255.0, 2.2);
}

interior i32
_pixelum (
    constans Imago* imago,
               i32  x,
               i32  y)
{
    constans i8* p = (constans i8*)imago->pixela
        + (memoriae_index)(y * imago->latitudo + x) * IV;

    redde (i32)p[ZEPHYRUM] | ((i32)p[I] << VIII) | ((i32)p[II] << XVI)
        | ((i32)p[III] << XXIV);
}

interior vacuum
_colorem_mediare (
           constans Statua* s,
    constans StatuaMateria* m,
             ColorMateriae* c)
{
    constans Imago* imago;
               f64  summa[III];
               i32  omnia;
               i32  gressus;
               i32  n = ZEPHYRUM;
               i32  k;
               i32  j;

    memset(c, ZEPHYRUM, magnitudo(*c));
    per (j = ZEPHYRUM; j < III; j++)
    {
        c->color[j]  = m->color[j];
        summa[j]     = 0.0;
    }
    c->omittitur = m->emissiva || m->sine_umbra || m->longinqua
        || m->horizontis || m->fluens || m->herbosa > 0.0f;
    si (m->textura < ZEPHYRUM || (i32)m->textura >= s->texturarum)
    {
        redde;
    }
    imago = &s->texturae[m->textura];
    omnia = imago->latitudo * imago->altitudo;
    si (!imago->pixela || omnia == ZEPHYRUM)
    {
        redde;
    }
    si (!(m->proiecta > 0.0f))
    {
        c->per_locum = VERUM;
        redde;
    }
    gressus = omnia / PIXELA_MEDIA + I;
    gressus |= I;
    per (k = ZEPHYRUM; k < omnia; k += gressus)
    {
        i32 p = _pixelum(imago, k % imago->latitudo,
            k / imago->latitudo);

        per (j = ZEPHYRUM; j < III; j++)
        {
            summa[j] += (f64)_in_lucem(p >> (j * VIII));
        }
        n++;
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        c->color[j] *= (f32)(summa[j] / (f64)n);
    }
}

/* color ad coordinatas; FALSUM si per alpha excisum */
interior b32
_colorem_legere (
           constans Statua* s,
    constans StatuaMateria* m,
    constans ColorMateriae* c,
                       f32  u,
                       f32  v,
                       f32* color)
{
    i32 j;

    memcpy(color, c->color, III * magnitudo(f32));
    si (c->per_locum)
    {
        constans Imago* imago = &s->texturae[m->textura];
                   i32  x;
                   i32  y;
                   i32  p;

        u -= (f32)floor((f64)u);
        v -= (f32)floor((f64)v);
        x = (i32)(u * (f32)imago->latitudo);
        y = (i32)(v * (f32)imago->altitudo);
        x = x < imago->latitudo ? x : imago->latitudo - I;
        y = y < imago->altitudo ? y : imago->altitudo - I;
        p = _pixelum(imago, x, y);
        si (   m->limen_alpha >= 0.0f
            && (f32)(p >> XXIV) / 255.0f < m->limen_alpha)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            color[j] *= _in_lucem(p >> (j * VIII));
        }
    }
    redde VERUM;
}

interior s32
_cellam_invenire (
    constans LuxCellae* c,
          constans f32* p)
{
    i32 q[III];
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 v = (p[j] - c->origo[j]) / c->latus;

        si (!(v >= 0.0f) || !(v < (f32)c->numeri[j]))
        {
            redde -I;
        }
        q[j] = (i32)v;
    }
    redde (s32)(q[ZEPHYRUM] + c->numeri[ZEPHYRUM]
        * (q[I] + c->numeri[I] * q[II]));
}

interior vacuum
_triangulum_spargere (
                      LuxCellae* c,
                            f32* areae,
                constans Statua* s,
         constans StatuaMateria* m,
         constans ColorMateriae* materia,
    constans StereometriaVector* v,
                   constans i32* indices)
{
    f32 a[III];
    f32 b[III];
    f32 n[III];
    f32 maxima = 0.0f;
    f32 area;
    f32 pars;
    i32 gradus;
    i32 i;
    i32 j;
    i32 k;

    a[ZEPHYRUM]  = v[I].x - v[ZEPHYRUM].x;
    a[I]         = v[I].y - v[ZEPHYRUM].y;
    a[II]        = v[I].z - v[ZEPHYRUM].z;
    b[ZEPHYRUM]  = v[II].x - v[ZEPHYRUM].x;
    b[I]         = v[II].y - v[ZEPHYRUM].y;
    b[II]        = v[II].z - v[ZEPHYRUM].z;
    n[ZEPHYRUM]  = a[I] * b[II] - a[II] * b[I];
    n[I]         = a[II] * b[ZEPHYRUM] - a[ZEPHYRUM] * b[II];
    n[II]        = a[ZEPHYRUM] * b[I] - a[I] * b[ZEPHYRUM];
    area = (f32)sqrt((f64)(n[ZEPHYRUM] * n[ZEPHYRUM] + n[I] * n[I]
        + n[II] * n[II]));
    si (!(area > 1.0e-9f))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 d   = b[k] - a[k];
        f32 la  = (f32)fabs((f64)a[k]);
        f32 lb  = (f32)fabs((f64)b[k]);

        d       = (f32)fabs((f64)d);
        maxima  = la > maxima ? la : maxima;
        maxima  = lb > maxima ? lb : maxima;
        maxima  = d > maxima ? d : maxima;
        n[k]    /= area;
    }
    gradus = (i32)(maxima / (c->latus * 0.25f)) + I;
    gradus = gradus < 1024u ? gradus : 1024u;
    /* gradus^II triangula minora paria: medium cuiusque exemplum est */
    pars = area * 0.5f / (f32)(gradus * gradus);
    per (i = ZEPHYRUM; i < gradus; i++)
    {
        per (j = ZEPHYRUM; j < II * (gradus - i) - I; j++)
        {
            f32 tertia  = (j & I) ? 2.0f / 3.0f : 1.0f / 3.0f;
            f32 t       = ((f32)i + tertia) / (f32)gradus;
            f32 u       = ((f32)(j / II) + tertia) / (f32)gradus;
            f32 w       = 1.0f - t - u;
            f32 p[III];
            f32 color[III];
            s32 cella;
            constans f32* st = s->coordinatae;

            p[ZEPHYRUM]  = v[ZEPHYRUM].x + a[ZEPHYRUM] * u
                + b[ZEPHYRUM] * t - n[ZEPHYRUM] * c->latus * PRESSIO;
            p[I]         = v[ZEPHYRUM].y + a[I] * u + b[I] * t
                - n[I] * c->latus * PRESSIO;
            p[II]        = v[ZEPHYRUM].z + a[II] * u + b[II] * t
                - n[II] * c->latus * PRESSIO;
            cella = _cellam_invenire(c, p);
            si (   cella < ZEPHYRUM
                || !_colorem_legere(s, m, materia, st
                       ? st[indices[ZEPHYRUM] * II] * w
                           + st[indices[I] * II] * u
                           + st[indices[II] * II] * t : 0.0f, st
                       ? st[indices[ZEPHYRUM] * II + I] * w
                           + st[indices[I] * II + I] * u
                           + st[indices[II] * II + I] * t : 0.0f,
                           color))
            {
                perge;
            }
            areae[cella] += pars;
            per (k = ZEPHYRUM; k < III; k++)
            {
                c->albedo[(i32)cella * III + k] += color[k] * pars;
            }
        }
    }
}

/* triangulum totum extra arcam? Foris tabulae oppidi multo maiores arca
 * sunt: sic exempla eius numquam sumuntur */
interior b32
_extra_arcam (
             constans LuxCellae* c,
    constans StereometriaVector* v)
{
    constans f32* a      = &v[ZEPHYRUM].x;
    constans f32* b      = &v[I].x;
    constans f32* q      = &v[II].x;
             f32  margo  = c->latus * PRESSIO;
             i32  j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 minimum = c->origo[j] - margo;
        f32 maximum = c->origo[j] + c->latus * (f32)c->numeri[j]
            + margo;

        si (   (a[j] < minimum && b[j] < minimum && q[j] < minimum)
            || (a[j] > maximum && b[j] > maximum && q[j] > maximum))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_statuam_spargere (
                  Piscina* piscina,
                LuxCellae* c,
                      f32* areae,
             constans f32* cortex,
    constans StatuaLocata* l)
{
     constans Statua* s = l->statua;
       ColorMateriae* materiae;
                 i32  nodus;
                 i32  k;
                 i32  j;
                 i32  i;

    si (!s || (s->nodorum && !l->matrices))
    {
        redde VERUM;
    }
    materiae = (ColorMateriae*)piscina_allocare_ordinatum(piscina,
        (s->materiarum + I) * magnitudo(ColorMateriae), IV);
    si (!materiae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->materiarum; k++)
    {
        _colorem_mediare(s, &s->materiae[k], &materiae[k]);
        si (s->materiae[k].umbra_sola)
        {
            memcpy(materiae[k].color, cortex, magnitudo(
                materiae[k].color));
        }
    }
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;
         StereometriaMatrix  m;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete  = &s->retia[s->nodi[nodus].rete];
        m     = stereometria_multiplicare(l->locatio,
            l->matrices[nodus]);
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            constans StatuaPars* pars = &s->partes[rete->pars_prima
                + j];

            si (   pars->materia < ZEPHYRUM
                || materiae[pars->materia].omittitur)
            {
                perge;
            }
            per (i = ZEPHYRUM; i + II < pars->indicum; i += III)
            {
                    constans i32* q = s->indices + pars->index_primus
                        + i;
                StereometriaVector v[III];

                per (k = ZEPHYRUM; k < III; k++)
                {
                    constans f32* p = s->positiones + q[k] * III;

                    v[k] = stereometria_punctum_transformare(m,
                        stereometria_vector(p[ZEPHYRUM], p[I], p[II]),
                        NIHIL);
                }
                si (_extra_arcam(c, v))
                {
                    perge;
                }
                _triangulum_spargere(c, areae, s,
                    &s->materiae[pars->materia],
                    &materiae[pars->materia], v, q);
            }
        }
    }
    redde VERUM;
}

/* cellae liberae ab intimo attactae: 2 */
interior b32
_inundare (
         Piscina* piscina,
       LuxCellae* c,
    constans f32* intimum)
{
    i32  omnes = c->numeri[ZEPHYRUM] * c->numeri[I] * c->numeri[II];
    i32* acervus = (i32*)piscina_allocare_ordinatum(piscina,
        omnes * magnitudo(i32), IV);
    i32 n      = ZEPHYRUM;
    s32 prima  = _cellam_invenire(c, intimum);

    si (!acervus || prima < ZEPHYRUM || c->plenae[prima])
    {
        redde FALSUM;
    }
    c->plenae[prima]  = (i8)II;
    acervus[n++]      = (i32)prima;
    dum (n > ZEPHYRUM)
    {
        i32 cella  = acervus[--n];
        i32 q[III];
        i32 passus[III];
        i32 j;

        q[ZEPHYRUM] = cella % c->numeri[ZEPHYRUM];
        q[I] = cella / c->numeri[ZEPHYRUM] % c->numeri[I];
        q[II] = cella / (c->numeri[ZEPHYRUM] * c->numeri[I]);
        passus[ZEPHYRUM] = I;
        passus[I] = c->numeri[ZEPHYRUM];
        passus[II] = c->numeri[ZEPHYRUM] * c->numeri[I];
        per (j = ZEPHYRUM; j < III; j++)
        {
            si (q[j] > ZEPHYRUM && !c->plenae[cella - passus[j]])
            {
                c->plenae[cella - passus[j]]  = (i8)II;
                acervus[n++]                  = cella - passus[j];
            }
            si (   q[j] + I < c->numeri[j]
                && !c->plenae[cella + passus[j]])
            {
                c->plenae[cella + passus[j]]  = (i8)II;
                acervus[n++]                  = cella + passus[j];
            }
        }
    }
    redde VERUM;
}

LuxCellae*
lux_cellas_struere (
                  Piscina* piscina,
    constans StatuaLocata* locatae,
                      i32  numerus,
         constans LuxArca* arca)
{
    LuxCellae* c;
          f32* areae;
          i32  omnes = I;
          i32  k;
          i32  j;

    si (   !piscina || !arca || !(arca->latus > 0.0f)
        || (numerus && !locatae))
    {
        redde NIHIL;
    }
    c = (LuxCellae*)piscina_allocare_ordinatum(piscina, magnitudo(*c),
        VIII);
    si (!c)
    {
        redde NIHIL;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->latus = arca->latus;
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 via = (arca->maximum[j] - arca->minimum[j]) / arca->latus;

        si (!(via > 0.5f) || via > 1024.0f)
        {
            redde NIHIL;
        }
        c->origo[j]   = arca->minimum[j];
        c->numeri[j]  = (i32)(via + 0.999f);
        omnes         *= c->numeri[j];
    }
    si (omnes > LUX_CELLARUM_MAXIMUM)
    {
        redde NIHIL;
    }
    c->plenae  = (i8*)piscina_allocare(piscina, omnes);
    c->albedo  = (f32*)piscina_allocare_ordinatum(piscina,
        omnes * III * magnitudo(f32), IV);
    areae      = (f32*)piscina_allocare_ordinatum(piscina,
        omnes * magnitudo(f32), IV);
    si (!c->plenae || !c->albedo || !areae)
    {
        redde NIHIL;
    }
    memset(c->plenae, ZEPHYRUM, omnes);
    memset(c->albedo, ZEPHYRUM, omnes * III * magnitudo(f32));
    memset(areae, ZEPHYRUM, omnes * magnitudo(f32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (!_statuam_spargere(piscina, c, areae, arca->cortex,
            &locatae[k]))
        {
            redde NIHIL;
        }
    }
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        b32 plena = areae[k] >= AREA_MINIMA * c->latus * c->latus;

        c->plenae[k] = (i8)(plena ? I : ZEPHYRUM);
        per (j = ZEPHYRUM; j < III; j++)
        {
            c->albedo[k * III + j] = plena
                ? c->albedo[k * III + j] / areae[k] : 0.0f;
        }
    }
    si (!_inundare(piscina, c, arca->intimum))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < omnes; k++)
    {
        /* II: liber et attactus; ceterum plenum */
        c->plenae[k]  = (i8)(c->plenae[k] == (i8)II ? ZEPHYRUM : I);
        c->plenarum   += c->plenae[k] ? I : ZEPHYRUM;
    }
    redde c;
}

b32
lux_cella_plena (
    constans LuxCellae* c,
          constans f32* locus)
{
    s32 cella = _cellam_invenire(c, locus);

    redde cella >= ZEPHYRUM && c->plenae[cella];
}

s32
lux_cellas_radius (
    constans LuxCellae* c,
          constans f32* locus,
          constans f32* directio,
                   f32  longitudo,
              LuxIctus* ictus)
{
    s32 q[III];
    s32 passus[III];
    f32 proxima[III];
    f32 delta[III];
    f32 inversus = 1.0f / c->latus;
    s32 cella;
    s32 gressus[III];
    i32 j;

    gressus[ZEPHYRUM]  = I;
    gressus[I]         = (s32)c->numeri[ZEPHYRUM];
    gressus[II]        = (s32)(c->numeri[ZEPHYRUM] * c->numeri[I]);
    cella              = ZEPHYRUM;
    longitudo          *= inversus;
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 p = (locus[j] - c->origo[j]) * inversus;
        f32 f = (f32)floor((f64)p);

        si (!(p >= 0.0f) || !(p < (f32)c->numeri[j]))
        {
            redde LUX_RADIUS_FORAS;
        }
        q[j]   = (s32)f;
        cella  += q[j] * gressus[j];
        si (directio[j] > 1.0e-7f)
        {
            passus[j]   = I;
            delta[j]    = 1.0f / directio[j];
            proxima[j]  = (f + 1.0f - p) * delta[j];
        }
        alioquin si (directio[j] < -1.0e-7f)
        {
            passus[j]   = -I;
            delta[j]    = -1.0f / directio[j];
            proxima[j]  = (p - f) * delta[j];
        }
        alioquin
        {
            passus[j]   = ZEPHYRUM;
            delta[j]    = IMMANE;
            proxima[j]  = IMMANE;
        }
    }
    per (;;)
    {
        f32 via;

        j = proxima[ZEPHYRUM] < proxima[I]
            ? (proxima[ZEPHYRUM] < proxima[II] ? ZEPHYRUM : II)
            : (proxima[I] < proxima[II] ? I : II);
        via = proxima[j];
        si (via > longitudo)
        {
            redde LUX_RADIUS_LIBER;
        }
        q[j] += passus[j];
        si (q[j] < ZEPHYRUM || q[j] >= (s32)c->numeri[j])
        {
            redde LUX_RADIUS_FORAS;
        }
        proxima[j]  += delta[j];
        cella       += passus[j] * gressus[j];
        si (c->plenae[cella])
        {
            si (ictus)
            {
                ictus->cella   = (i32)cella;
                ictus->facies  = j * II
                    + (passus[j] > ZEPHYRUM ? I : ZEPHYRUM);
                ictus->via     = via * c->latus;
            }
            redde LUX_RADIUS_ICTUS;
        }
    }
}
