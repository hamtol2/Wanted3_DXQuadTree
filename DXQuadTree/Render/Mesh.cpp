#include "Mesh.h"
#include "Engine.h"

Mesh::Mesh(void* vertices, uint32 stride, uint32 vertexCount, void* indices, uint32 indexCount)
	: vertexCount(vertexCount), stride(stride), indexCount(indexCount)
{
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

	D3D11_BUFFER_DESC indexBufferDesc = {};
	indexBufferDesc.ByteWidth = sizeof(uint32) * 3;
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

Mesh::~Mesh()
{
	SafeRelease(vertexBuffer);
	SafeRelease(indexBuffer);
}

void Mesh::Draw()
{
	uint32 offset = 0;
	Engine::Get().GetContext()->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
	Engine::Get().GetContext()->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);

	Engine::Get().GetContext()->DrawIndexed(indexCount, 0, 0);
}