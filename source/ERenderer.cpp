#include "pch.h"

//Project includes
#include "ERenderer.h"
#include "MyUtils.h"
#include "BRDF.h"

Elite::Renderer::Renderer(SDL_Window* pWindow)
	: m_pWindow{ pWindow }
	, m_Width{}
	, m_Height{}
	, m_pDevice{ nullptr }
	, m_pDeviceContext{ nullptr }
	, m_pDXGIFactory{ nullptr }
	, m_IsInitialized{ false }
	, m_UseDirectX{ true }
	, m_FeatureFlags{ static_cast<int>(Feature::UseDiffuse)
		| static_cast<int>(Feature::UseLambertCos)
		| static_cast<int>(Feature::UseNormalMap)
		| static_cast<int>(Feature::UseSpecular)
		| static_cast<int>(Feature::UseTransparency) }
{
	int width, height = 0;
	SDL_GetWindowSize(pWindow, &width, &height);
	m_Width = static_cast<uint32_t>(width);
	m_Height = static_cast<uint32_t>(height);


	//Initialize DirectX pipeline
	const HRESULT initResult = InitializeDirectX();
	if (SUCCEEDED(initResult))
	{
		m_IsInitialized = true;
		std::cout << "DirectX is ready\n";
	}
	else
		std::cout << "DirectX initialisation failed\n";

	//Initialize SoftwareRasterizer
	InitializeSR();
}

Elite::Renderer::~Renderer()
{
	//Software Rasterizer
	delete[] m_pDepthBuffer;
	SDL_FreeSurface(m_pBackBuffer);

	//DirectX 
	m_pRenderTargetView->Release();
	m_pRenderTargetBuffer->Release();
	m_pDepthStencilView->Release();
	m_pDepthStencilBuffer->Release();
	m_pSwapChain->Release();
	m_pDXGIFactory->Release();

	if (m_pDeviceContext)
	{
		m_pDeviceContext->ClearState();
		m_pDeviceContext->Flush();
		m_pDeviceContext->Release();
	}
	m_pDevice->Release();
}

HRESULT Elite::Renderer::InitializeDirectX()
{
	//Create Debug and Device context, using hardware acceleration
	const D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
	uint32_t createDeviceFlags = 0;
#if defined(DEBUG) || defined(_DEBUG)
	createDeviceFlags |= D3D10_CREATE_DEVICE_DEBUG;
#endif
	HRESULT result = D3D11CreateDevice(0, D3D_DRIVER_TYPE_HARDWARE, 0, createDeviceFlags, &featureLevel, 1, D3D11_SDK_VERSION, &m_pDevice, 0, &m_pDeviceContext); //featurelevels-pointer between device and devicecontext is output
	if (FAILED(result))
		return result;

	//Create DXGI Factory to create SwapChain based on hardware
	result = CreateDXGIFactory(__uuidof(IDXGIFactory), reinterpret_cast<void**>(&m_pDXGIFactory));
	if (FAILED(result))
		return result;

	//Create SwapChain Descriptor
	DXGI_SWAP_CHAIN_DESC swapChainDesc{};
	swapChainDesc.BufferDesc.Width = m_Width;
	swapChainDesc.BufferDesc.Height = m_Height;
	swapChainDesc.BufferDesc.RefreshRate.Numerator = 1;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 60;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	swapChainDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount = 1;
	swapChainDesc.Windowed = true;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	swapChainDesc.Flags = 0;

	//Get the handle HWND from the SDL backbuffer
	SDL_SysWMinfo sysWMInfo{};
	SDL_VERSION(&sysWMInfo.version);
	SDL_GetWindowWMInfo(m_pWindow, &sysWMInfo);
	swapChainDesc.OutputWindow = sysWMInfo.info.win.window;

	//Create SwapChain and hook it into the handle of the SDL window
	result = m_pDXGIFactory->CreateSwapChain(m_pDevice, &swapChainDesc, &m_pSwapChain);
	if (FAILED(result))
		return result;

	//Create the Depth/Stencil Buffer and View
	D3D11_TEXTURE2D_DESC depthStencilDesc{};
	depthStencilDesc.Width = m_Width;
	depthStencilDesc.Height = m_Height;
	depthStencilDesc.MipLevels = 1;
	depthStencilDesc.ArraySize = 1;
	depthStencilDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthStencilDesc.SampleDesc.Count = 1;
	depthStencilDesc.SampleDesc.Quality = 0;
	depthStencilDesc.Usage = D3D11_USAGE_DEFAULT;
	depthStencilDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthStencilDesc.CPUAccessFlags = 0;
	depthStencilDesc.MiscFlags = 0;

	D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc{};
	depthStencilViewDesc.Format = depthStencilDesc.Format;
	depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depthStencilViewDesc.Texture2D.MipSlice = 0;
	result = m_pDevice->CreateTexture2D(&depthStencilDesc, 0, &m_pDepthStencilBuffer);
	if (FAILED(result))
		return result;

	result = m_pDevice->CreateDepthStencilView(m_pDepthStencilBuffer, &depthStencilViewDesc, &m_pDepthStencilView);
	if (FAILED(result))
		return result;

	//Create the RenderTargetView
	result = m_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&m_pRenderTargetBuffer));
	if (FAILED(result))
		return result;
	result = m_pDevice->CreateRenderTargetView(m_pRenderTargetBuffer, 0, &m_pRenderTargetView);
	if (FAILED(result))
		return result;

	//Bind the Views to the Output Merger Stage
	m_pDeviceContext->OMSetRenderTargets(1, &m_pRenderTargetView, m_pDepthStencilView);

	//Set the Viewport
	D3D11_VIEWPORT viewPort{};
	viewPort.Width = static_cast<float>(m_Width);
	viewPort.Height = static_cast<float>(m_Height);
	viewPort.TopLeftX = 0.f;
	viewPort.TopLeftY = 0.f;
	viewPort.MinDepth = 0.f;
	viewPort.MaxDepth = 1.f;
	m_pDeviceContext->RSSetViewports(1, &viewPort);

	return result;
}

ID3D11Device* Elite::Renderer::GetDevice()
{
	return m_pDevice;
}

float Elite::Renderer::GetAspectRatio() const
{
	return static_cast<float>(m_Width) / m_Height;
	return static_cast<float>(m_Width) / m_Height;
}

bool Elite::Renderer::ToggleDirectX()
{
	m_UseDirectX = !m_UseDirectX;
	return m_UseDirectX;
}

bool Elite::Renderer::IsUsingDirectX() const
{
	return m_UseDirectX;
}

bool Elite::Renderer::HasFeature(Feature feature) const
{
	return m_FeatureFlags & static_cast<unsigned int>(feature);
}

void Elite::Renderer::ToggleFeature(Feature feature)
{
	m_FeatureFlags ^= static_cast<unsigned int>(feature);
}

void Elite::Renderer::SetScene(const Scene* pScene)
{
	m_pScene = pScene;
	m_pCamera = pScene->GetCamera();
}

ID3D11DeviceContext* Elite::Renderer::GetDeviceContext()
{
	return m_pDeviceContext;
}

void Elite::Renderer::Render()
{
	if (m_UseDirectX && !m_IsInitialized)
		return;

	//-- Clear Buffers --
	if (m_UseDirectX)
	{
		const RGBColor clearColor{ 0.f, 0.f, 0.3f };
		m_pDeviceContext->ClearRenderTargetView(m_pRenderTargetView, &clearColor.r);
		m_pDeviceContext->ClearDepthStencilView(m_pDepthStencilView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.f, 0);
	}
	else
	{
		for (uint32_t i = 0; i < m_Width * m_Height; i++)
		{
			m_pDepthBuffer[i] = FLT_MAX;
			m_pBackBufferPixels[i] = SDL_MapRGB(m_pBackBuffer->format, 0, 0, 76);
		}
	}

	//-- Render --
	if (m_UseDirectX)
	{
		const bool renderTransparency = HasFeature(Feature::UseTransparency);
		const FMatrix4& onbMatrix = m_pCamera->GetONB();
		const FMatrix4& projectionMatrix = m_pCamera->GetProjectionMatrixLhs();

		for (const Mesh* pMesh : m_pScene->GetMeshes())
			pMesh->Render(onbMatrix, projectionMatrix, renderTransparency);
	}
	else
	{
		const FMatrix4 onbMatrix = MyUtils::ChangeCoordSystem(m_pCamera->GetONB());
		const FMatrix4 viewMatrix = Inverse(onbMatrix);
		const FMatrix4& projectionMatrix = m_pCamera->GetProjectionMatrixRhs();

		SDL_LockSurface(m_pBackBuffer);

		for (const Mesh* pMesh : m_pScene->GetMeshes())
			RenderSRMesh(pMesh, onbMatrix, viewMatrix, projectionMatrix);
	}

	//-- Present --
	if (m_UseDirectX)
	{
		m_pSwapChain->Present(0, 0);
	}
	else
	{
		SDL_UnlockSurface(m_pBackBuffer);
		SDL_BlitSurface(m_pBackBuffer, 0, m_pFrontBuffer, 0);
		SDL_UpdateWindowSurface(m_pWindow);
	}
}

void Elite::Renderer::InitializeSR()
{
	m_pFrontBuffer = SDL_GetWindowSurface(m_pWindow);
	m_pBackBuffer = SDL_CreateRGBSurface(0, m_Width, m_Height, 32, 0, 0, 0, 0);
	m_pBackBufferPixels = reinterpret_cast<uint32_t*>(m_pBackBuffer->pixels);
	m_pDepthBuffer = new float[static_cast<size_t>(m_Width) * static_cast<size_t>(m_Height)];
}

void Elite::Renderer::RenderSRMesh(const Mesh* pMesh, const FMatrix4& onbMatrix, const FMatrix4& viewMatrix, const FMatrix4& projectionMatrix) const
{
	const FMatrix4 worldMatrix = MyUtils::ChangeCoordSystem(pMesh->GetWorldMatrix());
	const FMatrix4 viewProjectionMatrix = projectionMatrix * viewMatrix;

	//get vertex- and indexbuffer
	const std::vector<Vertex_Input>& vertexBuffer = pMesh->GetVertexBuffer();
	const std::vector<uint32_t>& indexBuffer = pMesh->GetIndexBuffer();

	//make transform-matrix
	const FMatrix3 normalWorldMatrix = Inverse(Transpose(static_cast<FMatrix3>(worldMatrix)));

	//create reusable triangle (for this mesh)
	RTriangle triangle{};
	triangle.pDiffuseMap = HasFeature(Feature::UseDiffuse) ? pMesh->GetDiffuseMap() : nullptr;
	triangle.pNormalMap = HasFeature(Feature::UseNormalMap) ? pMesh->GetNormalMap() : nullptr;
	triangle.pSpecularMap = HasFeature(Feature::UseSpecular) ? pMesh->GetSpecularMap() : nullptr;
	triangle.pGlossinessMap = HasFeature(Feature::UseSpecular) ? pMesh->GetGlossinessMap() : nullptr;
	triangle.shininess = pMesh->GetShininess();

	//loop over all indices in the indexbuffer
	for (size_t indices[3]{ 0,1,2 };
		indices[2] < indexBuffer.size();
		GetNextIndices(indices, pMesh->GetPrimitiveTopology()))
	{
		//copy vertices (in world-space)
		triangle.vertices[0] = vertexBuffer[indexBuffer[indices[0]]];
		triangle.vertices[1] = vertexBuffer[indexBuffer[indices[1]]];
		triangle.vertices[2] = vertexBuffer[indexBuffer[indices[2]]];

		//---Projection Stage---
		triangle.TransformPositions(worldMatrix);
		triangle.StoreViewDirections(reinterpret_cast<const FPoint3&>(onbMatrix[3]));
		triangle.TransformPositions(viewProjectionMatrix);
		triangle.TransformNormals(normalWorldMatrix);
		triangle.DoPerspectiveDivide();

		//---Optimalization---
		if (!triangle.IsInFrustum() || triangle.IsCulled(pMesh->GetCullMode()))
			continue;

		//---Rasterization Stage---
		triangle.NDCToRaster(m_Width, m_Height);
		triangle.CalculateEdgesAndArea();
		RPixel pixel{ triangle };//reusable pixel (for this triangle)

		//loop over pixels in triangle-bounds
		PixelPoint min, max;
		GetBounds(triangle.vertices, min, max);
		for (uint32_t r = min.y; r < max.y; r++)
			for (uint32_t c = min.x; c < max.x; c++)
			{
				//set position
				pixel.position = { c + .5f, r + .5f };
				if (!pixel.DoInsideOutTest())
					continue;

				//calculate pixel index for buffers
				uint32_t pixelIdx = c + r * m_Width;

				//depth- interpolation->test->write
				pixel.InterpolateDepths();
				if (pixel.zDepth >= m_pDepthBuffer[pixelIdx])
					continue;
				else
					m_pDepthBuffer[pixelIdx] = pixel.zDepth;

				//---Attribute Interpolation---
				pixel.InterpolateAttributes();

				//---Shade Pixel---
				PixelShading(pixel);

				//set color
				m_pBackBufferPixels[pixelIdx] = SDL_MapRGB(m_pBackBuffer->format,
					static_cast<uint8_t>(pixel.color.r * 255.f),
					static_cast<uint8_t>(pixel.color.g * 255.f),
					static_cast<uint8_t>(pixel.color.b * 255.f));
			}
	}
}

inline void Elite::Renderer::PixelShading(RPixel& pixel) const
{
	//render depthbuffer
	if (HasFeature(Feature::RenderDepth))
	{
		pixel.color = RGBColor{ 1.f,1.f,1.f } *Remap(pixel.zDepth, 0.985f, 1.f);
		return;
	}

	//define light
	const FVector3 lightDirection{ .577f, -.577f, -.577f };
	const RGBColor lightColor{ 1.f,1.f,1.f };
	const float lightIntensity{ 7.f };

	//--- Normal Map ---
	if (pixel.triangle.pNormalMap)
	{
		const FVector3 binormal = Cross(pixel.tangent, pixel.normal);
		const FMatrix3 tangentSpaceAxis = FMatrix3(pixel.tangent, binormal, pixel.normal);
		const RGBColor normalColor = pixel.triangle.pNormalMap->Sample(pixel.uv);
		const FVector3 sampledNormal
		{
			normalColor.r * 2.f - 1.f,
			normalColor.g * 2.f - 1.f,
			normalColor.b * 2.f - 1.f
		};
		pixel.normal = GetNormalized(tangentSpaceAxis * sampledNormal);
	}

	//--- BRDF ---
	RGBColor brdf{ BRDF::Lambert(1.f, pixel.color) };

	//--- Specular ---
	if (pixel.triangle.pSpecularMap && pixel.triangle.pGlossinessMap)
	{
		const RGBColor sampledSpecular = pixel.triangle.pSpecularMap->Sample(pixel.uv);
		const RGBColor sampledGlossiness = pixel.triangle.pGlossinessMap->Sample(pixel.uv);
		const float glossiness = sampledGlossiness.r * pixel.triangle.shininess;
		brdf += BRDF::Phong(sampledSpecular, glossiness, lightDirection, -pixel.viewDirection, pixel.normal);
	}

	//--- Diffuse Map ---
	if (pixel.triangle.pDiffuseMap)
		pixel.color = pixel.triangle.pDiffuseMap->Sample(pixel.uv);

	//set final color
	pixel.color *= brdf * lightColor * lightIntensity;

	//--- Lambert Cosine ---
	if (HasFeature(Feature::UseLambertCos))
	{
		float lambertCos = Dot(-pixel.normal, lightDirection);
		if (lambertCos < 0.f)
			lambertCos = 0.f;

		pixel.color *= lambertCos;
	}

	//limit
	pixel.color.Clamp();
}

void Elite::Renderer::GetBounds(const Vertex_Output vertices[3], PixelPoint& min, PixelPoint& max)
{
	FPoint2 fmin, fmax;
	MyUtils::GetBounds(vertices, fmin, fmax);
	min.x = static_cast<uint32_t>(fmin.x);
	min.y = static_cast<uint32_t>(fmin.y);
	max.x = static_cast<uint32_t>(ceilf(fmax.x));
	max.y = static_cast<uint32_t>(ceilf(fmax.y));
}

inline void Elite::Renderer::GetNextIndices(size_t indices[3], Mesh::PrimitiveTopology topology) const
{
	switch (topology)
	{
	case Mesh::PrimitiveTopology::TriangleList:
		indices[0] += 3;
		indices[1] += 3;
		indices[2] += 3;
		break;
	case Mesh::PrimitiveTopology::TriangleStrip:
		indices[2 - ++indices[0] % 2] += 2;
		break;

	default://end for-loop
		indices[2] = SIZE_MAX;
		break;
	}
}