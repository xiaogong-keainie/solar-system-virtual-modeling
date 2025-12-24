#define GLM_ENABLE_EXPERIMENTAL
#include "include/CelestialObject.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>

CelestialObject::CelestialObject()
    : SceneObject()
    , rotationSpeed(0.5f)
    , orbitRadius(0.0f)
    , orbitSpeed(0.0f)
    , orbitAxis(0.0f, 1.0f, 0.0f)  // 默认绕Y轴公转
    , orbitAngle(0.0f)
    , initialPosition(0.0f, 0.0f, 0.0f)
{
    // 保存初始位置
    initialPosition = getPosition();
}

CelestialObject::CelestialObject(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale)
    : SceneObject(position, rotation, scale)
    , rotationSpeed(0.5f)
    , orbitRadius(0.0f)
    , orbitSpeed(0.0f)
    , orbitAxis(0.0f, 1.0f, 0.0f)  // 默认绕Y轴公转
    , orbitAngle(0.0f)
    , initialPosition(0.0f, 0.0f, 0.0f)
{
    // 保存初始位置
    initialPosition = position;
}

CelestialObject::~CelestialObject() {
}

void CelestialObject::update(float deltaTime) {
    // 更新自转
    glm::vec3 currentRotation = getRotation();
    currentRotation.y += rotationSpeed * deltaTime;
    setRotation(currentRotation);

    // 如果有公转半径，执行公转
    if (orbitRadius > 0.0f && getParent() != nullptr) {
        orbitAngle += orbitSpeed * deltaTime;

        // 计算公转位置（围绕父节点的原点公转）
        glm::vec3 orbitPosition;
        orbitPosition.x = orbitRadius * cos(orbitAngle);
        orbitPosition.z = orbitRadius * sin(orbitAngle);
        orbitPosition.y = 0.0f; // 公转轨道在XZ平面上

        setPosition(orbitPosition);
    }

    // 更新变换矩阵
    updateTransform();

    // 更新子节点
    for (auto& child : getChildren()) {
        auto celestialChild = std::dynamic_pointer_cast<CelestialObject>(child);
        if (celestialChild) {
            celestialChild->update(deltaTime);
        }
    }
}