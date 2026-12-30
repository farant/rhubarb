/* probatio_solidum.c - solidum in craticula: creatio, unio, ablatio
 * et sulcus, attritio, fulcrum, reticulum clausum. */

#include "latina.h"
#include "credo.h"
#include "solidum.h"
#include <stdio.h>
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_solidum",
        (memoriae_index)IV * MXXIV * MXXIV);
}

/* cubus semilatere h circa originem */
interior vacuum
_cubus (
    PolyhedrumPlanum* plana,
                 f32  h)
{
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 s = (k & I) ? 1.0f : -1.0f;

        plana[k].normalis = stereometria_vector(
            k / II == ZEPHYRUM ? s : 0.0f, k / II == I ? s : 0.0f,
            k / II == II ? s : 0.0f);
        plana[k].distantia = h;
    }
}

/* tabula |x| <= h */
interior vacuum
_tabula (
    PolyhedrumPlanum* plana,
                 f32  h)
{
    plana[ZEPHYRUM].normalis   = stereometria_vector(1.0f, 0.0f, 0.0f);
    plana[ZEPHYRUM].distantia  = h;
    plana[I].normalis          = stereometria_vector(-1.0f, 0.0f, 0.0f);
    plana[I].distantia         = h;
}

/* craticula XXXII punctorum per latus, gradu 0.25, a -4 */
interior Solidum*
_craticula (
    Piscina* piscina)
{
    redde solidum_creare(piscina, XXXII, XXXII, XXXII, 0.25f,
        stereometria_vector(-4.0f, -4.0f, -4.0f));
}

interior StereometriaVector
_nullus (vacuum)
{
    redde stereometria_vector(0.0f, 0.0f, 0.0f);
}

/* volumen SIGNATUM reticuli: positivum si normales extra spectant */
interior f32
_volumen (
    constans StereometriaVector* anguli,
                            i32  triangula)
{
    f32 summa = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < triangula; k++)
    {
        summa += stereometria_productum(anguli[k * III],
            stereometria_crux(anguli[k * III + I],
                anguli[k * III + II]));
    }
    redde summa / 6.0f;
}

/* longitudo summae vectorum areae (reticulum clausum: 0) */
interior f32
_apertura (
    constans StereometriaVector* anguli,
                            i32  triangula)
{
    StereometriaVector summa = _nullus();
                   i32 k;

    per (k = ZEPHYRUM; k < triangula; k++)
    {
        summa = stereometria_addere(summa, stereometria_crux(
            stereometria_subtrahere(anguli[k * III + I],
                anguli[k * III]),
            stereometria_subtrahere(anguli[k * III + II],
                anguli[k * III])));
    }
    redde stereometria_longitudo(summa) * 0.5f;
}

interior f32
_volumen_solidi (
    constans Solidum* s,
             Piscina* piscina)
{
    StereometriaVector* anguli;
                   i32  triangula;

    si (!solidum_reticulum(s, piscina, &anguli, &triangula))
    {
        redde -1.0f;
    }
    redde _volumen(anguli, triangula);
}

interior vacuum
_sectio_creatio (
    CredoContextus* c)
{
               Piscina* piscina = _piscina();
               Solidum* s;
    StereometriaVector  p;

    (vacuum)c;
    CREDO_VERUM (solidum_creare(NIHIL, IV, IV, IV, 1.0f, _nullus())
        == NIHIL);
    CREDO_VERUM (solidum_creare(piscina, I, IV, IV, 1.0f, _nullus())
        == NIHIL);
    CREDO_VERUM (solidum_creare(piscina, IV, IV, IV, 0.0f, _nullus())
        == NIHIL);
    CREDO_VERUM (solidum_creare(piscina, MMM, MMM, IV, 1.0f,
        _nullus()) == NIHIL);
    s = solidum_creare(piscina, IV, V, VI, 0.5f,
        stereometria_vector(1.0f, 2.0f, 3.0f));
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_S32 (s->lata, IV);
    CREDO_AEQUALIS_S32 (s->alta, V);
    CREDO_AEQUALIS_S32 (s->longa, VI);
    CREDO_F32_PROXIMUS (solidum_valor(s, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM), SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(s, III, IV, V), SOLIDUM_EXTRA,
        0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(s, IV, ZEPHYRUM, ZEPHYRUM),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(s, ZEPHYRUM, -I, ZEPHYRUM),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(NIHIL, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM), SOLIDUM_EXTRA, 0.5f);
    p = solidum_locus(s, I, II, III);
    CREDO_F32_PROXIMUS (p.x, 1.5f, 0.0001f);
    CREDO_F32_PROXIMUS (p.y, 3.0f, 0.0001f);
    CREDO_F32_PROXIMUS (p.z, 4.5f, 0.0001f);
    CREDO_F32_PROXIMUS (solidum_legere(NIHIL, p), SOLIDUM_EXTRA, 0.5f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_unio (
    CredoContextus* c)
{
               Piscina* piscina  = _piscina();
               Solidum* s        = _craticula(piscina);
               Solidum* alter    = _craticula(piscina);
      PolyhedrumPlanum  plana[VI];
    StereometriaVector* anguli;
                   i32  triangula;
                   f32  fulcrum;
                   i32  i;
                   s32  discordes = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL && alter != NIHIL);
    /* solidum vacuum: reticulum vacuum, fulcrum nullum */
    CREDO_VERUM (solidum_reticulum(s, piscina, &anguli, &triangula));
    CREDO_AEQUALIS_I32 (triangula, ZEPHYRUM);
    CREDO_FALSUM (solidum_fulcrum(s, stereometria_vector(1.0f, 0.0f,
        0.0f), &fulcrum));
    CREDO_FALSUM (solidum_reticulum(NIHIL, piscina, &anguli,
        &triangula));
    CREDO_FALSUM (solidum_reticulum(s, NIHIL, &anguli, &triangula));
    CREDO_FALSUM (solidum_reticulum(s, piscina, NIHIL, &triangula));
    CREDO_FALSUM (solidum_reticulum(s, piscina, &anguli, NIHIL));

    /* argumenta prava nihil mutant */
    _cubus(plana, 1.1f);
    solidum_addere(NIHIL, plana, VI, _nullus(), 0.0f);
    solidum_addere(s, NIHIL, VI, _nullus(), 0.0f);
    solidum_addere(s, plana, ZEPHYRUM, _nullus(), 0.0f);
    CREDO_F32_PROXIMUS (solidum_valor(s, XVI, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);

    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    /* punctum (XVI, XVI, XVI) origo est */
    CREDO_F32_PROXIMUS (solidum_valor(s, XVI, XVI, XVI), -1.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(s, XXIV, XVI, XVI), 0.9f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(s, XVI, XII, XVI), -0.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(0.6f,
        0.1f, 0.05f)), -0.5f, 0.0001f);
    /* extra craticulam ad marginem cogitur */
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(-9.0f,
        0.0f, 0.0f)), 2.9f, 0.0001f);
    /* fulcrum: punctum interius ultimum secundum x est 1.0 */
    CREDO_VERUM (solidum_fulcrum(s, stereometria_vector(1.0f, 0.0f,
        0.0f), &fulcrum));
    CREDO_F32_PROXIMUS (fulcrum, 1.0f, 0.0001f);
    CREDO_VERUM (solidum_fulcrum(s, stereometria_vector(0.0f, -1.0f,
        0.0f), &fulcrum));
    CREDO_F32_PROXIMUS (fulcrum, 1.0f, 0.0001f);
    CREDO_FALSUM (solidum_fulcrum(NIHIL, stereometria_vector(1.0f,
        0.0f, 0.0f), &fulcrum));

    /* RETICULUM: clausum, extra versum, volumen cubi 10.648 (costae
     * paulum hebetes: vertex unus per cellam) */
    CREDO_VERUM (solidum_reticulum(s, piscina, &anguli, &triangula));
    CREDO_VERUM (triangula > C);
    CREDO_VERUM (_apertura(anguli, triangula) < 0.001f);
    CREDO_VERUM (_volumen(anguli, triangula) > 10.648f * 0.94f);
    CREDO_VERUM (_volumen(anguli, triangula) < 10.648f * 1.001f);
    /* omnes vertices in superficie cubi aut vix intra */
    per (i = ZEPHYRUM; i < triangula * III; i++)
    {
        f32 m = anguli[i].x < 0.0f ? -anguli[i].x : anguli[i].x;
        f32 y = anguli[i].y < 0.0f ? -anguli[i].y : anguli[i].y;
        f32 z = anguli[i].z < 0.0f ? -anguli[i].z : anguli[i].z;

        m = y > m ? y : m;
        m = z > m ? z : m;
        si (m > 1.101f || m < 0.85f)
        {
            discordes++;
        }
    }
    CREDO_AEQUALIS_S32 (discordes, ZEPHYRUM);

    /* unio intra radium: prope solidum idem; longe nihil mutatum */
    solidum_addere(alter, plana, VI, _nullus(), 2.5f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI), -1.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XXIV, XVI, XVI), 0.9f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, I, I, I), SOLIDUM_EXTRA,
        0.5f);
    CREDO_F32_PROXIMUS (_volumen_solidi(alter, piscina),
        _volumen(anguli, triangula), 0.0001f);
    /* radius qui craticulam non tangit: nihil */
    alter = _craticula(piscina);
    solidum_addere(alter, plana, VI, stereometria_vector(50.0f, 0.0f,
        0.0f), 2.0f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);
    solidum_addere(alter, plana, VI, stereometria_vector(-50.0f,
        0.0f, 0.0f), 2.0f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);

    /* unio in capsa: intra capsam (fines inclusi) idem ac unio
     * tota; extra capsam nihil mutatum */
    alter = _craticula(piscina);
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(-1.5f, -1.5f, -1.5f),
        stereometria_vector(1.5f, 1.5f, 1.5f));
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI), -1.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XXII, XVI, XVI), 0.4f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, X, XVI, XVI), 0.4f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XXII, XVI), 0.4f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, X), 0.4f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XXIII, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, IX, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XXIII, XVI),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, IX),
        SOLIDUM_EXTRA, 0.5f);
    CREDO_F32_PROXIMUS (_volumen_solidi(alter, piscina),
        _volumen(anguli, triangula), 0.0001f);
    {
        /* capsa cum margine trium graduum: reticulum ACUTUM idem ad
         * octetum ac unionis totius */
        StereometriaVector* toti;
        StereometriaVector* arti;
                       i32  totorum;
                       i32  artorum;

        alter = _craticula(piscina);
        solidum_addere_in_capsa(alter, plana, VI,
            stereometria_vector(-1.85f, -1.85f, -1.85f),
            stereometria_vector(1.85f, 1.85f, 1.85f));
        CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 1.0f, &toti,
            &totorum));
        CREDO_VERUM (solidum_reticulum_acutum(alter, piscina, 1.0f,
            &arti, &artorum));
        CREDO_MAIOR_I32 (totorum, C);
        CREDO_AEQUALIS_I32 (artorum, totorum);
        CREDO_VERUM (artorum == totorum && memcmp(toti, arti,
            (memoriae_index)totorum * III
            * magnitudo(StereometriaVector)) == ZEPHYRUM);
    }
    {
        /* plana plura quam ordo unionis capit (cubus ter dictus):
         * via generalis, valores iidem */
        PolyhedrumPlanum  multa[XVIII];
                 Solidum* multus        = _craticula(piscina);
                     s32  discrepantia  = ZEPHYRUM;
                     s32  x;
                     s32  y;
                     s32  z;

        CREDO_NECESSE (multus != NIHIL);
        per (x = ZEPHYRUM; x < XVIII; x++)
        {
            multa[x] = plana[x % VI];
        }
        solidum_addere(multus, multa, XVIII, _nullus(), 0.0f);
        per (z = ZEPHYRUM; z < XXXII; z++)
        {
            per (y = ZEPHYRUM; y < XXXII; y++)
            {
                per (x = ZEPHYRUM; x < XXXII; x++)
                {
                    si (solidum_valor(multus, x, y, z)
                        != solidum_valor(s, x, y, z))
                    {
                        discrepantia++;
                    }
                }
            }
        }
        CREDO_AEQUALIS_S32 (discrepantia, ZEPHYRUM);
    }
    /* unio iterata in capsa minimum servat (nihil mutat) */
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(-4.0f, -4.0f, -4.0f),
        stereometria_vector(4.0f, 4.0f, 4.0f));
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI), -1.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XXIV, XVI, XVI), 0.9f,
        0.0001f);
    /* capsa inversa, capsa extra craticulam, argumenta prava: nihil */
    alter = _craticula(piscina);
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(1.5f, -1.5f, -1.5f),
        stereometria_vector(-1.5f, 1.5f, 1.5f));
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(40.0f, -1.5f, -1.5f),
        stereometria_vector(50.0f, 1.5f, 1.5f));
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(-50.0f, -1.5f, -1.5f),
        stereometria_vector(-40.0f, 1.5f, 1.5f));
    solidum_addere_in_capsa(alter, plana, VI,
        stereometria_vector(0.05f, 0.05f, 0.05f),
        stereometria_vector(0.2f, 0.2f, 0.2f));
    solidum_addere_in_capsa(NIHIL, plana, VI, _nullus(), _nullus());
    solidum_addere_in_capsa(alter, NIHIL, VI, _nullus(), _nullus());
    solidum_addere_in_capsa(alter, plana, ZEPHYRUM, _nullus(),
        _nullus());
    {
        s32 mutata = ZEPHYRUM;
        s32 x;
        s32 y;
        s32 z;

        per (z = ZEPHYRUM; z < XXXII; z++)
        {
            per (y = ZEPHYRUM; y < XXXII; y++)
            {
                per (x = ZEPHYRUM; x < XXXII; x++)
                {
                    si (solidum_valor(alter, x, y, z)
                        < SOLIDUM_EXTRA - 0.5f)
                    {
                        mutata++;
                    }
                }
            }
        }
        CREDO_AEQUALIS_S32 (mutata, ZEPHYRUM);
    }
    /* capsa quae punctum unum tenet: punctum illud solum */
    solidum_addere_in_capsa(alter, plana, VI, _nullus(), _nullus());
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVI, XVI, XVI), -1.1f,
        0.0001f);
    CREDO_F32_PROXIMUS (solidum_valor(alter, XVII, XVI, XVI),
        SOLIDUM_EXTRA, 0.5f);

    /* duo cubi qui se superant unum solidum faciunt: volumen
     * unionis, medium profunde intus */
    alter = _craticula(piscina);
    _cubus(plana, 1.0f);
    plana[ZEPHYRUM].distantia  = 2.0f;   /* -x: ad -2 */
    plana[I].distantia         = 0.5f;   /* +x: ad 0.5 */
    solidum_addere(alter, plana, VI, _nullus(), 0.0f);
    plana[ZEPHYRUM].distantia  = 0.5f;
    plana[I].distantia         = 2.0f;
    solidum_addere(alter, plana, VI, _nullus(), 0.0f);
    CREDO_VERUM (solidum_valor(alter, XVI, XVI, XVI) < -0.4f);
    CREDO_VERUM (_volumen_solidi(alter, piscina) > 16.0f * 0.90f);
    CREDO_VERUM (_volumen_solidi(alter, piscina) < 16.0f * 1.001f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_ablatio (
    CredoContextus* c)
{
             Piscina* piscina  = _piscina();
             Solidum* s        = _craticula(piscina);
             Solidum* sulcus   = _craticula(piscina);
    PolyhedrumPlanum  plana[VI];
    PolyhedrumPlanum  tabula[II];
                 f32  plenum;
                 f32  sectum;
                 f32  sulcatum;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL && sulcus != NIHIL);
    _cubus(plana, 1.6f);
    _tabula(tabula, 0.4f);
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    solidum_addere(sulcus, plana, VI, _nullus(), 0.0f);
    plenum = _volumen_solidi(s, piscina);

    /* tabula tota ablata: quarta pars voluminis perit, medium
     * vacuum, latera manent */
    solidum_demere(s, tabula, II, _nullus(), 0.0f, 0.0f);
    sectum = _volumen_solidi(s, piscina);
    CREDO_VERUM (sectum < plenum * 0.80f && sectum > plenum * 0.70f);
    CREDO_VERUM (solidum_valor(s, XVI, XVI, XVI) > 0.0f);
    CREDO_VERUM (solidum_valor(s, XX, XVI, XVI) < 0.0f);
    CREDO_VERUM (solidum_valor(s, XII, XVI, XVI) < 0.0f);

    /* SULCUS profundus 0.5: prope superficiem apertus, in medio
     * solidum manet */
    solidum_demere(sulcus, tabula, II, _nullus(), 0.0f, 0.5f);
    sulcatum = _volumen_solidi(sulcus, piscina);
    CREDO_VERUM (sulcatum < plenum * 0.97f);
    CREDO_VERUM (sulcatum > sectum * 1.1f);
    CREDO_VERUM (solidum_valor(sulcus, XVI, XVI, XVI) < 0.0f);
    CREDO_VERUM (solidum_legere(sulcus, stereometria_vector(0.0f,
        1.4f, 0.0f)) > 0.0f);
    CREDO_VERUM (solidum_legere(sulcus, stereometria_vector(0.0f,
        0.9f, 0.0f)) < 0.0f);
    CREDO_VERUM (solidum_legere(sulcus, stereometria_vector(1.0f,
        1.4f, 0.0f)) < 0.0f);
    /* argumenta prava */
    solidum_demere(NIHIL, tabula, II, _nullus(), 0.0f, 0.0f);
    solidum_demere(sulcus, NIHIL, II, _nullus(), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS (_volumen_solidi(sulcus, piscina), sulcatum,
        0.0001f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_attritio (
    CredoContextus* c)
{
             Piscina* piscina  = _piscina();
             Solidum* s        = _craticula(piscina);
             Solidum* magis    = _craticula(piscina);
             Solidum* summus   = _craticula(piscina);
    PolyhedrumPlanum  plana[VI];
    PolyhedrumPlanum  tabula[II];
                 f32  plenum;
                 f32  attritum;
                 f32  ante;
                 s32  i;
                 s32  j;
                 s32  k;
                 s32  aucta = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL && magis != NIHIL && summus != NIHIL);
    CREDO_FALSUM (solidum_atterere(NIHIL, 1.0f, 1.0f));
    _cubus(plana, 2.5f);
    _tabula(tabula, 0.25f);
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    solidum_demere(s, tabula, II, _nullus(), 0.0f, 0.5f);
    solidum_addere(magis, plana, VI, _nullus(), 0.0f);
    solidum_demere(magis, tabula, II, _nullus(), 0.0f, 0.5f);
    solidum_addere(summus, plana, VI, _nullus(), 0.0f);
    plenum = _volumen_solidi(s, piscina);

    /* radii infra gradum dimidium: nihil */
    CREDO_VERUM (solidum_atterere(s, 0.1f, 0.0f));
    CREDO_F32_PROXIMUS (_volumen_solidi(s, piscina), plenum, 0.0001f);

    ante = solidum_legere(s, stereometria_vector(2.3f, 2.3f, 2.3f));
    CREDO_VERUM (ante < 0.0f);
    CREDO_VERUM (solidum_atterere(s, 0.5f, 0.5f));
    attritum = _volumen_solidi(s, piscina);
    CREDO_VERUM (attritum < plenum * 0.99f);
    CREDO_VERUM (attritum > plenum * 0.78f);
    /* facies plana in medio non recedit */
    CREDO_VERUM (solidum_legere(s, stereometria_vector(2.4f, 0.8f,
        0.0f)) < 0.0f);
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(2.5f,
        0.75f, 0.0f)), 0.0f, 0.06f);
    /* declivitas campi in facie plana servatur: cella una intus
     * valor adhuc -0.25 */
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(2.25f,
        0.75f, 0.0f)), -0.25f, 0.03f);
    /* angulus et costa recedunt, angulus magis */
    CREDO_VERUM (solidum_legere(s, stereometria_vector(2.3f, 2.3f,
        2.3f)) > 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(2.4f, 2.4f,
        0.75f)) > 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(2.3f, 2.3f,
        2.3f)) > solidum_legere(s, stereometria_vector(2.3f, 2.3f,
        0.75f)));
    /* sulcus manet apertus, medium solidum */
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.0f, 2.4f,
        0.75f)) > 0.0f);
    CREDO_VERUM (solidum_valor(s, XVI, XVI, XVI) < 0.0f);
    /* reticulum adhuc clausum */
    {
        StereometriaVector* anguli;
                       i32  triangula;

        CREDO_VERUM (solidum_reticulum(s, piscina, &anguli,
            &triangula));
        CREDO_VERUM (_apertura(anguli, triangula) < 0.001f);
    }

    /* NUMQUAM ADDIT: nullus valor minuitur; radius maior plus
     * aufert */
    {
        Solidum* prior = _craticula(piscina);

        CREDO_NECESSE (prior != NIHIL);
        solidum_addere(prior, plana, VI, _nullus(), 0.0f);
        solidum_demere(prior, tabula, II, _nullus(), 0.0f, 0.5f);
        CREDO_VERUM (solidum_atterere(magis, 1.25f, 1.25f));
        per (k = ZEPHYRUM; k < XXXII; k++)
        {
            per (j = ZEPHYRUM; j < XXXII; j++)
            {
                per (i = ZEPHYRUM; i < XXXII; i++)
                {
                    si (solidum_valor(magis, i, j, k)
                        < solidum_valor(prior, i, j, k) - 0.0001f)
                    {
                        aucta++;
                    }
                }
            }
        }
    }
    CREDO_AEQUALIS_S32 (aucta, ZEPHYRUM);
    CREDO_VERUM (_volumen_solidi(magis, piscina) < attritum * 0.97f);

    /* radius ad summum solum: angulus superior magis recedit quam
     * inferior */
    CREDO_VERUM (solidum_atterere(summus, 0.0f, 1.5f));
    CREDO_VERUM (solidum_legere(summus, stereometria_vector(2.3f,
        2.3f, 2.3f)) > solidum_legere(summus, stereometria_vector(
        2.3f, -2.3f, 2.3f)) + 0.05f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_margo (
    CredoContextus* c)
{
               Piscina* piscina  = _piscina();
               Solidum* s        = _craticula(piscina);
      PolyhedrumPlanum  plana[VI];
    StereometriaVector* anguli;
                   i32  triangula;
                   i32  k;
                   f32  imum = 0.0f;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL);
    /* solidum quod infra craticulam exit: reticulum ibi apertum,
     * nulla facies in margine */
    _cubus(plana, 1.5f);
    plana[II].distantia = 50.0f;   /* -y: longe infra */
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    CREDO_VERUM (solidum_reticulum(s, piscina, &anguli, &triangula));
    CREDO_VERUM (triangula > C);
    CREDO_VERUM (_apertura(anguli, triangula) > 8.0f);
    per (k = ZEPHYRUM; k < triangula * III; k++)
    {
        si (anguli[k].y < imum)
        {
            imum = anguli[k].y;
        }
    }
    CREDO_VERUM (imum > -4.0f && imum < -3.5f);
    /* solidum cuius facies in cella ULTIMA craticulae iacent (ad
     * 3.6; margo 3.75): reticulum ibi quoque clausum */
    {
        Solidum* extremum = _craticula(piscina);

        CREDO_NECESSE (extremum != NIHIL);
        _cubus(plana, 3.6f);
        plana[ZEPHYRUM].distantia  = 1.0f;
        plana[II].distantia        = 1.0f;
        plana[IV].distantia        = 1.0f;
        solidum_addere(extremum, plana, VI, _nullus(), 0.0f);
        CREDO_VERUM (solidum_reticulum(extremum, piscina, &anguli,
            &triangula));
        CREDO_VERUM (triangula > C);
        CREDO_VERUM (_apertura(anguli, triangula) < 0.001f);
    }
    /* attritio marginem repetit: latus prope imum non recedit */
    CREDO_VERUM (solidum_atterere(s, 0.5f, 0.5f));
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(1.5f,
        -3.9f, 0.0f)), 0.0f, 0.06f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_rima (
    CredoContextus* c)
{
             Piscina* piscina  = _piscina();
             Solidum* s        = _craticula(piscina);
             Solidum* varia    = _craticula(piscina);
    PolyhedrumPlanum  plana[VI];
                 f32  plenum;
                 f32  rimatum;
                 s32  k;
                 s32  apertae = ZEPHYRUM;
                 s32  clausae = ZEPHYRUM;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL && varia != NIHIL);
    _cubus(plana, 2.5f);
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    solidum_addere(varia, plana, VI, _nullus(), 0.0f);
    plenum = _volumen_solidi(s, piscina);
    /* argumenta prava nihil mutant */
    solidum_sulcare(NIHIL, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f, 1.0f, 1.5f, 0.0f, 2.0f, I);
    solidum_sulcare(s, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f,
        0.0f, 1.5f, 0.0f, 2.0f, I);
    solidum_sulcare(s, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f,
        1.0f, 0.0f, 0.0f, 2.0f, I);
    solidum_sulcare(s, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f,
        1.0f, 1.5f, 0.0f, 0.0f, I);
    CREDO_F32_PROXIMUS (_volumen_solidi(s, piscina), plenum, 0.0001f);

    /* RIMA in plano x = 0.1, lata I in ore, profunda 1.5, sine
     * variatione: in ore aperta, deorsum coit, medium solidum */
    solidum_sulcare(s, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f,
        1.0f, 1.5f, 0.0f, 2.0f, I);
    rimatum = _volumen_solidi(s, piscina);
    CREDO_VERUM (rimatum < plenum * 0.99f);
    CREDO_VERUM (rimatum > plenum * 0.85f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.1f, 2.4f,
        0.0f)) > 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.5f, 2.4f,
        0.0f)) > 0.0f);
    /* ad dimidiam profunditatem dimidia latitudo: 0.4 a plano iam
     * solidum, in plano ipso adhuc apertum */
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.5f, 1.75f,
        0.0f)) < 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.1f, 1.75f,
        0.0f)) > 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.1f, 0.75f,
        0.0f)) < 0.0f);
    CREDO_VERUM (solidum_valor(s, XVI, XVI, XVI) < 0.0f);
    /* longe a plano nihil */
    CREDO_F32_PROXIMUS (solidum_legere(s, stereometria_vector(1.5f,
        2.25f, 0.0f)), -0.25f, 0.0001f);

    /* VARIATIO plena: secundum longum rima alibi aperta, alibi
     * clausa */
    solidum_sulcare(varia, NIHIL, stereometria_vector(1.0f, 0.0f, 0.0f),
        0.1f, 1.0f, 1.5f, 1.0f, 1.0f, VII);
    per (k = VIII; k < XXV; k++)
    {
        /* in summo cubi, cella una sub superficie, secundum z */
        si (solidum_legere(varia, stereometria_vector(0.1f, 2.3f,
            -4.0f + (f32)k * 0.25f)) > 0.0f)
        {
            apertae++;
        }
        alioquin
        {
            clausae++;
        }
    }
    CREDO_VERUM (apertae > II);
    CREDO_VERUM (clausae > ZEPHYRUM);
    /* rima tenuissima (dimidia latitudo infra tertiam cellae)
     * nihil incidit, etiam in punctis plani ipsius */
    plenum = _volumen_solidi(varia, piscina);
    solidum_sulcare(varia, NIHIL, stereometria_vector(0.0f, 0.0f,
        1.0f), 0.0f, 0.15f, 1.5f, 0.0f, 2.0f, I);
    CREDO_F32_PROXIMUS (_volumen_solidi(varia, piscina), plenum,
        0.0001f);

    /* RIMA ALTERA trans priorem: sine corpore a pariete prioris
     * mensurat et sub ea serpit; cum corpore integro (exemplar ante
     * rimas) profunditas a superficie vera manet */
    {
        Solidum* serpens  = _craticula(piscina);
        Solidum* recta    = _craticula(piscina);
        Solidum* corpus;

        CREDO_NECESSE (serpens != NIHIL && recta != NIHIL);
        CREDO_VERUM (solidum_duplicare(NIHIL, piscina) == NIHIL);
        CREDO_VERUM (solidum_duplicare(recta, NIHIL) == NIHIL);
        solidum_addere(serpens, plana, VI, _nullus(), 0.0f);
        solidum_addere(recta, plana, VI, _nullus(), 0.0f);
        corpus = solidum_duplicare(recta, piscina);
        CREDO_NECESSE (corpus != NIHIL);
        CREDO_F32_PROXIMUS (solidum_valor(corpus, XVI, XVI, XVI),
            -2.5f, 0.0001f);
        /* prior: erecta in x = 0.1, a summo 2.5 profunda; altera:
         * iacens in y = 1.3 (1.2 sub summo), lata I, profunda I:
         * a summo non attingitur */
        solidum_sulcare(serpens, NIHIL, stereometria_vector(1.0f,
            0.0f, 0.0f), 0.1f, 1.0f, 2.5f, 0.0f, 2.0f, I);
        solidum_sulcare(serpens, NIHIL, stereometria_vector(0.0f,
            1.0f, 0.0f), 1.3f, 1.0f, 1.0f, 0.0f, 2.0f, I);
        solidum_sulcare(recta, corpus, stereometria_vector(1.0f,
            0.0f, 0.0f), 0.1f, 1.0f, 2.5f, 0.0f, 2.0f, I);
        solidum_sulcare(recta, corpus, stereometria_vector(0.0f,
            1.0f, 0.0f), 1.3f, 1.0f, 1.0f, 0.0f, 2.0f, I);
        /* I a pariete rimae prioris, in plano alterius, in medio
         * cubi (2.5 a lateribus): serpens ibi aperta, recta solida */
        CREDO_VERUM (solidum_legere(serpens, stereometria_vector(
            0.85f, 1.3f, 0.0f)) > 0.0f);
        CREDO_VERUM (solidum_legere(recta, stereometria_vector(0.85f,
            1.3f, 0.0f)) < 0.0f);
        /* corpus mensurae alterius: nihil fit */
        corpus = solidum_creare(piscina, VIII, VIII, VIII, 0.25f,
            _nullus());
        CREDO_NECESSE (corpus != NIHIL);
        rimatum = _volumen_solidi(recta, piscina);
        solidum_sulcare(recta, corpus, stereometria_vector(0.0f,
            0.0f, 1.0f), 0.0f, 1.0f, 2.0f, 0.0f, 2.0f, I);
        CREDO_F32_PROXIMUS (_volumen_solidi(recta, piscina), rimatum,
            0.0001f);
    }
    piscina_destruere(piscina);
}

/* maximum n . p super vertices reticuli */
interior f32
_culmen (
    constans StereometriaVector* anguli,
                            i32  triangula,
             StereometriaVector  directio)
{
    f32 maximum = -1.0e9f;
    i32 k;

    per (k = ZEPHYRUM; k < triangula * III; k++)
    {
        f32 d = stereometria_productum(anguli[k], directio);

        maximum = d > maximum ? d : maximum;
    }
    redde maximum;
}

/* RETICULUM ACUTUM: vertex cellae in acie solidi sedet. Cubus
 * dimidii lateris 1.1 (facies inter puncta craticulae): angulus
 * verus (1.1, 1.1, 1.1), volumen 10.648. Octaedrum |x| + |y| + |z|
 * <= 1.2 * radix(3): facies obliquae, apex (2.078, 0, 0), volumen
 * 11.972 */
interior vacuum
_sectio_acies (
    CredoContextus* c)
{
               Piscina* piscina  = _piscina();
               Solidum* s        = _craticula(piscina);
               Solidum* alter    = _craticula(piscina);
      PolyhedrumPlanum  plana[VIII];
    StereometriaVector* hebetes;
    StereometriaVector* acuti;
    StereometriaVector* tertii;
                   i32  triangula;
                   i32  numerus;
                   i32  k;
                   s32  discordes = ZEPHYRUM;
                   f32  angulus;
                   f32  volumen;
    StereometriaVector  diagonalis = stereometria_vector(1.0f, 1.0f,
        1.0f);
    StereometriaVector axis = stereometria_vector(1.0f, 0.0f, 0.0f);

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL && alter != NIHIL);
    CREDO_FALSUM (solidum_reticulum_acutum(NIHIL, piscina, 1.0f,
        &acuti, &numerus));
    CREDO_FALSUM (solidum_reticulum_acutum(s, NIHIL, 1.0f, &acuti,
        &numerus));
    CREDO_FALSUM (solidum_reticulum_acutum(s, piscina, 1.0f, NIHIL,
        &numerus));
    CREDO_FALSUM (solidum_reticulum_acutum(s, piscina, 1.0f, &acuti,
        NIHIL));
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 1.0f, &acuti,
        &numerus));
    CREDO_AEQUALIS_I32 (numerus, ZEPHYRUM);

    CREDO_GRADUS ("cubus: angulus et volumen");
    _cubus(plana, 1.1f);
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    CREDO_VERUM (solidum_reticulum(s, piscina, &hebetes, &triangula));
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 1.0f, &acuti,
        &numerus));
    /* topologia eadem; reticulum clausum; normales extra */
    CREDO_AEQUALIS_I32 (numerus, triangula);
    CREDO_VERUM (_apertura(acuti, numerus) < 0.001f);
    angulus = _culmen(hebetes, triangula, diagonalis);
    imprimere("    cubus: angulus hebes %.3f, acutus %.3f (3.300);"
        " volumen %.3f, %.3f (10.648)\n", (f64)angulus,
        (f64)_culmen(acuti, numerus, diagonalis),
        (f64)_volumen(hebetes, triangula),
        (f64)_volumen(acuti, numerus));
    CREDO_VERUM (angulus < 3.3f - 0.1f);
    CREDO_F32_PROXIMUS (_culmen(acuti, numerus, diagonalis), 3.3f,
        0.03f);
    volumen = _volumen(hebetes, triangula);
    CREDO_VERUM (volumen < 10.648f - 0.15f);
    CREDO_F32_PROXIMUS (_volumen(acuti, numerus), 10.648f, 0.05f);
    /* in facie plana vertex acutus IDEM ac hebes est (medium
     * transituum eum regit): costae et anguli soli moventur */
    per (k = ZEPHYRUM; k < numerus * III; k++)
    {
        si (stereometria_longitudo(stereometria_subtrahere(acuti[k],
            hebetes[k])) > 0.002f)
        {
            discordes++;
        }
    }
    imprimere("    cubus: anguli moti %d ex %u\n", discordes,
        numerus * III);
    CREDO_VERUM (discordes > ZEPHYRUM);
    CREDO_VERUM (discordes * III < (s32)(numerus * III));
    discordes = ZEPHYRUM;
    /* facies manet ubi erat */
    CREDO_F32_PROXIMUS (_culmen(acuti, numerus, axis), 1.1f, 0.005f);

    CREDO_GRADUS ("acies 0 idem ac reticulum; supra I cogitur");
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 0.0f, &tertii,
        &numerus));
    per (k = ZEPHYRUM; k < numerus * III; k++)
    {
        si (stereometria_longitudo(stereometria_subtrahere(
            tertii[k], hebetes[k])) > 0.0f)
        {
            discordes++;
        }
    }
    CREDO_AEQUALIS_S32 (discordes, ZEPHYRUM);
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 7.0f, &tertii,
        &numerus));
    per (k = ZEPHYRUM; k < numerus * III; k++)
    {
        si (stereometria_longitudo(stereometria_subtrahere(
            tertii[k], acuti[k])) > 0.0f)
        {
            discordes++;
        }
    }
    CREDO_AEQUALIS_S32 (discordes, ZEPHYRUM);
    /* acies dimidia: angulus inter utrumque */
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 0.5f, &tertii,
        &numerus));
    CREDO_VERUM (_culmen(tertii, numerus, diagonalis) > angulus
        + 0.05f);
    CREDO_VERUM (_culmen(tertii, numerus, diagonalis) < 3.3f - 0.05f);

    CREDO_GRADUS ("octaedrum: facies obliquae, apex et volumen");
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        plana[k].normalis = stereometria_vector(
            ((k & I) ? 1.0f : -1.0f) * 0.57735027f,
            ((k & II) ? 1.0f : -1.0f) * 0.57735027f,
            ((k & IV) ? 1.0f : -1.0f) * 0.57735027f);
        plana[k].distantia = 1.2f;
    }
    solidum_addere(alter, plana, VIII, _nullus(), 0.0f);
    CREDO_VERUM (solidum_reticulum(alter, piscina, &hebetes,
        &triangula));
    CREDO_VERUM (solidum_reticulum_acutum(alter, piscina, 1.0f,
        &acuti, &numerus));
    CREDO_AEQUALIS_I32 (numerus, triangula);
    CREDO_VERUM (_apertura(acuti, numerus) < 0.001f);
    imprimere("    octaedrum: apex hebes %.3f, acutus %.3f (2.078);"
        " volumen %.3f, %.3f (11.972)\n",
        (f64)_culmen(hebetes, triangula, axis),
        (f64)_culmen(acuti, numerus, axis),
        (f64)_volumen(hebetes, triangula),
        (f64)_volumen(acuti, numerus));
    CREDO_VERUM (_culmen(hebetes, triangula, axis) < 2.078f - 0.04f);
    CREDO_F32_PROXIMUS (_culmen(acuti, numerus, axis), 2.078f, 0.04f);
    CREDO_VERUM (_volumen(hebetes, triangula) < 11.972f - 0.1f);
    CREDO_F32_PROXIMUS (_volumen(acuti, numerus), 11.972f, 0.12f);

    /* CUNEUS tenuis (XII gradus) cubo additus: prope aciem eius
     * duae facies per cellam unam transeunt et acies EXTRA cellam
     * iacet. Vertex cellam suam numquam relinquit, ergo latus
     * trianguli nullum longius est quam duae diagonales cellae */
    CREDO_GRADUS ("cuneus tenuis: vertex in cella sua manet");
    plana[ZEPHYRUM].normalis   = stereometria_vector(-0.10453f,
        0.99452f, 0.0f);
    plana[ZEPHYRUM].distantia  = 0.03f;
    plana[I].normalis          = stereometria_vector(-0.10453f,
        -0.99452f, 0.0f);
    plana[I].distantia    = 0.03f;
    plana[II].normalis    = stereometria_vector(1.0f, 0.0f, 0.0f);
    plana[II].distantia   = 3.1f;
    plana[III].normalis   = stereometria_vector(0.0f, 0.0f, 1.0f);
    plana[III].distantia  = 1.1f;
    plana[IV].normalis         = stereometria_vector(0.0f, 0.0f,
        -1.0f);
    plana[IV].distantia        = 1.1f;
    solidum_addere(s, plana, V, _nullus(), 0.0f);
    CREDO_VERUM (solidum_reticulum_acutum(s, piscina, 1.0f, &acuti,
        &numerus));
    CREDO_VERUM (numerus > ZEPHYRUM);
    volumen = 0.0f;
    per (k = ZEPHYRUM; k < numerus * III; k++)
    {
        f32 d = stereometria_longitudo(stereometria_subtrahere(
            acuti[k], acuti[k - k % III + (k + I) % III]));

        volumen = d > volumen ? d : volumen;
    }
    imprimere("    cuneus: latus longissimum %.3f (limes 0.866)\n",
        (f64)volumen);
    CREDO_VERUM (volumen <= 0.25f * 3.4642f + 0.001f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_purgatio (
    CredoContextus* c)
{
             Piscina* piscina  = _piscina();
             Solidum* s        = _craticula(piscina);
    PolyhedrumPlanum  plana[VI];
                 f32  imum;
                 s32  sublata;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL);
    CREDO_AEQUALIS_S32 (solidum_purgare(NIHIL, 0.0f), -I);
    /* moles ima (y -3 .. -1) et moles pendens (y 1 .. 2.5) */
    _cubus(plana, 1.0f);
    plana[II].distantia   = 3.0f;
    plana[III].distantia  = -1.0f;
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    imum                  = _volumen_solidi(s, piscina);
    plana[II].distantia   = -1.0f;
    plana[III].distantia  = 2.5f;
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    CREDO_VERUM (_volumen_solidi(s, piscina) > imum * 1.5f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.0f, 1.75f,
        0.0f)) < 0.0f);
    /* altitudo infra omnia: nihil cohaeret, omnia tolluntur?
     * non: altitudo -2 molem imam tangit, pendens tollitur */
    sublata = solidum_purgare(s, -2.0f);
    CREDO_VERUM (sublata > C);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.0f, 1.75f,
        0.0f)) > 0.0f);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.0f, -2.0f,
        0.0f)) < 0.0f);
    CREDO_F32_PROXIMUS (_volumen_solidi(s, piscina), imum, 0.0001f);
    /* iterum: nihil amplius */
    CREDO_AEQUALIS_S32 (solidum_purgare(s, -2.0f), ZEPHYRUM);
    /* pons inter moles: nihil tollitur */
    plana[II].distantia        = 3.0f;
    plana[III].distantia       = 2.5f;
    plana[ZEPHYRUM].distantia  = 0.5f;
    plana[I].distantia         = 0.5f;
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    plana[ZEPHYRUM].distantia  = 1.0f;
    plana[I].distantia         = 1.0f;
    plana[II].distantia        = -1.0f;
    solidum_addere(s, plana, VI, _nullus(), 0.0f);
    CREDO_AEQUALIS_S32 (solidum_purgare(s, -2.0f), ZEPHYRUM);
    CREDO_VERUM (solidum_legere(s, stereometria_vector(0.0f, 1.75f,
        0.0f)) < 0.0f);
    /* planum horizontale idem facit; inclinatum latus unum tangit */
    CREDO_AEQUALIS_S32 (solidum_purgare_ad_planum(NIHIL,
        _nullus(), 0.0f), -I);
    CREDO_AEQUALIS_S32 (solidum_purgare_ad_planum(s,
        stereometria_vector(0.0f, 1.0f, 0.0f), -2.0f), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (solidum_purgare_ad_planum(s,
        stereometria_vector(-1.0f, 0.0f, 0.0f), 0.0f), ZEPHYRUM);
    /* altitudo infra craticulam: omnia tolluntur */
    CREDO_VERUM (solidum_purgare(s, -9.0f) > C);
    CREDO_VERUM (solidum_valor(s, XVI, XVI, XVI) > 0.0f);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "creatio", _sectio_creatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "unio", _sectio_unio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ablatio", _sectio_ablatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "attritio", _sectio_attritio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "margo", _sectio_margo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rima", _sectio_rima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "purgatio", _sectio_purgatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acies", _sectio_acies, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("solidum", SECTIONES);
}
