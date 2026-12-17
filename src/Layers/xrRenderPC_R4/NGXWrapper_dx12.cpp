#include "stdafx.h"

#include "NGXWrapper.h"

// Screen Space Shaders 24's Streamline wrapper (NGXWrapper.cpp, D3D11 only) for the DX12 renderer: the same calls in
// the same place (phase_ssfx_dlss, set up by ssfx_upscaler, ssfx_upscaler_resolution and ssfx_dlss_preset), the same
// DLSS options, constants and inputs. Differences, all from D3D12: Streamline runs in its manual hooking mode on the
// renderer's own D3D12 device (it doesn't create it through Streamline's interposer); the resources and the command
// list are the native D3D12 ones, recorded in order with the frame (ExecuteNative), with their states given; the
// renderer sets its own command list state again afterwards (Streamline's state tracking off). Reflex as on DX11: its
// sleep at the frame start and the latency markers; the present markers are set where the recording side presents
// (dxRenderDeviceRender.cpp), as Streamline's swap chain hooks would. Keep it in step with NGXWrapper.cpp.

SLWrapper g_SLWrapper;

#define SL_APP_ID 231313132
#define SL_Features {  sl::kFeatureReflex, sl::kFeaturePCL, sl::kFeatureDLSS }
#define SL_RenderAPI sl::RenderAPI::eD3D12;
#define SL_Console false;

static sl::ViewportHandle m_viewport{ 0 };

void SLWrapper::SL_Init()
{
    sl::Preferences pref{};
    pref.showConsole = SL_Console;
    pref.logLevel = sl::LogLevel::eOff;
    pref.applicationId = SL_APP_ID;
    pref.renderAPI = SL_RenderAPI;

    sl::Feature myFeatures[] = SL_Features;
    pref.featuresToLoad = myFeatures;
    pref.numFeaturesToLoad = _countof(myFeatures);
    pref.flags = sl::PreferenceFlags::eUseFrameBasedResourceTagging | sl::PreferenceFlags::eUseManualHooking |
        sl::PreferenceFlags::eDisableCLStateTracking;

    if (SL_SUCCEEDED(res, slInit(pref)))
    {
        Msg("- NV Streamline : SDK %s Initialized", sl::Version(SL_VERSION_MAJOR, SL_VERSION_MINOR, SL_VERSION_PATCH).toStr());
    }
    else
        Msg("! NV Streamline : Initialization failed [ %s ]", sl::getResultAsStr(res));

    if (SL_FAILED(res, slSetD3DDevice(HW.pDevice->Native())))
        Msg("! NV Streamline : Failed to set D3DDevice [ %s ]", sl::getResultAsStr(res));
    else
        m_SLInit = true;
}

void SLWrapper::SL_Reflex_Init()
{
    DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(HW.m_pAdapter->GetDesc(&desc)))
    {
        sl::AdapterInfo adapterInfo{};
        adapterInfo.deviceLUID = (uint8_t*)&desc.AdapterLuid;
        adapterInfo.deviceLUIDSizeInBytes = sizeof(LUID);
        if (SL_FAILED(res, slIsFeatureSupported(sl::kFeatureReflex, adapterInfo)))
        {
            Msg("! NV Streamline : Reflex is not supported [ %s ]", sl::getResultAsStr(res));
        }
        else
        {
            sl::ReflexState state{};
            if (SL_FAILED(res, slReflexGetState(state)))
            {
                Msg("! NV Streamline : Reflex can't get the current state [ %s ]", sl::getResultAsStr(res));
            }

            if (state.lowLatencyAvailable)
            {
                m_bReflexInit = true;
                Msg("- NV Streamline : Reflex low Latency available.");

                sl::ReflexOptions reflexOptions = {};

                switch (ps_ssfx_reflex)
                {
                case 0:
                    reflexOptions.mode = sl::eOff;
                    break;
                case 1:
                    reflexOptions.mode = sl::eLowLatency;
                    break;
                case 2:
                    reflexOptions.mode = sl::eLowLatencyWithBoost;
                    break;
                }

                reflexOptions.frameLimitUs = 0; // This is in microseconds. (1000.0f / 60.0f) - 0 disable
                reflexOptions.useMarkersToOptimize = true;
                if (SL_FAILED(res, slReflexSetOptions(reflexOptions)))
                {
                    Msg("- NV Streamline : Failed to set Reflex option [ %s ]", sl::getResultAsStr(res));
                }
            }
            else
                m_bReflexInit = false;
        }
    }
}


void SLWrapper::SL_DLSS_Init()
{
    if (m_bDlssInit)
        return;
    

    DXGI_ADAPTER_DESC desc{};
    if (SUCCEEDED(HW.m_pAdapter->GetDesc(&desc)))
    {
        sl::AdapterInfo adapterInfo{};
        adapterInfo.deviceLUID = (uint8_t*)&desc.AdapterLuid;
        adapterInfo.deviceLUIDSizeInBytes = sizeof(LUID);
        if (SL_FAILED(res, slIsFeatureSupported(sl::kFeatureDLSS, adapterInfo)))
        {
            Msg("! NV Streamline : DLSS is not supported [ %s ]", sl::getResultAsStr(res));
            return;
        }
        else
        {
            if (SL_FAILED(res, Update_DLSSOptions()))
            {
                Msg("! NV Streamline : Failed to set DLSS options [ %s ]", sl::getResultAsStr(res));
            }
            else
            {
                Msg("- NV Streamline : DLSS is available.");
            }
        }
    }
        
    m_bDlssInit = true;
}

sl::Result SLWrapper::Update_DLSSOptions()
{
    sl::DLSSOptions dlssOptions = {};

    // Set preferred Render Presets per Perf Quality Mode. These are typically set one time
    // and established while evaluating DLSS SR Image Quality for your Application.
    // It will be set to DSSPreset::eDefault if unspecified.
    // Please Refer to section 3.12 of the DLSS Programming Guide for details.
    dlssOptions.dlaaPreset = (sl::DLSSPreset)ps_r_dlsspreset_token;
    dlssOptions.ultraQualityPreset = (sl::DLSSPreset)ps_r_dlsspreset_token;
    dlssOptions.qualityPreset = (sl::DLSSPreset)ps_r_dlsspreset_token;
    dlssOptions.balancedPreset = (sl::DLSSPreset)ps_r_dlsspreset_token;
    dlssOptions.performancePreset = (sl::DLSSPreset)ps_r_dlsspreset_token;
    dlssOptions.ultraPerformancePreset = (sl::DLSSPreset)ps_r_dlsspreset_token;

    sl::DLSSMode Mode;

    extern u32 ps_r_upscaler_qual_token;

    switch (ps_r_upscaler_qual_token)
    {
    /*case 1:
        Mode = sl::DLSSMode::eUltraQuality;
        break;*/
    case 2:
        Mode = sl::DLSSMode::eMaxQuality;
        break;
    case 3:
        Mode = sl::DLSSMode::eBalanced;
        break;
    case 4:
        Mode = sl::DLSSMode::eMaxPerformance;
        break;
    case 5:
        Mode = sl::DLSSMode::eUltraPerformance;
        break;
    default:
        Mode = sl::DLSSMode::eDLAA;
    }
    
    dlssOptions.mode = Mode;
    dlssOptions.outputWidth = Device.Target_Width;
    dlssOptions.outputHeight = Device.Target_Height;
    dlssOptions.sharpness = 0; // SR_DEPRECATED_SHARPENING
    dlssOptions.colorBuffersHDR = RImplementation.o.dx11_hdr10 ? sl::Boolean::eTrue : sl::Boolean::eFalse;
    dlssOptions.useAutoExposure = sl::Boolean::eTrue;
    dlssOptions.alphaUpscalingEnabled = sl::Boolean::eFalse; // experimental alpha upscaling, enable to upscale alpha channel of color texture
    
    return slDLSSSetOptions(m_viewport, dlssOptions);
}

void SLWrapper::SL_DLSS_Evaluate()
{
    if(!m_bDlssInit)
    {
        Msg("! NV Streamline : SL_DLSS_Evaluate() failed due an incorrect initialization.");
        return;
    }

    if (!Device.PCL_currentFrame)
    {
        Msg("! NV Streamline : Failed the DLSS evaluation [ no frame token ]");
        return;
    }

    sl::Constants consts = {};

    consts.mvecScale = { -1, -1 }; // Values in eMotionVectors are in pixel space
    consts.jitterOffset = { Device.HaltonJittering[Device.dwFrame % 72].x, -Device.HaltonJittering[Device.dwFrame % 72].y };

    consts.cameraNear = VIEWPORT_NEAR;
    consts.cameraFar = g_pGamePersistent->Environment().CurrentEnv->far_plane;
    consts.cameraFOV = deg2rad(Device.fFOV);
    
    // consts.cameraViewToClip
    // consts.clipToCameraView
    // consts.clipToPrevClip
    // consts.prevClipToClip
    //consts.cameraPinholeOffset = { 0.f, 0.f };
    //consts.cameraPos = { Device.vCameraPosition.x, Device.vCameraPosition.y, Device.vCameraPosition.z };
    //consts.cameraUp = { Device.vCameraTop.x, Device.vCameraTop.y, Device.vCameraTop.z };
    //consts.cameraRight = { Device.vCameraRight.x, Device.vCameraRight.y, Device.vCameraRight.z };
    //consts.cameraFwd = { Device.vCameraDirection.x, Device.vCameraDirection.y, Device.vCameraDirection.z };
    consts.cameraMotionIncluded = sl::Boolean::eTrue;
    
    consts.cameraAspectRatio = float(Device.Real_Width) / float(Device.Real_Height);
    consts.motionVectorsInvalidValue = FLT_MIN;
    consts.depthInverted = sl::Boolean::eFalse;
    consts.motionVectors3D = sl::Boolean::eFalse;
    consts.reset = sl::Boolean::eFalse;
    //consts.motionVectorsJittered = sl::Boolean::eTrue;
    //consts.motionVectorsDilated = sl::Boolean::eTrue;
    
    consts.minRelativeLinearDepthObjectSeparation = 40;

    if (SL_FAILED(result, slSetConstants(consts, *Device.PCL_currentFrame, m_viewport)))
    {
        // Handle error, check logs
    }

    CRenderTarget* pTarget = RImplementation.Target;
    dx12::Resource* colorIn = pTarget->rt_Generic_0->pSurface;
    dx12::Resource* colorOut = pTarget->rt_sceneAA->pSurface;
    dx12::Resource* depth = pTarget->rt_tempzb->pSurface;
    dx12::Resource* mvec = pTarget->rt_ssfx_motion_vectors->pSurface;

    const sl::Extent renderExtent{ 0, 0, Device.Real_Width, Device.Real_Height };
    const sl::Extent fullExtent{ 0, 0, Device.Target_Width, Device.Target_Height };
    const sl::FrameToken* frame = Device.PCL_currentFrame;

    // Recorded in order with the frame's commands (on the context's recording thread when threaded)
    HW.pContext->ExecuteNative([=](dx12::Context::NativeRecorder& r) {
        const D3D12_RESOURCE_STATES read = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
        const D3D12_RESOURCE_STATES read_depth = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        r.Transition(colorIn, read);
        r.Transition(depth, read_depth);
        r.Transition(mvec, read);
        r.Transition(colorOut, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        ID3D12GraphicsCommandList* list = r.List();

        sl::Resource rColorIn = { sl::ResourceType::eTex2d, colorIn->Native(), uint32_t(read) };
        sl::Resource rColorOut = { sl::ResourceType::eTex2d, colorOut->Native(), uint32_t(D3D12_RESOURCE_STATE_UNORDERED_ACCESS) };
        sl::Resource rDepth = { sl::ResourceType::eTex2d, depth->Native(), uint32_t(read_depth) };
        sl::Resource rMvec = { sl::ResourceType::eTex2d, mvec->Native(), uint32_t(read) };

        sl::ResourceTag colorInTag = { &rColorIn, sl::kBufferTypeScalingInputColor, sl::ResourceLifecycle::eOnlyValidNow, &renderExtent };
        sl::ResourceTag colorOutTag = { &rColorOut, sl::kBufferTypeScalingOutputColor, sl::ResourceLifecycle::eValidUntilPresent, &fullExtent };
        sl::ResourceTag depthTag = { &rDepth, sl::kBufferTypeDepth, sl::ResourceLifecycle::eOnlyValidNow, &renderExtent };
        sl::ResourceTag mvecTag = { &rMvec, sl::kBufferTypeMotionVectors, sl::ResourceLifecycle::eOnlyValidNow, &renderExtent };

        // Tag
        sl::ResourceTag inputs[] = { colorInTag, colorOutTag, depthTag, mvecTag };
        slSetTagForFrame(*frame, m_viewport, inputs, _countof(inputs), list);

        // Inform SL that DLSS should be injected at this point for the specific viewport
        const sl::BaseStructure* dlssinputs[] = { &m_viewport };
        if (SL_FAILED(result, slEvaluateFeature(sl::kFeatureDLSS, *frame, dlssinputs, _countof(dlssinputs), list)))
            Msg("! NV Streamline : Failed the DLSS evaluation [ %s ]", sl::getResultAsStr(result));
    });
}

void SLWrapper::SL_Shutdown()
{
    if (!m_SLInit)
        return;
 

    if (SL_FAILED(result, slShutdown()))
    {
        Msg("! NV Streamline : Failed to shutdown [ %s ]", sl::getResultAsStr(result));
    }
    else
    {
        Msg("- NV Streamline : Successful shutdown");
    }

    m_SLInit = false;
}

SLWrapper::~SLWrapper()
{
    SL_Shutdown();
}
