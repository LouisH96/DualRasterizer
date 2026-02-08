#include "pch.h"
#include "ObjReader.h"

const std::string ObjReader::posRegex = "v\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)"; //example: v -0.0283 1.1837 -0.8430
const std::string ObjReader::normalRegex = "vn\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)"; //example: vn -0.8797 0.3363 0.3363
const std::string ObjReader::uvRegex = "vt\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)\\s+(-?\\d+([\\.,]\\d+)?)"; //example: vt 0.0820 0.4513 0.0000

const std::string ObjReader::faceRegex = "f\\s+(\\d+)/(\\d+)/(\\d+)\\s+(\\d+)/(\\d+)/(\\d+)\\s+(\\d+)/(\\d+)/(\\d+)"; //(pos-index/uv-index/normal-index) example: f 11/48/187 48/73/188 49/72/189 

ObjReader::ObjReader(std::string path, std::vector<Vertex_Input>& vertexBuffer, std::vector<uint32_t>& indexBuffer)
	: RegexReader{ path }
{
	std::vector<FPoint3> positions{};
	std::vector<FVector3> normals{};
	std::vector<FVector2> uvs{};

	AddRegexCallback(posRegex, [&positions](const std::smatch& match)
		{
			positions.push_back({
			   std::stof(match[1]),
			   std::stof(match[3]),
			   -std::stof(match[5]),
				});
		});

	AddRegexCallback(normalRegex, [&normals](const std::smatch& match)
		{
			normals.push_back({
			   std::stof(match[1]),
			   std::stof(match[3]),
			   -std::stof(match[5]),
				});
		});

	AddRegexCallback(uvRegex, [&uvs](const std::smatch& match)
		{
			uvs.push_back({
			   std::stof(match[1]),
			   std::stof(match[3]),
				});
		});

	AddRegexCallback(faceRegex, [&positions, &normals, &uvs, &vertexBuffer, &indexBuffer](const std::smatch& match)
		{
			const size_t posIdx[3]
			{
				static_cast<size_t>(std::stoi(match[1])) - 1,
				static_cast<size_t>(std::stoi(match[4])) - 1,
				static_cast<size_t>(std::stoi(match[7])) - 1
			};
			const size_t uvIdx[3]
			{
				static_cast<size_t>(std::stoi(match[2])) - 1,
				static_cast<size_t>(std::stoi(match[5])) - 1,
				static_cast<size_t>(std::stoi(match[8])) - 1
			};
			const size_t normalIdx[3]
			{
				static_cast<size_t>(std::stoi(match[3])) - 1,
				static_cast<size_t>(std::stoi(match[6])) - 1,
				static_cast<size_t>(std::stoi(match[9])) - 1
			};
			
			//create vertices
			for (int i = 0; i < 3; i++)
			{
				const FVector2& uv = uvs[uvIdx[i]];
				vertexBuffer.push_back(Vertex_Input
					{
						positions[posIdx[i]],
						FPoint2{uv.x, 1.f - uv.y},
						normals[normalIdx[i]]
					});
			}

			//create & add tangent
			Vertex_Input& v0 = vertexBuffer[vertexBuffer.size() - 3];
			Vertex_Input& v1 = vertexBuffer[vertexBuffer.size() - 2];
			Vertex_Input& v2 = vertexBuffer[vertexBuffer.size() - 1];
			const FPoint3& p0 = v0.position;
			const FPoint3& p1 = v1.position;
			const FPoint3& p2 = v2.position;
			const FPoint2& uv0 = v0.uv;
			const FPoint2& uv1 = v1.uv;
			const FPoint2& uv2 = v2.uv;

			const FVector3 edge0 = p1 - p0;
			const FVector3 edge1 = p2 - p0;
			const FVector2 diffX = FVector2(uv1.x - uv0.x, uv2.x - uv0.x);
			const FVector2 diffY = FVector2(uv1.y - uv0.y, uv2.y - uv0.y);
			float r = 1.f / Cross(diffX, diffY);

			FVector3 tangent = (edge0 * diffY.y - edge1 * diffY.x) * r;
			v0.tangent = GetNormalized(Reject(tangent, v0.normal));
			v1.tangent = GetNormalized(Reject(tangent, v1.normal));
			v2.tangent = GetNormalized(Reject(tangent, v2.normal));
		});

	Read();

	//create indexbuffer for triangle-list
	indexBuffer.reserve(vertexBuffer.size());
	for (int i = 0; i < vertexBuffer.size(); i++)
		indexBuffer.push_back(i);
}