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

void Shader::UpdateModelTexSlots(int positionSlot, int normalSlot)
{
    if (mModelPositionPos >= 0) {
        glUniform1i(mModelPositionPos, positionSlot);
    }
    if (mModelNormalPos >= 0) {
        glUniform1i(mModelNormalPos, normalSlot);
    }
}

void Shader::UpdateModelCheck(const vec3& finishedColor, const vec3& collisionColor, float tolerance)
{
    if (mFinishedColorPos >= 0) {
        glUniform3fv(mFinishedColorPos, 1, finishedColor);
    }
    if (mCollisionColorPos >= 0) {
        glUniform3fv(mCollisionColorPos, 1, collisionColor);
    }
    if (mTolerancePos >= 0) {
        glUniform1f(mTolerancePos, tolerance);
    }
}

void Shader::UpdateCollisionPass(bool collision)
{
    if (mCollisionPassPos >= 0) {
        glUniform1i(mCollisionPassPos, collision);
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
    mModelPositionPos = glGetUniformLocation(shaderId, "ModelPositionTex");
    mModelNormalPos = glGetUniformLocation(shaderId, "ModelNormalTex");
    mFinishedColorPos = glGetUniformLocation(shaderId, "finishedColor");
    mCollisionColorPos = glGetUniformLocation(shaderId, "collisionColor");
    mTolerancePos = glGetUniformLocation(shaderId, "tolerance");
    mCollisionPassPos = glGetUniformLocation(shaderId, "collisionPass");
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

    uniform sampler2D ColorTex;
    uniform sampler2D PositionTex;
    uniform sampler2D NormalTex;
    uniform sampler2D AoTex;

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

    void main()
    {
        vec3 pos = texture2D( PositionTex, texCoord ).xyz;
        vec3 norm = texture2D( NormalTex, texCoord ).xyz;
        vec4 DiffColorA = texture2D(ColorTex, texCoord);
        vec3 diffColor = DiffColorA.rgb;
        float aoVal = ssaoActive ? texture2D( AoTex, texCoord).r : 1.0;

        vec3 col = ambAndDiffuse(pos, norm, diffColor, aoVal);
        col = pow(col, vec3(1.0/2.2));

        gl_FragColor = vec4( col, DiffColorA.a );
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

// Colors the stock where it lies on the model surface or, in the collision pass, where it lies
// inside the model. Positions and normals are in view space, in mm.
const char* FragShaderModelCheck = R"(
    #version 120

    varying vec2 texCoord;

    uniform sampler2D PositionTex;
    uniform sampler2D NormalTex;
    uniform sampler2D ModelPositionTex;
    uniform sampler2D ModelNormalTex;

    uniform vec3 finishedColor;
    uniform vec3 collisionColor;
    uniform float tolerance;
    uniform bool collisionPass;

    void main()
    {
        vec3 stockNormal = texture2D(NormalTex, texCoord).xyz;
        if (dot(stockNormal, stockNormal) < 0.25) discard;  // no stock here

        // distance to the nearest model surface along its normal; the distance along the view
        // ray is bounded too, as it grows without limit when the ray grazes that surface
        bool finished = false;
        vec3 modelNormal = texture2D(ModelNormalTex, texCoord).xyz;
        if (dot(modelNormal, modelNormal) > 0.25) {
            vec3 d = texture2D(PositionTex, texCoord).xyz
                - texture2D(ModelPositionTex, texCoord).xyz;
            finished = abs(dot(d, modelNormal)) <= tolerance && length(d) <= 10.0 * tolerance;
        }
        if (finished == collisionPass) discard;
        gl_FragColor = vec4(collisionPass ? collisionColor : finishedColor, 1.0);
    }
)";

}  // namespace CAMSimulator
