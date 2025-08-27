#include "TriangleMesh.h"
#include "Math/Vector3.h"
#include "Core/Engine.h"

TriangleMesh::TriangleMesh()
{
	Vector3 vertices[] =
	{
		Vector3(0.0f, 0.5f, 0.0f),
		Vector3(0.5f, -0.5f, 0.0f),
		Vector3(-0.5f, -0.5f, 0.0f)
	};
	vertexCount = _countof(vertices);
	stride = Vector3::Stride();

	D3D11_BUFFER_DESC vertexBufferDesc = {};
	vertexBufferDesc.ByteWidth = stride * vertexCount;
	vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA vertexBufferData = {};
	vertexBufferData.pSysMem = vertices;

	auto result = Engine::Get().GetDevice()->CreateBuffer(
		&vertexBufferDesc,
		&vertexBufferData,
		&vertexBuffer
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	uint32 indices[3] = { 0, 1, 2 };
	indexCount = _countof(indices);

	D3D11_BUFFER_DESC indexBufferDesc = {};
	indexBufferDesc.ByteWidth = sizeof(uint32) * indexCount;
	indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	D3D11_SUBRESOURCE_DATA indexBufferData = {};
	indexBufferData.pSysMem = indices;

	result = Engine::Get().GetDevice()->CreateBuffer(
		&indexBufferDesc,
		&indexBufferData,
		&indexBuffer
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}
}

TriangleMesh::~TriangleMesh()
{
}