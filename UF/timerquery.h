/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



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
    INDIRECT_LIGHT_QUERY,
    SPOTMAP_QUERY,
    INTERSECT_QUERY,
    SPOT_LOOK_UP_QUERY,
    CLAMP_TO_ZERO_QUERY,
    VOXEL_QUERY,
    SPOT_SHADOW_MAP_QUERY,
    POINT_SHADOW_MAP_QUERY,
    MIP_MAP_QUERY
};

TimerQuery gbufferTimerQuery;
TimerQuery indirectLightTimerQuery;
TimerQuery spotmapTimerQuery;

TimerQuery intersectTimerQuery;
TimerQuery spotLookUpTimerQuery;
TimerQuery clampToZeroTimerQuery;

TimerQuery voxelTimerQuery;
TimerQuery spotShadowMapTimerQuery;
TimerQuery pointShadowMapTimerQuery;

TimerQuery mipMapTimerQuery;

void TimerQueryRelease(void)
{
    if(gbufferTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &gbufferTimerQuery.timerQueryName);
    
    if (indirectLightTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &indirectLightTimerQuery.timerQueryName);
    
    if (spotmapTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotmapTimerQuery.timerQueryName);

    if(intersectTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &intersectTimerQuery.timerQueryName);
    
    if (spotLookUpTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &spotLookUpTimerQuery.timerQueryName);
    
    if (clampToZeroTimerQuery.timerQueryName > 0)
        glDeleteQueries(1, &clampToZeroTimerQuery.timerQueryName);
    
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
    
    if (query == INDIRECT_LIGHT_QUERY)
        glGenQueries(1, &indirectLightTimerQuery.timerQueryName);

    if (query == SPOTMAP_QUERY)
        glGenQueries(1, &spotmapTimerQuery.timerQueryName);

    if (query == INTERSECT_QUERY)
        glGenQueries(1, &intersectTimerQuery.timerQueryName);

    if (query == SPOT_LOOK_UP_QUERY)
        glGenQueries(1, &spotLookUpTimerQuery.timerQueryName);

    if (query == CLAMP_TO_ZERO_QUERY)
        glGenQueries(1, &clampToZeroTimerQuery.timerQueryName);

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

    if (query == INDIRECT_LIGHT_QUERY)
    {
        if(!indirectLightTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, indirectLightTimerQuery.timerQueryName);
        
        indirectLightTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOTMAP_QUERY)
    {
        if(!spotmapTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotmapTimerQuery.timerQueryName);
        
        spotmapTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == INTERSECT_QUERY)
    {
        if(!intersectTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, intersectTimerQuery.timerQueryName);
        
        intersectTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == SPOT_LOOK_UP_QUERY)
    {
        if(!spotLookUpTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, spotLookUpTimerQuery.timerQueryName);
        
        spotLookUpTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
    }

    if (query == CLAMP_TO_ZERO_QUERY)
    {
        if(!clampToZeroTimerQuery.queryIssued)
            glBeginQuery(GL_TIME_ELAPSED, clampToZeroTimerQuery.timerQueryName);
        
        clampToZeroTimerQuery.cpuStartTickCount = TimeManagerGetTickCount();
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

    if (query == INDIRECT_LIGHT_QUERY)
    {
        indirectLightTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-indirectLightTimerQuery.cpuStartTickCount;
        if(!indirectLightTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            indirectLightTimerQuery.queryIssued = true;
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

    if (query == INTERSECT_QUERY)
    {
        intersectTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-intersectTimerQuery.cpuStartTickCount;
        if(!intersectTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            intersectTimerQuery.queryIssued = true;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY)
    {
        spotLookUpTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-spotLookUpTimerQuery.cpuStartTickCount;
        if(!spotLookUpTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            spotLookUpTimerQuery.queryIssued = true;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY)
    {
        clampToZeroTimerQuery.cpuElapsedTime = TimeManagerGetTickCount()-clampToZeroTimerQuery.cpuStartTickCount;
        if(!clampToZeroTimerQuery.queryIssued)
        {
            glEndQuery(GL_TIME_ELAPSED);
            clampToZeroTimerQuery.queryIssued = true;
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

    if (query == INDIRECT_LIGHT_QUERY)
    {
        if(!indirectLightTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(indirectLightTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(indirectLightTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            indirectLightTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            indirectLightTimerQuery.queryIssued = false;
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

    if (query == INTERSECT_QUERY)
    {
        if(!intersectTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(intersectTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(intersectTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            intersectTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            intersectTimerQuery.queryIssued = false;
        }
    }

    if (query == SPOT_LOOK_UP_QUERY)
    {
        if(!spotLookUpTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(spotLookUpTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(spotLookUpTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            spotLookUpTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            spotLookUpTimerQuery.queryIssued = false;
        }
    }

    if (query == CLAMP_TO_ZERO_QUERY)
    {
        if(!clampToZeroTimerQuery.queryIssued)
        return;
        
        // check availability of timer query result
        GLuint timerAvailable = GL_FALSE;
        glGetQueryObjectuiv(clampToZeroTimerQuery.timerQueryName, GL_QUERY_RESULT_AVAILABLE, &timerAvailable);

        if(timerAvailable == GL_TRUE)
        {
            GLuint timerResult = 0;
            glGetQueryObjectuiv(clampToZeroTimerQuery.timerQueryName, GL_QUERY_RESULT, &timerResult);
            clampToZeroTimerQuery.gpuElapsedTime = double(timerResult)/1e06;
            clampToZeroTimerQuery.queryIssued = false;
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
    
    if (query == INDIRECT_LIGHT_QUERY)
    {
        return indirectLightTimerQuery.cpuElapsedTime;
    }

    if (query == SPOTMAP_QUERY)
    {
        return spotmapTimerQuery.cpuElapsedTime;
    }

    if (query == INTERSECT_QUERY)
    {
        return intersectTimerQuery.cpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY)
    {
        return spotLookUpTimerQuery.cpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY)
    {
        return clampToZeroTimerQuery.cpuElapsedTime;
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

    if (query == INDIRECT_LIGHT_QUERY)
    {
        return indirectLightTimerQuery.gpuElapsedTime;
    }

    if (query == SPOTMAP_QUERY)
    {
        return spotmapTimerQuery.gpuElapsedTime;
    }

    if (query == INTERSECT_QUERY)
    {
        return intersectTimerQuery.gpuElapsedTime;
    }

    if (query == SPOT_LOOK_UP_QUERY)
    {
        return spotLookUpTimerQuery.gpuElapsedTime;
    }

    if (query == CLAMP_TO_ZERO_QUERY)
    {
        return clampToZeroTimerQuery.gpuElapsedTime;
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
	TimerQueryCreate(INDIRECT_LIGHT_QUERY);
	TimerQueryCreate(SPOTMAP_QUERY);

	TimerQueryCreate(INTERSECT_QUERY);
	TimerQueryCreate(SPOT_LOOK_UP_QUERY);
	TimerQueryCreate(CLAMP_TO_ZERO_QUERY);

	TimerQueryCreate(VOXEL_QUERY);
	TimerQueryCreate(SPOT_SHADOW_MAP_QUERY);
	TimerQueryCreate(POINT_SHADOW_MAP_QUERY);
}

void AddQueryResult(void)
{
	TimerQueryQueryResult(GBUFFER_QUERY);
	TimerQueryQueryResult(INDIRECT_LIGHT_QUERY);
	TimerQueryQueryResult(SPOTMAP_QUERY);
	TimerQueryQueryResult(SPOT_SHADOW_MAP_QUERY);
	TimerQueryQueryResult(POINT_SHADOW_MAP_QUERY);

	TimerQueryQueryResult(INTERSECT_QUERY);
	TimerQueryQueryResult(SPOT_LOOK_UP_QUERY);
	TimerQueryQueryResult(CLAMP_TO_ZERO_QUERY);
	
	TimerQueryQueryResult(VOXEL_QUERY);
	TimerQueryQueryResult(MIP_MAP_QUERY);
}

#endif