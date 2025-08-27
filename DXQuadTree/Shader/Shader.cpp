#include "Shader.h"
#include <d3dcompiler.h>
#include "Engine.h"

Shader::Shader(const wchar_t* name)
{
	wchar_t finalName[50] = {};
	wsprintf(finalName, L"%sVS.hlsl", name);

	auto result = D3DCompileFromFile(
		finalName,
		nullptr,
		nullptr,
		"main",
		"vs_5_0",
		0,
		0,
		&vertexShaderBuffer,
		nullptr
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	result = Engine::Get().GetDevice()->CreateVertexShader(
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		nullptr,
		&vertexShader
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	D3D11_INPUT_ELEMENT_DESC inputDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};

	result = Engine::Get().GetDevice()->CreateInputLayout(
		inputDesc,
		_countof(inputDesc),
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		&inputlayout
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	wsprintf(finalName, L"%sPS.hlsl", name);
	result = D3DCompileFromFile(
		finalName,
		nullptr,
		nullptr,
		"main",
		"ps_5_0",
		0,
		0,
		&pixelShaderBuffer,
		nullptr
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}

	result = Engine::Get().GetDevice()->CreatePixelShader(
		pixelShaderBuffer->GetBufferPointer(),
		pixelShaderBuffer->GetBufferSize(),
		nullptr,
		&pixelShader
	);

	if (FAILED(result))
	{
		__debugbreak();
		return;
	}
}

Shader::~Shader()
{
	SafeRelease(vertexShaderBuffer);
	SafeRelease(pixelShaderBuffer);
	SafeRelease(vertexShader);
	SafeRelease(pixelShader);
	SafeRelease(inputlayout);
}

void Shader::Bind()
{
	Engine::Get().GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	Engine::Get().GetContext()->VSSetShader(vertexShader, nullptr, 0);
	Engine::Get().GetContext()->IASetInputLayout(inputlayout);
	Engine::Get().GetContext()->PSSetShader(pixelShader, nullptr, 0);
}
