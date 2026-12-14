#pragma once

class CBlender_bloom_build : public IBlender
{
public:
	virtual LPCSTR getComment() { return "INTERNAL: combine to bloom target"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_bloom_build();
	virtual ~CBlender_bloom_build();
};

class CBlender_bloom_build_msaa : public IBlender
{
public:
	virtual LPCSTR getComment() { return "INTERNAL: combine to bloom target msaa"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_bloom_build_msaa();
	virtual ~CBlender_bloom_build_msaa();
};

class CBlender_postprocess_msaa : public IBlender
{
public:
	virtual LPCSTR getComment() { return "INTERNAL: combine to bloom target msaa"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_postprocess_msaa();
	virtual ~CBlender_postprocess_msaa();
};

// Final post-process pass reading the upscaler output (output resolution) instead of the scene target
class CBlender_postprocess_upscaled : public IBlender
{
public:
	virtual LPCSTR getComment() { return "INTERNAL: postprocess from upscaler output"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_postprocess_upscaled();
	virtual ~CBlender_postprocess_upscaled();
};

// The colour pass undone (element 0, with the table of element 2) and done (1) around the 3DSS lenses drawn after the upscaler
class CBlender_lens_grade : public IBlender
{
public:
	virtual LPCSTR getComment() { return "INTERNAL: 3DSS lenses, colour pass"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_lens_grade();
	virtual ~CBlender_lens_grade();
};

class CBlender_ssfx_bloom_build : public IBlender
{
public:
	virtual LPCSTR getComment() { return "SSFX Bloom"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_ssfx_bloom_build();
	virtual ~CBlender_ssfx_bloom_build();
};

class CBlender_ssfx_bloom_lens : public IBlender
{
public:
	virtual LPCSTR getComment() { return "SSFX Bloom Lens"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_ssfx_bloom_lens();
	virtual ~CBlender_ssfx_bloom_lens();
};

class CBlender_ssfx_bloom_downsample : public IBlender
{
public:
	virtual LPCSTR getComment() { return "SSFX Bloom Downsample"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_ssfx_bloom_downsample();
	virtual ~CBlender_ssfx_bloom_downsample();
};

class CBlender_ssfx_bloom_upsample : public IBlender
{
public:
	virtual LPCSTR getComment() { return "SSFX Bloom Upsample"; }
	virtual BOOL canBeDetailed() { return FALSE; }
	virtual BOOL canBeLMAPped() { return FALSE; }

	virtual void Compile(CBlender_Compile& C);

	CBlender_ssfx_bloom_upsample();
	virtual ~CBlender_ssfx_bloom_upsample();
};
