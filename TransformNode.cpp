#include "include/TransformNode.h"
#include <algorithm>
#include <iostream>

TransformNode::TransformNode()
    : position(0.0f, 0.0f, 0.0f)
    , rotation(0.0f, 0.0f, 0.0f)
    , scale(1.0f, 1.0f, 1.0f)
    , parent(nullptr)
    , localTransformDirty(true)
    , globalTransformDirty(true)
{
    localTransform = glm::mat4(1.0f);
    globalTransform = glm::mat4(1.0f);
    // std::cout << "TransformNode created with default values" << std::endl;
}

TransformNode::TransformNode(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale)
    : position(position)
    , rotation(rotation)
    , scale(scale)
    , parent(nullptr)
    , localTransformDirty(true)
    , globalTransformDirty(true)
{
    localTransform = glm::mat4(1.0f);
    globalTransform = glm::mat4(1.0f);
    // std::cout << "TransformNode created with position: " << position.x << ", " << position.y << ", " << position.z << std::endl;
}

TransformNode::~TransformNode() {
    // std::cout << "TransformNode destroyed" << std::endl;
    removeAllChildren();
}

void TransformNode::setPosition(const glm::vec3& position) {
    this->position = position;
    // std::cout << "setPosition: " << position.x << ", " << position.y << ", " << position.z << std::endl;
    localTransformDirty = true;
    globalTransformDirty = true;
}

void TransformNode::setRotation(const glm::vec3& rotation) {
    this->rotation = rotation;
    // std::cout << "setRotation: " << rotation.x << ", " << rotation.y << ", " << rotation.z << std::endl;
    localTransformDirty = true;
    globalTransformDirty = true;
}

void TransformNode::setScale(const glm::vec3& scale) {
    this->scale = scale;
    // std::cout << "setScale: " << scale.x << ", " << scale.y << ", " << scale.z << std::endl;
    localTransformDirty = true;
    globalTransformDirty = true;
}

glm::mat4 TransformNode::getLocalTransform() const {
    if (localTransformDirty) {
        // std::cout << "Recalculating local transform" << std::endl;
        // 重新计算局部变换矩阵
        const_cast<TransformNode*>(this)->localTransform = glm::mat4(1.0f);
        const_cast<TransformNode*>(this)->localTransform = glm::translate(localTransform, position);
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.x, glm::vec3(1.0f, 0.0f, 0.0f)); // X轴旋转
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.y, glm::vec3(0.0f, 1.0f, 0.0f)); // Y轴旋转
        const_cast<TransformNode*>(this)->localTransform = glm::rotate(localTransform, rotation.z, glm::vec3(0.0f, 0.0f, 1.0f)); // Z轴旋转
        const_cast<TransformNode*>(this)->localTransform = glm::scale(localTransform, scale);
        const_cast<TransformNode*>(this)->localTransformDirty = false;
    }
    return localTransform;
}

glm::mat4 TransformNode::getGlobalTransform() const {
    if (globalTransformDirty) {
        // std::cout << "Recalculating global transform" << std::endl;
        glm::mat4 local = getLocalTransform();

        if (parent) {
            // std::cout << "Has parent, multiplying with parent's global transform" << std::endl;
            const_cast<TransformNode*>(this)->globalTransform = parent->getGlobalTransform() * local;
        } else {
            // std::cout << "No parent, using local transform as global" << std::endl;
            const_cast<TransformNode*>(this)->globalTransform = local;
        }

        const_cast<TransformNode*>(this)->globalTransformDirty = false;
    }
    return globalTransform;
}

void TransformNode::addChild(std::shared_ptr<TransformNode> child) {
    if (child) {
        // std::cout << "Adding child to node" << std::endl;
        child->setParent(this);
        children.push_back(child);
        globalTransformDirty = true;
    }
}

void TransformNode::removeChild(std::shared_ptr<TransformNode> child) {
    if (child) {
        auto it = std::find(children.begin(), children.end(), child);
        if (it != children.end()) {
            child->setParent(nullptr);
            children.erase(it);
            globalTransformDirty = true;
        }
    }
}

void TransformNode::removeAllChildren() {
    for (auto& child : children) {
        child->setParent(nullptr);
    }
    children.clear();
    globalTransformDirty = true;
}

void TransformNode::updateTransform() {
    // 标记变换矩阵为脏，以便下次获取时重新计算
    localTransformDirty = true;
    globalTransformDirty = true;

    // 递归更新所有子节点
    for (auto& child : children) {
        child->updateTransform();
    }
}