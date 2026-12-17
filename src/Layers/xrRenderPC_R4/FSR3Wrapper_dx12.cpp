#include "stdafx.h"

#include "FSR3Wrapper.h"
#include "r4_fsr3.h"

// Screen Space Shaders 24's FSR 3 wrapper (FSR3Wrapper.cpp, D3D11 only) for the DX12 renderer: the same calls in the
// same place (phase_ssfx_fsr, set up by ssfx_upscaler and ssfx_upscaler_resolution), with the same inputs and
// settings: upscaling only, its Halton jitter, motion vectors scaled by the render size, no
// reactive mask, no reset, no sharpening (SSS 24's own pass after it sharpens). AMD's D3D11 FidelityFX library it
// links isn't usable on D3D12, so it runs the FidelityFX FSR 3.1 core the DX12 renderer builds (r4_fsr3.cpp).
// Keep it in step with FSR3Wrapper.cpp.

FSR3Wrapper g_FSR3Wrapper;

void FSR3Wrapper::InitFSR3()
{
    if (m_bFsrInit)
        return;

    m_fsr = xr_new<CFSR3>();
    if (!m_fsr->Init())
    {
        Msg("! FSR : Failed to initialize the FSR3 interface!");
        xr_delete(m_fsr);
        return;
    }

    // SSS 24's wrapper asks for FSR's auto exposure. On this FSR 3.1 core it gives a black picture (its exposure
    // pass isn't among the shaders built for it): FSR's default exposure, as our own upscaler uses
    m_fsr->SetContextFlags(0);
    m_fsr->SetSdkDefaults(true);

    if (!m_fsr->CreateFeature(Device.Real_Width, Device.Real_Height, Device.Target_Width, Device.Target_Height, 0))
    {
        Msg("! FSR : Failed to initialize the FSR3 context!");
        m_fsr->Shutdown();
        xr_delete(m_fsr);
        return;
    }

    m_bFsrInit = true;

    FSR3publicid = Random.randI(99999);

    Msg("- FSR : Initialized successfully [ %i ].", FSR3publicid);
}

void FSR3Wrapper::DispatchUpscale()
{
    if (!m_bFsrInit)
    {
        Msg("! FSR : Cannot be loaded due an incorrect initialization. [ %i ]", FSR3publicid);
        return;
    }

    UpscalerEvalParams p = {};
    p.color = RImplementation.Target->rt_Generic_0->pSurface;
    p.depth = RImplementation.Target->rt_tempzb->pSurface;
    p.motion = RImplementation.Target->rt_ssfx_motion_vectors->pSurface;
    p.reactive = nullptr;
    p.output = RImplementation.Target->rt_sceneAA->pSurface;

    p.jitter_x = Device.HaltonJittering[Device.dwFrame % 72].x;
    p.jitter_y = Device.HaltonJittering[Device.dwFrame % 72].y;

    p.mv_scale_x = -(float)Device.Real_Width;
    p.mv_scale_y = -(float)Device.Real_Height;

    p.reset = false;

    p.sharpness = 0.0f;

    p.frame_time_ms = float(Device.dwTimeDelta);
    p.render_w = Device.Real_Width;
    p.render_h = Device.Real_Height;
    p.output_w = Device.Target_Width;
    p.output_h = Device.Target_Height;

    p.camera_far = g_pGamePersistent->Environment().CurrentEnv->far_plane;
    p.camera_near = VIEWPORT_NEAR;
    p.camera_fov_y = deg2rad(Device.fFOV);

    // The FidelityFX backend binds its state on the context directly: the render cache forgets what it set. That
    // clears the viewport too, which SSS 24's sharpening pass after it needs as it was (without it, a black picture)
    RCache.OnFrameEnd();
    const bool ok = m_fsr->Evaluate(p);
    RCache.OnFrameEnd();
    RImplementation.Target->set_viewport_size(HW.pContext, float(Device.dwWidth), float(Device.dwHeight));

    if (!ok)
        Msg("! FSR : Failed to dispatch the FSR3 upscale! [ %i ]", FSR3publicid);
}

void FSR3Wrapper::Destroy()
{
    if (m_bFsrInit)
    {
        m_fsr->Shutdown();
        xr_delete(m_fsr);
        m_bFsrInit = false;
    }
}

FSR3Wrapper::~FSR3Wrapper()
{
    Destroy();
}
