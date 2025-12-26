#ifndef SHADOW_MAP_H
#define SHADOW_MAP_H

#include "Angel.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class ShadowMap {
public:
    ShadowMap();
    ~ShadowMap();

    // 初始化阴影贴图
    void init(int width = 2048, int height = 2048);

    // 绑定阴影贴图进行深度渲染
    void bindForDepthRendering();

    // 绑定阴影贴图进行阴影计算
    void bindForShadowCalculation();

    // 生成阴影变换矩阵（从光源视角的视图投影矩阵）
    glm::mat4 getLightSpaceMatrix();
    // 生成阴影变换矩阵（从光源视角的视图投影矩阵，根据相机位置动态调整观察方向）
    glm::mat4 getLightSpaceMatrix(const glm::vec3& cameraPosition);

    // 获取深度贴图纹理ID
    GLuint getDepthTexture() const { return depthTexture; }

    // 获取阴影贴图尺寸
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    // 设置光源位置
    void setLightPosition(const glm::vec3& position) { lightPosition = position; }

    // 获取光源位置
    glm::vec3 getLightPosition() const { return lightPosition; }

    // 解绑帧缓冲
    void unbind();

private:
    GLuint fbo;           // 帧缓冲对象
    GLuint depthTexture;  // 深度纹理
    GLuint rbo;           // 渲染缓冲对象（可选）
    int width, height;    // 阴影贴图尺寸
    glm::vec3 lightPosition; // 光源位置（太阳中心）
    glm::mat4 lightSpaceMatrix; // 光源空间变换矩阵
};

#endif // SHADOW_MAP_H