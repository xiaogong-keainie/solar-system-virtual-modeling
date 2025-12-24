#ifndef TRANSFORM_NODE_H
#define TRANSFORM_NODE_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>

class TransformNode {
public:
    TransformNode();
    TransformNode(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale);
    virtual ~TransformNode();

    // 设置局部变换
    void setPosition(const glm::vec3& position);
    void setRotation(const glm::vec3& rotation);
    void setScale(const glm::vec3& scale);

    // 获取局部变换
    glm::vec3 getPosition() const { return position; }
    glm::vec3 getRotation() const { return rotation; }
    glm::vec3 getScale() const { return scale; }

    // 获取变换矩阵
    glm::mat4 getLocalTransform() const;
    glm::mat4 getGlobalTransform() const;

    // 层级管理
    void addChild(std::shared_ptr<TransformNode> child);
    void removeChild(std::shared_ptr<TransformNode> child);
    void removeAllChildren();
    const std::vector<std::shared_ptr<TransformNode>>& getChildren() const { return children; }

    // 设置父节点（通常由 addChild 自动处理）
    void setParent(TransformNode* parent) { this->parent = parent; }
    TransformNode* getParent() const { return parent; }

    // 更新变换矩阵
    void updateTransform();

protected:
    glm::vec3 position;
    glm::vec3 rotation;  // 欧拉角 (x, y, z) in radians
    glm::vec3 scale;

    glm::mat4 localTransform;
    glm::mat4 globalTransform;

    TransformNode* parent;
    std::vector<std::shared_ptr<TransformNode>> children;

    mutable bool localTransformDirty;
    mutable bool globalTransformDirty;
};

#endif // TRANSFORM_NODE_H