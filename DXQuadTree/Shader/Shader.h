#pragma once

#include <d3d11.h>

class Shader
{
public:
	Shader(const wchar_t* name);
	virtual ~Shader();

	virtual void Bind();

private:
	ID3D11VertexShader* vertexShader = nullptr;
	ID3DBlob* vertexShaderBuffer = nullptr;
	ID3DBlob* pixelShaderBuffer = nullptr;
	ID3D11PixelShader* pixelShader = nullptr;
	ID3D11InputLayout* inputlayout = nullptr;
};