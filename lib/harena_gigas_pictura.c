/* harena_gigas_pictura.c - vide harena_gigas_pictura.h */

#include "harena_gigas_pictura.h"
#include "gigas_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define MURI_ALTI         3.4f
#define MURI_HUMILES      0.35f
#define SOLI_VARII        VIII
#define FOCUS             0.35f
#define FOCUS_SURGENTIS   0.48f         /* dum surgit rugitve */
#define VAGI_PROPE        15.0f         /* ultra: solum non quatit */

structura HarenaGigasPictura {
               Piscina* piscina;
       constans Statua* conclave;
    StereometriaMatrix* conclavis_matrices;
          GigasPictura* gigas;
          GigasPictura* truces[GIGANTES_MAXIMI];
                   b32  sine_conclavi;
                   i32  passus;
                   i32  vagi[GIGANTES_MAXIMI];  /* id creaturae quae
                                                 * per locum pingitur */
};


/* ==================================================
 * Conclave
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior vacuum
_colores (
    StatuaStructor* s,
              Sors* sors,
               s32* materiae,
               i32  numerus,
               f32  r,
               f32  g,
               f32  b)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 u = 0.84f + sors_f32(sors) * 0.32f;

        materiae[k] = statua_structor_materia(s, r * u, g * u, b * u,
            FALSUM);
    }
}

/* lapides magni, secundum axem x aut z; muscus in summo */
interior vacuum
_murum_struere (
    StatuaStructor* s,
              Sors* sors,
      constans s32* lapides,
      constans s32* musci,
               f32  medium_x,
               f32  medium_z,
               f32  longitudo,
               f32  altitudo,
               b32  secundum_x)
{
    f32 ordo;
    i32 linea = ZEPHYRUM;

    per (ordo = 0.0f; ordo < altitudo - 0.01f; ordo += 0.85f)
    {
        f32 u = -longitudo * 0.5f;
        f32 h = altitudo - ordo < 0.85f ? altitudo - ordo : 0.85f;

        dum (u < longitudo * 0.5f - 0.01f)
        {
            f32 l        = linea % II && u < -longitudo * 0.5f + 0.01f
                ? 0.9f : 1.5f + sors_f32(sors) * 0.8f;
            f32 recessus  = sors_f32(sors) * 0.14f;
            f32 medium;
            /* summus ordo hic illic deest: ruina */
            b32 deest  = ordo > 1.5f && ordo + 0.9f > altitudo
                && sors_f32(sors) < 0.3f;

            si (u + l > longitudo * 0.5f - 0.6f)
            {
                l = longitudo * 0.5f - u;
            }
            medium = u + l * 0.5f;
            si (!deest)
            {
                statua_structor_capsa(s, lapides[sors_intra(sors, IV)],
                    secundum_x ? _v(medium_x + medium, ordo, medium_z)
                        : _v(medium_x, ordo, medium_z + medium),
                    secundum_x ? _v(l - 0.06f, h - 0.05f,
                        1.2f - recessus) : _v(1.2f - recessus,
                        h - 0.05f, l - 0.06f));
            }
            si (!deest && sors_f32(sors) < 0.4f)
            {
                f32 y = ordo + h - 0.05f;

                statua_structor_gleba(s, musci[sors_intra(sors, III)],
                    secundum_x ? _v(medium_x + medium, y, medium_z)
                        : _v(medium_x, y, medium_z + medium),
                    secundum_x ? _v(l * 0.4f, 0.14f, 0.66f)
                        : _v(0.66f, 0.14f, l * 0.4f), 0.25f,
                    (i32)(medium * 10.0f + 900.0f) + linea);
            }
            u += l;
        }
        linea++;
    }
}

interior vacuum
_lucernam_struere (
    StatuaStructor* s,
               s32  ferrum,
               s32  lux,
               f32  x,
               f32  z,
               i32  semen)
{
    statua_structor_capsa(s, ferrum, _v(x, 1.3f, z), _v(0.4f, 0.16f,
        0.4f));
    statua_structor_gleba(s, lux, _v(x, 1.7f, z), _v(0.18f, 0.28f,
        0.18f), 0.15f, semen);
}

interior b32
_conclave_struere (
    HarenaGigasPictura* p)
{
     StatuaStructor* s = statua_structor_creare(p->piscina);
             Statua* conclave;
               Sors  sors;
                s32  solum[SOLI_VARII];
                s32  musci[III];
                s32  lapides[IV];
                s32  fundus;
                s32  lux;
                s32  ferrum;
                f32  lx = GIGAS_LATITUDO * 0.5f;
                f32  lz = GIGAS_PROFUNDITAS * 0.5f;
                f32  x;
                f32  z;
                i32  k;

    si (!s)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, XXXI, ZEPHYRUM);
    _colores(s, &sors, solum, V, 86.0f, 96.0f, 92.0f);
    _colores(s, &sors, solum + V, III, 74.0f, 104.0f, 66.0f);
    _colores(s, &sors, musci, III, 82.0f, 128.0f, 54.0f);
    _colores(s, &sors, lapides, IV, 104.0f, 112.0f, 112.0f);
    fundus = statua_structor_materia(s, 20.0f, 32.0f, 30.0f, FALSUM);
    lux = statua_structor_materia(s, 255.0f, 204.0f, 120.0f,
        FALSUM);
    ferrum = statua_structor_materia(s, 66.0f, 70.0f, 74.0f, FALSUM);
    statua_structor_capsa(s, fundus, _v(0.0f, -1.2f, 0.0f),
        _v(120.0f, 1.0f, 120.0f));
    /* tesserae duplices; circa medium circulus lapidum pallidior */
    per (z = -lz; z < lz - 0.01f; z += 2.0f)
    {
        per (x = -lx; x < lx - 0.01f; x += 2.0f)
        {
            f32 m_x    = x + 1.0f;
            f32 m_z    = z + 1.0f;
            f32 l      = (f32)sqrt((f64)(m_x * m_x + m_z * m_z));
            b32 musco  = sors_f32(&sors) < (l > 7.0f ? 0.55f : 0.14f);
            f32 h      = sors_f32(&sors) * 0.03f;

            statua_structor_capsa(s, solum[musco ? V
                + sors_intra(&sors, III) : sors_intra(&sors, V)],
                _v(m_x, -0.2f, m_z), _v(1.94f, 0.17f + h, 1.94f));
        }
    }
    /* musci in angulis soli: humiles, nihil celant */
    per (k = ZEPHYRUM; k < XXVI; k++)
    {
        f32 u = (sors_f32(&sors) - 0.5f) * 2.0f;
        f32 w = 0.3f + sors_f32(&sors) * 0.4f;

        si (k % II)
        {
            x = u * (lx - 0.6f);
            z = (k % IV == I ? -1.0f : 1.0f) * (lz - 0.35f);
        }
        alioquin
        {
            x = (k % IV ? -1.0f : 1.0f) * (lx - 0.35f);
            z = u * (lz - 0.6f);
        }
        statua_structor_gleba(s, musci[k % III], _v(x, 0.0f, z),
            _v(w * 1.3f, 0.14f, w * 1.3f), 0.25f, k + I);
    }
    /* muri longinqui alti (GIGAS_SEDES), propinqui humiles */
    _murum_struere(s, &sors, lapides, musci, 0.0f, GIGAS_SEDES_Z
        * (lz + 0.6f), GIGAS_LATITUDO + 2.4f, MURI_ALTI, VERUM);
    _murum_struere(s, &sors, lapides, musci, GIGAS_SEDES_X
        * (lx + 0.6f), 0.0f, GIGAS_PROFUNDITAS, MURI_ALTI, FALSUM);
    _murum_struere(s, &sors, lapides, musci, 0.0f, -GIGAS_SEDES_Z
        * (lz + 0.6f), GIGAS_LATITUDO + 2.4f, MURI_HUMILES, VERUM);
    _murum_struere(s, &sors, lapides, musci, -GIGAS_SEDES_X
        * (lx + 0.6f), 0.0f, GIGAS_PROFUNDITAS, MURI_HUMILES, FALSUM);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 u = ((f32)k - 1.0f) * 6.2f;

        _lucernam_struere(s, ferrum, lux, u, GIGAS_SEDES_Z
            * (lz - 0.16f), k + I);
        _lucernam_struere(s, ferrum, lux, GIGAS_SEDES_X
            * (lx - 0.16f), u * 0.9f, k + IV);
    }
    conclave = statua_structor_finire(s);
    si (!conclave)
    {
        redde FALSUM;
    }
    conclave->materiae[lux].emissiva  = VERUM;
    p->conclave                       = conclave;
    p->conclavis_matrices  = (StereometriaMatrix*)
        piscina_allocare_ordinatum(p->piscina, conclave->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    si (!p->conclavis_matrices)
    {
        redde FALSUM;
    }
    statua_positura(conclave, -I, 0.0f, p->conclavis_matrices);
    redde VERUM;
}

HarenaGigasPictura*
harena_gigas_pictura_creare (
                   Piscina* piscina,
    constans StatuaFructus* gigas,
    constans StatuaFructus* saxum,
    constans StatuaFructus* trux)
{
    HarenaGigasPictura* p = (HarenaGigasPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);
                   i32  k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->piscina  = piscina;
    p->gigas    = gigas_pictura_creare(piscina, gigas, saxum);
    si (!p->gigas || !_conclave_struere(p))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        p->truces[k] = trux_pictura_creare(piscina, trux);
        si (!p->truces[k])
        {
            redde NIHIL;
        }
    }
    redde p;
}


/* ==================================================
 * Gradus
 * ================================================== */

/* oculus surgentem totum tenet, deinde lusorem sequitur. Plures:
 * medium vivorum, aut omnium si nemo vivit */
interior vacuum
_focum_ponere (
     HarenaPictura* pictura,
    constans Gigas* g,
               i32  numerus,
    constans Pugna* pugna)
{
    b32 attendit  = FALSUM;
    b32 vivit     = FALSUM;
    f32 x         = 0.0f;
    f32 z         = 0.0f;
    f32 summa     = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        vivit = vivit || g[k].actus != GIGAS_MORITUR;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[g[k].index];

        si (vivit && g[k].actus == GIGAS_MORITUR)
        {
            perge;
        }
        x      += c->x;
        z      += c->z;
        summa  += 1.0f;
        attendit = attendit || g[k].actus == GIGAS_DORMIT
            || g[k].actus == GIGAS_SURGIT || g[k].actus == GIGAS_MORITUR
            || (numerus == I && g[k].actus == GIGAS_RUGIT);
    }
    si (summa > 0.0f)
    {
        harena_picturae_focum_ponere(pictura, x / summa, z / summa,
            attendit ? FOCUS_SURGENTIS : FOCUS);
    }
}

interior GigasPictura*
_pictura_singuli (
    HarenaGigasPictura* p,
        constans Gigas* g,
                   i32  k)
{
    redde g->genus == GIGAS_TRUX ? p->truces[k % GIGANTES_MAXIMI]
        : p->gigas;
}

interior vacuum
_omnes_dimittere (
    HarenaGigasPictura* p)
{
    i32 k;

    gigas_picturam_dimittere(p->gigas);
    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        gigas_picturam_dimittere(p->truces[k]);
        p->vagi[k] = ZEPHYRUM;
    }
}

vacuum
harena_gigas_picturam_incipere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura,
        constans Gigas* g,
                   i32  numerus,
        constans Pugna* pugna)
{
    i32 k;

    _omnes_dimittere(p);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        gigas_picturam_incipere(_pictura_singuli(p, &g[k], k), &g[k],
            pugna);
    }
    p->passus = pugna->passus;
    _focum_ponere(pictura, g, numerus, pugna);
}

interior vacuum
_eventum_ornare (
           HarenaPictura* h,
     constans GigasMores* m,
   constans GigasEventus* e)
{
    commutatio (e->genus)
    {
        casus GIGAS_EVENTUS_SURGIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 1.2f, e->z, XVIII, 5.0f, 0.25f, 0.9f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 4.0f, 0.7f, 0.9f);
            harena_picturam_quatere(h, 0.08f);
            frange;
        casus GIGAS_EVENTUS_RUGIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XX, 9.0f, 0.6f, 0.7f);
            harena_picturam_quatere(h, 0.22f);
            frange;
        casus GIGAS_EVENTUS_PASSUS:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, VI, 3.0f, 0.45f, 0.5f);
            harena_picturam_quatere(h, 0.05f);
            frange;
        casus GIGAS_EVENTUS_FRANGITUR:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.3f, e->z, XXII, 9.0f, 0.36f, 0.9f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 6.0f, 0.6f, 0.7f);
            harena_picturam_quatere(h, 0.18f);
            frange;
        casus GIGAS_EVENTUS_QUATIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.2f, e->z, XVIII, 8.0f, 0.3f, 0.8f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XXII, 8.0f, 0.8f, 0.8f);
            harena_picturam_quatere(h, 0.34f);
            frange;
        casus GIGAS_EVENTUS_UNDA:
            harena_picturam_quatere(h, 0.1f);
            frange;
        casus GIGAS_EVENTUS_VERRIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XIV, 8.0f, 0.55f, 0.5f);
            harena_picturam_quatere(h, 0.1f);
            frange;
        casus GIGAS_EVENTUS_TITUBAT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + m->altitudo * 0.5f, e->z, XVI, 7.0f, 0.3f, 0.8f);
            harena_picturam_quatere(h, 0.2f);
            frange;
        casus GIGAS_EVENTUS_GENUA:
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XVI, 6.0f, 0.7f, 0.7f);
            harena_picturam_quatere(h, 0.2f);
            frange;
        casus GIGAS_EVENTUS_CADIT:
            harena_picturam_spargere(h, HARENA_FRUSTUM_LAPIDIS, e->x,
                e->y + 0.8f, e->z, XXX, 9.0f, 0.36f, 1.2f);
            harena_picturam_spargere(h, HARENA_FRUSTUM_PULVERIS, e->x,
                e->y, e->z, XXX, 9.0f, 1.0f, 1.0f);
            harena_picturam_quatere(h, 0.4f);
            frange;
        ordinarius:
            frange;
    }
}

vacuum
harena_gigas_picturam_sine_conclavi (
    HarenaGigasPictura* p,
                   b32  sine)
{
    p->sine_conclavi = sine;
}

vacuum
harena_gigas_picturam_dimittere (
    HarenaGigasPictura* p,
         HarenaPictura* pictura)
{
    _omnes_dimittere(p);
    harena_picturae_focum_ponere(pictura, 0.0f, 0.0f, 0.0f);
}

vacuum
harena_gigas_picturam_gradui (
      HarenaGigasPictura* p,
           HarenaPictura* pictura,
          constans Gigas* g,
                     i32  numerus,
          constans Pugna* pugna,
     constans GigasMores* mores,
    constans HarenaMores* visus)
{
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < numerus; j++)
    {
        GigasPictura* gp = _pictura_singuli(p, &g[j], j);

        gigas_picturam_gradui(gp, &g[j], pugna, mores);
        gigas_picturae_monitus_ponere(gp, visus->candor,
            visus->admonitio);
        per (k = ZEPHYRUM; k < g[j].eventuum; k++)
        {
            _eventum_ornare(pictura, mores, &g[j].eventus[k]);
        }
    }
    p->passus = pugna->passus;
    _focum_ponere(pictura, g, numerus, pugna);
}

vacuum
harena_gigas_picturam_vagorum_gradui (
                HarenaGigasPictura*  p,
                     HarenaPictura*  pictura,
                    constans Gigas*  g,
                               i32   numerus,
                    constans Pugna*  pugna,
    constans GigasMores* constans*   mores,
              constans HarenaMores*  visus)
{
    b32 lapideus = FALSUM;
    i32 j;
    i32 k;

    numerus = numerus > GIGANTES_MAXIMI ? GIGANTES_MAXIMI : numerus;
    /* loci vacati primum: lapideus novus figuram prioris capit */
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        lapideus = lapideus || (g[j].adest
            && g[j].genus == GIGAS_LAPIDEUS);
        si (!g[j].adest || g[j].genus != GIGAS_TRUX)
        {
            gigas_picturam_dimittere(p->truces[j]);
        }
    }
    si (!lapideus)
    {
        gigas_picturam_dimittere(p->gigas);
    }
    per (j = ZEPHYRUM; j < numerus; j++)
    {
        GigasPictura* gp = _pictura_singuli(p, &g[j], j);
                 i32  id = pugna->creaturae[g[j].index].id;
                 f32  x  = pugna->creaturae[g[j].index].x
                     - pugna->athletae[ZEPHYRUM].x;
                 f32  z  = pugna->creaturae[g[j].index].z
                     - pugna->athletae[ZEPHYRUM].z;

        si (!g[j].adest)
        {
            p->vagi[j] = ZEPHYRUM;
            perge;
        }
        si (p->vagi[j] != id)
        {
            gigas_picturam_incipere(gp, &g[j], pugna);
            p->vagi[j] = id;
        }
        gigas_picturam_gradui(gp, &g[j], pugna, mores[j]);
        gigas_picturae_monitus_ponere(gp, visus->candor,
            visus->admonitio);
        per (k = ZEPHYRUM; k < g[j].eventuum
            && x * x + z * z < VAGI_PROPE * VAGI_PROPE; k++)
        {
            _eventum_ornare(pictura, mores[j], &g[j].eventus[k]);
        }
    }
    p->passus = pugna->passus;
    harena_picturae_focum_ponere(pictura, 0.0f, 0.0f, 0.0f);
}

vacuum
harena_gigas_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaGigasPictura* p = (HarenaGigasPictura*)datum;
                   f32  pars;
                   i32  k;

    si (!p->sine_conclavi)
    {
        StatuaLocata l;

        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = p->conclave;
        l.matrices  = p->conclavis_matrices;
        l.locatio   = stereometria_translatio(_v(0.0f, 0.0f, 0.0f));
        (vacuum)statua_locatae_addere(index, &l);
    }
    pars = mundi / PUGNA_DT - (f32)p->passus + 1.0f;
    pars = pars < 0.0f ? 0.0f : (pars > 1.0f ? 1.0f : pars);
    gigas_picturam_locare(p->gigas, index, pars, mundi);
    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        gigas_picturam_locare(p->truces[k], index, pars, mundi);
    }
}
