#pragma once

//Project includes
#include "EMath.h"
#include "RegexReader.h"
#include "Vertex_Input.h"

//Forward declarations
using namespace Elite;

class ObjReader
	: public RegexReader
{
public:
	ObjReader(std::string path, std::vector<Vertex_Input>& vertexBuffer, std::vector<uint32_t>& indexBuffer);
	virtual ~ObjReader() = default;

	ObjReader(const ObjReader&) = delete;
	ObjReader(ObjReader&&) noexcept = delete;
	ObjReader& operator=(const ObjReader&) = delete;
	ObjReader& operator=(ObjReader&&) noexcept = delete;

private:
	static const std::string posRegex;
	static const std::string normalRegex;
	static const std::string uvRegex;
	static const std::string faceRegex;
};