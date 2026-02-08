#pragma once

//STD includes
#include <string>

//External includes
#include <SDL_image.h>
#include <d3d11.h>

//Project includes
#include "EMath.h"
#include "ERGBColor.h"

class Texture
{
public:
	Texture(std::string path, ID3D11Device* pDevice);
	~Texture();

	ID3D11ShaderResourceView* GetResourceView() const;
	Elite::RGBColor Sample(const Elite::FVector2& uv) const;

private:
	ID3D11Texture2D* m_pTexture;
	ID3D11ShaderResourceView* m_pTextureResourceView;

	SDL_Surface* m_pSurface;
};