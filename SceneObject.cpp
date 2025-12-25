#include "include/SceneObject.h"
#include <memory>
#include <iostream>
#include <cmath>

SceneObject::SceneObject()
    : TransformNode()
    , triMesh(nullptr)
    , textureID(0)
{
}

SceneObject::SceneObject(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale)
    : TransformNode(position, rotation, scale)
    , triMesh(nullptr)
    , textureID(0)
{
}

SceneObject::~SceneObject() {
    // 注意：不删除 triMesh，因为它由其他地方管理
}

void SceneObject::render(MeshPainter* painter, Light* light, Camera* camera) {
    std::cout << "SceneObject::render() called - triMesh: " << (triMesh ? "exists" : "null")
              << ", painter: " << (painter ? "exists" : "null") << std::endl;

    if (triMesh && painter) {
        // 获取全局变换矩阵
        glm::mat4 globalTransform = getGlobalTransform();

        std::cout << "Global transform matrix:" << std::endl;
        std::cout << globalTransform[0][0] << " " << globalTransform[0][1] << " " << globalTransform[0][2] << " " << globalTransform[0][3] << std::endl;
        std::cout << globalTransform[1][0] << " " << globalTransform[1][1] << " " << globalTransform[1][2] << " " << globalTransform[1][3] << std::endl;
        std::cout << globalTransform[2][0] << " " << globalTransform[2][1] << " " << globalTransform[2][2] << " " << globalTransform[2][3] << std::endl;
        std::cout << globalTransform[3][0] << " " << globalTransform[3][1] << " " << globalTransform[3][2] << " " << globalTransform[3][3] << std::endl;

        // 直接设置TriMesh的变换参数
        // 从变换矩阵中提取平移、旋转和缩放部分
        glm::vec3 translation = glm::vec3(globalTransform[3][0], globalTransform[3][1], globalTransform[3][2]);

        // 提取缩放（通过计算基向量的长度）
        glm::vec3 scale = glm::vec3(
            glm::length(glm::vec3(globalTransform[0])),
            glm::length(glm::vec3(globalTransform[1])),
            glm::length(glm::vec3(globalTransform[2]))
        );

        // 提取旋转（从变换矩阵中提取旋转部分）
        glm::mat3 rotationMat(
            glm::vec3(globalTransform[0]) / scale.x,
            glm::vec3(globalTransform[1]) / scale.y,
            glm::vec3(globalTransform[2]) / scale.z
        );

        // 将旋转矩阵转换为欧拉角（近似）
        float pitch = asinf(-rotationMat[1][2]);
        float yaw, roll;
        if (cosf(pitch) > 1e-6) {
            yaw = atan2f(rotationMat[0][2], rotationMat[2][2]);
            roll = atan2f(rotationMat[1][0], rotationMat[1][1]);
        } else {
            yaw = 0.0f; // 或其他合适的值
            roll = atan2f(-rotationMat[0][1], rotationMat[0][0]);
        }

        glm::vec3 rotation = glm::vec3(pitch, yaw, roll);

        // 设置TriMesh的变换参数
        triMesh->setTranslation(translation);
        triMesh->setRotation(glm::degrees(rotation)); // 转换为度数
        triMesh->setScale(scale);

        std::cout << "Setting translation to: " << translation.x << ", " << translation.y << ", " << translation.z << std::endl;
        std::cout << "Setting rotation to: " << glm::degrees(rotation.x) << ", " << glm::degrees(rotation.y) << ", " << glm::degrees(rotation.z) << std::endl;
        std::cout << "Setting scale to: " << scale.x << ", " << scale.y << ", " << scale.z << std::endl;

        // 从MeshPainter获取对应的openGLObject
        // 需要根据triMesh查找对应的openGLObject
        auto meshNames = painter->getMeshNames();
        auto meshes = painter->getMeshes();
        auto openglObjects = painter->getOpenGLObj();

        for(size_t i = 0; i < meshes.size(); ++i) {
            if(meshes[i] == triMesh && i < openglObjects.size()) {
                std::cout << "Found matching mesh, drawing..." << std::endl;
                painter->drawMesh(triMesh, openglObjects[i], light, camera);
                break;
            }
        }
    } else {
        std::cout << "Either triMesh or painter is null" << std::endl;
    }

    // 递归渲染子节点
    std::cout << "Rendering " << getChildren().size() << " children" << std::endl;
    for (auto& child : getChildren()) {
        auto sceneChild = std::dynamic_pointer_cast<SceneObject>(child);
        if (sceneChild) {
            std::cout << "Rendering child node" << std::endl;
            sceneChild->render(painter, light, camera);
        }
    }
}

void SceneObject::update(float deltaTime) {
    // 基础的更新逻辑，子类可以重写以实现自转或公转
    // 例如：行星自转、公转等
    // 这里可以实现一些基本的旋转逻辑
}