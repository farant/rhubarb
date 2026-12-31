/* imagines_schirmi.c - vide imagines_schirmi.h */

#include "imagines_schirmi.h"
#include "imagines_schirmi_umbratores.h"
#include <math.h>
#include <string.h>

#define PI_DIMIDIUM_GRADUS  (3.14159265358979 / 360.0)

b32
imagines_schirmi_initiare (
    ImaginesSchirmi* im,
            Pictrix* pictrix)
{
       hic_manens constans i32 ALBUM[I] = { 0xFFFFFFFFu };
    PictrixApparatusDescriptio d;

    memset(im, ZEPHYRUM, magnitudo(*im));
    memset(&d, ZEPHYRUM, magnitudo(d));
    im->pictrix              = pictrix;
    d.titulus                = "imagines_schirmi";
    d.fons_hlsl              = UMBRATOR_IMAGO_SCHIRMI_HLSL;
    d.fons_metal             = UMBRATOR_IMAGO_SCHIRMI_METAL;
    d.facies                 = PICTRIX_FACIES_AMBAE;
    d.mixtio                 = PICTRIX_MIXTIO_ALPHA;
    im->apparatus[ZEPHYRUM]  = pictrix_apparatum_creare(pictrix, &d);
    d.titulus                = "imagines_schirmi_lux";
    d.mixtio                 = PICTRIX_MIXTIO_ADDITA;
    im->apparatus[I]         = pictrix_apparatum_creare(pictrix, &d);
    im->alba                 = imagines_schirmi_imaginem(im, "alba", I,
        I, ALBUM);
    redde im->apparatus[ZEPHYRUM].ansa != ZEPHYRUM
        && im->apparatus[I].ansa != ZEPHYRUM
        && im->alba.ansa != ZEPHYRUM;
}

vacuum
imagines_schirmi_solvere (
    ImaginesSchirmi* im)
{
    i32 k;

    si (!im->pictrix)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (im->apparatus[k].ansa != ZEPHYRUM)
        {
            pictrix_apparatum_solvere(im->pictrix, im->apparatus[k]);
        }
    }
    si (im->alba.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(im->pictrix, im->alba);
    }
    memset(im, ZEPHYRUM, magnitudo(*im));
}

b32
imagines_schirmi_restituere (
    ImaginesSchirmi* im)
{
    /* ansae veteres irritae: oblitae, non solutae */
    redde im->pictrix && imagines_schirmi_initiare(im, im->pictrix);
}

PictrixTextura
imagines_schirmi_imaginem (
        ImaginesSchirmi* im,
     constans character* titulus,
                    i32  latitudo,
                    i32  altitudo,
           constans i32* pixela)
{
    redde pictrix_texturam_creare(im->pictrix, titulus, latitudo,
        altitudo, PICTRIX_TEXTURA_RGBA8, VERUM, pixela);
}

b32
imagines_schirmi_incipere (
    ImaginesSchirmi* im,
                i32  latitudo,
                i32  altitudo)
{
    PictrixTextura fenestra;

    fenestra.ansa  = ZEPHYRUM;
    im->latitudo   = (f32)latitudo;
    im->altitudo   = (f32)altitudo;
    redde pictrix_metam_ponere(im->pictrix, fenestra, fenestra, NIHIL,
        FALSUM);
}

interior vacuum
_pingere (
                ImaginesSchirmi* im,
                 PictrixTextura  textura,
    UmbratorImagoschirmiPropria* propria,
                   constans f32* color,
                            b32  addita)
{
    PictrixPictio p;
              i32 k;

    memset(&p, ZEPHYRUM, magnitudo(p));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        propria->color[k] = color ? color[k] : 1.0f;
    }
    /* addita: alpha color totum minuit */
    per (k = ZEPHYRUM; addita && k < III; k++)
    {
        propria->color[k] *= propria->color[III];
    }
    p.apparatus  = im->apparatus[addita ? I : ZEPHYRUM];
    p.numerus    = VI;
    p.texturae[ZEPHYRUM]  = textura.ansa != ZEPHYRUM ? textura
        : im->alba;
    p.captores[ZEPHYRUM]  = PICTRIX_CAPTOR_LINEARIS;
    p.propria             = propria;
    p.propria_mensura     = (i32)magnitudo(*propria);
    (vacuum)pictrix_pingere(im->pictrix, &p, I);
}

vacuum
imagines_schirmi_rectangulum (
    ImaginesSchirmi* im,
     PictrixTextura  textura,
                f32  x,
                f32  y,
                f32  latitudo,
                f32  altitudo,
       constans f32* color,
                b32  addita)
{
    UmbratorImagoschirmiPropria p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.angulus[ZEPHYRUM]  = x * 2.0f / im->latitudo - 1.0f;
    p.angulus[I]         = 1.0f - y * 2.0f / im->altitudo;
    p.angulus[II]        = 0.5f;
    p.angulus[III]       = 1.0f;
    p.dexter[ZEPHYRUM]   = latitudo * 2.0f / im->latitudo;
    p.deorsum[I]         = -altitudo * 2.0f / im->altitudo;
    _pingere(im, textura, &p, color, addita);
}

vacuum
imagines_schirmi_in_mundo (
          ImaginesSchirmi* im,
           PictrixTextura  textura,
    constans StatuaOculus* oculus,
       StereometriaVector  angulus,
       StereometriaVector  dexter,
       StereometriaVector  deorsum,
             constans f32* color,
                      b32  addita)
{
    UmbratorImagoschirmiPropria p;
             StereometriaMatrix m   = statua_oculi_matrix(oculus);
             StereometriaVector v;
                            f32 fy  = (f32)(1.0
                                / tan((f64)oculus->campus * PI_DIMIDIUM_GRADUS));
                            f32 fx  = fy * im->altitudo / im->latitudo;

    /* spatium machinae in loco lineare est: tres vectores sufficiunt.
     * z = w / 2: semper intra planum propinquum et longinquum */
    v                    = stereometria_punctum_transformare(m, angulus,
        NIHIL);
    p.angulus[ZEPHYRUM]  = v.x * fx;
    p.angulus[I]         = v.y * fy;
    p.angulus[II]        = v.z * -0.5f;
    p.angulus[III]       = -v.z;
    v                    = stereometria_directionem_transformare(m,
        dexter);
    p.dexter[ZEPHYRUM]  = v.x * fx;
    p.dexter[I]         = v.y * fy;
    p.dexter[II]        = v.z * -0.5f;
    p.dexter[III]       = -v.z;
    v                    = stereometria_directionem_transformare(m,
        deorsum);
    p.deorsum[ZEPHYRUM]  = v.x * fx;
    p.deorsum[I]         = v.y * fy;
    p.deorsum[II]        = v.z * -0.5f;
    p.deorsum[III]       = -v.z;
    _pingere(im, textura, &p, color, addita);
}
