# 太阳系模拟项目架构文档

## 1. 项目综述

本项目是一个基于OpenGL的太阳系模拟程序，实现了具有真实物理运动、层级变换系统和动态阴影的太阳系场景。项目采用面向对象设计，具有清晰的架构层次和模块化结构。

### 1.1 核心类及其作用

#### 1.1.1 TransformNode类

- **作用**：变换节点基类，实现3D空间变换（平移、旋转、缩放）
- **功能**：
  - 管理局部和全局变换矩阵
  - 实现父子层级关系
  - 使用脏标记模式优化矩阵更新
- **关键方法**：
  - `addChild()`、`removeChild()`：管理父子关系
  - `getGlobalTransform()`：获取全局变换矩阵
  - `updateTransform()`：更新变换矩阵

#### 1.1.2 SceneObject类

- **作用**：场景对象基类，继承自TransformNode
- **功能**：
  - 关联几何网格（TriMesh）和纹理
  - 实现渲染方法
- **关键方法**：
  - `render()`：渲染方法
  - `setTriMesh()`：设置几何网格

#### 1.1.3 CelestialObject类

- **作用**：天体对象类，继承自SceneObject
- **功能**：
  - 实现天体的自转和公转运动
  - 管理轨道参数（半径、速度、轴向）
- **关键方法**：
  - `update()`：更新天体运动状态
  - `setOrbitRadius()`、`setOrbitSpeed()`：设置轨道参数

#### 1.1.4 HierarchyManager类

- **作用**：层级管理器，管理整个场景的层级结构
- **功能**：
  - 管理根级对象
  - 统一更新和渲染整个层级
  - 支持深度渲染（用于阴影）
- **关键方法**：
  - `update()`：更新整个层级
  - `render()`：渲染整个层级
  - `renderForDepth()`：深度渲染

#### 1.1.5 ShadowMap类

- **作用**：阴影映射系统
- **功能**：
  - 管理阴影贴图和帧缓冲
  - 生成光源空间变换矩阵
  - 实现深度渲染和阴影计算
- **关键方法**：
  - `init()`：初始化阴影贴图
  - `getLightSpaceMatrix()`：获取光源空间矩阵
  - `bindForDepthRendering()`：绑定深度渲染

#### 1.1.6 MeshPainter类

- **作用**：网格绘制器
- **功能**：
  - 管理OpenGL对象（VAO、VBO、着色器程序）
  - 实现网格渲染
  - 管理纹理加载
- **关键方法**：
  - `addMesh()`：添加网格
  - `drawMeshes()`：绘制所有网格
  - `drawMeshesForDepth()`：深度渲染

#### 1.1.7 Camera类

- **作用**：相机系统
- **功能**：
  - 管理相机位置和视角
  - 生成视图和投影矩阵
  - 处理相机控制
- **关键方法**：
  - `getViewMatrix()`：获取视图矩阵
  - `getProjectionMatrix()`：获取投影矩阵
  - `keyboard()`：处理键盘输入

#### 1.1.8 TriMesh类

- **作用**：三角网格类
- **功能**：
  - 存储几何数据（顶点、法线、纹理坐标）
  - 生成基本几何体（球体、圆柱体等）
  - 管理材质属性
- **关键方法**：
  - `generateSphere()`：生成球体
  - `generateCylinder()`：生成圆柱体
  - `getModelMatrix()`：获取模型矩阵

## 2. 虚拟场景概况

### 2.1 场景组成

虚拟场景模拟了太阳系，包含以下天体：

- 太阳（中心光源）
- 八大行星：水星、金星、地球、火星、木星、土星、天王星、海王星
- 地球的卫星：月球
- 月球上的探测器

### 2.2 场景层级结构

``` plaintext
太阳 (根节点)
├── 水星
├── 金星
├── 地球
│   └── 月球
│       └── 探测器
├── 火星
├── 木星
├── 土星
│   └── 土星环
├── 天王星
└── 海王星
```

### 2.3 材质和纹理

- 每个天体都有独特的纹理贴图（如2k_earth_daymap.jpg、2k_sun.jpg等）
- 材质属性包括环境光、漫反射、镜面反射和高光系数

## 3. 公转自转系统（层级建模）实现

### 3.1 层级变换系统

层级变换系统是实现天体运动的核心，通过父子关系实现相对运动：

```cpp
// 在main.cpp中构建层级关系
sun->addChild(earth);  // 地球围绕太阳
earth->addChild(moon); // 月球围绕地球
```

### 3.2 变换矩阵计算

TransformNode类使用脏标记模式优化矩阵计算：

```cpp
void TransformNode::updateTransform() {
    if (localTransformDirty) {
        // 计算局部变换矩阵
        localTransform = glm::translate(glm::mat4(1.0f), position) *
                         glm::rotate(glm::mat4(1.0f), glm::radians(rotation.y), glm::vec3(0, 1, 0)) *
                         glm::rotate(glm::mat4(1.0f), glm::radians(rotation.x), glm::vec3(1, 0, 0)) *
                         glm::rotate(glm::mat4(1.0f), glm::radians(rotation.z), glm::vec3(0, 0, 1)) *
                         glm::scale(glm::mat4(1.0f), scale);
        localTransformDirty = false;
        globalTransformDirty = true;
    }
    
    if (globalTransformDirty) {
        // 计算全局变换矩阵
        if (parent) {
            globalTransform = parent->getGlobalTransform() * localTransform;
        } else {
            globalTransform = localTransform;
        }
        globalTransformDirty = false;
    }
}
```

### 3.3 天体运动更新

CelestialObject类实现自转和公转：

```cpp
void CelestialObject::update(float deltaTime) {
    // 更新自转
    glm::vec3 currentRotation = getRotation();
    currentRotation.y += rotationSpeed * g_rotation_speed_base * deltaTime;
    setRotation(currentRotation);

    // 更新公转
    if (orbitRadius > 0.0f && getParent() != nullptr) {
        orbitAngle += orbitSpeed * g_revolution_speed_base * deltaTime;
        glm::vec3 orbitPosition;
        orbitPosition.x = orbitRadius * cos(orbitAngle);
        orbitPosition.z = orbitRadius * sin(orbitAngle);
        setPosition(orbitPosition);
    }
    
    updateTransform();
    
    // 更新子节点
    for (auto& child : getChildren()) {
        auto celestialChild = std::dynamic_pointer_cast<CelestialObject>(child);
        if (celestialChild) {
            celestialChild->update(deltaTime);
        }
    }
}
```

### 3.4 全局参数控制

项目定义了三个全局参数控制运动速度：

- `g_rotation_speed_base`：自转速度基值
- `g_revolution_speed_base`：公转速度基值
- `g_size_scale_base`：天体大小基值

## 4. 相机系统实现

### 4.1 相机参数

Camera类使用球坐标系统管理相机位置：

```cpp
// 相机位置参数
float radius = 2.0;        // 距离目标点的距离
float rotateAngle = 0.0;   // 水平旋转角度
float upAngle = 0.0;       // 垂直旋转角度
```

### 4.2 视图矩阵生成

相机位置根据球坐标系统计算：

```cpp
void Camera::updateCamera() {
    // 根据球坐标计算相机位置
    eye.x = radius * cos(glm::radians(rotateAngle)) * cos(glm::radians(upAngle));
    eye.y = radius * sin(glm::radians(upAngle));
    eye.z = radius * sin(glm::radians(rotateAngle)) * cos(glm::radians(upAngle));
    eye += at; // 加上目标点偏移
    
    viewMatrix = glm::lookAt(eye, at, up);
}
```

### 4.3 相机控制

支持键盘和鼠标控制：

- WASD：相机平移
- 空格：重置相机参数
- U/I/O：调整旋转角度、仰角、相机距离

## 5. 渲染流程

### 5.1 两趟渲染概述

项目采用两趟渲染实现阴影映射：

1. **第一趟**：从光源视角生成深度贴图
2. **第二趟**：从相机视角进行正常渲染，使用深度贴图计算阴影

### 5.2 第一趟：深度渲染

#### 5.2.1 深度渲染流程

```cpp
// 第一趟：从光源视角渲染深度图（不包括太阳）
shadowMap->bindForDepthRendering();
glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);

// 渲染除太阳外的所有天体到深度贴图
hierarchyManager->renderForDepth(painter, lightSpaceMatrix);

shadowMap->unbind();
```

#### 5.2.2 深度着色器

```glsl
// depth_vshader.glsl
void main()
{
    gl_Position = lightSpaceMatrix * model * vec4(vPosition, 1.0);
}

// depth_fshader.glsl
void main()
{
    FragColor = vec4(1.0);
}
```

### 5.3 第二趟：正常渲染

#### 5.3.1 正常渲染流程

```cpp
// 第二趟：正常渲染场景，使用阴影贴图
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);

// 获取光源空间变换矩阵用于阴影计算
glm::mat4 lightSpaceMatrix = shadowMap->getLightSpaceMatrix(cameraPosition);

// 传递阴影贴图给着色器
glActiveTexture(GL_TEXTURE1);
glBindTexture(GL_TEXTURE_2D, shadowMap->getDepthTexture());

// 渲染场景
hierarchyManager->render(painter, light, camera, lightSpaceMatrix);
```

### 5.4 阴影计算实现

#### 5.4.1 片元着色器中的阴影计算

```glsl
float ShadowCalculation(vec4 fragPosLightSpace)
{
    // 透视除法
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    // 将坐标从[-1,1]转换到[0,1]
    projCoords = projCoords * 0.5 + 0.5;

    float currentDepth = projCoords.z;
    float bias = 0.0005;

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
    
    // PCF采样
    for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;

    // 检查片段是否在光空间视锥体外
    if(projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || 
       projCoords.y < 0.0 || projCoords.y > 1.0) {
        shadow = 0.0;
    }

    return shadow;
}
```

#### 5.4.2 阴影应用

```glsl
void main()
{
    // 计算阴影（如果不是太阳）
    float shadow = 0.0;
    if (!isSun) {
        shadow = ShadowCalculation(fragPosLightSpace);
    }

    // 应用阴影效果
    vec3 result = texColor.rgb * (1.0 - shadow * 0.5);
    fColor = vec4(result, texColor.a);
}
```

### 5.5 阴影映射关键技术

1. **光源空间变换**：将世界坐标转换到光源视角
2. **深度比较**：比较片段深度与深度贴图中的深度值
3. **PCF技术**：使用多个采样点平滑阴影边缘
4. **深度偏移**：防止阴影痤疮（shadow acne）
5. **视锥体检查**：确保片段在光源视锥体内

通过这种两趟渲染流程，项目成功实现了动态阴影效果，增强了场景的真实感。

## 6. 键盘交互

### 6.1 窗口控制

- ESC：退出程序
- H：显示帮助信息

### 6.2 相机控制

- 空格：重置相机参数
- U：增加旋转角度
- I：增加仰角
- O：增加相机距离
- W：相机向前移动
- S：相机向后移动
- A：相机向左移动
- D：相机向右移动

### 6.3 仿真参数控制

- R：增加自转速度基值
- T：减少自转速度基值
- V：增加公转速度基值
- B：减少公转速度基值
- S（大写）：增加天体大小基值
- s（小写）：减少天体大小基值
- Q：显示控制帮助和当前参数值

### 6.4 探测器控制

- Z：探测器绕X轴旋转
- X：探测器绕Y轴旋转
- C：探测器绕Z轴旋转

### 6.5 地球控制

- J：地球绕X轴旋转
- K：地球绕Y轴旋转
- L：地球绕Z轴旋转
