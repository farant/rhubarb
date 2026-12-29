/* probatio_partes_hypogei.c - partes loci subterranei: omnia genera in
 * omni themate, mensurae, determinatio, capsae, formae pravae */

#include "latina.h"
#include "credo.h"
#include "hypogeum_partes.h"
#include "partes_hypogei.h"
#include "piscina.h"
#include <string.h>

#define VARIETATES  V
#define MARGO       0.3f     /* asperitas extra vestigium */

/* maximum |x| (axis 0), y (I), |z| (II) super vertices */
interior f32
_extremum (
    constans Statua* statua,
                i32  axis)
{
    f32 m = -1000.0f;
    i32 k;

    per (k = ZEPHYRUM; k < statua->verticum; k++)
    {
        f32 v = statua->positiones[k * III + axis];

        v  = axis != I && v < 0.0f ? -v : v;
        m  = v > m ? v : m;
    }
    redde m;
}

interior b32
_eadem (
    constans Statua* a,
    constans Statua* b)
{
    redde a && b && a->verticum == b->verticum
        && a->indicum == b->indicum && memcmp(a->positiones,
            b->positiones, (memoriae_index)a->verticum * III
            * magnitudo(f32)) == ZEPHYRUM;
}

interior vacuum
_sectio_genera (
    CredoContextus* contextus)
{
    Piscina* piscina = piscina_generare_dynamicum("partes", M * M);
        i32  t;
        i32  g;
        i32  k;

    (vacuum)contextus;

    per (t = ZEPHYRUM; t < (i32)PARTES_THEMATA; t++)
    {
        per (g = ZEPHYRUM; g < (i32)PARTES_GENERA; g++)
        {
            PartisForma f = partes_hypogei_forma((PartisGenus)g);

            CREDO_VERUM(partes_hypogei_valet(&f));
            CREDO_NON_NIHIL(partes_hypogei_titulus(f.genus));
            per (k = ZEPHYRUM; k < VARIETATES; k++)
            {
                Statua* a;
                Statua* b;

                f.varietas  = k;
                a           = partes_hypogei_struere(piscina,
                    (PartesThema)t, &f);
                b = partes_hypogei_struere(piscina, (PartesThema)t, &f);
                CREDO_NON_NIHIL(a);
                CREDO_VERUM(_eadem(a, b));
            }
        }
    }
    CREDO_NIHIL(partes_hypogei_titulus(PARTES_GENERA));
    piscina_destruere(piscina);
}

/* in quo statur planum est, et asperitas vestigium vix excedit */
interior vacuum
_sectio_mensurae (
    CredoContextus* contextus)
{
    hic_manens constans i32 LATERA[][II] = {
        { 4, 4 }, { 7, 13 }, { 48, 48 }, { 96, 5 }
    };
    hic_manens constans s32 SUMMA[] = { 1, 3, 6, 9 };
    Piscina* piscina = piscina_generare_dynamicum("partes", M * M);
        i32  t;
        i32  k;
    PartisCapsa capsa;

    (vacuum)contextus;

    per (t = ZEPHYRUM; t < (i32)PARTES_THEMATA; t++)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            PartisForma f = partes_hypogei_forma(PARS_SUGGESTUS);
                 Statua* s;
                    f32  x = (f32)LATERA[k][ZEPHYRUM] * 0.125f;
                    f32  z = (f32)LATERA[k][I] * 0.125f;
                    f32  y = (f32)SUMMA[k] * PARTES_QUARTA;

            f.longitudo  = LATERA[k][ZEPHYRUM];
            f.latitudo   = LATERA[k][I];
            f.summum     = SUMMA[k];
            s = partes_hypogei_struere(piscina, (PartesThema)t, &f);
            CREDO_NON_NIHIL(s);
            si (s)
            {
                CREDO_F64_PROXIMUS((f64)_extremum(s, I), (f64)y, 0.001);
                CREDO_VERUM(_extremum(s, ZEPHYRUM) < x + MARGO);
                CREDO_VERUM(_extremum(s, II) < z + MARGO);
                CREDO_VERUM(_extremum(s, ZEPHYRUM) > x - MARGO);
                CREDO_VERUM(_extremum(s, II) > z - MARGO);
            }

            /* laminae soli margine recto vicinas tangunt */
            f          = partes_hypogei_forma(PARS_SOLUM);
            f.longitudo  = LATERA[k][ZEPHYRUM];
            f.latitudo   = LATERA[k][I];
            s = partes_hypogei_struere(piscina, (PartesThema)t, &f);
            CREDO_NON_NIHIL(s);
            si (s)
            {
                CREDO_VERUM(_extremum(s, I) < 0.12f);
                CREDO_VERUM(_extremum(s, ZEPHYRUM) < x + 0.001f);
                CREDO_VERUM(_extremum(s, II) < z + 0.001f);
            }
        }

        {
            /* folia nymphaeae infra solum natant, supra aquam */
            PartisForma f = partes_hypogei_forma(PARS_NYMPHAEAE);
                 Statua* s = partes_hypogei_struere(piscina,
                     (PartesThema)t, &f);

            CREDO_NON_NIHIL(s);
            si (s)
            {
                CREDO_VERUM(_extremum(s, I) < 0.0f);
                CREDO_VERUM(_extremum(s, I) > PARTES_AQUAE_LIBRA);
            }
            CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, &capsa, I),
                ZEPHYRUM);
        }
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_capsae (
    CredoContextus* contextus)
{
    PartisForma f = partes_hypogei_forma(PARS_MURUS);
    PartisCapsa c[PARTES_CAPSAE_MAXIMAE];

    (vacuum)contextus;

    f.longitudo = XXIV;
    CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, c, II), I);
    CREDO_F64_PROXIMUS((f64)c[ZEPHYRUM].dimidium_x, 3.0, 0.001);
    CREDO_F64_PROXIMUS((f64)c[ZEPHYRUM].dimidium_z, 0.5, 0.001);

    /* III unitates inter postes patent */
    f = partes_hypogei_forma(PARS_OSTIUM);
    CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, c, II), II);
    CREDO_F64_PROXIMUS((f64)(c[I].x - c[I].dimidium_x
        - c[ZEPHYRUM].x - c[ZEPHYRUM].dimidium_x), 3.0, 0.001);
    CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, c, I), I);

    f         = partes_hypogei_forma(PARS_SUGGESTUS);
    f.imum    = -VIII;
    f.summum  = III;
    CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, c, II), I);
    CREDO_F64_PROXIMUS((f64)c[ZEPHYRUM].imum, -2.0, 0.001);
    CREDO_F64_PROXIMUS((f64)c[ZEPHYRUM].summum, 0.75, 0.001);

    f = partes_hypogei_forma(PARS_FUNGI);
    CREDO_AEQUALIS_I32(partes_hypogei_capsas(&f, c, II), ZEPHYRUM);
}

interior vacuum
_sectio_pravae (
    CredoContextus* contextus)
{
       Piscina* piscina = piscina_generare_dynamicum("partes", M * M);
    PartisForma f       = partes_hypogei_forma(PARS_SUGGESTUS);

    (vacuum)contextus;

    CREDO_FALSUM(partes_hypogei_valet(NIHIL));
    f.longitudo = III;
    CREDO_NIHIL(partes_hypogei_struere(piscina, PARTES_CAVERNA, &f));
    f.longitudo = PARTES_LATUS_MAXIMUM + I;
    CREDO_FALSUM(partes_hypogei_valet(&f));
    f         = partes_hypogei_forma(PARS_SUGGESTUS);
    f.summum  = f.imum;
    CREDO_FALSUM(partes_hypogei_valet(&f));
    f        = partes_hypogei_forma(PARS_SOLUM);
    f.imum   = ZEPHYRUM;
    CREDO_FALSUM(partes_hypogei_valet(&f));
    f = partes_hypogei_forma(PARS_MURUS);
    CREDO_NIHIL(partes_hypogei_struere(NIHIL, PARTES_CELLA, &f));
    CREDO_NIHIL(partes_hypogei_struere(piscina, PARTES_THEMATA, &f));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_hypogeum (
    CredoContextus* contextus)
{
    s32 semen;

    (vacuum)contextus;

    /* quas mensuras hypogeum poscit, eas partes ferunt: aliter pars
     * corpus haberet et non videretur */
    per (semen = ZEPHYRUM; semen < XL; semen++)
    {
           Hypogeum solum;
       HypogeumPars partes[HYPOGEUM_PARTES_MAXIMAE];
                s32 cubiculum;

        CREDO_VERUM(hypogeum_struere((s64)semen, II, III, semen % VI
            + I, &solum, NIHIL));
        per (cubiculum = ZEPHYRUM; cubiculum < solum.cubiculorum;
            cubiculum++)
        {
            s32 n = hypogeum_partes(&solum, cubiculum, partes);
            s32 k;

            per (k = ZEPHYRUM; k < n; k++)
            {
                PartisForma f = partes_hypogei_forma(partes[k].genus
                    == HYPOGEUM_PARS_PULPITUM ? PARS_SUGGESTUS
                    : partes[k].genus == HYPOGEUM_PARS_SOLUM
                        ? PARS_SOLUM : PARS_PONS);

                si (   partes[k].genus > HYPOGEUM_PARS_MOLES
                    || partes[k].genus == HYPOGEUM_PARS_COLUMNA)
                {
                    perge;
                }
                f.longitudo  = (i32)partes[k].latitudo;
                f.latitudo   = (i32)partes[k].profunditas;
                si (f.genus == PARS_SUGGESTUS)
                {
                    f.imum    = partes[k].imum;
                    f.summum  = partes[k].summum;
                }
                CREDO_VERUM(partes_hypogei_valet(&f));
            }
        }
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "genera", _sectio_genera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensurae", _sectio_mensurae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "capsae", _sectio_capsae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hypogeum", _sectio_hypogeum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pravae", _sectio_pravae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("partes_hypogei", SECTIONES);
}
