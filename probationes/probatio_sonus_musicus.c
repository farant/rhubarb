/* probatio_sonus_musicus.c - carmen sub ludo per exitum falsum: mixtura
 * vera sine instrumento soni; sedes alienae, evanescentia, reditus */
#include "latina.h"
#include "credo.h"
#include "sonus_musicus.h"
#include <math.h>
#include <string.h>

#define AGMEN  DCCC              /* quadra per pulsum: ~XVI ms */

nomen structura {
    Mixtura* mixtura;            /* communis, ut sonus_ambiens */
        b32  apertus;
        i32  tibiae;             /* iussa incipientia */
        i32  infra;              /* sedes ambientis tacta: vitium */
        f32  apex;               /* ultimi agminis */
} Fundus;

interior b32
_aperire (
     vacuum* ctx,
    Mixtura* mixtura)
{
    (vacuum)mixtura;
    redde ((Fundus*)ctx)->apertus;
}

interior vacuum
_claudere (
    vacuum* ctx)
{
    (vacuum)ctx;
}

interior s64
_momentum (
    vacuum* ctx)
{
    redde mixtura_momentum(((Fundus*)ctx)->mixtura);
}

interior i32
_mora (
    vacuum* ctx)
{
    (vacuum)ctx;
    redde ZEPHYRUM;
}

interior b32
_iubere (
                    vacuum* ctx,
    constans MixturaIussum* iussum)
{
    Fundus* f = (Fundus*)ctx;

    si (iussum->genus == MIXTURA_IUSSUM_TIBIAM)
    {
        f->tibiae++;
    }
    si (   !mixtura_ansa_nulla(iussum->ansa)
        && iussum->ansa.sedes < SONUS_AMBIENS_VOCES)
    {
        f->infra++;
    }
    redde mixtura_iubere(f->mixtura, iussum);
}

interior b32
_nuntium_legere (
            vacuum* ctx,
    MixturaNuntius* nuntius)
{
    redde mixtura_nuntium_legere(((Fundus*)ctx)->mixtura, nuntius);
}

interior b32
_nusquam (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    (vacuum)contextus;
    (vacuum)fons;
    (vacuum)mensura;
    via[ZEPHYRUM] = '\0';
    redde FALSUM;
}

interior vacuum
_parare (
    CredoContextus* c,
      SonusAmbiens* s,
            Fundus* f,
      SonusMusicus* m)
{
    SonusAmbiensForma forma;
         MixturaForma voces;
      ConcentusExitus exitus;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    memset(f, ZEPHYRUM, magnitudo(*f));
    forma.titulus  = "probatio";
    forma.volumen  = 1.0f;
    forma.via      = _nusquam;
    CREDO_NECESSE(sonus_ambiens_initiare(s, &forma, c->piscina));
    voces.voces   = SONUS_AMBIENS_VOCES + SONUS_AMBIENS_ALIENAE;
    voces.iussa   = DXII;
    voces.nuntii  = CCLVI;
    f->mixtura    = mixtura_creare(c->piscina, &voces);
    f->apertus    = VERUM;
    CREDO_NECESSE(f->mixtura != NIHIL);
    exitus.aperire         = _aperire;
    exitus.claudere        = _claudere;
    exitus.momentum        = _momentum;
    exitus.mora            = _mora;
    exitus.iubere          = _iubere;
    exitus.nuntium_legere  = _nuntium_legere;
    exitus.ctx             = f;
    CREDO_NECESSE(sonus_musicus_parare(m, s, c->piscina, &exitus));
}

hic_manens f32 _exempla[II * AGMEN];

interior vacuum
_exempla_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(_exempla, ZEPHYRUM, magnitudo(_exempla));
}

/* pulsus @numerus ludi; apicem omnium reddit */
interior f32
_ludere (
          Fundus* f,
    SonusMusicus* m,
             i32  numerus)
{
               f32 apex = 0.0f;
               i32 k;
               i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        sonus_musicus_curare(m, XVI);
        mixtura_reddere(f->mixtura, _exempla, AGMEN);
        f->apex = 0.0f;
        per (j = ZEPHYRUM; j < II * AGMEN; j++)
        {
            f32 a = (f32)fabs((f64)_exempla[j]);

            f->apex = a > f->apex ? a : f->apex;
        }
        apex = f->apex > apex ? f->apex : apex;
    }
    redde apex;
}

interior vacuum
_sectio_sonare (
    CredoContextus* c)
{
    SonusAmbiens s;
          Fundus f;
    SonusMusicus m;
             i32 tibiae;

    _parare(c, &s, &f, &m);

    CREDO_GRADUS("nihil petitum: silentium, liber non legitur");
    CREDO_VERUM(_ludere(&f, &m, X) == 0.0f);
    CREDO_FALSUM(m.lectus);

    CREDO_GRADUS("carmen petitum sonat, in sedibus alienis solis");
    sonus_musicus_petere(&m, "fodina");
    CREDO_NECESSE(m.petitum != NIHIL);
    CREDO_VERUM(_ludere(&f, &m, CXX) > 0.02f);
    CREDO_VERUM(m.nunc == m.petitum);
    CREDO_VERUM(f.tibiae > VIII);
    CREDO_AEQUALIS_I32(f.infra, ZEPHYRUM);

    CREDO_GRADUS("idem iterum petitum: nihil denuo incipit");
    tibiae = f.tibiae;
    sonus_musicus_petere(&m, m.titulus);
    (vacuum)_ludere(&f, &m, I);
    CREDO_VERUM(m.cadit == ZEPHYRUM && f.tibiae - tibiae < VIII);

    CREDO_GRADUS("diu sonans sedes non exhaurit");
    (vacuum)_ludere(&f, &m, DC);
    tibiae = f.tibiae;
    CREDO_VERUM(_ludere(&f, &m, CXX) > 0.02f);
    CREDO_VERUM(f.tibiae > tibiae + VIII);
}

interior vacuum
_sectio_mutare (
    CredoContextus* c)
{
    SonusAmbiens s;
          Fundus f;
    SonusMusicus m;

    _parare(c, &s, &f, &m);
    sonus_musicus_petere(&m, "fodina");
    (vacuum)_ludere(&f, &m, CXX);

    CREDO_GRADUS("recusatum cadit, iterum petitum redit");
    sonus_musicus_petere(&m, NIHIL);
    (vacuum)_ludere(&f, &m, X);
    CREDO_VERUM(m.nunc != NIHIL && m.cadit > ZEPHYRUM);
    sonus_musicus_petere(&m, "fodina");
    CREDO_VERUM(_ludere(&f, &m, LX) > 0.02f);
    CREDO_VERUM(m.nunc != NIHIL && m.cadit == ZEPHYRUM);

    CREDO_GRADUS("recusatum post evanescentiam tacet");
    sonus_musicus_petere(&m, NIHIL);
    (vacuum)_ludere(&f, &m, CC);
    CREDO_NIHIL(m.nunc);
    (vacuum)_ludere(&f, &m, DC);
    CREDO_VERUM(f.apex < 0.001f);

    CREDO_GRADUS("aliud carmen priori succedit");
    sonus_musicus_petere(&m, "fodina");
    (vacuum)_ludere(&f, &m, LX);
    sonus_musicus_petere(&m, "korobeiniki");
    (vacuum)_ludere(&f, &m, CXX);
    CREDO_VERUM(m.nunc == m.petitum && m.nunc != NIHIL);
    CREDO_VERUM(f.apex > 0.01f);

    CREDO_GRADUS("sistere statim: vox nulla pendet");
    s.aula_missa = 0.5f;
    sonus_musicus_sistere(&m);
    CREDO_NIHIL(m.nunc);
    CREDO_VERUM(s.aula_missa < 0.0f);
    (vacuum)_ludere(&f, &m, CC);
    CREDO_VERUM(f.apex < 0.001f);
}

interior vacuum
_sectio_redire (
    CredoContextus* c)
{
    SonusAmbiens s;
          Fundus f;
    SonusMusicus m;
             s64 mensura = IV * CANTUS_PULSUS_QUARTAE;
             s64 cadens;
             i32 k;

    _parare(c, &s, &f, &m);
    sonus_musicus_petere(&m, "fodina");
    (vacuum)_ludere(&f, &m, CDL);

    CREDO_GRADUS("evanescentia a vocante: longior diutius sonat");
    sonus_musicus_transitum_ponere(&m, MM);
    sonus_musicus_petere(&m, "korobeiniki");
    (vacuum)_ludere(&f, &m, C);
    CREDO_VERUM(m.nunc != m.petitum);
    cadens = m.cadens;
    CREDO_VERUM(cadens > ZEPHYRUM && cadens % mensura == ZEPHYRUM);
    CREDO_VERUM(cadens <= cantor_pulsus(m.cantor));
    (vacuum)_ludere(&f, &m, L);
    CREDO_VERUM(m.nunc == m.petitum);
    CREDO_VERUM(cantor_pulsus(m.cantor) < cadens);

    CREDO_GRADUS("intermissum ad mensuram suam redit, lente crescens");
    sonus_musicus_transitum_ponere(&m, ZEPHYRUM);
    sonus_musicus_petere(&m, "fodina");
    per (k = ZEPHYRUM; k < C && m.nunc != m.petitum; k++)
    {
        (vacuum)_ludere(&f, &m, I);
    }
    CREDO_VERUM(m.nunc == m.petitum);
    (vacuum)_ludere(&f, &m, II);
    CREDO_VERUM(cantor_pulsus(m.cantor) >= cadens);
    CREDO_VERUM(cantor_pulsus(m.cantor) < cadens + mensura);
    CREDO_VERUM(f.apex < 0.05f);
    CREDO_VERUM(_ludere(&f, &m, CXX) > 0.02f);

    CREDO_GRADUS("quod interea sonuit denuo ab initio incipit");
    sonus_musicus_petere(&m, "korobeiniki");
    per (k = ZEPHYRUM; k < C && m.nunc != m.petitum; k++)
    {
        (vacuum)_ludere(&f, &m, I);
    }
    CREDO_VERUM(m.nunc == m.petitum);
    CREDO_VERUM(cantor_pulsus(m.cantor) < CANTUS_PULSUS_QUARTAE);

    CREDO_GRADUS("post silentium quoque redit; sistere obliviscitur");
    sonus_musicus_petere(&m, NIHIL);
    (vacuum)_ludere(&f, &m, C);
    CREDO_NIHIL(m.nunc);
    CREDO_VERUM(m.intermissum != NIHIL);
    sonus_musicus_sistere(&m);
    CREDO_NIHIL(m.intermissum);
}

interior vacuum
_sectio_tacere (
    CredoContextus* c)
{
    SonusAmbiens s;
          Fundus f;
    SonusMusicus m;

    _parare(c, &s, &f, &m);

    CREDO_GRADUS("carmen ignotum: silentium");
    sonus_musicus_petere(&m, "carmen_quod_deest");
    CREDO_NIHIL(m.petitum);
    CREDO_VERUM(_ludere(&f, &m, XX) == 0.0f);

    CREDO_GRADUS("lucrum 0: carmen currit, nihil auditur");
    sonus_musicus_lucrum_ponere(&m, 0.0f);
    sonus_musicus_petere(&m, "korobeiniki");
    CREDO_VERUM(_ludere(&f, &m, LX) < 0.0001f);
    CREDO_VERUM(m.nunc != NIHIL);
    sonus_musicus_lucrum_ponere(&m, 0.5f);
    CREDO_VERUM(_ludere(&f, &m, LX) > 0.01f);

    CREDO_GRADUS("exitus clausus: exspectat, deinde incipit");
    sonus_musicus_sistere(&m);
    f.apertus = FALSUM;
    CREDO_VERUM(sonus_musicus_parare(&m, &s, c->piscina, NIHIL));
    sonus_musicus_petere(&m, "fodina");
    sonus_musicus_curare(&m, XVI);
    CREDO_NIHIL(m.nunc);
    sonus_musicus_sistere(&m);
    CREDO_FALSUM(sonus_musicus_parare(&m, NIHIL, c->piscina, NIHIL));
    sonus_musicus_petere(&m, "fodina");
    sonus_musicus_curare(&m, XVI);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sonare", _sectio_sonare, _exempla_parare, NIHIL, NIHIL, NIHIL },
    { "mutare", _sectio_mutare, _exempla_parare, NIHIL, NIHIL, NIHIL },
    { "redire", _sectio_redire, _exempla_parare, NIHIL, NIHIL, NIHIL },
    { "tacere", _sectio_tacere, _exempla_parare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_musicus", SECTIONES);
}
