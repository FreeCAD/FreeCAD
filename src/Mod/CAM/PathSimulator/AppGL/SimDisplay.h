// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#pragma once

#include "Shader.h"
#include "StockObject.h"
#include <Inventor/SbRotation.h>
#include <Inventor/SbVec3f.h>
#include <QOpenGLFunctions>
#include <numbers>
#include <random>
#include <vector>

class SoCamera;
class SoPerspectiveCamera;

namespace CAMSimulator
{

struct Point3D
{
    float x, y, z;
};

// The lights of FreeCAD's 3D views (see Gui::View3DSettings), in view space: each toward the light,
// its color times its intensity (black when off); the ambient light on a plain material's ambient
struct ViewLights
{
    vec3 headDir, head, backDir, back, fillDir, fill, ambient;
};

class SimDisplay
{
public:
    ~SimDisplay();
    void InitGL();
    void CleanGL();
    void CleanFbos();
    void PrepareFrameBuffer();
    void StartDepthPass();
    void StartGeometryPass(const vec3& objColor, bool invertNormals);
    void StartCloserGeometryPass(const vec3& objColor);
    void RenderLightObject();
    void ScaleViewToStock(StockObject* obj);
    // thin dark outlines where surfaces end, drawn in the lighting pass
    bool edges = true;
    // lit as the document's 3D views (SetViewLights), else with the simulator's own lights
    bool viewLights = false;
    void SetViewLights(const ViewLights& lights)
    {
        mViewLights = lights;
    }
    // playback is running: the dexel stock is meshed coarser and only where it shows
    bool playing = false;
    // smooth the picture's stair-stepped edges (FXAA)
    bool antialias = true;
    // the color behind the scene, which the smoothing blends edges against
    void SetBackground(const vec3 color);
    void RenderResult(bool recalculate, bool ssao);
    void RenderResultSSAO(bool recalculate);
    void DrawSmoothed();
    void SetupLinePathPass(int curSegment, bool isHidden);
    // back to drawing into all the buffers after the path's lines
    void EndLinePathPass();
    void UpdateWindowScale(int width, int height);
    void UpdateCamera(const SoCamera& camera);
    void SetSceneMatrix(const mat4x4 scene);

    // Stock cache: the cut stock as last drawn, with the same attachments as the frame buffer.
    // ViewVersion() changes with the view, projection or window size, making the cache stale.
    // false when this graphics card cannot keep it: the stock is then drawn whole every frame
    bool MakeCache();
    void BeginCacheDraw(bool clear);
    void EndCacheDraw();
    void ClearCacheHoles();
    void ClearHoleDepth();
    void CopyCacheToFrame();
    unsigned int ViewVersion() const
    {
        return mViewVersion;
    }
    // the eye and its view direction in the scene's frame; true for a perspective view
    bool EyeInScene(vec3 eye, vec3 dir) const;

    // View and projection matrices for drawing the dexel stock
    void GetDexelView(mat4x4 view, mat4x4 projection) const;
    // Overlay matrices: machine to clip (camera only), part to clip (camera and table pose),
    // the camera rotation, and the table pose.
    void GetOverlayView(mat4x4 machineClip, mat4x4 partClip, mat4x4 cameraRot, mat4x4 scene) const;
    int Width() const
    {
        return mWidth;
    }
    int Height() const
    {
        return mHeight;
    }

    void SetPathColor(const vec3& normal, const vec3& rapid);

public:
    bool updateDisplay = false;
    bool displayInitiated = false;

protected:
    void InitShaders();
    void CreateDisplayFbos();
    // color, position and normal textures plus depth/stencil; false when incomplete
    bool CreateGBufferFbo(GLuint& fbo, GLuint& col, GLuint& pos, GLuint& norm, GLuint& rbo);
    void CreateSsaoFbos();
    void CreateAaFbo();
    void CreateFboQuad();
    void SetupVertexAttribs() const;
    void CreateGBufTex(GLenum texUnit, GLint intFormat, GLenum format, GLenum type, GLuint& texid);
    void UniformHemisphere(vec3& randVec);
    void UniformCircle(vec3& randVec);

private:
    // starts a geometry pass drawn with shader
    void BeginGeometryShader(Shader& shader, const vec3& objColor, bool invertNormals);
    // the lighting pass, with the blurred ambient occlusion when ssao is set
    void RenderLighting(bool ssao);
    void UpdateCameraView(const SoCamera& camera);
    void UpdateCameraProjection(const SoCamera& camera);

    void UpdateViewMatrix();
    void UpdateProjectionMatrix();

protected:
    // shaders
    Shader shader3D, shaderInv3D, shaderFlat, shaderSimFbo;
    Shader shaderGeom, shaderSSAO, shaderSSAOLighting, shaderSSAOBlur;
    Shader shaderGeomCloser;
    Shader shaderLinePath;
    Shader shaderClear;
    Shader shaderFxaa;

    vec3 lightColor = {0.5f, 0.6f, 0.7f};
    vec3 lightPos = {20.0f, 20.0f, 10.0f};
    vec3 ambientCol = {0.2f, 0.2f, 0.25f};
    ViewLights mViewLights {};
    vec4 pathLineColor = {0.0f, 0.9f, 0.0f, 1.0};
    vec3 pathLineColorPassed = {0.9f, 0.3f, 0.3f};

    mat4x4 mMatLookAt;
    mat4x4 mMatProjection = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    mat4x4 mMatScene = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    // the scene when mViewVersion last changed for a scene move
    mat4x4 mVersionScene = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    // camera view times the scene matrix (the table pose)
    mat4x4 mMatView = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    StockObject mlightObject;

    int mWidth = -1;
    int mHeight = -1;

    std::mt19937 generator;
    std::uniform_real_distribution<float> distr01;

    bool mCameraPerspective = true;
    float mCameraHeightAngle = std::numbers::pi / 4;
    float mCameraHeight = 100.0f;
    float mCameraNearDistance = 1.0f;
    float mCameraFarDistance = 100.0f;
    float mMaxStockDimension = 100.0f;
    vec3 mStockCenter = {0, 0, 0};
    float mStockRadius = 50.0f;
    bool mViewPerspective = true;  // camera type the view matrix was last built for

    SbVec3f mCameraPosition;
    SbRotation mCameraOrientation;

    // base frame buffer
    unsigned int mFbo = 0;
    unsigned int mFboColTexture = 0;
    unsigned int mFboPosTexture = 0;
    unsigned int mFboNormTexture = 0;
    unsigned int mRboDepthStencil = 0;
    unsigned int mFboQuadVBO = 0;

    // stock cache frame buffer; mDrawToCache sends geometry passes to it instead of mFbo
    unsigned int mCacheFbo = 0;
    unsigned int mCacheColTexture = 0;
    unsigned int mCachePosTexture = 0;
    unsigned int mCacheNormTexture = 0;
    unsigned int mCacheRboDepthStencil = 0;
    bool mCacheFailed = false;
    bool mDrawToCache = false;
    unsigned int mViewVersion = 0;  // incremented on each view, projection or size change

    // ssao frame buffers
    bool mSsaoValid = false;
    std::vector<Point3D> mSsaoKernel;
    unsigned int mSsaoFbo = 0;
    unsigned int mSsaoBlurFbo = 0;
    unsigned int mFboSsaoTexture = 0;
    unsigned int mFboSsaoBlurTexture = 0;
    unsigned int mFboRandTexture = 0;

    // the lit picture, smoothed by FXAA on its way to the screen
    unsigned int mAaFbo = 0;
    unsigned int mAaTexture = 0;
    bool mAaFresh = false;  // the smoothing buffer holds the current picture
    vec3 mBackground = {0, 0, 0};
};

}  // namespace CAMSimulator
