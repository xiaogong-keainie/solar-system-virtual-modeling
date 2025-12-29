#ifndef CELESTIAL_OBJECT_H
#define CELESTIAL_OBJECT_H

#include "SceneObject.h"
#include <glm/glm.hpp>

// 全局参数控制变量
extern float g_rotation_speed_base;      // 自转速度基值
extern float g_revolution_speed_base;    // 公转速度基值
extern float g_size_scale_base;          // 天体大小基值

class CelestialObject : public SceneObject {
public:
    CelestialObject();
    CelestialObject(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale);
    virtual ~CelestialObject();

    // 设置自转和公转参数
    void setRotationSpeed(float speed) { rotationSpeed = speed; }
    float getRotationSpeed() const { return rotationSpeed; }

    void setOrbitRadius(float radius) { orbitRadius = radius; }
    float getOrbitRadius() const { return orbitRadius; }

    void setOrbitSpeed(float speed) { orbitSpeed = speed; }
    float getOrbitSpeed() const { return orbitSpeed; }

    void setOrbitAxis(const glm::vec3& axis) { orbitAxis = axis; }
    glm::vec3 getOrbitAxis() const { return orbitAxis; }

    void setRotationAxis(const glm::vec3& axis) { rotationAxis = axis; }
    glm::vec3 getRotationAxis() const { return rotationAxis; }

    // 更新方法 - 实现自转和公转
    virtual void update(float deltaTime) override;

    // 用于直接设置旋转的额外方法
    void addRotation(const glm::vec3& rotationDelta);

protected:
    float rotationSpeed;    // 自转速度
    glm::vec3 rotationAxis; // 自转轴
    float orbitRadius;      // 公转半径
    float orbitSpeed;       // 公转速度
    glm::vec3 orbitAxis;    // 公转轴
    float orbitAngle;       // 当前公转角度

    glm::vec3 initialPosition; // 初始位置（轨道中心相对于父节点的偏移）
};

#endif // CELESTIAL_OBJECT_H