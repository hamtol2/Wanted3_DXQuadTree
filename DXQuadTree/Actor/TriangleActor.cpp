#include "TriangleActor.h"
#include "Render/TriangleMesh.h"
#include "Shader/Shader.h"

TriangleActor::TriangleActor()
{
	mesh = new TriangleMesh();
	shader = new Shader(L"HLSLShader/Default");
}