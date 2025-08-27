#include "TriangleMesh.h"

TriangleMesh::TriangleMesh()
	: Mesh(vertices, sizeof(float) * 3, 3, indices, 3)
{
}

TriangleMesh::~TriangleMesh()
{
}