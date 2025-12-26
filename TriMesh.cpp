#include "TriMesh.h"

// 一些基础颜色
const glm::vec3 basic_colors[8] = {
	glm::vec3(1.0, 1.0, 1.0), // White
	glm::vec3(1.0, 1.0, 0.0), // Yellow
	glm::vec3(0.0, 1.0, 0.0), // Green
	glm::vec3(0.0, 1.0, 1.0), // Cyan
	glm::vec3(1.0, 0.0, 1.0), // Magenta
	glm::vec3(1.0, 0.0, 0.0), // Red
	glm::vec3(0.0, 0.0, 0.0), // Black
	glm::vec3(0.0, 0.0, 1.0)	 // Blue
};


// 立方体的各个点
const glm::vec3 cube_vertices[8] = {
	glm::vec3(-0.5, -0.5, -0.5),
	glm::vec3(0.5, -0.5, -0.5),
	glm::vec3(-0.5, 0.5, -0.5),
	glm::vec3(0.5, 0.5, -0.5),
	glm::vec3(-0.5, -0.5, 0.5),
	glm::vec3(0.5, -0.5, 0.5),
	glm::vec3(-0.5, 0.5, 0.5),
	glm::vec3(0.5, 0.5, 0.5)};

// 三角形的点
const glm::vec3 triangle_vertices[3] = {
	glm::vec3(-0.5, -0.5, 0.0),
	glm::vec3(0.5, -0.5, 0.0),
	glm::vec3(0.0, 0.5, 0.0)};

// 正方形平面
const glm::vec3 square_vertices[4] = {
	glm::vec3(-0.5, -0.5, 0.0),
	glm::vec3(0.5, -0.5, 0.0),
	glm::vec3(0.5, 0.5, 0.0),
	glm::vec3(-0.5, 0.5, 0.0),
};

TriMesh::TriMesh()
{
	scale = glm::vec3(1.0);
	rotation = glm::vec3(0.0);
	translation = glm::vec3(0.0);
}

TriMesh::~TriMesh()
{
}

std::vector<glm::vec3> TriMesh::getVertexPositions()
{
	return vertex_positions;
}

std::vector<glm::vec3> TriMesh::getVertexColors()
{
	return vertex_colors;
}

std::vector<glm::vec3> TriMesh::getVertexNormals()
{
	return vertex_normals;
}

std::vector<glm::vec2> TriMesh::getVertexTextures()
{
	return vertex_textures;
}

std::vector<vec3i> TriMesh::getFaces()
{
	return faces;
}

std::vector<glm::vec3> TriMesh::getPoints()
{
	return points;
}

std::vector<glm::vec3> TriMesh::getColors()
{
	return colors;
}

std::vector<glm::vec3> TriMesh::getNormals()
{
	return normals;
}

std::vector<glm::vec2> TriMesh::getTextures()
{
	return textures;
}

void TriMesh::computeTriangleNormals()
{
	face_normals.resize(faces.size());
	for (size_t i = 0; i < faces.size(); i++)
	{
		auto &face = faces[i];
		glm::vec3 v01 = vertex_positions[face.y] - vertex_positions[face.x];
		glm::vec3 v02 = vertex_positions[face.z] - vertex_positions[face.x];
		face_normals[i] = normalize(cross(v01, v02));
	}
}

void TriMesh::computeVertexNormals()
{
	// 计算面片的法向量
	if (face_normals.size() == 0 && faces.size() > 0)
	{
		computeTriangleNormals();
	}
	// 初始化法向量为0
	vertex_normals.resize(vertex_positions.size(), glm::vec3(0, 0, 0));
	for (size_t i = 0; i < faces.size(); i++)
	{
		auto &face = faces[i];
		vertex_normals[face.x] += face_normals[i];
		vertex_normals[face.y] += face_normals[i];
		vertex_normals[face.z] += face_normals[i];
	}
	for (size_t i = 0; i < vertex_normals.size(); i++)
	{
		vertex_normals[i] = normalize(vertex_normals[i]);
	}
	// 球心在原点的球法向量为坐标
	// for (int i = 0; i < vertex_positions.size(); i++)
	// 	vertex_normals.push_back(vertex_positions[i] - vec3(0.0, 0.0, 0.0));
}

glm::vec3 TriMesh::getTranslation()
{
	return translation;
}

glm::vec3 TriMesh::getRotation()
{
	return rotation;
}

glm::vec3 TriMesh::getScale()
{
	return scale;
}

glm::mat4 TriMesh::getModelMatrix()
{
	glm::mat4 model = glm::mat4(1.0f);
	glm::vec3 trans = getTranslation();
	model = glm::translate(model, getTranslation());
	model = glm::rotate(model, glm::radians(getRotation()[2]), glm::vec3(0.0, 0.0, 1.0));
	model = glm::rotate(model, glm::radians(getRotation()[1]), glm::vec3(0.0, 1.0, 0.0));
	model = glm::rotate(model, glm::radians(getRotation()[0]), glm::vec3(1.0, 0.0, 0.0));
	model = glm::scale(model, getScale());
	return model;
}

void TriMesh::setTranslation(glm::vec3 translation)
{
	this->translation = translation;
}

void TriMesh::setRotation(glm::vec3 rotation)
{
	this->rotation = rotation;
}

void TriMesh::setScale(glm::vec3 scale)
{
	this->scale = scale;
}

glm::vec4 TriMesh::getAmbient() { return ambient; };
glm::vec4 TriMesh::getDiffuse() { return diffuse; };
glm::vec4 TriMesh::getSpecular() { return specular; };
float TriMesh::getShininess() { return shininess; };

void TriMesh::setAmbient(glm::vec4 _ambient) { ambient = _ambient; };
void TriMesh::setDiffuse(glm::vec4 _diffuse) { diffuse = _diffuse; };
void TriMesh::setSpecular(glm::vec4 _specular) { specular = _specular; };
void TriMesh::setShininess(float _shininess) { shininess = _shininess; };

void TriMesh::cleanData()
{
	vertex_positions.clear();
	vertex_colors.clear();
	vertex_normals.clear();
	vertex_textures.clear();

	faces.clear();
	normal_index.clear();
	color_index.clear();
	texture_index.clear();

	face_normals.clear();


	points.clear();
	colors.clear();
	normals.clear();
	textures.clear();
}

void TriMesh::storeFacesPoints()
{
	// 计算法向量
	if (vertex_normals.size() == 0)
		computeVertexNormals();

	// 根据每个三角面片的顶点下标存储要传入GPU的数据
	for (int i = 0; i < faces.size(); i++)
	{
		// 坐标
		points.push_back(vertex_positions[faces[i].x]);
		points.push_back(vertex_positions[faces[i].y]);
		points.push_back(vertex_positions[faces[i].z]);
		// 颜色
 		colors.push_back(vertex_colors[color_index[i].x]);
		colors.push_back(vertex_colors[color_index[i].y]);
		colors.push_back(vertex_colors[color_index[i].z]);
		// 法向量
		if (vertex_normals.size() != 0)
		{
			normals.push_back(vertex_normals[normal_index[i].x]);
			normals.push_back(vertex_normals[normal_index[i].y]);
			normals.push_back(vertex_normals[normal_index[i].z]);
		}
		// 纹理
		if (vertex_textures.size() != 0)
		{
			textures.push_back(vertex_textures[texture_index[i].x]);
			textures.push_back(vertex_textures[texture_index[i].y]);
			textures.push_back(vertex_textures[texture_index[i].z]);
		}
	}
}

// 立方体生成12个三角形的顶点索引
void TriMesh::generateCube()
{
	// 创建顶点前要先把那些vector清空
	cleanData();

	for (int i = 0; i < 8; i++)
	{
		vertex_positions.push_back(cube_vertices[i]);
		vertex_colors.push_back(basic_colors[i]);
	}

	// 每个三角面片的顶点下标
	faces.push_back(vec3i(0, 3, 1));
	faces.push_back(vec3i(0, 2, 3));
	faces.push_back(vec3i(1, 5, 4));
	faces.push_back(vec3i(1, 4, 0));
	faces.push_back(vec3i(4, 2, 0));
	faces.push_back(vec3i(4, 6, 2));
	faces.push_back(vec3i(5, 6, 4));
	faces.push_back(vec3i(5, 7, 6));
	faces.push_back(vec3i(2, 6, 7));
	faces.push_back(vec3i(2, 7, 3));
	faces.push_back(vec3i(1, 7, 5));
	faces.push_back(vec3i(1, 3, 7));

	// faces.push_back(vec3i(0, 1, 3));
	// faces.push_back(vec3i(0, 3, 2));

	// faces.push_back(vec3i(1, 4, 5));
	// faces.push_back(vec3i(1, 0, 4));

	// faces.push_back(vec3i(4, 0, 2));
	// faces.push_back(vec3i(4, 2, 6));

	// faces.push_back(vec3i(5, 6, 4));
	// faces.push_back(vec3i(5, 7, 6));

	// faces.push_back(vec3i(2, 6, 7));
	// faces.push_back(vec3i(2, 7, 3));

	// faces.push_back(vec3i(1, 7, 5));
	// faces.push_back(vec3i(1, 3, 7));

	// 顶点纹理坐标，这里是每个面都用一个正方形图片的情况
	vertex_textures.push_back(glm::vec2(0, 0));
	vertex_textures.push_back(glm::vec2(1, 0));
	vertex_textures.push_back(glm::vec2(0, 1));
	vertex_textures.push_back(glm::vec2(1, 1));
	vertex_textures.push_back(glm::vec2(0, 0));
	vertex_textures.push_back(glm::vec2(1, 0));
	vertex_textures.push_back(glm::vec2(0, 1));
	vertex_textures.push_back(glm::vec2(1, 1));

	normal_index = faces;
	color_index = faces;
	texture_index = faces;

	storeFacesPoints();

	normals.clear();
	// 正方形的法向量不能靠之前顶点法向量的方法直接计算，因为每个四边形平面是正交的，不是连续曲面
	for (int i = 0; i < faces.size(); i++)
	{
		normals.push_back( face_normals[i] );
		normals.push_back( face_normals[i] );
		normals.push_back( face_normals[i] );
	}
}

void TriMesh::generateTriangle(glm::vec3 color)
{
	// 创建顶点前要先把那些vector清空
	cleanData();

	for (int i = 0; i < 3; i++)
	{
		vertex_positions.push_back(triangle_vertices[i]);
		vertex_colors.push_back(color);
	}

	// 每个三角面片的顶点下标
	faces.push_back(vec3i(0, 1, 2));

	// 顶点纹理坐标
	vertex_textures.push_back(glm::vec2(0, 0));
	vertex_textures.push_back(glm::vec2(1, 0));
	vertex_textures.push_back(glm::vec2(0.5, 1));

	normal_index = faces;
	color_index = faces;
	texture_index = faces;

	storeFacesPoints();
}

void TriMesh::generateSquare(glm::vec3 color)
{
	// 创建顶点前要先把那些vector清空
	cleanData();

	for (int i = 0; i < 4; i++)
	{
		vertex_positions.push_back(square_vertices[i]);
		vertex_colors.push_back(color);
	}

	// 每个三角面片的顶点下标
	faces.push_back(vec3i(0, 1, 2));
	faces.push_back(vec3i(0, 2, 3));

	// 顶点纹理坐标
	vertex_textures.push_back(glm::vec2(0, 0));
	vertex_textures.push_back(glm::vec2(1, 0));
	vertex_textures.push_back(glm::vec2(1, 1));
	vertex_textures.push_back(glm::vec2(0, 1));

	normal_index = faces;
	color_index = faces;
	texture_index = faces;

	storeFacesPoints();
}

void TriMesh::generateCylinder(int num_division, float radius, float height)
{

	cleanData();

	int num_samples = num_division;
	float step = 2 * M_PI / num_samples; // 每个切片的弧度

	// 按cos和sin生成x，y坐标，z为负，即得到下表面顶点坐标
	// 顶点， 纹理
	float z = -height;
	for (int i = 0; i < num_samples; i++)
	{
		float r_r_r = i * step;
		float x = radius * cos(r_r_r);
		float y = radius * sin(r_r_r);
		// 添加顶点坐标
		vertex_positions.push_back(glm::vec3(x, y, z));
		vertex_normals.push_back( normalize(glm::vec3(x, y, 0)));
		// 这里颜色和法向量一样
		vertex_colors.push_back( normalize(glm::vec3(x, y, 0)));
	}

	// 按cos和sin生成x，y坐标，z为正，即得到上表面顶点坐标
	z = height;
	for (int i = 0; i < num_samples; i++)
	{
		float r_r_r = i * step;
		float x = radius * cos(r_r_r);
		float y = radius * sin(r_r_r);
		vertex_positions.push_back(glm::vec3(x, y, z));
		vertex_normals.push_back( normalize(glm::vec3(x, y, 0)));
		vertex_colors.push_back( normalize(glm::vec3(x, y, 0)));
	}

	// 面片生成三角面片，每个矩形由两个三角形面片构成
	for (int i = 0; i < num_samples; i++)
	{
		// 面片1
		faces.push_back(vec3i(i, (i + 1) % num_samples, (i) + num_samples));
		// 面片2
		faces.push_back(vec3i((i) + num_samples, (i + 1) % num_samples, (i + num_samples + 1) % (num_samples) + num_samples));

		// 面片1对应的顶点的纹理坐标
		vertex_textures.push_back(glm::vec2(1.0 * i / num_samples, 0.0));
		vertex_textures.push_back(glm::vec2(1.0 * (i+1) / num_samples, 0.0));
		vertex_textures.push_back(glm::vec2(1.0 * i / num_samples, 1.0));
		// 对应的三角面片的纹理坐标的下标
		texture_index.push_back( vec3i( 6*i, 6*i+1, 6*i+2 ) );

		// 面片2对应的顶点的纹理坐标
		vertex_textures.push_back(glm::vec2(1.0 * i / num_samples, 1.0));
		vertex_textures.push_back(glm::vec2(1.0 * (i+1) / num_samples, 0.0));
		vertex_textures.push_back(glm::vec2(1.0 * (i+1) / num_samples, 1.0));
		// 对应的三角面片的纹理坐标的下标
		texture_index.push_back( vec3i( 6*i+3, 6*i+4, 6*i+5 ) );
	}

	// 三角面片的每个顶点的法向量的下标，这里和顶点坐标的下标 faces是一致的，所以我们用faces就行
	normal_index = faces;
	// 三角面片的每个顶点的颜色的下标
	color_index = faces;

	storeFacesPoints();
}

void TriMesh::generateDisk(int num_division, float radius)
{
	cleanData();
	// @TODO:  Task2 请在此添加代码生成圆盘
	int num_samples = num_division;
	float step = 2 * M_PI / num_samples; // 每个切片的弧度

	// 圆心顶点
	vertex_positions.push_back(glm::vec3(0.0, 0.0, 0.0));
	vertex_normals.push_back(glm::vec3(0.0, 0.0, 1.0));
	vertex_colors.push_back(glm::vec3(0.0, 0.0, 1.0));
	vertex_textures.push_back(glm::vec2(0.5, 0.5)); // 纹理坐标中心

	// 生成圆盘边缘顶点
	for (int i = 0; i < num_samples; i++)
	{
		float angle = i * step;
		float x = radius * cos(angle);
		float y = radius * sin(angle);
		float z = 0.0;

		vertex_positions.push_back(glm::vec3(x, y, z));
		vertex_normals.push_back(glm::vec3(0.0, 0.0, 1.0));
		vertex_colors.push_back(glm::vec3(0.0, 0.0, 1.0));

		// 纹理坐标从中心向外辐射
		float u = 0.5 + 0.5 * cos(angle);
		float v = 0.5 + 0.5 * sin(angle);
		vertex_textures.push_back(glm::vec2(u, v));
	}

	// 生成三角面片
	for (int i = 0; i < num_samples; i++)
	{
		int next = (i + 1) % num_samples;
		// 每个三角形由圆心、当前顶点、下一个顶点组成
		faces.push_back(vec3i(0, i + 1, next + 1));

		// 纹理坐标索引
		texture_index.push_back(vec3i(0, i + 1, next + 1));
	}

	normal_index = faces;
	color_index = faces;

	storeFacesPoints();
}

void TriMesh::generateCone(int num_division, float radius, float height)
{
	cleanData();
	// @TODO: Task2 请在此添加代码生成圆锥体
	int num_samples = num_division;
	float step = 2 * M_PI / num_samples;
	int N = num_division;

	/* =======================
	   1. 圆锥顶点（apex）
	======================= */
	vertex_positions.push_back(glm::vec3(0.0, 0.0, height));
	vertex_normals.push_back(glm::vec3(0.0, 0.0, 1.0));
	vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0));
	vertex_textures.push_back(glm::vec2(0.5, 1.0)); // 顶点纹理中心偏上

	/* =======================
	   2. 底面圆周顶点
	======================= */
	for (int i = 0; i < N; i++)
	{
		float angle = i * step;
		float x = radius * cos(angle);
		float y = radius * sin(angle);

		vertex_positions.push_back(glm::vec3(x, y, 0.0));

		// 侧面法向量（近似）
		glm::vec3 n = normalize(glm::vec3(x, y, radius / height));
		vertex_normals.push_back(n);

		vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0));

		// 侧面纹理（展开）
		float u = (float)i / N;
		vertex_textures.push_back(glm::vec2(u, 0.0));
	}

	/* =======================
	   3. 底面圆心
	======================= */
	int center_index = vertex_positions.size();
	vertex_positions.push_back(glm::vec3(0.0, 0.0, 0.0));
	vertex_normals.push_back(glm::vec3(0.0, 0.0, -1.0));
	vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0));
	vertex_textures.push_back(glm::vec2(0.5, 0.5));

	/* =======================
	   4. 侧面三角形
	======================= */
	for (int i = 0; i < N; i++)
	{
		int cur = i + 1;
		int next = (i + 1) % N + 1;

		faces.push_back(vec3i(0, cur, next));
		texture_index.push_back(vec3i(0, cur, next));
	}

	/* =======================
	   5. 底面三角形
	======================= */
	for (int i = 0; i < N; i++)
	{
		int cur = i + 1;
		int next = (i + 1) % N + 1;

		faces.push_back(vec3i(center_index, next, cur));
		texture_index.push_back(vec3i(center_index, next, cur));
	}

	normal_index = faces;
	color_index = faces;


	storeFacesPoints();
}

void TriMesh::generateRing(int num_division, float inner_radius, float outer_radius)
{
	cleanData();

	int num_samples = num_division;
	float step = 2 * M_PI / num_samples; // 每个切片的弧度

	// 生成外圆环的顶点
	for (int i = 0; i < num_samples; i++)
	{
		float angle = i * step;
		float x = outer_radius * cos(angle);
		float y = outer_radius * sin(angle);

		vertex_positions.push_back(glm::vec3(x, y, 0.0));
		vertex_normals.push_back(glm::vec3(0.0, 0.0, 1.0)); // 环面法向量垂直于XY平面
		vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0));

		// 改进的纹理映射：对于细长矩形纹理（如土星环纹理）
		// 将圆环的半径坐标映射到纹理的横坐标（U坐标）
		// 将圆环的角度坐标映射到纹理的纵坐标（V坐标）
		// 这样可以确保在相同半径下纹理的一致性（r相同，对应的横坐标相同）
		float u = (sqrt(x*x + y*y) - inner_radius) / (outer_radius - inner_radius); // 半径映射到纹理的U坐标（横坐标）
		float v = angle / (2.0f * M_PI); // 角度映射到纹理的V坐标（纵坐标）
		vertex_textures.push_back(glm::vec2(u, v));
	}

	// 生成内圆环的顶点
	for (int i = 0; i < num_samples; i++)
	{
		float angle = i * step;
		float x = inner_radius * cos(angle);
		float y = inner_radius * sin(angle);

		vertex_positions.push_back(glm::vec3(x, y, 0.0));
		vertex_normals.push_back(glm::vec3(0.0, 0.0, 1.0)); // 环面法向量垂直于XY平面
		vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0));

		// 改进的纹理映射：对于细长矩形纹理
		float u = (sqrt(x*x + y*y) - inner_radius) / (outer_radius - inner_radius); // 半径映射到纹理的U坐标（横坐标）
		float v = angle / (2.0f * M_PI); // 角度映射到纹理的V坐标（纵坐标）
		vertex_textures.push_back(glm::vec2(u, v));
	}

	// 生成三角面片，每个四边形由两个三角形组成
	for (int i = 0; i < num_samples; i++)
	{
		int outer_curr = i;
		int outer_next = (i + 1) % num_samples;
		int inner_curr = i + num_samples;
		int inner_next = ((i + 1) % num_samples) + num_samples;

		// 第一个三角形
		faces.push_back(vec3i(outer_curr, inner_curr, outer_next));
		texture_index.push_back(vec3i(outer_curr, inner_curr, outer_next));
		normal_index.push_back(vec3i(outer_curr, inner_curr, outer_next));
		color_index.push_back(vec3i(outer_curr, inner_curr, outer_next));

		// 第二个三角形
		faces.push_back(vec3i(outer_next, inner_curr, inner_next));
		texture_index.push_back(vec3i(outer_next, inner_curr, inner_next));
		normal_index.push_back(vec3i(outer_next, inner_curr, inner_next));
		color_index.push_back(vec3i(outer_next, inner_curr, inner_next));
	}

	storeFacesPoints();
}

void TriMesh::readOff(const std::string &filename)
{
	// fin打开文件读取文件信息
	if (filename.empty())
	{
		return;
	}
	std::ifstream fin;
	fin.open(filename);
	if (!fin)
	{
		printf("File on error\n");
		return;
	}
	else
	{
		printf("File open success\n");

		cleanData();

		int nVertices, nFaces, nEdges;

		// 读取OFF字符串
		std::string str;
		fin >> str;
		// 读取文件中顶点数、面片数、边数
		fin >> nVertices >> nFaces >> nEdges;
		// 根据顶点数，循环读取每个顶点坐标
		for (int i = 0; i < nVertices; i++)
		{
			glm::vec3 tmp_node;
			fin >> tmp_node.x >> tmp_node.y >> tmp_node.z;
			vertex_positions.push_back(tmp_node);
			vertex_colors.push_back(tmp_node);
		}
		// 根据面片数，循环读取每个面片信息，并用构建的vec3i结构体保存
		for (int i = 0; i < nFaces; i++)
		{
			int num, a, b, c;
			// num记录此面片由几个顶点构成，a、b、c为构成该面片顶点序号
			fin >> num >> a >> b >> c;
			faces.push_back(vec3i(a, b, c));
		}
	}
	fin.close();

	normal_index = faces;
	color_index = faces;
	texture_index = faces;

	storeFacesPoints();
};

void TriMesh::readObj(const std::string& filename)
{
	cleanData();

	std::ifstream fin(filename);
	if (!fin)
	{
		printf("OBJ open failed\n");
		return;
	}

	std::string line;
	while (std::getline(fin, line))
	{
		std::stringstream ss(line);
		std::string type;
		ss >> type;

		/* ================= 顶点 ================= */
		if (type == "v")
		{
			glm::vec3 v;
			ss >> v.x >> v.y >> v.z;
			vertex_positions.push_back(v);
			vertex_colors.push_back(glm::vec3(1.0)); // 默认白色
		}
		/* ================= 纹理 ================= */
		else if (type == "vt")
		{
			glm::vec2 t;
			ss >> t.x >> t.y;
			vertex_textures.push_back(t);
		}
		/* ================= 法向量 ================= */
		else if (type == "vn")
		{
			glm::vec3 n;
			ss >> n.x >> n.y >> n.z;
			vertex_normals.push_back(n);
		}
		/* ================= 面 ================= */
		else if (type == "f")
		{
			vec3i v_idx, t_idx, n_idx;

			for (int i = 0; i < 3; i++)
			{
				std::string vert;
				ss >> vert;

				int v = 0, t = 0, n = 0;
				sscanf(vert.c_str(), "%d/%d/%d", &v, &t, &n);

				v_idx[i] = v - 1;
				t_idx[i] = t - 1;
				n_idx[i] = n - 1;
			}

			faces.push_back(v_idx);
			texture_index.push_back(t_idx);
			normal_index.push_back(n_idx);
			color_index.push_back(v_idx); // 顶点色复用
		}
	}

	fin.close();

	storeFacesPoints();
}

void TriMesh::generateSphere(int num_division, float radius)
{
	cleanData();

	// 使用球面坐标生成球体
	int num_samples = num_division;
	float phi_step = M_PI / num_samples;    // 从0到π (极角)
	float theta_step = 2 * M_PI / num_samples; // 从0到2π (方位角)

	// 生成顶点
	for (int i = 0; i <= num_samples; i++) {
		float phi = i * phi_step; // 极角 (从-z轴到+z轴)
		for (int j = 0; j <= num_samples; j++) {
			float theta = j * theta_step; // 方位角 (绕z轴)

			// 球面坐标转笛卡尔坐标
			float x = radius * sin(phi) * cos(theta);
			float y = radius * sin(phi) * sin(theta);
			float z = radius * cos(phi);

			vertex_positions.push_back(glm::vec3(x, y, z));
			vertex_normals.push_back(glm::vec3(x, y, z)); // 球面法向量即为顶点坐标
			vertex_colors.push_back(glm::vec3(1.0, 1.0, 1.0)); // 默认白色

			// 计算纹理坐标 (球面投影)
			float u = (float)j / num_samples; // [0, 1]
			float v = (float)i / num_samples; // [0, 1]
			vertex_textures.push_back(glm::vec2(u, v));
		}
	}

	// 生成三角面片
	for (int i = 0; i < num_samples; i++) {
		for (int j = 0; j < num_samples; j++) {
			// 第一个三角形 (i, j), (i+1, j), (i, j+1)
			int idx1 = i * (num_samples + 1) + j;
			int idx2 = (i + 1) * (num_samples + 1) + j;
			int idx3 = i * (num_samples + 1) + j + 1;

			faces.push_back(vec3i(idx1, idx2, idx3));

			// 纹理坐标索引
			texture_index.push_back(vec3i(idx1, idx2, idx3));
			normal_index.push_back(vec3i(idx1, idx2, idx3));
			color_index.push_back(vec3i(idx1, idx2, idx3));

			// 第二个三角形 (i+1, j), (i+1, j+1), (i, j+1)
			int idx4 = (i + 1) * (num_samples + 1) + j + 1;

			faces.push_back(vec3i(idx2, idx4, idx3));

			// 纹理坐标索引
			texture_index.push_back(vec3i(idx2, idx4, idx3));
			normal_index.push_back(vec3i(idx2, idx4, idx3));
			color_index.push_back(vec3i(idx2, idx4, idx3));
		}
	}

	storeFacesPoints();
}


// Light
glm::mat4 Light::getShadowProjectionMatrix()
{
	// 这里只实现了Y=0平面上的阴影投影矩阵，其他情况自己补充
	float lx, ly, lz;

	glm::mat4 modelMatrix = this->getModelMatrix();
	glm::vec4 light_position = modelMatrix * glm::vec4(this->translation, 1.0);

	lx = light_position[0];
	ly = light_position[1];
	lz = light_position[2];

	return glm::mat4(
		-ly, 0.0, 0.0, 0.0,
		lx, 0.0, lz, 1.0,
		0.0, 0.0, -ly, 0.0,
		0.0, 0.0, 0.0, -ly);
}

// 设置衰减系数的参数
void Light::setAttenuation(float _constant, float _linear, float _quadratic)
{
	constant = _constant;
	linear = _linear;
	quadratic = _quadratic;
}

float Light::getConstant() { return constant; };
float Light::getLinear() { return linear; };
float Light::getQuadratic() { return quadratic; };
