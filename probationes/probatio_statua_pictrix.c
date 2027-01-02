/* probatio_statua_pictrix.c - statuae per machinam graphicam
 * (statua_pictrix.h): pictura machinae cum pictura programmatis
 * (statua_scaenam_pingere_oculo) confertur, pixelum pro pixelo, in
 * eadem mensura.
 *
 * Machina MOLLIS petitur. Octetus coloris II differre potest
 * (rotundatio); margines triangulorum pixelo uno (regula machinae
 * alia): ergo pixela DIFFERENTIA numerantur et finis parvus datur.
 * Ubi pictrix corpus non habet, pactum corporis vacui solum
 * probatur. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "fenestra.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_pictura.h"
#include "pictrix.h"
#include "heros.h"
#include "heros_fungus.h"
#include "heros_procyon.h"
#include "pannus_lusoris.h"
#include "statua_pictrix.h"
#include "statua_pictrix_umbratores.h"
#include "statua_textus.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SORDES_OCTETUS  0xBE
#define SORDES_MENSURA  ((memoriae_index)8388608)
#define VIA_LAPIDIS     "probationes/fixa/statuae/lapis.glb"
#define VIA_FUNGI       "probationes/fixa/statuae/fungus.glb"
#define FENESTRA_LATA   320u
#define FENESTRA_ALTA   200u
#define CAPACITAS       (3840u * 2160u)
#define VISUS_X         VIII
#define VISUS_Y         XII
#define LATA            160u
#define ALTA            96u
#define ALBUM           0xFFFFFFFFu
#define LIMEN           II      /* octeti: rotundatio */

nomen structura {
         Fenestra* fenestra;
          Pictrix* pictrix;
    StatuaPictrix* sp;
              i32* quadrum;
              i32  latitudo;
              i32  altitudo;
} Scaena;

nomen structura {
    i32 differentia;    /* pixela ultra LIMEN differentia */
    i32 tecta;          /* pixela quae programma texit */
    i32 colorata;       /* pixela machinae non alba */
    s32 maxima;         /* differentia octeti summa */
} Collatio;

interior vacuum*
_locus (
    CredoContextus* c,
    memoriae_index  mensura)
{
    vacuum* p = piscina_allocare(c->piscina, mensura ? mensura : I);

    memset(p, ZEPHYRUM, mensura);
    redde p;
}

/* piscina memoriam non purgat: ruinae priorum hic simulantur, ut
 * tabula quam pictrix purgare oblita est in OMNI cursu cadat (olim
 * in Windows semel ex multis: textura per indicem alienum soluta) */
interior vacuum
_piscinam_foedare (
    Piscina* piscina)
{
    PiscinaNotatio nota    = piscina_notare(piscina);
    memoriae_index residua =
        piscina_reliqua_antequam_cresca_alvei(piscina);
            vacuum* sordes;

    si (residua > ZEPHYRUM)
    {
        sordes = piscina_allocare_ordinatum(piscina, residua, I);
        memset(sordes, SORDES_OCTETUS, residua);
    }
    sordes = piscina_allocare_ordinatum(piscina, SORDES_MENSURA, I);
    memset(sordes, SORDES_OCTETUS, SORDES_MENSURA);
    piscina_reficere(piscina, nota);
}

/* FALSUM = pictrix hic corpus non habet. amissio: PictrixOptiones
 * .amissio_ficta */
interior b32
_scaenam_amittendam (
    CredoContextus* c,
            Scaena* s,
               i32  pictionum,
               i32  amissio)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus    = "probatio_statua_pictrix";
    configuratio.x          = C;
    configuratio.y          = C;
    configuratio.latitudo   = FENESTRA_LATA;
    configuratio.altitudo   = FENESTRA_ALTA;
    configuratio.vexilla    = FENESTRA_RETRO;
    optiones.mollis         = VERUM;
    optiones.vigil          = VERUM;
    optiones.sine_mora      = VERUM;
    optiones.amissio_ficta  = amissio;
    _piscinam_foedare(c->piscina);
    s->fenestra            = fenestra_creare(c->piscina, &configuratio);
    si (!s->fenestra)
    {
        redde FALSUM;
    }
    s->pictrix = pictrix_creare(c->piscina, s->fenestra, &optiones);
    si (!s->pictrix)
    {
        fenestra_destruere(s->fenestra);
        s->fenestra = NIHIL;
        redde FALSUM;
    }
    s->quadrum = (i32*)piscina_allocare_ordinatum(c->piscina,
        (memoriae_index)CAPACITAS * magnitudo(i32), VIII);
    s->sp = statua_pictrix_creare(c->piscina, s->pictrix, pictionum);
    redde s->quadrum && s->sp ? VERUM : FALSUM;
}

interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s,
               i32  pictionum)
{
    redde _scaenam_amittendam(c, s, pictionum, ZEPHYRUM);
}

/* scaena creari non potuit: in Windows culpa, alibi pactum corporis
 * vacui */
interior vacuum
_sine_corpore (
    CredoContextus* c)
{
    CREDO_GRADUS("pictrix hic corpus non habet");
#if defined(_WIN32) || defined(__APPLE__)
    (vacuum)c;
    CREDO_CULPA("statua_pictrix in Windows et macOS creari debet");
#else
    CREDO_NIHIL(statua_pictrix_creare(c->piscina, NIHIL, C));
#endif
}

interior vacuum
_scaenam_claudere (
    Scaena* s)
{
    character textus[CCLVI];

    statua_pictrix_destruere(s->sp);
    si (pictrix_monitum_legere(s->pictrix, ZEPHYRUM, textus,
        (i32)magnitudo(textus)) > ZEPHYRUM)
    {
        imprimere("monitum vigilis: %s\n", textus);
    }
    si (pictrix_errores(s->pictrix) > ZEPHYRUM)
    {
        imprimere("error usus: %s\n",
            pictrix_error_ultimus(s->pictrix));
    }
    CREDO_AEQUALIS_I32(pictrix_errores(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_monita(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s->pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_destruere(s->pictrix), ZEPHYRUM);
    fenestra_destruere(s->fenestra);
}

/* statua: nodus unus, rete unum, 'numerus' quadrata lateris II ad
 * z[k], quodque pars sua cum materia k (alba, opaca, sine textura).
 * Vertices contra horas: (-1,-1) (1,-1) (1,1) (-1,1); coordinatae
 * (0,1) (1,1) (1,0) (0,0) */
interior Statua*
_statuam_parare (
    CredoContextus* c,
               i32  numerus,
      constans f32* z)
{
    hic_manens constans f32 ANGULI[VIII] = {
        -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f
    };
    hic_manens constans f32 COORDINATAE[VIII] = {
        0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f
    };
    hic_manens constans i32  INDICES[VI] = { 0, 1, 2, 0, 2, 3 };
                     Statua* s = (Statua*)_locus(c, magnitudo(Statua));
                        i32  k;
                        i32  v;

    s->nodorum = I;
    s->nodi = (StatuaNodus*)_locus(c, magnitudo(StatuaNodus));
    s->nodi[ZEPHYRUM].parens = -I;
    s->nodi[ZEPHYRUM].rete = ZEPHYRUM;
    s->nodi[ZEPHYRUM].rotatio = stereometria_quaternio_identitas();
    s->nodi[ZEPHYRUM].scala = stereometria_vector(1.0f, 1.0f, 1.0f);
    s->retium = I;
    s->retia = (StatuaRete*)_locus(c, magnitudo(StatuaRete));
    s->retia[ZEPHYRUM].partium = numerus;
    s->partium = numerus;
    s->partes       = (StatuaPars*)_locus(c,
        numerus * magnitudo(StatuaPars));
    s->materiarum   = numerus;
    s->materiae     = (StatuaMateria*)_locus(c,
        numerus * magnitudo(StatuaMateria));
    s->verticum     = numerus * IV;
    s->positiones   = (f32*)_locus(c, numerus * XII * magnitudo(f32));
    s->normales     = (f32*)_locus(c, numerus * XII * magnitudo(f32));
    s->coordinatae  = (f32*)_locus(c, numerus * VIII * magnitudo(f32));
    s->indicum      = numerus * VI;
    s->indices      = (i32*)_locus(c, numerus * VI * magnitudo(i32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        per (v = ZEPHYRUM; v < IV; v++)
        {
            s->positiones[(k * IV + v) * III] = ANGULI[v * II];
            s->positiones[(k * IV + v) * III + I] = ANGULI[v * II
                + I];
            s->positiones[(k * IV + v) * III + II]  = z[k];
            s->normales[(k * IV + v) * III + II]    = 1.0f;
            s->coordinatae[(k * IV + v) * II] =
                COORDINATAE[v * II];
            s->coordinatae[(k * IV + v) * II + I]   =
                COORDINATAE[v * II + I];
        }
        per (v = ZEPHYRUM; v < VI; v++)
        {
            s->indices[k * VI + v] = k * IV + INDICES[v];
        }
        s->partes[k].index_primus       = k * VI;
        s->partes[k].indicum            = VI;
        s->partes[k].materia            = (s32)k;
        s->materiae[k].textura          = -I;
        s->materiae[k].limen_alpha      = -1.0f;
        s->materiae[k].color[ZEPHYRUM]  = 1.0f;
        s->materiae[k].color[I]         = 1.0f;
        s->materiae[k].color[II]        = 1.0f;
        s->materiae[k].color[III]       = 1.0f;
    }
    redde s;
}

interior vacuum
_colorare (
    Statua* s,
       i32  pars,
       f32  r,
       f32  g,
       f32  b)
{
    s->materiae[pars].color[ZEPHYRUM]  = r;
    s->materiae[pars].color[I]         = g;
    s->materiae[pars].color[II]        = b;
}

interior StatuaOculus
_oculus (
    f32 x,
    f32 y,
    f32 z,
    f32 gyrus,
    f32 inclinatio)
{
    StatuaOculus o;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus       = stereometria_vector(x, y, z);
    o.gyrus       = gyrus;
    o.inclinatio  = inclinatio;
    o.campus      = 60.0f;
    o.prope       = 0.1f;
    redde o;
}

interior StatuaLocata*
_locatas (
                 CredoContextus* c,
                         Statua* constans* statuae,
    constans StereometriaMatrix* locationes,
                            i32  numerus,
                            b32  sphaeris)
{
          StatuaLocata* l = (StatuaLocata*)_locus(c,
              (numerus + I) * magnitudo(StatuaLocata));
    StereometriaMatrix* m;
                   i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        m = (StereometriaMatrix*)_locus(c,
            (statuae[k]->nodorum + I) * magnitudo(StereometriaMatrix));
        statua_positura(statuae[k], -I, 0.0f, m);
        l[k].statua    = statuae[k];
        l[k].matrices  = m;
        l[k].sphaerae  = sphaeris
            ? statua_sphaerae_partium(statuae[k], c->piscina) : NIHIL;
        l[k].locatio   = locationes ? locationes[k]
            : stereometria_identitas();
    }
    redde l;
}

/* locatas in visum machinae pingit et relegit */
interior b32
_machina_pingere (
                   Scaena* s,
    constans StatuaLocata* l,
                      i32  numerus,
    constans StatuaOculus* o,
      StatuaPictrixNumeri* numeri)
{
    b32 bene;

    si (!pictrix_quadrum_incipere(s->pictrix, ALBUM))
    {
        redde FALSUM;
    }
    pictrix_visum_ponere(s->pictrix, VISUS_X, VISUS_Y, LATA, ALTA);
    bene = statua_pictrix_pingere(s->sp, l, numerus, o, LATA, ALTA,
        numeri);
    bene = pictrix_quadrum_legere(s->pictrix, s->quadrum, CAPACITAS,
        &s->latitudo, &s->altitudo) && bene;
    redde pictrix_praesentare(s->pictrix) && bene;
}

/* quadrum relectum cum pictura programmatis confert; extra visum
 * machinae omnia alba esse debent (numerantur ut differentia) */
interior Collatio
_conferre (
                 constans Scaena* s,
    constans StatuaScaenaPictura* p)
{
    Collatio r;
         i32 x;
         i32 y;
         i32 k;

    memset(&r, ZEPHYRUM, magnitudo(r));
    per (y = ZEPHYRUM; y < s->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < s->latitudo; x++)
        {
                     i32  pixelum = s->quadrum[y * s->latitudo + x];
             constans i8* cpu;
                     s32  summa = ZEPHYRUM;

            si (   x < VISUS_X || x >= VISUS_X + LATA || y < VISUS_Y
                || y >= VISUS_Y + ALTA)
            {
                r.differentia += pixelum != ALBUM ? I : ZEPHYRUM;
                perge;
            }
            cpu = p->rgba + ((memoriae_index)(y - VISUS_Y) * LATA
                + (x - VISUS_X)) * IV;
            per (k = ZEPHYRUM; k < III; k++)
            {
                s32 d = (s32)((pixelum >> (k * VIII)) & 0xFFu)
                    - (s32)cpu[k];

                d      = d < ZEPHYRUM ? -d : d;
                summa  = d > summa ? d : summa;
            }
            r.maxima       = summa > r.maxima ? summa : r.maxima;
            r.differentia  += summa > (s32)LIMEN ? I : ZEPHYRUM;
            r.tecta        += p->tectum[(y - VISUS_Y) * LATA
                + (x - VISUS_X)] ? I : ZEPHYRUM;
            r.colorata     += pixelum != ALBUM ? I : ZEPHYRUM;
        }
    }
    redde r;
}

/* statuas parat, utroque pictore pingit, confert */
interior Collatio
_ambo (
                 CredoContextus* c,
                         Scaena* s,
                         Statua* constans* statuae,
    constans StereometriaMatrix* locationes,
                            i32  numerus,
          constans StatuaOculus* o,
                            b32  sphaeris,
            StatuaPictrixNumeri* numeri,
            StatuaScaenaPictura* pictura)
{
    StatuaScaenaPictura  p;
           StatuaLocata* l = _locatas(c, statuae, locationes, numerus,
               sphaeris);
               Collatio r;
                    i32 k;

    memset(&r, ZEPHYRUM, magnitudo(r));
    memset(&p, ZEPHYRUM, magnitudo(p));
    r.differentia = LATA * ALTA;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        CREDO_VERUM(statua_pictrix_parare(s->sp, statuae[k]));
    }
    CREDO_VERUM(statua_scaenam_pingere_oculo(l, numerus, o, LATA, ALTA,
        &p, c->piscina));
    CREDO_VERUM(_machina_pingere(s, l, numerus, o, numeri));
    si (   p.rgba && s->latitudo >= VISUS_X + LATA
        && s->altitudo >= VISUS_Y + ALTA)
    {
        r = _conferre(s, &p);
    }
    si (pictura)
    {
        *pictura = p;
    }
    imprimere("    collatio: differentia %u, tecta %u, colorata %u,"
        " maxima %d\n", r.differentia, r.tecta, r.colorata, r.maxima);
    redde r;
}

hic_manens constans f32 Z_UNUM[I]  = { 0.0f };
hic_manens constans f32 Z_DUO[II]  = { 0.0f, -0.5f };

/* quadratum rubrum sine luce, ex adverso et oblique */
interior vacuum
_sectio_quadratum (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o;
               Collatio  r;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 1.0f, 0.25f, 0.0f);
    CREDO_NECESSE(statua_finire(q, c->piscina));

    CREDO_GRADUS("ex adverso: margines axibus alineati");
    o = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, &numeri, NIHIL);
    CREDO_MAIOR_I32(r.tecta, 1000u);
    CREDO_AEQUALIS_I32(r.differentia, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.colorata, r.tecta);
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    CREDO_AEQUALIS_I32(numeri.pictae, I);
    CREDO_AEQUALIS_I32(numeri.imparatae, ZEPHYRUM);

    CREDO_GRADUS("oblique: margines pixelo uno differre possunt");
    o = _oculus(2.5f, 1.5f, 3.0f, -40.0f, 20.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MAIOR_I32(r.tecta, 500u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);

    CREDO_GRADUS("citra planum propinquum et post oculum");
    o = _oculus(0.0f, 0.0f, 0.3f, 0.0f, 0.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(r.tecta, LATA * ALTA);
    CREDO_AEQUALIS_I32(r.differentia, ZEPHYRUM);
    o = _oculus(0.0f, 0.0f, -4.0f, 0.0f, 0.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(r.tecta, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.colorata, ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* claritas faciei: lux visui affixa, lux mundi, tergum bilaterale,
 * emissiva, matrix speculans */
interior vacuum
_sectio_lux (
    CredoContextus* c)
{
                Scaena  s;
                Statua* q = _statuam_parare(c, II, Z_DUO);
    StereometriaMatrix  locatio;
          StatuaOculus  o;
              Collatio  r;
                   f32  gyrus;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.9f, 0.8f, 0.2f);
    _colorare(q, I, 0.2f, 0.6f, 0.9f);
    q->materiae[I].emissiva = VERUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));

    CREDO_GRADUS("lux visui affixa, oculus circum it");
    per (gyrus = -60.0f; gyrus <= 60.0f; gyrus += 30.0f)
    {
        f32 radii = gyrus * STEREOMETRIA_PI / 180.0f;

        o = _oculus(5.0f * (f32)sin((f64)radii), 1.0f,
            5.0f * (f32)cos((f64)radii), -gyrus, 10.0f);
        o.illuminatum = VERUM;
        r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
        CREDO_MAIOR_I32(r.tecta, 300u);
        CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    }

    CREDO_GRADUS("lux mundi: facies aversa a luce fundum tenet");
    o = _oculus(3.0f, 2.0f, 4.0f, -35.0f, 20.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.3f, 0.2f, 1.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MAIOR_I32(r.tecta, 300u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    o.lux  = stereometria_vector(0.0f, 0.0f, -1.0f);
    r      = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);

    CREDO_GRADUS("tergum: unilaterale abest, bilaterale illuminatur");
    o = _oculus(2.0f, 1.0f, -4.0f, -153.0f, 10.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.2f, 0.4f, -1.0f);
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(r.tecta, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.colorata, ZEPHYRUM);
    q->materiae[ZEPHYRUM].bilateralis = VERUM;
    q->materiae[I].bilateralis = VERUM;
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MAIOR_I32(r.tecta, 300u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    q->materiae[ZEPHYRUM].bilateralis  = FALSUM;
    q->materiae[I].bilateralis         = FALSUM;

    CREDO_GRADUS("matrix speculans: frons manet frons");
    o              = _oculus(2.0f, 1.0f, 4.0f, -27.0f, 10.0f);
    o.illuminatum  = VERUM;
    locatio        = stereometria_ex_trs(
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_quaternio_identitas(),
        stereometria_vector(-1.0f, 1.0f, 1.0f));
    r = _ambo(c, &s, &q, &locatio, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MAIOR_I32(r.tecta, 300u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    _scaenam_claudere(&s);
}

/* textura: pixelum proximum, involutio (coercita, repetita,
 * speculata), limen alpha, color materiae */
interior vacuum
_sectio_textura (
    CredoContextus* c)
{
          Scaena  s;
          Statua* q = _statuam_parare(c, I, Z_UNUM);
              i8  pixela[IV * IV * IV];
              i8  unicum[IV] = { 255u, 0u, 255u, 255u };
    StatuaOculus  o;
        Collatio  r;
             i32  solida;
             i32  k;
             i32  modus;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    /* XVI colores diversi; duo pixela perlucida */
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        pixela[k * IV]        = (i8)(40u + (k % IV) * 60u);
        pixela[k * IV + I]    = (i8)(30u + (k / IV) * 70u);
        pixela[k * IV + II]   = (i8)(k * 15u);
        pixela[k * IV + III]  = (i8)(k == V || k == XIV ? 0u : 255u);
    }
    /* textura SECUNDA adhibetur; prima alia est (pixelum unum), ne
     * index texturae neglectus lateat */
    q->texturae = (Imago*)_locus(c, II * magnitudo(Imago));
    q->texturarum = II;
    q->texturae[ZEPHYRUM].latitudo = I;
    q->texturae[ZEPHYRUM].altitudo = I;
    q->texturae[ZEPHYRUM].pixela = unicum;
    q->texturae[I].latitudo = IV;
    q->texturae[I].altitudo = IV;
    q->texturae[I].pixela = pixela;
    q->materiae[ZEPHYRUM].textura = I;
    /* coordinatae -1 .. 2: involutio in utroque axe exercetur */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        q->coordinatae[k] = q->coordinatae[k] * 3.0f - 1.0f;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    o       = _oculus(0.4f, 0.3f, 2.6f, -8.0f, 6.0f);
    solida  = ZEPHYRUM;

    per (modus = ZEPHYRUM; modus < IV; modus++)
    {
        CREDO_GRADUS(modus == ZEPHYRUM ? "coercita"
            : modus == I ? "repetita"
            : modus == II ? "speculata" : "s repetita, t coercita");
        q->materiae[ZEPHYRUM].repetit_s = modus != ZEPHYRUM;
        q->materiae[ZEPHYRUM].repetit_t = modus == I || modus == II;
        q->materiae[ZEPHYRUM].speculat_s = modus == II;
        q->materiae[ZEPHYRUM].speculat_t = modus == II;
        r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
        CREDO_MAIOR_I32(r.tecta, 3000u);
        CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);
        solida = r.tecta;
    }

    CREDO_GRADUS("limen alpha: pixela perlucida foramina sunt");
    q->materiae[ZEPHYRUM].limen_alpha = 0.5f;
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MINOR_I32(r.tecta, solida - 400u);
    CREDO_MAIOR_I32(r.tecta, 2000u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);

    CREDO_GRADUS("color materiae texturam tingit; alpha coloris");
    q->materiae[ZEPHYRUM].color[ZEPHYRUM] = 0.5f;
    q->materiae[ZEPHYRUM].color[II] = 0.25f;
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);
    q->materiae[ZEPHYRUM].color[III] = 0.4f;    /* omnia infra limen */
    r = _ambo(c, &s, &q, NIHIL, I, &o, FALSUM, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(r.tecta, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.colorata, ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* propius vincit, quocumque ordine; statuae plures cum locatione */
interior vacuum
_sectio_profunditas (
    CredoContextus* c)
{
                Scaena  s;
                Statua* rubra    = _statuam_parare(c, I, Z_UNUM);
                Statua* viridis  = _statuam_parare(c, I, Z_UNUM);
                Statua* statuae[II];
    StereometriaMatrix  locationes[II];
          StatuaOculus  o;
              Collatio  r;
                   i32  ordo;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(rubra, ZEPHYRUM, 1.0f, 0.0f, 0.0f);
    _colorare(viridis, ZEPHYRUM, 0.0f, 1.0f, 0.0f);
    viridis->positiones[ZEPHYRUM] = -0.5f;  /* contentum aliud */
    CREDO_NECESSE(statua_finire(rubra, c->piscina));
    CREDO_NECESSE(statua_finire(viridis, c->piscina));
    o = _oculus(1.0f, 0.8f, 4.0f, -15.0f, 10.0f);
    per (ordo = ZEPHYRUM; ordo < II; ordo++)
    {
        /* rubra post, viridis ante et dextrorsum mota: partim tegit */
        statuae[ordo]      = rubra;
        statuae[I - ordo]  = viridis;
        locationes[ordo]   = stereometria_identitas();
        locationes[I - ordo]  = stereometria_translatio(
            stereometria_vector(0.9f, 0.3f, 0.7f));
        r = _ambo(c, &s, statuae, locationes, II, &o, FALSUM, NIHIL,
            NIHIL);
        CREDO_MAIOR_I32(r.tecta, 2000u);
        CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    }
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), II);
    _scaenam_claudere(&s);
}

/* loca verticum mutata: pictura ut statuae ita structae; statua
 * contenti eiusdem non tangitur */
interior vacuum
_sectio_renovatio (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* a = _statuam_parare(c, II, Z_DUO);
                 Statua* b = _statuam_parare(c, II, Z_DUO);
                 Statua* ambae[II];
           StatuaLocata* l;
    StatuaScaenaPictura  p;
    StatuaPictrixNumeri  numeri;
               Collatio  r;
           StatuaOculus  o = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
                    i32  basis;
                    i32  k;
                    i32  n;

    si (!_scaenam(c, &s, 4096u))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(a, c->piscina));
    CREDO_NECESSE(statua_finire(b, c->piscina));
    ambae[ZEPHYRUM]  = a;
    ambae[I]         = b;
    basis            = pictrix_res_vivae(s.pictrix);
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
    l = _locatas(c, ambae, NIHIL, II, FALSUM);
    CREDO_GRADUS("bis mota: geometria propria una");
    per (n = ZEPHYRUM; n < II; n++)
    {
        per (k = ZEPHYRUM; k < a->verticum; k++)
        {
            a->positiones[k * III]      += 0.15f;
            a->positiones[k * III + I]  *= 0.8f;
        }
        CREDO_VERUM(statua_pictrix_renovare(s.sp, a));
        CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), II);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_GRADUS(k ? "altera intacta" : "mota ut pictor eam pingit");
        CREDO_VERUM(statua_scaenam_pingere_oculo(l + k, I, &o, LATA,
            ALTA, &p, c->piscina));
        CREDO_VERUM(_machina_pingere(&s, l + k, I, &o, &numeri));
        r = _conferre(&s, &p);
        CREDO_MAIOR_I32(r.tecta, C);
        CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / X);
    }
    CREDO_GRADUS("dimissa et imparata renovatur; res omnes redduntur");
    statua_pictrix_dimittere(s.sp, a);
    CREDO_VERUM(statua_pictrix_renovare(s.sp, a));
    statua_pictrix_omnes_dimittere(s.sp);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    CREDO_FALSUM(statua_pictrix_renovare(s.sp, NIHIL));
    _scaenam_claudere(&s);
}

/* tunica laxa: matrices datae intactae, res post exutum redditae */
interior vacuum
_sectio_pannus (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* procyon  = heros_procyon(c->piscina);
                 Statua* fungus   = heros_fungus(c->piscina);
          PannusLusoris* p        = pannus_lusoris_creare(c->piscina);
           StatuaLocata  l;
           StatuaLocata  velum;
     StereometriaMatrix* matrices;
     StereometriaMatrix* prius;
          StatuaMateria* materiae;
                 Statua  tincta;
         memoriae_index  moles;
                    i32  basis;
                    i32  k;

    si (!_scaenam(c, &s, 4096u))
    {
        _sine_corpore(c);
        pannus_lusoris_destruere(p, NIHIL);
        redde;
    }
    CREDO_NECESSE(procyon != NIHIL && fungus != NIHIL && p != NIHIL);
    moles     = (memoriae_index)procyon->nodorum
        * magnitudo(StereometriaMatrix);
    matrices  = (StereometriaMatrix*)_locus(c, moles);
    prius     = (StereometriaMatrix*)_locus(c, moles);
    statua_positura(procyon, -I, 0.0f, matrices);
    memcpy(prius, matrices, moles);
    basis = pictrix_res_vivae(s.pictrix);
    per (k = ZEPHYRUM; k < III; k++)
    {
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = procyon;
        l.matrices  = matrices;
        l.locatio   = stereometria_identitas();
        CREDO_VERUM(pannus_lusoris_vestire(p, s.sp, NIHIL,
            (s64)k * XVI, &l, &velum));
        CREDO_VERUM(l.matrices != matrices);
        CREDO_NON_NIHIL(velum.statua);
        CREDO_AEQUALIS_I32((i32)memcmp(prius, matrices, moles),
            ZEPHYRUM);
    }
    CREDO_VERUM(statua_pictrix_parata(s.sp, velum.statua));
    CREDO_GRADUS("figura tincta: vestis eadem, colores tinctae");
    {
        constans Statua* vestis = velum.statua;

        tincta    = *procyon;
        materiae  = (StatuaMateria*)_locus(c, (memoriae_index)
            procyon->materiarum * magnitudo(StatuaMateria));
        memcpy(materiae, procyon->materiae, (memoriae_index)
            procyon->materiarum * magnitudo(StatuaMateria));
        tincta.materiae  = materiae;
        l.statua         = &tincta;
        l.matrices       = matrices;
        CREDO_VERUM(pannus_lusoris_vestire(p, s.sp, NIHIL, LX, &l,
            &velum));
        CREDO_VERUM(velum.statua == vestis);
        CREDO_VERUM(velum.statua->materiae == materiae);
        l.statua    = procyon;
        l.matrices  = matrices;
        CREDO_VERUM(pannus_lusoris_vestire(p, s.sp, NIHIL, LXXVI, &l,
            &velum));
        CREDO_VERUM(velum.statua->materiae == procyon->materiae);
    }
    CREDO_GRADUS("figura mutata sine laciniis: rigida, l intacta");
    fungus->nodi[HEROIS_LACINIA_SINISTRA].rete = -1;
    statua_positura(fungus, -I, 0.0f, matrices);
    l.statua    = fungus;
    l.matrices  = matrices;
    CREDO_FALSUM(pannus_lusoris_vestire(p, s.sp, NIHIL, C, &l,
        &velum));
    CREDO_VERUM(l.matrices == matrices);
    pannus_lusoris_destruere(p, s.sp);
    statua_pictrix_omnes_dimittere(s.sp);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* statuae verae (nodi, texturae, cycli) utroque pictore */
interior vacuum
_sectio_statuae (
    CredoContextus* c)
{
    hic_manens constans character* constans VIAE[II] = {
        VIA_LAPIDIS, VIA_FUNGI
    };
                 Scaena  s;
          StatuaFructus  f;
                 Statua* statua;
           StatuaLocata  l;
    StatuaScaenaPictura  p;
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o;
               Collatio  r;
     StereometriaMatrix* matrices;
                    f32  distantia;
                    i32  k;
                    i32  visus;

    si (!_scaenam(c, &s, 4096u))
    {
        _sine_corpore(c);
        redde;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_GRADUS(VIAE[k]);
        f = statua_glb_legere(filum_legere_totum(VIAE[k], c->piscina),
            c->piscina);
        CREDO_NECESSE(f.successus);
        statua = f.statua;
        CREDO_VERUM(statua_pictrix_parare(s.sp, statua));
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = statua;
        l.locatio   = stereometria_identitas();
        l.sphaerae  = statua_sphaerae_partium(statua, c->piscina);
        matrices    = (StereometriaMatrix*)_locus(c,
            (statua->nodorum + I) * magnitudo(StereometriaMatrix));
        l.matrices  = matrices;
        distantia   = statua->radius * 2.2f;
        per (visus = ZEPHYRUM; visus < IV; visus++)
        {
            f32 gyrus = 30.0f + 95.0f * (f32)visus;
            f32 radii = gyrus * STEREOMETRIA_PI / 180.0f;

            /* cyclus primus in tempore vario; visus ultimus quies */
            statua_positura(statua,
                visus < III && statua->cyclorum ? ZEPHYRUM : -I,
                0.2f * (f32)visus, matrices);
            o = _oculus(
                statua->centrum.x + distantia * (f32)sin((f64)radii),
                statua->centrum.y + distantia * 0.4f,
                statua->centrum.z + distantia * (f32)cos((f64)radii),
                -gyrus, 20.0f);
            o.illuminatum  = VERUM;
            o.lux          = stereometria_vector(0.4f, 0.8f, 0.5f);
            CREDO_VERUM(statua_scaenam_pingere_oculo(&l, I, &o, LATA,
                ALTA, &p, c->piscina));
            CREDO_VERUM(_machina_pingere(&s, &l, I, &o, &numeri));
            r = _conferre(&s, &p);
            imprimere("    collatio: differentia %u, tecta %u,"
                " maxima %d, pictiones %u\n", r.differentia, r.tecta,
                r.maxima, numeri.pictiones);
            CREDO_MAIOR_I32(r.tecta, 1000u);
            CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / X);
            CREDO_AEQUALIS_I32(numeri.pictiones, p.partes_pictae);
            CREDO_AEQUALIS_I32(numeri.pictae, numeri.coacervatae);
            CREDO_AEQUALIS_I32(numeri.praeteritae,
                p.partes_praeteritae);
        }
    }
    _scaenam_claudere(&s);
}

/* partes extra visum praetereuntur, ut in pictore programmato */
interior vacuum
_sectio_sphaerae (
    CredoContextus* c)
{
    hic_manens constans f32  Z_LONGE[II] = { 0.0f, -50.0f };
                     Scaena  s;
                     Statua* q = _statuam_parare(c, II, Z_LONGE);
                     Statua* novem[IX];
         StereometriaMatrix  locationes[IX];
        StatuaScaenaPictura  p;
        StatuaPictrixNumeri  numeri;
               StatuaOculus  o;
                   Collatio  r;
                        i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.1f, 0.3f, 0.8f);
    q->materiae[ZEPHYRUM].bilateralis  = VERUM;
    q->materiae[I].bilateralis         = VERUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    /* novem in circulo circa oculum: pleraeque extra visum */
    o = _oculus(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 radii = (f32)k * 40.0f * STEREOMETRIA_PI / 180.0f;

        novem[k]       = q;
        locationes[k]  = stereometria_translatio(stereometria_vector(
            8.0f * (f32)sin((f64)radii), 0.0f,
            -8.0f * (f32)cos((f64)radii)));
    }
    r = _ambo(c, &s, novem, locationes, IX, &o, VERUM, &numeri, &p);
    imprimere("    praeteritae %u, pictae %u\n", p.partes_praeteritae,
        p.partes_pictae);
    CREDO_MAIOR_I32(p.partes_praeteritae, IV);
    CREDO_MAIOR_I32(p.partes_pictae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.praeteritae, p.partes_praeteritae);
    CREDO_AEQUALIS_I32(numeri.pictiones, p.partes_pictae);
    CREDO_AEQUALIS_I32(numeri.pictae, numeri.coacervatae);
    CREDO_MAIOR_I32(r.tecta, 200u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    /* sine sphaeris: omnes machinae dantur, pictura eadem */
    r = _ambo(c, &s, novem, locationes, IX, &o, FALSUM, &numeri, &p);
    CREDO_AEQUALIS_I32(numeri.praeteritae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, XVIII);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    _scaenam_claudere(&s);
}

/* sphaerae quas pictrix ipsa servat: eaedem ac computatae, per statuam,
 * semel; statua dimissa et locus alii datus veteres non reddit */
interior vacuum
_sectio_sphaerae_servatae (
    CredoContextus* c)
{
    hic_manens constans f32  Z_LONGE[III] = { 0.0f, -50.0f, 7.0f };
                     Scaena  s;
                     Statua* a = _statuam_parare(c, II, Z_LONGE);
                     Statua* b = _statuam_parare(c, III, Z_LONGE);
     constans StatuaSphaera* datae;
              StatuaSphaera* verae;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(a, c->piscina));
    CREDO_NECESSE(statua_finire(b, c->piscina));
    CREDO_GRADUS("imparata: nullae");
    CREDO_NIHIL(statua_pictrix_sphaerae(s.sp, a));
    CREDO_NIHIL(statua_pictrix_sphaerae(NIHIL, a));
    CREDO_NIHIL(statua_pictrix_sphaerae(s.sp, NIHIL));

    CREDO_GRADUS("parata: ut computatae, semel");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    datae = statua_pictrix_sphaerae(s.sp, a);
    verae = statua_sphaerae_partium(a, c->piscina);
    CREDO_NECESSE(datae != NIHIL && verae != NIHIL);
    CREDO_VERUM(memcmp(datae, verae, (memoriae_index)a->partium
        * magnitudo(StatuaSphaera)) == ZEPHYRUM);
    CREDO_VERUM(statua_pictrix_sphaerae(s.sp, a) == datae);

    CREDO_GRADUS("dimissa: nullae; locus alii datus: alterius");
    statua_pictrix_dimittere(s.sp, a);
    CREDO_NIHIL(statua_pictrix_sphaerae(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    datae = statua_pictrix_sphaerae(s.sp, b);
    verae = statua_sphaerae_partium(b, c->piscina);
    CREDO_NECESSE(datae != NIHIL && verae != NIHIL);
    CREDO_VERUM(memcmp(datae, verae, (memoriae_index)b->partium
        * magnitudo(StatuaSphaera)) == ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* praeparatio: imparata non pingitur; contentum idem res communes
 * habet; dimissio solvit; nimiae numerantur; argumenta prava */
interior vacuum
_sectio_praeparatio (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* a      = _statuam_parare(c, II, Z_DUO);
                 Statua* b      = _statuam_parare(c, II, Z_DUO);
                 Statua* vacua  = (Statua*)_locus(c, magnitudo(Statua));
                 Statua* ambae[II];
                     i8  pixela[XVI];
                     i8  alia[XVI];
           StatuaLocata* l;
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
           StatuaOculus  pravus;
                    i32  colorata = ZEPHYRUM;
                    i32  basis;
                    i32  k;

    si (!_scaenam(c, &s, III))
    {
        _sine_corpore(c);
        redde;
    }
    memset(pixela, 200, magnitudo(pixela));
    per (k = ZEPHYRUM; k < II; k++)
    {
        Statua* q = k ? b : a;

        q->texturae = (Imago*)_locus(c, II * magnitudo(Imago));
        q->texturarum = II;
        q->texturae[ZEPHYRUM].latitudo = II;
        q->texturae[ZEPHYRUM].altitudo = II;
        q->texturae[ZEPHYRUM].pixela = pixela;
        q->texturae[I] = q->texturae[ZEPHYRUM];
        q->materiae[ZEPHYRUM].textura = ZEPHYRUM;
        q->materiae[I].textura = I;
        CREDO_NECESSE(statua_finire(q, c->piscina));
    }
    CREDO_NECESSE(statua_finire(vacua, c->piscina));
    ambae[ZEPHYRUM]  = a;
    ambae[I]         = b;
    basis            = pictrix_res_vivae(s.pictrix);
    /* quindecim apparatus statuarum, caelum, aqua, flumen, nebula, tonus,
     * acies, purgator faciei, monstrator ordinis, duo trunci et duae copiae
     * instantiarum, scintilla cum copia sua; metae nondum creatae */
    CREDO_AEQUALIS_I32(basis, XXXII);

    CREDO_GRADUS("imparata: non pingitur, numeratur, error non est");
    l = _locatas(c, ambae, NIHIL, II, FALSUM);
    CREDO_FALSUM(statua_pictrix_parata(s.sp, a));
    CREDO_VERUM(_machina_pingere(&s, l, II, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.imparatae, II);
    CREDO_AEQUALIS_I32(numeri.pictiones, ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), ZEPHYRUM);

    CREDO_GRADUS("contentum idem: geometria una, textura una");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parata(s.sp, a));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, b));
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));    /* iterum: nihil */
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    CREDO_VERUM(_machina_pingere(&s, l, I, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.imparatae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, II);
    CREDO_AEQUALIS_I32(numeri.pictae, II);

    CREDO_GRADUS("nimiae: ultra maximum omittuntur et numerantur");
    CREDO_VERUM(_machina_pingere(&s, l, II, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, III);
    CREDO_AEQUALIS_I32(numeri.nimiae, I);

    CREDO_GRADUS("dimissio: res manent dum altera statua eas tenet");
    statua_pictrix_dimittere(s.sp, a);
    CREDO_FALSUM(statua_pictrix_parata(s.sp, a));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    CREDO_VERUM(_machina_pingere(&s, l, II, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.imparatae, I);
    CREDO_AEQUALIS_I32(numeri.pictae, II);
    statua_pictrix_dimittere(s.sp, b);
    statua_pictrix_dimittere(s.sp, b);              /* iterum: nihil */
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), ZEPHYRUM);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), ZEPHYRUM);

    CREDO_GRADUS("textus ab operario factus: geometria eadem est");
    CREDO_VERUM(statua_texere(b, c->piscina));
    CREDO_VERUM(b->textus != NIHIL && a->textus == NIHIL);
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
    statua_pictrix_dimittere(s.sp, a);
    l[ZEPHYRUM].statua = b;
    CREDO_VERUM(_machina_pingere(&s, l, I, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictae, II);
    l[ZEPHYRUM].statua = a;
    statua_pictrix_dimittere(s.sp, b);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);

    CREDO_GRADUS("pixela dimissa et mutata: textura nova legitur");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    memcpy(alia, pixela, magnitudo(alia));
    b->texturae[ZEPHYRUM].pixela  = alia;    /* idem alibi: communis */
    b->texturae[I].pixela         = alia;
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    statua_pictrix_dimittere(s.sp, a);
    memset(pixela, C, magnitudo(pixela));
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), II);
    statua_pictrix_omnes_dimittere(s.sp);
    memset(pixela, 200, magnitudo(pixela));

    CREDO_GRADUS("omnes dimittere: statuae ipsae non leguntur");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    /* imago fida: clavis eadem manet, textura una */
    CREDO_FALSUM(statua_pictrix_imagini_fidere(s.sp, NIHIL));
    CREDO_VERUM(statua_pictrix_imagini_fidere(s.sp, &b->texturae[
        ZEPHYRUM]));
    statua_pictrix_dimittere(s.sp, b);
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    statua_pictrix_omnes_dimittere(s.sp);
    statua_pictrix_omnes_dimittere(NIHIL);
    CREDO_FALSUM(statua_pictrix_parata(s.sp, a));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, b));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);

    /* post ultimam mutationem pixelorum: fides dum pictrix vivit manet */
    CREDO_GRADUS("imago fida: clavis eadem manet, textura una");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_FALSUM(statua_pictrix_imagini_fidere(s.sp, NIHIL));
    CREDO_VERUM(statua_pictrix_imagini_fidere(s.sp, &b->texturae[
        ZEPHYRUM]));
    statua_pictrix_dimittere(s.sp, b);
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    statua_pictrix_omnes_dimittere(s.sp);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);

    CREDO_GRADUS("textura ante statuam traditur, statua eandem tenet");
    CREDO_FALSUM(statua_pictrix_texturam_praesumere(NIHIL, a));
    CREDO_FALSUM(statua_pictrix_texturam_praesumere(s.sp, NIHIL));
    statua_pictrix_praesumptas_dimittere(NIHIL);
    CREDO_VERUM(statua_pictrix_texturam_praesumere(s.sp, a));
    CREDO_FALSUM(statua_pictrix_texturam_praesumere(s.sp, a));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, a));
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + I);
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    statua_pictrix_praesumptas_dimittere(s.sp);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
    statua_pictrix_dimittere(s.sp, a);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    CREDO_VERUM(statua_pictrix_texturam_praesumere(s.sp, a));
    statua_pictrix_omnes_dimittere(s.sp);
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);

    CREDO_GRADUS("statua vacua paratur sine rebus et nihil pingit");
    CREDO_VERUM(statua_pictrix_parare(s.sp, vacua));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    l[ZEPHYRUM].statua = vacua;
    CREDO_VERUM(_machina_pingere(&s, l, I, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.imparatae, ZEPHYRUM);
    l[ZEPHYRUM].statua = a;

    CREDO_GRADUS("statuae usque ad limitem: ultima recte pingitur");
    {
        /* inscriptio ultima (index supra CCLV) in clave pictionis
         * integra manere debet; priores dimittuntur, ut index falso
         * lectus sedem VACUAM inveniat */
        Statua** multae = (Statua**)_locus(c,
            STATUA_PICTRIX_STATUAE_MAXIMAE * magnitudo(Statua*));
           i32 paratae = ZEPHYRUM;

        statua_pictrix_omnes_dimittere(s.sp);
        per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
        {
            Statua* q = _statuam_parare(c, II, Z_DUO);

            q->texturae                    = a->texturae;
            q->texturarum                  = II;
            q->materiae[ZEPHYRUM].textura  = ZEPHYRUM;
            q->materiae[I].textura         = I;
            multae[k]                      = q;
            si (   statua_finire(q, c->piscina)
                && statua_pictrix_parare(s.sp, q))
            {
                paratae++;
            }
        }
        CREDO_AEQUALIS_I32(paratae, STATUA_PICTRIX_STATUAE_MAXIMAE);
        CREDO_AEQUALIS_I32(statua_pictrix_geometriae(s.sp), I);
        CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), I);
        /* una ultra limitem recusatur */
        CREDO_FALSUM(statua_pictrix_parare(s.sp, b));
        per (k = ZEPHYRUM; k + I < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
        {
            statua_pictrix_dimittere(s.sp, multae[k]);
        }
        l[ZEPHYRUM].statua = multae[STATUA_PICTRIX_STATUAE_MAXIMAE - I];
        CREDO_VERUM(_machina_pingere(&s, l, I, &o, &numeri));
        CREDO_AEQUALIS_I32(numeri.imparatae, ZEPHYRUM);
        CREDO_AEQUALIS_I32(numeri.pictiones, II);
        CREDO_AEQUALIS_I32(numeri.pictae, II);
        colorata = ZEPHYRUM;
        per (k = ZEPHYRUM; k < s.latitudo * s.altitudo; k++)
        {
            colorata += s.quadrum[k] != ALBUM ? I : ZEPHYRUM;
        }
        CREDO_MAIOR_I32(colorata, C);
        colorata = ZEPHYRUM;
        statua_pictrix_omnes_dimittere(s.sp);
        CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
        CREDO_VERUM(statua_pictrix_parare(s.sp, vacua));
        l[ZEPHYRUM].statua = a;
    }

    CREDO_GRADUS("argumenta prava negantur, nihil pingitur");
    CREDO_FALSUM(statua_pictrix_parare(s.sp, NIHIL));
    CREDO_FALSUM(statua_pictrix_parare(NIHIL, a));
    CREDO_NIHIL(statua_pictrix_creare(c->piscina, s.pictrix,
        ZEPHYRUM));
    CREDO_NIHIL(statua_pictrix_creare(NIHIL, s.pictrix, X));
    /* MEMORIA: statua parata et dimissa piscinam pictricis non auget
     * (mundus infinitus tesseras sine fine parat et dimittit) */
    {
        memoriae_index ante;
                   i32 iteratio;

        CREDO_VERUM(statua_pictrix_parare(s.sp, a));
        statua_pictrix_dimittere(s.sp, a);
        ante = piscina_summa_usus(c->piscina);
        per (iteratio = ZEPHYRUM; iteratio < CC; iteratio++)
        {
            CREDO_NECESSE(statua_pictrix_parare(s.sp, a));
            statua_pictrix_dimittere(s.sp, a);
        }
        CREDO_VERUM(piscina_summa_usus(c->piscina) == ante);
    }
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, ALBUM));
    pravus         = o;
    pravus.campus  = 0.0f;
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, l, I, &pravus, LATA,
        ALTA, &numeri));
    pravus        = o;
    pravus.prope  = 0.0f;
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, l, I, &pravus, LATA,
        ALTA, &numeri));
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, l, I, NIHIL, LATA, ALTA,
        &numeri));
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, l, I, &o, ZEPHYRUM,
        ALTA, &numeri));
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, NIHIL, I, &o, LATA,
        ALTA, &numeri));
    CREDO_FALSUM(statua_pictrix_pingere(NIHIL, l, I, &o, LATA, ALTA,
        &numeri));
    l[ZEPHYRUM].matrices = NIHIL;
    CREDO_FALSUM(statua_pictrix_pingere(s.sp, l, I, &o, LATA, ALTA,
        &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, ZEPHYRUM);
    CREDO_VERUM(statua_pictrix_pingere(s.sp, l, ZEPHYRUM, &o, LATA,
        ALTA, NIHIL));
    CREDO_VERUM(pictrix_quadrum_legere(s.pictrix, s.quadrum, CAPACITAS,
        &s.latitudo, &s.altitudo));
    per (k = ZEPHYRUM; k < s.latitudo * s.altitudo; k++)
    {
        colorata += s.quadrum[k] != ALBUM ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(colorata, ZEPHYRUM);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));

    /* destruere statuas adhuc paratas solvit (a manet parata) */
    _scaenam_claudere(&s);
}


/* ==================================================
 * Coacervatio et via lucis (gradus IV)
 * ================================================== */

/* statua eadem pluries posita: pictio una per partem, pictura eadem
 * ac programmatis; instantia speculata apparatum alium poscit.
 * Quadrata parva margines multos habent: finis differentiae hic
 * vicesima pars tectorum (matrix falsa centena pixela moveret) */
interior vacuum
_sectio_coacervatio (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, II, Z_DUO);
                 Statua* statuae[IV];
     StereometriaMatrix  locationes[IV];
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o;
               Collatio  r;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.9f, 0.3f, 0.1f);
    _colorare(q, I, 0.1f, 0.4f, 0.9f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    statuae[ZEPHYRUM] = statuae[I] = statuae[II] = statuae[III] = q;
    locationes[ZEPHYRUM] = stereometria_translatio(
        stereometria_vector(-2.6f, 0.0f, 0.0f));
    locationes[I] = stereometria_translatio(
        stereometria_vector(0.0f, 0.4f, -1.0f));
    locationes[II] = stereometria_translatio(
        stereometria_vector(2.6f, -0.3f, 0.5f));
    locationes[III] = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(0.0f, 2.4f, 0.0f)),
        stereometria_rotatio_y(0.5f));

    CREDO_GRADUS("tres positae, duae partes: duae pictiones");
    o              = _oculus(0.5f, 0.5f, 9.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    r = _ambo(c, &s, statuae, locationes, III, &o, FALSUM, &numeri,
        NIHIL);
    CREDO_MAIOR_I32(r.tecta, 600u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);
    CREDO_AEQUALIS_I32(numeri.pictiones, VI);
    CREDO_AEQUALIS_I32(numeri.coacervatae, II);
    CREDO_AEQUALIS_I32(numeri.pictae, II);

    CREDO_GRADUS("quarta gyrata: matrix sua cuique instantiae");
    r = _ambo(c, &s, statuae, locationes, IV, &o, FALSUM, &numeri,
        NIHIL);
    CREDO_MAIOR_I32(r.tecta, 800u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);
    CREDO_AEQUALIS_I32(numeri.pictiones, VIII);
    CREDO_AEQUALIS_I32(numeri.coacervatae, II);

    CREDO_GRADUS("instantia speculata: apparatus alius, pictiones IV");
    locationes[I].e[ZEPHYRUM] = -1.0f;
    r = _ambo(c, &s, statuae, locationes, III, &o, FALSUM, &numeri,
        NIHIL);
    CREDO_MAIOR_I32(r.tecta, 600u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XX);
    CREDO_AEQUALIS_I32(numeri.pictiones, VI);
    CREDO_AEQUALIS_I32(numeri.coacervatae, IV);
    CREDO_AEQUALIS_I32(numeri.pictae, IV);
    _scaenam_claudere(&s);
}

/* partes multae (ultra LXIV: digestio per octetos): quaeque statua,
 * pars et facies pictio una, quaeque instantia matricem suam servat */
#define MULTAE  60u

interior vacuum
_sectio_ordinatio (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* duae[II];
                 Statua* statuae[MULTAE];
     StereometriaMatrix  locationes[MULTAE];
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o;
               Collatio  r;
                    i32  k;

    si (!_scaenam(c, &s, C * II))
    {
        _sine_corpore(c);
        redde;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        duae[k] = _statuam_parare(c, II, Z_DUO);
        _colorare(duae[k], ZEPHYRUM, k ? 0.1f : 0.9f, 0.3f, 0.1f);
        _colorare(duae[k], I, 0.1f, k ? 0.9f : 0.4f, 0.9f);
        CREDO_NECESSE(statua_finire(duae[k], c->piscina));
    }
    per (k = ZEPHYRUM; k < MULTAE; k++)
    {
        statuae[k]     = duae[(k * VII / III) & I];
        locationes[k]  = stereometria_translatio(stereometria_vector(
            (f32)(k % X) * 2.6f - 11.7f,
            (f32)(k / X) * 2.6f - 6.5f, -(f32)(k % VII) * 0.3f));
        si (k % V == ZEPHYRUM)
        {
            locationes[k].e[ZEPHYRUM] = -1.0f;
        }
    }
    o              = _oculus(0.0f, 0.0f, 18.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    r = _ambo(c, &s, statuae, locationes, MULTAE, &o, FALSUM, &numeri,
        NIHIL);
    CREDO_MAIOR_I32(r.tecta, 1000u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / X);
    CREDO_AEQUALIS_I32(numeri.pictiones, MULTAE * II);
    CREDO_AEQUALIS_I32(numeri.coacervatae, VIII);
    CREDO_AEQUALIS_I32(numeri.pictae, VIII);
    _scaenam_claudere(&s);
}

/* lux probationis: omnia nulla; quod probatur additur */
interior StatuaPictrixLux
_lux_nulla (vacuum)
{
    StatuaPictrixLux l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.expositio  = 1.0f;
    l.emissio    = 1.0f;
    redde l;
}

interior vacuum
_tria (
    f32* scopus,
    f32  valor)
{
    scopus[ZEPHYRUM]  = valor;
    scopus[I]         = valor;
    scopus[II]        = valor;
}

/* locatas per viam lucis in rectangulum visus pingit et relegit */
interior b32
_lucem_pingere (
                       Scaena* s,
        constans StatuaLocata* l,
                          i32  numerus,
        constans StatuaOculus* o,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri)
{
    b32 bene;

    si (!pictrix_quadrum_incipere(s->pictrix, ALBUM))
    {
        redde FALSUM;
    }
    bene = statua_pictrix_scaenam_pingere(s->sp, l, numerus, o,
        VISUS_X, VISUS_Y, LATA, ALTA, lux, numeri);
    bene = pictrix_quadrum_legere(s->pictrix, s->quadrum, CAPACITAS,
        &s->latitudo, &s->altitudo) && bene;
    redde pictrix_praesentare(s->pictrix) && bene;
}

/* octetus ruber pixeli rectanguli visus */
interior i32
_octetus (
    constans Scaena* s,
                i32  x,
                i32  y)
{
    redde s->quadrum[(VISUS_Y + y) * s->latitudo + VISUS_X + x]
        & 0xFFu;
}

#define MEDIUM(s)   _octetus((s), LATA / II, ALTA / II)

/* nota picturae rectanguli visus: octeti rubri cum loco suo */
interior i32
_nota_visus (
    constans Scaena* s)
{
    i32 nota = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < ALTA; y++)
    {
        per (x = ZEPHYRUM; x < LATA; x++)
        {
            nota = nota * XXXI + _octetus(s, x, y) + I;
        }
    }
    redde nota;
}
#define ANGULUS(s)  _octetus((s), II, II)

/* quot pixela rectanguli visus octetum rubrum saltem 'limen'
 * habent */
interior i32
_lucida (
    constans Scaena* s,
                i32  limen)
{
    i32 x;
    i32 y;
    i32 n = ZEPHYRUM;

    per (y = ZEPHYRUM; y < ALTA; y++)
    {
        per (x = ZEPHYRUM; x < LATA; x++)
        {
            si (_octetus(s, x, y) >= limen)
            {
                n++;
            }
        }
    }
    redde n;
}

/* quot pixela dimidii sinistri (aut dextri) rectanguli visus
 * octetum rubrum saltem 'limen' habent */
interior i32
_lucida_lateris (
    constans Scaena* s,
                i32  limen,
                b32  dextrum)
{
    i32 x;
    i32 y;
    i32 n = ZEPHYRUM;

    per (y = ZEPHYRUM; y < ALTA; y++)
    {
        per (x = dextrum ? LATA / II : ZEPHYRUM;
            x < (dextrum ? LATA : LATA / II); x++)
        {
            si (_octetus(s, x, y) >= limen)
            {
                n++;
            }
        }
    }
    redde n;
}

/* x pixeli lucidi primi in ordine y rectanguli visus (LATA: nullum) */
interior i32
_ora_sinistra (
    constans Scaena* s,
                i32  y,
                i32  limen)
{
    i32 x;

    per (x = ZEPHYRUM; x < LATA; x++)
    {
        si (_octetus(s, x, y) >= limen)
        {
            frange;
        }
    }
    redde x;
}

/* ordo lucidus summus (aut imus) in columna media (ALTA: nullus) */
interior i32
_ordo_extremus (
    constans Scaena* s,
                i32  limen,
                b32  imus)
{
    i32 y;
    i32 ordo = ALTA;

    per (y = ZEPHYRUM; y < ALTA; y++)
    {
        si (_octetus(s, LATA / II, y) >= limen)
        {
            ordo = y;
            si (!imus)
            {
                frange;
            }
        }
    }
    redde ordo;
}

/* VERUM si valor a sperato non plus quam III differt */
interior b32
_prope (
    i32 valor,
    i32 speratus)
{
    redde valor + III >= speratus && valor <= speratus + III;
}

/* quot pixela fenestrae EXTRA rectangulum visus alba non sunt */
interior i32
_extra_mutata (
    constans Scaena* s)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < s->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < s->latitudo; x++)
        {
            si (   (x < VISUS_X || x >= VISUS_X + LATA || y < VISUS_Y
                    || y >= VISUS_Y + ALTA)
                && s->quadrum[y * s->latitudo + x] != ALBUM)
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

/* Valores sperati: lux linearis L per curvam toni et in colores
 * schirmi. L = 1: 232; L = 0.5: 206; L = 0: 0. Sine tono (meta lucis
 * monstrata): L = 1: 255; L = 0.5: 188. */
interior vacuum
_sectio_lucis (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
                 Statua* t = _statuam_parare(c, I, Z_UNUM);
                 Statua* e = _statuam_parare(c, I, Z_UNUM);
                 Statua* u = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata* l;
           StatuaLocata* lt;
           StatuaLocata* le;
           StatuaLocata* lu;
     StereometriaMatrix  supina;
    StatuaPictrixNumeri  numeri;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                     i8* pixela   = (i8*)_locus(c, XVI);
                     i8* obscura  = (i8*)_locus(c, XVI);
                    i32  adversa;
                    i32  obliqua;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    /* textura cinerea 188: in luce lineari 0.5 */
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        pixela[k] = (i8)((k & III) == III ? 255u : 188u);
    }
    t->texturae = (Imago*)_locus(c, magnitudo(Imago));
    t->texturarum = I;
    t->texturae[ZEPHYRUM].latitudo = II;
    t->texturae[ZEPHYRUM].altitudo = II;
    t->texturae[ZEPHYRUM].pixela = pixela;
    t->materiae[ZEPHYRUM].textura = ZEPHYRUM;
    CREDO_NECESSE(statua_finire(t, c->piscina));
    /* textura obscura 10: sub limine 0.04045 conversionis, ubi pars
     * recta (c / 12.92) valet: 10 / 255 / 12.92 = 0.0030353 */
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        obscura[k] = (i8)((k & III) == III ? 255u : 10u);
    }
    u->texturae = (Imago*)_locus(c, magnitudo(Imago));
    u->texturarum = I;
    u->texturae[ZEPHYRUM].latitudo = II;
    u->texturae[ZEPHYRUM].altitudo = II;
    u->texturae[ZEPHYRUM].pixela = obscura;
    u->materiae[ZEPHYRUM].textura = ZEPHYRUM;
    CREDO_NECESSE(statua_finire(u, c->piscina));
    _colorare(e, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    e->materiae[ZEPHYRUM].emissiva = VERUM;
    CREDO_NECESSE(statua_finire(e, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_VERUM(statua_pictrix_parare(s.sp, t));
    CREDO_VERUM(statua_pictrix_parare(s.sp, e));
    CREDO_VERUM(statua_pictrix_parare(s.sp, u));
    lu             = _locatas(c, &u, NIHIL, I, FALSUM);
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    lt             = _locatas(c, &t, NIHIL, I, FALSUM);
    le             = _locatas(c, &e, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;

    CREDO_GRADUS("sol adversus: lux I; fundus caeli nullus niger");
    lux = _lux_nulla();
    _tria(lux.sol, 1.0f);
    o.lux = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    adversa = MEDIUM(&s);
    imprimere("    adversa %u, angulus %u\n", adversa, ANGULUS(&s));
    CREDO_VERUM(_prope(adversa, 232u));
    CREDO_AEQUALIS_I32(ANGULUS(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    CREDO_AEQUALIS_I32(numeri.coacervatae, I);
    CREDO_AEQUALIS_I32(numeri.pictae, I);

    CREDO_GRADUS("sol LX gradibus obliquus: cosinus dimidius");
    o.lux = stereometria_vector(0.8660254f, 0.0f, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    obliqua = MEDIUM(&s);
    imprimere("    obliqua %u\n", obliqua);
    CREDO_VERUM(_prope(obliqua, 206u));
    CREDO_MINOR_I32(obliqua, adversa);

    CREDO_GRADUS("sol a tergo: nihil");
    o.lux = stereometria_vector(0.0f, 0.0f, -1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);

    CREDO_GRADUS("color materiae linearis multiplicat");
    o.lux = stereometria_vector(0.0f, 0.0f, 1.0f);
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    _colorare(q, ZEPHYRUM, 1.0f, 1.0f, 1.0f);

    CREDO_GRADUS("textura ex coloribus schirmi in lucem: 188 -> 0.5");
    CREDO_NECESSE(_lucem_pingere(&s, lt, I, &o, &lux, NIHIL));
    imprimere("    texturata %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));

    /* sol centuplex: lux 0.30353, per curvam toni 177 (constans
     * prava, ut 10 pro 12.92, 193 daret) */
    CREDO_GRADUS("textura obscura: pars recta conversionis, 10 ->"
        " 0.0030353");
    _tria(lux.sol, 100.0f);
    CREDO_NECESSE(_lucem_pingere(&s, lu, I, &o, &lux, NIHIL));
    imprimere("    texturata obscura %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 177u));
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("expositio lucem multiplicat");
    lux.expositio = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    lux.expositio = 1.0f;

    CREDO_GRADUS("emissiva: sine sole lucet, vis emissionis");
    lux          = _lux_nulla();
    lux.emissio  = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, le, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 232u));
    lux.emissio = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, le, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));

    CREDO_GRADUS("caelum et humus secundum normalem: facies erecta");
    lux = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));

    CREDO_GRADUS("facies supina desuper visa: caelum totum, humus"
        " nulla");
    supina = stereometria_rotatio_x(-STEREOMETRIA_PI / 2.0f);
    l[ZEPHYRUM].locatio = supina;
    o = _oculus(0.0f, 4.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.0f, 1.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    supina sub caelo %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 232u));
    lux = _lux_nulla();
    _tria(lux.humus, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    _tria(lux.sol, 1.0f);
    lux.humus[ZEPHYRUM]  = 0.0f;
    lux.humus[I]         = 0.0f;
    lux.humus[II]        = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 232u));
    l[ZEPHYRUM].locatio = stereometria_identitas();

    CREDO_GRADUS("facies erecta oblique desuper visa: caelum"
        " dimidium manet (sursum MUNDI, non oculi)");
    lux = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    o              = _oculus(0.0f, 2.8284271f, 2.8284271f, 0.0f, 45.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    erecta oblique visa %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));

    CREDO_GRADUS("lux ordinaria: facies soli adversa clarior");
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, NIHIL, NIHIL));
    adversa  = MEDIUM(&s);
    o.lux    = stereometria_vector(0.0f, 0.0f, -1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, NIHIL, NIHIL));
    CREDO_MAIOR_I32(adversa, MEDIUM(&s) + XL);
    CREDO_MAIOR_I32(MEDIUM(&s), ZEPHYRUM);
    CREDO_MAIOR_I32(ANGULUS(&s), ZEPHYRUM);

    CREDO_GRADUS("argumenta prava: nihil pingitur");
    CREDO_FALSUM(statua_pictrix_scaenam_pingere(NIHIL, l, I, &o,
        VISUS_X, VISUS_Y, LATA, ALTA, NIHIL, NIHIL));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, ALBUM));
    CREDO_FALSUM(statua_pictrix_scaenam_pingere(s.sp, l, I, NIHIL,
        VISUS_X, VISUS_Y, LATA, ALTA, NIHIL, NIHIL));
    CREDO_FALSUM(statua_pictrix_scaenam_pingere(s.sp, l, I, &o,
        VISUS_X, VISUS_Y, ZEPHYRUM, ALTA, NIHIL, NIHIL));
    CREDO_FALSUM(statua_pictrix_scaenam_pingere(s.sp, NIHIL, I, &o,
        VISUS_X, VISUS_Y, LATA, ALTA, NIHIL, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, ZEPHYRUM);
    CREDO_VERUM(pictrix_quadrum_legere(s.pictrix, s.quadrum, CAPACITAS,
        &s.latitudo, &s.altitudo));
    CREDO_AEQUALIS_I32(MEDIUM(&s), 255u);
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    _scaenam_claudere(&s);
}

/* summa octetorum rubrorum rectanguli visus */
interior i32
_summa (
    constans Scaena* s)
{
    i32 x;
    i32 y;
    i32 n = ZEPHYRUM;

    per (y = ZEPHYRUM; y < ALTA; y++)
    {
        per (x = ZEPHYRUM; x < LATA; x++)
        {
            n += _octetus(s, x, y);
        }
    }
    redde n;
}

/* MATERIA PHYSICA (project-specs/materiae-spec.md). Quadratum album
 * erectum, oculus et sol adversi: in medio normalis, directio ad
 * oculum, ad lucem et media omnes eaedem sunt, ergo lux manu
 * computatur. Quaeque lux sperata per materiam HEBETEM sine luce
 * speculari eiusdem lucis pingitur et confertur (curva toni eadem). */
interior i32
_relatum (
                Scaena* s,
                Statua* q,
    constans StatuaLocata* l,
    constans StatuaOculus* o,
    constans StatuaPictrixLux* lux,
                   f32  color)
{
    StatuaPictrixLux plana = *lux;
       StatuaMateria salva = q->materiae[ZEPHYRUM];
                 i32 valor = M;

    plana.nitor                             = 0.0f;
    q->materiae[ZEPHYRUM].nitor             = 0.0f;
    q->materiae[ZEPHYRUM].metallum          = 0.0f;
    q->materiae[ZEPHYRUM].tabula_normalium  = ZEPHYRUM;
    q->materiae[ZEPHYRUM].tabula_physica    = ZEPHYRUM;
    _colorare(q, ZEPHYRUM, color, color, color);
    si (_lucem_pingere(s, l, I, o, &plana, NIHIL))
    {
        valor = MEDIUM(s);
    }
    q->materiae[ZEPHYRUM] = salva;
    redde valor;
}

interior vacuum
_sectio_materia (
    CredoContextus* c)
{
              Scaena  s;
              Statua* q = _statuam_parare(c, I, Z_UNUM);
        StatuaLocata* l;
    StatuaPictrixLux  lux;
        StatuaOculus  o;
                 i32  medium;
                 i32  latus;
                 i32  plana;
                 i32  summa;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    /* lux ordinaria lucem specularem plenam habet */
    CREDO_VERUM(statua_pictrix_lux_ordinaria().nitor == 1.0f);

    CREDO_GRADUS("lux specularis nulla: nitor et metallum materiae"
        " nihil mutant");
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plana                           = MEDIUM(&s);
    summa                           = _summa(&s);
    q->materiae[ZEPHYRUM].nitor     = 0.75f;
    q->materiae[ZEPHYRUM].metallum  = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plana);
    CREDO_AEQUALIS_I32(_summa(&s), summa);
    lux.nitor = 1.0f;

    /* asperitas I: GGX planum (I), visibilitas 0.25, Fresnel 0.04:
     * specularis 0.01; diffusa 0.5 * 0.96; summa 0.49 */
    CREDO_GRADUS("hebes non metallica: 0.5 * 0.96 + 0.01 = 0.49");
    q->materiae[ZEPHYRUM].nitor     = 0.0f;
    q->materiae[ZEPHYRUM].metallum  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    hebes %u (plana %u)\n", medium, plana);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.49f)));

    /* asperitas 0.25: GGX in medio CCLVI, per visibilitatem 0.25
     * LXIV, ad XXIV coactum; 0.04 * 24 = 0.96; cum diffusa 0.48:
     * 1.44. Extra medium directio media a normali declinat et
     * fulgor cadit */
    CREDO_GRADUS("nitida: fulgor in medio 1.44, extra medium minor");
    q->materiae[ZEPHYRUM].nitor = 0.75f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium  = MEDIUM(&s);
    latus   = _octetus(&s, LATA / II + XVI, ALTA / II + XVI);
    imprimere("    nitida medium %u, latus %u\n", medium, latus);
    CREDO_MAIOR_I32(latus, ZEPHYRUM);
    CREDO_MAIOR_I32(medium, latus + X);
    CREDO_MAIOR_I32(medium, plana + X);
    /* fulgor circa medium symmetricus */
    CREDO_VERUM(_prope(latus, _octetus(&s, LATA / II - XVI,
        ALTA / II - XVI)));
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 1.44f)));

    /* nitor plenus (asperitas ad 0.08 coacta): fulgor angustus, in
     * latere fere nullus - diffusa sola 0.48. Asperitas minima
     * maior fulgorem ad latus ferret */
    CREDO_GRADUS("speculum: fulgor angustus, latus diffusa sola");
    q->materiae[ZEPHYRUM].nitor = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium  = MEDIUM(&s);
    latus   = _octetus(&s, LATA / II + XVI, ALTA / II + XVI);
    imprimere("    speculum medium %u, latus %u\n", medium, latus);
    CREDO_VERUM(_prope(latus, _relatum(&s, q, l, &o, &lux, 0.48f)));
    q->materiae[ZEPHYRUM].nitor = 0.75f;

    /* vis dimidia: specularis 0.04 * 24 * 0.5 = 0.48; diffusa
     * 0.5 * (1 - 0.04 * 0.5) = 0.49: summa 0.97 */
    CREDO_GRADUS("vis lucis specularis dimidia: 0.97");
    lux.nitor = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.97f)));
    lux.nitor = 1.0f;

    /* metallum: Fresnel ex colore (0.5), diffusa nulla: hebes
     * 0.5 * 0.25 = 0.125 */
    CREDO_GRADUS("metallum hebes: diffusa nulla, 0.125");
    q->materiae[ZEPHYRUM].nitor     = 0.0f;
    q->materiae[ZEPHYRUM].metallum  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    metallum %u\n", medium);
    CREDO_MINOR_I32(medium + X, plana);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.125f)));

    /* sol a tergo: nec diffusa nec specularis */
    CREDO_GRADUS("sol a tergo: nitida nihil reddit");
    q->materiae[ZEPHYRUM].nitor = 0.75f;
    q->materiae[ZEPHYRUM].metallum = 0.0f;
    o.lux = stereometria_vector(0.0f, 0.0f, -1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    o.lux = stereometria_vector(0.0f, 0.0f, 1.0f);

    /* lux ambiens specularis: materia NIGRA sub caelo et humo
     * aequis (I): diffusa nulla, Fresnel 0.04 in medio */
    CREDO_GRADUS("nigra sub caelo: reflexio 0.04, sine vi nulla");
    lux = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    _tria(lux.humus, 1.0f);
    lux.nitor                    = 1.0f;
    q->materiae[ZEPHYRUM].nitor  = 0.0f;
    _colorare(q, ZEPHYRUM, 0.0f, 0.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    nigra sub caelo %u\n", medium);
    CREDO_MAIOR_I32(medium, ZEPHYRUM);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.04f)));
    lux.nitor = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);

    /* metallum sub caelo: diffusa ambiens NULLA, reflexio ex
     * colore (0.5): 0.5 (cum diffusa manente 0.75 esset) */
    CREDO_GRADUS("metallum sub caelo: reflexio sola, 0.5");
    lux.nitor                       = 1.0f;
    q->materiae[ZEPHYRUM].metallum  = 1.0f;
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    metallum sub caelo %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.5f)));
    CREDO_MINOR_I32(medium + V, _relatum(&s, q, l, &o, &lux, 0.75f));
    q->materiae[ZEPHYRUM].metallum = 0.0f;
    _colorare(q, ZEPHYRUM, 0.0f, 0.0f, 0.0f);

    /* facies supina desuper visa: directio reflexa SURSUM, ergo
     * caelum solum (humus nulla) reflectitur: 0.04. Signum
     * reflexionis inversum humum (nihil) daret */
    CREDO_GRADUS("supina nigra: caelum reflectitur, humus non");
    lux = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    lux.nitor = 1.0f;
    l[ZEPHYRUM].locatio = stereometria_rotatio_x(
        -STEREOMETRIA_PI / 2.0f);
    o              = _oculus(0.0f, 4.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    supina nigra %u\n", medium);
    CREDO_MAIOR_I32(medium, ZEPHYRUM);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.04f)));
    _scaenam_claudere(&s);
}

/* TABULAE materiae (gradus II). Quadratum erectum: u cum x crescit,
 * v cum y DECRESCIT (summum imaginis sursum). Tabulae pixeli unius,
 * ergo valor ubique idem et lux manu computatur:
 *   0 relevum viride (0, 0.6, 0.8): normalis ad SUMMUM imaginis
 *   1 relevum rubrum (0.6, 0, 0.8): normalis ad u crescens
 *   2 physica: obscuratio 0.5, asperitas 0.25, metallum I
 *   3 physica: obscuratio 0.5, asperitas I, metallum 0.5 */
interior vacuum
_sectio_tabulae (
    CredoContextus* c)
{
    hic_manens i8 PIXELA[IV][IV] = {
        { 128, 204, 230, 255 },
        { 204, 128, 230, 255 },
        { 128, 64, 255, 255 },
        { 128, 255, 128, 255 }
    };
              Scaena  s;
              Statua* q = _statuam_parare(c, I, Z_UNUM);
       StatuaMateria* m = &q->materiae[ZEPHYRUM];
        StatuaLocata* l;
    StatuaPictrixLux  lux;
        StatuaOculus  o;
                 i32  medium;
                 i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    q->texturae    = (Imago*)_locus(c, IV * magnitudo(Imago));
    q->texturarum  = IV;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        q->texturae[k].latitudo  = I;
        q->texturae[k].altitudo  = I;
        q->texturae[k].pixela    = PIXELA[k];
    }
    m->tabula_normalium  = I;
    m->tabula_physica    = III;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), IV);
    m->tabula_physica  = ZEPHYRUM;
    m->vis_normalium   = 1.0f;
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    /* sol secundum normalem declinatam: incidentia I (plana 0.8);
     * ex parte adversa 0.8 * 0.8 - 0.6 * 0.6 = 0.28. Imago relata
     * (_relatum) PLANA sub eodem sole pingitur, incidentia 0.8:
     * color eius ergo lux sperata per 0.8 divisa est (0.5 / 0.8 =
     * 0.625; 0.14 / 0.8 = 0.175) */
    CREDO_GRADUS("relevum viride: normalis ad summum imaginis");
    o.lux = stereometria_vector(0.0f, 0.6f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    viride sursum %u", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.625f)));
    o.lux = stereometria_vector(0.0f, -0.6f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere(", deorsum %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.175f)));

    CREDO_GRADUS("relevum rubrum: normalis ad u crescens");
    m->tabula_normalium  = II;
    o.lux                = stereometria_vector(0.6f, 0.0f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    rubrum dextrorsum %u", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.625f)));
    o.lux = stereometria_vector(-0.6f, 0.0f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere(", sinistrorsum %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.175f)));

    /* vis dimidia: (0.3, 0, 0.8) normata = (0.351, 0, 0.936). Sol
     * ex parte ADVERSA (ubi vis plurimum mutat): incidentia
     * 0.8 * 0.936 - 0.6 * 0.351 = 0.538 (vis plena 0.28, plana
     * 0.8); color relatus 0.538 * 0.5 / 0.8 = 0.336 */
    CREDO_GRADUS("vis dimidia declinationem minuit; vis nulla et"
        " commutator planam reddunt");
    o.lux             = stereometria_vector(-0.6f, 0.0f, 0.8f);
    m->vis_normalium  = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    vis dimidia %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux,
        0.336f)));
    m->vis_normalium = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), _relatum(&s, q, l, &o, &lux,
        0.5f)));
    m->vis_normalium = 1.0f;
    lux.sine_tabulis = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), _relatum(&s, q, l, &o, &lux,
        0.5f)));
    lux.sine_tabulis  = FALSUM;

    /* quadratum supinum desuper visum: summum imaginis nunc ad z
     * NEGATIVUM mundi spectat, ergo normalis (0, 0.8, -0.6). Spatium
     * oculi aliud est: relevum cum facie vertitur */
    CREDO_GRADUS("supina: relevum cum facie vertitur");
    m->tabula_normalium = I;
    l[ZEPHYRUM].locatio = stereometria_rotatio_x(
        -STEREOMETRIA_PI / 2.0f);
    o              = _oculus(0.0f, 4.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.8f, -0.6f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    supina ad summum %u", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.625f)));
    o.lux = stereometria_vector(0.0f, 0.8f, 0.6f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere(", ad imum %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.175f)));
    l[ZEPHYRUM].locatio  = stereometria_identitas();
    o                    = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum        = VERUM;
    o.lux                = stereometria_vector(0.0f, 0.0f, 1.0f);
    m->tabula_normalium  = ZEPHYRUM;

    /* tabula physica II: asperitas materiae (I) per 0.25 tabulae:
     * fulgor ut nitor 0.75 - 1.44. Metallum materiae ZEPHYRUM:
     * caeruleum tabulae (I) nihil valet */
    CREDO_GRADUS("tabula physica: asperitas per tabulam; metallum"
        " materiae nullum manet");
    lux.nitor          = 1.0f;
    m->tabula_physica  = III;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    asperitas tabulae %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 1.44f)));
    lux.sine_tabulis = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), _relatum(&s, q, l, &o, &lux,
        0.49f)));
    lux.sine_tabulis = FALSUM;

    /* tabula III: metallum materiae I per 0.502 tabulae: Fresnel
     * basis 0.04 + 0.46 * 0.502 = 0.271; specularis 0.271 * 0.25;
     * diffusa 0.5 * 0.729 * 0.498: summa 0.249 */
    CREDO_GRADUS("tabula physica: metallum per tabulam");
    m->metallum        = 1.0f;
    m->tabula_physica  = IV;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    metallum tabulae %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.249f)));
    m->metallum = 0.0f;

    /* obscuratio: rubrum 0.502 lucem ambientem minuit, solem non */
    CREDO_GRADUS("obscuratio lucem ambientem minuit, solem non");
    lux = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    _tria(lux.humus, 1.0f);
    m->obscuratio = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    obscuratio plena %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.251f)));
    m->obscuratio = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), _relatum(&s, q, l, &o, &lux,
        0.3755f)));
    lux = _lux_nulla();
    _tria(lux.sol, 1.0f);
    m->obscuratio = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), _relatum(&s, q, l, &o, &lux,
        0.5f)));
    statua_pictrix_dimittere(s.sp, q);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* COLOR E LONGINQUO LENIS: tessellae albae et nigrae, quarum plures in
 * pixelum cadunt. Pixela proxima inter album et nigrum vacillant;
 * leniter lecta grisea sunt. Prope pictura eadem */
#define TESSELLARUM CCLVI

interior i32
_varietas (
    constans Scaena* s)
{
    i32 minimus = CCLVI;
    i32 maximus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        i32 v = _octetus(s, LATA / II - VIII + k, ALTA / II + k % V);

        minimus = v < minimus ? v : minimus;
        maximus = v > maximus ? v : maximus;
    }
    redde maximus - minimus;
}

interior vacuum
_sectio_procul (
    CredoContextus* c)
{
              Scaena  s;
              Statua* q = _statuam_parare(c, I, Z_UNUM);
       StatuaMateria* m = &q->materiae[ZEPHYRUM];
        StatuaLocata* l;
    StatuaPictrixLux  lux;
        StatuaOculus  o;
                  i8* pixela;
                 i32* proxima;
                 i32  cruda;
                 i32  mixta;
                 i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    pixela = (i8*)_locus(c, TESSELLARUM * TESSELLARUM * IV);
    per (k = ZEPHYRUM; k < TESSELLARUM * TESSELLARUM; k++)
    {
        b32 alba = ((k % TESSELLARUM + k / TESSELLARUM) & I)
            != ZEPHYRUM;

        memset(pixela + k * IV, alba ? 255 : ZEPHYRUM, III);
        pixela[k * IV + III] = 255;
    }
    q->texturae = (Imago*)_locus(c, magnitudo(Imago));
    q->texturarum = I;
    q->texturae[ZEPHYRUM].latitudo = TESSELLARUM;
    q->texturae[ZEPHYRUM].altitudo = TESSELLARUM;
    q->texturae[ZEPHYRUM].pixela = pixela;
    m->textura = ZEPHYRUM;
    m->repetit_s = VERUM;
    m->repetit_t = VERUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 3.1f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 0.8f);

    CREDO_GRADUS("e longinquo: pixela proxima vacillant, lenia non");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    cruda = _varietas(&s);
    statua_pictrix_dimittere(s.sp, q);
    m->procul_lenis = VERUM;
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mixta = _varietas(&s);
    imprimere("    varietas cruda %u, lenis %u\n", cruda, mixta);
    CREDO_VERUM(cruda > C);
    CREDO_VERUM(mixta < XXX);

    /* texellum pixela multa implet */
    CREDO_GRADUS("prope: pictura eadem");
    o              = _oculus(0.0f, 0.0f, 0.04f, 0.0f, 0.0f);
    o.prope        = 0.005f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    proxima        = (i32*)_locus(c, LATA * ALTA * magnitudo(i32));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    per (k = ZEPHYRUM; k < LATA * ALTA; k++)
    {
        proxima[k] = _octetus(&s, k % LATA, k / LATA);
    }
    CREDO_VERUM(_varietas(&s) > C);
    m->procul_lenis = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    cruda = ZEPHYRUM;
    per (k = ZEPHYRUM; k < LATA * ALTA; k++)
    {
        cruda += proxima[k] != _octetus(&s, k % LATA, k / LATA)
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(cruda, ZEPHYRUM);
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

/* caelum, transitus exstincti, metae monstratae */
/* lineam mediam visus legit: quot transitus inter pixela obscura
 * (infra 'imum') et clara (supra 'summum') sunt, et utrum pixelum
 * primum non medium clarum fuerit. Fundus (niger, 0) non numeratur */
interior i32
_fasciae (
    constans Scaena* s,
                i32  imum,
                i32  summum,
                b32* prima_clara)
{
    i32 x;
    i32 transitus  = ZEPHYRUM;
    s32 status     = -I;

    per (x = ZEPHYRUM; x < LATA; x++)
    {
        i32 v = _octetus(s, x, ALTA / II);
        s32 novus;

        si (v == ZEPHYRUM || (v >= imum && v <= summum))
        {
            perge;
        }
        novus = v > summum ? I : ZEPHYRUM;
        si (status < ZEPHYRUM)
        {
            *prima_clara = novus == I;
        }
        alioquin si (novus != status)
        {
            transitus++;
        }
        status = novus;
    }
    redde transitus;
}

/* amplitudo lineae mediae: octetus maximus minus minimus, fundo
 * (0) praeterito */
interior i32
_amplitudo (
    constans Scaena* s)
{
    i32 x;
    i32 minimus = 255u;
    i32 maximus = ZEPHYRUM;

    per (x = ZEPHYRUM; x < LATA; x++)
    {
        i32 v = _octetus(s, x, ALTA / II);

        si (v == ZEPHYRUM)
        {
            perge;
        }
        minimus = v < minimus ? v : minimus;
        maximus = v > maximus ? v : maximus;
    }
    redde maximus > minimus ? maximus - minimus : ZEPHYRUM;
}

/* MATERIA PROIECTA (project-specs/materia-proiecta-spec.md).
 * Quadratum erectum (-1 .. 1), textura II x I: pixelum sinistrum
 * obscurum, dextrum clarum. Per coordinatas: sinistra obscura,
 * transitus unus. Proiecta per locum x: u = x / tegula, repetens. */
interior vacuum
_sectio_proiecta (
    CredoContextus* c)
{
    i8 pixela[VIII] = {
        20, 20, 20, 255, 160, 160, 160, 255
    };
                  i8  normales[IV] = { 128, 204, 230, 255 };
              Scaena  s;
              Statua* q = _statuam_parare(c, I, Z_UNUM);
       StatuaMateria* m = &q->materiae[ZEPHYRUM];
        StatuaLocata* l;
    StatuaPictrixLux  lux;
        StatuaOculus  o;
                 i32  medium;
                 i32  aperta;
                 i32  tecta;
                 i32  striae;
                 b32  clara = FALSUM;
                 i32  x;
                 i32  tonus;
                 i32  mixta;
                 i32  sola;
  StereometriaMatrix  motus;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    q->texturae = (Imago*)_locus(c, II * magnitudo(Imago));
    q->texturarum = II;
    q->texturae[ZEPHYRUM].latitudo = II;
    q->texturae[ZEPHYRUM].altitudo = I;
    q->texturae[ZEPHYRUM].pixela = pixela;
    q->texturae[I].latitudo = I;
    q->texturae[I].altitudo = I;
    q->texturae[I].pixela = normales;
    m->textura = ZEPHYRUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("per coordinatas: sinistra obscura, transitus unus");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), I);
    CREDO_FALSUM(clara);

    /* tegula II: u = x / II; x in [-1, 0) pixelum DEXTRUM texturae
     * (u repetens 0.5 .. 1) - ordo versus, leniter lecta */
    CREDO_GRADUS("proiecta, tegula II: sinistra clara, transitus unus");
    m->proiecta = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), I);
    CREDO_VERUM(clara);

    CREDO_GRADUS("tegula I: quattuor fasciae; tegula dimidia: octo");
    m->proiecta = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), III);
    CREDO_FALSUM(clara);
    m->proiecta = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), VII);

    /* locus IN STATUA, non in mundo: statua dimidia tegula mota
     * fascias secum fert (in mundo ordo verteretur) */
    CREDO_GRADUS("statua mota fascias secum fert");
    m->proiecta = 1.0f;
    motus = stereometria_translatio(stereometria_vector(0.5f, 0.0f,
        0.0f));
    l = _locatas(c, &q, &motus, I, FALSUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), III);
    CREDO_FALSUM(clara);
    l = _locatas(c, &q, NIHIL, I, FALSUM);

    /* relevum per proiectionem: viride sursum (y crescens) declinat,
     * ut per coordinatas (sectio tabulae): 0.625 et 0.175 */
    CREDO_GRADUS("relevum proiectum: viride sursum");
    m->textura           = -I;
    m->tabula_normalium  = II;
    m->vis_normalium     = 1.0f;
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    o.lux = stereometria_vector(0.0f, 0.6f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere("    viride sursum %u", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.625f)));
    o.lux = stereometria_vector(0.0f, -0.6f, 0.8f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    medium = MEDIUM(&s);
    imprimere(", deorsum %u\n", medium);
    CREDO_VERUM(_prope(medium, _relatum(&s, q, l, &o, &lux, 0.175f)));
    m->tabula_normalium  = ZEPHYRUM;
    m->textura           = ZEPHYRUM;
    _colorare(q, ZEPHYRUM, 1.0f, 1.0f, 1.0f);
    o.lux = stereometria_vector(0.0f, 0.0f, 1.0f);

    /* PLANUM secundum faciem eligitur: quadratum in plano x = 0
     * (per z et y extentum), instantia circa y versa ut oculum
     * spectet. Planum x legit u = z: fasciae; planum z (u = x = 0)
     * colorem unum daret */
    CREDO_GRADUS("facies ad x versa per planum x legitur");
    statua_pictrix_dimittere(s.sp, q);
    per (x = ZEPHYRUM; x < IV; x++)
    {
        f32 t = q->positiones[x * III];

        q->positiones[x * III]       = q->positiones[x * III + II];
        q->positiones[x * III + II]  = t;
    }
    m->bilateralis  = VERUM;
    m->proiecta     = 1.0f;
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    motus  = stereometria_rotatio_y(1.5707963f);
    l      = _locatas(c, &q, &motus, I, FALSUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_fasciae(&s, L, 140u, &clara), III);

    /* MIXTIO MENSURARUM. Tegula 0.0125: fasciae primae pixelo
     * minores, color unus (gradus minores: statua cum proiecta
     * parata est, ergo textura eos habet). Sine textura (grisea)
     * solus TONUS variat; cum fasciis lectio MAIOR (tegula 0.2,
     * fasciae plurium pixelorum) ubi strepitus eam admittit
     * apparet, ergo amplitudo multo maior */
    CREDO_GRADUS("mixtio mensurarum: tonus, deinde lectio maior");
    m->proiecta = 0.0125f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sola       = _amplitudo(&s);
    m->mixtio  = 16.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mixta  = _amplitudo(&s);
    x      = _fasciae(&s, 70u, 90u, &clara);
    imprimere("    fasciae lectionis maioris %u\n", x);
    /* fasciae lectionis maioris per planum QUOD FACIEM REGIT
     * leguntur: planum aliud colorem unum daret, maculas paucas */
    CREDO_VERUM(x >= VII);
    m->textura = -I;
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    tonus      = _amplitudo(&s);
    m->mixtio  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    amplitudo: sola %u, mixta %u, tonus %u, alba %u\n",
        sola, mixta, tonus, _amplitudo(&s));
    CREDO_AEQUALIS_I32(_amplitudo(&s), ZEPHYRUM);
    CREDO_VERUM(sola <= XX);
    CREDO_VERUM(tonus >= IV && tonus <= XL);
    CREDO_VERUM(mixta >= tonus + XX);
    CREDO_VERUM(sola + XX <= mixta);

    /* TEMPESTAS: coordinatae pondera sunt (s expositio, t stria).
     * Facies erecta grisea: aperta sine stria non mutatur; TECTA
     * (expositio 0) obscurior; STRIA plena columnas obscuras dat
     * (amplitudo magna); vis 0 pondera neglegit */
    CREDO_GRADUS("tempestas: tecta obscurantur, striae descendunt");
    aperta = MEDIUM(&s);
    statua_pictrix_dimittere(s.sp, q);
    per (x = ZEPHYRUM; x < IV; x++)
    {
        q->coordinatae[x * II]      = 1.0f;
        q->coordinatae[x * II + I]  = 0.0f;
    }
    m->tempestas = 1.0f;
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_amplitudo(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(MEDIUM(&s), aperta);
    statua_pictrix_dimittere(s.sp, q);
    per (x = ZEPHYRUM; x < IV; x++)
    {
        q->coordinatae[x * II] = 0.0f;
    }
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    tecta = MEDIUM(&s);
    CREDO_AEQUALIS_I32(_amplitudo(&s), ZEPHYRUM);
    CREDO_VERUM(tecta + XXX < aperta);
    m->tempestas = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), aperta);
    m->tempestas = 1.0f;
    statua_pictrix_dimittere(s.sp, q);
    per (x = ZEPHYRUM; x < IV; x++)
    {
        q->coordinatae[x * II]      = 1.0f;
        q->coordinatae[x * II + I]  = 1.0f;
    }
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    striae = _amplitudo(&s);
    imprimere("    tempestas: aperta %u, tecta %u, striae %u\n",
        aperta, tecta, striae);
    CREDO_VERUM(striae >= XL);
    m->tempestas  = 0.0f;
    m->textura    = ZEPHYRUM;
    _colorare(q, ZEPHYRUM, 1.0f, 1.0f, 1.0f);
    statua_pictrix_dimittere(s.sp, q);
    CREDO_AEQUALIS_I32(statua_pictrix_texturae(s.sp), ZEPHYRUM);
    _scaenam_claudere(&s);
}

/* NIX (StatuaPictrixLux.nix). Quadratum obscurum (0.2), sol ab
 * oculo. Erectum: nix plena nihil mutat (facies ardua). Supinatum
 * LX gradibus (normalis sursum 0.87): materia NIVALIS albescit,
 * non nivalis manet; nix supra I cogitur */
interior vacuum
_sectio_nix (
    CredoContextus* c)
{
                Scaena  s;
                Statua* q = _statuam_parare(c, I, Z_UNUM);
         StatuaMateria* m = &q->materiae[ZEPHYRUM];
          StatuaLocata* l;
      StatuaPictrixLux  lux;
          StatuaOculus  o;
    StereometriaMatrix  motus;
                   i32  erecta;
                   i32  nuda;
                   i32  nivea;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.2f, 0.2f, 0.2f);
    m->nivalis = VERUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("facies erecta nivem non accipit");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    erecta   = MEDIUM(&s);
    lux.nix  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), erecta);
    /* nix supra I COGITUR: aliter limen infra nihil caderet et
     * facies erecta quoque albesceret */
    lux.nix = 7.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), erecta);

    CREDO_GRADUS("facies supina: nivalis albescit, alia manet");
    motus    = stereometria_rotatio_x(-STEREOMETRIA_PI / 3.0f);
    l        = _locatas(c, &q, &motus, I, FALSUM);
    lux.nix  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nuda     = MEDIUM(&s);
    lux.nix  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nivea = MEDIUM(&s);
    imprimere("    nix: erecta %u, supina nuda %u, nivea %u\n",
        erecta, nuda, nivea);
    CREDO_VERUM(nuda > ZEPHYRUM && nuda < erecta);
    CREDO_VERUM(nivea >= nuda + XL);
    lux.nix = 7.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nivea);
    lux.nix     = 1.0f;
    m->nivalis  = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nuda);
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

/* UMBRAE NUBIUM: lux solis directa sub nube minuitur; sine nubibus,
 * sine vi, caelo toto tecto et sole humili nihil mutatur. Statua
 * parva est et campus nubium latus: quadrum totum aut sub nube aut
 * in sole stat; stratum per CXX loca movetur */
interior vacuum
_sectio_umbrae_nubium (
    CredoContextus* c)
{
              Scaena  s;
              Statua* q = _statuam_parare(c, I, Z_UNUM);
        StatuaLocata* l;
    StatuaPictrixLux  lux;
        StatuaOculus  o;
                 i32  aprica;
                 i32  umbrosa  = ZEPHYRUM;
                 i32  minima   = CCLV;
                 i32  mutata;
                 s32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    /* sol altus (y 0.6): umbrae valent */
    o.lux  = stereometria_vector(0.0f, 0.6f, 0.8f);
    lux    = _lux_nulla();
    _tria(lux.sol, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    aprica = MEDIUM(&s);
    CREDO_VERUM(aprica > XL);

    CREDO_GRADUS("dimidium caeli tectum: alia loca in umbra, alia in "
        "sole");
    lux.nubes          = 0.5f;
    lux.nubium_umbrae  = 1.0f;
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        i32 m;

        lux.nubium_locus[ZEPHYRUM]  = (f32)k * 137.0f;
        lux.nubium_locus[I]         = (f32)(k % XI) * 291.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        m = MEDIUM(&s);
        CREDO_VERUM(m <= aprica);
        si (m + II < aprica)
        {
            umbrosa++;
        }
        si (m < minima)
        {
            minima = m;
        }
    }
    imprimere("    umbrae nubium: aprica %u, in umbra %u ex 120, "
        "minima %u\n", aprica, umbrosa, minima);
    CREDO_VERUM(umbrosa >= X);
    CREDO_VERUM(umbrosa <= CX);
    /* umbra plena lucem directam tollit: multo obscurior */
    CREDO_VERUM(minima * II < aprica);

    CREDO_GRADUS("vis dimidia: umbra levior; supra I cogitur");
    {
        i32 plena;
        i32 dimidia;

        /* locus umbrae plenissimae denuo quaeritur */
        per (k = ZEPHYRUM; k < CXX; k++)
        {
            lux.nubium_locus[ZEPHYRUM]  = (f32)k * 137.0f;
            lux.nubium_locus[I]         = (f32)(k % XI) * 291.0f;
            CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
            si (MEDIUM(&s) == minima)
            {
                frange;
            }
        }
        CREDO_VERUM(k < CXX);
        plena              = MEDIUM(&s);
        lux.nubium_umbrae  = 0.5f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        dimidia            = MEDIUM(&s);
        CREDO_VERUM(dimidia > plena && dimidia < aprica);
        lux.nubium_umbrae  = 9.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), plena);

        CREDO_GRADUS("sine nubibus, sine vi, caelo toto tecto, sole "
            "humili: nihil mutatur");
        lux.nubium_umbrae  = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), aprica);
        lux.nubium_umbrae  = 1.0f;
        lux.nubes          = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), aprica);
        lux.nubes          = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), aprica);
        lux.nubes          = 0.5f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
        CREDO_GRADUS("stratum per axem unum motum umbras movet");
        {
            s32 axis;

            per (axis = ZEPHYRUM; axis < II; axis++)
            {
                i32 in_umbra = ZEPHYRUM;

                lux.nubium_locus[ZEPHYRUM]  = 0.0f;
                lux.nubium_locus[I]         = 0.0f;
                per (k = ZEPHYRUM; k < CXX; k++)
                {
                    lux.nubium_locus[axis] = (f32)k * 137.0f;
                    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux,
                        NIHIL));
                    si (MEDIUM(&s) + II < aprica)
                    {
                        in_umbra++;
                    }
                }
                CREDO_VERUM(in_umbra >= X && in_umbra <= CX);
            }
        }

        CREDO_GRADUS("sol in horizonte: nullo loco strati umbra");
        o.lux              = stereometria_vector(0.0f, 0.0f, 1.0f);
        lux.nubium_umbrae  = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        mutata             = MEDIUM(&s);
        lux.nubium_umbrae  = 1.0f;
        per (k = ZEPHYRUM; k < CXX; k++)
        {
            lux.nubium_locus[ZEPHYRUM]  = (f32)k * 137.0f;
            lux.nubium_locus[I]         = (f32)(k % XI) * 291.0f;
            CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
            si (MEDIUM(&s) != mutata)
            {
                frange;
            }
        }
        CREDO_AEQUALIS_S32(k, CXX);
    }
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

/* UMOR (StatuaPictrixLux.umor). Quadratum griseum (0.5), sol ab
 * oculo, sine nitore. Umor obscurat; facies supina (sursum spectans)
 * plus quam erecta; supra I cogitur; materia emissiva non mutatur */
interior vacuum
_sectio_umor (
    CredoContextus* c)
{
                Scaena  s;
                Statua* q = _statuam_parare(c, I, Z_UNUM);
         StatuaMateria* m = &q->materiae[ZEPHYRUM];
          StatuaLocata* l;
      StatuaPictrixLux  lux;
          StatuaOculus  o;
    StereometriaMatrix  motus;
                   i32  sicca;
                   i32  madida;
                   i32  supina_sicca;
                   i32  supina_madida;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("umor obscurat; supra I cogitur");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sicca     = MEDIUM(&s);
    lux.umor  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    madida    = MEDIUM(&s);
    CREDO_VERUM(sicca > XL);
    CREDO_VERUM(madida + V <= sicca);
    lux.umor  = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) < sicca && MEDIUM(&s) > madida);
    lux.umor  = 7.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), madida);
    lux.umor  = -3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sicca);

    CREDO_GRADUS("facies supina plus obscuratur quam erecta");
    motus     = stereometria_rotatio_x(-STEREOMETRIA_PI / 3.0f);
    l         = _locatas(c, &q, &motus, I, FALSUM);
    lux.umor  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    supina_sicca  = MEDIUM(&s);
    lux.umor      = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    supina_madida  = MEDIUM(&s);
    imprimere("    umor: erecta %u -> %u, supina %u -> %u\n", sicca,
        madida, supina_sicca, supina_madida);
    CREDO_VERUM(supina_madida < supina_sicca);
    /* ratio obscurationis: supina minor (obscurior) quam erecta */
    CREDO_VERUM(supina_madida * sicca < madida * supina_sicca);
    /* erecta leviter tantum (pondus 0.45): non infra XCII centesimas */
    CREDO_VERUM(madida * C >= sicca * XCII);
    CREDO_VERUM(supina_madida * C < supina_sicca * XC);

    CREDO_GRADUS("materia emissiva non mutatur");
    m->emissiva  = VERUM;
    lux.umor     = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sicca     = MEDIUM(&s);
    lux.umor  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sicca);
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

/* HERBA TEMPORIS ANNI (StatuaPictrixLux.herbae). Quadratum viride
 * (0.1 0.5 0.05), sol ab oculo; octetus RUBER legitur. Materia
 * VIRIDIS colorem herbae (rubrum) induit: ruber crescit. Vis 0:
 * pictura eadem; supra I cogitur; materia non viridis manet; color
 * griseus (nihil viride) manet. Cum nivali simul: utrumque valet */
interior vacuum
_sectio_herbae (
    CredoContextus* c)
{
                Scaena  s;
                Statua* q = _statuam_parare(c, I, Z_UNUM);
         StatuaMateria* m = &q->materiae[ZEPHYRUM];
          StatuaLocata* l;
      StatuaPictrixLux  lux;
          StatuaOculus  o;
    StereometriaMatrix  motus;
                   i32  nuda;
                   i32  tincta;
                   i32  grisea;
                   i32  nivea;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.1f, 0.5f, 0.05f);
    m->viridis = VERUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("vis nulla: pictura eadem quidquid color dicit");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nuda                  = MEDIUM(&s);
    lux.herbae[ZEPHYRUM]  = 2.0f;
    lux.herbae[I]         = 0.6f;
    lux.herbae[II]        = 0.2f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nuda);
    lux.herbae_vis = -3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nuda);

    CREDO_GRADUS("materia viridis colorem herbae induit");
    lux.herbae_vis = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    tincta = MEDIUM(&s);
    imprimere("    herbae: nuda %u, tincta %u\n", nuda, tincta);
    CREDO_VERUM(tincta >= nuda + XL);
    lux.herbae_vis = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) > nuda + X && MEDIUM(&s) + X < tincta);
    /* supra I cogitur */
    lux.herbae_vis = 7.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), tincta);

    CREDO_GRADUS("non viridis manet; cum nivali utrumque valet");
    lux.herbae_vis  = 1.0f;
    m->viridis      = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nuda);
    m->nivalis      = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nuda);
    m->viridis      = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), tincta);
    /* supina sub nive: viridis et nivalis albescit ut nivalis sola */
    motus    = stereometria_rotatio_x(-STEREOMETRIA_PI / 3.0f);
    l        = _locatas(c, &q, &motus, I, FALSUM);
    lux.nix  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nivea       = MEDIUM(&s);
    m->viridis  = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), nivea);
    lux.nix     = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(nivea >= MEDIUM(&s) + XL);
    /* viridis sola (non nivalis) nivem NON accipit */
    lux.nix         = 1.0f;
    m->nivalis      = FALSUM;
    m->viridis      = VERUM;
    lux.herbae_vis  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) + XL <= nivea);

    CREDO_GRADUS("color griseus: nihil viride, nihil mutatur");
    l = _locatas(c, &q, NIHIL, I, FALSUM);
    _colorare(q, ZEPHYRUM, 0.2f, 0.2f, 0.2f);
    lux.nix = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    grisea          = MEDIUM(&s);
    lux.herbae_vis  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), grisea);
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

/* GRAMEN (StatuaMateria.herbosa). Quadratum erectum, oculus ante.
 * Sol DESUPER: via ordinaria faciem erectam non illuminat
 * (incidentia 0); herbosa ut facies SURSUM spectans illuminatur.
 * Sol ab oculo: contra. Herbosa umbram non iacit. */
interior vacuum
_sectio_gramen (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
    StatuaPictrixNumeri  numeri;
                    i32  nuda;
                    i32  herbosa;
                    i32  quieta;
                    i32  mota;
                    i32  sinistra;
                    i32  dextra;
                    i32  inclinatio;
                    i32  summus;
                    i32  imus_ordo;
                    i32  ora_radicis;
                    i32  ora_apicis;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.5f, 0.5f, 0.5f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("sol desuper: facies erecta atra, herbosa clara");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nuda        = MEDIUM(&s);
    m->herbosa  = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    herbosa = MEDIUM(&s);
    imprimere("    sol desuper: nuda %u, herbosa %u\n", nuda, herbosa);
    CREDO_VERUM(herbosa >= nuda + XL);

    CREDO_GRADUS("sol ab oculo: herbosa atra, nuda clara");
    o.lux = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    herbosa     = MEDIUM(&s);
    m->herbosa  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    nuda = MEDIUM(&s);
    imprimere("    sol ab oculo: nuda %u, herbosa %u\n", nuda,
        herbosa);
    CREDO_VERUM(nuda >= herbosa + XL);

    CREDO_GRADUS("herbosa umbram non iacit");
    lux.umbrarum_distantia = 8.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    m->herbosa = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, I);

    /* VENTUS. Quadratum erectum: ora ima uv.y = 1 habet (apex
     * laminae), summa 0 (radix). Ventus oram imam movet, summam
     * non. Oculus in +z spectat -z: x mundi = dextrum picturae */
    CREDO_GRADUS("ventus nullus: tempus picturam non mutat");
    lux.umbrarum_distantia  = 0.0f;
    o.lux                   = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux.tempus              = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    quieta    = _nota_visus(&s);
    sinistra  = _lucida_lateris(&s, C, FALSUM);
    dextra    = _lucida_lateris(&s, C, VERUM);
    imprimere("    quieta: sinistra %u, dextra %u\n", sinistra,
        dextra);
    CREDO_VERUM(sinistra > C);
    CREDO_VERUM(sinistra + VIII >= dextra && dextra + VIII >= sinistra);
    summus     = _ordo_extremus(&s, C, FALSUM);
    imus_ordo  = _ordo_extremus(&s, C, VERUM);
    CREDO_VERUM(imus_ordo < ALTA && imus_ordo >= summus + XX);
    ora_radicis          = _ora_sinistra(&s, summus + II, C);
    ora_apicis           = _ora_sinistra(&s, imus_ordo - II, C);
    lux.tempus           = 7.3f;
    lux.venti_unda       = 3.0f;
    lux.venti_celeritas  = 9.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), quieta);

    CREDO_GRADUS("ventus in +x: ora ima dextrorsum it");
    lux.tempus           = 0.0f;
    lux.venti_unda       = 0.0f;
    lux.venti_celeritas  = 0.0f;
    lux.ventus[0]        = 0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mota      = _nota_visus(&s);
    sinistra  = _lucida_lateris(&s, C, FALSUM);
    dextra    = _lucida_lateris(&s, C, VERUM);
    imprimere("    ventus +x: sinistra %u, dextra %u\n", sinistra,
        dextra);
    CREDO_VERUM(mota != quieta);
    CREDO_VERUM(dextra >= sinistra + L);
    inclinatio = dextra - sinistra;
    /* radix (ora summa) manet, apex (ora ima) it */
    imprimere("    ora sinistra: radix %u -> %u, apex %u -> %u\n",
        ora_radicis, _ora_sinistra(&s, summus + II, C), ora_apicis,
        _ora_sinistra(&s, imus_ordo - II, C));
    CREDO_VERUM(_prope(_ora_sinistra(&s, summus + II, C),
        ora_radicis));
    CREDO_VERUM(_ora_sinistra(&s, imus_ordo - II, C)
        >= ora_apicis + III);

    CREDO_GRADUS("ventus in -x: sinistrorsum");
    lux.ventus[0] = -0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sinistra  = _lucida_lateris(&s, C, FALSUM);
    dextra    = _lucida_lateris(&s, C, VERUM);
    CREDO_VERUM(sinistra >= dextra + L);

    CREDO_GRADUS("ventus lenior minus flectit");
    lux.ventus[0] = 0.3f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sinistra  = _lucida_lateris(&s, C, FALSUM);
    dextra    = _lucida_lateris(&s, C, VERUM);
    imprimere("    ventus lenior: sinistra %u, dextra %u\n", sinistra,
        dextra);
    CREDO_VERUM(dextra > sinistra);
    CREDO_VERUM(dextra - sinistra + XX <= inclinatio);

    CREDO_GRADUS("flatus cum tempore mutantur; materia non herbosa "
        "ventum nescit");
    lux.ventus[0]  = 0.8f;
    lux.tempus     = 1.1f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_nota_visus(&s) != mota);
    m->herbosa  = 0.0f;
    o.lux       = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mota           = _nota_visus(&s);
    lux.ventus[0]  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), mota);
    m->herbosa = 0.0f;
    statua_pictrix_dimittere(s.sp, q);
    _scaenam_claudere(&s);
}

interior vacuum
_sectio_transitus (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata* l;
            PictrixOrdo* ordo;
    StatuaPictrixNumeri  numeri;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  vivae;
                    i32  longe;
                    i32  summum;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    ordo           = statua_pictrix_ordo(s.sp);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);

    CREDO_GRADUS("ordo: octo transitus, quinque metae, nomina");
    CREDO_NIHIL(statua_pictrix_ordo(NIHIL));
    CREDO_NECESSE_NON_NIHIL(ordo);
    CREDO_AEQUALIS_I32(pictrix_ordo_transitus(ordo), VIII);
    CREDO_AEQUALIS_I32(pictrix_ordo_metae(ordo), V);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, ZEPHYRUM),
        STATUA_PICTRIX_TRANSITUS_UMBRARUM) == ZEPHYRUM);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, I),
        STATUA_PICTRIX_TRANSITUS_FOCORUM) == ZEPHYRUM);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, IV),
        STATUA_PICTRIX_TRANSITUS_AQUAE) == ZEPHYRUM);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, V),
        STATUA_PICTRIX_TRANSITUS_NEBULAE) == ZEPHYRUM);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, VI),
        STATUA_PICTRIX_TRANSITUS_ACIEI) == ZEPHYRUM);
    CREDO_VERUM(strcmp(pictrix_ordo_transitus_titulus(ordo, VII),
        STATUA_PICTRIX_TRANSITUS_TONI) == ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_transitus_activus(ordo,
        STATUA_PICTRIX_TRANSITUS_CAELI));
    CREDO_VERUM(pictrix_ordo_transitus_activus(ordo,
        STATUA_PICTRIX_TRANSITUS_SCAENAE));
    CREDO_VERUM(pictrix_ordo_transitus_activus(ordo,
        STATUA_PICTRIX_TRANSITUS_TONI));

    CREDO_GRADUS("caelum ubi nulla res; res caelum tegit");
    lux = _lux_nulla();     /* sol a tergo et niger: res nigra */
    _tria(lux.zenith, 0.5f);
    _tria(lux.horizon, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    summum = _octetus(&s, II, II);
    imprimere("    caelum summum %u, imum %u\n", summum,
        _octetus(&s, II, ALTA - III));
    CREDO_VERUM(_prope(summum, 206u));
    CREDO_MINOR_I32(_octetus(&s, II, ALTA - III), summum);
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);
    vivae = pictrix_res_vivae(s.pictrix);

    CREDO_GRADUS("sol in caelo: discus clarus ubi oculus eum spectat");
    _tria(lux.sol, 4.0f);
    o.lux    = stereometria_vector(0.0f, 0.5f, -0.8660254f);
    o.gyrus  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_MAIOR_I32(_octetus(&s, LATA / II, ALTA / II), ZEPHYRUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -30.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.5f, -0.8660254f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    imprimere("    discus solis %u, procul %u\n", MEDIUM(&s),
        _octetus(&s, II, ALTA / II));
    CREDO_MAIOR_I32(MEDIUM(&s), 250u);
    CREDO_MINOR_I32(_octetus(&s, II, ALTA / II), 230u);
    /* sol XV gradibus supra axem oculi inclinati: discus supra
     * medium, in linea XXVI (48 - 48 * tan 15 / tan 30) */
    o.lux = stereometria_vector(0.0f, 0.7071068f, -0.7071068f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    imprimere("    discus supra axem %u, medium %u\n",
        _octetus(&s, LATA / II, XXVI), MEDIUM(&s));
    CREDO_MAIOR_I32(_octetus(&s, LATA / II, XXVI), 250u);
    CREDO_MINOR_I32(MEDIUM(&s), 240u);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    lux            = _lux_nulla();
    _tria(lux.zenith, 0.5f);
    _tria(lux.horizon, 0.5f);

    /* oculus XXX gradibus sursum: radius medii altitudinem 0.5
     * habet; zenith I, horizon 0: lux 0.5 ^ 0.45 = 0.732, per curvam
     * toni 223 (exponens pravus, ut 0.9, 211 daret) */
    CREDO_GRADUS("gradus caeli: curva ab horizonte ad zenith");
    _tria(lux.zenith, 1.0f);
    _tria(lux.horizon, 0.0f);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -30.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    imprimere("    caelum XXX gradibus %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 223u));

    /* caelum nigrum, oculus LX gradibus sursum: stellae puncta rara
     * lucida sunt; sine vi nullae */
    CREDO_GRADUS("stellae: puncta rara, vi nulla nullae");
    _tria(lux.zenith, 0.0f);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    lux.stellae    = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    longe = _lucida(&s, XL);
    imprimere("    stellae: pixela lucida %u ex %u\n", longe,
        LATA * ALTA);
    CREDO_VERUM(longe >= III);
    CREDO_VERUM(longe < LATA * ALTA / C);
    lux.stellae    = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_lucida(&s, I), ZEPHYRUM);
    /* sub horizonte nullae: oculus LX gradibus deorsum */
    lux.stellae    = 1.0f;
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 60.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_lucida(&s, I), ZEPHYRUM);

    /* caelum stellarum circa axem gyrat: sine axe angulus nihil
     * facit; cum axe et angulo 0 pictura eadem; cum angulo stellae
     * alibi sunt, numero simili; gyrus plenus ad initium redit */
    CREDO_GRADUS("stellae: caelum circa axem gyrat");
    {
        i32 fixa;
        i32 mota;

        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        fixa                 = _nota_visus(&s);
        lux.stellarum_gyrus  = 0.7f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), fixa);
        lux.stellarum_axis[I]   = -0.5f;
        lux.stellarum_axis[II]  = 0.8f;
        lux.stellarum_gyrus     = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), fixa);
        lux.stellarum_gyrus = 0.7f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        mota = _nota_visus(&s);
        CREDO_VERUM(mota != fixa);
        CREDO_VERUM(_lucida(&s, XL) >= I);
        CREDO_VERUM(_lucida(&s, XL) < LATA * ALTA / C);
        lux.stellarum_gyrus = -0.7f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_VERUM(_nota_visus(&s) != mota);
        CREDO_VERUM(_nota_visus(&s) != fixa);
        lux.stellarum_axis[I]   = 0.0f;
        lux.stellarum_axis[II]  = 0.0f;
        lux.stellarum_gyrus     = 0.0f;
    }

    /* VIA LACTEA: fascia lucis tenuis in caelo stellarum. Vis 0
     * (et negativa): pictura eadem ac sine ea. Vis I: multo plura
     * pixela non nigra (nubes), nihil nimis clarum; vis maior
     * clarior. Sine vi stellarum nulla; sub horizonte nulla; cum
     * caelo gyrat (procul a fascia pauciora pixela non nigra) */
    CREDO_GRADUS("via lactea: fascia tenuis, cum stellis");
    {
        i32 sine;
        i32 sine_pixela;
        i32 cum_pixela;
        i32 cum_clara;

        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        lux.stellae    = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        sine            = _nota_visus(&s);
        sine_pixela     = _lucida(&s, I);
        lux.via_lactea  = -3.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), sine);
        lux.via_lactea = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        cum_pixela  = _lucida(&s, I);
        cum_clara   = _lucida(&s, XVI);
        imprimere("    via lactea: non nigra %u (sine ea %u) ex %u,"
            " supra XVI %u, supra C %u\n", cum_pixela, sine_pixela,
            LATA * ALTA, cum_clara, _lucida(&s, C));
        CREDO_VERUM(_nota_visus(&s) != sine);
        CREDO_VERUM(cum_pixela > sine_pixela * IV);
        CREDO_VERUM(cum_pixela > LATA * ALTA / X);
        /* tenuis: nubes ipsa numquam clara */
        CREDO_VERUM(_lucida(&s, C) < LATA * ALTA / C);
        lux.via_lactea = 3.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        imprimere("    via lactea vi III: supra XVI %u\n",
            _lucida(&s, XVI));
        CREDO_VERUM(_lucida(&s, XVI) > cum_clara);
        /* sine vi stellarum nulla */
        lux.via_lactea  = 1.0f;
        lux.stellae     = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_lucida(&s, I), ZEPHYRUM);
        /* sub horizonte nulla */
        lux.stellae    = 1.0f;
        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_lucida(&s, I), ZEPHYRUM);
        /* cum caelo gyrat: quadrans circa axem x fasciam ex visu
         * tollit */
        o = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
        o.illuminatum = VERUM;
        o.lux = stereometria_vector(0.0f, 0.0f, -1.0f);
        lux.stellarum_axis[ZEPHYRUM] = 1.0f;
        lux.stellarum_gyrus = 1.5707963f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        imprimere("    via lactea gyrata: non nigra %u\n",
            _lucida(&s, I));
        CREDO_VERUM(_lucida(&s, I) < cum_pixela / II);
        lux.stellarum_axis[ZEPHYRUM]  = 0.0f;
        lux.stellarum_gyrus           = 0.0f;
        lux.via_lactea                = 0.0f;
    }

    /* NUBES: stratum in caelo picto. Copia 0 (et negativa): pictura
     * eadem. Sine luce nubes nigrae sunt et stellas TEGUNT; cum luce
     * caeli clarae, maiorem partem visus implent; copia supra I
     * cogitur; motus strati et phasis picturam mutant; sub horizonte
     * nullae */
    CREDO_GRADUS("nubes: stellas tegunt, luce caeli clarae");
    {
        StatuaPictrixLux servata = lux;
                     i32 sine;
                     i32 stellae;
                     i32 tectae;
                     i32 plenae;

        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        lux.stellae    = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        sine                   = _nota_visus(&s);
        stellae                = _lucida(&s, XL);
        lux.nubes              = -2.0f;
        lux.nubium_obscuritas  = 1.0f;
        lux.nubium_phasis      = 3.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), sine);
        lux.nubium_obscuritas  = 0.0f;
        lux.nubium_phasis      = 0.0f;
        lux.nubes              = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        tectae = _lucida(&s, XL);
        imprimere("    nubes: stellae lucidae %u, sub nubibus %u\n",
            stellae, tectae);
        CREDO_VERUM(stellae >= I);
        CREDO_VERUM(tectae * IV < stellae);
        lux.stellae = 0.0f;
        _tria(lux.caelum, 1.0f);
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        plenae = _nota_visus(&s);
        imprimere("    nubes plenae: supra XL %u ex %u\n",
            _lucida(&s, XL), LATA * ALTA);
        CREDO_VERUM(_lucida(&s, XL) > LATA * ALTA * III / IV);
        lux.nubes = 9.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), plenae);
        /* copia media: pauciora pixela clara quam plena */
        lux.nubes = 0.5f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        plenae = _nota_visus(&s);
        imprimere("    nubes mediae: supra XL %u\n", _lucida(&s, XL));
        CREDO_VERUM(_lucida(&s, XL) >= I);
        CREDO_VERUM(_lucida(&s, XL) < LATA * ALTA * III / IV);
        /* motus strati et phasis formas mutant */
        lux.nubium_locus[ZEPHYRUM] = 500.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_VERUM(_nota_visus(&s) != plenae);
        lux.nubium_locus[ZEPHYRUM]  = 0.0f;
        lux.nubium_phasis           = 2.5f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_VERUM(_nota_visus(&s) != plenae);
        /* sub horizonte nullae */
        lux.nubes      = 1.0f;
        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_lucida(&s, I), ZEPHYRUM);
        lux = servata;
    }

    /* ACIES: caelum stellarum (profunditas infinita) materia
     * hebetudinis est. Radius 0: pictura eadem quidquid cetera
     * dicunt. Acies prope: stellae in discos diffunduntur (pauciora
     * pixela lucida, pictura alia). Acies in infinito: caelum
     * acutum, pictura EADEM. Transitus exstinctus: pictura eadem.
     * Fascia totam picturam tegens: eadem; fascia nulla: hebes */
    CREDO_GRADUS("acies: caelum procul hebetatur, acutum intactum");
    {
        i32 acuta;
        i32 acuta_lucida;
        i32 hebes;

        o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -60.0f);
        o.illuminatum  = VERUM;
        o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        acuta         = _nota_visus(&s);
        acuta_lucida  = _lucida(&s, XL);
        CREDO_VERUM(acuta_lucida >= III);
        /* umbra marginum: pictura alia, nihil clarius; sublata,
         * pictura eadem; extra [0, 1] cogitur */
        lux.marginum_umbra = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        hebes = _nota_visus(&s);
        CREDO_VERUM(hebes != acuta);
        CREDO_VERUM(_lucida(&s, XL) <= acuta_lucida);
        lux.marginum_umbra = 7.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), hebes);
        lux.marginum_umbra = -3.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), acuta);
        lux.marginum_umbra   = 0.0f;
        lux.acies_distantia  = 4.0f;
        lux.acies_zona       = 1.0f;
        lux.acies_transitus  = 2.0f;
        lux.acies_fascia     = 0.5f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), acuta);
        lux.acies_fascia = 0.0f;
        lux.acies_radius = 0.04f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        hebes = _nota_visus(&s);
        imprimere("    acies: lucida acuta %u, hebetia %u\n",
            acuta_lucida, _lucida(&s, XL));
        CREDO_VERUM(hebes != acuta);
        CREDO_VERUM(_lucida(&s, XL) < acuta_lucida);
        /* lux non perit: pixela non nigra plura sunt */
        CREDO_VERUM(_lucida(&s, I) > acuta_lucida);
        /* transitus exstinctus: tonus lucem ipsam legit */
        CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
            STATUA_PICTRIX_TRANSITUS_ACIEI, FALSUM));
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), acuta);
        CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
            STATUA_PICTRIX_TRANSITUS_ACIEI, VERUM));
        /* acies in infinito: caelum in zona acuta */
        lux.acies_distantia = 1000000.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), acuta);
        /* fascia: tota pictura acuta, deinde nulla */
        lux.acies_distantia         = 4.0f;
        lux.acies_fascia            = 1.0f;
        lux.acies_fasciae_centrum   = 0.5f;
        lux.acies_fasciae_latitudo  = 1.0f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_AEQUALIS_I32(_nota_visus(&s), acuta);
        lux.acies_fasciae_centrum    = -1.0f;
        lux.acies_fasciae_latitudo   = 0.0f;
        lux.acies_fasciae_transitus  = 0.1f;
        CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux,
            NIHIL));
        CREDO_VERUM(_nota_visus(&s) != acuta);
        CREDO_VERUM(_lucida(&s, XL) < acuta_lucida);
        /* res acuta nigra ante caelum clarum hebes: caelum super
         * eam non effluit - forma rei (numerus pixelorum non
         * nigrorum) EADEM manet */
        lux.acies_fascia  = 0.0f;
        lux.stellae       = 0.0f;
        o                 = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
        o.illuminatum     = VERUM;
        o.lux             = stereometria_vector(0.0f, 0.0f, -1.0f);
        _tria(lux.zenith, 0.5f);
        _tria(lux.horizon, 0.5f);
        lux.acies_radius = 0.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        acuta         = _nota_visus(&s);
        acuta_lucida  = _lucida(&s, I);
        CREDO_MAIOR_I32(_octetus(&s, II, II), C);
        CREDO_VERUM(acuta_lucida < LATA * ALTA);
        lux.acies_radius = 0.04f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
        CREDO_AEQUALIS_I32(_lucida(&s, I), acuta_lucida);
        /* acies in infinito: res hebes, margo eius in caelum
         * effluit - pictura alia */
        lux.acies_distantia = 1000000.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_VERUM(_nota_visus(&s) != acuta);
        _tria(lux.zenith, 0.0f);
        _tria(lux.horizon, 0.0f);
        lux.acies_distantia  = 0.0f;
        lux.stellae          = 1.0f;
        lux.acies_radius     = 0.0f;
    }
    lux.stellae    = 0.0f;

    /* discus caeli alibi quam lux: oculus XXX gradibus sursum
     * spectat, discus in medio visus datus, lux a tergo. Color disci
     * 'discus' est, non 'sol' */
    CREDO_GRADUS("discus caeli: locus et color proprii");
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, -30.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    lux.astrum[I]   = 0.5f;
    lux.astrum[II]  = -0.8660254f;
    _tria(lux.discus, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    imprimere("    discus in medio %u, in angulo %u\n", MEDIUM(&s),
        ANGULUS(&s));
    CREDO_VERUM(MEDIUM(&s) > CC);
    CREDO_VERUM(ANGULUS(&s) < XX);
    /* discus niger: nihil lucet, quamvis sol lucidus */
    _tria(lux.discus, 0.0f);
    _tria(lux.sol, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    /* astrum non datum: discus ubi lux, colore solis (ut antea) */
    _tria(lux.astrum, 0.0f);
    o.lux          = stereometria_vector(0.0f, 0.5f, -0.8660254f);
    CREDO_NECESSE(_lucem_pingere(&s, NIHIL, ZEPHYRUM, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) > CC);
    _tria(lux.sol, 0.0f);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    _tria(lux.zenith, 0.5f);
    _tria(lux.horizon, 0.5f);

    CREDO_GRADUS("caelum exstinctum: fundus niger, res manet");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_CAELI, FALSUM));
    _tria(lux.caelum, 1.0f);    /* res erecta: 0.5 */
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(_octetus(&s, II, II), ZEPHYRUM);
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    CREDO_AEQUALIS_I32(numeri.pictae, I);
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_CAELI, VERUM));

    CREDO_GRADUS("scaena exstincta: caelum ubique, nihil pictum");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_SCAENAE, FALSUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_VERUM(_prope(_octetus(&s, II, II), 206u));
    CREDO_MAIOR_I32(MEDIUM(&s), C);
    CREDO_AEQUALIS_I32(numeri.coacervatae, I);
    CREDO_AEQUALIS_I32(numeri.pictae, ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_SCAENAE, VERUM));

    CREDO_GRADUS("tonus exstinctus: fenestra intacta");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_TONI, FALSUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), 255u);
    CREDO_AEQUALIS_I32(_octetus(&s, II, II), 255u);
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_TONI, VERUM));

    CREDO_GRADUS("meta lucis monstrata: sine tono, 0.5 -> 188");
    CREDO_VERUM(pictrix_ordo_monstrare(ordo,
        STATUA_PICTRIX_META_LUCIS));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 188u));
    CREDO_VERUM(_prope(_octetus(&s, II, II), 188u));
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);

    CREDO_GRADUS("profunditas monstrata: propior clarior, caelum"
        " nigrum");
    CREDO_VERUM(pictrix_ordo_monstrare(ordo,
        STATUA_PICTRIX_META_PROFUNDITATIS));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    longe = MEDIUM(&s);
    CREDO_MAIOR_I32(longe, ZEPHYRUM);
    CREDO_AEQUALIS_I32(_octetus(&s, II, II), ZEPHYRUM);
    o.locus.z = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    profunditas longe %u, prope %u\n", longe,
        MEDIUM(&s));
    CREDO_MAIOR_I32(MEDIUM(&s), longe);
    o.locus.z = 4.0f;
    CREDO_VERUM(pictrix_ordo_monstrare(ordo, NIHIL));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));

    CREDO_GRADUS("metae semel creatae; magnitudo alia nihil effundit");
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), vivae);
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, ALBUM));
    CREDO_VERUM(statua_pictrix_scaenam_pingere(s.sp, l, I, &o,
        ZEPHYRUM, ZEPHYRUM, XLVIII, XXXII, &lux, NIHIL));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), vivae);

    CREDO_GRADUS("tempora transituum post aliquot quadra");
    per (longe = ZEPHYRUM; longe < XII; longe++)
    {
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    }
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, ZEPHYRUM) >= 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, II) >= 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, III) >= 0.0);
    /* sine focis, aqua, nebula, acie: vacant, ergo tempus nullum */
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, I) < 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, IV) < 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, V) < 0.0);
    CREDO_VERUM(pictrix_ordo_transitus_ms(ordo, VI) < 0.0);
    _scaenam_claudere(&s);
}

/* quadratum supinum (sursum spectans) scalatum, in altitudine y */
interior StereometriaMatrix
_supinum (
    f32 scala,
    f32 x,
    f32 y)
{
    StereometriaMatrix m = stereometria_rotatio_x(
        -STEREOMETRIA_PI / 2.0f);
                   i32 k;

    per (k = ZEPHYRUM; k < XII; k++)
    {
        si ((k & III) != III)
        {
            m.e[k] *= scala;
        }
    }
    m.e[XII]   = x;
    m.e[XIII]  = y;
    redde m;
}

/* VENTUS IN REBUS (arboribus): materia ventosa rem per altitudinem
 * in statua flectit (pes manet), tremula insuper tremit; umbra cum
 * re movetur. Quadratum erectum [-1, 1]: y = 1 summum picturae. */
interior vacuum
_sectio_ventus (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q       = _statuam_parare(c, I, Z_UNUM);
                 Statua* humus   = _statuam_parare(c, I, Z_UNUM);
                 Statua* tegmen  = _statuam_parare(c, I, Z_UNUM);
                 Statua* statuae[II];
     StereometriaMatrix  locationes[II];
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
           StatuaLocata* lu;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  quieta;
                    i32  mota;
                    i32  summus;
                    i32  imus_ordo;
                    i32  ora_summa;
                    i32  ora_pedis;
                    i32  sola_humus;
                    i32  umbra_quieta;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_NECESSE(statua_finire(humus, c->piscina));
    CREDO_NECESSE(statua_finire(tegmen, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    CREDO_VERUM(statua_pictrix_parare(s.sp, humus));
    CREDO_VERUM(statua_pictrix_parare(s.sp, tegmen));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("materia non ventosa: ventus nihil mutat");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    quieta     = _nota_visus(&s);
    summus     = _ordo_extremus(&s, C, FALSUM);
    imus_ordo  = _ordo_extremus(&s, C, VERUM);
    CREDO_VERUM(imus_ordo < ALTA && imus_ordo >= summus + XX);
    ora_summa      = _ora_sinistra(&s, summus + II, C);
    ora_pedis      = _ora_sinistra(&s, imus_ordo - II, C);
    lux.ventus[0]  = 0.8f;
    lux.tempus     = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), quieta);

    CREDO_GRADUS("ventosa sine vento: nihil mutat");
    m->ventosa     = 40.0f;
    m->tremula     = 1.0f;
    lux.ventus[0]  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), quieta);

    CREDO_GRADUS("ventosa in vento +x: summum dextrorsum it, pes "
        "(y sub 0) manet");
    m->tremula     = 0.0f;
    lux.ventus[0]  = 0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mota = _nota_visus(&s);
    imprimere("    ora sinistra: summa %u -> %u, ima %u -> %u\n",
        ora_summa, _ora_sinistra(&s, summus + II, C), ora_pedis,
        _ora_sinistra(&s, imus_ordo - II, C));
    CREDO_VERUM(mota != quieta);
    CREDO_VERUM(_ora_sinistra(&s, summus + II, C) >= ora_summa + III);
    CREDO_VERUM(_prope(_ora_sinistra(&s, imus_ordo - II, C),
        ora_pedis));

    CREDO_GRADUS("flatus cum tempore; ventus in -x sinistrorsum");
    lux.tempus = 4.1f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_nota_visus(&s) != mota);
    lux.ventus[0] = -0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_ora_sinistra(&s, summus + II, C) + III <= ora_summa);

    CREDO_GRADUS("tremula sola: pictura alia, et cum tempore alia");
    m->ventosa     = 0.0f;
    m->tremula     = 6.0f;
    lux.ventus[0]  = 0.8f;
    lux.tempus     = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    mota = _nota_visus(&s);
    CREDO_VERUM(mota != quieta);
    lux.tempus = 0.37f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_nota_visus(&s) != mota);

    /* UMBRA: tegmen EXTRA visum (x = 5, altitudo 2.5), sol ab +x
     * humilis: umbra eius in medium humi cadit. Oculus desuper
     * humum solam videt, ergo quidquid ventus mutat UMBRA est */
    CREDO_GRADUS("umbra rei ventosae cum re movetur");
    tegmen->materiae[ZEPHYRUM].ventosa = 0.0f;
    locationes[ZEPHYRUM] = _supinum(4.0f, 0.0f, 0.0f);
    locationes[I] = _supinum(0.5f, 5.0f, 2.5f);
    statuae[ZEPHYRUM] = humus;
    statuae[I] = tegmen;
    lu = _locatas(c, statuae, locationes, II, VERUM);
    o = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.8944272f, 0.4472136f, 0.0f);
    lux = _lux_nulla();
    _tria(lux.sol, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, lu, I, &o, &lux, NIHIL));
    sola_humus = _nota_visus(&s);
    CREDO_NECESSE(_lucem_pingere(&s, lu, II, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), sola_humus);
    lux.umbrarum_distantia = 8.0f;
    CREDO_NECESSE(_lucem_pingere(&s, lu, II, &o, &lux, NIHIL));
    umbra_quieta = _nota_visus(&s);
    CREDO_VERUM(umbra_quieta != sola_humus);
    lux.ventus[1]  = 0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, lu, II, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), umbra_quieta);
    tegmen->materiae[ZEPHYRUM].ventosa = 60.0f;
    CREDO_NECESSE(_lucem_pingere(&s, lu, II, &o, &lux, NIHIL));
    CREDO_VERUM(_nota_visus(&s) != umbra_quieta);
    lux.umbrarum_distantia = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, lu, II, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_nota_visus(&s), sola_humus);

    statua_pictrix_dimittere(s.sp, q);
    statua_pictrix_dimittere(s.sp, humus);
    statua_pictrix_dimittere(s.sp, tegmen);
    _scaenam_claudere(&s);
}

/* quot pixela rectanguli [x0, x1) x [y0, y1) a valore plus quam III
 * differunt */
interior i32
_aliena (
    constans Scaena* s,
                i32  x0,
                i32  y0,
                i32  x1,
                i32  y1,
                i32  valor)
{
    i32 numerus = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = y0; y < y1; y++)
    {
        per (x = x0; x < x1; x++)
        {
            si (!_prope(_octetus(s, x, y), valor))
            {
                numerus++;
            }
        }
    }
    redde numerus;
}

/* Umbrae solis. Humus (quadratum supinum lateris VIII in y 0) et
 * tegmen (lateris I in y 1). Sol ex (2, 1, 0): umbra tegminis in humo
 * II unitates ad -x cadit, x in [-2.5, -1.5]. Oculus ex (0, 6, 0)
 * recte deorsum: pixelum x = 80 + 13.856 * x mundi. */
interior vacuum
_sectio_umbrae (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* humus    = _statuam_parare(c, I, Z_UNUM);
                 Statua* tegmen   = _statuam_parare(c, I, Z_UNUM);
                 Statua* foratum  = _statuam_parare(c, I, Z_UNUM);
                 Statua* lucens   = _statuam_parare(c, I, Z_UNUM);
                 Statua* statuae[II];
     StereometriaMatrix  locationes[II];
           StatuaLocata* l;
           StatuaLocata* lf;
           StatuaLocata* le;
            PictrixOrdo* ordo;
    StatuaPictrixNumeri  numeri;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                     i8* pixela = (i8*)_locus(c, XVI);
                    i32  lucet;
                    i32  sub_caelo;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(humus, c->piscina));
    CREDO_NECESSE(statua_finire(tegmen, c->piscina));
    /* textura: columna sinistra perlucida, dextra solida */
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        pixela[k] = (i8)((k & III) == III && ((k >> II) & I)
            == ZEPHYRUM ? 0u : 255u);
    }
    foratum->texturae = (Imago*)_locus(c, magnitudo(Imago));
    foratum->texturarum = I;
    foratum->texturae[ZEPHYRUM].latitudo = II;
    foratum->texturae[ZEPHYRUM].altitudo = II;
    foratum->texturae[ZEPHYRUM].pixela = pixela;
    foratum->materiae[ZEPHYRUM].textura = ZEPHYRUM;
    foratum->materiae[ZEPHYRUM].limen_alpha = 0.5f;
    CREDO_NECESSE(statua_finire(foratum, c->piscina));
    lucens->materiae[ZEPHYRUM].emissiva = VERUM;
    CREDO_NECESSE(statua_finire(lucens, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, humus));
    CREDO_VERUM(statua_pictrix_parare(s.sp, tegmen));
    CREDO_VERUM(statua_pictrix_parare(s.sp, foratum));
    CREDO_VERUM(statua_pictrix_parare(s.sp, lucens));
    locationes[ZEPHYRUM] = _supinum(4.0f, 0.0f, 0.0f);
    locationes[I] = _supinum(0.5f, 0.0f, 1.0f);
    statuae[ZEPHYRUM] = humus;
    statuae[I] = tegmen;
    l = _locatas(c, statuae, locationes, II, VERUM);
    statuae[I] = foratum;
    lf = _locatas(c, statuae, locationes, II, VERUM);
    statuae[I] = lucens;
    le = _locatas(c, statuae, locationes, II, VERUM);
    ordo = statua_pictrix_ordo(s.sp);
    o = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.8944272f, 0.4472136f, 0.0f);
    lux = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("sine umbris (distantia nulla): humus ubique lucet");
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    lucet = _octetus(&s, CI, XLVIII);
    imprimere("    humus lucens %u\n", lucet);
    CREDO_MAIOR_I32(lucet, 150u);
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), lucet));
    CREDO_AEQUALIS_I32(numeri.umbrantes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, II);

    CREDO_GRADUS("umbra tegminis in humo: sol sublatus, locus rectus");
    lux.umbrarum_distantia = 8.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    imprimere("    umbra %u, ad marginem %u / %u, extra %u\n",
        _octetus(&s, LII, XLVIII), _octetus(&s, LVII, XLVIII),
        _octetus(&s, LXII, XLVIII), _octetus(&s, XXXI, XLVIII));
    CREDO_AEQUALIS_I32(numeri.umbrantes, II);
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_octetus(&s, LVII, XLVIII), ZEPHYRUM);
    CREDO_VERUM(_prope(_octetus(&s, LXII, XLVIII), lucet));
    CREDO_VERUM(_prope(_octetus(&s, XXXI, XLVIII), lucet));
    CREDO_VERUM(_prope(_octetus(&s, CI, XLVIII), lucet));
    /* tegmen ipsum (in medio) lucet: se non umbrat */
    CREDO_VERUM(_prope(MEDIUM(&s), lucet));

    CREDO_GRADUS("facies lucens se ipsam non umbrat; umbra tota nigra");
    CREDO_AEQUALIS_I32(_aliena(&s, XCV, X, CXXX, LXXXVI, lucet),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(_aliena(&s, XLVII, XLIV, LVII, LII, ZEPHYRUM),
        ZEPHYRUM);

    CREDO_GRADUS("umbra solem tantum tollit: lux caeli manet");
    _tria(lux.caelum, 0.25f);
    _tria(lux.sol, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    sub_caelo = _octetus(&s, CI, XLVIII);
    _tria(lux.sol, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    imprimere("    sub caelo solo %u, in umbra %u, in sole %u\n",
        sub_caelo, _octetus(&s, LII, XLVIII),
        _octetus(&s, CI, XLVIII));
    CREDO_MAIOR_I32(sub_caelo, XX);
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), sub_caelo));
    CREDO_MAIOR_I32(_octetus(&s, CI, XLVIII), sub_caelo + XX);
    _tria(lux.caelum, 0.0f);

    CREDO_GRADUS("transitus umbrarum exstinctus: nulla umbra");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_UMBRARUM, FALSUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), lucet));
    CREDO_AEQUALIS_I32(_aliena(&s, XXVII, X, LXVIII, LXXXVI, lucet),
        ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_UMBRARUM, VERUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), ZEPHYRUM);

    CREDO_GRADUS("tegmen extra visum oculi umbram intra visum iacit");
    o.locus = stereometria_vector(-2.3f, 2.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    imprimere("    partes visae %u, praeteritae %u, umbrantes %u;"
        " umbra %u, extra %u\n", numeri.pictiones, numeri.praeteritae,
        numeri.umbrantes, _octetus(&s, XCII, XLVIII),
        _octetus(&s, XL, XLVIII));
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    CREDO_AEQUALIS_I32(numeri.praeteritae, I);
    CREDO_AEQUALIS_I32(numeri.umbrantes, II);
    CREDO_AEQUALIS_I32(_octetus(&s, XCII, XLVIII), ZEPHYRUM);
    CREDO_VERUM(_prope(_octetus(&s, XL, XLVIII), lucet));

    /* oculus ex altera parte: tegmen et umbra eius ambo post latus
     * sinistrum visus iacent, quamquam intra arcam umbrarum */
    CREDO_GRADUS("umbra quam nullum pixelum videt non pingitur");
    o.locus = stereometria_vector(2.3f, 2.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    CREDO_VERUM(_prope(_octetus(&s, XL, XLVIII), lucet));
    CREDO_VERUM(_prope(_octetus(&s, XCII, XLVIII), lucet));
    o.locus = stereometria_vector(0.0f, 6.0f, 0.0f);

    CREDO_GRADUS("limen alpha: pars excisa umbram non iacit");
    CREDO_NECESSE(_lucem_pingere(&s, lf, II, &o, &lux, &numeri));
    imprimere("    sub parte excisa %u, sub solida %u\n",
        _octetus(&s, XLVIII, XLVIII), _octetus(&s, LV, XLVIII));
    CREDO_AEQUALIS_I32(numeri.umbrantes, II);
    CREDO_VERUM(_prope(_octetus(&s, XLVIII, XLVIII), lucet));
    CREDO_AEQUALIS_I32(_octetus(&s, LV, XLVIII), ZEPHYRUM);

    CREDO_GRADUS("materia emissiva umbram non iacit");
    CREDO_NECESSE(_lucem_pingere(&s, le, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), lucet));

    CREDO_GRADUS("puteus: sol per tegmen perforabile cadit");
    tegmen->materiae[ZEPHYRUM].perforabilis = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), ZEPHYRUM);
    lux.puteus[II] = 0.9f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), lucet));
    CREDO_VERUM(_prope(_octetus(&s, LVII, XLVIII), lucet));

    CREDO_GRADUS("puteus apertus: res ubique umbram totam servat");
    tegmen->materiae[ZEPHYRUM].ubique = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_octetus(&s, LVII, XLVIII), ZEPHYRUM);
    tegmen->materiae[ZEPHYRUM].perforabilis = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_octetus(&s, LVII, XLVIII), ZEPHYRUM);
    tegmen->materiae[ZEPHYRUM].ubique        = FALSUM;
    lux.puteus[II]                           = 0.0f;
    tegmen->materiae[ZEPHYRUM].perforabilis  = FALSUM;

    /* arca parva circa (0, 5.75, 0): tegmen procul extra est; humi
     * sphaera magna eam tangit (iudicium per sphaeras largum est) */
    CREDO_GRADUS("extra arcam umbrarum: lux, et tegmen non colligitur");
    lux.umbrarum_distantia = 0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    CREDO_VERUM(_prope(_octetus(&s, LII, XLVIII), lucet));
    CREDO_AEQUALIS_I32(_aliena(&s, XXVII, X, LXVIII, LXXXVI, lucet),
        ZEPHYRUM);
    /* sol in summo, arca parva circa (0, 5.7, 0): alta ab y 5.1.
     * Tegmen (y 1) sub ea iacet, quamquam recte sub medio; humi
     * sphaera (radius 5.66) eam attingit */
    CREDO_GRADUS("arca in profundum: quod sub ea iacet non colligitur");
    lux.umbrarum_distantia  = 0.6f;
    o.lux                   = stereometria_vector(0.0f, 1.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);

    /* sol in summo, arca lata VIII: tegmen in ea colligitur; idem
     * tegmen XL ad latus motum (eadem altitudo) extra latera iacet */
    CREDO_GRADUS("arca ad latera: procul ad latus iacens omittitur");
    lux.umbrarum_distantia = 8.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, II);
    l[I].locatio = _supinum(0.5f, 40.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    l[I].locatio = _supinum(0.5f, -40.0f, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    l[I].locatio  = locationes[I];
    o.lux         = stereometria_vector(0.8944272f, 0.4472136f, 0.0f);

    CREDO_GRADUS("oculus sine luce: nullae umbrae parantur");
    o.illuminatum = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, ZEPHYRUM);
    o.illuminatum = VERUM;

    CREDO_GRADUS("tabula umbrarum monstrata: res clarae, vacuum atrum");
    CREDO_VERUM(pictrix_ordo_monstrare(ordo,
        STATUA_PICTRIX_META_UMBRARUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    imprimere("    tabula: medium %u, angulus %u\n", MEDIUM(&s),
        ANGULUS(&s));
    CREDO_MAIOR_I32(MEDIUM(&s), L);
    CREDO_AEQUALIS_I32(ANGULUS(&s), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);
    CREDO_VERUM(pictrix_ordo_monstrare(ordo, NIHIL));

    CREDO_AEQUALIS_I32(numeri.nimiae, ZEPHYRUM);
    _scaenam_claudere(&s);

    CREDO_GRADUS("nimiae: visae et umbrantes ultra maximum numerantur");
    CREDO_NECESSE(_scaenam(c, &s, I));
    CREDO_VERUM(statua_pictrix_parare(s.sp, humus));
    CREDO_VERUM(statua_pictrix_parare(s.sp, tegmen));
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    CREDO_AEQUALIS_I32(numeri.nimiae, II);
    _scaenam_claudere(&s);
}

/* pixela lineae mediae quorum octetus inter fines iacet */
interior i32
_intermedia (
    Scaena* s,
       i32  minimum,
       i32  maximum)
{
    i32 numerus = ZEPHYRUM;
    i32 x;

    per (x = XX; x < LXXX; x++)
    {
        i32 o = _octetus(s, x, XLVIII);

        numerus += (o > minimum && o < maximum) ? I : ZEPHYRUM;
    }
    redde numerus;
}

/* UMBRAE FOCORUM: lucerna in (2, 2, 0), tegmen in (0, 1, 0): umbra in
 * humo circa x = -2, ubi et sol in _sectio_umbrae eam ponit */
interior vacuum
_sectio_foci (
    CredoContextus* c)
{
         StatuaPictrixLux  prior;
                      i32  rari[XII];
                      i32  maximus;
                   Scaena  s;
                   Statua* humus   = _statuam_parare(c, I, Z_UNUM);
                   Statua* tegmen  = _statuam_parare(c, I, Z_UNUM);
                   Statua* statuae[II];
       StereometriaMatrix  locationes[II];
             StatuaLocata* l;
         StatuaPictrixLux  lux;
    StatuaPictrixQualitas  qualitas;
             StatuaOculus  o;
                      i32  lucet;
                      i32  sub_lucerna;
      StatuaPictrixNumeri  numeri;
                      i32  acuta;
                      i32  mollis;
                      i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(humus, c->piscina));
    CREDO_NECESSE(statua_finire(tegmen, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, humus));
    CREDO_VERUM(statua_pictrix_parare(s.sp, tegmen));
    locationes[ZEPHYRUM] = _supinum(4.0f, 0.0f, 0.0f);
    locationes[I] = _supinum(0.5f, 0.0f, 1.0f);
    statuae[ZEPHYRUM] = humus;
    statuae[I] = tegmen;
    l = _locatas(c, statuae, locationes, II, VERUM);
    o = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux = _lux_nulla();
    lux.foci_numerus = I;
    lux.foci[ZEPHYRUM].locus[ZEPHYRUM] = 2.0f;
    lux.foci[ZEPHYRUM].locus[I] = 2.0f;
    lux.foci[ZEPHYRUM].radius = 14.0f;
    _tria(lux.foci[ZEPHYRUM].lux, 6.0f);

    CREDO_GRADUS("lucerna sine umbra (semidiametrum 0): post tegmen"
        " lucet");
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    lucet        = _octetus(&s, LII, XLVIII);
    sub_lucerna  = _octetus(&s, CI, XLVIII);
    imprimere("    post tegmen %u, sub lucerna %u\n", lucet,
        sub_lucerna);
    CREDO_MAIOR_I32(lucet, XX);

    CREDO_GRADUS("cum umbra: post tegmen nigrum, sub lucerna idem");
    lux.foci[ZEPHYRUM].semidiametrum = 0.02f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    acuta = _intermedia(&s, II, lucet * III / IV);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);
    CREDO_VERUM(_prope(_octetus(&s, CI, XLVIII), sub_lucerna));

    CREDO_GRADUS("umbrae manent: nihil iterum pingitur, pictura"
        " eadem");
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.focorum, I);
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.trianguli_focorum, ZEPHYRUM);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);
    lux.foci[ZEPHYRUM].lux[ZEPHYRUM] = 5.0f;    /* micat */
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    lux.foci[ZEPHYRUM].lux[ZEPHYRUM] = 6.0f;

    CREDO_GRADUS("res mota: facies eius solae, umbra cum ea it");
    locationes[I]         = _supinum(0.5f, 0.0f, 1.0f);
    locationes[I].e[XIV]  = 5.0f;
    l                     = _locatas(c, statuae, locationes, II, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    imprimere("    facies iterum pictae %u\n", numeri.facies_focorum);
    CREDO_MAIOR_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_MINOR_I32(numeri.facies_focorum, V);
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), lucet);
    locationes[I]  = _supinum(0.5f, 0.0f, 1.0f);
    l              = _locatas(c, statuae, locationes, II, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);

    CREDO_GRADUS("magnitudo picturae mutata: umbrae manent");
    CREDO_VERUM(pictrix_quadrum_incipere(s.pictrix, ALBUM));
    CREDO_VERUM(statua_pictrix_scaenam_pingere(s.sp, l, II, &o,
        ZEPHYRUM, ZEPHYRUM, XLVIII, XXXII, &lux, &numeri));
    CREDO_VERUM(pictrix_praesentare(s.pictrix));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);

    CREDO_GRADUS("flamma latior: ora umbrae mollior");
    lux.foci[ZEPHYRUM].semidiametrum = 0.3f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    mollis = _intermedia(&s, II, lucet * III / IV);
    imprimere("    ora acuta %u, mollis %u pixela\n", acuta, mollis);
    CREDO_MAIOR_I32(mollis, acuta);

    CREDO_GRADUS("foci densi: vicesimus quoque umbram iacit, et ordo"
        " mutatus nihil iterum pingit");
    lux.foci[ZEPHYRUM].semidiametrum  = 0.02f;
    lux.foci_densi                    = VERUM;
    lux.foci_numerus                  = XX;
    lux.foci[XIX]                     = lux.foci[ZEPHYRUM];
    per (k = ZEPHYRUM; k < XIX; k++)
    {
        lux.foci[k]                  = lux.foci[XIX];
        lux.foci[k].locus[ZEPHYRUM]  = 200.0f + (f32)k;
        lux.foci[k].radius           = 1.0f;
    }
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.focorum, XX);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);
    CREDO_VERUM(_prope(_octetus(&s, CI, XLVIII), sub_lucerna));
    lux.foci[III]                  = lux.foci[XIX];
    lux.foci[XIX]                  = lux.foci[ZEPHYRUM];
    lux.foci[XIX].locus[ZEPHYRUM]  = 203.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);

    CREDO_GRADUS("reticulum focorum: densi eadem lucent ac rari");
    prior = lux;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        lux.foci[k]                  = lux.foci[III];
        lux.foci[k].locus[ZEPHYRUM]  = (f32)k * 0.7f - 2.4f;
        lux.foci[k].locus[II]        += (f32)(k % III) * 0.6f;
        lux.foci[k].radius           = 2.0f + (f32)(k % II);
        lux.foci[k].lux[ZEPHYRUM]    = 1.0f + (f32)k * 0.2f;
    }
    lux.foci_numerus  = VIII;
    lux.foci_densi    = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    per (k = ZEPHYRUM; k < XII; k++)
    {
        rari[k] = _octetus(&s, k * VIII + IV, XLVIII);
    }
    lux.foci_densi = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    maximus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_VERUM(_prope(_octetus(&s, k * VIII + IV, XLVIII),
            rari[k]));
        maximus = rari[k] > maximus ? rari[k] : maximus;
    }
    CREDO_MAIOR_I32(maximus, XX);
    lux = prior;

    CREDO_GRADUS("densi abeunt: atlas prior redit");
    lux.foci[ZEPHYRUM]  = lux.foci[III];
    lux.foci_densi      = FALSUM;
    lux.foci_numerus    = I;
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.focorum, I);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);

    CREDO_GRADUS("qualitas foci=0: nulla umbra, pictura prior");
    qualitas                 = statua_pictrix_qualitas_ordinaria();
    qualitas.focorum_umbrae  = ZEPHYRUM;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    CREDO_NECESSE(_lucem_pingere(&s, l, II, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_octetus(&s, LII, XLVIII), lucet);
    _scaenam_claudere(&s);
}

/* FOCI OTIOSI: facies non iterum pingitur ob rem quae umbram non iacit,
 * ob ventum alibi, aut dum focus extra visum est. Scaena ut in
 * _sectio_foci */
interior vacuum
_sectio_foci_otiosi (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* statuae[III];
                 Statua* nova;
     StereometriaMatrix  locationes[III];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
           StatuaOculus  aversus;
    StatuaPictrixNumeri  numeri;
                    i32  lucet;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        statuae[k] = _statuam_parare(c, I, Z_UNUM);
        CREDO_NECESSE(statua_finire(statuae[k], c->piscina));
        CREDO_VERUM(statua_pictrix_parare(s.sp, statuae[k]));
    }
    locationes[ZEPHYRUM] = _supinum(4.0f, 0.0f, 0.0f);
    locationes[I] = _supinum(0.5f, 0.0f, 1.0f);
    locationes[II] = _supinum(0.2f, 3.0f, 1.0f);
    l = _locatas(c, statuae, locationes, III, VERUM);
    o = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum = VERUM;
    o.lux = stereometria_vector(0.0f, 1.0f, 0.0f);
    aversus = o;
    aversus.locus.y = 40.0f;
    aversus.inclinatio = -89.0f;
    lux = _lux_nulla();
    lux.foci_densi = VERUM;
    lux.foci_numerus = I;
    lux.foci[ZEPHYRUM].locus[ZEPHYRUM] = 2.0f;
    lux.foci[ZEPHYRUM].locus[I] = 2.0f;
    lux.foci[ZEPHYRUM].radius = 7.0f;
    lux.foci[ZEPHYRUM].semidiametrum = 0.02f;
    _tria(lux.foci[ZEPHYRUM].lux, 6.0f);
    statuae[II]->materiae[ZEPHYRUM].sine_umbra = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, VI);
    CREDO_VERUM(_octetus(&s, LII, XLVIII) <= I);

    CREDO_GRADUS("res sine umbra mota: nihil iterum pingitur");
    locationes[II]  = _supinum(0.2f, 3.0f, 1.2f);
    l               = _locatas(c, statuae, locationes, III, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);

    CREDO_GRADUS("eadem umbram iaciens: facies eius pingitur");
    statuae[II]->materiae[ZEPHYRUM].sine_umbra = FALSUM;
    locationes[II] = _supinum(0.2f, 3.0f, 1.0f);
    l = _locatas(c, statuae, locationes, III, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_MAIOR_I32(numeri.facies_focorum, ZEPHYRUM);

    CREDO_GRADUS("ventus prope rem flexam: facies eius solae; procul:"
        " nulla");
    statuae[II]->materiae[ZEPHYRUM].ventosa  = 1.0f;
    lux.ventus[ZEPHYRUM]                     = 0.2f;
    lux.tempus                               = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    lux.tempus = 1.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    imprimere("    facies prope ventum %u\n", numeri.facies_focorum);
    CREDO_MAIOR_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_MINOR_I32(numeri.facies_focorum, V);
    locationes[II]  = _supinum(0.2f, 30.0f, 1.0f);
    l               = _locatas(c, statuae, locationes, III, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    lux.tempus = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);

    CREDO_GRADUS("statua nova alibi parata: umbrae manent; renovata"
        " prope: facies eius pinguntur");
    nova = _statuam_parare(c, I, Z_UNUM);
    CREDO_NECESSE(statua_finire(nova, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, nova));
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_VERUM(statua_pictrix_renovare(s.sp, statuae[I]));
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_MAIOR_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_MINOR_I32(numeri.facies_focorum, V);

    CREDO_GRADUS("focus extra visum: exspectat; rediens statim recte"
        " umbrat");
    locationes[I] = _supinum(0.5f, 0.0f, 1.0f);
    locationes[I].e[XIV] = 5.0f;
    l = _locatas(c, statuae, locationes, III, VERUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &aversus, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.focorum, I);
    CREDO_AEQUALIS_I32(numeri.facies_focorum, ZEPHYRUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, III, &o, &lux, &numeri));
    CREDO_MAIOR_I32(numeri.facies_focorum, ZEPHYRUM);
    lucet = _octetus(&s, LII, XLVIII);
    imprimere("    ubi umbra fuit nunc %u\n", lucet);
    CREDO_MAIOR_I32(lucet, XX);
    _scaenam_claudere(&s);
}

interior i32
_quoties (
    constans character* textus,
    constans character* quid)
{
    i32 n = ZEPHYRUM;

    dum ((textus = strstr(textus, quid)) != NIHIL)
    {
        n++;
        textus += strlen(quid);
    }
    redde n;
}

/* CUSTOS: tabula umbrarum materias sine umbratore pixelorum pingit
 * nisi _pictionem_componere (lib/statua_pictrix.c) eas excipit. Quot
 * excisiones umbrosus habeat et quibus condicionibus, hic scriptum
 * est. Si haec sectio frangitur: excisionem novam (aut signum novum
 * materiae) IBI excipe, probationem umbrae ei adde in _sectio_umbrae,
 * deinde numerum et condicionem hic muta. Aliter umbra falsa sine
 * ullo errore pingitur */
interior vacuum
_sectio_custos_umbrae (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("umbrosus: duae excisiones, utraque excepta");
    CREDO_AEQUALIS_I32(_quoties(UMBRATOR_UMBROSUS_HLSL, "discard;"),
        II);
    CREDO_AEQUALIS_I32(_quoties(UMBRATOR_UMBROSUS_METAL,
        "discard_fragment()"), II);

    CREDO_GRADUS("alpha: limen et color materiae");
    CREDO_AEQUALIS_I32(_quoties(UMBRATOR_UMBROSUS_HLSL,
        "if (c.a * propria.color.a - propria.varia.x < 0.0)\n"
        "    {\n        discard;"), I);

    CREDO_GRADUS("puteus: signum XVI, non signum XXXII (res ubique)");
    CREDO_AEQUALIS_I32(_quoties(UMBRATOR_UMBROSUS_HLSL,
        "if (propria.tempestas.y > 15.5 && propria.tempestas.y < 31.5"
        " && puteo_excisum(float2(dot(quadrum.mundi_x, punctum), "
        "dot(quadrum.mundi_z, punctum))) > 0.5)"), I);
}

/* Nebula. Quadratum erectum in z 0, oculus in (0, 0, 4): via radii
 * medii IV. Lux caeli I: res 0.5 (206 post tonum). */
interior vacuum
_sectio_nebula (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata* l;
           StatuaLocata* magna;
           StatuaLocata* alta;
     StereometriaMatrix  locatio;
            PictrixOrdo* ordo;
    StatuaPictrixNumeri  numeri;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  dimidia;
                    i32  summum;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l     = _locatas(c, &q, NIHIL, I, FALSUM);
    /* quadratum quater maius; et quadratum in altitudine III */
    locatio = stereometria_identitas();
    per (k = ZEPHYRUM; k < XI; k += V)
    {
        locatio.e[k] = 4.0f;
    }
    magna    = _locatas(c, &q, &locatio, I, FALSUM);
    locatio  = stereometria_translatio(
        stereometria_vector(0.0f, 3.0f, 0.0f));
    alta           = _locatas(c, &q, &locatio, I, FALSUM);
    ordo           = statua_pictrix_ordo(s.sp);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    lux            = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    _tria(lux.zenith, 0.5f);
    _tria(lux.horizon, 0.5f);

    CREDO_GRADUS("densitas nulla: pictura sine nebula");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    summum = ANGULUS(&s);
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    CREDO_VERUM(_prope(summum, 206u));

    CREDO_GRADUS("nebula aequa: via IV cum densitate ln 2 / 4 dimidium"
        " tegit (0.25 -> 165)");
    lux.nebulae_densitas = 0.1732868f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    dimidia = MEDIUM(&s);
    imprimere("    nebula dimidia %u, caelum %u\n", dimidia,
        ANGULUS(&s));
    CREDO_VERUM(_prope(dimidia, 165u));
    CREDO_AEQUALIS_I32(numeri.pictae, I);

    CREDO_GRADUS("caelum nebula non tangitur");
    CREDO_AEQUALIS_I32(ANGULUS(&s), summum);
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);

    CREDO_GRADUS("color nebulae: densissima rem colore suo tegit");
    lux.nebulae_densitas = 20.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), ZEPHYRUM);
    _tria(lux.nebula, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    _tria(lux.nebula, 0.0f);
    lux.nebulae_densitas = 0.1732868f;

    CREDO_GRADUS("res propior minus tegitur");
    o.locus.z = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    propior %u\n", MEDIUM(&s));
    CREDO_MAIOR_I32(MEDIUM(&s), dimidia + X);
    CREDO_MINOR_I32(MEDIUM(&s), 200u);
    o.locus.z = 4.0f;

    /* oculus in distantia I a quadrato magno, densitas ln 2: medium
     * dimidium tegitur; LX pixela ad latus radius 1.23 longior */
    CREDO_GRADUS("radius obliquus longior: plus tegitur");
    o.locus.z             = 1.0f;
    lux.nebulae_densitas  = 0.6931472f;
    CREDO_NECESSE(_lucem_pingere(&s, magna, I, &o, &lux, NIHIL));
    imprimere("    rectus %u, obliquus %u\n", MEDIUM(&s),
        _octetus(&s, LATA / II + LX, ALTA / II));
    CREDO_VERUM(_prope(MEDIUM(&s), dimidia));
    CREDO_MINOR_I32(_octetus(&s, LATA / II + LX, ALTA / II),
        dimidia - VI);
    CREDO_MAIOR_I32(_octetus(&s, LATA / II + LX, ALTA / II),
        dimidia - XX);
    o.locus.z             = 4.0f;
    lux.nebulae_densitas  = 0.1732868f;

    CREDO_GRADUS("casus per altitudinem: radius aequus ut nebula aequa;"
        " sursum rarior, deorsum densior");
    lux.nebulae_casus = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    cum casu: supra %u, medium %u / %u, infra %u\n",
        _octetus(&s, LATA / II, XXX), _octetus(&s, LATA / II, XLVII),
        _octetus(&s, LATA / II, XLVIII),
        _octetus(&s, LATA / II, LXVI));
    CREDO_MAIOR_I32(_octetus(&s, LATA / II, XLVII), dimidia - IV);
    CREDO_MINOR_I32(_octetus(&s, LATA / II, XLVIII), dimidia + IV);
    CREDO_MAIOR_I32(_octetus(&s, LATA / II, XXX), dimidia + X);
    CREDO_MINOR_I32(_octetus(&s, LATA / II, LXVI), dimidia - X);

    CREDO_GRADUS("nebula longe sub oculo: fere nulla");
    lux.nebulae_altitudo = -10.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    lux.nebulae_altitudo  = 0.0f;

    CREDO_GRADUS("oculus III supra nebulam: fere nulla (exp(-3))");
    o.locus.y = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, alta, I, &o, &lux, NIHIL));
    imprimere("    oculus altus %u\n", MEDIUM(&s));
    CREDO_MAIOR_I32(MEDIUM(&s), 196u);
    o.locus.y          = 0.0f;

    /* densitas ad oculum = densitas * exp(-10); densitas
     * (ln 2 / 4) * e^10 ergo dimidium tegit ut nebula aequa. Exponens
     * ultra -III coercitus rem totam tegeret */
    CREDO_GRADUS("oculus X supra nebulam: exponens -X non coercetur");
    lux.nebulae_altitudo = -10.0f;
    lux.nebulae_densitas = 3816.9f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    oculus X supra %u\n", MEDIUM(&s));
    CREDO_MAIOR_I32(MEDIUM(&s), dimidia - VIII);
    CREDO_MINOR_I32(MEDIUM(&s), dimidia + VIII);
    lux.nebulae_altitudo  = 0.0f;

    /* oculus X supra faciem supinam recta deorsum spectat: via X,
     * cadit -I. Opacitas = d * exp(-10) * (exp(10) - 1) = d fere;
     * d = ln 2 dimidium tegit: facies sub caelo I -> 0.5 (206).
     * Exponens ultra III coercitus nebulam fere tolleret (232) */
    CREDO_GRADUS("radius deorsum per X: exponens viae non coercetur");
    lux.nebulae_densitas  = 0.6931472f;
    l[ZEPHYRUM].locatio   = stereometria_rotatio_x(
        -STEREOMETRIA_PI / 2.0f);
    o              = _oculus(0.0f, 10.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    deorsum per X %u\n", MEDIUM(&s));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    l[ZEPHYRUM].locatio   = stereometria_identitas();
    o                     = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum         = VERUM;
    o.lux                 = stereometria_vector(0.0f, 0.0f, -1.0f);
    lux.nebulae_densitas  = 0.1732868f;
    lux.nebulae_casus     = 0.0f;

    CREDO_GRADUS("transitus nebulae exstinctus: pictura sine nebula");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_NEBULAE, FALSUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), 206u));
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_NEBULAE, VERUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), dimidia));

    CREDO_GRADUS("lux ordinaria umbras et nebulam habet");
    lux = statua_pictrix_lux_ordinaria();
    CREDO_VERUM(lux.umbrarum_distantia > 0.0f);
    CREDO_VERUM(lux.nebulae_densitas > 0.0f);
    _scaenam_claudere(&s);
}

/* ut _lucida, sed in dimidio inferiore rectanguli visus solo */
interior i32
_lucida_infra (
    constans Scaena* s,
                i32  limen)
{
    i32 x;
    i32 y;
    i32 n = ZEPHYRUM;

    per (y = ALTA / II; y < ALTA; y++)
    {
        per (x = ZEPHYRUM; x < LATA; x++)
        {
            si (_octetus(s, x, y) >= limen)
            {
                n++;
            }
        }
    }
    redde n;
}

/* Aqua. Humus supina lata in y -1, lux caeli I; oculus desuper
 * spectat (via sub aqua = profunditas) aut fere secundum aquam. */
interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
                Scaena  s;
                Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaLocata* l;
    StereometriaMatrix  locatio;
           PictrixOrdo* ordo;
      StatuaPictrixLux  lux;
          StatuaOculus  o;
                   i32  sicca;
                   i32  vadosa;
                   i32  alta;
                   i32  obliqua;
                   i32  caelum;
                   i32  summa;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    locatio        = _supinum(40.0f, 0.0f, -1.0f);
    l              = _locatas(c, &q, &locatio, I, FALSUM);
    ordo           = statua_pictrix_ordo(s.sp);
    o              = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux            = _lux_nulla();
    _tria(lux.caelum, 1.0f);

    CREDO_GRADUS("aqua nulla: humus sicca");
    lux.aquae_altitudo = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sicca = MEDIUM(&s);
    CREDO_MAIOR_I32(sicca, 150u);

    CREDO_GRADUS("aqua nigra I alta humum obscurat, non tegit");
    lux.aqua = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vadosa = MEDIUM(&s);
    CREDO_VERUM(vadosa + XX < sicca);
    CREDO_MAIOR_I32(vadosa, XL);

    CREDO_GRADUS("aqua IV alta: obscurior");
    lux.aquae_altitudo = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    alta = MEDIUM(&s);
    imprimere("    sicca %u, aqua I alta %u, IV alta %u\n", sicca,
        vadosa, alta);
    CREDO_VERUM(alta + XL < vadosa);

    CREDO_GRADUS("humus supra aquam intacta");
    lux.aquae_altitudo = -2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), sicca));

    /* TABULA LIBRARUM: IV x IV cellae X unitatum circa originem;
     * altitudo una -2 (nulla aqua) extra tabulam valet */
    CREDO_GRADUS("pixelum librae: duo octeti, 1/64 unitatis");
    {
        i32 p = statua_pictrix_libram_scribere(3.0f, FALSUM);
        f32 lecta = (f32)((p & 0xffU) * 256U + ((p >> VIII) & 0xffU))
            / 64.0f - 64.0f;

        CREDO_VERUM(lecta > 2.98f && lecta < 3.02f);
        CREDO_AEQUALIS_I32(statua_pictrix_libram_scribere(-500.0f,
            FALSUM) & 0xffffffU, ZEPHYRUM);
        CREDO_AEQUALIS_I32(statua_pictrix_libram_scribere(5000.0f,
            FALSUM) & 0xffffffU, 0xffffU);
        CREDO_AEQUALIS_I32(statua_pictrix_libram_scribere(3.0f, VERUM),
            p | 0xff0000U);
    }
    CREDO_GRADUS("tabula librarum: lacus in libra sua pingitur, cella"
        " sine aqua intacta (etiam si altitudo una aquam daret), extra"
        " tabulam altitudo una; libra cellae non miscetur");
    {
        PictrixTextura plena;
        PictrixTextura arida;
                   i32 pixela[XVI];
                   i32 k;

        per (k = ZEPHYRUM; k < XVI; k++)
        {
            pixela[k] = statua_pictrix_libram_scribere(3.0f, FALSUM);
        }
        plena = pictrix_texturam_creare(s.pictrix, "librae plenae",
            IV, IV, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            /* nulla aqua; cella una (angulus, extra visum) altissima:
             * si librae miscerentur, vicinae udae fierent */
            pixela[k] = statua_pictrix_libram_scribere(
                k == V ? 900.0f : -1000.0f, FALSUM);
        }
        arida = pictrix_texturam_creare(s.pictrix, "librae aridae",
            IV, IV, PICTRIX_TEXTURA_RGBA8, FALSUM, pixela);
        CREDO_VERUM(plena.ansa != ZEPHYRUM);
        CREDO_VERUM(arida.ansa != ZEPHYRUM);

        lux.aquae_librae       = plena;
        lux.aquae_tabula[0]    = -20.0f;
        lux.aquae_tabula[I]    = -20.0f;
        lux.aquae_tabula[II]   = 10.0f;
        lux.aquae_tabula[III]  = 4.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        imprimere("    tabula: lacus %u (aqua IV alta %u)\n",
            MEDIUM(&s), alta);
        CREDO_VERUM(_prope(MEDIUM(&s), alta));

        lux.aquae_librae = arida;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_VERUM(_prope(MEDIUM(&s), sicca));
        /* cella sine aqua aquam altitudinis unius quoque negat */
        lux.aquae_altitudo = 3.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_VERUM(_prope(MEDIUM(&s), sicca));
        lux.aquae_altitudo = -2.0f;

        /* tabula alibi: hic altitudo una valet */
        lux.aquae_librae     = plena;
        lux.aquae_tabula[0]  = 500.0f;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_VERUM(_prope(MEDIUM(&s), sicca));
        lux.aquae_altitudo  = 3.0f;
        lux.aquae_librae    = arida;
        CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
        CREDO_VERUM(_prope(MEDIUM(&s), alta));

        lux.aquae_librae.ansa  = ZEPHYRUM;
        lux.aquae_tabula[III]  = 0.0f;
        lux.aquae_altitudo     = -2.0f;
        pictrix_texturam_solvere(s.pictrix, plena);
        pictrix_texturam_solvere(s.pictrix, arida);
    }

    CREDO_GRADUS("margo mollis: aqua tenuissima fere nihil mutat");
    lux.aquae_altitudo = -0.999f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) + IV > sicca);

    CREDO_GRADUS("oculus sub aqua: nihil pingitur");
    lux.aquae_altitudo  = 0.0f;
    o.locus.y           = -0.5f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), sicca));
    o.locus.y = 6.0f;

    CREDO_GRADUS("color: vadum clarum, altum obscurum");
    _tria(lux.aquae_vadum, 1.0f);
    lux.aquae_altitudo = -0.8f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vadosa              = MEDIUM(&s);
    lux.aquae_altitudo  = 4.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) + LXXX < vadosa);
    /* color aquae altae profundum tingit */
    _tria(lux.aquae_altum, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_MAIOR_I32(MEDIUM(&s), 150u);
    _tria(lux.aquae_vadum, 0.0f);
    _tria(lux.aquae_altum, 0.0f);

    CREDO_GRADUS("transitus aquae exstinctus: humus sicca");
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_AQUAE, FALSUM));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_prope(MEDIUM(&s), sicca));
    CREDO_VERUM(pictrix_ordo_transitum_ponere(ordo,
        STATUA_PICTRIX_TRANSITUS_AQUAE, VERUM));

    /* aqua in y 3 (IV alta, nigra); oculus 0.3 supra, V gradibus
     * deorsum: Fresnel caelum reddit quod desuper non reddit */
    CREDO_GRADUS("caelum redditum: oblique multum, desuper parum");
    lux.aquae_altitudo = 3.0f;
    _tria(lux.zenith, 1.0f);
    _tria(lux.horizon, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    alta           = MEDIUM(&s);
    o              = _oculus(0.0f, 3.3f, 0.0f, 0.0f, 5.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    obliqua  = MEDIUM(&s);
    caelum   = ANGULUS(&s);
    imprimere("    redditum desuper %u, oblique %u, caelum %u\n", alta,
        obliqua, caelum);
    CREDO_VERUM(alta + LX < obliqua);

    CREDO_GRADUS("caelum pictum aqua non tangitur; extra visum nihil");
    lux.aqua = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(ANGULUS(&s), caelum);
    lux.aqua = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_extra_mutata(&s), ZEPHYRUM);

    CREDO_GRADUS("caelum nigrum: aqua obliqua nigra");
    _tria(lux.zenith, 0.0f);
    _tria(lux.horizon, 0.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) + LX < obliqua);
    CREDO_AEQUALIS_I32(_lucida(&s, 200u), ZEPHYRUM);

    /* discus in directione radii medii reddita: (0, sin V, -cos V) */
    CREDO_GRADUS("splendor disci in undis; discus niger nihil");
    lux.astrum[I]   = 0.0871557f;
    lux.astrum[II]  = -0.9961947f;
    _tria(lux.discus, 3.0f);
    /* discus ipse in caelo quoque lucet: dimidium inferius solum
     * (aqua) numeratur */
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    splendor: pixela lucida %u, in aqua %u\n",
        _lucida(&s, 200u), _lucida_infra(&s, 200u));
    CREDO_MAIOR_I32(_lucida_infra(&s, 200u), V);
    _tria(lux.discus, 0.0f);
    _tria(lux.astrum, 0.0f);

    CREDO_GRADUS("undae tempore moventur; idem tempus idem pingit");
    _tria(lux.zenith, 1.0f);
    lux.tempus = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    summa = _summa(&s);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);
    lux.tempus = 1.3f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    summa tempore 0: %u, tempore 1.3: %u\n", summa,
        _summa(&s));
    CREDO_VERUM(_summa(&s) != summa);

    CREDO_GRADUS("lux ordinaria aquam non habet");
    lux = statua_pictrix_lux_ordinaria();
    CREDO_VERUM(lux.aqua == 0.0f);
    _scaenam_claudere(&s);
}

/* TAENIAE FLUMINUM: reticulum II latum secundum x, in aqua nigra;
 * oculus desuper ut supra. Latera picturae extra taeniam sunt */
interior vacuum
_sectio_flumina (
    CredoContextus* c)
{
    hic_manens constans i32  INDICES[VI] = { 0, 1, 2, 2, 1, 3 };
                     Scaena  s;
                     Statua* q = _statuam_parare(c, I, Z_UNUM);
               StatuaLocata* l;
         StereometriaMatrix  locatio;
           StatuaPictrixLux  lux;
               StatuaOculus  o;
                        f32  v[IV * VII];
                        i32  sicca;
                        i32  margo;
                        i32  vadosa;
                        i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    locatio        = _supinum(40.0f, 0.0f, -1.0f);
    l              = _locatas(c, &q, &locatio, I, FALSUM);
    o              = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux            = _lux_nulla();
    _tria(lux.caelum, 1.0f);
    lux.aqua            = 1.0f;
    lux.aquae_altitudo  = -2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sicca = MEDIUM(&s);
    margo = ANGULUS(&s);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32* p = &v[k * VII];

        p[ZEPHYRUM]  = k < II ? -1.0f : 1.0f;
        p[I]         = 1.0f;
        p[II]        = (k & I) ? 1.0f : -1.0f;
        p[III]       = (k & I) ? 1.0f : -1.0f;
        p[IV]        = p[ZEPHYRUM];
        p[V]         = 1.0f;
        p[VI]        = 0.0f;
    }
    lux.fluminum_vertices = pictrix_copiam_creare(s.pictrix,
        "probatio: taenia", PICTRIX_COPIA_VERTICUM, v,
        (i32)magnitudo(v), FALSUM);
    lux.fluminum_indices = pictrix_copiam_creare(s.pictrix,
        "probatio: indices taeniae", PICTRIX_COPIA_INDICUM, INDICES,
        (i32)magnitudo(INDICES), FALSUM);
    CREDO_VERUM(lux.fluminum_vertices.ansa != ZEPHYRUM);
    CREDO_VERUM(lux.fluminum_indices.ansa != ZEPHYRUM);

    CREDO_GRADUS("sine indicibus: nihil");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sicca);

    CREDO_GRADUS("taenia nigra medium obscurat, angulum non tangit");
    lux.fluminum_indicum = VI;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vadosa = MEDIUM(&s);
    imprimere("    sicca %u, in taenia %u\n", sicca, vadosa);
    CREDO_VERUM(vadosa + XX < sicca);
    CREDO_AEQUALIS_I32(ANGULUS(&s), margo);

    CREDO_GRADUS("sine aqua taeniae non pinguntur");
    lux.aqua = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sicca);
    lux.aqua = 1.0f;

    CREDO_GRADUS("lapsus albus: clarior quam aqua plana");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        v[k * VII + VI] = 1.0f;
    }
    pictrix_copiam_solvere(s.pictrix, lux.fluminum_vertices);
    lux.fluminum_vertices = pictrix_copiam_creare(s.pictrix,
        "probatio: lapsus", PICTRIX_COPIA_VERTICUM, v,
        (i32)magnitudo(v), FALSUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    imprimere("    lapsus %u\n", MEDIUM(&s));
    CREDO_VERUM(MEDIUM(&s) > vadosa + XX);

    CREDO_GRADUS("sub solo: nihil");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        v[k * VII + I] = -1.5f;
    }
    pictrix_copiam_solvere(s.pictrix, lux.fluminum_vertices);
    lux.fluminum_vertices = pictrix_copiam_creare(s.pictrix,
        "probatio: taenia sub solo", PICTRIX_COPIA_VERTICUM, v,
        (i32)magnitudo(v), FALSUM);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sicca);

    pictrix_copiam_solvere(s.pictrix, lux.fluminum_vertices);
    pictrix_copiam_solvere(s.pictrix, lux.fluminum_indices);
    _scaenam_claudere(&s);
}

/* FORAMEN TERRAE LONGINQUAE (StatuaPictrixLux.foramen,
 * StatuaMateria.longinqua). Quadratum griseum in plano z = 0, x et y
 * in [-1, 1], ex adverso. Pixela materiae LONGINQUAE intra rectangulum
 * mundi (x, z) non pinguntur: fundus apparet. Foramen vacuum nihil
 * secat; materia non longinqua manet; z rectanguli valet, non y;
 * signa nivalis et viridis iuxta longinquam recte leguntur; materia
 * longinqua umbram non iacit. Ventus hic NULLUS est: foramen sine
 * vento valere debet (ordines mundi olim solo vento ponebantur) */
interior vacuum
_sectio_foramen (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
    StatuaPictrixNumeri  numeri;
           StatuaOculus  o;
                    i32  plena;
                    i32  vacua;
                    i32  tincta;
                    b32  longe[XVII][XXV];
                    i32  longinquae            = ZEPHYRUM;
                    i32  longinquae_sinistrae  = ZEPHYRUM;
                    i32  longinquae_dextrae    = ZEPHYRUM;
                    i32  ambae                 = ZEPHYRUM;
                    i32  mixtae                = ZEPHYRUM;
                    i32  integra;
                    i32  summa_orae;
                    i32  x;
                    i32  y;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.3f, 0.6f, 0.1f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("foramen vacuum: materia longinqua tota pingitur");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plena         = MEDIUM(&s);
    m->longinqua  = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);

    CREDO_GRADUS("foramen totum tegens: fundus apparet");
    lux.foramen[ZEPHYRUM]  = -5.0f;
    lux.foramen[I]         = -1.0f;
    lux.foramen[II]        = 5.0f;
    lux.foramen[III]       = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vacua = MEDIUM(&s);
    imprimere("    foramen: plena %u, vacua %u\n", plena, vacua);
    CREDO_VERUM(vacua >= plena + XL || plena >= vacua + XL);

    CREDO_GRADUS("materia non longinqua in foramine manet");
    m->longinqua = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    m->longinqua = VERUM;

    CREDO_GRADUS("foramen sinistrum: dimidium secatur");
    lux.foramen[II] = -0.02f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II + VIII, ALTA / II),
        plena);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II - VIII, ALTA / II),
        vacua);

    CREDO_GRADUS("z rectanguli valet: planum extra z manet");
    lux.foramen[II]   = 5.0f;
    lux.foramen[I]    = 0.5f;
    lux.foramen[III]  = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);

    CREDO_GRADUS("signa iuxta longinquam: viridis adhuc tingitur");
    lux.herbae[ZEPHYRUM]  = 2.0f;
    lux.herbae[I]         = 0.6f;
    lux.herbae[II]        = 0.2f;
    lux.herbae_vis        = 1.0f;
    m->longinqua          = FALSUM;
    m->viridis            = VERUM;
    m->nivalis            = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    tincta = MEDIUM(&s);
    CREDO_VERUM(tincta >= plena + XL);
    m->longinqua = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), tincta);
    /* longinqua sola: neque viridis neque nivalis legitur */
    m->viridis = FALSUM;
    m->nivalis = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);

    CREDO_GRADUS("longinqua umbram non iacit");
    lux.umbrarum_distantia  = 8.0f;
    m->longinqua            = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, I);
    m->longinqua = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &numeri));
    CREDO_AEQUALIS_I32(numeri.umbrantes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, I);
    lux.umbrarum_distantia = 0.0f;

    /* ORA FORAMINIS (StatuaPictrixLux.foraminis_ora). Foramen ab x
     * -1 usque longe, ora II: pondus per quadratum a 0 (sinistra) ad
     * 1 (dextra) crescit, in medio dimidium */
    CREDO_GRADUS("ora: longinqua et propinqua pixelatim se complent");
    lux.foramen[ZEPHYRUM]  = -1.0f;
    lux.foramen[I]         = -100.0f;
    lux.foramen[II]        = 100.0f;
    lux.foramen[III]       = 100.0f;
    lux.foraminis_ora      = 2.0f;
    m->longinqua           = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    per (y = ZEPHYRUM; y < XVII; y++)
    {
        per (x = ZEPHYRUM; x < XXV; x++)
        {
            longe[y][x] = _octetus(&s, LATA / II - XII + x,
                ALTA / II - VIII + y) == plena;
        }
    }
    m->longinqua = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    per (y = ZEPHYRUM; y < XVII; y++)
    {
        per (x = ZEPHYRUM; x < XXV; x++)
        {
            b32 prope = _octetus(&s, LATA / II - XII + x,
                ALTA / II - VIII + y) == plena;

            si (prope == longe[y][x])
            {
                ambae++;
            }
            si (longe[y][x])
            {
                longinquae++;
                si (x < VIII)
                {
                    longinquae_sinistrae++;
                }
                si (x >= XVII)
                {
                    longinquae_dextrae++;
                }
            }
        }
    }
    imprimere("    ora: longinquae %u ex 425 (sinistrae %u, dextrae"
        " %u), non completae %u\n", longinquae, longinquae_sinistrae,
        longinquae_dextrae, ambae);
    CREDO_AEQUALIS_I32(ambae, ZEPHYRUM);
    CREDO_VERUM(longinquae > C);
    CREDO_VERUM(longinquae < CCCXXV);
    /* longinqua ad marginem foraminis (sinistra) frequentior */
    CREDO_VERUM(longinquae_sinistrae >= longinquae_dextrae + XV);
    /* TREMOR: pondus ab x solo pendet, ergo sine tremore quaeque
     * columna tota longinqua aut tota propinqua esset */
    per (x = ZEPHYRUM; x < XXV; x++)
    {
        i32 in_columna = ZEPHYRUM;

        per (y = ZEPHYRUM; y < XVII; y++)
        {
            in_columna += longe[y][x] ? I : ZEPHYRUM;
        }
        si (in_columna > ZEPHYRUM && in_columna < XVII)
        {
            mixtae++;
        }
    }
    CREDO_VERUM(mixtae >= XV);

    CREDO_GRADUS("ora: eadem scaena idem pingit (tremor stabilis)");
    summa_orae = _summa(&s);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa_orae);

    CREDO_GRADUS("ora: alte intus propinqua tota, longinqua nulla");
    lux.foramen[ZEPHYRUM] = -100.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II - XII, ALTA / II),
        plena);
    m->longinqua = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), vacua);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II + XII, ALTA / II),
        vacua);

    CREDO_GRADUS("ora: extra foramen propinqua non pingitur,"
        " longinqua tota");
    lux.foramen[ZEPHYRUM]  = 3.0f;
    lux.foramen[II]        = 5.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    m->longinqua = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), vacua);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II - XII, ALTA / II),
        vacua);

    CREDO_GRADUS("sine ora: propinqua extra foramen manet");
    lux.foraminis_ora = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    lux.foraminis_ora = 2.0f;

    CREDO_GRADUS("ora, foramen vacuum: propinqua manet");
    lux.foramen[II] = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    lux.foramen[II] = 5.0f;

    CREDO_GRADUS("ora: materia emissiva extra foramen manet");
    m->emissiva = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) != vacua);
    m->emissiva = FALSUM;

    /* UBIQUE: neque foramen neque acies eam tangunt; propinqua
     * communis eadem acie hebescit (margines mutantur) */
    CREDO_GRADUS("ubique: intra et extra foramen eadem, semper acuta");
    m->ubique = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    summa_orae             = _summa(&s);
    lux.foramen[ZEPHYRUM]  = -100.0f;
    lux.foramen[II]        = 100.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa_orae);
    integra              = _lucida(&s, plena);
    lux.acies_distantia  = 100.0f;
    lux.acies_zona       = 1.0f;
    lux.acies_transitus  = 2.0f;
    lux.acies_radius     = 0.04f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_lucida(&s, plena), integra);
    m->ubique = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(_lucida(&s, plena) < integra);
    lux.acies_radius       = 0.0f;
    lux.foramen[ZEPHYRUM]  = 3.0f;
    lux.foramen[II]        = 5.0f;

    CREDO_GRADUS("ora: herba extra foramen non pingitur");
    m->herbosa         = 2.0f;
    o.lux              = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux.foraminis_ora  = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) != vacua);
    lux.foraminis_ora = 2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), vacua);
    /* intus alte: herba manet */
    lux.foramen[ZEPHYRUM]  = -100.0f;
    lux.foramen[II]        = 100.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) != vacua);
    _scaenam_claudere(&s);
}

/* PUTEUS: circulus in materia perforabili, in scaena et in umbra */
interior vacuum
_sectio_puteus (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  plena;
                    i32  vacua;
                    i32  summa;
                    i32  tincta;
                    i32  x;
                    i32  y;
                    i32  aperta  = ZEPHYRUM;
                    i32  prava   = ZEPHYRUM;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.3f, 0.6f, 0.1f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("puteus nullus: materia perforabilis tota pingitur");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plena            = MEDIUM(&s);
    summa            = _summa(&s);
    m->perforabilis  = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("puteus: circulus patet, extra solum manet");
    lux.puteus[ZEPHYRUM]  = 0.0f;
    lux.puteus[I]         = 0.0f;
    lux.puteus[II]        = 0.3f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vacua = MEDIUM(&s);
    CREDO_VERUM(vacua >= plena + XL || plena >= vacua + XL);
    /* planum z = 0 est: circulus fascia x in [-0.3, 0.3] videtur */
    per (y = ALTA / II - VIII; y <= ALTA / II + VIII; y++)
    {
        per (x = LATA / II - XII; x <= LATA / II + XII; x++)
        {
            i32 octetus = _octetus(&s, x, y);

            aperta += octetus == vacua ? I : ZEPHYRUM;
            prava  += octetus != vacua && octetus != plena ? I
                : ZEPHYRUM;
        }
    }
    imprimere("    puteus: aperta %u ex 425, prava %u\n", aperta,
        prava);
    CREDO_AEQUALIS_I32(prava, ZEPHYRUM);
    CREDO_VERUM(aperta > XVII);

    CREDO_GRADUS("centrum z valet: circulus planum non tangit");
    lux.puteus[I] = 0.31f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("centrum x valet: medium manet, latus patet");
    lux.puteus[ZEPHYRUM]  = 5.0f;
    lux.puteus[I]         = 0.0f;
    lux.puteus[II]        = 4.98f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II - VIII, ALTA / II),
        plena);
    CREDO_AEQUALIS_I32(_octetus(&s, LATA / II + VIII, ALTA / II),
        vacua);

    CREDO_GRADUS("materia non perforabilis in puteo manet");
    m->perforabilis = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("signa cetera iuxta perforabilem adhuc leguntur");
    lux.puteus[II]        = 0.0f;
    lux.herbae[ZEPHYRUM]  = 2.0f;
    lux.herbae[I]         = 0.6f;
    lux.herbae[II]        = 0.2f;
    lux.herbae_vis        = 1.0f;
    m->viridis            = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    tincta = _summa(&s);
    CREDO_VERUM(tincta != summa);
    m->perforabilis = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), tincta);
    m->viridis = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);
    _scaenam_claudere(&s);
}

/* VELUM: res cedens inter oculum et personam abest, cetera manent */
interior vacuum
_sectio_velum (
    CredoContextus* c)
{
    /* latera domus: a secundo ad tertium, a quarto ad primum */
    hic_manens constans f32 POST[VIII] = { 9.0f, -5.0f, 9.0f, 0.25f,
        -9.0f, 0.25f, -9.0f, -5.0f };
    hic_manens constans f32 ANTE[VIII] = { -9.0f, 5.0f, -9.0f, -0.25f,
        9.0f, -0.25f, 9.0f, 5.0f };
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  plena;
                    i32  vacua;
                    i32  summa;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.3f, 0.6f, 0.1f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    /* planum z = 0, oculus ad z = 4, persona post planum ad z = -4 */
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);

    CREDO_GRADUS("velum nullum: materia cedens tota pingitur");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plena      = MEDIUM(&s);
    summa      = _summa(&s);
    m->cedens  = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("velum: quod ante personam est cedit");
    lux.velum[ZEPHYRUM]  = 0.0f;
    lux.velum[I]         = 0.0f;
    lux.velum[II]        = -4.0f;
    lux.velum[III]       = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vacua = MEDIUM(&s);
    CREDO_VERUM(vacua >= plena + XL || plena >= vacua + XL);

    CREDO_GRADUS("persona ante planum: nihil cedit");
    lux.velum[II] = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("persona alte supra planum: quod infra genua est manet");
    lux.velum[I]   = 3.0f;
    lux.velum[II]  = -0.4f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);

    CREDO_GRADUS("domus cedens: paries eius abest, paries vicini manet");
    lux.velum[I]                       = 0.0f;
    lux.velum[II]                      = -4.0f;
    lux.velum[III]                     = 0.0f;
    lux.cedentes[ZEPHYRUM].vis         = 1.0f;
    lux.cedentes[ZEPHYRUM].planum[II]  = -100.0f;
    /* domus post planum: paries foras spectat */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        lux.cedentes[ZEPHYRUM].anguli[k] = POST[k];
    }
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), vacua);
    /* domus ante planum: paries vicini, in domum spectat */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        lux.cedentes[ZEPHYRUM].anguli[k] = ANTE[k];
    }
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);
    lux.cedentes[ZEPHYRUM].vis  = 0.0f;
    lux.velum[III]              = 1.0f;

    CREDO_GRADUS("materia non cedens manet");
    lux.velum[I]   = 0.0f;
    lux.velum[II]  = -4.0f;
    m->cedens      = FALSUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);
    _scaenam_claudere(&s);
}

/* FRONDES: res ventosa inter oculum et personam aut iuxta oculum
 * abest, cetera manent */
interior vacuum
_sectio_frondes (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
          StatuaMateria* m = &q->materiae[ZEPHYRUM];
           StatuaLocata* l;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
                    i32  plena;
                    i32  vacua;
                    i32  summa;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    _colorare(q, ZEPHYRUM, 0.3f, 0.6f, 0.1f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    /* planum z = 0, oculus ad z = 10, persona post planum ad z = -4 */
    l              = _locatas(c, &q, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 10.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);
    m->ventosa     = 1.0f;

    CREDO_GRADUS("frondes nullae: res ventosa tota pingitur");
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plena = MEDIUM(&s);
    summa = _summa(&s);

    CREDO_GRADUS("quod ante personam est cedit");
    lux.frondes[II]   = -4.0f;
    lux.frondes[III]  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    vacua = MEDIUM(&s);
    CREDO_VERUM(vacua >= plena + XL || plena >= vacua + XL);

    CREDO_GRADUS("persona ante planum: nihil cedit");
    lux.frondes[II] = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(_summa(&s), summa);

    CREDO_GRADUS("persona eadem, oculus proximus: cedit");
    lux.frondes[II]  = 1.0f;
    o.locus.z        = 3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), vacua);

    CREDO_GRADUS("res non ventosa manet, etiam cedens");
    m->ventosa  = 0.0f;
    m->cedens   = VERUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plena);
    _scaenam_claudere(&s);
}

/* VAPORES: globuli molles post aquam picti */
interior vacuum
_sectio_vapores (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata* l;
     StereometriaMatrix  locatio;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
            StatuaVapor* v;
                    i32  sine;
                    i32  margo;
                    i32  plenus;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    v = (StatuaVapor*)piscina_allocare(c->piscina,
        (memoriae_index)(STATUA_PICTRIX_VAPORES_MAXIMI + X)
            * magnitudo(StatuaVapor));
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_VAPORES_MAXIMI + X; k++)
    {
        v[k].x       = 0.0f;
        v[k].y       = 1.0f;
        v[k].z       = 0.0f;
        v[k].radius  = 0.8f;
        v[k].candor  = 0.0f;
    }
    v[ZEPHYRUM].candor = 1.0f;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    locatio        = _supinum(40.0f, 0.0f, -1.0f);
    l              = _locatas(c, &q, &locatio, I, FALSUM);
    o              = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 1.0f, 0.0f);
    lux            = _lux_nulla();
    /* solum sine luce caeli obscurum: lux directa a tergo eius */
    _tria(lux.caelum, 0.05f);
    _tria(lux.sol, 1.0f);
    o.lux               = stereometria_vector(0.0f, -1.0f, 0.0f);
    lux.aqua            = 1.0f;
    lux.aquae_altitudo  = -2.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sine   = MEDIUM(&s);
    margo  = ANGULUS(&s);

    CREDO_GRADUS("unus: medium clarum, angulus intactus");
    lux.vapores = v;
    lux.vaporum = I;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plenus = MEDIUM(&s);
    imprimere("    sine %u, in vapore %u\n", sine, plenus);
    CREDO_VERUM(plenus > sine + XL);
    CREDO_AEQUALIS_I32(ANGULUS(&s), margo);

    CREDO_GRADUS("candor dimidius minus tegit");
    v[ZEPHYRUM].candor = 0.3f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_VERUM(MEDIUM(&s) < plenus);
    CREDO_VERUM(MEDIUM(&s) > sine);

    CREDO_GRADUS("sub solo nihil; sine aqua idem pingitur");
    v[ZEPHYRUM].candor  = 1.0f;
    v[ZEPHYRUM].y       = -3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);
    v[ZEPHYRUM].y  = 1.0f;
    lux.aqua       = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plenus);
    lux.vaporum = ZEPHYRUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);
    lux.aqua = 1.0f;

    CREDO_GRADUS("ultra maximum: primi manent, ultimi omittuntur");
    lux.vaporum = STATUA_PICTRIX_VAPORES_MAXIMI + X;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plenus);
    v[ZEPHYRUM].candor                           = 0.0f;
    v[STATUA_PICTRIX_VAPORES_MAXIMI + I].candor  = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);
    v[STATUA_PICTRIX_VAPORES_MAXIMI - I].candor    = 1.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plenus);

    _scaenam_claudere(&s);
}

/* SCINTILLAE: puncta lucentia scaenae addita */
interior vacuum
_sectio_scintillae (
    CredoContextus* c)
{
                 Scaena  s;
                 Statua* q = _statuam_parare(c, I, Z_UNUM);
           StatuaLocata* l;
     StereometriaMatrix  locatio;
       StatuaPictrixLux  lux;
           StatuaOculus  o;
        StatuaScintilla* v;
                    i32  sine;
                    i32  margo;
                    i32  plenus;
                    i32  k;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    v = (StatuaScintilla*)piscina_allocare(c->piscina,
        (memoriae_index)(STATUA_PICTRIX_SCINTILLAE_MAXIMAE + X)
            * magnitudo(StatuaScintilla));
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_SCINTILLAE_MAXIMAE + X; k++)
    {
        v[k].x        = 0.0f;
        v[k].y        = 1.0f;
        v[k].z        = 0.0f;
        v[k].radius   = 0.3f;
        v[k].ambitus  = 0.0f;
        _tria(v[k].lux, 0.0f);
    }
    _tria(v[ZEPHYRUM].lux, 1.0f);
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    locatio        = _supinum(40.0f, 0.0f, -1.0f);
    l              = _locatas(c, &q, &locatio, I, FALSUM);
    o              = _oculus(0.0f, 6.0f, 0.0f, 0.0f, 90.0f);
    o.illuminatum  = VERUM;
    /* solum obscurum: lux directa a tergo eius */
    o.lux  = stereometria_vector(0.0f, -1.0f, 0.0f);
    lux    = _lux_nulla();
    _tria(lux.caelum, 0.05f);
    _tria(lux.sol, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    sine   = MEDIUM(&s);
    margo  = ANGULUS(&s);

    CREDO_GRADUS("una: medium clarum, angulus intactus");
    lux.scintillae    = v;
    lux.scintillarum  = I;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    plenus = MEDIUM(&s);
    imprimere("    sine %u, in scintilla %u\n", sine, plenus);
    CREDO_VERUM(plenus > sine + XL);
    CREDO_AEQUALIS_I32(ANGULUS(&s), margo);

    CREDO_GRADUS("res propior eam tegit");
    v[ZEPHYRUM].y = -3.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);
    v[ZEPHYRUM].y = 1.0f;

    CREDO_GRADUS("nulla: pictura prior redit");
    lux.scintillarum = ZEPHYRUM;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);

    CREDO_GRADUS("ultra maximum: primae manent, ultimae omittuntur");
    lux.scintillarum = STATUA_PICTRIX_SCINTILLAE_MAXIMAE + X;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), plenus);
    _tria(v[ZEPHYRUM].lux, 0.0f);
    _tria(v[STATUA_PICTRIX_SCINTILLAE_MAXIMAE + I].lux, 1.0f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_I32(MEDIUM(&s), sine);

    _scaenam_claudere(&s);
}

/* QUALITAS: ordinaria picturam non mutat; quaeque pars facit quod
 * dicit; ordinaria iterum posita picturam priorem ad octetum reddit */
interior vacuum
_sectio_qualitas (
    CredoContextus* c)
{
                   Scaena  s;
                   Statua* q = _statuam_parare(c, I, Z_UNUM);
             StatuaLocata* l;
         StatuaPictrixLux  lux;
             StatuaOculus  o;
    StatuaPictrixQualitas  qualitas;
      StatuaPictrixNumeri  n;
           PictrixMemoria  plena;
           PictrixMemoria  parca;
                      i32* prior;
                      i32  medium;
           memoriae_index  octeti;

    si (!_scaenam(c, &s, C))
    {
        _sine_corpore(c);
        redde;
    }
    /* textura alba: colorem non mutat */
    q->texturae = (Imago*)_locus(c,
        magnitudo(Imago));
    q->texturarum                   = I;
    q->texturae[ZEPHYRUM].latitudo  = XVI;
    q->texturae[ZEPHYRUM].altitudo  = XVI;
    q->texturae[ZEPHYRUM].pixela    = (i8*)_locus(c, CCLVI * IV);
    memset(q->texturae[ZEPHYRUM].pixela, 255, CCLVI * IV);
    q->materiae[ZEPHYRUM].textura      = ZEPHYRUM;
    CREDO_NECESSE(statua_finire(q, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, q));
    l              = _locatas(c, &q, NIHIL, I, VERUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, -1.0f);
    lux            = _lux_nulla();
    _tria(lux.caelum, 0.5f);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    medium  = MEDIUM(&s);
    octeti  = (memoriae_index)s.latitudo * s.altitudo * magnitudo(i32);
    prior   = (i32*)_locus(c, octeti);
    memcpy(prior, s.quadrum, octeti);
    pictrix_memoria(s.pictrix, &plena);
    CREDO_AEQUALIS_I32(n.trianguli, II);
    CREDO_AEQUALIS_I32(n.parvae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(plena.metae, 4096u * 4096u * IV + IV
        + LATA * ALTA * (VIII + VIII + IV));

    CREDO_GRADUS("scala, umbrae, acies: metae minores");
    qualitas                 = statua_pictrix_qualitas_ordinaria();
    qualitas.scala           = 0.5f;
    qualitas.umbrarum_latus  = 256u;
    qualitas.sine_acie       = VERUM;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_VERUM(_prope(MEDIUM(&s), medium));
    pictrix_memoria(s.pictrix, &parca);
    CREDO_AEQUALIS_I32(parca.metae, 256u * 256u * IV + VIII + IV
        + LATA * ALTA / IV * (VIII + IV));
    CREDO_AEQUALIS_I32(parca.vertices, plena.vertices);

    CREDO_GRADUS("textura statuae iam paratae statim minuitur");
    qualitas                 = statua_pictrix_qualitas_ordinaria();
    qualitas.texturae_latus  = IV;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    pictrix_memoria(s.pictrix, &parca);
    CREDO_MINOR_I32(parca.texturae, plena.texturae);
    CREDO_VERUM(statua_pictrix_parata(s.sp, q));
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_VERUM(_prope(MEDIUM(&s), medium));

    CREDO_GRADUS("umbrator simplex lucem ambientem eandem dat");
    qualitas                   = statua_pictrix_qualitas_ordinaria();
    qualitas.umbrator_simplex  = VERUM;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    lux.nitor = 0.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    imprimere("    simplex %u, plenus %u\n", MEDIUM(&s), medium);
    CREDO_VERUM(_prope(MEDIUM(&s), medium));

    /* radius quadrati radix II, distantia IV, campus LX: 0.612 */
    CREDO_GRADUS("res parva omittitur, maior limite manet");
    qualitas             = statua_pictrix_qualitas_ordinaria();
    qualitas.res_minima  = 0.55f;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_AEQUALIS_I32(n.pictiones, I);
    qualitas.res_minima = 0.7f;
    statua_pictrix_qualitatem_ponere(s.sp, &qualitas);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_AEQUALIS_I32(n.pictiones, ZEPHYRUM);
    CREDO_AEQUALIS_I32(n.parvae, I);

    CREDO_GRADUS("oculus artus rem auget: iterum pingitur");
    o.campus = 30.0f;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_AEQUALIS_I32(n.pictiones, I);
    o.campus = 60.0f;

    CREDO_GRADUS("quod cyclos habet numquam omittitur");
    q->cyclorum = I;
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_AEQUALIS_I32(n.pictiones, I);
    q->cyclorum = ZEPHYRUM;

    CREDO_GRADUS("ordinaria iterum: pictura prior ad octetum");
    statua_pictrix_qualitatem_ponere(s.sp, NIHIL);
    CREDO_NECESSE(_lucem_pingere(&s, l, I, &o, &lux, &n));
    CREDO_VERUM(memcmp(prior, s.quadrum, octeti) == ZEPHYRUM);
    pictrix_memoria(s.pictrix, &parca);
    CREDO_AEQUALIS_I32(parca.metae, plena.metae);
    CREDO_AEQUALIS_I32(parca.texturae, plena.texturae);
    _scaenam_claudere(&s);
}

/* machina ficte amissa et in loco refecta: picturae eaedem ad
 * pixelum, statuis non iterum datis */
interior vacuum
_sectio_restituta (
    CredoContextus* c)
{
                   Scaena  s;
                   Statua* t       = _statuam_parare(c, I, Z_UNUM);
                   Statua* e       = _statuam_parare(c, I, Z_UNUM);
                       i8* pixela  = (i8*)_locus(c, XVI);
             StatuaLocata* lt;
             StatuaLocata* le;
         StatuaPictrixLux  lux;
             StatuaOculus  o;
    StatuaPictrixQualitas  q;
   constans StatuaSphaera* sphaerae;
                      i32* prima;
                      i32* altera;
           memoriae_index  mensura;
                      i32  k;

    si (!_scaenam_amittendam(c, &s, C, II))
    {
        _sine_corpore(c);
        redde;
    }
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        pixela[k] = (i8)((k & III) == III ? 255u : 40u + k * VIII);
    }
    t->texturae = (Imago*)_locus(c, magnitudo(Imago));
    t->texturarum = I;
    t->texturae[ZEPHYRUM].latitudo = II;
    t->texturae[ZEPHYRUM].altitudo = II;
    t->texturae[ZEPHYRUM].pixela = pixela;
    t->materiae[ZEPHYRUM].textura = ZEPHYRUM;
    _colorare(e, ZEPHYRUM, 0.8f, 0.3f, 0.1f);
    CREDO_NECESSE(statua_finire(t, c->piscina));
    CREDO_NECESSE(statua_finire(e, c->piscina));
    CREDO_VERUM(statua_pictrix_parare(s.sp, t));
    CREDO_VERUM(statua_pictrix_parare(s.sp, e));
    lt             = _locatas(c, &t, NIHIL, I, FALSUM);
    le             = _locatas(c, &e, NIHIL, I, FALSUM);
    o              = _oculus(0.0f, 0.0f, 4.0f, 0.0f, 0.0f);
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(0.0f, 0.0f, 1.0f);
    lux            = _lux_nulla();
    _tria(lux.sol, 1.0f);
    q                   = statua_pictrix_qualitas_ordinaria();
    q.umbrator_simplex  = VERUM;
    q.scala             = 0.5f;
    statua_pictrix_qualitatem_ponere(s.sp, &q);
    sphaerae = statua_pictrix_sphaerae(s.sp, t);
    CREDO_NON_NIHIL(sphaerae);

    CREDO_GRADUS("quadra duo, post alterum machina amissa");
    CREDO_NECESSE(_lucem_pingere(&s, lt, I, &o, &lux, NIHIL));
    mensura = (memoriae_index)s.latitudo * (memoriae_index)s.altitudo
        * magnitudo(i32);
    prima   = (i32*)_locus(c, mensura);
    altera  = (i32*)_locus(c, mensura);
    memcpy(prima, s.quadrum, mensura);
    CREDO_FALSUM(_lucem_pingere(&s, le, I, &o, &lux, NIHIL));
    memcpy(altera, s.quadrum, mensura);
    CREDO_VERUM(memcmp(prima, altera, mensura) != ZEPHYRUM);
    CREDO_VERUM(pictrix_amissa(s.pictrix) != PICTRIX_AMISSIO_NULLA);
    CREDO_FALSUM(statua_pictrix_restituere(s.sp));

    CREDO_GRADUS("in loco refecta: statuae paratae manent");
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    CREDO_VERUM(statua_pictrix_restituere(s.sp));
    CREDO_AEQUALIS_I32(pictrix_amissa(s.pictrix),
        PICTRIX_AMISSIO_NULLA);
    CREDO_VERUM(statua_pictrix_parata(s.sp, t));
    CREDO_VERUM(statua_pictrix_parata(s.sp, e));
    CREDO_VERUM(statua_pictrix_sphaerae(s.sp, t) == sphaerae);

    CREDO_GRADUS("picturae eaedem ad pixelum");
    CREDO_NECESSE(_lucem_pingere(&s, lt, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_S32(memcmp(prima, s.quadrum, mensura), ZEPHYRUM);
    CREDO_NECESSE(_lucem_pingere(&s, le, I, &o, &lux, NIHIL));
    CREDO_AEQUALIS_S32(memcmp(altera, s.quadrum, mensura), ZEPHYRUM);
    _scaenam_claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "quadratum", _sectio_quadratum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lux", _sectio_lux, NIHIL, NIHIL, NIHIL, NIHIL },
    { "textura", _sectio_textura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunditas", _sectio_profunditas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "renovatio", _sectio_renovatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pannus", _sectio_pannus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sphaerae", _sectio_sphaerae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sphaerae servatae", _sectio_sphaerae_servatae, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "praeparatio", _sectio_praeparatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "coacervatio", _sectio_coacervatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ordinatio", _sectio_ordinatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lucis", _sectio_lucis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "materia", _sectio_materia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabulae", _sectio_tabulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procul", _sectio_procul, NIHIL, NIHIL, NIHIL, NIHIL },
    { "proiecta", _sectio_proiecta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nix", _sectio_nix, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umor", _sectio_umor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbrae nubium", _sectio_umbrae_nubium, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "herbae", _sectio_herbae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "foramen", _sectio_foramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "puteus", _sectio_puteus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "velum", _sectio_velum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "frondes", _sectio_frondes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gramen", _sectio_gramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ventus", _sectio_ventus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transitus", _sectio_transitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbrae", _sectio_umbrae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "custos umbrae", _sectio_custos_umbrae, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "nebula", _sectio_nebula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flumina", _sectio_flumina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vapores", _sectio_vapores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "foci", _sectio_foci, NIHIL, NIHIL, "gravis", NIHIL },
    { "foci otiosi", _sectio_foci_otiosi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scintillae", _sectio_scintillae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "qualitas", _sectio_qualitas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "restituta", _sectio_restituta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_pictrix", SECTIONES);
}
