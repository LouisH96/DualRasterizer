//-------------------------------------------
//    Global Variables
//-------------------------------------------
float gPI = 3.14159265359f;

float3 gLightDirection : LightDirection = float3(0.577f, -0.577f, 0.577f);
float3 gLightIntensity : LightIntensity = 7.0f;

float gDiffuseReflectance = 1.f;
float gShininess = 10.f;

float4x4 gWorldMatrix : WORLD;
float4x4 gInvTransWorldMatrix : INVTRANSWORLD;
float4x4 gWorldViewProj : WorldViewProjection;
float4x4 gViewInverse : VIEWINV;

Texture2D gDiffuseMap : DiffuseMap;
Texture2D gNormalMap : NormalMap;
Texture2D gSpecularMap : SpecularMap;
Texture2D gGlossinessMap : GlossinessMap;

//-------------------------------------------
//    Sampler States
//-------------------------------------------
SamplerState samPoint
{
	Filter = MIN_MAG_MIP_POINT;
	AddressU = Border;
	AddressV = Clamp;
	BorderColor = float4(0.0f, 0.0f, 1.0f, 1.0f);
};
SamplerState samLinear
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Border;
	AddressV = Clamp;
	BorderColor = float4(0.0f, 0.0f, 1.0f, 1.0f);
};
SamplerState samAnisotropic
{
	Filter = ANISOTROPIC;
	AddressU = Border;
	AddressV = Clamp;
	BorderColor = float4(0.0f, 0.0f, 1.0f, 1.0f);
};

//-------------------------------------------
//    Blend States
//-------------------------------------------
BlendState gBlendState
{
};

//-------------------------------------------
//    DepthStencil States
//-------------------------------------------
DepthStencilState gDepthStencilState
{
};

//-------------------------------------------
//    Input/Output Structs
//-------------------------------------------
struct VS_INPUT
{
	float3 Position : POSITION;
	float3 Color : COLOR;
	float2 Uv : TEXCOORD;
	float3 Normal : NORMAL;
	float3 Tangent : TANGENT;
};

struct VS_OUTPUT
{
	float4 Position : SV_POSITION;
	float3 WorldPosition : WORLDPOS;
	float3 Color : COLOR;
	float2 Uv : TEXCOORD;
	float3 Normal : NORMAL;
	float3 Tangent : TANGENT;
};

//-------------------------------------------
//    Vertex Shader
//-------------------------------------------
VS_OUTPUT VS(VS_INPUT input)
{
	VS_OUTPUT output = (VS_OUTPUT)0;
	output.Position = mul(float4(input.Position, 1.f), gWorldViewProj);
	output.WorldPosition = mul(float4(input.Position, 1.f), gWorldMatrix).xyz;
	output.Color = input.Color;
	output.Uv = input.Uv;
	output.Normal = mul(normalize(input.Normal), (float3x3)gInvTransWorldMatrix);
	output.Tangent = mul(normalize(input.Tangent), (float3x3)gInvTransWorldMatrix);
	return output;
}

//-------------------------------------------
//    Pixel Shaders
//-------------------------------------------
float3 Phong(float3 specularReflectance, float phongExp, float3 lightDir, float3 toViewer, float3 normal)
{
	float d = dot(reflect(lightDir, normal), toViewer);
	
	if(d > 0.0f)
		return specularReflectance * pow(d, phongExp);
	else
		return float3(0.f,0.f,0.f);
}

float4 ShadePixel(VS_OUTPUT input, SamplerState ss)
{
	//Normal Map
	float3 binormal = cross(input.Normal, input.Tangent);
	float3x3 tangentSpaceAxis = float3x3(input.Tangent, binormal, input.Normal);
	float3 sampledNormal = gNormalMap.Sample(ss, input.Uv).rgb * 2.f - 1.f;
	input.Normal = normalize( mul(sampledNormal, tangentSpaceAxis));
	
	//--DiffuseColor--
	float3 diffuseColor = input.Color;
	diffuseColor *= gDiffuseMap.Sample(ss, input.Uv).rgb;
	
	//--BRDF--
	float3 brdf = float3(0.f,0.f,0.f);
	brdf += gDiffuseReflectance / gPI * input.Color; //Lambert Diffuse
	
	//Specular
	float3 sampledSpecular = gSpecularMap.Sample(ss, input.Uv).rgb;
	float glossiness = gGlossinessMap.Sample(ss, input.Uv).r * gShininess;
	float3 viewDirection = normalize(input.WorldPosition.xyz - gViewInverse[3].xyz);
	brdf += Phong(sampledSpecular, glossiness, gLightDirection, -viewDirection, input.Normal); 
	
	//--Lighting--
	float3 lighting= float3(1.f,1.f,1.f);
	lighting *= gLightIntensity; //LightIntensity
	lighting *= dot(-input.Normal, gLightDirection); //Lambert Cosine Law
	
	//--FinalColor--
	float3 color = diffuseColor * brdf * lighting;
	
	return float4(color,1.f);
}

float4 PS_SamPoint(VS_OUTPUT input) : SV_TARGET
{
	return ShadePixel(input, samPoint);
}
float4 PS_SamLinear(VS_OUTPUT input) : SV_TARGET
{
	return ShadePixel(input, samLinear);
}
float4 PS_SamAnisotropic(VS_OUTPUT input) : SV_TARGET
{
	return ShadePixel(input, samAnisotropic);
}

//-------------------------------------------
//    Techniques
//-------------------------------------------
technique11 Technique_SamPoint
{
	pass P0
	{
		SetDepthStencilState(gDepthStencilState, 0);
		SetBlendState(gBlendState, float4(0.0f, 0.0f, 0.0f, 0.0f), 0xFFFFFFFF);
		SetVertexShader( CompileShader( vs_5_0, VS() ) );
		SetGeometryShader( NULL );
		SetPixelShader( CompileShader( ps_5_0, PS_SamPoint() ) );
	}
}
technique11 Technique_SamLinear
{
	pass P0
	{
		SetDepthStencilState(gDepthStencilState, 0);
		SetBlendState(gBlendState, float4(0.0f, 0.0f, 0.0f, 0.0f), 0xFFFFFFFF);
		SetVertexShader( CompileShader( vs_5_0, VS() ) );
		SetGeometryShader( NULL );
		SetPixelShader( CompileShader( ps_5_0, PS_SamLinear() ) );
	}
}
technique11 Technique_SamAnisotropic
{
	pass P0
	{
		SetDepthStencilState(gDepthStencilState, 0);
		SetBlendState(gBlendState, float4(0.0f, 0.0f, 0.0f, 0.0f), 0xFFFFFFFF);
		SetVertexShader( CompileShader( vs_5_0, VS() ) );
		SetGeometryShader( NULL );
		SetPixelShader( CompileShader( ps_5_0, PS_SamAnisotropic() ) );
	}
}