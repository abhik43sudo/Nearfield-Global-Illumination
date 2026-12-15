#ifndef ANTTWEAKBAR_H
#define ANTTWEAKBAR_H

bool antTweakBarInitialized;
bool showProfilingInfo;
bool showGbuffer;
bool showSpotMap;
bool showAABB;
bool showSceneAABB;
bool showLineCount;
 
typedef enum { ORIGINAL, TEXARRAY, COMPUTE } Modes;
Modes mode;

void ShowGBufferQuad(bool show)
{
    if (showProfilingInfo)
    showProfilingInfo = !show;
    
    if (showLineCount)
    showLineCount = !show;

    showGbuffer = show;
}
bool IsGBufferQuadShown()
{
    return showGbuffer;
}

void ShowProfilingInfo(bool show)
{
    if (showGbuffer)
    showGbuffer = !show;
    if (showSpotMap)
    showSpotMap = !show;
    if (showAABB)
    showAABB = !show;
    if (showSceneAABB)
    showSceneAABB = !show;
    if (showLineCount)
    showLineCount = !show;

    showProfilingInfo = show;
}

bool IsProfilingInfoShown()
{
    return showProfilingInfo;
}

void ShowSpotMapQuad(bool show)
{
    if (showProfilingInfo)
    showProfilingInfo = !show;

    if (showLineCount)
    showLineCount = !show;

    showSpotMap = show;
}

bool IsSpotmapQuadShown()
{
    return showSpotMap;
}

void ShowAABB(bool show)
{
    if (showProfilingInfo)
    showProfilingInfo = !show;

    if (showSceneAABB)
    showSceneAABB = !show;

    if (showLineCount)
    showLineCount = !show;

    showAABB = show;
}

bool IsAABBShown()
{
    return showAABB;
}


void ShowSceneAABB(bool show)
{
    if (showProfilingInfo)
    showProfilingInfo = !show;

    if (showAABB)
    showAABB = !show;

    if (showLineCount)
    showLineCount = !show;

    showSceneAABB = show;
}

bool IsSceneAABBShown()
{
    return showSceneAABB;
}

void ShowLineCountInfo(bool show)
{
    if (showGbuffer)
    showGbuffer = !show;
    if (showSpotMap)
    showSpotMap = !show;
    if (showAABB)
    showAABB = !show;
    if (showSceneAABB)
    showSceneAABB = !show;
    if (showProfilingInfo)
    showProfilingInfo = !show;

    showLineCount = show;
}
bool IsLineCountInfoShown()
{
    return showLineCount;
}

static void TW_CALL ShowSceneAxisAlignedBB(const void *value, void *clientData)
{
    ShowSceneAABB(*((const bool*)value));
}

static void TW_CALL IsSceneAxisAlignedBBShown(void *value, void *clientData)
{
    *((bool*)value) = IsSceneAABBShown();
}

static void TW_CALL ShowAxisAlignedBB(const void *value, void *clientData)
{
    ShowAABB(*((const bool*)value));
}

static void TW_CALL IsAxisAlignedBBShown(void *value, void *clientData)
{
    *((bool*)value) = IsAABBShown();
}

static void TW_CALL ShowSpotMap(const void *value, void *clientData)
{
    ShowSpotMapQuad(*((const bool*)value));
}

static void TW_CALL IsSpotMapShown(void *value, void *clientData)
{
    *((bool*)value) = IsSpotmapQuadShown();
}

static void TW_CALL ShowGBuffer(const void *value, void *clientData)
{
    ShowGBufferQuad(*((const bool*)value));
}

static void TW_CALL IsGBufferShown(void *value, void *clientData)
{
    *((bool*)value) = IsGBufferQuadShown();
}

static void TW_CALL ShowProfiling(const void *value, void *clientData)
{
    ShowProfilingInfo(*((const bool*)value));
}

static void TW_CALL IsProfilingShown(void *value, void *clientData)
{
    *((bool*)value) = IsProfilingInfoShown();
}

static void TW_CALL ShowLineCount(const void *value, void *clientData)
{
    ShowLineCountInfo(*((const bool*)value));
}

static void TW_CALL IsLineCountShown(void *value, void *clientData)
{
    *((bool*)value) = IsLineCountInfoShown();
}

int PrepareAntTweakBar(void)
{
    // code
    
    if(!TwInit(TW_OPENGL, NULL))
    {
        fprintf(gpFile, "Colud Not Load Ant TWeak Bar.Exiting Now...\n");
        antTweakBarInitialized = false;
        return -1;
    }


    TwBar *bar = TwNewBar("Settings");
    if (!bar)
    {   
        fprintf(gpFile, "Colud Not Create TwBar.Exiting Now...\n");
        antTweakBarInitialized = false;
        return -1;
    }

    TwWindowSize(WindowWidth, WindowHeight);
    
    antTweakBarInitialized  = true;
    
    showProfilingInfo       = false;
    showGbuffer             = false;
    showSpotMap             = false;
    showAABB                = false;





	TwDefine(" GLOBAL fontSize=3 iconAlign=horizontal ");
    const int barSize[2] = { 280, 280 };
    TwSetParam(bar, NULL, "size", TW_PARAM_INT32, 2, barSize);
    const int barPosition[2] = {60, WindowHeight-950};
    TwSetParam(bar, nullptr, "position", TW_PARAM_INT32, 2, barPosition);
    const int valueWidth = 150;
    TwSetParam(bar, nullptr, "valueswidth", TW_PARAM_INT32, 1, &valueWidth);

    TwAddVarCB(bar, "Profiling", TW_TYPE_BOOLCPP, ShowProfiling, IsProfilingShown, NULL, NULL);
    TwAddSeparator(bar, "spe0", NULL);

    TwAddVarCB(bar, "GBuffer", TW_TYPE_BOOLCPP, ShowGBuffer, IsGBufferShown, NULL, NULL);
    TwAddSeparator(bar, "spe1", NULL);

    TwAddVarCB(bar, "Spot Map", TW_TYPE_BOOLCPP, ShowSpotMap, IsSpotMapShown, NULL, NULL);
    TwAddSeparator(bar, "spe2", NULL);

    TwAddVarCB(bar, "AABB", TW_TYPE_BOOLCPP, ShowAxisAlignedBB, IsAxisAlignedBBShown, NULL, NULL);
    TwAddSeparator(bar, "spe3", NULL);

    TwAddVarCB(bar, "Scene AABB", TW_TYPE_BOOLCPP, ShowSceneAxisAlignedBB, IsSceneAxisAlignedBBShown, NULL, NULL);
    TwAddSeparator(bar, "spe4", NULL);

    TwAddVarCB(bar, "Lines", TW_TYPE_BOOLCPP, ShowLineCount, IsLineCountShown, NULL, NULL);
    TwAddSeparator(bar, "sep5", NULL);

    mode = ORIGINAL;
    TwType modeType = TwDefineEnum("ModeType", NULL, 0);
    TwAddVarRW(bar, "ILight Mode", modeType, &mode, " enum='0 {ORIGINAL}, 1 {TEXARRAY}, 2 {COMPUTE}' ");
    TwAddSeparator(bar, "spe6", NULL);

    return 0;
}

void ResizeAntTweakBar(int width, int height)
{
    TwWindowSize(width, height);
}

void DeleteAntTweakBar(void)
{
    TwTerminate();
}

void AddAntTweakSurface(void)
{
    TwDraw();
}

bool IsAntTweakBarInitialized(void)
{
    return antTweakBarInitialized;
}

#endif
