#pragma once

//STD includes
#include <functional>
#include <regex>
#include <string>
#include <vector>

class RegexReader
{
public:
	RegexReader(std::string path);
	virtual ~RegexReader() = default;

	RegexReader(const RegexReader&) = delete;
	RegexReader(RegexReader&&) noexcept = delete;
	RegexReader& operator=(const RegexReader&) = delete;
	RegexReader& operator=(RegexReader&&) noexcept = delete;

	void AddRegexCallback(std::string regex, std::function<void(const std::smatch&)> function); //function will be called in the Read() function everytime a smatch is made
	bool Read() const;

private:
	//struct to make things cleaner
	struct RegexFunction
	{
		RegexFunction(std::regex regex, std::function<void(const std::smatch&)> function)
			: regex{ regex }, function{ function }{}
		const std::regex regex;
		const std::function<void(const std::smatch&)> function;
	};

	const std::string m_Path;
	std::vector<RegexFunction> m_RegexFunctions;
};