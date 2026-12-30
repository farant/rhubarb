/* genitor_hedera.c - vide genitor_hedera.h */
#include "genitor_hedera.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>

enumeratio {
    PAR_LATITUDO = 0,
    PAR_ALTITUDO,
    PAR_RAMI,
    PAR_FOLIA,
    PAR_FOLIUM,
    PARAMETRA
};

hic_manens constans GenitorParametrum PARAMETRA_HEDERAE[PARAMETRA] = {
    { "latitudo", "patch radius", 0.4f, 2.0f, 1.0f, 0.05f },
    { "altitudo", "height of the mat", 0.02f, 0.5f, 0.12f, 0.02f },
    { "rami", "stems", 3.0f, 14.0f, 8.0f, 1.0f },
    { "folia", "leaves per stem", 3.0f, 14.0f, 9.0f, 1.0f },
    { "folium", "leaf size", 0.08f, 0.40f, 0.20f, 0.02f }
};

#define RIVUS_STRUCTURAE  CLXI
#define MATERIAE_FOLII    III

/* clara (novella), media, obscura: ver, aestas, autumnus, hiems */
hic_manens constans f32 COLORES[MATERIAE_FOLII][IV][III] = {
    { { 142.0f, 186.0f, 82.0f }, { 84.0f, 132.0f, 60.0f },
      { 78.0f, 122.0f, 58.0f },  { 76.0f, 108.0f, 60.0f } },
    { { 78.0f, 126.0f, 58.0f },  { 58.0f, 106.0f, 54.0f },
      { 56.0f, 100.0f, 52.0f },  { 62.0f, 88.0f, 54.0f } },
    { { 48.0f, 92.0f, 48.0f },   { 42.0f, 82.0f, 46.0f },
      { 44.0f, 78.0f, 44.0f },   { 62.0f, 66.0f, 48.0f } }
};

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

/* folium trifidum: lobus medius longus, duo laterales */
interior vacuum
_folium_struere (
       StatuaStructor* structor,
                  s32  materia,
   StereometriaVector  basis,
                  f32  versus,
                  f32  nutus,
                  f32  m)
{
    f32 c = (f32)cos((f64)versus);
    f32 s = (f32)sin((f64)versus);
    /* (ante, latus) in partibus folii: apex, lobi, basis */
    hic_manens constans f32 FORMA[VII][II] = {
        { 1.0f, 0.0f }, { 0.42f, 0.24f }, { 0.50f, 0.60f },
        { -0.12f, 0.34f }, { -0.12f, -0.34f }, { 0.50f, -0.60f },
        { 0.42f, -0.24f }
    };
    StereometriaVector p[VII];
    StereometriaVector infra = basis;
                   i32 k;

    infra.y -= 1.0f;
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 a = FORMA[k][ZEPHYRUM] * m;
        f32 l = FORMA[k][I] * m;

        p[k] = stereometria_vector(basis.x + c * a - s * l,
            basis.y - a * nutus - (l < 0.0f ? -l : l) * 0.25f,
            basis.z + s * a + c * l);
    }
    per (k = ZEPHYRUM; k < VII; k++)
    {
        statua_structor_triangulum(structor, materia, basis, p[k],
            p[(k + I) % VII], infra, NIHIL);
    }
}

interior Statua*
_hederam_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
       constans f32* v         = petitio->valores;
     StatuaStructor* structor  = statua_structor_creare(piscina);
               Sors  sors;
                f32  pondera[IV];
                s32  materiae[MATERIAE_FOLII];
                s32  caulis;
                i32  rami   = (i32)(v[PAR_RAMI] + 0.5f);
                i32  folia  = (i32)(v[PAR_FOLIA] + 0.5f);
                i32  k;
                i32  j;

    si (!structor)
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    per (k = ZEPHYRUM; k < MATERIAE_FOLII; k++)
    {
        f32 color[III];
        i32 c;

        per (c = ZEPHYRUM; c < III; c++)
        {
            color[c] = 0.0f;
            per (j = ZEPHYRUM; j < IV; j++)
            {
                color[c] += COLORES[k][j][c] * pondera[j];
            }
        }
        materiae[k] = statua_structor_materia(structor,
            color[ZEPHYRUM], color[I], color[II], VERUM);
        (vacuum)statua_structor_materiam_ventilare(structor,
            materiae[k], 0.2f, 0.2f);
    }
    caulis = statua_structor_materia(structor, 92.0f, 74.0f, 54.0f,
        FALSUM);
    sors_seminare(&sors, (i64)petitio->semen, (i64)RIVUS_STRUCTURAE);
    per (k = ZEPHYRUM; k < rami; k++)
    {
        f32 versus = 6.2831853f * ((f32)k + _inter(&sors, -0.3f, 0.3f))
            / (f32)rami;
        f32 longa  = v[PAR_LATITUDO] * _inter(&sors, 0.65f, 1.1f);
        StereometriaVector punctum = stereometria_vector(0.0f,
            v[PAR_ALTITUDO] * 0.5f, 0.0f);

        per (j = ZEPHYRUM; j < folia; j++)
        {
                           f32 pars = ((f32)j + 1.0f) / (f32)folia;
            StereometriaVector novum;
            StereometriaVector basis;
                           f32 gyrus;
                           f32 nutus;
                           f32 latus = j & I ? 1.0f : -1.0f;
                           f32 m = v[PAR_FOLIUM] * (1.1f - 0.4f * pars)
                               * _inter(&sors, 0.8f, 1.2f);
            i32 genus = pars > 0.8f ? ZEPHYRUM
                : (sors_f32(&sors) < 0.5f ? I : II);

            versus   += _inter(&sors, -0.35f, 0.35f);
            novum    = punctum;
            novum.x  += (f32)cos((f64)versus) * longa / (f32)folia;
            novum.z  += (f32)sin((f64)versus) * longa / (f32)folia;
            novum.y  = v[PAR_ALTITUDO] * (1.0f - 0.8f * pars)
                * _inter(&sors, 0.6f, 1.3f) + 0.02f;
            statua_structor_tubus(structor, caulis, punctum, 0.012f,
                novum, 0.009f, III, 0.0f, 1.0f, FALSUM);
            punctum  = novum;
            basis    = novum;
            basis.y  += 0.03f + 0.04f * sors_f32(&sors);
            /* sortes ante vocationem: ordo argumentorum in machinis
             * differt */
            gyrus  = versus + latus * _inter(&sors, 0.5f, 1.3f);
            nutus  = _inter(&sors, -0.1f, 0.35f);
            _folium_struere(structor, materiae[genus], basis, gyrus,
                nutus, m);
        }
    }
    redde statua_structor_finire(structor);
}

constans Genitor*
genitor_hedera (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "hedera", "ivy (ground mat)", PARAMETRA_HEDERAE, PARAMETRA,
        _hederam_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}
