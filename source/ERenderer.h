/*=============================================================================*/
// Copyright 2017-2019 Elite Engine
// Authors: Matthieu Delaere
/*=============================================================================*/
// ERenderer.h: class that holds the surface to render too + DirectX initialization.
/*=============================================================================*/
#ifndef ELITE_RAYTRACING_RENDERER
#define	ELITE_RAYTRACING_RENDERER

//STD includes
#include <cstdint>

//DirectX includes
#include <dxgi.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <d3dx11effect.h>

//Project includes
#include "Camera.h"
#include "Scene.h"
#include "RTriangle.h"
#include "RPixel.h"

struct SDL_Window;
struct SDL_Surface;

typedef Elite::Point<2, uint32_t> PixelPoint;

namespace Elite
{
	class Renderer final
	{
	public:
		enum class Feature
		{
			RenderDepth = 1, UseDiffuse = 2, UseLambertCos = 4, UseNormalMap = 8, UseSpecular = 16, 
			UseTransparency = 32
		};

	public:
		Renderer(SDL_Window* pWindow);
		~Renderer();

		Renderer(const Renderer&) = delete;
		Renderer(Renderer&&) noexcept = delete;
		Renderer& operator=(const Renderer&) = delete;
		Renderer& operator=(Renderer&&) noexcept = delete;

		void Render();

		void SetScene(const Scene* pScene);

		ID3D11Device* GetDevice();
		ID3D11DeviceContext* GetDeviceContext();
		float GetAspectRatio() const;

		bool ToggleDirectX();
		bool IsUsingDirectX() const;

		bool HasFeature(Feature feature) const;
		void ToggleFeature(Feature feature);

	private:
		SDL_Window* m_pWindow;
		uint32_t m_Width;
		uint32_t m_Height;

		const Scene* m_pScene;
		const Camera* m_pCamera;

		bool m_UseDirectX;

#pragma region -- DirectX --
		bool m_IsInitialized;
		ID3D11Device* m_pDevice;
		ID3D11DeviceContext* m_pDeviceContext;
		IDXGIFactory* m_pDXGIFactory;
		IDXGISwapChain* m_pSwapChain;

		ID3D11Texture2D* m_pDepthStencilBuffer;
		ID3D11DepthStencilView* m_pDepthStencilView;

		ID3D11Texture2D* m_pRenderTargetBuffer;
		ID3D11RenderTargetView* m_pRenderTargetView;

		HRESULT InitializeDirectX();
#pragma endregion

#pragma region -- SoftwareRasterizer (SR) --
		SDL_Surface* m_pFrontBuffer = nullptr;
		SDL_Surface* m_pBackBuffer = nullptr;
		uint32_t* m_pBackBufferPixels = nullptr;
		float* m_pDepthBuffer;
		unsigned int m_FeatureFlags;

		void InitializeSR();
		void RenderSRMesh(const Mesh* pMesh, const FMatrix4& onbMatrix, const FMatrix4& viewMatrix, const FMatrix4& projectionMatrix) const;

		inline void PixelShading(RPixel& pixel) const;

		//Helper Functions
		static void GetBounds(const Vertex_Output vertices[3], PixelPoint& min, PixelPoint& max);
		inline void GetNextIndices(size_t indices[3], Mesh::PrimitiveTopology topology) const;
#pragma endregion

	};
}
#endif