#include "Angel.h"
#include "TriMesh.h"
#include "Camera.h"
#include "MeshPainter.h"
#include "TransformNode.h"
#include "SceneObject.h"
#include "CelestialObject.h"
#include "HierarchyManager.h"
#include "ShadowMap.h"

#include <vector>
#include <string>
#include <memory>

int WIDTH = 600;
int HEIGHT = 600;

int mainWindow;

Camera* camera = new Camera();
Light* light = new Light();
MeshPainter *painter = new MeshPainter();

// 层级管理器
std::unique_ptr<HierarchyManager> hierarchyManager = std::make_unique<HierarchyManager>();

// 阴影映射器
std::unique_ptr<ShadowMap> shadowMap = std::make_unique<ShadowMap>();

// 探测器对象
std::shared_ptr<CelestialObject> detector;

// 地球对象
std::shared_ptr<CelestialObject> earth;

// 这个用来回收和删除我们创建的物体对象
std::vector<TriMesh *> meshList;

void init()
{
	std::string vshader, fshader;
	// 读取着色器并使用
	vshader = "shaders/vshader.glsl";
	fshader = "shaders/fshader.glsl";



	// 设置光源位置（点光源在原点）
	light->setTranslation(glm::vec3(0.0, 0.0, 0.0)); // 太阳在原点
	light->setAmbient(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 环境光
	light->setDiffuse(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 漫反射
	light->setSpecular(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 镜面反射
	light->setAttenuation(1.0, 0.045, 0.0075); // 点光源需要衰减系数
	// 移除方向光设置，因为我们使用点光源


	openGLObject mesh_object;

	// 生成球体并应用太阳纹理
	TriMesh *sun_mesh = new TriMesh();
	sun_mesh->generateSphere(50, 1.0); // 50个分割，半1.0
	sun_mesh->setTranslation(glm::vec3(0.0, 0.0, 0.0)); // 放在原点
	sun_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	sun_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	sun_mesh->setAmbient(glm::vec4(0.2, 0.2, 0.2, 1.0)); // 环境光
	sun_mesh->setDiffuse(glm::vec4(0.7, 0.7, 0.7, 1.0)); // 漫反射
	sun_mesh->setSpecular(glm::vec4(0.2, 0.2, 0.2, 1.0)); // 镜面反射
	sun_mesh->setShininess(1.0); //高光系数
	painter->addMesh(sun_mesh, "mesh_sun", "./assets/2k_sun.jpg", vshader, fshader); 	// 指定太阳纹理与着色器

	// 创建太阳的场景对象
	auto sun = std::make_shared<CelestialObject>(glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	sun->setTriMesh(sun_mesh);
	sun->setRotationSpeed(0.2f); // 太阳自转
	sun->setRotationAxis(glm::vec3(0.0f, 1.0f, 0.0f)); // 太阳自转轴
	meshList.push_back(sun_mesh);

	// 生成水星
	TriMesh *mercury_mesh = new TriMesh();
	mercury_mesh->generateSphere(30, 0.1); // 半径较小
	mercury_mesh->setTranslation(glm::vec3(2.0, 0.0, 0.0)); // 绕太阳公转轨道（相对于父节点的偏移）
	mercury_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	mercury_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	mercury_mesh->setAmbient(glm::vec4(0.18, 0.15, 0.12, 1.0)); // 水星颜色偏暗灰色
	mercury_mesh->setDiffuse(glm::vec4(0.5, 0.45, 0.4, 1.0));
	mercury_mesh->setSpecular(glm::vec4(0.1, 0.1, 0.1, 1.0));
	mercury_mesh->setShininess(10.0);
	painter->addMesh(mercury_mesh, "mesh_mercury", "./assets/2k_mercury.jpg", vshader, fshader);

	auto mercury = std::make_shared<CelestialObject>(glm::vec3(2.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	mercury->setTriMesh(mercury_mesh);
	mercury->setRotationSpeed(1.0f); // 水星自转
	mercury->setRotationAxis(glm::vec3(0.0f, 1.0f, 0.0f)); // 水星自转轴
	mercury->setOrbitRadius(2.0f); // 水星公转半径
	mercury->setOrbitSpeed(0.8f); // 水星公转速度
	sun->addChild(mercury); // 水星围绕太阳
	meshList.push_back(mercury_mesh);

	// 生成金星
	TriMesh *venus_mesh = new TriMesh();
	venus_mesh->generateSphere(30, 0.15); // 比水星稍大
	venus_mesh->setTranslation(glm::vec3(2.5, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	venus_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	venus_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	venus_mesh->setAmbient(glm::vec4(0.6, 0.5, 0.3, 1.0)); // 金星偏黄
	venus_mesh->setDiffuse(glm::vec4(0.8, 0.7, 0.5, 1.0));
	venus_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	venus_mesh->setShininess(20.0);
	painter->addMesh(venus_mesh, "mesh_venus", "./assets/2k_venus_surface.jpg", vshader, fshader);

	auto venus = std::make_shared<CelestialObject>(glm::vec3(2.5, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	venus->setTriMesh(venus_mesh);
	venus->setRotationSpeed(0.8f); // 金星自转
	venus->setRotationAxis(glm::vec3(0.0f, -1.0f, 0.0f)); // 金星自转轴（逆向自转）
	venus->setOrbitRadius(2.5f); // 金星公转半径
	venus->setOrbitSpeed(0.6f); // 金星公转速度
	sun->addChild(venus); // 金星围绕太阳
	meshList.push_back(venus_mesh);

	// 生成地球
	TriMesh *earth_mesh = new TriMesh();
	earth_mesh->generateSphere(30, 0.18); // 稍大一些
	earth_mesh->setTranslation(glm::vec3(3.0, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	earth_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	earth_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	earth_mesh->setAmbient(glm::vec4(0.1, 0.2, 0.3, 1.0)); // 地球偏蓝绿色
	earth_mesh->setDiffuse(glm::vec4(0.2, 0.5, 0.7, 1.0));
	earth_mesh->setSpecular(glm::vec4(0.2, 0.2, 0.2, 1.0));
	earth_mesh->setShininess(30.0);
	painter->addMesh(earth_mesh, "mesh_earth", "./assets/2k_earth_daymap.jpg", vshader, fshader);

	earth = std::make_shared<CelestialObject>(glm::vec3(3.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	earth->setTriMesh(earth_mesh);
	earth->setRotationSpeed(1.0f); // 地球自转
	earth->setRotationAxis(glm::vec3(0.0f, 0.985f, 0.174f)); // 地球自转轴（约23.4度倾斜）
	earth->setOrbitRadius(3.0f); // 地球公转半径
	earth->setOrbitSpeed(0.5f); // 地球公转速度
	sun->addChild(earth); // 地球围绕太阳
	meshList.push_back(earth_mesh);

	// 生成月球
	TriMesh *moon_mesh = new TriMesh();
	moon_mesh->generateSphere(20, 0.05); // 月球较小
	moon_mesh->setTranslation(glm::vec3(0.3, 0.0, 0.0)); // 相对于地球的位置（相对于父节点的偏移）
	moon_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	moon_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	moon_mesh->setAmbient(glm::vec4(0.4, 0.4, 0.4, 1.0)); // 月球偏灰色
	moon_mesh->setDiffuse(glm::vec4(0.7, 0.7, 0.7, 1.0));
	moon_mesh->setSpecular(glm::vec4(0.1, 0.1, 0.1, 1.0));
	moon_mesh->setShininess(5.0);
	painter->addMesh(moon_mesh, "mesh_moon", "./assets/2k_moon.jpg", vshader, fshader);

	auto moon = std::make_shared<CelestialObject>(glm::vec3(0.3, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	moon->setTriMesh(moon_mesh);
	moon->setRotationSpeed(1.0f); // 月球自转
	moon->setRotationAxis(glm::vec3(0.0f, 0.985f, 0.174f)); // 月球自转轴（近似跟随地球）
	moon->setOrbitRadius(0.3f); // 月球绕地球公转半径
	moon->setOrbitSpeed(1.5f); // 月球绕地球公转速度
	earth->addChild(moon); // 月球围绕地球
	meshList.push_back(moon_mesh);

	// 生成月球探测器（圆柱形）
	TriMesh *detector_mesh = new TriMesh();
	detector_mesh->generateCylinder(20, 0.02, 0.04); // 20个分割，半径0.02，高度0.04
	detector_mesh->setTranslation(glm::vec3(0.08, 0.0, 0.0)); // 相对于月球的位置（相对于父节点的偏移）
	detector_mesh->setRotation(glm::vec3(0.0, 0.0, 0.0));
	detector_mesh->setScale(glm::vec3(0.5 * g_size_scale_base, 0.5 * g_size_scale_base, 0.5 * g_size_scale_base)); // 使用全局大小缩放基值
	detector_mesh->setAmbient(glm::vec4(0.8, 0.8, 0.8, 1.0)); // 探测器颜色偏银色
	detector_mesh->setDiffuse(glm::vec4(0.9, 0.9, 0.9, 1.0));
	detector_mesh->setSpecular(glm::vec4(0.5, 0.5, 0.5, 1.0));
	detector_mesh->setShininess(30.0);
	painter->addMesh(detector_mesh, "mesh_detector", "./assets/cylinder10.jpg", vshader, fshader);

	detector = std::make_shared<CelestialObject>(glm::vec3(0.08, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.5 * g_size_scale_base, 0.5 * g_size_scale_base, 0.5 * g_size_scale_base)); // 使用全局大小缩放基值
	detector->setTriMesh(detector_mesh);
	detector->setRotationSpeed(0.0f); // 初始自转速度为0
	detector->setRotationAxis(glm::vec3(1.0f, 0.0f, 0.0f)); // X轴为默认旋转轴
	moon->addChild(detector); // 探测器围绕月球
	meshList.push_back(detector_mesh);

	// 生成火星
	TriMesh *mars_mesh = new TriMesh();
	mars_mesh->generateSphere(30, 0.14); // 稍小于地球
	mars_mesh->setTranslation(glm::vec3(3.5, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	mars_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	mars_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	mars_mesh->setAmbient(glm::vec4(0.6, 0.3, 0.2, 1.0)); // 火星偏红
	mars_mesh->setDiffuse(glm::vec4(0.8, 0.4, 0.3, 1.0));
	mars_mesh->setSpecular(glm::vec4(0.2, 0.1, 0.1, 1.0));
	mars_mesh->setShininess(25.0);
	painter->addMesh(mars_mesh, "mesh_mars", "./assets/2k_mars.jpg", vshader, fshader);

	auto mars = std::make_shared<CelestialObject>(glm::vec3(3.5, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	mars->setTriMesh(mars_mesh);
	mars->setRotationSpeed(0.9f); // 火星自转
	mars->setRotationAxis(glm::vec3(0.0f, 0.985f, 0.174f)); // 火星自转轴（约25度倾斜）
	mars->setOrbitRadius(3.5f); // 火星公转半径
	mars->setOrbitSpeed(0.4f); // 火星公转速度
	sun->addChild(mars); // 火星围绕太阳
	meshList.push_back(mars_mesh);

	// 生成木星
	TriMesh *jupiter_mesh = new TriMesh();
	jupiter_mesh->generateSphere(40, 0.35); // 比较大
	jupiter_mesh->setTranslation(glm::vec3(4.0, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	jupiter_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	jupiter_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	jupiter_mesh->setAmbient(glm::vec4(0.6, 0.5, 0.4, 1.0)); // 木星偏黄棕色
	jupiter_mesh->setDiffuse(glm::vec4(0.8, 0.7, 0.6, 1.0));
	jupiter_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	jupiter_mesh->setShininess(15.0);
	painter->addMesh(jupiter_mesh, "mesh_jupiter", "./assets/2k_jupiter.jpg", vshader, fshader);

	auto jupiter = std::make_shared<CelestialObject>(glm::vec3(4.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	jupiter->setTriMesh(jupiter_mesh);
	jupiter->setRotationSpeed(1.5f); // 木星自转（较快）
	jupiter->setRotationAxis(glm::vec3(0.0f, 0.996f, 0.087f)); // 木星自转轴（约5度倾斜）
	jupiter->setOrbitRadius(4.0f); // 木星公转半径
	jupiter->setOrbitSpeed(0.3f); // 木星公转速度
	sun->addChild(jupiter); // 木星围绕太阳
	meshList.push_back(jupiter_mesh);

	// 生成土星
	TriMesh *saturn_mesh = new TriMesh();
	saturn_mesh->generateSphere(35, 0.3); // 大小适中
	saturn_mesh->setTranslation(glm::vec3(4.5, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	saturn_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	saturn_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	saturn_mesh->setAmbient(glm::vec4(0.7, 0.6, 0.5, 1.0)); // 土星偏金黄色
	saturn_mesh->setDiffuse(glm::vec4(0.9, 0.8, 0.7, 1.0));
	saturn_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	saturn_mesh->setShininess(20.0);
	painter->addMesh(saturn_mesh, "mesh_saturn", "./assets/2k_saturn.jpg", vshader, fshader);

	auto saturn = std::make_shared<CelestialObject>(glm::vec3(4.5, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	saturn->setTriMesh(saturn_mesh);
	saturn->setRotationSpeed(1.4f); // 土星自转
	saturn->setRotationAxis(glm::vec3(0.0f, 0.866f, 0.5f)); // 土星自转轴（约27度倾斜）
	saturn->setOrbitRadius(4.5f); // 土星公转半径
	saturn->setOrbitSpeed(0.15f); // 土星公转速度
	sun->addChild(saturn); // 土星围绕太阳
	meshList.push_back(saturn_mesh);

	// 生成土星环
	TriMesh *saturn_ring_mesh = new TriMesh();
	saturn_ring_mesh->generateRing(60, 0.35, 0.50); // 60个分割，内半径0.4，外半径0.7
	saturn_ring_mesh->setTranslation(glm::vec3(0.0, 0.0, 0.0)); // 相对于土星的位置（相对于父节点的偏移）
	saturn_ring_mesh->setRotation(glm::vec3(70.0, 0.0, 0.0));
	saturn_ring_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	saturn_ring_mesh->setAmbient(glm::vec4(0.7, 0.6, 0.5, 1.0)); // 与土星相似的颜色
	saturn_ring_mesh->setDiffuse(glm::vec4(0.9, 0.8, 0.7, 1.0));
	saturn_ring_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	saturn_ring_mesh->setShininess(20.0);
	painter->addMesh(saturn_ring_mesh, "mesh_saturn_ring", "./assets/2k_saturn_ring_alpha.png", vshader, fshader);

	auto saturn_ring = std::make_shared<CelestialObject>(glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	saturn_ring->setTriMesh(saturn_ring_mesh);
	saturn_ring->setRotationSpeed(1.6f); // 土星环自转
	saturn_ring->setRotationAxis(glm::vec3(0.0f, 0.866f, 0.5f)); // 土星环自转轴（与土星相同）
	// 土星环不需要公转，因为它已经作为土星的子节点，会跟随土星运动
	saturn->addChild(saturn_ring); // 土星环围绕土星
	meshList.push_back(saturn_ring_mesh);

	// 生成天王星
	TriMesh *uranus_mesh = new TriMesh();
	uranus_mesh->generateSphere(30, 0.22); // 中等大小
	uranus_mesh->setTranslation(glm::vec3(5.0, 0.0, 0.0)); // 更远的轨道（相对于父节点的偏移）
	uranus_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	uranus_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	uranus_mesh->setAmbient(glm::vec4(0.5, 0.7, 0.8, 1.0)); // 天王星偏蓝绿色
	uranus_mesh->setDiffuse(glm::vec4(0.7, 0.9, 1.0, 1.0));
	uranus_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	uranus_mesh->setShininess(35.0);
	painter->addMesh(uranus_mesh, "mesh_uranus", "./assets/2k_uranus.jpg", vshader, fshader);

	auto uranus = std::make_shared<CelestialObject>(glm::vec3(5.0, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	uranus->setTriMesh(uranus_mesh);
	uranus->setRotationSpeed(1.1f); // 天王星自转
	uranus->setRotationAxis(glm::vec3(0.0f, -0.174f, 0.985f)); // 天王星自转轴（约98度倾斜，几乎是横躺）
	uranus->setOrbitRadius(5.0f); // 天王星公转半径
	uranus->setOrbitSpeed(0.1f); // 天王星公转速度
	sun->addChild(uranus); // 天王星围绕太阳
	meshList.push_back(uranus_mesh);

	// 生成海王星
	TriMesh *neptune_mesh = new TriMesh();
	neptune_mesh->generateSphere(30, 0.22); // 与天王星大小相似
	neptune_mesh->setTranslation(glm::vec3(5.5, 0.0, 0.0)); // 最远的轨道（相对于父节点的偏移）
	neptune_mesh->setRotation(glm::vec3(90.0, 0.0, 0.0));
	neptune_mesh->setScale(glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	neptune_mesh->setAmbient(glm::vec4(0.2, 0.4, 0.8, 1.0)); // 海王星深蓝色
	neptune_mesh->setDiffuse(glm::vec4(0.4, 0.6, 1.0, 1.0));
	neptune_mesh->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	neptune_mesh->setShininess(40.0);
	painter->addMesh(neptune_mesh, "mesh_neptune", "./assets/2k_neptune.jpg", vshader, fshader);

	auto neptune = std::make_shared<CelestialObject>(glm::vec3(5.5, 0.0, 0.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(1.0 * g_size_scale_base, 1.0 * g_size_scale_base, 1.0 * g_size_scale_base)); // 使用全局大小缩放基值
	neptune->setTriMesh(neptune_mesh);
	neptune->setRotationSpeed(1.0f); // 海王星自转
	neptune->setRotationAxis(glm::vec3(0.0f, 0.996f, 0.087f)); // 海王星自转轴（约28度倾斜）
	neptune->setOrbitRadius(5.5f); // 海王星公转半径
	neptune->setOrbitSpeed(0.08f); // 海王星公转速度
	sun->addChild(neptune); // 海王星围绕太阳
	meshList.push_back(neptune_mesh);

	// 将太阳添加到层级管理器（作为根对象）
	hierarchyManager->addRootObject(sun);

    // 初始化阴影映射器
    shadowMap->init(2048, 2048); // 2048x2048分辨率的阴影贴图
    // 太阳始终在原点，所以光源位置总是原点
    shadowMap->setLightPosition(glm::vec3(0.0f, 0.0f, 0.0f)); // 太阳位置作为光源

	// glClearColor(1.0, 0.0, 0.0, 1.0);
	glClearColor(0.0, 0.0, 0.0, 1.0);
}


void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// 更新层级管理器中的所有对象
	if (hierarchyManager) {
		hierarchyManager->update(0.01f); // 使用小的时间步长
	}

	// 第一趟：从光源视角渲染深度图（不包括太阳）
	if (shadowMap) {
		// 获取相机位置并转换为vec3
		glm::vec3 cameraPosition = glm::vec3(camera->eye);
		// 获取光源空间变换矩阵，根据相机位置动态调整观察方向
		glm::mat4 lightSpaceMatrix = shadowMap->getLightSpaceMatrix(cameraPosition);

		// 绑定阴影贴图进行深度渲染
		shadowMap->bindForDepthRendering();

		// 设置深度测试
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);

		// 渲染除太阳外的所有天体到深度贴图
		if (hierarchyManager) {
			hierarchyManager->renderForDepth(painter, lightSpaceMatrix);
		} else {
			painter->drawMeshesForDepth(light, lightSpaceMatrix);
		}

		// 解绑帧缓冲
		shadowMap->bindForShadowCalculation();
	}

	// 第二趟：正常渲染场景，使用阴影贴图
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// 启用深度测试
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	// 获取光源空间变换矩阵用于阴影计算
	// 使用与深度渲染相同的相机位置参数，确保两个阶段的矩阵一致
	glm::vec3 cameraPosition = glm::vec3(camera->eye);
	glm::mat4 lightSpaceMatrix = shadowMap->getLightSpaceMatrix(cameraPosition);

	// 传递阴影贴图给着色器
	glActiveTexture(GL_TEXTURE1); // 使用纹理单元1
	glBindTexture(GL_TEXTURE_2D, shadowMap->getDepthTexture());

	// 使用层级管理器渲染场景
	if (hierarchyManager) {
		hierarchyManager->render(painter, light, camera, lightSpaceMatrix);
	} else {
		painter->drawMeshes(light, camera);
	}
}


void printHelp()
{
	// std::cout << "================================================" << std::endl;
	// std::cout << "Use mouse to controll the light position (drag)." << std::endl;
	// std::cout << "================================================" << std::endl << std::endl;

	std::cout << "Keyboard Usage" << std::endl;
	std::cout <<
		"[Window]" << std::endl <<
		"ESC:		Exit" << std::endl <<
		"h:		Print help message" << std::endl <<

		std::endl <<
		"[Camera]" << std::endl <<
		"SPACE:		Reset camera parameters" << std::endl <<
		"u/U:		Increase/Decrease the rotate angle" << std::endl <<
		"i/I:		Increase/Decrease the up angle" << std::endl <<
		"o/O:		Increase/Decrease the camera radius" << std::endl <<
		"W:		Move camera forward" << std::endl <<
		"S:		Move camera backward" << std::endl <<
		"A:		Move camera left" << std::endl <<
		"D:		Move camera right" << std::endl <<

		std::endl <<
		"[Detector Control]" << std::endl <<
		"Z:		Rotate detector around X-axis" << std::endl <<
		"X:		Rotate detector around Y-axis" << std::endl <<
		"C:		Rotate detector around Z-axis" << std::endl <<
		std::endl <<
		"[Earth Control]" << std::endl <<
		"J:		Rotate Earth around X-axis" << std::endl <<
		"K:		Rotate Earth around Y-axis" << std::endl <<
		"L:		Rotate Earth around Z-axis" << std::endl << std::endl;

}

// 键盘响应函数
void printControlHelp()
{
    std::cout << "\n================================================" << std::endl;
    std::cout << "Control Solar System Simulation" << std::endl;
    std::cout << "================================================" << std::endl;
    std::cout << "[Simulation Speed]" << std::endl;
    std::cout << "R: Increase rotation speed base" << std::endl;
    std::cout << "r: Decrease rotation speed base" << std::endl;
    std::cout << "V: Increase revolution speed base" << std::endl;
    std::cout << "v: Decrease revolution speed base" << std::endl;
    std::cout << "[Size Control]" << std::endl;
    std::cout << "S: Increase size scale base" << std::endl;
    std::cout << "s: Decrease size scale base" << std::endl;
    std::cout << "[Current Values]" << std::endl;
    std::cout << "Rotation Speed Base: " << g_rotation_speed_base << std::endl;
    std::cout << "Revolution Speed Base: " << g_revolution_speed_base << std::endl;
    std::cout << "Size Scale Base: " << g_size_scale_base << std::endl;
    std::cout << "================================================" << std::endl << std::endl;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	float tmp;
	glm::vec4 ambient;
	if (action == GLFW_PRESS || action == GLFW_REPEAT) {
		switch (key)
		{
		case GLFW_KEY_ESCAPE: exit(EXIT_SUCCESS); break;
		case GLFW_KEY_H: printHelp(); break;
		case GLFW_KEY_Q: printControlHelp(); break;
		case GLFW_KEY_R: // 增加自转速度基值
			g_rotation_speed_base += 0.1f;
			// std::cout << "Rotation Speed Base increased to: " << g_rotation_speed_base << std::endl;
			break;
		case GLFW_KEY_T: // 减少自转速度基值 (使用T键因为r是小写)
			if (g_rotation_speed_base > 0.1f) g_rotation_speed_base -= 0.1f;
			// std::cout << "Rotation Speed Base decreased to: " << g_rotation_speed_base << std::endl;
			break;
		case GLFW_KEY_V: // 增加公转速度基值
			g_revolution_speed_base += 0.1f;
			// std::cout << "Revolution Speed Base increased to: " << g_revolution_speed_base << std::endl;
			break;
		case GLFW_KEY_B: // 减少公转速度基值
			if (g_revolution_speed_base > 0.1f) g_revolution_speed_base -= 0.1f;
			// std::cout << "Revolution Speed Base decreased to: " << g_revolution_speed_base << std::endl;
			break;
		case GLFW_KEY_Z: // 探测器绕X轴旋转
			if (detector) {
				detector->addRotation(glm::vec3(10.0f, 0.0f, 0.0f)); // 立即增加X轴旋转
				// std::cout << "Detector rotated around X-axis" << std::endl;
			}
			break;
		case GLFW_KEY_X: // 探测器绕Y轴旋转
			if (detector) {
				detector->addRotation(glm::vec3(0.0f, 10.0f, 0.0f)); // 立即增加Y轴旋转
				// std::cout << "Detector rotated around Y-axis" << std::endl;
			}
			break;
		case GLFW_KEY_C: // 探测器绕Z轴旋转
			if (detector) {
				detector->addRotation(glm::vec3(0.0f, 0.0f, 10.0f)); // 立即增加Z轴旋转
				// std::cout << "Detector rotated around Z-axis" << std::endl;
			}
			break;
		case GLFW_KEY_J: // 地球绕X轴旋转
			if (earth) {
				earth->addRotation(glm::vec3(0.1f, 0.0f, 0.0f)); // 立即增加X轴旋转
				// std::cout << "Earth rotated around X-axis" << std::endl;
			}
			break;
		case GLFW_KEY_K: // 地球绕Y轴旋转
			if (earth) {
				earth->addRotation(glm::vec3(0.0f, 0.1f, 0.0f)); // 立即增加Y轴旋转
				// std::cout << "Earth rotated around Y-axis" << std::endl;
			}
			break;
		case GLFW_KEY_L: // 地球绕Z轴旋转
			if (earth) {
				earth->addRotation(glm::vec3(0.0f, 0.0f, 0.1f)); // 立即增加Z轴旋转
				// std::cout << "Earth rotated around Z-axis" << std::endl;
			}
			break;
		default:
			camera->keyboard(key, action, mode);
			break;
		}
	}
}

// 重新设置窗口
void reshape(GLsizei w, GLsizei h)
{
	glViewport(0, 0, w, h);
}

void cleanData() {
	// 释放内存

	delete camera;
	camera = NULL;

	delete light;
	light = NULL;

	painter->cleanMeshes();

	delete painter;
	painter = NULL;

	// 释放阴影映射器
	shadowMap.reset();

	for (int i=0; i<meshList.size(); i++) {
		delete meshList[i];
	}
	meshList.clear();
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main(int argc, char **argv)
{
	// 初始化GLFW库，必须是应用程序调用的第一个GLFW函数
	glfwInit();

	// 配置GLFW
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	// 配置窗口属性
	GLFWwindow* window = glfwCreateWindow(600, 600, u8"2023152017_朱启荣_期末大作业", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetKeyCallback(window, key_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// 调用任何OpenGL的函数之前初始化GLAD
	// ---------------------------------------
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// Init mesh, shaders, buffer
	init();
	// 输出帮助信息
	printHelp();
	// 启用深度测试
	glEnable(GL_DEPTH_TEST);
	// 启用混合以支持透明度
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	while (!glfwWindowShouldClose(window))
	{
		display();
		//reshape();

		// 交换颜色缓冲 以及 检查有没有触发什么事件（比如键盘输入、鼠标移动等）
		// -------------------------------------------------------------------------------
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	cleanData();


	return 0;
}

// 每当窗口改变大小，GLFW会调用这个函数并填充相应的参数供你处理。
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow * window, int width, int height)
{
	// make sure the viewport matches the new window dimensions; note that width and
	// height will be significantly larger than specified on retina displays.
	glViewport(0, 0, width, height);
}
