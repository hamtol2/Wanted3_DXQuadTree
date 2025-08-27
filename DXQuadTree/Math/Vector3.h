#pragma once

#include "Core.h"

class Vector3
{
public:
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;

	Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f);

	static uint32 Stride() { return (uint32)sizeof(Vector3); }
};