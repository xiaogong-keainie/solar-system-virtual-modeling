#include "Angel.h"
#include "TriMesh.h"
#include "Camera.h"
#include "MeshPainter.h"

#include <vector>
#include <string>

int WIDTH = 600;
int HEIGHT = 600;

int mainWindow;

Camera* camera = new Camera();
Light* light = new Light();
MeshPainter *painter = new MeshPainter();

// 这个用来回收和删除我们创建的物体对象
std::vector<TriMesh *> meshList;

void init()
{
	std::string vshader, fshader;
	// 读取着色器并使用
	vshader = "shaders/vshader.glsl";
	fshader = "shaders/fshader.glsl";



	// 设置光源位置
	light->setTranslation(glm::vec3(0.0, 0.0, 2.0));
	light->setAmbient(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 环境光
	light->setDiffuse(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 漫反射
	light->setSpecular(glm::vec4(1.0, 1.0, 1.0, 1.0)); // 镜面反射
	light->setAttenuation(1.0, 0.045, 0.0075); // 衰减系数


	openGLObject mesh_object;

	// 生成球体并应用太阳纹理
	TriMesh *sun = new TriMesh();
	sun->generateSphere(50, 1.0); // 50个分割，半1.0
	sun->setTranslation(glm::vec3(0.0, 0.0, 0.0)); // 放在原点
	sun->setRotation(glm::vec3(0.0, 0.0, 0.0));
	sun->setScale(glm::vec3(1.0, 1.0, 1.0));
	sun->setAmbient(glm::vec4(0.2, 0.2, 0.2, 1.0)); // 环境光
	sun->setDiffuse(glm::vec4(0.7, 0.7, 0.7, 1.0)); // 漫反射
	sun->setSpecular(glm::vec4(0.2, 0.2, 0.2, 1.0)); // 镜面反射
	sun->setShininess(1.0); //高光系数
	painter->addMesh(sun, "mesh_sun", "./assets/2k_sun.jpg", vshader, fshader); 	// 指定太阳纹理与着色器
	meshList.push_back(sun);

	// 生成水星
	TriMesh *mercury = new TriMesh();
	mercury->generateSphere(30, 0.1); // 半径较小
	mercury->setTranslation(glm::vec3(2.0, 0.0, 0.0)); // 绕太阳公转轨道
	mercury->setRotation(glm::vec3(0.0, 0.0, 0.0));
	mercury->setScale(glm::vec3(1.0, 1.0, 1.0));
	mercury->setAmbient(glm::vec4(0.18, 0.15, 0.12, 1.0)); // 水星颜色偏暗灰色
	mercury->setDiffuse(glm::vec4(0.5, 0.45, 0.4, 1.0));
	mercury->setSpecular(glm::vec4(0.1, 0.1, 0.1, 1.0));
	mercury->setShininess(10.0);
	painter->addMesh(mercury, "mesh_mercury", "./assets/2k_mercury.jpg", vshader, fshader);
	meshList.push_back(mercury);

	// 生成金星
	TriMesh *venus = new TriMesh();
	venus->generateSphere(30, 0.15); // 比水星稍大
	venus->setTranslation(glm::vec3(2.5, 0.0, 0.0)); // 更远的轨道
	venus->setRotation(glm::vec3(0.0, 0.0, 0.0));
	venus->setScale(glm::vec3(1.0, 1.0, 1.0));
	venus->setAmbient(glm::vec4(0.6, 0.5, 0.3, 1.0)); // 金星偏黄
	venus->setDiffuse(glm::vec4(0.8, 0.7, 0.5, 1.0));
	venus->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	venus->setShininess(20.0);
	painter->addMesh(venus, "mesh_venus", "./assets/2k_venus_surface.jpg", vshader, fshader);
	meshList.push_back(venus);

	// 生成地球
	TriMesh *earth = new TriMesh();
	earth->generateSphere(30, 0.18); // 稍大一些
	earth->setTranslation(glm::vec3(3.0, 0.0, 0.0)); // 更远的轨道
	earth->setRotation(glm::vec3(0.0, 0.0, 0.0));
	earth->setScale(glm::vec3(1.0, 1.0, 1.0));
	earth->setAmbient(glm::vec4(0.1, 0.2, 0.3, 1.0)); // 地球偏蓝绿色
	earth->setDiffuse(glm::vec4(0.2, 0.5, 0.7, 1.0));
	earth->setSpecular(glm::vec4(0.2, 0.2, 0.2, 1.0));
	earth->setShininess(30.0);
	painter->addMesh(earth, "mesh_earth", "./assets/2k_earth_daymap.jpg", vshader, fshader);
	meshList.push_back(earth);

	// 生成月球
	TriMesh *moon = new TriMesh();
	moon->generateSphere(20, 0.05); // 月球较小
	moon->setTranslation(glm::vec3(3.3, 0.0, 0.0)); // 在地球附近轨道
	moon->setRotation(glm::vec3(0.0, 0.0, 0.0));
	moon->setScale(glm::vec3(1.0, 1.0, 1.0));
	moon->setAmbient(glm::vec4(0.4, 0.4, 0.4, 1.0)); // 月球偏灰色
	moon->setDiffuse(glm::vec4(0.7, 0.7, 0.7, 1.0));
	moon->setSpecular(glm::vec4(0.1, 0.1, 0.1, 1.0));
	moon->setShininess(5.0);
	painter->addMesh(moon, "mesh_moon", "./assets/2k_moon.jpg", vshader, fshader);
	meshList.push_back(moon);

	// 生成火星
	TriMesh *mars = new TriMesh();
	mars->generateSphere(30, 0.14); // 稍小于地球
	mars->setTranslation(glm::vec3(3.5, 0.0, 0.0)); // 更远的轨道
	mars->setRotation(glm::vec3(0.0, 0.0, 0.0));
	mars->setScale(glm::vec3(1.0, 1.0, 1.0));
	mars->setAmbient(glm::vec4(0.6, 0.3, 0.2, 1.0)); // 火星偏红
	mars->setDiffuse(glm::vec4(0.8, 0.4, 0.3, 1.0));
	mars->setSpecular(glm::vec4(0.2, 0.1, 0.1, 1.0));
	mars->setShininess(25.0);
	painter->addMesh(mars, "mesh_mars", "./assets/2k_mars.jpg", vshader, fshader);
	meshList.push_back(mars);

	// 生成木星
	TriMesh *jupiter = new TriMesh();
	jupiter->generateSphere(40, 0.35); // 比较大
	jupiter->setTranslation(glm::vec3(4.0, 0.0, 0.0)); // 更远的轨道
	jupiter->setRotation(glm::vec3(0.0, 0.0, 0.0));
	jupiter->setScale(glm::vec3(1.0, 1.0, 1.0));
	jupiter->setAmbient(glm::vec4(0.6, 0.5, 0.4, 1.0)); // 木星偏黄棕色
	jupiter->setDiffuse(glm::vec4(0.8, 0.7, 0.6, 1.0));
	jupiter->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	jupiter->setShininess(15.0);
	painter->addMesh(jupiter, "mesh_jupiter", "./assets/2k_jupiter.jpg", vshader, fshader);
	meshList.push_back(jupiter);

	// 生成土星
	TriMesh *saturn = new TriMesh();
	saturn->generateSphere(35, 0.3); // 大小适中
	saturn->setTranslation(glm::vec3(4.5, 0.0, 0.0)); // 更远的轨道
	saturn->setRotation(glm::vec3(0.0, 0.0, 0.0));
	saturn->setScale(glm::vec3(1.0, 1.0, 1.0));
	saturn->setAmbient(glm::vec4(0.7, 0.6, 0.5, 1.0)); // 土星偏金黄色
	saturn->setDiffuse(glm::vec4(0.9, 0.8, 0.7, 1.0));
	saturn->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	saturn->setShininess(20.0);
	painter->addMesh(saturn, "mesh_saturn", "./assets/2k_saturn.jpg", vshader, fshader);
	meshList.push_back(saturn);

	// 生成土星环
	TriMesh *saturn_ring = new TriMesh();
	saturn_ring->generateRing(60, 0.35, 0.45); // 60个分割，内半径0.4，外半径0.7
	saturn_ring->setTranslation(glm::vec3(4.5, 0.0, 0.0)); // 与土星相同位置
	saturn_ring->setRotation(glm::vec3(0.0, 0.0, 0.0));
	saturn_ring->setScale(glm::vec3(1.0, 1.0, 1.0));
	saturn_ring->setAmbient(glm::vec4(0.7, 0.6, 0.5, 1.0)); // 与土星相似的颜色
	saturn_ring->setDiffuse(glm::vec4(0.9, 0.8, 0.7, 1.0));
	saturn_ring->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	saturn_ring->setShininess(20.0);
	painter->addMesh(saturn_ring, "mesh_saturn_ring", "./assets/2k_saturn_ring_alpha.png", vshader, fshader);
	meshList.push_back(saturn_ring);

	// 生成天王星
	TriMesh *uranus = new TriMesh();
	uranus->generateSphere(30, 0.22); // 中等大小
	uranus->setTranslation(glm::vec3(5.0, 0.0, 0.0)); // 更远的轨道
	uranus->setRotation(glm::vec3(0.0, 0.0, 0.0));
	uranus->setScale(glm::vec3(1.0, 1.0, 1.0));
	uranus->setAmbient(glm::vec4(0.5, 0.7, 0.8, 1.0)); // 天王星偏蓝绿色
	uranus->setDiffuse(glm::vec4(0.7, 0.9, 1.0, 1.0));
	uranus->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	uranus->setShininess(35.0);
	painter->addMesh(uranus, "mesh_uranus", "./assets/2k_uranus.jpg", vshader, fshader);
	meshList.push_back(uranus);

	// 生成海王星
	TriMesh *neptune = new TriMesh();
	neptune->generateSphere(30, 0.22); // 与天王星大小相似
	neptune->setTranslation(glm::vec3(5.5, 0.0, 0.0)); // 最远的轨道
	neptune->setRotation(glm::vec3(0.0, 0.0, 0.0));
	neptune->setScale(glm::vec3(1.0, 1.0, 1.0));
	neptune->setAmbient(glm::vec4(0.2, 0.4, 0.8, 1.0)); // 海王星深蓝色
	neptune->setDiffuse(glm::vec4(0.4, 0.6, 1.0, 1.0));
	neptune->setSpecular(glm::vec4(0.3, 0.3, 0.3, 1.0));
	neptune->setShininess(40.0);
	painter->addMesh(neptune, "mesh_neptune", "./assets/2k_neptune.jpg", vshader, fshader);
	meshList.push_back(neptune);

	glClearColor(1.0, 1.0, 1.0, 1.0);
	// glClearColor(0.0, 0.0, 0.0, 1.0);
}


void display()
{

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	painter->drawMeshes(light, camera);

}


void printHelp()
{
	std::cout << "================================================" << std::endl;
	std::cout << "Use mouse to controll the light position (drag)." << std::endl;
	std::cout << "================================================" << std::endl << std::endl;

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
		"D:		Move camera right" << std::endl << std::endl;

}

// 键盘响应函数
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	float tmp;
	glm::vec4 ambient;
	if (action == GLFW_PRESS || action == GLFW_REPEAT) {
		switch (key)
		{
		case GLFW_KEY_ESCAPE: exit(EXIT_SUCCESS); break;
		case GLFW_KEY_H: printHelp(); break;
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
	GLFWwindow* window = glfwCreateWindow(600, 600, u8"2023152017_朱启荣", NULL, NULL);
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
