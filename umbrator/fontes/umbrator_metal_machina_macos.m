/* umbrator_metal_machina_macos.m - umbrator_metal_machina.h per
 * Metal.framework: compilator temporis cursus (newLibraryWithSource)
 * et apparatus picturae. Sine ARC (ut fenestra, moderamen): quod
 * 'new', 'alloc' aut 'Create' dedit hic dimittitur. */

/* capita systematis ANTE latina.h: macra eius ('character', numeri
 * Romani) capita Apple alioquin corrumpunt */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <string.h>

#include "umbrator_metal_machina.h"

#define SEDES_VERTICUM IV   /* trunci sedes 0..III tenent */

interior vacuum
_nuntium_ponere (
             character* nuntius,
                   i32  mensura,
    constans character* praefixum,
    constans character* textus)
{
    size_t p;

    si (nuntius == NIHIL || mensura == ZEPHYRUM)
    {
        redde;
    }
    strncpy(nuntius, praefixum, (size_t)mensura - I);
    nuntius[mensura - I] = '\0';
    p = strlen(nuntius);
    strncpy(nuntius + p, textus != NIHIL ? textus : "",
        (size_t)mensura - I - p);
    nuntius[mensura - I] = '\0';
}

b32
umbrator_metal_machina_adest (vacuum)
{
    id<MTLDevice> machina = MTLCreateSystemDefaultDevice();
              b32 adest   = machina != nil;

    [machina release];
    redde adest;
}

/* forma et mensura attributi verticis ex typo functionis */
interior MTLVertexFormat
_forma_attributi (
    MTLDataType  typus,
     NSUInteger* octeti)
{
    commutatio (typus)
    {
        casus MTLDataTypeFloat2:
            *octeti = VIII;
            redde MTLVertexFormatFloat2;
        casus MTLDataTypeFloat3:
            *octeti = XII;
            redde MTLVertexFormatFloat3;
        casus MTLDataTypeFloat4:
            *octeti = XVI;
            redde MTLVertexFormatFloat4;
        casus MTLDataTypeInt:
            *octeti = IV;
            redde MTLVertexFormatInt;
        casus MTLDataTypeInt2:
            *octeti = VIII;
            redde MTLVertexFormatInt2;
        casus MTLDataTypeInt3:
            *octeti = XII;
            redde MTLVertexFormatInt3;
        casus MTLDataTypeInt4:
            *octeti = XVI;
            redde MTLVertexFormatInt4;
        ordinarius:
            *octeti = IV;
            redde MTLVertexFormatFloat;
    }
}

/* par introituum in apparatum picturae; VERUM = ligatur */
interior b32
_ligare (
          id<MTLDevice>  machina,
         id<MTLLibrary>  bibliotheca,
     constans character* vertex,
     constans character* pixelum,
              character* nuntius,
                    i32  nuntii_mensura)
{
                    id<MTLFunction>  fv;
                    id<MTLFunction>  fp;
        MTLRenderPipelineDescriptor* descriptio;
                MTLVertexDescriptor* vertices;
                            NSArray* attributa;
         id<MTLRenderPipelineState>  apparatus;
                            NSError* error    = nil;
                         NSUInteger  gressus  = ZEPHYRUM;
                         NSUInteger  k;
                                b32  bene;

    fv = [bibliotheca newFunctionWithName:
        [NSString stringWithUTF8String:vertex]];
    fp = [bibliotheca newFunctionWithName:
        [NSString stringWithUTF8String:pixelum]];
    si (fv == nil || fp == nil)
    {
        _nuntium_ponere(nuntius, nuntii_mensura, "introitus deest: ",
            fv == nil ? vertex : pixelum);
        [fv release];
        [fp release];
        redde FALSUM;
    }
    si ([fv functionType] != MTLFunctionTypeVertex
        || [fp functionType] != MTLFunctionTypeFragment)
    {
        _nuntium_ponere(nuntius, nuntii_mensura,
            "introitus gradus falsi: ",
            [fv functionType] != MTLFunctionTypeVertex ? vertex
                : pixelum);
        [fv release];
        [fp release];
        redde FALSUM;
    }
    descriptio  = [[MTLRenderPipelineDescriptor alloc] init];
    vertices    = [MTLVertexDescriptor vertexDescriptor];
    attributa   = [fv vertexAttributes];
    per (k = ZEPHYRUM; k < [attributa count]; k++)
    {
        MTLVertexAttribute* a      = [attributa objectAtIndex:k];
                NSUInteger  octeti = ZEPHYRUM;
                NSUInteger  index  = [a attributeIndex];

        [[[vertices attributes] objectAtIndexedSubscript:index]
            setFormat:_forma_attributi([a attributeType], &octeti)];
        [[[vertices attributes] objectAtIndexedSubscript:index]
            setOffset:gressus];
        [[[vertices attributes] objectAtIndexedSubscript:index]
            setBufferIndex:SEDES_VERTICUM];
        gressus += octeti;
    }
    si ([attributa count] > ZEPHYRUM)
    {
        [[[vertices layouts] objectAtIndexedSubscript:SEDES_VERTICUM]
            setStride:gressus];
        [descriptio setVertexDescriptor:vertices];
    }
    [descriptio setVertexFunction:fv];
    [descriptio setFragmentFunction:fp];
    [[[descriptio colorAttachments] objectAtIndexedSubscript:ZEPHYRUM]
        setPixelFormat:MTLPixelFormatRGBA16Float];
    [descriptio
        setDepthAttachmentPixelFormat:MTLPixelFormatDepth32Float];
    apparatus = [machina newRenderPipelineStateWithDescriptor:descriptio
        error:&error];
    bene = apparatus != nil;
    si (!bene)
    {
        _nuntium_ponere(nuntius, nuntii_mensura, "apparatus: ",
            error != nil ? [[error localizedDescription] UTF8String]
                : "ligari non potest");
    }
    [apparatus release];
    [descriptio release];
    [fv release];
    [fp release];
    redde bene;
}

b32
umbrator_metal_machina_probare (
    constans character* textus,
    constans character* vertex,
    constans character* pixelum,
             character* nuntius,
                   i32  nuntii_mensura)
{
    b32 bene = FALSUM;

    si (nuntius != NIHIL && nuntii_mensura > ZEPHYRUM)
    {
        nuntius[0] = '\0';
    }
    si (textus == NIHIL || (vertex == NIHIL) != (pixelum == NIHIL))
    {
        _nuntium_ponere(nuntius, nuntii_mensura, "argumenta prava", "");
        redde FALSUM;
    }
    @autoreleasepool {
             id<MTLDevice>  machina = MTLCreateSystemDefaultDevice();
                  NSString* fons    = [NSString
                      stringWithUTF8String:textus];
         MTLCompileOptions* optiones;
            id<MTLLibrary>  bibliotheca;
                   NSError* error   = nil;

        si (machina == nil || fons == nil)
        {
            _nuntium_ponere(nuntius, nuntii_mensura, machina == nil
                ? "machina Metal non adest" : "textus UTF-8 non est",
                "");
        }
        alioquin
        {
            optiones     = [[MTLCompileOptions alloc] init];
            bibliotheca  = [machina newLibraryWithSource:fons
                options:optiones error:&error];
            si (bibliotheca == nil || error != nil)
            {
                /* error cum bibliotheca: monita, hic ut errores */
                _nuntium_ponere(nuntius, nuntii_mensura,
                    bibliotheca == nil ? "" : "monita: ",
                    error != nil
                        ? [[error localizedDescription] UTF8String]
                        : "compilari non potest");
            }
            alioquin si (vertex == NIHIL)
            {
                bene = VERUM;
            }
            alioquin
            {
                bene = _ligare(machina, bibliotheca, vertex, pixelum,
                    nuntius, nuntii_mensura);
            }
            [bibliotheca release];
            [optiones release];
        }
        [machina release];
    }
    redde bene;
}
