#pragma once

#include "Mesh.h"

class TriangleMesh : public Mesh
{
public:
	TriangleMesh();
	~TriangleMesh();

private:
	float vertices[9] =
	{
		0.0f, 0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		-0.5f, -0.5f, 0.0f
	};

	uint32 indices[3] = { 0, 1, 2 };
};