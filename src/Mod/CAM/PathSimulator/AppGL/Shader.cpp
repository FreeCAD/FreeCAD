// SPDX-License-Identifier: LGPL-2.1-or-later AND MIT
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

/******************************************************************************
 *                                                                            *
 *   Portions of this code are taken from:                                    *
 *   "OpenGL 4 Shading Language cookbook" Third edition                       *
 *   Written by: David Wolff                                                  *
 *   Published by: <packt> www.packt.com                                      *
 *   License: MIT License                                                     *
 *                                                                            *
 ******************************************************************************/

#include "Shader.h"

#include <Base/Console.h>
#include <map>
#include <regex>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

namespace CAMSimulator
{

Shader* CurrentShader = nullptr;

Shader::~Shader()
{
    Destroy();
    // a deleted shader must not stay the current one
    if (CurrentShader == this) {
        CurrentShader = nullptr;
    }
}

void Shader::UpdateModelMat(const mat4x4& tmat, const mat4x4& nmat)
{
    if (mModelPos >= 0) {
        glUniformMatrix4fv(mModelPos, 1, GL_FALSE, (const GLfloat*)tmat);
    }
    if (mNormalRotPos >= 0) {
        glUniformMatrix4fv(mNormalRotPos, 1, GL_FALSE, (const GLfloat*)nmat);
    }
}

void Shader::UpdateProjectionMat(const mat4x4& mat)
{
    if (mProjectionPos >= 0) {
        glUniformMatrix4fv(mProjectionPos, 1, GL_FALSE, (const GLfloat*)mat);
    }
}

void Shader::UpdateViewMat(const mat4x4& mat)
{
    if (mViewPos >= 0) {
        glUniformMatrix4fv(mViewPos, 1, GL_FALSE, (const GLfloat*)mat);
    }
}

void Shader::UpdateEnvColor(const vec3& lightPos, const vec3& lightColor, const vec3& ambient, float linearity)
{
    if (mLightPosPos >= 0) {
        glUniform3fv(mLightPosPos, 1, lightPos);
    }
    if (mLightColorPos >= 0) {
        glUniform3fv(mLightColorPos, 1, lightColor);
    }
    if (mLightAmbientPos >= 0) {
        glUniform3fv(mLightAmbientPos, 1, ambient);
    }
    if (mLightLinearPos >= 0) {
        glUniform1f(mLightLinearPos, linearity);
    }
}

void Shader::UpdateScreenDimension(int width, int height)
{
    if (mScreenWidthPos >= 0) {
        glUniform1f(mScreenWidthPos, (float)width);
    }
    if (mScreenHeightPos >= 0) {
        glUniform1f(mScreenHeightPos, (float)height);
    }
}

void Shader::UpdateObjColor(const vec3& objColor)
{
    if (mObjectColorPos >= 0) {
        glUniform3fv(mObjectColorPos, 1, objColor);
    }
}

void Shader::UpdateObjColorAlpha(const vec4& objColor)
{
    if (mObjectColorAlphaPos >= 0) {
        glUniform4fv(mObjectColorAlphaPos, 1, objColor);
    }
}

void Shader::UpdateNormalState(bool isInverted)
{
    if (mInvertedNormalsPos >= 0) {
        glUniform1i(mInvertedNormalsPos, isInverted);
    }
}

void Shader::UpdateSsaoActive(bool isActive)
{
    if (mSsaoActivePos >= 0) {
        glUniform1i(mSsaoActivePos, isActive);
    }
}

void Shader::UpdateTextureSlot(int slot)
{
    if (mTexSlotPos >= 0) {
        glUniform1i(mTexSlotPos, slot);
    }
}

void Shader::UpdateColorTexSlot(int albedoSlot)
{
    if (mAlbedoPos >= 0) {
        glUniform1i(mAlbedoPos, albedoSlot);
    }
}

void Shader::UpdatePositionTexSlot(int positionSlot)
{
    if (mPositionPos >= 0) {
        glUniform1i(mPositionPos, positionSlot);
    }
}

void Shader::UpdateNormalTexSlot(int normalSlot)
{
    if (mNormalPos >= 0) {
        glUniform1i(mNormalPos, normalSlot);
    }
}

void Shader::UpdateRandomTexSlot(int randSlot)
{
    if (mRandTexPos >= 0) {
        glUniform1i(mRandTexPos, randSlot);
    }
}

void Shader::UpdateSsaoTexSlot(int ssaoSlot)
{
    if (mSsaoPos >= 0) {
        glUniform1i(mSsaoPos, ssaoSlot);
    }
}

void Shader::UpdateKernelVals(int nVals, float* vals)
{
    glUniform3fv(mSamplesPos, nVals, vals);
}

void Shader::UpdateCurSegment(int curSeg)
{
    if (mCurSegmentPos >= 0) {
        glUniform1i(mCurSegmentPos, curSeg);
    }
}

int Shader::UniformAt(const char* name) const
{
    const auto it = mUniforms.find(name);
    if (it != mUniforms.end()) {
        return it->second;
    }
    const int loc = glGetUniformLocation(shaderId, name);
    mUniforms.emplace(name, loc);
    return loc;
}

void Shader::SetUniform1i(const char* name, int v) const
{
    if (const int loc = UniformAt(name); loc >= 0) {
        glUniform1i(loc, v);
    }
}

void Shader::SetUniform1f(const char* name, float v) const
{
    if (const int loc = UniformAt(name); loc >= 0) {
        glUniform1f(loc, v);
    }
}

void Shader::SetUniform2f(const char* name, float x, float y) const
{
    if (const int loc = UniformAt(name); loc >= 0) {
        glUniform2f(loc, x, y);
    }
}

void Shader::SetUniform3f(const char* name, const vec3 v) const
{
    if (const int loc = UniformAt(name); loc >= 0) {
        glUniform3fv(loc, 1, v);
    }
}

void Shader::SetUniformMat(const char* name, const mat4x4 m) const
{
    if (const int loc = UniformAt(name); loc >= 0) {
        glUniformMatrix4fv(loc, 1, GL_FALSE, (const GLfloat*)m);
    }
}


bool CheckCompileResult(int shaderId, const char* shaderName, bool isVertex)
{
    char log[1024];
    int res = 0;
    GLsizei len;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &res);
    if (res != 0) {
        return false;
    }
    int headerLen
        = snprintf(log, 48, "Error compiling %s %s shader: ", shaderName, isVertex ? "vertex" : "fragment");
    glGetShaderInfoLog(shaderId, 1020 - headerLen, &len, log + headerLen);
    len += headerLen;
    if (len > 1020) {
        len = 1020;
    }
    log[len] = 0;
    Base::Console().error("{}", log);
    return true;
}

static void preprocessVertexShader(std::string& shader, std::map<int, std::string>& attributes)
{
    // The new CAM simulator relies on "layout(location = x)" to specify vertex attributes. However,
    // on macOS we're limited to OpenGL 2.1 and GLSL 1.20 and layout specifiers are not supported.
    // We use a regex to search those specifiers and extract the information manually. This can then
    // be used with glBindAttribLocation to achieve the same result.

    const std::regex attributeRegex {
        "layout\\s*\\(\\s*location\\s*=\\s*(\\d+)\\s*\\)\\s*attribute\\s+(\\w+)\\s+(\\w+);"
    };

    for (int i = 0; i < (int)shader.size();) {
        std::smatch match;
        if (!std::regex_search(shader.cbegin() + i, shader.cend(), match, attributeRegex)) {
            break;
        }

        const int location = std::stoi(match[1]);
        const std::string type = match[2];
        const std::string name = match[3];

        attributes[location] = name;

        const std::string prefix {shader.cbegin(), match.prefix().second};
        const std::string suffix = match.suffix().str();

        const std::string decl = "attribute " + type + " " + name + ";";

        shader = prefix + decl + suffix;
        i += decl.length();
    }
}

unsigned int Shader::CompileShader(const char* name, const char* _vertShader, const char* _fragShader)
{
    vertShader = _vertShader;
    fragShader = _fragShader;
    mUniforms.clear();

    std::map<int, std::string> attributes;
    preprocessVertexShader(vertShader, attributes);

    const GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    GLint res = 0;
    const char* vertShaderData[] = {vertShader.c_str()};
    glShaderSource(vertex_shader, 1, vertShaderData, NULL);
    glCompileShader(vertex_shader);
    if (CheckCompileResult(vertex_shader, name, true)) {
        glDeleteShader(vertex_shader);
        return 0xdeadbeef;
    }

    const GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragShaderData[] = {fragShader.c_str()};
    glShaderSource(fragment_shader, 1, fragShaderData, NULL);
    glCompileShader(fragment_shader);
    if (CheckCompileResult(fragment_shader, name, false)) {
        glDeleteShader(fragment_shader);
        glDeleteShader(vertex_shader);
        return 0xdeadbeef;
    }

    shaderId = glCreateProgram();
    glAttachShader(shaderId, vertex_shader);
    glAttachShader(shaderId, fragment_shader);

    for (auto [pos, name] : attributes) {
        glBindAttribLocation(shaderId, pos, name.c_str());
    }

    glLinkProgram(shaderId);

    glGetProgramiv(shaderId, GL_LINK_STATUS, &res);
    if (res == 0) {
        Destroy();
        return 0xdeadbeef;
    }

    // get all uniform parameters positions
    mModelPos = glGetUniformLocation(shaderId, "model");
    mNormalRotPos = glGetUniformLocation(shaderId, "normalRot");
    mProjectionPos = glGetUniformLocation(shaderId, "projection");
    mViewPos = glGetUniformLocation(shaderId, "view");
    mLightPosPos = glGetUniformLocation(shaderId, "lightPos");
    mLightColorPos = glGetUniformLocation(shaderId, "lightColor");
    mLightLinearPos = glGetUniformLocation(shaderId, "lightLinear");
    mLightAmbientPos = glGetUniformLocation(shaderId, "lightAmbient");
    mObjectColorPos = glGetUniformLocation(shaderId, "objectColor");
    mObjectColorAlphaPos = glGetUniformLocation(shaderId, "objectColorAlpha");
    mTexSlotPos = glGetUniformLocation(shaderId, "texSlot");
    mInvertedNormalsPos = glGetUniformLocation(shaderId, "invertedNormals");
    mSsaoActivePos = glGetUniformLocation(shaderId, "ssaoActive");
    mAlbedoPos = glGetUniformLocation(shaderId, "ColorTex");
    mPositionPos = glGetUniformLocation(shaderId, "PositionTex");
    mNormalPos = glGetUniformLocation(shaderId, "NormalTex");
    mSsaoPos = glGetUniformLocation(shaderId, "AoTex");
    mRandTexPos = glGetUniformLocation(shaderId, "RandTex");
    mSamplesPos = glGetUniformLocation(shaderId, "SampleKernel");
    mCurSegmentPos = glGetUniformLocation(shaderId, "curSegment");
    mScreenWidthPos = glGetUniformLocation(shaderId, "screenWidth");
    mScreenHeightPos = glGetUniformLocation(shaderId, "screenHeight");

    Activate();
    return shaderId;
}

void Shader::Activate()
{
    if (shaderId > 0) {
        glUseProgram(shaderId);
    }
    CurrentShader = this;
}

void Shader::Destroy()
{
    if (shaderId == 0) {
        return;
    }
    glDeleteProgram(shaderId);
    shaderId = 0;
    mUniforms.clear();
}

bool Shader::IsValid()
{
    return shaderId > 0;
}

const char* VertShader3DNorm = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute vec3 aNormal;

    varying vec3 Normal;
    varying vec3 Position;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    uniform mat4 normalRot;

    void main(void)
    {
        vec4 viewPos = view * model * vec4(aPosition, 1.0);
        Position = vec3(model * vec4(aPosition, 1.0));
        Normal = vec3(normalRot * vec4(aNormal, 1.0));
        gl_Position = projection * viewPos;
    }
)";

const char* VertShader3DInvNorm = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute vec3 aNormal;

    varying vec3 Normal;
    varying vec3 Position;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    uniform mat4 normalRot;

    void main(void)
    {
        gl_Position = projection * view * model * vec4(aPosition, 1.0);
        Position = vec3(model * vec4(aPosition, 1.0));
        Normal = -vec3(normalRot * vec4(aNormal, 1.0));
    }
)";

const char* VertShader2DTex = R"(
    #version 120

    layout(location = 0) attribute vec2 aPosition;
    layout(location = 1) attribute vec2 aTexCoord;

    varying vec2 texCoord;

    uniform mat4 projection;
    uniform mat4 model;

    void main(void)
    {
        gl_Position = projection * model * vec4(aPosition, 0.0, 1.0);
        texCoord = aTexCoord;
    }
)";

const char* FragShader2dTex = R"(
    #version 120

    varying vec2 texCoord;

    uniform vec3 objectColor;
    uniform sampler2D texSlot;

    void main()
    {
        vec4 texColor = texture2D(texSlot, texCoord);
        gl_FragColor = vec4(objectColor, 1.0) * texColor;
    }
)";

const char* FragShaderNorm = R"(
    #version 120

    varying vec3 Normal;
    varying vec3 Position;

    uniform vec3 lightPos;
    uniform vec3 lightColor;
    uniform vec3 objectColor;
    uniform vec3 lightAmbient;

    void main()
    {
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - Position);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;
        vec3 result = (lightAmbient + diffuse) * objectColor;
        gl_FragColor = vec4(result, 1.0);
    }
)";

const char* FragShaderFlat = R"(
    #version 120

    uniform vec3 objectColor;

    void main()
    {
        gl_FragColor = vec4(objectColor, 1.0);
    }
)";


const char* VertShader2DFbo = R"(
    #version 120

    layout(location = 0) attribute vec2 aPosition;
    layout(location = 1) attribute vec2 aTexCoord;

    varying vec2 texCoord;

    void main(void)
    {
        gl_Position = vec4(aPosition.x, aPosition.y, 0.0, 1.0);
        texCoord = aTexCoord;
    }
)";

const char* FragShader2dFbo = R"(
    #version 120

    varying vec2 texCoord;

    uniform sampler2D texSlot;

    void main()
    {
        vec4 tc = texture2D(texSlot, texCoord);
        gl_FragColor = tc;
    }
)";

// zeroes the color, position and normal attachments
const char* FragShaderClear = R"(
    #version 120

    void main()
    {
        gl_FragData[0] = vec4(0.0);
        gl_FragData[1] = vec4(0.0);
        gl_FragData[2] = vec4(0.0);
    }
)";

const char* VertShaderGeom = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute vec3 aNormal;

    varying vec3 Position;
    varying vec3 Normal;

    uniform bool invertedNormals;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;

    void main()
    {
        vec4 viewPos = view * model * vec4(aPosition, 1.0);
        Position = viewPos.xyz;

        mat3 normalMatrix = /* transpose(inverse( */ mat3(view * model) /* )) */;
        Normal = normalMatrix * (invertedNormals ? -aNormal : aNormal);

        gl_Position = projection * viewPos;
    }
)";

const char* FragShaderGeom = R"(
    #version 120

    varying vec3 Position;
    varying vec3 Normal;

    uniform vec3 objectColor;

    void main()
    {
        // Store position, normal, and diffuse color in textures
        gl_FragData[0] = vec4(objectColor, 1.0f);
        gl_FragData[1] = vec4(Position, 0.0f);
        gl_FragData[2] = vec4(normalize(Normal), 0.0f);
    }
)";

const char* FragShaderSSAO = R"(
    #version 120

    varying vec2 texCoord;

    uniform sampler2D RandTex;
    uniform sampler2D PositionTex;
    uniform sampler2D NormalTex;

    const int kernelSize = 64;
    uniform vec3 SampleKernel[kernelSize];
    uniform float Radius = 20.0f;
    uniform float screenWidth = 800.0;
    uniform float screenHeight = 600.0;

    uniform mat4 projection;

    void main()
    {
        // Create the random tangent space matrix
        vec2 randScale = vec2( screenWidth / 4.0, screenHeight / 4.0 );
        vec3 randDir = normalize( texture2D(RandTex, texCoord.xy * randScale).xyz );
        vec3 n = normalize( texture2D(NormalTex, texCoord).xyz );
        vec3 biTang = cross( n, randDir );
        if( length(biTang) < 0.0001 )  // If n and randDir are parallel, n is in x-y plane
            biTang = cross( n, vec3(0,0,1));
        biTang = normalize(biTang);
        vec3 tang = cross(biTang, n);
        mat3 toCamSpace = mat3(tang, biTang, n);

        float occlusionSum = 0.0;
        vec3 camPos = texture2D(PositionTex, texCoord).xyz;
        for( int i = 0; i < kernelSize; i++ ) {
            vec3 samplePos = camPos + Radius * (toCamSpace * SampleKernel[i]);

            // Project point
            vec4 p = projection * vec4(samplePos,1);
            p *= 1.0 / p.w;
            p.xyz = p.xyz * 0.5 + 0.5;

            // Access camera space z-coordinate at that point
            float surfaceZ = texture2D(PositionTex, p.xy).z;
            float zDist = surfaceZ - camPos.z;

            // Count points that ARE occluded
            if( zDist >= 0.0 && zDist <= Radius && surfaceZ > samplePos.z ) occlusionSum += 1.0;
        }

        float occ = occlusionSum / kernelSize;
        gl_FragData[0] = vec4(1.0 - occ);
    }
)";


const char* FragShaderSSAOBlur = R"(
    #version 120

    uniform sampler2D AoTex;

    uniform float screenWidth;
    uniform float screenHeight;

    void main()
    {
        ivec2 pix = ivec2( gl_FragCoord.xy );
        float sum = 0.0;
        for( int x = -1; x <= 2; ++x ) {
            for( int y = -1; y <= 2; y++ ) {
                sum += texture2D( AoTex, (pix + ivec2(x,y)) / vec2(screenWidth, screenHeight), 0).r;
            }
        }

        float ao = sum * (1.0 / 16.0);
        gl_FragData[0] = vec4(ao);
    }
)";

const char* FragShaderSSAOLighting = R"(
    #version 120

    varying vec2 texCoord;

    uniform vec3 lightColor;
    uniform vec3 lightAmbient;

    uniform bool ssaoActive;
    uniform bool edgesActive;
    uniform float screenWidth;
    uniform float screenHeight;
    uniform mat4 projection;

    // Two lights from directions fixed to the view (toward each light): a key light from above
    // and to the left, over the viewer's shoulder, and a weaker fill from the right and below,
    // so that faces turned away from the key still show. Faces turned differently get different
    // shades however near or far the view is, and a flat face seen straight on shows no glare
    // spot: the key light's highlight is faint and broad.
    const vec3 keyDir = vec3(-0.50, 0.65, 0.57);
    const vec3 fillDir = vec3(0.55, -0.35, 0.76);
    const float fillShare = 0.35;
    const float shine = 0.08;
    const float shineSpread = 16.0;

    // Or lit as the document's 3D view lights a plain material (see ViewLights)
    uniform bool viewLights;
    uniform vec3 viewHeadDir;
    uniform vec3 viewHead;
    uniform vec3 viewBackDir;
    uniform vec3 viewBack;
    uniform vec3 viewFillDir;
    uniform vec3 viewFill;
    uniform vec3 viewAmbient;

    uniform sampler2D ColorTex;
    uniform sampler2D PositionTex;
    uniform sampler2D NormalTex;
    uniform sampler2D AoTex;

    // Whether the surface ends toward offset: a silhouette, a crease over about 30 degrees, or a
    // step off this pixel's plane. Diagonal neighbors only, so the screen door reads as one surface.
    // Silhouettes and creases draw at any zoom; a step fades in as it grows from half a pixel
    // (pixel, in mm) to one, since a seam thinner than a pixel draws dashed.
    float edgeTo(vec3 pos, vec3 norm, vec2 offset, float pixel) {
        vec2 at = texCoord + offset / vec2(screenWidth, screenHeight);
        vec3 n = texture2D(NormalTex, at).xyz;
        if (dot(n, n) < 0.5) {
            return 1.0;
        }
        if (dot(norm, n) < 0.87) {
            return 1.0;
        }
        vec3 d = texture2D(PositionTex, at).xyz - pos;
        float off = abs(dot(d, norm));
        return off > 0.05 && off > 0.3 * length(d) ? smoothstep(0.5 * pixel, pixel, off) : 0.0;
    }

    vec3 ambAndDiffuse( vec3 pos, vec3 norm, vec3 diff, float ao ) {
        ao = pow(ao, 4);
        vec3 ambient = lightAmbient * diff * ao;
        vec3 key = normalize(keyDir);
        float lit = max(dot(key, norm), 0.0) + fillShare * max(dot(normalize(fillDir), norm), 0.0);
        // Blinn-Phong highlight, only where there is a surface (non-zero normal)
        float spec = 0.0;
        if (dot(norm, norm) > 0.5 && dot(key, norm) > 0.0) {
            // toward the camera: view Z when orthographic, else toward the eye
            vec3 toEye = projection[3][3] > 0.5 ? vec3(0.0, 0.0, 1.0) : normalize(-pos);
            vec3 h = normalize(key + toEye);
            spec = pow(max(dot(h, norm), 0.0), shineSpread);
        }
        return ambient + lightColor * diff * lit + lightColor * spec * shine;
    }

    vec3 viewLit( vec3 norm, vec3 diff, float ao ) {
        // no surface (no normal), such as toolpath lines over the background: the plain color
        if (dot(norm, norm) < 0.5) {
            return diff;
        }
        vec3 lit = viewHead * max(dot(viewHeadDir, norm), 0.0)
            + viewBack * max(dot(viewBackDir, norm), 0.0)
            + viewFill * max(dot(viewFillDir, norm), 0.0);
        return viewAmbient * pow(ao, 4) + diff * lit;
    }

    void main()
    {
        vec3 pos = texture2D( PositionTex, texCoord ).xyz;
        vec3 norm = texture2D( NormalTex, texCoord ).xyz;
        vec4 DiffColorA = texture2D(ColorTex, texCoord);
        vec3 diffColor = DiffColorA.rgb;
        float aoVal = ssaoActive ? texture2D( AoTex, texCoord).r : 1.0;

        vec3 col = viewLights ? viewLit(norm, diffColor, aoVal)
                              : pow(ambAndDiffuse(pos, norm, diffColor, aoVal), vec3(1.0/2.2));
        // outlines: darken by how many of the four diagonal neighbors lie across an edge
        if (edgesActive && dot(norm, norm) > 0.5) {
            // mm per pixel here
            float pixel = abs(2.0 * (projection[2][3] * pos.z + projection[3][3])
                              / (projection[1][1] * screenHeight));
            float edge = edgeTo(pos, norm, vec2(1.0, 1.0), pixel) + edgeTo(pos, norm, vec2(-1.0, 1.0), pixel)
                + edgeTo(pos, norm, vec2(1.0, -1.0), pixel) + edgeTo(pos, norm, vec2(-1.0, -1.0), pixel);
            col = mix(col, col * 0.35, edge * 0.25);
        }

        gl_FragColor = vec4( col, DiffColorA.a );
    }
)";

// FXAA, compact form of Timothy Lottes' FXAA (NVIDIA, public domain): blends along sharp
// brightness steps
const char* FragShaderFxaa = R"(
    #version 120

    varying vec2 texCoord;

    uniform sampler2D ColorTex;
    uniform float screenWidth;
    uniform float screenHeight;

    const float reduceMin = 1.0 / 128.0;
    const float reduceMul = 1.0 / 8.0;
    // how far along an edge it blends, in pixels
    const float spanMax = 8.0;

    vec3 at(vec2 offset) {
        return texture2D(ColorTex, texCoord + offset).rgb;
    }

    void main()
    {
        vec2 px = vec2(1.0 / screenWidth, 1.0 / screenHeight);
        vec3 luma = vec3(0.299, 0.587, 0.114);
        float nw = dot(at(vec2(-1.0, -1.0) * px), luma);
        float ne = dot(at(vec2(1.0, -1.0) * px), luma);
        float sw = dot(at(vec2(-1.0, 1.0) * px), luma);
        float se = dot(at(vec2(1.0, 1.0) * px), luma);
        vec3 rgbM = at(vec2(0.0));
        float m = dot(rgbM, luma);
        float lo = min(m, min(min(nw, ne), min(sw, se)));
        float hi = max(m, max(max(nw, ne), max(sw, se)));
        // no sharp step: leave the pixel as it is
        if (hi - lo < max(0.0625, hi * 0.166)) {
            gl_FragColor = vec4(rgbM, 1.0);
            return;
        }

        // along the edge
        vec2 dir = vec2(-((nw + ne) - (sw + se)), (nw + sw) - (ne + se));
        float reduce = max((nw + ne + sw + se) * (0.25 * reduceMul), reduceMin);
        float scale = 1.0 / (min(abs(dir.x), abs(dir.y)) + reduce);
        dir = clamp(dir * scale, vec2(-spanMax), vec2(spanMax)) * px;

        vec3 a = 0.5 * (at(dir * (1.0 / 3.0 - 0.5)) + at(dir * (2.0 / 3.0 - 0.5)));
        vec3 b = a * 0.5 + 0.25 * (at(dir * -0.5) + at(dir * 0.5));
        float lb = dot(b, luma);
        // keep a touch of the pixel so edges stay crisp
        gl_FragColor = vec4(mix(rgbM, lb < lo || lb > hi ? a : b, 0.75), 1.0);
    }
)";

const char* VertShader3DLine = R"(
    #version 120

    layout(location = 0) attribute vec3 aPosition;
    layout(location = 1) attribute float aIndex;

    varying float Index;

    uniform mat4 view;
    uniform mat4 projection;

    void main(void)
    {
        gl_Position = projection * view * vec4(aPosition, 1.0);
        Index = aIndex;
    }
)";

const char* FragShader3DLine = R"(
    #version 120

    varying float Index;

    uniform vec4 objectColorAlpha;
    uniform vec3 objectColor;
    uniform int curSegment;

    void main()
    {
        if (Index > curSegment) gl_FragColor = objectColorAlpha;
        else gl_FragColor = vec4(objectColor, objectColorAlpha.a);
    }
)";

}  // namespace CAMSimulator
