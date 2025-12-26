#include "include/ShadowMap.h"
#include <iostream>

ShadowMap::ShadowMap() : fbo(0), depthTexture(0), rbo(0), width(0), height(0) {
    lightPosition = glm::vec3(0.0f, 0.0f, 0.0f); // 默认光源位置为原点（太阳中心）
}

ShadowMap::~ShadowMap() {
    // 清理资源
    if (fbo != 0) {
        glDeleteFramebuffers(1, &fbo);
    }
    if (depthTexture != 0) {
        glDeleteTextures(1, &depthTexture);
    }
    if (rbo != 0) {
        glDeleteRenderbuffers(1, &rbo);
    }
}

void ShadowMap::init(int width, int height) {
    this->width = width;
    this->height = height;

    // 生成帧缓冲对象
    glGenFramebuffers(1, &fbo);

    // 生成深度纹理
    glGenTextures(1, &depthTexture);
    glBindTexture(GL_TEXTURE_2D, depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
                 width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // 绑定帧缓冲
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    // 将深度纹理附加到帧缓冲的深度附件点
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);
    // 不需要颜色附件，所以禁用绘制和读取
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    // 检查帧缓冲是否完整
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "ERROR::ShadowMap: Framebuffer not complete!" << std::endl;
    }

    // 解绑帧缓冲
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowMap::bindForDepthRendering() {
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, width, height);
    // 清除深度缓冲
    glClear(GL_DEPTH_BUFFER_BIT);
}

void ShadowMap::bindForShadowCalculation() {
    // 解绑帧缓冲，切换回默认帧缓冲
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // 恢复视口
    glViewport(0, 0, 600, 600); // 使用默认窗口尺寸，实际应用中应从窗口获取
}

void ShadowMap::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

glm::mat4 ShadowMap::getLightSpaceMatrix() {
    // 默认使用沿z轴正方向的观察方向
    return getLightSpaceMatrix(glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::mat4 ShadowMap::getLightSpaceMatrix(const glm::vec3& cameraPosition) {
    // 太阳是位于原点的点光源，我们需要从太阳位置生成透视投影矩阵
    float near_plane = 0.1f;
    float far_plane = 100.0f; // 增加远平面距离，确保所有天体都能被捕获
    float fov = 120.0f; // 增加视野角度，覆盖更广阔的区域
    float aspect = 1.0f; // 宽高比

    // 使用透视投影，模拟从太阳位置观察场景（点光源效果）
    glm::mat4 lightProjection = glm::perspective(glm::radians(fov), aspect, near_plane, far_plane);

    // 光源位置在太阳位置（原点）
    glm::vec3 lightPos = getLightPosition(); // (0,0,0)

    // 对于点光源阴影，我们需要从光源位置看向相机位置，这样可以确保相机当前观察的区域能够被阴影贴图覆盖
    glm::vec3 target = cameraPosition - lightPos;
    if (glm::length(target) < 0.0001f) {
        target = glm::vec3(0.0f, 0.0f, 1.0f); // 避免除零错误
    } else {
        target = glm::normalize(target); // 归一化方向向量
    }

    // 确保up向量与target向量不共线
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    if (glm::abs(glm::dot(target, up)) > 0.9999f) {
        up = glm::vec3(1.0f, 0.0f, 0.0f); // 如果target接近up方向，使用另一个up向量
    }

    // 创建从光源位置看向相机位置的视图矩阵
    glm::mat4 lightView = glm::lookAt(lightPos, lightPos + target, up);

    // 计算光源空间变换矩阵
    lightSpaceMatrix = lightProjection * lightView;
    return lightSpaceMatrix;
}