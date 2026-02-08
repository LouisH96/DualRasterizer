#include"pch.h"
#include "RegexReader.h"

//STD includes
#include <fstream>

RegexReader::RegexReader(std::string path)
	: m_Path{ path }
	, m_RegexFunctions{}
{
}

void RegexReader::AddRegexCallback(std::string regex, std::function<void(const std::smatch&)> function)
{
	m_RegexFunctions.push_back({ std::regex{regex}, function });
}

bool RegexReader::Read() const
{
	std::smatch match{};

	std::string line{};
	std::ifstream stream{ m_Path };

	if (!stream.is_open())
	{
		return false;
	}

	std::vector<RegexFunction>::const_iterator lastFunctionIt{ m_RegexFunctions.begin() };

	while (std::getline(stream, line))
	{
		//start with function(it) from last succesfull line (since same type of lines might be following each other)
		std::vector<RegexFunction>::const_iterator it{ lastFunctionIt };
		do
		{
			if (std::regex_search(line, match, it->regex))
			{
				it->function(match);
				break;
			}
			else
			{
				it++;
				if (it == m_RegexFunctions.end())
				{
					it = m_RegexFunctions.begin();
				}
			}
		} while (it != lastFunctionIt);

		lastFunctionIt = it;
	}
	return true;
}