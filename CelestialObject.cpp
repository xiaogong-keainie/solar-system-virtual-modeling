#define GLM_ENABLE_EXPERIMENTAL
#include "include/CelestialObject.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>

// 定义全局参数控制变量
float g_rotation_speed_base = 1.0f;      // 自转速度基值
float g_revolution_speed_base = 1.0f;    // 公转速度基值
float g_size_scale_base = 1.0f;          // 天体大小基值

CelestialObject::CelestialObject()
    : SceneObject()
    , rotationSpeed(0.5f)
    , rotationAxis(0.0f, 1.0f, 0.0f)  // 默认绕Y轴自转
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
    , rotationAxis(0.0f, 1.0f, 0.0f)  // 默认绕Y轴自转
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
    // 使用全局基值调整自转速度
    float adjustedRotationSpeed = rotationSpeed * g_rotation_speed_base;

    // 更新自转
    glm::vec3 currentRotation = getRotation();

    // 根据旋转轴更新相应的旋转角度
    currentRotation.x += rotationAxis.x * adjustedRotationSpeed * deltaTime;
    currentRotation.y += rotationAxis.y * adjustedRotationSpeed * deltaTime;
    currentRotation.z += rotationAxis.z * adjustedRotationSpeed * deltaTime;

    // 将角度限制在0-360度范围内，避免浮点数累积误差
    currentRotation.x = fmodf(currentRotation.x, 360.0f);
    currentRotation.y = fmodf(currentRotation.y, 360.0f);
    currentRotation.z = fmodf(currentRotation.z, 360.0f);
    setRotation(currentRotation);

    // 使用全局基值调整公转速度
    float adjustedOrbitSpeed = orbitSpeed * g_revolution_speed_base;

    // 如果有公转半径，执行公转
    if (orbitRadius > 0.0f && getParent() != nullptr) {
        orbitAngle += adjustedOrbitSpeed * deltaTime;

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

void CelestialObject::addRotation(const glm::vec3& rotationDelta) {
    glm::vec3 currentRotation = getRotation();
    currentRotation += rotationDelta;

    // 将角度限制在0-360度范围内，避免浮点数累积误差
    currentRotation.x = fmodf(currentRotation.x, 360.0f);
    currentRotation.y = fmodf(currentRotation.y, 360.0f);
    currentRotation.z = fmodf(currentRotation.z, 360.0f);

    setRotation(currentRotation);
}