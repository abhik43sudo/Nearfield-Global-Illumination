#ifndef TIMER_QUERY_H
#define TIMER_QUERY_H

// for time query
struct TimerQuery
{
    GLuint timerQueryName;
    double cpuStartTickCount;
    double cpuElapsedTime;
    double gpuElapsedTime;
    bool   queryIssued;
};

enum 
{
    GBUFFER_QUERY = 0,
    INDIRECT_LIGHT_QUERY_ORIGINAL,
    INDIRECT_LIGHT_QUERY_TEXARRAY,
    INDIRECT_LIGHT_QUERY_COMPUTE,
    SPOTMAP_QUERY,
    INTERSECT_QUERY_ORIGINAL,
    INTERSECT_QUERY_TEXARRAY,
    INTERSECT_QUERY_COMPUTE,
    SPOT_LOOK_UP_QUERY_ORIGINAL,
    SPOT_LOOK_UP_QUERY_TEXARRAY,
    SPOT_LOOK_UP_QUERY_COMPUTE,
    CLAMP_TO_ZERO_QUERY_ORIGINAL,
    CLAMP_TO_ZERO_QUERY_TEXARRAY,
    CLAMP_TO_ZERO_QUERY_COMPUTE,
    VOXEL_QUERY,
    SPOT_SHADOW_MAP_QUERY,
    POINT_SHADOW_MAP_QUERY,
    MIP_MAP_QUERY
};

TimerQuery gbufferTimerQuery;
TimerQuery indirectLightOriginalTimerQuery;
TimerQuery indirectLightTexArrayTimerQuery;
TimerQuery indirectLightComputeTimerQuery;
TimerQuery spotmapTimerQuery;

TimerQuery intersectOriginalTimerQuery;
TimerQuery intersectTexArrayTimerQuery;
TimerQuery intersectComputeTimerQuery;
TimerQuery spotLookUpOriginalTimerQuery;
TimerQuery spotLookUpTexArrayTimerQuery;
TimerQuery spotLookUpComputeTimerQuery;
TimerQuery clampToZeroOriginalTimerQuery;
TimerQuery clampToZeroTexArrayTimerQuery;
TimerQuery clampToZeroComputeTimerQuery;

TimerQuery voxelTimerQuery;
TimerQuery spotShadowMapTimerQuery;
TimerQuery pointShadowMapTimerQuery;

TimerQuery mipMapTimerQuery;

void TimerQueryRelease(void)
{
    if(gbufferTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &gbufferTimerQuery.timerQueryName);
    
    if (indirectLightOriginalTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &indirectLightOriginalTimerQuery.timerQueryName);
    
    if (indirectLightTexArrayTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &indirectLightTexArrayTimerQuery.timerQueryName);

    if (indirectLightComputeTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &indirectLightComputeTimerQuery.timerQueryName);

    if (spotmapTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotmapTimerQuery.timerQueryName);

    if(intersectOriginalTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &intersectOriginalTimerQuery.timerQueryName);
    
    if(intersectTexArrayTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &intersectTexArrayTimerQuery.timerQueryName);

    if(intersectComputeTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &intersectComputeTimerQuery.timerQueryName);

    if (spotLookUpOriginalTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotLookUpOriginalTimerQuery.timerQueryName);
    
    if (spotLookUpTexArrayTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotLookUpTexArrayTimerQuery.timerQueryName);

    if (spotLookUpComputeTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotLookUpComputeTimerQuery.timerQueryName);

    if (clampToZeroOriginalTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &clampToZeroOriginalTimerQuery.timerQueryName);

    if (clampToZeroTexArrayTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &clampToZeroTexArrayTimerQuery.timerQueryName);

    if (clampToZeroComputeTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &clampToZeroComputeTimerQuery.timerQueryName);

    if (voxelTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &voxelTimerQuery.timerQueryName);
    
    if (spotShadowMapTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotShadowMapTimerQuery.timerQueryName);
    
    if (pointShadowMapTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &pointShadowMapTimerQuery.timerQueryName);

    if (mipMapTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &mipMapTimerQuery.timerQueryName);
}

bool TimerQueryCreate(unsigned int query)
{
    if (query == GBUFFER_QUERY)
        glGenQueries(1, &gbufferTimerQuery.timerQueryName);
    
    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
        glGenQueries(1, &indirectLightOriginalTimerQuery.timerQueryName);

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
        glGenQueries(1, &indirectLightComputeTimerQuery.timerQueryName);

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
        glGenQueries(1, &indirectLightTexArrayTimerQuery.timerQueryName);

    if (query == SPOTMAP_QUERY)
        glGenQueries(1, &spotmapTimerQuery.timerQueryName);

    if (query == INTERSECT_QUERY_ORIGINAL)
        glGenQueries(1, &intersectOriginalTimerQuery.timerQueryName);

    if (query == INTERSECT_QUERY_COMPUTE)
        glGenQueries(1, &intersectComputeTimerQuery.timerQueryName);
    
    if (query == INTERSECT_QUERY_TEXARRAY)
        glGenQueries(1, &intersectTexArrayTimerQuery.timerQueryName);

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
        glGenQueries(1, &spotLookUpOriginalTimerQuery.timerQueryName);

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
        glGenQueries(1, &spotLookUpTexArrayTimerQuery.timerQueryName);

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
        glGenQueries(1, &spotLookUpComputeTimerQuery.timerQueryName);

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
        glGenQueries(1, &clampToZeroOriginalTimerQuery.timerQueryName);

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
        glGenQueries(1, &clampToZeroTexArrayTimerQuery.timerQueryName);

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
        glGenQueries(1, &clampToZeroComputeTimerQuery.timerQueryName);

    if (query == VOXEL_QUERY)
        glGenQueries(1, &voxelTimerQuery.timerQueryName);

    if (query == SPOT_SHADOW_MAP_QUERY)
        glGenQueries(1, &spotShadowMapTimerQuery.timerQueryName);

    if (query == POINT_SHADOW_MAP_QUERY)
        glGenQueries(1, &pointShadowMapTimerQuery.timerQueryName);

    if (query == MIP_MAP_QUERY)
        glGenQueries(1, &mipMapTimerQuery.timerQueryName);

    return true;
}

void TimerQueryBeginQuery(unsigned int query)
{
    if (query == GBUFFER_QUERY)
    {
        if(!gbufferTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, gbufferTimerQuery.timerQueryName);

        gbufferTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
    {
        if(!indirectLightOriginalTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, indirectLightOriginalTimerQuery.timerQueryName);
        
        indirectLightOriginalTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
    {
        if (!indirectLightComputeTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, indirectLightComputeTimerQuery.timerQueryName);
        
        indirectLightComputeTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
    {
        if (!indirectLightTexArrayTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, indirectLightTexArrayTimerQuery.timerQueryName);
        
        indirectLightTexArrayTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }
        
    if (query == SPOTMAP_QUERY)
    {
        if(!spotmapTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotmapTimerQuery.timerQueryName);
        
        spotmapTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INTERSECT_QUERY_ORIGINAL)
    {
        if(!intersectOriginalTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, intersectOriginalTimerQuery.timerQueryName);
        
        intersectOriginalTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INTERSECT_QUERY_COMPUTE)
    {
        if(!intersectComputeTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, intersectComputeTimerQuery.timerQueryName);
        
        intersectComputeTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INTERSECT_QUERY_TEXARRAY)
    {
        if(!intersectTexArrayTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, intersectTexArrayTimerQuery.timerQueryName);
        
        intersectTexArrayTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
    {
        if(!spotLookUpOriginalTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotLookUpOriginalTimerQuery.timerQueryName);
        
        spotLookUpOriginalTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
    {
        if(!spotLookUpTexArrayTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotLookUpTexArrayTimerQuery.timerQueryName);
        
        spotLookUpTexArrayTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
    {
        if(!spotLookUpComputeTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotLookUpComputeTimerQuery.timerQueryName);
        
        spotLookUpComputeTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
    {
        if(!clampToZeroOriginalTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, clampToZeroOriginalTimerQuery.timerQueryName);
        
        clampToZeroOriginalTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
    {
        if(!clampToZeroTexArrayTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, clampToZeroTexArrayTimerQuery.timerQueryName);
        
        clampToZeroTexArrayTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
    {
        if(!clampToZeroComputeTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, clampToZeroComputeTimerQuery.timerQueryName);
        
        clampToZeroComputeTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == VOXEL_QUERY)
    {
        if(!voxelTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, voxelTimerQuery.timerQueryName);
        
        voxelTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOT_SHADOW_MAP_QUERY)
    {
        if (!spotShadowMapTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotShadowMapTimerQuery.timerQueryName);

        spotShadowMapTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == POINT_SHADOW_MAP_QUERY)
    {
        if (!pointShadowMapTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, pointShadowMapTimerQuery.timerQueryName);

        pointShadowMapTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == MIP_MAP_QUERY)
    {
        if (!mipMapTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, mipMapTimerQuery.timerQueryName);

        mipMapTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }
}

void TimerQueryEndQuery(unsigned int query)
{
    if (query == GBUFFER_QUERY)
    {
        gbufferTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-gbufferTimerQuery.cpuStartTickCount;
        if(!gbufferTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            gbufferTimerQuery.queryIssued = true;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
    {
        indirectLightOriginalTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-indirectLightOriginalTimerQuery.cpuStartTickCount;
        if(!indirectLightOriginalTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            indirectLightOriginalTimerQuery.queryIssued = true;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
    {
        indirectLightComputeTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-indirectLightComputeTimerQuery.cpuStartTickCount;
        if(!indirectLightComputeTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            indirectLightComputeTimerQuery.queryIssued = true;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
    {
        indirectLightTexArrayTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-indirectLightTexArrayTimerQuery.cpuStartTickCount;
        if(!indirectLightTexArrayTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            indirectLightTexArrayTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOTMAP_QUERY)
    {
        spotmapTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotmapTimerQuery.cpuStartTickCount;
        if(!spotmapTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotmapTimerQuery.queryIssued = true;
        }
    }

    if (query == INTERSECT_QUERY_ORIGINAL)
    {
        intersectOriginalTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-intersectOriginalTimerQuery.cpuStartTickCount;
        if(!intersectOriginalTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            intersectOriginalTimerQuery.queryIssued = true;
        }
    }

    if (query == INTERSECT_QUERY_COMPUTE)
    {
        intersectComputeTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-intersectComputeTimerQuery.cpuStartTickCount;
        if(!intersectComputeTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            intersectComputeTimerQuery.queryIssued = true;
        }
    }

    if (query == INTERSECT_QUERY_TEXARRAY)
    {
        intersectTexArrayTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-intersectTexArrayTimerQuery.cpuStartTickCount;
        if(!intersectTexArrayTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            intersectTexArrayTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
    {
        spotLookUpOriginalTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotLookUpOriginalTimerQuery.cpuStartTickCount;
        if(!spotLookUpOriginalTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotLookUpOriginalTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
    {
        spotLookUpTexArrayTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotLookUpTexArrayTimerQuery.cpuStartTickCount;
        if(!spotLookUpTexArrayTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotLookUpTexArrayTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
    {
        spotLookUpComputeTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotLookUpComputeTimerQuery.cpuStartTickCount;
        if(!spotLookUpComputeTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotLookUpComputeTimerQuery.queryIssued = true;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
    {
        clampToZeroOriginalTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-clampToZeroOriginalTimerQuery.cpuStartTickCount;
        if(!clampToZeroOriginalTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            clampToZeroOriginalTimerQuery.queryIssued = true;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
    {
        clampToZeroTexArrayTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-clampToZeroTexArrayTimerQuery.cpuStartTickCount;
        if(!clampToZeroTexArrayTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            clampToZeroTexArrayTimerQuery.queryIssued = true;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
    {
        clampToZeroComputeTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-clampToZeroComputeTimerQuery.cpuStartTickCount;
        if(!clampToZeroComputeTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            clampToZeroComputeTimerQuery.queryIssued = true;
        }
    }

    if (query == VOXEL_QUERY)
    {
        voxelTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-voxelTimerQuery.cpuStartTickCount;
        if(!voxelTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            voxelTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOT_SHADOW_MAP_QUERY)
    {
        spotShadowMapTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotShadowMapTimerQuery.cpuStartTickCount;
        if(!spotShadowMapTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotShadowMapTimerQuery.queryIssued = true;
        }
    }

    if (query == POINT_SHADOW_MAP_QUERY)
    {
        pointShadowMapTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-pointShadowMapTimerQuery.cpuStartTickCount;
        if(!pointShadowMapTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            pointShadowMapTimerQuery.queryIssued = true;
        }
    }

    if (query == MIP_MAP_QUERY)
    {
        mipMapTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-mipMapTimerQuery.cpuStartTickCount;
        if(!mipMapTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            mipMapTimerQuery.queryIssued = true;
        }
    }
}

void TimerQueryQueryResult(unsigned int query)
{
    if (query == GBUFFER_QUERY)
    {
        if(!gbufferTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(gbufferTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(gbufferTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            gbufferTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            gbufferTimerQuery.queryIssued = false;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
    {
        if(!indirectLightOriginalTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(indirectLightOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(indirectLightOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            indirectLightOriginalTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            indirectLightOriginalTimerQuery.queryIssued = false;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
    {
        if(!indirectLightComputeTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(indirectLightComputeTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(indirectLightComputeTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            indirectLightComputeTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            indirectLightComputeTimerQuery.queryIssued = false;
        }
    }

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
    {
        if(!indirectLightTexArrayTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(indirectLightTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(indirectLightTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            indirectLightTexArrayTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            indirectLightTexArrayTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOTMAP_QUERY)
    {
        if(!spotmapTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotmapTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotmapTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotmapTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotmapTimerQuery.queryIssued = false;
        }
    }

    if (query == INTERSECT_QUERY_ORIGINAL)
    {
        if(!intersectOriginalTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(intersectOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(intersectOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            intersectOriginalTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            intersectOriginalTimerQuery.queryIssued = false;
        }
    }

    if (query == INTERSECT_QUERY_COMPUTE)
    {
        if(!intersectComputeTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(intersectComputeTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(intersectComputeTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            intersectComputeTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            intersectComputeTimerQuery.queryIssued = false;
        }
    }

    if (query == INTERSECT_QUERY_TEXARRAY)
    {
        if(!intersectTexArrayTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(intersectTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(intersectTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            intersectTexArrayTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            intersectTexArrayTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
    {
        if(!spotLookUpOriginalTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotLookUpOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotLookUpOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotLookUpOriginalTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotLookUpOriginalTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
    {
        if(!spotLookUpTexArrayTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotLookUpTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotLookUpTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotLookUpTexArrayTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotLookUpTexArrayTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
    {
        if(!spotLookUpComputeTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotLookUpComputeTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotLookUpComputeTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotLookUpComputeTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotLookUpComputeTimerQuery.queryIssued = false;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
    {
        if(!clampToZeroOriginalTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(clampToZeroOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(clampToZeroOriginalTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            clampToZeroOriginalTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            clampToZeroOriginalTimerQuery.queryIssued = false;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
    {
        if(!clampToZeroTexArrayTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(clampToZeroTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(clampToZeroTexArrayTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            clampToZeroTexArrayTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            clampToZeroTexArrayTimerQuery.queryIssued = false;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
    {
        if(!clampToZeroComputeTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(clampToZeroComputeTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(clampToZeroComputeTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            clampToZeroComputeTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            clampToZeroComputeTimerQuery.queryIssued = false;
        }
    }

    if (query == VOXEL_QUERY)
    {
        if(!voxelTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(voxelTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(voxelTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            voxelTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            voxelTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOT_SHADOW_MAP_QUERY)
    {
        if(!spotShadowMapTimerQuery.queryIssued)
        return;

        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotShadowMapTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotShadowMapTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotShadowMapTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotShadowMapTimerQuery.queryIssued = false;
        }
    }

    if (query == POINT_SHADOW_MAP_QUERY)
    {
        if(!pointShadowMapTimerQuery.queryIssued)
        return;

        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(pointShadowMapTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(pointShadowMapTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            pointShadowMapTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            pointShadowMapTimerQuery.queryIssued = false;
        }
    }

    if (query == MIP_MAP_QUERY)
    {
        if(!mipMapTimerQuery.queryIssued)
        return;

        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(mipMapTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(mipMapTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            mipMapTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            mipMapTimerQuery.queryIssued = false;
        }
    }
}

double GetCpuElapsedTime(unsigned int query)
{
    if (query == GBUFFER_QUERY)
    {
        return gbufferTimerQuery.cpuElapsedTime;
    }
    
    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
    {
        return indirectLightOriginalTimerQuery.cpuElapsedTime;
    }

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
    {
        return indirectLightComputeTimerQuery.cpuElapsedTime;
    }

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
    {
        return indirectLightTexArrayTimerQuery.cpuElapsedTime;
    }

    if (query == SPOTMAP_QUERY)
    {
        return spotmapTimerQuery.cpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_ORIGINAL)
    {
        return intersectOriginalTimerQuery.cpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_COMPUTE)
    {
        return intersectComputeTimerQuery.cpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_TEXARRAY)
    {
        return intersectTexArrayTimerQuery.cpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
    {
        return spotLookUpOriginalTimerQuery.cpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
    {
        return spotLookUpTexArrayTimerQuery.cpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
    {
        return spotLookUpComputeTimerQuery.cpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
    {
        return clampToZeroOriginalTimerQuery.cpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
    {
        return clampToZeroTexArrayTimerQuery.cpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
    {
        return clampToZeroComputeTimerQuery.cpuElapsedTime;
    }

    if (query == VOXEL_QUERY)
    {
        return voxelTimerQuery.cpuElapsedTime;
    }

    if (query == SPOT_SHADOW_MAP_QUERY)
    {
        return spotShadowMapTimerQuery.cpuElapsedTime;
    }

    if (query == POINT_SHADOW_MAP_QUERY)
    {
        return pointShadowMapTimerQuery.cpuElapsedTime;
    }

    if (query == MIP_MAP_QUERY)
    {
        return mipMapTimerQuery.cpuElapsedTime;
    }

    return NULL;
}

double GetGpuElapsedTime(unsigned int query)
{
    if (query == GBUFFER_QUERY)
    {
        return gbufferTimerQuery.gpuElapsedTime;
    }

    if (query == INDIRECT_LIGHT_QUERY_ORIGINAL)
    {
        return indirectLightOriginalTimerQuery.gpuElapsedTime;
    }

    if (query == INDIRECT_LIGHT_QUERY_COMPUTE)
    {
        return indirectLightComputeTimerQuery.gpuElapsedTime;
    }

    if (query == INDIRECT_LIGHT_QUERY_TEXARRAY)
    {
        return indirectLightTexArrayTimerQuery.gpuElapsedTime;
    }

    if (query == SPOTMAP_QUERY)
    {
        return spotmapTimerQuery.gpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_ORIGINAL)
    {
        return intersectOriginalTimerQuery.gpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_COMPUTE)
    {
        return intersectComputeTimerQuery.gpuElapsedTime;
    }

    if (query == INTERSECT_QUERY_TEXARRAY)
    {
        return intersectTexArrayTimerQuery.gpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_ORIGINAL)
    {
        return spotLookUpOriginalTimerQuery.gpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_TEXARRAY)
    {
        return spotLookUpTexArrayTimerQuery.gpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY_COMPUTE)
    {
        return spotLookUpComputeTimerQuery.gpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_ORIGINAL)
    {
        return clampToZeroOriginalTimerQuery.gpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_TEXARRAY)
    {
        return clampToZeroTexArrayTimerQuery.gpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY_COMPUTE)
    {
        return clampToZeroComputeTimerQuery.gpuElapsedTime;
    }

    if (query == VOXEL_QUERY)
    {
        return voxelTimerQuery.gpuElapsedTime;
    }

    if (query == SPOT_SHADOW_MAP_QUERY)
    {
        return spotShadowMapTimerQuery.gpuElapsedTime;
    }

    if (query == POINT_SHADOW_MAP_QUERY)
    {
        return pointShadowMapTimerQuery.gpuElapsedTime;
    }

    if (query == MIP_MAP_QUERY)
    {
        return mipMapTimerQuery.gpuElapsedTime;
    }

    return NULL;
}

void PrepareTimerQueries(void)
{
	TimerQueryCreate(GBUFFER_QUERY);
	TimerQueryCreate(INDIRECT_LIGHT_QUERY_ORIGINAL);
    TimerQueryCreate(INDIRECT_LIGHT_QUERY_COMPUTE);
    TimerQueryCreate(INDIRECT_LIGHT_QUERY_TEXARRAY);
	TimerQueryCreate(SPOTMAP_QUERY);

	TimerQueryCreate(INTERSECT_QUERY_ORIGINAL);
    TimerQueryCreate(INTERSECT_QUERY_COMPUTE);
    TimerQueryCreate(INTERSECT_QUERY_TEXARRAY);
	TimerQueryCreate(SPOT_LOOK_UP_QUERY_ORIGINAL);
    TimerQueryCreate(SPOT_LOOK_UP_QUERY_COMPUTE);
    TimerQueryCreate(SPOT_LOOK_UP_QUERY_TEXARRAY);
	TimerQueryCreate(CLAMP_TO_ZERO_QUERY_ORIGINAL);
    TimerQueryCreate(CLAMP_TO_ZERO_QUERY_TEXARRAY);
    TimerQueryCreate(CLAMP_TO_ZERO_QUERY_COMPUTE);

	TimerQueryCreate(VOXEL_QUERY);
	TimerQueryCreate(SPOT_SHADOW_MAP_QUERY);
	TimerQueryCreate(POINT_SHADOW_MAP_QUERY);
}

void AddQueryResult(void)
{
	TimerQueryQueryResult(GBUFFER_QUERY);
	TimerQueryQueryResult(INDIRECT_LIGHT_QUERY_ORIGINAL);
    TimerQueryQueryResult(INDIRECT_LIGHT_QUERY_COMPUTE);
    TimerQueryQueryResult(INDIRECT_LIGHT_QUERY_TEXARRAY);
	TimerQueryQueryResult(SPOTMAP_QUERY);
	TimerQueryQueryResult(SPOT_SHADOW_MAP_QUERY);
	TimerQueryQueryResult(POINT_SHADOW_MAP_QUERY);

	TimerQueryQueryResult(INTERSECT_QUERY_ORIGINAL);
    TimerQueryQueryResult(INTERSECT_QUERY_COMPUTE);
    TimerQueryQueryResult(INTERSECT_QUERY_TEXARRAY);
	TimerQueryQueryResult(SPOT_LOOK_UP_QUERY_ORIGINAL);
    TimerQueryQueryResult(SPOT_LOOK_UP_QUERY_TEXARRAY);
    TimerQueryQueryResult(SPOT_LOOK_UP_QUERY_COMPUTE);
	TimerQueryQueryResult(CLAMP_TO_ZERO_QUERY_ORIGINAL);
	TimerQueryQueryResult(CLAMP_TO_ZERO_QUERY_TEXARRAY);
    TimerQueryQueryResult(CLAMP_TO_ZERO_QUERY_COMPUTE);

	TimerQueryQueryResult(VOXEL_QUERY);
	TimerQueryQueryResult(MIP_MAP_QUERY);
}

#endif