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
#include "statua_pictrix.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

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

/* FALSUM = pictrix hic corpus non habet */
interior b32
_scaenam (
    CredoContextus* c,
            Scaena* s,
               i32  pictionum)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "probatio_statua_pictrix";
    configuratio.x         = C;
    configuratio.y         = C;
    configuratio.latitudo  = FENESTRA_LATA;
    configuratio.altitudo  = FENESTRA_ALTA;
    configuratio.vexilla   = FENESTRA_RETRO;
    optiones.mollis        = VERUM;
    optiones.vigil         = VERUM;
    optiones.sine_mora     = VERUM;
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

/* scaena creari non potuit: in Windows culpa, alibi pactum corporis
 * vacui */
interior vacuum
_sine_corpore (
    CredoContextus* c)
{
    CREDO_GRADUS("pictrix hic corpus non habet");
#ifdef _WIN32
    (vacuum)c;
    CREDO_CULPA("statua_pictrix in Windows creari debet");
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
            CREDO_AEQUALIS_I32(numeri.pictae, numeri.pictiones);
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
    CREDO_AEQUALIS_I32(numeri.pictae, numeri.pictiones);
    CREDO_MAIOR_I32(r.tecta, 200u);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
    /* sine sphaeris: omnes machinae dantur, pictura eadem */
    r = _ambo(c, &s, novem, locationes, IX, &o, FALSUM, &numeri, &p);
    CREDO_AEQUALIS_I32(numeri.praeteritae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.pictiones, XVIII);
    CREDO_MINOR_AUT_AEQUALIS_I32(r.differentia, r.tecta / XL);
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
    CREDO_AEQUALIS_I32(basis, IV);  /* tres apparatus et truncus */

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

    CREDO_GRADUS("omnes dimittere: statuae ipsae non leguntur");
    CREDO_VERUM(statua_pictrix_parare(s.sp, a));
    CREDO_VERUM(statua_pictrix_parare(s.sp, b));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis + III);
    statua_pictrix_omnes_dimittere(s.sp);
    statua_pictrix_omnes_dimittere(NIHIL);
    CREDO_FALSUM(statua_pictrix_parata(s.sp, a));
    CREDO_FALSUM(statua_pictrix_parata(s.sp, b));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);

    CREDO_GRADUS("statua vacua paratur sine rebus et nihil pingit");
    CREDO_VERUM(statua_pictrix_parare(s.sp, vacua));
    CREDO_AEQUALIS_I32(pictrix_res_vivae(s.pictrix), basis);
    l[ZEPHYRUM].statua = vacua;
    CREDO_VERUM(_machina_pingere(&s, l, I, &o, &numeri));
    CREDO_AEQUALIS_I32(numeri.pictiones, ZEPHYRUM);
    CREDO_AEQUALIS_I32(numeri.imparatae, ZEPHYRUM);
    l[ZEPHYRUM].statua = a;

    CREDO_GRADUS("argumenta prava negantur, nihil pingitur");
    CREDO_FALSUM(statua_pictrix_parare(s.sp, NIHIL));
    CREDO_FALSUM(statua_pictrix_parare(NIHIL, a));
    CREDO_NIHIL(statua_pictrix_creare(c->piscina, s.pictrix,
        ZEPHYRUM));
    CREDO_NIHIL(statua_pictrix_creare(NIHIL, s.pictrix, X));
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

hic_manens constans CredoSectio SECTIONES[] = {
    { "quadratum", _sectio_quadratum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lux", _sectio_lux, NIHIL, NIHIL, NIHIL, NIHIL },
    { "textura", _sectio_textura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "profunditas", _sectio_profunditas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statuae", _sectio_statuae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sphaerae", _sectio_sphaerae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "praeparatio", _sectio_praeparatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_pictrix", SECTIONES);
}
