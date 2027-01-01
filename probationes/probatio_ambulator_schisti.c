/* probatio_ambulator_schisti.c - pinnae et iuga schisti: pes sub solo,
 * crista ad altitudinem suam, vestigium nudum, operarii quotlibet
 * eadem faciunt, loculi numquam superantur */

#include "latina.h"
#include "ambulator_schisti.h"
#include "castella_loca.h"
#include "credo.h"
#include "piscina.h"
#include "terrenum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CADUNT       89.4f
#define INCLINATIO   28.0f
#define LOCA_PROBATA XIV

interior OrbisInsulaLocus
_locus (
    i32 genus,
    f32 x,
    f32 z,
    f32 gradus,
    f32 longitudo,
    f32 altitudo,
    i32 semen)
{
    OrbisInsulaLocus q;
                 f64 a = (f64)gradus * 0.017453292519943295;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.genus      = genus;
    q.x          = x;
    q.z          = z;
    q.cursus_x   = (f32)cos(a);
    q.cursus_z   = (f32)sin(a);
    q.longitudo  = longitudo;
    q.altitudo   = altitudo;
    q.semen      = semen;
    redde q;
}

interior vacuum
_loca_parare (
    OrbisInsulaLocus* loca,
                 i32  numerus,
                 f32  passus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        loca[k] = _locus(k % III == II ? ORBIS_LOCUS_IUGUM
                : ORBIS_LOCUS_PINNAE, (f32)k * passus, 20.0f,
            (f32)k * 25.0f, k % III == II ? 24.0f : 14.0f,
            k % III == II ? 7.0f : 6.0f, k * XIX + V);
    }
}

/* punctum mundi: 's' secundum cursum, 'd' ad dextram */
interior f32
_solum (
            constans TerrenumRegio* regio,
    constans AmbulatorSchistiLocus* q,
                               f32  s,
                               f32  d)
{
    redde terrenum_altitudo(regio, q->x + q->cursus_x * s
        - q->cursus_z * d, q->z + q->cursus_z * s + q->cursus_x * d);
}

interior vacuum
_sectio_locus (
    CredoContextus* c)
{
            TerrenumRegio regio = terrenum_regio(I,
                TERRENUM_PLAGA_PINETUM);
         OrbisInsulaLocus loca[XL];
    AmbulatorSchistiLocus q;
    AmbulatorSchistiLocus altera;
                      i32 stant = ZEPHYRUM;
                      i32 k;

    (vacuum)c;
    _loca_parare(loca, XL, 90.0f);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        f32 s;
        f32 d;
        b32 rima = FALSUM;

        si (!ambulator_schisti_locum_ponere(&loca[k], &regio, CADUNT,
                INCLINATIO, &q))
        {
            perge;
        }
        stant++;
        CREDO_VERUM(q.valet);
        CREDO_VERUM(q.altitudo <= 30.0f);
        CREDO_VERUM(q.longitudo <= loca[k].longitudo);
        /* crista: altitudo petita supra solum medium */
        CREDO_VERUM(fabs((f64)(q.pes + q.altitudo - q.solum
            - loca[k].altitudo)) < 0.01);
        /* laminae quo insulae cadunt */
        CREDO_VERUM(q.cursus_x >= -0.02f);
        /* nusquam rima: densius quam forma ipsa exploravit */
        per (s = -q.semilonga; s <= q.semilonga; s += 0.7f)
        {
            per (d = q.sinistra; d <= q.dextra; d += 0.7f)
            {
                rima = rima || _solum(&regio, &q, s, d) < q.pes;
            }
        }
        CREDO_FALSUM(rima);
        CREDO_VERUM(ambulator_schisti_locum_ponere(&loca[k], &regio,
            CADUNT, INCLINATIO, &altera));
        CREDO_VERUM(memcmp(&q, &altera, magnitudo(q)) == ZEPHYRUM);
    }
    CREDO_VERUM(stant > XX);
    loca[ZEPHYRUM].genus = ORBIS_LOCUS_CATARACTA;
    CREDO_FALSUM(ambulator_schisti_locum_ponere(loca, &regio, CADUNT,
        INCLINATIO, &q));
    CREDO_FALSUM(ambulator_schisti_locum_ponere(NIHIL, &regio, CADUNT,
        INCLINATIO, &q));
    /* altior quam genitor facit */
    loca[I].altitudo = 40.0f;
    CREDO_FALSUM(ambulator_schisti_locum_ponere(&loca[I], &regio,
        CADUNT, INCLINATIO, &q));
}

/* forma ipsa intra vestigium promissum stat */
/* figura procul: in pede eodem, crista fere eadem, multo levior */
interior vacuum
_procul_conferre (
                 CredoContextus* c,
    constans AmbulatorSchistiLocus* q,
                constans Statua* plena)
{
    Statua* procul = ambulator_schisti_procul_struere(q, NIHIL,
        ZEPHYRUM, c->piscina);
       f32 summum[II];
       i32 k;

    CREDO_NON_NIHIL(procul);
    si (!procul)
    {
        redde;
    }
    summum[ZEPHYRUM]  = -1.0e9f;
    summum[I]         = -1.0e9f;
    per (k = ZEPHYRUM; k < plena->verticum; k++)
    {
        f32 y = plena->positiones[k * III + I];

        summum[ZEPHYRUM] = y > summum[ZEPHYRUM] ? y : summum[ZEPHYRUM];
    }
    per (k = ZEPHYRUM; k < procul->verticum; k++)
    {
        f32 y = procul->positiones[k * III + I];

        summum[I] = y > summum[I] ? y : summum[I];
    }
    per (k = ZEPHYRUM; k < procul->materiarum; k++)
    {
        CREDO_VERUM(procul->materiae[k].longinqua);
        CREDO_FALSUM(plena->materiae[k].longinqua);
    }
    imprimere("forma %u: plena %u, procul %u triangula; crista %.2f"
        " %.2f\n", (insignatus integer)q->genus,
        (insignatus integer)(plena->indicum / III),
        (insignatus integer)(procul->indicum / III),
        (f64)summum[ZEPHYRUM], (f64)summum[I]);
    CREDO_VERUM(fabs((f64)(summum[ZEPHYRUM] - summum[I])) < 0.75);
    CREDO_VERUM(procul->indicum * II < plena->indicum);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
            TerrenumRegio regio = terrenum_regio(I,
                TERRENUM_PLAGA_PINETUM);
         OrbisInsulaLocus loca[VI];
                      i32 k;

    _loca_parare(loca, VI, 90.0f);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        AmbulatorSchistiLocus  q;
           StereometriaMatrix  m;
                       Statua* statua;
                          f32  summum  = -1.0e9f;
                          i32  extra   = ZEPHYRUM;
                          i32  i;

        si (!ambulator_schisti_locum_ponere(&loca[k], &regio, CADUNT,
                INCLINATIO, &q))
        {
            perge;
        }
        statua = ambulator_schisti_struere(&q, NIHIL, ZEPHYRUM,
            c->piscina);
        CREDO_NON_NIHIL(statua);
        si (!statua)
        {
            perge;
        }
        CREDO_VERUM(statua->texturarum <= AMBULATOR_SCHISTI_TEXTURAE);
        m = ambulator_schisti_locatio(&q);
        per (i = ZEPHYRUM; i < statua->verticum; i++)
        {
                  constans f32* v = statua->positiones + i * III;
            StereometriaVector  p = stereometria_punctum_transformare(
                m, stereometria_vector(v[ZEPHYRUM], v[I], v[II]),
                NIHIL);
                          f32 a = p.x - q.x;
                          f32 b = p.z - q.z;
                          f32 s = a * q.cursus_x + b * q.cursus_z;
                          f32 d = -a * q.cursus_z + b * q.cursus_x;

            summum = p.y > summum ? p.y : summum;
            si (   p.y > q.solum
                && (s < -q.semilonga - 3.0f || s > q.semilonga + 3.0f
                    || d < q.sinistra - 3.0f || d > q.dextra + 3.0f))
            {
                extra++;
            }
        }
        CREDO_AEQUALIS_I32(extra, ZEPHYRUM);
        _procul_conferre(c, &q, statua);
        CREDO_VERUM(summum > q.solum + loca[k].altitudo * 0.6f);
        CREDO_VERUM(summum < q.solum + loca[k].altitudo * 1.3f + 1.0f);
    }
}

nomen structura {
    i32 deletae;
} Testis;

interior vacuum
_dimissa (
             vacuum* contextus,
    constans Statua* statua)
{
    CREDO_NON_NIHIL(statua);
    ((Testis*)contextus)->deletae++;
}

interior i32
_nota (
    constans AmbulatorSchisti* s)
{
    i32 h = 2166136261U;
    i32 k;
    i32 i;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        constans Statua* statua  = s->picturae[k].statua;
            constans i8* o       = (constans i8*)statua->positiones;

        per (i = ZEPHYRUM; i < statua->verticum * XII; i++)
        {
            h = (h ^ (i32)o[i]) * 16777619U;
        }
        o = (constans i8*)&s->picturae[k].locatio;
        per (i = ZEPHYRUM; i < magnitudo(StereometriaMatrix); i++)
        {
            h = (h ^ (i32)o[i]) * 16777619U;
        }
        CREDO_VERUM(s->gressus[k] == statua);
        CREDO_NON_NIHIL(s->picturae[k].matrices);
        CREDO_NON_NIHIL(s->picturae[k].sphaerae);
        /* texturae omnibus eaedem */
        CREDO_VERUM(statua->texturae[ZEPHYRUM].pixela
            == s->texturae[ZEPHYRUM].pixela);
    }
    redde h;
}

/* color procul: prope schistus integer, longe saxum terrae, inter ea
 * medius; rediens idem fit */
interior vacuum
_color_procul (
      CredoContextus* c,
    AmbulatorSchisti* s)
{
    constans AmbulatorSchistiLoculus* l = &s->procul[ZEPHYRUM];
      constans AmbulatorSchistiLocus* q = &s->loca[ZEPHYRUM];
                                 f32  prope;
                                 f32  integer_color;
                                 f32  medius;
                                 f32  horizon[IV];

    (vacuum)c;
    prope          = q->semilonga + AMBULATOR_SCHISTI_COLOR_PROPE;
    integer_color  = l->materiae[ZEPHYRUM].color[ZEPHYRUM];
    CREDO_AEQUALIS_I32(l->status, AMBULATOR_SCHISTI_PARATUS);
    /* saxum terrae pallidius quam schistus */
    CREDO_VERUM(s->saxum[ZEPHYRUM] > 1.0f
        && s->saxum[ZEPHYRUM] < 40.0f);
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, NIHIL);
    CREDO_VERUM(l->pictura.statua->materiae[ZEPHYRUM]
        .color[ZEPHYRUM] == integer_color);
    ambulator_schisti_procul_curare(s, q->x, q->z + prope + 200.0f,
        9000.0f, NIHIL);
    medius = l->pictura.statua->materiae[ZEPHYRUM].color[ZEPHYRUM];
    ambulator_schisti_procul_curare(s, q->x, q->z + 2000.0f, 9000.0f,
        NIHIL);
    CREDO_VERUM(medius > integer_color && medius
        < l->pictura.statua->materiae[ZEPHYRUM].color[ZEPHYRUM]);
    CREDO_VERUM(fabs((f64)(l->pictura.statua->materiae[ZEPHYRUM]
        .color[ZEPHYRUM] - integer_color * s->saxum[ZEPHYRUM]))
        < 0.0001);
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, NIHIL);
    CREDO_VERUM(l->pictura.statua->materiae[ZEPHYRUM]
        .color[ZEPHYRUM] == integer_color);
    /* tota extra terram longinquam: res horizontis; aliter non */
    CREDO_VERUM(l->pictura.statua->materiae[ZEPHYRUM].longinqua);
    horizon[ZEPHYRUM]  = q->x - 900.0f;
    horizon[I]         = q->z - 900.0f;
    horizon[II]        = q->x + 900.0f;
    horizon[III]       = q->z + 900.0f;
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, horizon);
    CREDO_FALSUM(l->pictura.statua->materiae[ZEPHYRUM].horizontis);
    horizon[ZEPHYRUM] = q->x + 1.0f;
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, horizon);
    CREDO_FALSUM(l->pictura.statua->materiae[ZEPHYRUM].horizontis);
    horizon[ZEPHYRUM] = q->x + 200.0f;
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, horizon);
    CREDO_VERUM(l->pictura.statua->materiae[ZEPHYRUM].horizontis);
    CREDO_FALSUM(l->pictura.statua->materiae[ZEPHYRUM].longinqua);
    ambulator_schisti_procul_curare(s, q->x, q->z, 9000.0f, NIHIL);
}

interior OpificisTessera
_tessera_procul (
    constans AmbulatorSchisti* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->locorum; k++)
    {
        si (s->procul[k].status == AMBULATOR_SCHISTI_LABORAT)
        {
            redde s->procul[k].tessera;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_sectio_operarii (
    CredoContextus* c)
{
    hic_manens constans s32 OPERARII[] = { ZEPHYRUM, I, III };
              TerrenumRegio regio = terrenum_regio(I,
                  TERRENUM_PLAGA_PINETUM);
           OrbisInsulaLocus loca[LOCA_PROBATA];
                        i32 notae[III];
                        i32 k;

    /* loca densa: plura quam loculi */
    _loca_parare(loca, LOCA_PROBATA, 26.0f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        AmbulatorSchisti s;
                  Testis testis;
                     i32 i;

        testis.deletae = ZEPHYRUM;
        CREDO_VERUM(ambulator_schisti_incipere(&s, c->piscina, loca,
            LOCA_PROBATA, NIHIL, &regio, CADUNT, INCLINATIO, 300.0f,
            OPERARII[k], _dimissa, &testis));
        ambulator_schisti_omnia(&s, 100.0f, 0.0f);
        CREDO_VERUM(s.numerus <= AMBULATOR_SCHISTI_VICINAE);
        CREDO_AEQUALIS_I32(s.numerus + s.omissae, s.locorum);
        notae[k] = _nota(&s);
        /* loco manens nihil mutat */
        CREDO_FALSUM(ambulator_schisti_curare(&s, 100.0f, 0.0f,
            VERUM));
        /* procul: nihil datur, statuae vivunt donec opera quieta */
        i = s.numerus;
        CREDO_VERUM(ambulator_schisti_curare(&s, 9000.0f, 0.0f,
            FALSUM));
        CREDO_AEQUALIS_I32(s.numerus, ZEPHYRUM);
        CREDO_AEQUALIS_I32(testis.deletae, ZEPHYRUM);
        /* redit antequam deleantur: eaedem sine opere novo */
        CREDO_VERUM(ambulator_schisti_curare(&s, 100.0f, 0.0f,
            FALSUM));
        CREDO_AEQUALIS_I32(s.numerus, i);
        CREDO_AEQUALIS_I32(_nota(&s), notae[k]);
        (vacuum)ambulator_schisti_curare(&s, 9000.0f, 0.0f, FALSUM);
        CREDO_FALSUM(ambulator_schisti_curare(&s, 9000.0f, 0.0f,
            VERUM));
        CREDO_AEQUALIS_I32(testis.deletae, i);
        /* figurae procul: omnes intra radium, dein dimissae */
        testis.deletae = ZEPHYRUM;
        per (i = ZEPHYRUM; i < 20000 && s.procul_numerus < s.locorum;
            i++)
        {
            StatuaLocata locatae[LOCA_PROBATA];

            ambulator_schisti_procul_curare(&s, 100.0f, 0.0f, 9000.0f,
                NIHIL);
            CREDO_VERUM(s.procul_pendentes
                <= AMBULATOR_SCHISTI_PROCUL_OPERA);
            CREDO_AEQUALIS_I32(ambulator_schisti_procul_locare(&s,
                locatae, LOCA_PROBATA), s.procul_numerus);
            (vacuum)opifices_exspectare(s.opifices,
                _tessera_procul(&s), ZEPHYRUM);
        }
        CREDO_AEQUALIS_I32(s.procul_numerus, s.locorum);
        CREDO_VERUM(s.procul_triangula > ZEPHYRUM);
        _color_procul(c, &s);
        ambulator_schisti_procul_curare(&s, 100.0f, 90000.0f, 9000.0f,
            NIHIL);
        CREDO_AEQUALIS_I32(s.procul_numerus, ZEPHYRUM);
        CREDO_AEQUALIS_I32(testis.deletae, s.locorum);
        /* opera currentia abiciuntur */
        (vacuum)ambulator_schisti_curare(&s, 100.0f, 340.0f, VERUM);
        ambulator_schisti_finire(&s);
        ambulator_schisti_finire(&s);
    }
    CREDO_AEQUALIS_I32(notae[ZEPHYRUM], notae[I]);
    CREDO_AEQUALIS_I32(notae[ZEPHYRUM], notae[II]);
}

/* nudum: nec arbor nec saxum in vestigio; sine eo terra ut antea */
interior vacuum
_sectio_nudum (
    CredoContextus* c)
{
       TerrenumRegio  regio = terrenum_regio(I, TERRENUM_PLAGA_PINETUM);
       TerrenumRegio  nuda;
    OrbisInsulaLocus  loca[VI];
    AmbulatorSchisti* s;
              Testis  testis;
                 s32  x;
                 s32  z;
                 i32  intra    = ZEPHYRUM;
                 i32  mutatae  = ZEPHYRUM;

    testis.deletae = ZEPHYRUM;
    _loca_parare(loca, VI, 90.0f);
    s = (AmbulatorSchisti*)piscina_allocare(c->piscina, magnitudo(*s));
    CREDO_VERUM(ambulator_schisti_incipere(s, c->piscina, loca, VI,
        NIHIL,
        &regio, CADUNT, INCLINATIO, 100.0f, ZEPHYRUM, _dimissa,
        &testis));
    nuda = regio;
    ambulator_schisti_regioni_dare(s, &nuda);
    per (z = -XX; z < XXX; z++)
    {
        per (x = -XX; x < CC; x++)
        {
            TerrenumRes a;
            TerrenumRes b;
                    b32 est_a = terrenum_res_cellae(&regio, x, z, &a);
                    b32 est_b = terrenum_res_cellae(&nuda, x, z, &b);

            si (ambulator_schisti_spatium(s, a.x, a.z)
                < TERRENUM_NUDUM_RERUM)
            {
                intra += est_a ? I : ZEPHYRUM;
                CREDO_FALSUM(est_b);
            }
            alioquin si (   est_a != est_b
                         || (est_a
                             && memcmp(&a, &b, magnitudo(a))
                                 != ZEPHYRUM))
            {
                mutatae++;
            }
        }
    }
    CREDO_VERUM(intra > ZEPHYRUM);
    CREDO_AEQUALIS_I32(mutatae, ZEPHYRUM);
    CREDO_VERUM(ambulator_schisti_spatium(s, s->loca[ZEPHYRUM].x,
        s->loca[ZEPHYRUM].z) < 0.0f);
    CREDO_VERUM(ambulator_schisti_spatium(s, 5000.0f, 5000.0f)
        > 1000.0f);
    ambulator_schisti_finire(s);
}

/* formae paratae quarum medium prope @x est */
interior i32
_prope_paratae (
    constans AmbulatorSchisti* s,
                          f32  x)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < AMBULATOR_SCHISTI_LOCULI; k++)
    {
        f32 d;

        si (s->loculi[k].status != AMBULATOR_SCHISTI_PARATUS)
        {
            perge;
        }
        d        = s->loca[s->loculi[k].locus].x - x;
        numerus  += d * d < 250.0f * 250.0f ? I : ZEPHYRUM;
    }
    redde numerus;
}

/* servatum apertum: corpus in tesseras ponitur quae post curam PRIMAM
 * struuntur. Forma quae postea demum adesset circa corpus nasceretur */
interior vacuum
_sectio_saltus (
    CredoContextus* c)
{
       TerrenumRegio regio = terrenum_regio(I, TERRENUM_PLAGA_PINETUM);
    OrbisInsulaLocus loca[LOCA_PROBATA];
                 s32 operarii;

    _loca_parare(loca, LOCA_PROBATA, 120.0f);
    per (operarii = ZEPHYRUM; operarii <= I; operarii++)
    {
        AmbulatorSchisti s;
                     i32 prima;

        CREDO_NECESSE (ambulator_schisti_incipere(&s, c->piscina, loca,
            LOCA_PROBATA, NIHIL, &regio, CADUNT, INCLINATIO, 300.0f,
            operarii, NIHIL, NIHIL));
        s.sedes = castella_loca_creare(c->piscina, &regio);
        CREDO_NECESSE (s.sedes != NIHIL);
        ambulator_schisti_omnia(&s, 9000.0f, 9000.0f);
        CREDO_AEQUALIS_I32 (s.numerus, ZEPHYRUM);
        /* de castellis circa hunc locum nihil adhuc notum est */
        CREDO_VERUM (ambulator_schisti_curare(&s, 800.0f, 0.0f,
            FALSUM));
        prima = _prope_paratae(&s, 800.0f);
        CREDO_VERUM (prima > ZEPHYRUM);
        ambulator_schisti_omnia(&s, 800.0f, 0.0f);
        prima -= _prope_paratae(&s, 800.0f);
        CREDO_AEQUALIS_I32 (prima, ZEPHYRUM);
        ambulator_schisti_finire(&s);
        castella_loca_destruere(s.sedes);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "operarii", _sectio_operarii, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nudum", _sectio_nudum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_schisti", SECTIONES);
}
