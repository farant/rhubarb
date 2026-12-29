/* cadentia_viva.c - res cadentes vivae; caput include/cadentia_viva.h
 */

#include "cadentia_viva.h"
#include "statua_structor.h"

#include <math.h>
#include <string.h>

/* ventus scaenae (flexio herbae) in celeritatem particularum */
#define VENTUS_CADENTIUM  12.0f

/* colores (sRGB): nix; folia betulae, betulae luteae, aceris (bis);
 * gutta pluviae */
hic_manens constans f32 CADENTIUM_COLORES[CADENTIA_GENERA][III] = {
    { 250.0f, 252.0f, 255.0f },
    { 228.0f, 192.0f, 62.0f },
    { 214.0f, 160.0f, 48.0f },
    { 224.0f, 122.0f, 44.0f },
    { 198.0f, 66.0f, 40.0f },
    { 196.0f, 208.0f, 226.0f }
};

/* color guttae (linearis, per lucem caeli multiplicatur) */
hic_manens constans f32 PLUVIAE_COLOR[III] = { 0.62f, 0.70f, 0.82f };

/* claritas canalis @k flocci aut guttae: lux caeli et solis nunc */
interior f32
_claritas (
    constans StatuaPictrixLux* lux,
                          i32  k)
{
    f32 claritas = lux->caelum[k] + 0.35f * lux->sol[k];

    si (lux->emissio > 0.0f)
    {
        claritas /= lux->emissio;
    }
    claritas = claritas > 1.0f ? 1.0f : claritas;
    claritas = claritas < 0.04f ? 0.04f : claritas;
    redde claritas;
}

b32
cadentia_viva_initiare (
    CadentiaViva* v,
         Piscina* piscina)
{
    i32 k;

    memset(v, ZEPHYRUM, magnitudo(*v));
    si (!piscina)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < CADENTIA_GENERA; k++)
    {
        StatuaStructor* structor = statua_structor_creare(
            piscina);
                   s32  materia;
                Statua* statua;
                   i32  j;

        si (!structor)
        {
            redde FALSUM;
        }
        materia = statua_structor_materia(structor,
            CADENTIUM_COLORES[k][ZEPHYRUM], CADENTIUM_COLORES[k][I],
            CADENTIUM_COLORES[k][II], k != CADENS_NIX);
        (vacuum)statua_structor_materia_nivalis(structor, materia,
            FALSUM);
        si (k == CADENS_NIX || k == CADENS_PLUVIA)
        {
            /* floccus: gleba diametri I. Gutta eadem gleba est,
             * in locatione in lineam tenuem extensa */
            statua_structor_gleba(structor, materia,
                stereometria_vector(0.0f, 0.0f, 0.0f),
                stereometria_vector(0.5f, 0.5f, 0.5f), 0.2f, XXIX);
        }
        alioquin
        {
            /* folium longitudinis I: duo triangula circa nervum
             * medium paulum plicata */
            StereometriaVector pes     = stereometria_vector(0.0f,
                0.0f, -0.5f);
            StereometriaVector apex    = stereometria_vector(0.0f,
                0.0f, 0.5f);
            StereometriaVector laevum  = stereometria_vector(-0.3f,
                0.09f, 0.06f);
            StereometriaVector dextrum = stereometria_vector(0.3f,
                0.09f, 0.06f);
            StereometriaVector infra   = stereometria_vector(0.0f,
                -4.0f, 0.0f);

            statua_structor_triangulum(structor, materia, pes, apex,
                laevum, infra, NIHIL);
            statua_structor_triangulum(structor, materia, pes,
                dextrum, apex, infra, NIHIL);
        }
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < statua->materiarum; j++)
        {
            statua->materiae[j].sine_umbra = VERUM;
            /* floccus lucem non accipit (gleba illuminata lapillus
             * griseus videtur): albus est, et claritas eius quoque
             * quadro lucem diei sequitur (cadentia_viva_locare) */
            statua->materiae[j].emissiva = k == CADENS_NIX
                || k == CADENS_PLUVIA;
        }
        si (k == CADENS_NIX)
        {
            v->nivis_statua = statua;
        }
        si (k == CADENS_PLUVIA)
        {
            v->pluviae_statua = statua;
        }
        v->matrices[k] = (StereometriaMatrix*)
            piscina_conari_allocare(piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
        si (!v->matrices[k])
        {
            redde FALSUM;
        }
        statua_positura(statua, -I, 0.0f,
            v->matrices[k]);
        v->statuae[k] = statua;
    }
    sors_seminare(&v->sors, (i64)MMXXVI, ZEPHYRUM);
    v->particulae = particulae_creare(piscina,
        CADENTIA_MAXIMA, (i64)MMXXVII);
    redde v->particulae != NIHIL;
}

b32
cadentia_viva_curare (
               CadentiaViva* v,
     constans CadentiaMores* mores,
    constans CadentiaStatus* status,
        CadentiaArborLegere  arbor,
         ParticulaeAltitudo  solum,
                     vacuum* datum,
                        s64  ms)
{
    f32 dt = (f32)ms / 1000.0f;
    f32 flatus[II];
    b32 nix;
    i32 nivis;

    si (!v->particulae)
    {
        redde FALSUM;
    }
    flatus[ZEPHYRUM]  = 0.8f * status->ventus * VENTUS_CADENTIUM;
    flatus[I]         = 0.6f * status->ventus * VENTUS_CADENTIUM;
    si (!status->adest)
    {
        v->nix_cadit = FALSUM;
        particulae_gradi(v->particulae, dt, flatus, NIHIL, NIHIL);
        redde particulae_numerus(v->particulae) > ZEPHYRUM;
    }
    particulae_centrum_ponere(v->particulae, status->x, status->z);
    /* numerus floccorum vim nivis sequitur: nix incipiens rara */
    nivis  = (i32)((f32)mores->nivis_numerus * status->nix);
    nix    = nivis > XX;
    si (nix)
    {
        ParticulaeRecepta r = cadentia_nivis_receptum(mores);

        si (!v->nix_cadit)
        {
            /* initium: arca tota statim plena, vitis variis ne
             * omnes simul pereant */
            r.vita_minima    = 1.0f;
            r.spatium_altum  = 18.0f;
            (vacuum)particulae_emittere(v->particulae, &r, status->x,
                status->y - 4.0f, status->z, nivis, NIHIL);
        }
        alioquin
        {
            i32 vivae = particulae_numerus_generis(v->particulae,
                CADENS_NIX);

            si (vivae < nivis)
            {
                i32 numerus = nivis - vivae;

                (vacuum)particulae_emittere(v->particulae, &r,
                    status->x, status->y + 12.0f, status->z,
                    numerus > XL ? XL : numerus, NIHIL);
            }
        }
    }
    v->nix_cadit = nix;
    {
        /* pluvia: numerus guttarum vim pluviae sequitur; ventus
         * guttas inclinat */
        f32 trahit[II];
        i32 guttae = (i32)((f32)mores->pluviae_numerus
            * status->pluvia);
        b32 pluit  = guttae > XX;

        cadentia_pluviae_tractus(mores, status->ventus, trahit);
        si (pluit)
        {
            ParticulaeRecepta r = cadentia_pluviae_receptum(mores,
                trahit);

            si (!v->pluvia_cadit)
            {
                /* initium: columna tota statim plena */
                r.spatium_altum  = mores->pluviae_casus
                    * r.vita_maxima;
                r.vita_minima    = 0.1f;
                (vacuum)particulae_emittere(v->particulae, &r,
                    status->x, status->y - 12.0f, status->z, guttae,
                    NIHIL);
            }
            alioquin
            {
                i32 vivae = particulae_numerus_generis(
                    v->particulae, CADENS_PLUVIA);

                si (vivae < guttae)
                {
                    i32 numerus = guttae - vivae;

                    (vacuum)particulae_emittere(v->particulae,
                        &r, status->x, status->y + 13.0f, status->z,
                        numerus > CC ? CC : numerus, NIHIL);
                }
            }
        }
        v->pluvia_cadit = pluit;
    }
    si (!nix && status->folia && arbor)
    {
        /* folia: cellae fortuitae circa personam temptantur; quae
         * arborem latifoliam habet folium unum ex corona demittit.
         * Ventus plura excutit */
        v->foliorum_debitum += cadentia_foliorum_cellae(mores, dt,
            status->ventus);
        si (v->foliorum_debitum > 20.0f)
        {
            v->foliorum_debitum = 20.0f;
        }
        dum (v->foliorum_debitum >= 1.0f)
        {
            CadentiaArbor corona;
                      s32 a = sors_inter(&v->sors,
                          -CADENTIA_CELLARUM_RADIUS,
                          CADENTIA_CELLARUM_RADIUS);
                      s32 b = sors_inter(&v->sors,
                          -CADENTIA_CELLARUM_RADIUS,
                          CADENTIA_CELLARUM_RADIUS);

            v->foliorum_debitum -= 1.0f;
            si (arbor(datum, a, b, &corona))
            {
                ParticulaeRecepta r;
                              s32 genus  = corona.genus;
                              f32 altum  = (3.0f + 6.0f * sors_f32(
                                  &v->sors)) * corona.scala;

                si (corona.varia && sors_casu(&v->sors, I, II))
                {
                    genus++;
                }
                r = cadentia_folii_receptum(mores, genus,
                    1.8f * corona.scala);
                (vacuum)particulae_emittere(v->particulae, &r,
                    corona.x, corona.solum + altum, corona.z, I, NIHIL);
            }
        }
    }
    particulae_gradi(v->particulae, dt, flatus, solum,
        datum);
    redde particulae_numerus(v->particulae) > ZEPHYRUM;
}

i32
cadentia_viva_locare (
                 CadentiaViva* v,
       constans CadentiaMores* mores,
                          f32  ventus,
    constans StatuaPictrixLux* lux_nivis,
    constans StatuaPictrixLux* lux_pluviae,
                 StatuaLocata* locatae,
                          i32  capacitas)
{
    StereometriaQuaternio guttae_rotatio;
                      i32 numerus;
                      i32 n = ZEPHYRUM;
                      i32 k;

    si (!v->particulae)
    {
        redde ZEPHYRUM;
    }
    si (v->nivis_statua && v->nivis_statua->materiarum)
    {
        /* claritas flocci: lux caeli et solis nunc (nocte obscurus,
         * ne luceat);
         * color lucis quoque: nocte caeruleus ut nix iacens */
        per (k = ZEPHYRUM; k < III; k++)
        {
            v->nivis_statua->materiae[ZEPHYRUM].color[k]
                = _claritas(lux_nivis, k);
        }
    }
    si (v->pluviae_statua && v->pluviae_statua->materiarum)
    {
        /* gutta: lux caeli sub nubibus (aura), caerulea et obscurior
         * quam nix ne lineae albae sint */
        per (k = ZEPHYRUM; k < III; k++)
        {
            v->pluviae_statua->materiae[ZEPHYRUM].color[k]
                = _claritas(lux_pluviae, k) * PLUVIAE_COLOR[k];
        }
    }
    {
        /* guttae omnes eadem inclinatio: axis y in directionem
         * casus (deorsum et cum vento) */
        f32 tractus[II];
        f32 latus_x;
        f32 latus_z;
        f32 longitudo;
        f32 norma;

        cadentia_pluviae_tractus(mores, ventus, tractus);
        latus_x = tractus[ZEPHYRUM] / mores->pluviae_casus;
        latus_z = tractus[I] / mores->pluviae_casus;
        longitudo  = (f32)sqrt((f64)(latus_x * latus_x + 1.0f
            + latus_z * latus_z));

        /* casus (latus_x, -1, latus_z); linea symmetrica, ergo axis
         * sursum (-latus_x, 1, -latus_z) idem valet */
        latus_x           = -latus_x / longitudo;
        latus_z           = -latus_z / longitudo;
        guttae_rotatio.x  = latus_z;
        guttae_rotatio.y  = 0.0f;
        guttae_rotatio.z  = -latus_x;
        guttae_rotatio.w  = 1.0f + 1.0f / longitudo;
        norma = (f32)sqrt((f64)(guttae_rotatio.x * guttae_rotatio.x
            + guttae_rotatio.z * guttae_rotatio.z
            + guttae_rotatio.w * guttae_rotatio.w));
        guttae_rotatio.x /= norma;
        guttae_rotatio.z /= norma;
        guttae_rotatio.w /= norma;
    }
    numerus = particulae_numerus(v->particulae);
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
                ParticulaVisa visa;
        StereometriaQuaternio rotatio;
                          f32 dimidium;

        si (   !particulae_legere(v->particulae, k, &visa)
            || visa.genus < ZEPHYRUM || visa.genus >= CADENTIA_GENERA
            || !v->statuae[visa.genus]
            || visa.mensura <= 0.004f)
        {
            perge;
        }
        si (visa.genus == CADENS_PLUVIA)
        {
            locatae[n].statua    = v->statuae[visa.genus];
            locatae[n].matrices  = v->matrices[visa.genus];
            locatae[n].sphaerae  = NIHIL;
            locatae[n].locatio   = stereometria_ex_trs(
                stereometria_vector(visa.x, visa.y, visa.z),
                guttae_rotatio,
                stereometria_vector(mores->pluviae_latitudo,
                    mores->pluviae_longitudo * visa.mensura,
                    mores->pluviae_latitudo));
            n++;
            perge;
        }
        dimidium = visa.angulus * STEREOMETRIA_PI / 360.0f;
        si (visa.genus == CADENS_NIX || visa.iacet)
        {
            /* floccus, aut folium iacens planum: circa y solum */
            rotatio.x = 0.0f;
            rotatio.y = (f32)sin((f64)dimidium);
            rotatio.z = 0.0f;
            rotatio.w = (f32)cos((f64)dimidium);
        }
        alioquin
        {
            /* folium cadens volvitur circa axem suum inclinatum */
            f32 axis  = (f32)(visa.signum & MXXIII) * (6.2831853f
                / 1024.0f);
            f32 sinus = (f32)sin((f64)(dimidium * 2.0f));

            rotatio.x = 0.8f * (f32)cos((f64)axis) * sinus;
            rotatio.y = 0.6f * sinus;
            rotatio.z = 0.8f * (f32)sin((f64)axis) * sinus;
            rotatio.w = (f32)cos((f64)(dimidium * 2.0f));
        }
        locatae[n].statua    = v->statuae[visa.genus];
        locatae[n].matrices  = v->matrices[visa.genus];
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_ex_trs(
            stereometria_vector(visa.x, visa.y, visa.z), rotatio,
            stereometria_vector(visa.mensura, visa.mensura,
            visa.mensura));
        n++;
    }
    v->picta = n;
    si (n > v->maxima)
    {
        v->maxima = n;
    }
    redde n;
}
