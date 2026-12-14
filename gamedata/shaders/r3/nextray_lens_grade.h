// neXt-Ray: the colour pass of combine_2_naa.ps (colour grading, LUT), for the 3DSS lenses drawn after the upscaler
// (r4_upscaler_lens_grade). With the game's own files, as combine_2_naa.ps includes them
#ifndef NEXTRAY_LENS_GRADE_H
#define NEXTRAY_LENS_GRADE_H

#include "common.h"
#include "anomaly_shaders.h"
#include "check_screenspace.h"
#include "img_corrections.h"
#include "tonemapping.h"
#ifdef SSFX_LUT_INUSE
	#include "screenspace_lut.h"
#endif

struct v2p_lens
{
	float2 tc0 : TEXCOORD0;
	float4 hpos : SV_Position;
};

float3 nextray_grade(float3 img)
{
#ifndef SSFX_ENHANCED_SHADERS
	if (tnmp_onoff == 1.0)
		img = Uncharted2ToneMapping(img);
#endif
	img = img_corrections(img);
#ifdef SSFX_LUT_INUSE
	img = ssfx_lut_pp(img);
#endif
	return img;
}

#endif
